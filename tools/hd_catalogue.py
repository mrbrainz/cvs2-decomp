#!/usr/bin/env python3
"""HD art catalogue (P113): every replaceable image on the disc with a stable key and a usage class.

Usage: hd_catalogue.py build [--out assets/hd/catalogue.json] [--jobs N]   read disc/ (needs the ELF + AFS02)
       hd_catalogue.py check [catalogue] [--exports assets]               every key has its export PNG at its size
       hd_catalogue.py diff A B                                           key/hash stability between two catalogues
       hd_catalogue.py counts [catalogue]                                 per-class counts (docs/assets.md table)

Keys (docs/hd-art-gallery.md "Catalogue keys"). A key is the export path under assets/ without ".png",
which is also the HD pack path under assets/hd/pack/ (same relative key):
  tex/afs02_EEE[_i..][_[m]HEX]_P   TIM2 picture P of AFS02 entry EEE; `_i` = part i of an offset-table
                                    container (tex.py walk, nested), `_HEX` / `_mHEX` = TIM2 found at byte
                                    offset HEX of the raw / Meltw-unpacked blob (embedded search).
  tex/FONT8_8_0                    the disc root FONT8_8.TM2 (tex.py png names it so).
  ss/SET/chars/NNNN_WxH            char NNNN of the sprite set in AFS02 entry SET (ss.py dump).
Keys are a function of the disc bytes only (entry index, container offsets, picture/char index), so
every copy of SLUS-20246 yields the same keys. `sha256` is over the original picture bytes (TIM2:
the picture block, header + pixels + CLUT; char: W/8, H/8 then the decoded 4bpp index rows), so a
pack can verify it is applied to the same source. Another release (CvS2 Pro, P131) gets different
hashes and must be mapped explicitly.

Classes come from the loaders (addresses in CLASS_EVIDENCE / texture_class). `other` = no loader in
the game reaches it; such textures carry `unused: true` (P133, UNUSED_TWIN).
`wrap` (textures and sprite sets) is the GS CLAMP mode of the draw (WRAP_EVIDENCE); unused textures have none.
`tile` ("none", "u", "v", "uv") says which way the models drawn with a texture run its ST across a texture
edge, from the model files alone. `scroll` (P221) lists the objects ("function 0xSTORE") that move the ST of a
texture at run time: disp_flags 0x4000 adds +0x100/+0x104 (draw_work_model_atrb 0x13DC20; sites in hd_scroll.py).
Some scroll, some pick an atlas cell. A texture surely never shows past its edge only if `tile` is "none" and it has no `scroll`.
No `tile` = no model names the texture (2D sprites, portraits). Output is disc-derived: assets/hd/ stays gitignored."""
import argparse, hashlib, json, math, os, struct, sys
from concurrent.futures import ProcessPoolExecutor
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import afs, clay, hd_scroll, ss, tex

ELF = "disc/SLUS_202.46"
FONT = "disc/FONT8_8.TM2"
OUT = "assets/hd/catalogue.json"
VERSION = 3   # 2: unused, wrap, tile (P133); 3: scroll (P221)

PL_PAK_TBL = 0x3CC150      # u16[48]: sprite set file per chr_id (load_player 0x199140)
STG_BIN_ENG = 0x38A540     # u16[11][2]: stage files per stage_type (load_sub 0x140A10 case 0)
LOAD_FILE_ENG = 0x38A790   # u16[0x44][2]: files per load id (load_sub default / load_set 0x141230)
FACE_BASE = 0x11           # load_player_face 0x1996F0: LoadBin(face + 0x11)
FACE_VARIANT_CHR = (0x08, 0x09, 0x12, 0x19, 0x23, 0x2F)   # demo_face_lr_check 0x199400: faces 0x60 + 2k (+1)

