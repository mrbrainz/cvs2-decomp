#!/usr/bin/env python3
"""Texture export for CvS2 (PS2): TIM2 / Softimage PIC / 24-bit BMP -> PNG.

Formats as accepted by flib (see NOTES "Asset formats"):
  TIM2  flCreateTextureFromTIM2_2 (plTIM2*): standard Sony TIM2, pixels stored LINEAR.
        flPS2Conv4_8_32 (Conv4to32/Conv8to32 -> PageConv/BlockConv) only re-swizzles
        PSMT4/PSMT8 into PSMCT32 order for the GS upload; nothing on disc is swizzled.
  PIC   flCreateTextureFromPIC_2 (plPICSetContextFromImage): Softimage PIC, magic
        0x5380F634, big-endian, w/h at 0x5C/0x5E, channel packets from 0x68.
  BMP   flCreateTextureFromBMP_2: "BM", 24 bpp only (else plReport error).
Packed AFS02 entries: u32 offset table (first offset = 4 * count) whose parts are
Meltw-compressed (tools/melt.py) or raw; containers nest.

Usage: tex.py png <file> <outdir>        one TIM2/PIC/BMP file (raw or Meltw-packed)
       tex.py afs <n> <outdir> [entry..]  every texture found in AFS0n (default all)
       tex.py ptx <file> <out.ptx>        port texture set (port/shims/host_asset.c): every picture
                                          as a flCreateTextureFromMemory thd, indexed data kept
       tex.py swizzle-test               self-check of the GS PSMT8/PSMT4 (un)swizzle

PTX (little-endian; written by ptx_pack, read by port_load_ptx):
  u32 'PTX1', u32 count, then per picture: u16 w, u16 h, u32 thd format, u32 pixel bytes,
  u32 clut bytes, pixels, clut (contiguous, as the thd CLUT follows the pixels), pad to 4.
  format = thd format: low nibble bytes/pixel (direct; for indexed, of the CLUT), 0x10 4-bit /
  0x20 8-bit indexed. 32-bit direct alpha is 0..255 (flCreateTextureFromMemory halves it);
  CLUT alpha stays PS2 (0x80 opaque). CLUTs are in index order (CSM1 swap undone), which is
  what host_draw.c's clut[idx] lookup expects."""
import os, struct, sys, zlib
sys.path.insert(0, os.path.dirname(__file__))
import melt as _melt

# ---------------------------------------------------------------- PNG writer
def _require(condition, message):
    """Keep safety/format checks active under python -O."""
    if not condition:
        raise ValueError(message)


def write_png(path, w, h, rgba):
    raw = b"".join(b"\0" + rgba[y * w * 4:(y + 1) * w * 4] for y in range(h))
    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(raw, 6)) + chunk(b"IEND", b""))

def a2(a):  # PS2 alpha: 0x80 = opaque
    return min(255, a * 2)

def color(d, o, bpp):
    if bpp == 16:
        v, = struct.unpack_from("<H", d, o)
        return bytes(((v & 31) * 255 // 31, (v >> 5 & 31) * 255 // 31, (v >> 10 & 31) * 255 // 31,
                      255 if v & 0x8000 else 0))
    if bpp == 24:
        return d[o:o + 3] + b"\xff"
    return d[o:o + 3] + bytes((a2(d[o + 3]),))

