#!/usr/bin/env python3
"""Sprite-set (flTransSS) export for CvS2 (PS2): AFS02 sprite sets -> PNG + port-ready blobs.

Format as read by flCreateSSHandle / flTransSS (port/FLIB.md "Sprite sets", port/shims/host_ss.c):
  +0x04 u32 char table offset (u32 offsets per char), +0x0C u32 frame table offset (u32 offsets per
  frame), +0x14 u32 size (bytes copied by flCreateSSHandle); 16 palettes x 16 BGR555 words follow at
  data + size (bit 15 = alpha, PS2 A 0x80 else 0).
  Frame: s16 count, count x {s16 dx, s16 dy, s16 attr, s16 char}; pos -= (dx, dy) per part (cumulative);
  attr 0x8000 H flip, 0x4000 V flip, bits 4..7 (+ pal arg) palette.
  Char: u8 flip w/8, flip h/8, W/8, H/8, then lz_ext3 4bpp data (W*H/2 bytes) stored tile by tile:
  W >= H -> W/H square tiles of H in a row, else H/W tiles of W in a column; each tile is tile/2 bytes
  x tile rows, low nibble = left pixel (T4).

Usage: ss.py scan                         list AFS02 entries/parts that look like sprite sets
       ss.py dump <entry[_part..]> <outdir>  chars/, frames/, palettes.png, <name>.ss (port blob)
The .ss blob is the exact bytes flCreateSSHandle(data, 1) takes (data + palettes), so a port test can
load it and compare flTransSS output against frames/*.png (palette 0, attr palette bits honoured)."""
import os, struct, sys
sys.path.insert(0, os.path.dirname(__file__))
import tex

def lz_ext3(src, n):
    """host_ss.c lz_ext3: flag byte MSB first; 1 = byte b: copy (b & 15) + 2 from dst - ((b >> 4) + 1)."""
    out = bytearray(); i = 0; flag = mask = 0
    while len(out) < n:
        if not mask:
            flag = src[i]; i += 1; mask = 0x80
        if flag & mask:
            b = src[i]; i += 1
            r = len(out) - ((b >> 4) + 1)
            if r < 0:  # before the output start: bad data (a negative index would wrap)
                raise IndexError(f"lz_ext3: back-reference {r} at input {i - 1}")
            for k in range((b & 15) + 2):
                out.append(out[r + k])
        else:
            out.append(src[i]); i += 1
        mask >>= 1
    return bytes(out[:n])

def palettes(d):
    sz, = struct.unpack_from("<I", d, 0x14)
    pals = []
    for j in range(16):
        p = []
        for k in range(16):
            o = sz + j * 32 + k * 2
            v, = struct.unpack_from("<H", d, o) if o + 2 <= len(d) else (0,)
            p.append(bytes(((v & 31) << 3, (v >> 5 & 31) << 3, (v >> 10 & 31) << 3, 255 if v & 0x8000 else 0)))
        pals.append(p)
    return pals

class BadChar(ValueError):
    """A char key/offset that does not resolve inside the set (evidence in the message)."""