# chr_id -> (code, US name): up_name 0x38AE30 (tools/framedata.py NAMES carries the per-name evidence).
NAMES = [("RYU", "Ryu"), ("KEN", "Ken"), ("CHU", "Chun-Li"), ("GUI", "Guile"), ("ZAN", "Zangief"),
         ("DHA", "Dhalsim"), ("HON", "E. Honda"), ("BLA", "Blanka"), ("BAL", "Vega (claw)"),
         ("SAG", "Sagat"), ("VEG", "M. Bison (dictator)"), ("SAK", "Sakura"), ("CAM", "Cammy"),
         ("GOU", "Akuma"), ("MOR", "Morrigan"), ("RY2", "Evil Ryu"), ("KYO", "Kyo"), ("IOR", "Iori"),
         ("TER", "Terry"), ("RYO", "Ryo"), ("MAI", "Mai"), ("KIM", "Kim"), ("GEE", "Geese"),
         ("YAM", "Yamazaki"), ("RAI", "Raiden"), ("RUG", "Rugal"), ("VIC", "Vice"), ("BEN", "Benimaru"),
         ("YUR", "Yuri"), ("KIN", "King"), ("NAK", "Nakoruru"), ("IO2", "Orochi Iori"),
         ("BIS", "Balrog (boxer)"), ("DAN", "Dan"), ("JOE", "Joe"), ("EAG", "Eagle"), ("MAK", "Maki"),
         ("KSK", "Kyosuke"), ("ATH", "Athena"), ("CHA", "Chang"), ("TOD", "Todoh"), ("ROK", "Rock"),
         ("HIB", "Hibiki"), ("HAO", "Haohmaru"), ("YUN", "Yun"), ("SGK", "Shin Akuma"),
         ("GOD", "Ocean/God Rugal"), ("ROL", "Rolento")]

CLASSES = ("char_sprite", "effect", "hud_font", "portrait", "menu", "stage", "other")
CLASS_EVIDENCE = {
    "char_sprite": "AFS02 349 + 3*chr_id = pl_pak_tbl 0x3CC150 -> load_player 0x199140 -> load_tex_player "
                   "0x1407B0 -> flMeltTransChangeData -> flCreateSSHandle. Shells and effects that use "
                   "sprites draw from their owner's set (flMeltTrans 0x1452F0 with pl_mt[slot], cptrans_sub "
                   "0x13DF90), so they are in these sets too; which chars they use is not separated here.",
    "effect": "load id 2 (AFS02 297/298) -> load_set 0x141230 case 2 -> load_tex_effect 0x1414E0 "
              "(AR_set_effect_model: shared 3D fight effects).",
    "hud_font": "fight-time load ids 1, 0xB and 0x41 from body_load 0x191D90 (load_tex_dm04 0x141B00 builds the "
                "life-bar faces, 0xB load_arc_texture 0x142420); AFS02 0 = SysFont, CS_InitLoad 0x13C410.",
    "portrait": "AFS02 17..124 = load_player_face 0x1996F0 LoadBin(face + 0x11); face = chr_id (facing left), "
                "chr_id + 0x30 (facing right), 0x60..0x6B variants (demo_face_lr_check 0x199400).",
    "menu": "load_file_eng 0x38A790 ids loaded by menu / mode screens (select, win, continue, options, demo, "
            "staff, network ...), plus load_sub 0x140A10 fixed files 225, 229, 253..264.",
    "stage": "stg_bin_eng 0x38A540 (AFS02 491..517) -> load_sub 0x140A10 case 0, load_set case 0 load_tex_stage.",
    "other": "unused: AFS02 is read only by LoadBin 0x13C5C0 / LoadBinReq 0x13C700, and no call site in the ELF can "
             "pass these entries (docs/assets.md \"HD art catalogue\"); the ELF does not hold the name FONT8_8.TM2.",
}
WRAP_EVIDENCE = {
    "repeat": "flPS2Set_TEX0_CLAMP_Register 0x127ED0 writes CLAMP = REPEAT unless flSystemRenderOperation has a bit of "
              "0x60000; only flSetRenderState 0x126A10 state 0x62 sets one, and none of its call sites passes 0x62.",
    "region_clamp": "flTransSS draws each sprite tile with CLAMP REGION_CLAMP to that tile (port/FLIB.md \"Sprite sets\").",
}
HUD_IDS = (0x01, 0x0B, 0x41)
EFFECT_IDS = (0x02,)
LOAD_SUB_FIXED = {0xE1: 0x03, 0xE5: 0x04, 0xEE: 0x01, **{e: 0x22 for e in range(0xFD, 0x109)}}
INIT_FONT = 0              # CS_InitLoad 0x13C410: LoadBin(0) -> SysFont
LOAD_IDS_DEAD = (0x35, 0x36, 0x37)   # in load_file_eng, but load_sub / load_req / load_set have no case (default hangs)
LOAD_MODEL_FIXED = {0x01: 0xEE}      # load_sub case 1 reads model 238, not the table's 239
# Unused entry -> the loaded entry it is an alternate of (other-region text: 10 has the Japanese subtitle, 11 the US one).
# The archives of each pair have the same record table (sizes and order); most share part of their pictures.
UNUSED_TWIN = {1: 0, 10: 11, 195: 193, 200: 198, 203: 201, 227: 224, 231: 228, 234: 232, 237: 235, 243: 241, 246: 244,
               275: 273, 292: 290, 494: 513, 496: 514, 500: 515, 502: 516, 506: 517}
