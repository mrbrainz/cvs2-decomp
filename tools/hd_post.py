#!/usr/bin/env python3
"""HD art pre/post-processing and validation (P132). Needs numpy and Pillow: run with the ComfyUI venv python.

process(job, upscalers) turns one coordinator job (source PNG, catalogue facts, recipe snapshot) into a candidate:
  pre ops   edge_bleed (fill transparent pixels with nearby colour so a model never sees a white matte),
            wrap_pad (tiled textures: pad by wrapping so the model sees the neighbours across the seam)
  method    nearest-index (sprite chars), lanczos (Pillow), seedvr2 (callable from hd_worker: local ComfyUI)
            command (P125 recipe packs: callable from hd_build_pack, runs the recipe's upscaler)
  post ops  wrap_crop, exact_scale, alpha_from_source, dematte, reindex, png_rgba, png_indexed
  checks    hard gates (a candidate failing one is not reviewable) and soft metrics/flags for review;
            text check (P136): words macOS Vision reads in the source must read the same in the candidate
Rules: docs/hd-pipeline.md "Validation"."""
import collections, difflib, hashlib, io, json, os, re, shutil, struct, subprocess, tempfile, time, zlib
import numpy as np
from PIL import Image

FORBIDDEN_CHUNKS = (b"gAMA", b"cHRM", b"iCCP", b"sRGB", b"sBIT", b"pHYs")
GREY = 128.0


# ------------------------------------------------------------------ PNG helpers
def png_chunks(data):
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("not a PNG")
    p, out = 8, []
    while p + 8 <= len(data):
        n, = struct.unpack(">I", data[p:p + 4]); t = data[p + 4:p + 8]
        out.append((t, data[p + 8:p + 8 + n])); p += 12 + n
        if t == b"IEND":
            break
    return out


def decode_rgba(data):
    return np.asarray(Image.open(io.BytesIO(data)).convert("RGBA"), dtype=np.uint8)


def encode_rgba(rgba, alpha=True):
    img = Image.fromarray(rgba if alpha else rgba[..., :3], "RGBA" if alpha else "RGB")
    buf = io.BytesIO(); img.save(buf, "PNG", optimize=False, compress_level=6)
    return buf.getvalue()


def encode_indexed(idx, palette):
    """4-bit colour type 3 PNG written directly: PLTE = the 16 original colours, tRNS = index 0 transparent."""
    h, w = idx.shape
    if idx.max(initial=0) > 15:
        raise ValueError("index above 15")
    rows = []
    for y in range(h):
        r = idx[y].astype(np.uint8)
        if w % 2:
            r = np.append(r, 0)
        rows.append(b"\0" + bytes((r[0::2] << 4) | r[1::2]))
    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    plte = b"".join(bytes(c[:3]) for c in palette)
    trns = bytes([0] + [255] * 15)
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 4, 3, 0, 0, 0)) + chunk(b"PLTE", plte)
            + chunk(b"tRNS", trns) + chunk(b"IDAT", zlib.compress(b"".join(rows), 9)) + chunk(b"IEND", b""))


def encode_palette(idx, palette, depth):
    """Colour type 3 PNG of a texture (P125), depth 4 or 8: PLTE and tRNS = the texture's own RGBA palette in order."""
    if idx.max(initial=0) >= len(palette) or len(palette) > 1 << depth:
        raise ValueError("index above the palette")
    h, w = idx.shape
    rows = np.zeros((h, 1 + (w * depth + 7) // 8), np.uint8)   # filter byte 0, then the packed row
    if depth == 8:
        rows[:, 1:] = idx
    else:
        rows[:, 1:] = idx[:, 0::2] << 4
        rows[:, 1:1 + w // 2] |= idx[:, 1::2]
    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, depth, 3, 0, 0, 0))
            + chunk(b"PLTE", b"".join(bytes(c[:3]) for c in palette)) + chunk(b"tRNS", bytes(c[3] for c in palette))
            + chunk(b"IDAT", zlib.compress(rows.tobytes(), 6)) + chunk(b"IEND", b""))