def char_index(d, key):
    """(flipw, fliph, W, H, 4bpp index rows W x H). Raises BadChar when the char is not in the set:
    key outside the char table (counts()) or its offset/header/data outside the set body (< size)."""
    ct, sz = (struct.unpack_from("<I", d, o)[0] for o in (4, 0x14))
    nc, _ = counts(d)
    if not 0 <= key < nc:
        raise BadChar(f"char {key} outside table of {nc} (char table 0x{ct:X})")
    o, = struct.unpack_from("<I", d, ct + key * 4)
    if ct + o + 4 > sz:
        raise BadChar(f"char {key}: offset 0x{ct + o:X} past set body 0x{sz:X}")
    ch = d[ct + o:sz]
    fw, fh, w, h = ch[0] * 8, ch[1] * 8, ch[2] * 8, ch[3] * 8
    if not w or not h:
        raise BadChar(f"char {key} at 0x{ct + o:X}: empty header {w}x{h}")
    try:
        raw = lz_ext3(ch[4:], w * h // 2)
    except IndexError as e:
        raise BadChar(f"char {key} at 0x{ct + o:X} {w}x{h}: {e}") from e
    t = min(w, h); img = bytearray(w * h); s = 0
    for k in range(max(w, h) // t):
        ox, oy = (k * t, 0) if w >= h else (0, k * t)
        for y in range(t):
            for x in range(0, t, 2):
                b = raw[s]; s += 1
                img[(oy + y) * w + ox + x] = b & 15
                img[(oy + y) * w + ox + x + 1] = b >> 4
    return fw, fh, w, h, bytes(img)

def counts(d):
    ct, ft, sz = (struct.unpack_from("<I", d, o)[0] for o in (4, 0xC, 0x14))
    def n(tbl):
        first, = struct.unpack_from("<I", d, tbl)
        return first // 4 if 0 < first < sz and first % 4 == 0 else 0
    return n(ct), n(ft)

MIN_OPAQUE_COLOURS = 16

def opaque_colours(d):
    """Palette words after the set with bit 15 set (flCreateSSHandle: A = 0x80). Every real set (the 48
    character sets 349..490) has 240 of 256; the 25 small false positives 303..343 have 0-1 (2026-11-24)."""
    sz, = struct.unpack_from("<I", d, 0x14)
    if len(d) < sz + 0x200:
        return 0
    return sum(1 for (v,) in struct.iter_unpack("<H", d[sz:sz + 0x200]) if v & 0x8000)

def plausible(d):
    if len(d) < 0x40:
        return False
    ct, ft, sz = (struct.unpack_from("<I", d, o)[0] for o in (4, 0xC, 0x14))
    if not (0x18 <= ct < sz and 0x18 <= ft < sz and sz + 0x20 <= len(d) <= sz + 0x1000):
        return False
    if opaque_colours(d) < MIN_OPAQUE_COLOURS:
        return False
    nc, nf = counts(d)
    if not nc or not nf:
        return False
    try:
        char_index(d, 0)
    except (IndexError, struct.error, ZeroDivisionError, BadChar):
        return False
    return True

def frame_png(d, f, pals):
    ft, = struct.unpack_from("<I", d, 0xC)
    o, = struct.unpack_from("<I", d, ft + f * 4)
    p = ft + o
    n, = struct.unpack_from("<h", d, p); p += 2
    parts = []; px = py = 0
    for _ in range(n):
        dx, dy, attr, key = struct.unpack_from("<hhhh", d, p); p += 8
        px -= dx; py -= dy
        parts.append((px, py, attr, key))
    blits = []
    for px, py, attr, key in parts:
        fw, fh, w, h, img = char_index(d, key)
        hf, vf = attr & 0x8000, attr & 0x4000
        # tile layout as flTransSS: flipped chars are placed from pos + flip w/h back
        x0 = px + fw - w if hf else px
        y0 = py + fh - h if vf else py
        blits.append((x0, y0, w, h, img, hf, vf, pals[(attr >> 4) & 15]))
    if not blits:
        return None
    minx = min(b[0] for b in blits); miny = min(b[1] for b in blits)
    W = max(b[0] + b[2] for b in blits) - minx; H = max(b[1] + b[3] for b in blits) - miny
    out = bytearray(W * H * 4)
    for x0, y0, w, h, img, hf, vf, pal in blits:
        for y in range(h):
            for x in range(w):
                c = pal[img[(h - 1 - y if vf else y) * w + (w - 1 - x if hf else x)]]
                if c[3]:
                    o = ((y0 - miny + y) * W + x0 - minx + x) * 4
                    out[o:o + 4] = c
    return W, H, bytes(out), (minx, miny)

def entry(spec):
    import afs
    e, *path = spec.split("_")
    d = afs.entry(int(e.rstrip("m")))
    if e.endswith("m"):
        d = tex.try_melt(d)
    for i in path:
        m = i.endswith("m"); i = int(i.rstrip("m"))
        offs = tex.offset_table(d)
        nz = sorted(set(o for o in offs if o)) + [len(d)]
        d = d[offs[i]:nz[nz.index(offs[i]) + 1]]
        if m:
            d = tex.try_melt(d)
    return d

def scan():
    import afs
    def parts(d, name, depth):
        yield name, d
        if depth < 2:
            m = tex.try_melt(d)
            if m and m != d:
                yield from parts(m, name + "m", 2)
            offs = tex.offset_table(d)
            if offs:
                nz = sorted(set(o for o in offs if o)) + [len(d)]
                for i, o in enumerate(offs):
                    if o:
                        yield from parts(d[o:nz[nz.index(o) + 1]], f"{name}_{i}", depth + 1)
    with open("disc/PS2/AFS02.AFS", "rb") as archive:
        magic, entry_count = struct.unpack("<4sI", archive.read(8))
    if magic != b"AFS\0":
        raise ValueError("AFS02: bad archive magic")
    for e in range(entry_count):
        try:
            d = afs.entry(e)
        except Exception:
            continue
        for n, b in parts(d, f"{e}", 0):
            if plausible(b):
                nc, nf = counts(b)
                print(f"{n}: {len(b)} bytes, {nc} chars, {nf} frames")

def dump(spec, outdir):
    d = entry(spec)
    if not plausible(d):
        sys.exit(f"{spec}: not a sprite set")
    sz, = struct.unpack_from("<I", d, 0x14)
    os.makedirs(f"{outdir}/chars", exist_ok=True); os.makedirs(f"{outdir}/frames", exist_ok=True)
    open(f"{outdir}/{spec}.ss", "wb").write(d[:sz + 0x200])
    pals = palettes(d)
    tex.write_png(f"{outdir}/palettes.png", 16, 16, b"".join(c for p in pals for c in p))
    nc, nf = counts(d)
    skipped = []
    for k in range(nc):
        try:
            fw, fh, w, h, img = char_index(d, k)
        except (BadChar, struct.error) as e:
            skipped.append(f"char {k}: {e}")
            continue
        tex.write_png(f"{outdir}/chars/{k:04d}_{w}x{h}.png", w, h, b"".join(pals[0][i] for i in img))
    with open(f"{outdir}/frames.txt", "w") as log:
        for f in range(nf):
            try:
                r = frame_png(d, f, pals)
            except (BadChar, struct.error) as e:
                skipped.append(f"frame {f}: {e}")
                continue
            if r:
                W, H, rgba, org = r
                tex.write_png(f"{outdir}/frames/{f:04d}.png", W, H, rgba)
                log.write(f"{f} {W}x{H} origin {org[0]},{org[1]}\n")
    if skipped:
        open(f"{outdir}/skipped.txt", "w").write("\n".join(skipped) + "\n")
    print(f"{spec}: {nc} chars, {nf} frames -> {outdir}" + (f" ({len(skipped)} skipped, see skipped.txt)" if skipped else ""))

if __name__ == "__main__":
    a = sys.argv[1:]
    if a and a[0] == "scan":
        scan()
    elif len(a) == 3 and a[0] == "dump":
        dump(a[1], a[2])
    else:
        sys.exit(__doc__)