TIM2_FORMATS = {1: "rgb16", 2: "rgb24", 3: "rgba32", 4: "psmt4", 5: "psmt8"}


# ------------------------------------------------------------------ ELF tables
def elf_reader(path=ELF):
    d = open(path, "rb").read()
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", d, 0x2A)
    segs = []
    for i in range(phnum):
        _, off, vaddr, _, filesz, *_ = struct.unpack_from("<8I", d, phoff + i * phentsize)
        segs.append((vaddr, off, filesz))
    def u16(addr):
        for vaddr, off, filesz in segs:
            if vaddr <= addr < vaddr + filesz:
                return struct.unpack_from("<H", d, off + addr - vaddr)[0]
        raise ValueError(f"0x{addr:X} not in a loaded segment")
    return d, u16


def tables(u16):
    """Loader tables read from the ELF: sprite set per chr_id, stage files, files per load id."""
    pak = [u16(PL_PAK_TBL + 2 * i) for i in range(len(NAMES))]
    stage = {u16(STG_BIN_ENG + 2 * i) for i in range(22)}
    load_ids = {}
    for i in range(0x44):
        if i in LOAD_IDS_DEAD:
            continue
        for k in (0, 1):
            e = u16(LOAD_FILE_ENG + 4 * i + 2 * k)
            if e:
                load_ids.setdefault(e, i)
    for e, i in LOAD_SUB_FIXED.items():
        load_ids.setdefault(e, i)
    return pak, stage, load_ids


def model_pairs(u16):
    """(model entry, texture archive entry) of every loadable stage and load id (load_tex_stage 0x141430,
    load_nml_texture 0x142480: the first file of a pair is the model, the second its textures)."""
    pairs = {(u16(STG_BIN_ENG + 4 * i), u16(STG_BIN_ENG + 4 * i + 2)) for i in range(11)}
    for i in range(1, 0x44):
        model, arc = u16(LOAD_FILE_ENG + 4 * i), u16(LOAD_FILE_ENG + 4 * i + 2)
        if arc and i not in LOAD_IDS_DEAD:
            pairs.add((LOAD_MODEL_FIXED.get(i, model), arc))
    return sorted(pairs)


def load_pair(u16, where):
    """(model entry, texture archive entry) of a load id, or of "stN" = stage_type N."""
    if isinstance(where, str):
        a = STG_BIN_ENG + 4 * int(where[2:])
        return u16(a), u16(a + 2)
    a = LOAD_FILE_ENG + 4 * where
    return LOAD_MODEL_FIXED.get(where, u16(a)), u16(a + 2)