def decode_indexed(data):
    img = Image.open(io.BytesIO(data))
    if img.mode != "P":
        raise ValueError(f"mode {img.mode}, not indexed")
    return np.asarray(img, dtype=np.uint8)


# ------------------------------------------------------------------ array helpers
def shift(a, dy, dx, fill=0):
    out = np.full_like(a, fill)
    h, w = a.shape[:2]
    ys, yd = (slice(0, h - dy), slice(dy, h)) if dy >= 0 else (slice(-dy, h), slice(0, h + dy))
    xs, xd = (slice(0, w - dx), slice(dx, w)) if dx >= 0 else (slice(-dx, w), slice(0, w + dx))
    out[yd, xd] = a[ys, xs]
    return out


def dilate(mask, r):
    out = mask.copy()
    for _ in range(r):
        out = out | shift(out, 1, 0) | shift(out, -1, 0) | shift(out, 0, 1) | shift(out, 0, -1)
    return out


def erode(mask, r):
    return ~dilate(~mask, r)


def nearest(a, s):
    return np.repeat(np.repeat(a, s, axis=0), s, axis=1)


def box_down(a, s):
    h, w = a.shape[0] // s, a.shape[1] // s
    return a[:h * s, :w * s].reshape(h, s, w, s, *a.shape[2:]).mean(axis=(1, 3))


def lum(rgb):
    return rgb[..., 0] * 0.299 + rgb[..., 1] * 0.587 + rgb[..., 2] * 0.114


def pad_axes(a, px, axes):
    """a grown by px on every side: wrapped round along the axes it tiles in ("u" = x, "v" = y), edge-repeated else."""
    rest = ((0, 0),) * (a.ndim - 2)
    a = np.pad(a, ((px, px), (0, 0), *rest), mode="wrap" if "v" in axes else "edge")
    return np.pad(a, ((0, 0), (px, px), *rest), mode="wrap" if "u" in axes else "edge")


def tile_axes(job):
    """"", "u", "v" or "uv": the key's override `tiles` (true = uv), else the catalogue's `tile`."""
    t = job["recipe"]["override"].get("tiles")
    if t is None:
        t = job.get("tile")
    return {None: "", False: "", "none": "", True: "uv"}.get(t, t)


# ------------------------------------------------------------------ pre ops
def edge_bleed(rgba, px):
    """RGB with transparent pixels filled from opaque 4-neighbours, `px` rings out; the rest the mean colour."""
    rgb = rgba[..., :3].astype(np.float64)
    have = rgba[..., 3] > 0
    if have.all():
        return rgba[..., :3].copy()
    if not have.any():
        return np.full_like(rgba[..., :3], 128)
    mean = rgb[have].mean(axis=0)
    for _ in range(px):
        acc = np.zeros_like(rgb); n = np.zeros(have.shape)
        for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            m = shift(have, dy, dx, False)
            acc += shift(rgb, dy, dx) * m[..., None]; n += m
        new = ~have & (n > 0)
        rgb[new] = acc[new] / n[new][:, None]
        have = have | new
    rgb[~have] = mean
    return np.clip(np.rint(rgb), 0, 255).astype(np.uint8)


# ------------------------------------------------------------------ methods
def lanczos(rgb, s):
    h, w = rgb.shape[:2]
    return np.asarray(Image.fromarray(rgb, "RGB").resize((w * s, h * s), Image.LANCZOS), dtype=np.uint8)


# ------------------------------------------------------------------ post ops
def exact_scale(rgb, w, h, notes):
    if rgb.shape[1] == w and rgb.shape[0] == h:
        return rgb
    notes.append(f"exact_scale: {rgb.shape[1]}x{rgb.shape[0]} resized to {w}x{h}")
    return np.asarray(Image.fromarray(rgb, "RGB").resize((w, h), Image.LANCZOS), dtype=np.uint8)