# ---------------------------------------------------------------- TIM2
def tim2_pictures(d):
    """Yield (width, height, rgba bytes, info str) for each picture."""
    _require(d[:4] == b"TIM2", d[:4])
    ver, fmt, n = struct.unpack_from("<BBH", d, 4)
    p = 0x80 if fmt else 0x10
    for i in range(n):
        (total, clut_sz, img_sz, hdr_sz, clut_n, pfmt, mips, clut_t, img_t,
         w, h) = struct.unpack_from("<IIIHHBBBBHH", d, p)
        img = p + hdr_sz
        clut = img + img_sz
        pal = []
        if clut_n:
            cbpp = {1: 16, 2: 24, 3: 32}[clut_t & 0x3F]
            n_ent = 16 if img_t == 4 else 256
            pal = [color(d, clut + k * cbpp // 8, cbpp) for k in range(min(clut_n, n_ent))]
            pal += [bytes(4)] * (n_ent - len(pal))  # short CLUT: transparent black, as tim2_thd pads
            if not clut_t & 0x80 and n_ent == 256:   # CSM1: swap index bits 3 and 4
                pal = [pal[(k & ~0x18) | (k & 8) << 1 | (k & 16) >> 1] for k in range(256)]
        out = bytearray()
        if img_t in (1, 2, 3):
            bpp = (16, 24, 32)[img_t - 1]
            for k in range(w * h):
                out += color(d, img + k * bpp // 8, bpp)
        elif img_t == 5:
            for k in range(w * h):
                out += pal[d[img + k]]
        elif img_t == 4:
            for k in range(w * h):
                b = d[img + k // 2]
                out += pal[(b >> 4) if k & 1 else (b & 15)]
        else:
            raise ValueError(f"TIM2 image type {img_t}")
        yield w, h, bytes(out), f"type{img_t} clut{clut_n}"
        p += total

def tim2_thd(d):
    """Yield (w, h, format, pixels, clut) per picture in thd form (see PTX above)."""
    _require(d[:4] == b"TIM2", d[:4])
    ver, fmt, n = struct.unpack_from("<BBH", d, 4)
    p = 0x80 if fmt else 0x10
    for i in range(n):
        (total, clut_sz, img_sz, hdr_sz, clut_n, pfmt, mips, clut_t, img_t,
         w, h) = struct.unpack_from("<IIIHHBBBBHH", d, p)
        img = p + hdr_sz
        clut = img + img_sz
        if img_t in (1, 2, 3):
            bpp = (2, 3, 4)[img_t - 1]
            px = bytearray(d[img:img + w * h * bpp])
            if bpp == 4:   # back to 0..255 so flPS2ConvertAlpha restores the stored value
                for k in range(3, len(px), 4):
                    px[k] = a2(px[k])
            yield w, h, bpp, bytes(px), b""
        elif img_t in (4, 5):
            cb = {1: 2, 2: 3, 3: 4}[clut_t & 0x3F]
            n_ent = 16 if img_t == 4 else 256
            ents = [d[clut + k * cb:clut + (k + 1) * cb] for k in range(min(clut_n, n_ent))]
            ents += [bytes(cb)] * (n_ent - len(ents))
            if not clut_t & 0x80 and n_ent == 256:   # CSM1: swap index bits 3 and 4
                ents = [ents[(k & ~0x18) | (k & 8) << 1 | (k & 16) >> 1] for k in range(256)]
            npx = w * h // 2 if img_t == 4 else w * h
            yield w, h, (0x10 if img_t == 4 else 0x20) | cb, bytes(d[img:img + npx]), b"".join(ents)
        else:
            raise ValueError(f"TIM2 image type {img_t}")
        p += total

def ptx_pack(pics):
    """pics: [(w, h, format, pixels, clut)] -> PTX bytes."""
    out = bytearray(struct.pack("<4sI", b"PTX1", len(pics)))
    for w, h, fmt, px, clut in pics:
        out += struct.pack("<HHIII", w, h, fmt, len(px), len(clut)) + px + clut
        out += bytes(-len(out) & 3)
    return bytes(out)

def thd_pictures(img):
    if img[:4] == b"TIM2":
        return list(tim2_thd(img))
    w, h, rgba = pic_image(img) if img[:4] == PIC_MAGIC else bmp_image(img)
    return [(w, h, 4, rgba, b"")]

# ---------------------------------------------------------------- Softimage PIC
def pic_image(d):
    _require(struct.unpack_from(">I", d)[0] == 0x5380F634, 'validation failed')
    w, h = struct.unpack_from(">HH", d, 0x5C)
    p, packets = 0x68, []
    while True:
        chained, size, ptype, chans = d[p:p + 4]
        packets.append((size, ptype, chans)); p += 4
        if not chained:
            break
    out = bytearray(b"\0\0\0\xff" * (w * h))
    for y in range(h):
        for size, ptype, chans in packets:
            idx = [i for i, bit in enumerate((0x80, 0x40, 0x20, 0x10)) if chans & bit]
            def put(x, px):
                for j, c in enumerate(idx):
                    out[(y * w + x) * 4 + c] = px[j]
            n = len(idx); x = 0
            while x < w:
                if ptype == 0:
                    put(x, d[p:p + n]); p += n; x += 1
                elif ptype == 1:
                    cnt = d[p]; px = d[p + 1:p + 1 + n]; p += 1 + n
                    for _ in range(cnt): put(x, px); x += 1
                else:
                    c = d[p]; p += 1
                    if c < 128:
                        for _ in range(c + 1): put(x, d[p:p + n]); p += n; x += 1
                    else:
                        cnt = struct.unpack_from(">H", d, p)[0] if c == 128 else c - 127
                        if c == 128: p += 2
                        px = d[p:p + n]; p += n
                        for _ in range(cnt): put(x, px); x += 1
    return w, h, bytes(out)

# ---------------------------------------------------------------- BMP (24 bpp)
def bmp_image(d):
    off, = struct.unpack_from("<I", d, 10)
    w, h, _, bpp = struct.unpack_from("<iiHH", d, 0x12)
    _require(bpp == 24, bpp)
    stride = (w * 3 + 3) & ~3
    out = bytearray()
    for y in range(abs(h)):
        row = off + (abs(h) - 1 - y if h > 0 else y) * stride
        for x in range(w):
            b, g, r = d[row + 3 * x:row + 3 * x + 3]
            out += bytes((r, g, b, 255))
    return w, abs(h), bytes(out)

# ---------------------------------------------------------------- GS swizzle (reference)
# flPS2Conv4_8_32 rearranges linear PSMT8/PSMT4 pixels so that uploading them as PSMCT32
# lands them correctly in GS memory. Needed only when reading raw VRAM dumps; kept here
# as the documented host equivalent of Conv8to32/Conv4to32.
def unswizzle8(buf, w, h):
    """Inverse of the PSMT8->PSMCT32 swizzle (the well-known GS PSMT8 layout)."""
    out = bytearray(w * h)
    for y in range(h):
        for x in range(w):
            block = (y & ~0xF) * w + (x & ~0xF) * 2
            swap = (((y + 2) >> 2) & 1) * 4
            posy = (((y & ~3) >> 1) + (y & 1)) & 7
            col = posy * w * 2 + ((x + swap) & 7) * 4
            byte = ((y >> 1) & 1) + ((x >> 2) & 2)
            out[y * w + x] = buf[block + col + byte]
    return bytes(out)

def swizzle8(buf, w, h):
    out = bytearray(w * h)
    for y in range(h):
        for x in range(w):
            block = (y & ~0xF) * w + (x & ~0xF) * 2
            swap = (((y + 2) >> 2) & 1) * 4
            posy = (((y & ~3) >> 1) + (y & 1)) & 7
            col = posy * w * 2 + ((x + swap) & 7) * 4
            byte = ((y >> 1) & 1) + ((x >> 2) & 2)
            out[block + col + byte] = buf[y * w + x]
    return bytes(out)

# ---------------------------------------------------------------- scanning
PIC_MAGIC = b"\x53\x80\xf6\x34"

def tim2_ok(d):
    """Plausible TIM2 header (the embedded search also hits stray 'TIM2' bytes)."""
    if len(d) < 0x40 or bytes(d[:4]) != b"TIM2":
        return False
    ver, fmt, n = struct.unpack_from("<BBH", d, 4)
    p = 0x80 if fmt else 0x10
    if ver not in (3, 4) or fmt > 1 or not 0 < n < 256 or p + 0x30 > len(d):
        return False
    total, clut_sz, img_sz, hdr_sz, clut_n, _, _, clut_t, img_t, w, h = \
        struct.unpack_from("<IIIHHBBBBHH", d, p)
    return (1 <= img_t <= 5 and 0 < w <= 2048 and 0 < h <= 2048 and hdr_sz >= 0x30
            and p + hdr_sz + img_sz + clut_sz <= len(d) and img_sz >= w * h * (4, 16, 24, 32, 4, 8)[img_t] // 8)

def is_image(d):
    return d[:4] == b"TIM2" or d[:4] == PIC_MAGIC or (d[:2] == b"BM" and len(d) > 0x36)

def try_melt(d):
    try:
        out = _melt.melt(d, limit=max(8 << 20, 16 * len(d)))
    except (struct.error, IndexError, ValueError):
        return None
    return out

def offset_table(d):
    if len(d) < 8:
        return None
    first, = struct.unpack_from("<I", d)
    if first < 4 or first % 4 or first > len(d) or first > 4 * 4096:
        return None
    offs = list(struct.unpack_from(f"<{first // 4}I", d))
    nz = [o for o in offs if o]
    if nz != sorted(nz) or nz[-1] >= len(d):
        return None
    return offs

def walk(d, name, depth=0):
    """Yield (name, image bytes) for every image inside blob d. Blobs with no
    recognised structure (sprite/model archives) are searched for embedded TIM2s,
    raw and after Meltw (whole-entry packed files)."""
    found = False
    for item in _walk(d, name, depth):
        found = True
        yield item
    if not found:
        for tag, blob in (("", d), ("m", try_melt(d))):
            if not blob:
                continue
            i = blob.find(b"TIM2")
            while i >= 0:
                if tim2_ok(memoryview(blob)[i:]):
                    yield f"{name}_{tag}{i:x}", blob[i:]
                i = blob.find(b"TIM2", i + 4)

def _walk(d, name, depth=0):
    if is_image(d):
        yield name, d
        return
    m = try_melt(d) if depth else None
    if m and is_image(m):
        yield name, m
        return
    if depth > 3:
        return
    offs = offset_table(d)
    if not offs:
        return
    nz = sorted(set(o for o in offs if o)) + [len(d)]
    for i, o in enumerate(offs):
        if o:
            end = nz[nz.index(o) + 1]
            yield from _walk(d[o:end], f"{name}_{i}", depth + 1)

def export(name, img, outdir):
    n = 0
    if img[:4] == b"TIM2":
        for k, (w, h, rgba, info) in enumerate(tim2_pictures(img)):
            write_png(f"{outdir}/{name}_{k}.png", w, h, rgba); n += 1
    elif img[:4] == PIC_MAGIC:
        w, h, rgba = pic_image(img); write_png(f"{outdir}/{name}.png", w, h, rgba); n += 1
    else:
        w, h, rgba = bmp_image(img); write_png(f"{outdir}/{name}.png", w, h, rgba); n += 1
    return n

def main(a):
    if a[0] == "png":
        os.makedirs(a[2], exist_ok=True)
        d = open(a[1], "rb").read()
        base = os.path.splitext(os.path.basename(a[1]))[0]
        print(sum(export(n, img, a[2]) for n, img in walk(d, base, 1)), "images")
    elif a[0] == "afs":
        import afs
        n = int(a[1]); os.makedirs(a[2], exist_ok=True)
        with open(f"disc/PS2/AFS{n:02d}.AFS", "rb") as f:
            _, cnt = struct.unpack("<4sI", f.read(8))
        ids = [int(x, 0) for x in a[3:]] or range(cnt)
        total = fail = 0
        for e in ids:
            d = afs.archive_entry(n, e)
            for name, img in walk(d, f"afs{n:02d}_{e:03d}"):
                try:
                    total += export(name, img, a[2])
                except Exception as ex:
                    fail += 1; print("FAIL", name, ex)
        print(total, "images,", fail, "failed")
    elif a[0] == "ptx":
        d = open(a[1], "rb").read()
        pics = [p for _, img in walk(d, "x", 1) for p in thd_pictures(img)]
        open(a[2], "wb").write(ptx_pack(pics))
        print(len(pics), "pictures ->", a[2])
    elif a[0] == "swizzle-test":
        import random
        buf = bytes(random.randrange(256) for _ in range(64 * 32))
        _require(unswizzle8(swizzle8(buf, 64, 32), 64, 32) == buf, 'validation failed')
        print("ok")

if __name__ == "__main__":
    main(sys.argv[1:])
