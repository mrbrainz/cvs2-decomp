#!/usr/bin/env python3
"""P144: source index for a texture pack: how the player finds each pack key in GS texture memory.

Usage: hd_pack_index.py [--pack assets/hd/pack] [--check]      reads disc/ (AFS02, FONT8_8.TM2)

For every key in <pack>/manifest.json it reads the original from the disc and writes <pack>/index.json:
  {"schema": 1, "game": "SLUS-20246", "hash": "fnv1a64", "entries": {key: {"w", "h", "format", "tiles": [[x, y, w, h, hash]]}}}
A tile is a block of the original whose palette indices the game uploads as one GS texture region:
  tex/... (TIM2 picture): one tile, the whole picture at its origin (the game points TEX0 at the picture);
  ss/SET/chars/NNNN_WxH (sprite char): one tile per 16 x 16 cell (8 x 8 when W or H is not a multiple of 16), since
  the sprite cache stores chars as cells, each in its own aligned place in a T4 page.
hash = FNV-1a 64 over the tile's indices, one byte per texel, row-major, after the bytes (w & 255, w >> 8, h & 255,
h >> 8). Only palette formats (psmt4, psmt8) are indexed; tiles whose texels all have one index are left out (they
match any blank region). The recomp's texpack.cpp computed the same hash from VRAM (removed in P202; P198 brings the loader native). The index is
disc-derived and lives in the pack, never in the repo. --check reports pack keys missing from index.json."""
import argparse, json, os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import afs, ss, tex

PACK = "assets/hd/pack"
FONT = "disc/FONT8_8.TM2"
SCHEMA = 1
FNV_OFFSET, FNV_PRIME = 0xCBF29CE484222325, 0x100000001B3


def fnv(w, h, idx):
    v = FNV_OFFSET
    for b in (w & 255, w >> 8, h & 255, h >> 8):
        v = ((v ^ b) * FNV_PRIME) & 0xFFFFFFFFFFFFFFFF
    for b in idx:
        v = ((v ^ b) * FNV_PRIME) & 0xFFFFFFFFFFFFFFFF
    return v


def tile(x, y, w, h, idx):
    """[x, y, w, h, hash hex] or None for a one-index (blank) block."""
    if len(set(idx)) < 2:
        return None
    return [x, y, w, h, f"{fnv(w, h, idx):016x}"]


def tim2_indices(img):
    """(picture number, w, h, format, one-byte-per-texel indices or None) per TIM2 picture."""
    _, fmt, n = struct.unpack_from("<BBH", img, 4)
    p = 0x80 if fmt else 0x10
    for k in range(n):
        total, _, img_sz, hdr_sz, _, _, _, _, img_t, w, h = struct.unpack_from("<IIIHHBBBBHH", img, p)
        q = p + hdr_sz
        if img_t == 5:
            yield k, w, h, "psmt8", bytes(img[q:q + w * h])
        elif img_t == 4:
            out = bytearray(w * h)
            for i in range(w * h):
                b = img[q + i // 2]
                out[i] = (b >> 4) if i & 1 else (b & 15)
            yield k, w, h, "psmt4", bytes(out)
        else:
            yield k, w, h, "direct", None
        p += total


def char_tiles(w, h, img):
    """The cells of a decoded char (ss.char_index rows): 16 x 16, or 8 x 8 when W or H is not a multiple of 16. The
    sprite cache keeps chars as cells in its T4 pages, each cell aligned to its size (P144: in the st00 fight, 8 x 8
    cells of the Ryu and Kyo chars covered every non-blank 8 x 8 block of 60 pages; whole 32/64 chars about half)."""
    c = 16 if w % 16 == 0 and h % 16 == 0 else 8
    out = []
    for oy in range(0, h - c + 1, c):
        for ox in range(0, w - c + 1, c):
            t = tile(ox, oy, c, c, bytes(img[(oy + y) * w + ox + x] for y in range(c) for x in range(c)))
            if t:
                out.append(t)
    return out


def build(keys, font=FONT):
    want = set(keys)
    out = {}
    tex_entries = sorted({int(m.group(1)) for k in want if (m := re.match(r"tex/afs02_(\d{3})", k))})
    for e in tex_entries:
        for stem, img in tex.walk(afs.archive_entry(2, e), f"afs02_{e:03d}", 0):
            if bytes(img[:4]) != b"TIM2":
                continue
            for k, w, h, fmt, idx in tim2_indices(img):
                key = f"tex/{stem}_{k}"
                if key in want:
                    t = tile(0, 0, w, h, idx) if idx is not None else None
                    out[key] = {"w": w, "h": h, "format": fmt, "tiles": [t] if t else []}
    if any(k.startswith("tex/FONT8_8") for k in want) and os.path.exists(font):
        for stem, img in tex.walk(open(font, "rb").read(), "FONT8_8", 1):
            for k, w, h, fmt, idx in tim2_indices(img):
                key = f"tex/{stem}_{k}"
                if key in want:
                    t = tile(0, 0, w, h, idx) if idx is not None else None
                    out[key] = {"w": w, "h": h, "format": fmt, "tiles": [t] if t else []}
    sets = {}
    for k in want:
        m = re.match(r"ss/(\d+)/chars/(\d+)_(\d+)x(\d+)$", k)
        if m:
            sets.setdefault(int(m.group(1)), []).append((k, int(m.group(2))))
    for entry, chars in sorted(sets.items()):
        d = afs.entry(entry)
        for key, n in chars:
            _, _, w, h, img = ss.char_index(d, n)
            out[key] = {"w": w, "h": h, "format": "psmt4", "tiles": char_tiles(w, h, img)}
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--pack", default=PACK)
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args(argv)
    with open(os.path.join(a.pack, "manifest.json")) as f:
        keys = sorted(json.load(f)["entries"])
    path = os.path.join(a.pack, "index.json")
    if a.check:
        with open(path) as f:
            have = json.load(f)["entries"]
        missing = [k for k in keys if k not in have]
        print(f"{len(keys)} pack keys, {len(missing)} not in index.json" + ("".join(f"\n  {k}" for k in missing[:20])))
        return 1 if missing else 0
    entries = build(keys)
    missing = [k for k in keys if k not in entries]
    doc = {"schema": SCHEMA, "game": "SLUS-20246", "hash": "fnv1a64", "entries": entries}
    with open(path + ".tmp", "w") as f:
        json.dump(doc, f, indent=0, sort_keys=True)
    os.replace(path + ".tmp", path)
    tiles = sum(len(e["tiles"]) for e in entries.values())
    print(f"{path}: {len(entries)} keys, {tiles} tiles; {len(missing)} pack keys not found on the disc")
    return 1 if missing else 0


if __name__ == "__main__":
    sys.exit(main())