def alpha_from_source(src_alpha, kind, s, mode="nearest"):
    """Binary sources: nearest 4x (edges stay on original pixel boundaries), or mode "smooth": Lanczos-upscaled
    alpha thresholded at half, still binary but without 4-pixel stair steps. Partial: bilinear, zero where the
    nearest-upscaled source is transparent and no opaque source pixel touches it."""
    if kind != "partial" and mode == "smooth":
        up = np.asarray(Image.fromarray(src_alpha, "L").resize((src_alpha.shape[1] * s, src_alpha.shape[0] * s),
                                                                Image.LANCZOS), dtype=np.uint8)
        hi = int(src_alpha.max())
        return np.where(up.astype(int) * 2 >= hi, hi, 0).astype(np.uint8)
    if kind == "partial":
        up = np.asarray(Image.fromarray(src_alpha, "L").resize((src_alpha.shape[1] * s, src_alpha.shape[0] * s),
                                                                Image.BILINEAR), dtype=np.uint8)
        allowed = dilate(nearest(src_alpha > 0, s), s // 2)
        return np.where(allowed, up, 0).astype(np.uint8)
    return nearest(src_alpha, s)


def dematte(rgba, ring, notes, threshold=24.0):
    """Edge pixels (opaque, within `ring` of transparency) brighter than the colour just inside them by more than
    `threshold` take that inner colour: removes the light matte a model leaves along transparent edges."""
    a = rgba[..., 3] > 0
    inner = erode(a, ring)
    edge = a & ~inner
    if not edge.any() or not inner.any():
        return rgba
    field = edge_bleed(np.dstack([rgba[..., :3], np.where(inner, 255, 0).astype(np.uint8)]), ring * 2 + 2)
    hot = edge & (lum(rgba[..., :3].astype(float)) > lum(field.astype(float)) + threshold)
    out = rgba.copy()
    out[hot, :3] = field[hot]
    notes.append(f"dematte: {int(hot.sum())} of {int(edge.sum())} edge pixels replaced")
    return out


def reindex(rgb, src_idx, palette, s):
    """Each output pixel takes the nearest palette colour among the non-zero indices in the 3x3 source neighbourhood
    of its source pixel (keeps palette-swap semantics: duplicate colours in palette 0 cannot swap meaning); index 0
    exactly where the source pixel is 0 (block level)."""
    pal = np.array([c[:3] for c in palette], dtype=np.float64)
    out_f = rgb.astype(np.float64)
    best = np.full(rgb.shape[:2], np.inf); pick = np.zeros(rgb.shape[:2], dtype=np.uint8)
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            cand = nearest(shift(src_idx, dy, dx, 0), s)
            d = ((out_f - pal[cand]) ** 2).sum(axis=2)
            d[cand == 0] = np.inf
            better = d < best
            best[better] = d[better]; pick[better] = cand[better]
    zero = nearest(src_idx == 0, s)
    centre = nearest(src_idx, s)
    pick = np.where(np.isinf(best), centre, pick)
    pick[zero] = 0
    return pick


def reindex_texture(rgba, src_idx, palette, s, clamp0=True, axes=""):
    """Palette indices for an upscaled texture (P125): each pixel takes the nearest palette colour (premultiplied
    RGBA, whole numbers) among the indices in the 3x3 source neighbourhood, the pixel's own first on a tie, round the
    edge along `axes`. clamp0: index 0 exactly where the source pixel is 0 (block level)."""
    def premultiply(c):
        c = c.astype(np.int64)
        return np.concatenate([c[..., :3] * c[..., 3:4], c[..., 3:4] * 255], axis=-1)
    pal, out = premultiply(np.array(palette)), premultiply(rgba)
    h, w = src_idx.shape
    around = pad_axes(src_idx, 1, axes)
    best = np.full(rgba.shape[:2], np.iinfo(np.int64).max); pick = nearest(src_idx, s)
    for dy, dx in sorted(((y, x) for y in (0, 1, 2) for x in (0, 1, 2)), key=lambda p: p != (1, 1)):
        cand = nearest(around[dy:dy + h, dx:dx + w], s)
        better = ((out - pal[cand]) ** 2).sum(axis=2)
        if clamp0:
            better[cand == 0] = np.iinfo(np.int64).max
        mask = better < best
        best[mask] = better[mask]; pick[mask] = cand[mask]
    if clamp0:
        pick[nearest(src_idx == 0, s)] = 0
    return pick


# ------------------------------------------------------------------ checks
def indexed_texture_hard(png, chunks, depth, job):
    """Hard failures of a colour type 3 texture: it must keep the original's palette, in order, with its alpha."""
    if "indices" not in job:
        return ["indexed PNG, but the job has no source indices"]
    d, pal = dict(chunks), job["palette"]
    if depth != (4 if job["format"] == "psmt4" else 8):
        return [f"bit depth {depth} for a {job['format']} texture"]
    if d.get(b"PLTE") != b"".join(bytes(c[:3]) for c in pal) or d.get(b"tRNS") != bytes(c[3] for c in pal):
        return ["PLTE/tRNS are not the original palette in order"]
    if any(o["op"] == "reindex" and o.get("index0", "clamp") == "clamp" for o in job["recipe"]["post"]):
        src_idx = np.frombuffer(job["indices"], dtype=np.uint8).reshape(job["h"], job["w"])
        if not np.array_equal(decode_indexed(png) == 0, nearest(src_idx == 0, job["recipe"]["scale"])):
            return ["index 0 differs from the source at block level"]
    return []


# ------------------------------------------------------------------ text check (P136)
OCR_SWIFT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "hd_ocr.swift")
OCR_CACHE = os.path.expanduser("~/Library/Caches/cvs2-hd/bin")
OCR_MIN_CONF = 0.5
WORD = re.compile(r"[A-Z0-9]{3,}")