def texture_class(entry, stage, load_ids):
    """(class, evidence note) for a TIM2 found in AFS02 entry `entry`."""
    if FACE_BASE <= entry < FACE_BASE + 0x6C:
        return "portrait", f"face 0x{entry - FACE_BASE:02X}"
    if entry in stage:
        return "stage", "stg_bin_eng"
    i = load_ids.get(entry)
    if entry == INIT_FONT:
        return "hud_font", "CS_InitLoad SysFont"
    if i is None:
        twin = UNUSED_TWIN.get(entry)
        return "other", "unused: no loader" + (f" (alternate of {twin})" if twin is not None else "")
    if i in EFFECT_IDS:
        return "effect", f"load id 0x{i:02X}"
    if i in HUD_IDS:
        return "hud_font", f"load id 0x{i:02X}"
    return "menu", f"load id 0x{i:02X}"


def face_chr(face):
    """chr_id and facing for a portrait face index (demo_face_lr_check 0x199400); variants keep their slot."""
    if face < 0x60:
        return face % 0x30, ("left", "right")[face // 0x30]
    return FACE_VARIANT_CHR[(face - 0x60) // 2], f"variant {(face - 0x60) % 2}"


# ------------------------------------------------------------------ TIM2 pictures
def tim2_records(img):
    """(pic index, w, h, format, clut colours, alpha kind, sha256 of the picture block) per TIM2 picture."""
    ver, fmt, n = struct.unpack_from("<BBH", img, 4)
    p = 0x80 if fmt else 0x10
    out = []
    for k, (w, h, rgba, _) in enumerate(tex.tim2_pictures(img)):
        total, _, _, _, clut_n, _, _, clut_t, img_t = struct.unpack_from("<IIIHHBBBB", img, p)
        alphas = set(rgba[3::4])
        alpha = "opaque" if alphas == {255} else "binary" if alphas <= {0, 255} else "partial"
        out.append((k, w, h, TIM2_FORMATS[img_t], clut_n if img_t in (4, 5) else 0, alpha,
                    hashlib.sha256(bytes(img[p:p + total])).hexdigest()))
        p += total
    return out


def texture_items(entry, d, stage, load_ids, name=None):
    items = []
    cls, note = ("other", "unused: name not in the ELF") if entry is None else texture_class(entry, stage, load_ids)
    for stem, img in tex.walk(d, name or f"afs02_{entry:03d}", 0 if entry is not None else 1):
        if bytes(img[:4]) != b"TIM2":
            continue   # PIC/BMP: none on this disc (docs/assets.md); tex.py exports them, the catalogue would need a format
        for k, w, h, fmt, clut, alpha, sha in tim2_records(img):
            it = {"key": f"tex/{stem}_{k}", "entry": entry, "w": w, "h": h, "format": fmt, "clut": clut,
                  "alpha": alpha, "class": cls, "evidence": note, "sha256": sha}
            it.update({"unused": True} if cls == "other" else {"wrap": "repeat"})
            if cls == "portrait":
                chr_id, facing = face_chr(entry - FACE_BASE)
                it.update(chr_id=chr_id, code=NAMES[chr_id][0], facing=facing)
            items.append(it)
    return items


# ------------------------------------------------------------------ model ST (which textures tile)
def material_textures(d):
    """Texture record index per AMO material; a material with no texture gets record 0, as in plAMOSetMaterialData."""
    return [max(m["texture"], 0) for m in clay.parse(d)["materials"]]


def crosses(lo, hi, eps):
    """True if lo..hi runs over a whole number by more than eps on both sides (the texture edge is inside the mesh)."""
    return math.floor(lo + eps) + 1 < hi - eps


def archive_records(blob):
    """(width, height, TIM2 offset) per 16-byte record of a texture archive, ended by width <= 0 (AR_load_texture_memory)."""
    out = []
    for p in range(0, len(blob) - 15, 16):
        w, h, _, off = struct.unpack_from("<hhII", blob, p)
        if w <= 0:
            break
        out.append((w, h, off))
    return out


def model_tiles(d, records):
    """{record index: set of "u"/"v"} for the textures the meshes of model file d draw with."""
    texs, out = material_textures(d), {}
    for m in clay.parse(d)["models"]:
        if m["kind"] != 2:
            continue
        _, _, st, prims, matlist, primmat = clay.mesh(d, m)
        if not st:
            continue
        used = {}
        for a, b, c, mat in clay.triangles(prims, matlist, primmat):
            if mat < len(texs):
                used.setdefault(texs[mat], set()).update((a, b, c))
        for t, idx in used.items():
            if t >= len(records):
                continue
            axes = out.setdefault(t, set())
            for k, axis in enumerate("uv"):
                vals = [st[i][k] for i in idx]
                if crosses(min(vals), max(vals), 1 / records[t][k]):
                    axes.add(axis)
    return out


def archive_keys(arc, raw, by_key):
    """(records, catalogue key per record) of texture archive entry arc, plain or Meltw-packed."""
    tag, blob = "", raw
    if not any(f"tex/afs02_{arc:03d}_{off:x}_0" in by_key for _, _, off in archive_records(raw)):
        tag, blob = "m", tex.try_melt(raw) or b""
    records = archive_records(blob)
    return records, [f"tex/afs02_{arc:03d}_{tag}{off:x}_0" for _, _, off in records]


def add_tiles(textures, pairs, read):
    """Set `tile` on the pictures of each (model, archive) pair; read(entry) -> bytes."""
    by_key, found = {t["key"]: t for t in textures}, {}
    for model, arc in pairs:
        records, keys = archive_keys(arc, read(arc), by_key)
        for t, axes in model_tiles(read(model), records).items():
            if keys[t] in by_key:   # no key: an empty slot the loader fills with a portrait
                found.setdefault(keys[t], set()).update(axes)
    for key, axes in found.items():
        by_key[key]["tile"] = "".join(sorted(axes)) or "none"


def add_scroll(textures, sites, u16, read):
    """Set `scroll` on every picture a disp_flags 0x4000 object draws (hd_scroll.SITES); read(entry) -> bytes.
    Raises if a site's model or texture cannot be named: no scroller may be dropped silently."""
    by_key, found = {t["key"]: t for t in textures}, {}
    elf = lambda addr, n: bytes(u16(a & ~1) >> 8 * (a & 1) & 0xFF for a in range(addr, addr + n))
    for site in sites:
        name, store, places, _ = site
        for where in places:
            model, arc = load_pair(u16, where)
            d, (_, keys) = read(model), archive_keys(arc, read(arc), by_key)
            texs, meshes = material_textures(d), clay.parse(d)["models"]
            for model_id in hd_scroll.site_models(site, elf):
                for m in hd_scroll.scrolled_meshes(d, model_id):
                    _, _, _, prims, matlist, primmat = clay.mesh(d, meshes[m])
                    for mat in {t[3] for t in clay.triangles(prims, matlist, primmat)}:
                        t = texs[mat]
                        if t >= len(keys) or keys[t] not in by_key:
                            raise ValueError(f"{name} {store:#x}: AFS02 {arc} record {t} is not in the catalogue")
                        found.setdefault(keys[t], set()).add(f"{name} 0x{store:X}")
    for key, who in found.items():
        by_key[key]["scroll"] = sorted(who)


# ------------------------------------------------------------------ sprite sets
def sprite_set(args):
    chr_id, entry = args
    d = afs.entry(entry)
    if not ss.plausible(d):
        raise ValueError(f"AFS02 {entry} (chr {chr_id}) is not a sprite set")
    sz, = struct.unpack_from("<I", d, 0x14)
    nc, nf = ss.counts(d)
    chars, skipped = [], []
    for k in range(nc):
        try:
            _, _, w, h, img = ss.char_index(d, k)
        except (ss.BadChar, struct.error) as e:
            skipped.append(f"char {k}: {e}")
            continue
        sha = hashlib.sha256(bytes((w // 8, h // 8)) + img).hexdigest()
        chars.append({"key": f"ss/{entry}/chars/{k:04d}_{w}x{h}", "w": w, "h": h, "sha256": sha})
    code, name = NAMES[chr_id]
    return {"set": entry, "chr_id": chr_id, "code": code, "name": name, "class": "char_sprite",
            "evidence": f"pl_pak_tbl[{chr_id}] at 0x{PL_PAK_TBL + 2 * chr_id:X} = {entry}",
            "format": "psmt4", "palettes": 16, "wrap": "region_clamp",
            "palette_sha256": hashlib.sha256(bytes(d[sz:sz + 0x200])).hexdigest(),
            "char_count": nc, "frame_count": nf, "skipped": skipped, "chars": chars}


# ------------------------------------------------------------------ build / check / diff
def counts(cat):
    out = {c: {"images": 0, "unique": set()} for c in CLASSES}
    for t in cat["textures"]:
        out[t["class"]]["images"] += 1; out[t["class"]]["unique"].add(t["sha256"])
    for s in cat["sprite_sets"]:
        for c in s["chars"]:
            out[s["class"]]["images"] += 1; out[s["class"]]["unique"].add(c["sha256"])
    return {c: {"images": v["images"], "unique": len(v["unique"])} for c, v in out.items()}


def build(jobs=None, elf=ELF, font=FONT):
    elf_bytes, u16 = elf_reader(elf)
    pak, stage, load_ids = tables(u16)
    textures = []
    for e in range(afs.count(2)):
        textures += texture_items(e, afs.archive_entry(2, e), stage, load_ids)
    add_tiles(textures, model_pairs(u16), lambda e: afs.archive_entry(2, e))
    add_scroll(textures, hd_scroll.SITES, u16, lambda e: afs.archive_entry(2, e))
    if os.path.exists(font):
        textures += texture_items(None, open(font, "rb").read(), stage, load_ids, "FONT8_8")
    with ProcessPoolExecutor(jobs) as pool:
        sets = list(pool.map(sprite_set, enumerate(pak)))
    keys = [t["key"] for t in textures] + [c["key"] for s in sets for c in s["chars"]]
    if len(keys) != len(set(keys)):
        raise ValueError("duplicate catalogue keys")
    cat = {"version": VERSION, "scale_note": "keys only; scale and file rules: assets/hd/SPEC.md (P115)",
           "disc": {"elf": os.path.basename(elf), "elf_sha256": hashlib.sha256(elf_bytes).hexdigest(),
                    "afs02_entries": afs.count(2)},
           "classes": CLASS_EVIDENCE, "wraps": WRAP_EVIDENCE, "textures": textures, "sprite_sets": sets}
    cat["counts"] = counts(cat)
    return cat


def write(cat, path):
    """One item per line so two catalogues diff readably."""
    os.makedirs(os.path.dirname(path) or ".", exist_ok=True)
    tmp = path + ".tmp"
    with open(tmp, "w") as f:
        head = {k: v for k, v in cat.items() if k not in ("textures", "sprite_sets")}
        f.write("{\n" + ",\n".join(f"{json.dumps(k)}: {json.dumps(v)}" for k, v in head.items()))
        f.write(',\n"textures": [\n' + ",\n".join(json.dumps(t) for t in cat["textures"]) + "\n]")
        f.write(',\n"sprite_sets": [\n')
        for i, s in enumerate(cat["sprite_sets"]):
            meta = {k: v for k, v in s.items() if k != "chars"}
            f.write(json.dumps(meta)[:-1] + ', "chars": [\n' + ",\n".join(json.dumps(c) for c in s["chars"]) + "\n]}")
            f.write(",\n" if i + 1 < len(cat["sprite_sets"]) else "\n")
        f.write("]\n}\n")
    os.replace(tmp, path)


def load(path):
    with open(path) as f:
        return json.load(f)


def png_size(path):
    with open(path, "rb") as f:
        head = f.read(24)
    if head[:8] != b"\x89PNG\r\n\x1a\n":
        return None
    return struct.unpack(">II", head[16:24])


def all_items(cat):
    for t in cat["textures"]:
        yield t
    for s in cat["sprite_sets"]:
        yield from s["chars"]


def check(cat, exports):
    """(missing keys, wrong-size keys, export PNGs with no key) against an export tree (tex.py / ss.py dump)."""
    missing, wrong = [], []
    keys = set()
    for it in all_items(cat):
        keys.add(it["key"])
        path = os.path.join(exports, it["key"] + ".png")
        size = png_size(path) if os.path.exists(path) else None
        if size is None:
            missing.append(it["key"])
        elif size != (it["w"], it["h"]):
            wrong.append(f"{it['key']}: {size[0]}x{size[1]}, catalogue {it['w']}x{it['h']}")
    extra = []
    for sub in ("tex", "ss"):
        root = os.path.join(exports, sub)
        for dirpath, _, files in os.walk(root):
            rel = os.path.relpath(dirpath, exports)
            if sub == "ss" and not rel.endswith("/chars"):
                continue   # frames/ and palettes.png are reference only
            for fn in files:
                if fn.endswith(".png") and f"{rel}/{fn[:-4]}" not in keys:
                    extra.append(f"{rel}/{fn}")
    return missing, wrong, sorted(extra)


def diff(a, b):
    """Keys or hashes that differ between two catalogues (empty = stable)."""
    ka = {it["key"]: it["sha256"] for it in all_items(a)}
    kb = {it["key"]: it["sha256"] for it in all_items(b)}
    out = [f"only in A: {k}" for k in sorted(ka.keys() - kb.keys())]
    out += [f"only in B: {k}" for k in sorted(kb.keys() - ka.keys())]
    out += [f"hash differs: {k}" for k in sorted(ka.keys() & kb.keys()) if ka[k] != kb[k]]
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    b = sub.add_parser("build"); b.add_argument("--out", default=OUT); b.add_argument("--jobs", type=int)
    c = sub.add_parser("check"); c.add_argument("catalogue", nargs="?", default=OUT); c.add_argument("--exports", default="assets")
    d = sub.add_parser("diff"); d.add_argument("a"); d.add_argument("b")
    n = sub.add_parser("counts"); n.add_argument("catalogue", nargs="?", default=OUT)
    a = ap.parse_args(argv)
    if a.cmd == "build":
        cat = build(a.jobs)
        write(cat, a.out)
        total = sum(v["images"] for v in cat["counts"].values())
        print(f"{a.out}: {len(cat['textures'])} textures, {len(cat['sprite_sets'])} sprite sets, {total} images")
        return 0
    if a.cmd == "diff":
        out = diff(load(a.a), load(a.b))
        for line in out[:20]:
            print(line)
        print(f"{len(out)} differences")
        return 1 if out else 0
    cat = load(a.catalogue)
    if a.cmd == "counts":
        print("| Class | Images | Unique pixels |\n|---|---:|---:|")
        for k, v in cat["counts"].items():
            print(f"| {k} | {v['images']:,} | {v['unique']:,} |")
        return 0
    missing, wrong, extra = check(cat, a.exports)
    for label, lst in (("missing", missing), ("wrong size", wrong), ("no key", extra)):
        for line in lst[:10]:
            print(f"{label}: {line}")
    print(f"{len(missing)} missing, {len(wrong)} wrong size, {len(extra)} export files with no key")
    return 1 if missing or wrong or extra else 0


if __name__ == "__main__":
    sys.exit(main())
