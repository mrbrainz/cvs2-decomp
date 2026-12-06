#!/usr/bin/env python3
"""P144: build a programmatic test texture pack from the disc (no AI): each palette image at 4x by Scale2x twice on
its palette indices, written as an indexed PNG, so the player's substitution is visible (smooth edges where the
pack applies, the original's square texels where it does not) and palette swaps must stay live.

Usage: hd_test_pack.py --out DIR [--sets 349,397] [--classes stage,hud_font,effect] [--drop-every N] [--id ID]

--sets: sprite sets (AFS02 entry numbers, catalogue sprite_sets[].set); --classes: catalogue texture classes;
--drop-every N leaves every Nth key out of the files (still in the manifest: a mixed pack with missing files).
Writes DIR/<key>.png, manifest.json (schema 1, post_sha256), plugin.json (kind texture-pack, scale 4) and index.json
(hd_pack_index.py). Output is disc-derived: keep it under try/ or assets/ (gitignored)."""
import argparse, hashlib, json, os, struct, sys, zlib
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import afs, ss, tex
import hd_pack_index

CATALOGUE = "assets/hd/catalogue.json"


def scale2x(a):
    """Scale2x (AdvMAME2x) of a 2-D index array, edges repeating (as the recomp's gs_gpu.cpp scale2x did)."""
    p = np.pad(a, 1, mode="edge")
    P = p[1:-1, 1:-1]; A = p[:-2, 1:-1]; D = p[2:, 1:-1]; C = p[1:-1, :-2]; B = p[1:-1, 2:]
    ok = (A != D) & (C != B)
    e0 = np.where(ok & (C == A), A, P); e1 = np.where(ok & (A == B), B, P)
    e2 = np.where(ok & (C == D), C, P); e3 = np.where(ok & (B == D), D, P)
    out = np.empty((a.shape[0] * 2, a.shape[1] * 2), a.dtype)
    out[0::2, 0::2] = e0; out[0::2, 1::2] = e1; out[1::2, 0::2] = e2; out[1::2, 1::2] = e3
    return out


def png_indexed(a):
    """8-bit palette PNG of index array a (grey ramp palette: the player uses the live GS CLUT, not this one)."""
    h, w = a.shape
    chunk = lambda t, d: struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)
    raw = b"".join(b"\0" + a[y].astype(np.uint8).tobytes() for y in range(h))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 3, 0, 0, 0))
            + chunk(b"PLTE", bytes(v for i in range(256) for v in (i, i, i))) + chunk(b"IDAT", zlib.compress(raw, 6))
            + chunk(b"IEND", b""))


def sources(cat, sets, classes):
    """(key, w, h, indices bytes) for the chosen catalogue images (palette formats only)."""
    want_tex = {t["key"] for t in cat["textures"] if t["class"] in classes and t["format"] in ("psmt4", "psmt8")}
    entries = sorted({t["entry"] for t in cat["textures"] if t["key"] in want_tex and t["entry"] is not None})
    for e in entries:
        for stem, img in tex.walk(afs.archive_entry(2, e), f"afs02_{e:03d}", 0):
            if bytes(img[:4]) != b"TIM2":
                continue
            for k, w, h, fmt, idx in hd_pack_index.tim2_indices(img):
                key = f"tex/{stem}_{k}"
                if key in want_tex and idx is not None:
                    yield key, w, h, idx
    for s in cat["sprite_sets"]:
        if s["set"] in sets:
            d = afs.entry(s["set"])
            for c in s["chars"]:
                n = int(c["key"].split("/")[-1].split("_")[0])
                _, _, w, h, img = ss.char_index(d, n)
                yield c["key"], w, h, bytes(img)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", required=True)
    ap.add_argument("--sets", default="")
    ap.add_argument("--classes", default="")
    ap.add_argument("--drop-every", type=int, default=0)
    ap.add_argument("--id", default="cvs2-test-pack")
    a = ap.parse_args(argv)
    with open(CATALOGUE) as f:
        cat = json.load(f)
    sets = {int(x) for x in a.sets.split(",") if x}
    classes = {x for x in a.classes.split(",") if x}
    entries, dropped = {}, 0
    for n, (key, w, h, idx) in enumerate(sources(cat, sets, classes)):
        arr = np.frombuffer(idx, np.uint8).reshape(h, w)
        data = png_indexed(scale2x(scale2x(arr)))
        entries[key] = {"post_sha256": hashlib.sha256(data).hexdigest(), "method": "test-scale4x"}
        if a.drop_every and n % a.drop_every == a.drop_every - 1:
            dropped += 1
            continue
        path = os.path.join(a.out, key + ".png")
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "wb") as f:
            f.write(data)
    with open(os.path.join(a.out, "manifest.json"), "w") as f:
        json.dump({"schema": 1, "count": len(entries), "entries": entries, "untraced": []}, f, indent=0, sort_keys=True)
    with open(os.path.join(a.out, "plugin.json"), "w") as f:
        json.dump({"format": 1, "game": "SLUS-20246", "id": a.id, "name": "Test pack (Scale2x x2 of the indices)",
                   "kind": "texture-pack", "version": "0.0.1", "min_engine": 1,
                   "texture_pack": {"scale": 4, "content": "recipe-built", "manifest": "manifest.json"}}, f, indent=1)
    hd_pack_index.main(["--pack", a.out])
    print(f"{a.out}: {len(entries)} keys, {dropped} files left out (--drop-every {a.drop_every})")


if __name__ == "__main__":
    main()