class OcrUnavailable(Exception):
    pass


def ocr_binary():
    """The compiled tools/hd_ocr.swift for this machine (built once into the cache, keyed by the source hash)."""
    if os.environ.get("HD_OCR") == "0":
        raise OcrUnavailable("text check off (HD_OCR=0)")
    try:
        with open(OCR_SWIFT, "rb") as f:
            sha = hashlib.sha256(f.read()).hexdigest()[:12]
    except OSError as e:
        raise OcrUnavailable(f"no {OCR_SWIFT}: {e}")
    exe = os.path.join(OCR_CACHE, f"hd_ocr-{sha}")
    if os.path.exists(exe):
        return exe
    swiftc = shutil.which("swiftc")
    if not swiftc:
        raise OcrUnavailable("swiftc not found (Xcode command line tools)")
    os.makedirs(OCR_CACHE, exist_ok=True)
    tmp = f"{exe}.{os.getpid()}.tmp"
    r = subprocess.run([swiftc, "-O", OCR_SWIFT, "-o", tmp], capture_output=True, text=True, timeout=600)
    if r.returncode:
        raise OcrUnavailable(f"swiftc failed: {r.stderr[-300:]}")
    os.replace(tmp, exe)
    return exe


def ocr(images):
    """[[(text, confidence)] per image] for RGB uint8 arrays, read with macOS Vision (tools/hd_ocr.swift)."""
    exe = ocr_binary()
    with tempfile.TemporaryDirectory(prefix="hd_ocr") as d:
        paths = []
        for i, rgb in enumerate(images):
            paths.append(os.path.join(d, f"{i}.png")); Image.fromarray(rgb, "RGB").save(paths[-1])
        r = subprocess.run([exe, *paths], capture_output=True, text=True, timeout=300)
    if r.returncode:
        raise OcrUnavailable(f"hd_ocr exit {r.returncode}: {r.stderr[-300:]}")
    out = [json.loads(l) for l in r.stdout.splitlines() if l.strip()]
    if len(out) != len(images) or any("error" in o for o in out):
        raise OcrUnavailable(f"hd_ocr: {r.stdout[-300:]}")
    return [[(l["text"], l["conf"]) for l in o["lines"]] for o in out]


DICT = "/usr/share/dict/words"
_dict = None


def dictionary():
    """Upper-case English words by length ({} when the system word list is missing: then every change counts)."""
    global _dict
    if _dict is None:
        _dict = {}
        try:
            with open(DICT) as f:
                for w in f:
                    w = w.strip().upper()
                    _dict.setdefault(len(w), set()).add(w)
        except OSError:
            pass
    return _dict


def is_word(w):
    return w in dictionary().get(len(w), ())


def misspelt(w):
    """Not a word, but within a letter or two of one (5+ letters): what a damaged word reads like."""
    if len(w) < 5 or w.isdigit() or is_word(w):
        return False
    near = [x for n in (len(w) - 1, len(w), len(w) + 1) for x in dictionary().get(n, ())]
    return bool(difflib.get_close_matches(w, near, 1, 0.8))


def damaged(source_words, candidate_words):
    """Source words the candidate damaged, as "SOURCE>CANDIDATE" ("-" when nothing similar was read). A source
    word that is missing counts when it is a real word, or when its closest candidate reading is a misspelling of
    one; a candidate reading that is a real word is an improvement (low-resolution sources often read wrong), and
    codes or glyph rows that are neither are left alone (OCR noise)."""
    if not dictionary():
        return [f"{w}>?" for w in (collections.Counter(source_words) - collections.Counter(candidate_words)).elements()]
    out = []
    for w in (collections.Counter(source_words) - collections.Counter(candidate_words)).elements():
        c = (difflib.get_close_matches(w, candidate_words, 1, 0.6) or [None])[0]
        if c is not None and is_word(c):
            continue
        if is_word(w) or (c is not None and misspelt(c)):
            out.append(f"{w}>{c or '-'}" if c != w else f"{w}>(one fewer)")
    return sorted(out)


def words(lines):
    """Latin words of 3+ letters or digits from recognised lines (Japanese and short marks are not compared)."""
    return [w for t, c in lines if c >= OCR_MIN_CONF for w in WORD.findall(t.upper())]


def text_check(src, out, s, read=ocr):
    """{"words": n, "changed": [...]}: words read in the source (Lanczos-scaled to the candidate size, both over
    grey) that the candidate does not reproduce. None when the source has no readable Latin text."""
    def over_grey(rgba):
        rgba = rgba.astype(np.float64)
        if rgba.shape[2] == 3:
            return rgba.astype(np.uint8)
        a = rgba[..., 3:4] / 255.0
        return np.clip(np.rint(rgba[..., :3] * a + GREY * (1 - a)), 0, 255).astype(np.uint8)
    ref = lanczos(over_grey(src), s)
    lines_src, lines_out = read([ref, over_grey(out)])
    ws = words(lines_src)
    if not ws:
        return None
    return {"words": len(ws), "changed": damaged(ws, words(lines_out))}


def checks(png, job, notes=(), read_text=ocr, full=True):
    """{"hard": [...], "soft": {...}, "flags": [...]} for a candidate PNG against its job. full=False: hard checks only."""
    hard, soft, flags = [], {}, []
    s = job["recipe"]["scale"]; w, h = job["w"] * s, job["h"] * s
    try:
        chunks = png_chunks(png)
    except ValueError as e:
        return {"hard": [str(e)], "soft": {}, "flags": []}
    names = [t for t, _ in chunks]
    ihdr = dict(chunks)[b"IHDR"]
    ow, oh, depth, ctype = struct.unpack(">IIBB", ihdr[:10])
    soft["png"] = {"w": ow, "h": oh, "depth": depth, "ctype": ctype, "chunks": [t.decode() for t in names]}
    if (ow, oh) != (w, h):
        hard.append(f"size {ow}x{oh}, expected {w}x{h} ({s}x)")
    bad = [t.decode() for t in names if t in FORBIDDEN_CHUNKS]
    if bad:
        hard.append(f"colour/metadata chunks {bad} (PNG must carry plain sRGB-less 8-bit or indexed data)")
    if hard:
        return {"hard": hard, "soft": soft, "flags": flags}
    src = decode_rgba(job["source_png"])
    src_rgb = src[..., :3].astype(np.float64)
    if job["class"] == "char_sprite":
        pal = [tuple(c) for c in job["palette"]]
        d = dict(chunks)
        if ctype != 3 or depth != 4:
            hard.append(f"colour type {ctype} depth {depth}: sprite chars must be 4-bit indexed")
        elif d.get(b"PLTE") != b"".join(bytes(c[:3]) for c in pal):
            hard.append("PLTE is not the original 16-colour palette 0 in order")
        elif d.get(b"tRNS", b"")[:1] != b"\0" or any(x != 255 for x in d.get(b"tRNS", b"")[1:]):
            hard.append("tRNS must make index 0 (only) transparent")
        if hard:
            return {"hard": hard, "soft": soft, "flags": flags}
        idx = decode_indexed(png)
        src_idx = np.frombuffer(job["indices"], dtype=np.uint8).reshape(job["h"], job["w"])
        zero_src = nearest(src_idx == 0, s)
        if not np.array_equal(idx == 0, zero_src):
            n1 = int(((idx == 0) & ~zero_src).sum()); n2 = int((~(idx == 0) & zero_src).sum())
            hard.append(f"index 0 differs from the source at block level ({n1} new transparent, {n2} filled pixels)")
        up = nearest(src_idx, s)
        same = idx == up
        soft["index_match"] = round(float(same.mean()), 4)
        band = np.zeros_like(same); b = s
        band[:b, :] = band[-b:, :] = True; band[:, :b] = band[:, -b:] = True
        soft["border_index_match"] = round(float(same[band].mean()), 4)
        if soft["border_index_match"] < 0.9:
            flags.append(f"sprite_seam: border indices match the source on {soft['border_index_match']:.0%}")
        out = np.array(pal, dtype=np.uint8)[idx]
    else:
        if ctype == 3 and "indices" in job:
            hard += indexed_texture_hard(png, chunks, depth, job)
        out = decode_rgba(png)
        if job["alpha"] != "opaque":
            if ctype not in (4, 6) and not (ctype == 3 and "indices" in job):
                hard.append(f"colour type {ctype} has no alpha, the source has {job['alpha']} transparency")
            outside = (out[..., 3] > 0) & ~dilate(nearest(src[..., 3] > 0, s), s)
            if outside.any():
                hard.append(f"{int(outside.sum())} opaque pixels outside the source silhouette (+1 source pixel)")
        if hard:
            return {"hard": hard, "soft": soft, "flags": flags}
    if not full:
        return {"hard": hard, "soft": soft, "flags": flags}
    soft.update(metrics(src, out, s, job))
    if soft["shift_src_px"] >= 0.5:
        flags.append(f"shift_crop: best alignment shift {soft['shift_src_px']} source px")
    if soft["colour_drift"] > 12:
        flags.append(f"colour_drift: mean {soft['colour_drift']} levels after downscale")
    if soft.get("halo_delta", 0) > 12:
        flags.append(f"halo: edge ring {soft['halo_delta']} levels brighter than the source's")
    if soft.get("tile_seam_ratio", 0) > 1.5:
        flags.append(f"tile_seam: wrap edge difference {soft['tile_seam_ratio']}x the source's")
    if job["class"] != "char_sprite" and read_text is not None:
        try:
            t = text_check(src, out, s, read_text)
        except OcrUnavailable as e:
            soft["text"] = {"skipped": str(e)}
        else:
            if t is not None:
                soft["text"] = {"words": t["words"], "changed": len(t["changed"])}
                if t["changed"]:
                    shown = ", ".join(t["changed"][:8]) + (" ..." if len(t["changed"]) > 8 else "")
                    flags.append(f"text_damage: {len(t['changed'])} of {t['words']} words read in the source damaged ({shown})")
    return {"hard": hard, "soft": soft, "flags": flags}


def metrics(src, out, s, job):
    m = {}
    a_src = src[..., 3] > 0
    o = out.astype(np.float64)
    a_out = o[..., 3] / 255.0 if o.shape[2] == 4 else np.ones(o.shape[:2])
    # alignment at half-source-pixel resolution: brightness over grey so transparency counts (as the gallery)
    def over_grey(rgb, a):
        return lum(rgb) * a + GREY * (1 - a)
    half = max(1, s // 2)
    so = nearest(over_grey(src[..., :3].astype(np.float64), src[..., 3] / 255.0), 2)
    oo = box_down(over_grey(o[..., :3], a_out), half)
    so, oo = so[:oo.shape[0], :oo.shape[1]], oo[:so.shape[0], :so.shape[1]]
    best = (-2.0, 0, 0)
    for dy in range(-4, 5):
        for dx in range(-4, 5):
            a = shift(oo, dy, dx, GREY)
            sa, sb = so - so.mean(), a - a.mean()
            den = np.sqrt((sa * sa).sum() * (sb * sb).sum())
            c = float((sa * sb).sum() / den) if den else 1.0
            if c > best[0] + 1e-9 or (abs(c - best[0]) <= 1e-9 and dx * dx + dy * dy < best[1] ** 2 + best[2] ** 2):
                best = (c, dx, dy)
    m["shift_src_px"] = round(float(np.hypot(best[1], best[2]) / 2), 2)
    m["corr"] = round(best[0], 4)
    down = box_down(o[..., :3], s)
    if a_src.any():
        m["colour_drift"] = round(float(np.abs(down - src[..., :3])[a_src].mean()), 2)
    else:
        m["colour_drift"] = 0.0
    if not a_src.all() and a_src.any() and o.shape[2] == 4:
        def ring_delta(rgb, a, r):
            edge = a & ~erode(a, r); inner = erode(a, r) & ~erode(a, 2 * r)
            if not edge.any() or not inner.any():
                return 0.0
            l = lum(rgb)
            return float(l[edge].mean() - l[inner].mean())
        up = nearest(src[..., :3].astype(np.float64), s)
        m["halo_delta"] = round(ring_delta(o[..., :3], o[..., 3] > 0, 3) - ring_delta(up, nearest(a_src, s), 3), 2)
    if job["recipe"]["override"].get("tiles"):
        def wrap(rgb):
            return (np.abs(rgb[:, 0] - rgb[:, -1]).mean() + np.abs(rgb[0] - rgb[-1]).mean()) / 2
        ref = wrap(nearest(src[..., :3].astype(np.float64), s))
        m["tile_seam_ratio"] = round(float(wrap(o[..., :3]) / max(ref, 1.0)), 3)
    return m


# ------------------------------------------------------------------ the whole job
def process(job, upscalers, full=True):
    """Run one job. upscalers: {"seedvr2": fn(rgb uint8 HxWx3, recipe) -> rgb uint8}. Returns (raw png bytes,
    post png bytes, meta dict); full=False: hard checks only. Raises on a hard processing error (the worker reports it as a failure)."""
    rc = job["recipe"]; s = rc["scale"]; notes = []; t0 = time.monotonic(); times = {}
    src = decode_rgba(job["source_png"])
    if src.shape[:2] != (job["h"], job["w"]):
        raise ValueError(f"source PNG {src.shape[1]}x{src.shape[0]}, catalogue {job['w']}x{job['h']}")
    pad, axes = 0, None   # axes: set by wrap_pad with `axes` (P125), then alpha and indices wrap too
    if rc["method"] == "nearest-index":
        if job["class"] != "char_sprite":
            raise ValueError("nearest-index is for sprite chars")
        src_idx = np.frombuffer(job["indices"], dtype=np.uint8).reshape(job["h"], job["w"])
        idx = nearest(src_idx, s)
        raw = post = encode_indexed(idx, job["palette"])
        times["method"] = time.monotonic() - t0
    else:
        work = src
        for op in rc["pre"]:
            if op["op"] == "wrap_pad":
                if "axes" in op:
                    axes = tile_axes(job) if op["axes"] == "source" else op["axes"]
                    if not axes:
                        continue   # does not tile: opposite edges must not bleed into each other
                pad = op["px"]; work = pad_axes(work, pad, axes or "uv")
            elif op["op"] == "edge_bleed":
                work = np.dstack([edge_bleed(work, op["px"]), np.full(work.shape[:2], 255, np.uint8)])
        rgb = work[..., :3].copy()
        times["pre"] = time.monotonic() - t0; t1 = time.monotonic()
        if rc["method"] == "lanczos":
            up = lanczos(rgb, s)
        elif rc["method"] in upscalers:
            up = upscalers[rc["method"]](rgb, rc)
        else:
            raise ValueError(f"no upscaler for method {rc['method']} on this worker")
        times["method"] = time.monotonic() - t1; t2 = time.monotonic()
        raw = encode_rgba(up, alpha=False)
        out_rgba = None; idx = None
        for op in rc["post"]:
            k = op["op"]
            if k == "wrap_crop":
                up = exact_scale(up, (job["w"] + 2 * pad) * s, (job["h"] + 2 * pad) * s, notes)
                p = pad * s; up = up[p:up.shape[0] - p, p:up.shape[1] - p]
            elif k == "exact_scale":
                up = exact_scale(up, job["w"] * s, job["h"] * s, notes)
            elif k == "alpha_from_source":
                kind = job["alpha"] if job["class"] != "char_sprite" else "binary"
                if axes:
                    p = pad * s
                    a = alpha_from_source(pad_axes(src[..., 3], pad, axes), kind, s, op.get("mode", "nearest"))[p:-p, p:-p]
                else:
                    a = alpha_from_source(src[..., 3], kind, s, op.get("mode", "nearest"))
                out_rgba = np.dstack([up, a])
            elif k == "dematte":
                out_rgba = dematte(out_rgba if out_rgba is not None else np.dstack([up, np.full(up.shape[:2], 255, np.uint8)]),
                                   op["ring"], notes)
            elif k == "reindex":
                src_idx = np.frombuffer(job["indices"], dtype=np.uint8).reshape(job["h"], job["w"])
                if job["class"] == "char_sprite":
                    idx = reindex(up, src_idx, job["palette"], s)
                else:
                    idx = reindex_texture(out_rgba, src_idx, job["palette"], s, op.get("index0", "clamp") == "clamp", axes or "")
            elif k == "png_indexed":
                post = (encode_indexed(idx, job["palette"]) if job["class"] == "char_sprite" else
                        encode_palette(idx, job["palette"], 4 if job["format"] == "psmt4" else 8))
            elif k == "png_rgba":
                rgba = out_rgba if out_rgba is not None else np.dstack([up, np.full(up.shape[:2], 255, np.uint8)])
                post = encode_rgba(rgba, alpha=job["alpha"] != "opaque")
        times["post"] = time.monotonic() - t2
    t3 = time.monotonic()
    result = checks(post, job, notes, full=full)
    times["checks"] = time.monotonic() - t3
    meta = {"notes": notes, "checks": result, "seconds": {k: round(v, 3) for k, v in times.items()},
            "raw_sha256": hashlib.sha256(raw).hexdigest(), "post_sha256": hashlib.sha256(post).hexdigest()}
    return raw, post, meta
