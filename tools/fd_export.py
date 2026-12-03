"""Frame data, export layer: the per-character text dump and the JSON export (D55).

dump() prints every animation of a character with boxes and a frame summary (and collects records
for export_json); export_json() writes all characters to one JSON file (disc-derived: try/ or
assets/ only). Combines the disc, label and timing layers."""
import contextlib, json, os, re, struct
from afs import entry
from fd_disc import ATCK_LEVEL_TBL, NAMES, PL_HIT_TBL, PL_PIYO_TBL, PL_TBL_TBL, atk_extras, box, elf_u16, stun_tables, u32
from fd_labels import NML, SYS_ANIM, all_labels, move_input, move_name
from fd_timing import CODE_DRIVEN, _freeze_numbers, frame_numbers, frame_summary, knockdown_boxes, kyo_path


def export_json(out):
    """All characters -> one JSON file (disc-derived: keep it under try/ or assets/)."""
    _write(out, export_doc())
    print(f"{out}: {sum(len(c['moves']) for c in export_doc.last['characters'])} moves, {len(export_doc.last['characters'])} characters")


def _write(out, doc):
    os.makedirs(os.path.dirname(out) or ".", exist_ok=True)
    with open(out, "w") as f:
        json.dump(doc, f, separators=(",", ":"))


SS_DIR = "assets/ss"  # ss.py dump output per sprite set: frames/NNNN.png + frames.txt (origins)


def sprite_set(ch):
    """AFS02 sprite set of a character: pl_pak_tbl 0x3CC150 = 349 + 3 x chr_id (docs/assets.md)."""
    return 349 + 3 * ch


def sprite_origins(ss_dir):
    """frames.txt of one ss.py dump -> {frame: [w, h, origin_x, origin_y]}; the frame position (0, 0)
    sits at (-origin_x, -origin_y) from the PNG's top-left."""
    out = {}
    with open(os.path.join(ss_dir, "frames.txt")) as f:
        for line in f:
            m = re.fullmatch(r"(\d+) (\d+)x(\d+) origin (-?\d+),(-?\d+)\n?", line)
            if not m:
                raise ValueError(f"{ss_dir}/frames.txt: unexpected line {line!r}")
            n, w, h, ox, oy = map(int, m.groups())
            out[n] = [w, h, ox, oy]
    return out


def viewer_json(out, ss_root=SS_DIR):
    """D60: data for the dashboard's hitbox viewer (docs/hitbox-viewer.html): the export plus each
    character's sprite set and the origin of every sprite its moves use. Sprite PNGs stay where
    `ss.py dump` writes them (assets/ss/<set>/frames/NNNN.png); missing sets are dumped from the disc.
    Disc-derived: assets/ only, never committed."""
    import ss
    doc = export_doc()
    used = missing = 0
    for c in doc["characters"]:
        st = sprite_set(c["id"])
        d = os.path.join(ss_root, str(st))
        if not os.path.exists(os.path.join(d, "frames.txt")):
            ss.dump(str(st), d)
        org = sprite_origins(d)
        sprs = {r["spr"] for m in c["moves"] for r in m["geometry"]["records"] if r["spr"] >= 0}
        c["sprite_set"] = st
        c["sprites"] = {str(n): org[n] for n in sorted(sprs) if n in org}
        used += len(c["sprites"])
        missing += len(sprs) - len(c["sprites"])
    doc["meta"]["viewer"] = {"ss_root": ss_root, "sprite_png": "<ss_root>/<sprite_set>/frames/<spr:04d>.png",
                             "sprites": used, "sprites_missing": missing}
    _write(out, doc)
    print(f"{out}: {sum(len(c['moves']) for c in doc['characters'])} moves, {used} sprites ({missing} ids not in their set)")


def unlabelled_report(doc):
    """D67: why each exported kind-2 animation without a label or alias_of has none. No code starts any of
    them: every kind-2 pl_char_set site resolves (charset_calls, table reads, framedata_names.json
    "char_set"), catch_char_set starts kind 1 only, and no other routine writes PLW+0xB8 (docs/chardata.md).
    Per animation the data then shows one of: "same records as 2/N" (a labelled animation's records under
    another list entry), "last entry, R records" (the list's final kind-2 entry, at most 2 records),
    "after 2/N" (past the last labelled number) or "between 2/A and 2/B" (a gap among labelled numbers).
    -> [(character name, no, reason)]"""
    out = []
    for c in doc["characters"]:
        mv = {m["no"]: m for m in c["moves"] if m["kind"] == 2}
        known = sorted(n for n, m in mv.items() if m["label"] or m["alias_of"])
        recs = {n: json.dumps(m["geometry"]["records"]) for n, m in mv.items() if m.get("geometry")}
        for n, m in sorted(mv.items()):
            if m["label"] or m["alias_of"]:
                continue
            same = [x for x in known if n in recs and recs.get(x) == recs[n]]
            lo = max((x for x in known if x < n), default=None)
            hi = min((x for x in known if x > n), default=None)
            nrec = len(m["geometry"]["records"]) if m.get("geometry") else 0
            if same:
                why = f"same records as 2/{same[0]}"
            elif n == max(mv) and nrec <= 2:
                why = f"last entry, {nrec} records"
            elif hi is None:
                why = f"after 2/{lo}" if lo is not None else "no labelled kind-2 animation"
            else:
                why = f"between 2/{lo} and 2/{hi}" if lo is not None else f"before 2/{hi}"
            out.append((c["name"], n, why))
    return out


def export_doc():
    """The export document (meta + characters); kept in export_doc.last for the caller's summary line."""
    lv = {}
    chars = []
    for ch in range(len(NAMES)):
        rec = []
        with open(os.devnull, "w") as f, contextlib.redirect_stdout(f):
            dump(ch, None, rec)
        for r in rec:
            l = r.pop("dmg_level")
            if l is not None and l not in lv:
                lv[l] = [elf_u16(ATCK_LEVEL_TBL + l * 32 + i) & 0xFF for i in range(32)]
            r["damage"] = None if l is None else {
                "level": l, "col16": lv[l][16] * 100, "min": lv[l][0] * 100, "max": lv[l][31] * 100}
        if ch == 16:
            for r in rec:
                if (r["kind"], r["no"]) == (2, 0xF):
                    r["input_paths"] = {"no_extension": kyo_path(),
                                        "one_extension": kyo_path(27),
                                        "two_extensions": kyo_path(27, 41)}
        chars.append({"id": ch, "code": NAMES[ch][0], "name": NAMES[ch][1],
                      "stun_threshold": elf_u16(PL_PIYO_TBL + ch) & 0xFF, "moves": rec})
    meta = {"source": "tools/framedata.py export --json",
            "notes": ["startup = first active frame (1-based); startup_community = frames before it (= startup - 1, the SuperCombo convention); boxes[].frame uses the startup convention; advantage assumes the first active frame connects, standing",
                      "advantage: hit_back list length + 1 - remaining frames, from the first active frame (asm trace; matches the Terry/Sagat wiki pages for 14 of 20 normals, Ryu's page reads 2 higher); recovery includes the 2 exit frames (docs/chardata.md spot-check)",
                      "boxes: one entry per attack box change with the advantage if that box connects on its first frame; a new hit starts after a frame without a box or when ATKBOX+0x0E changes (pl_ck_sub vs def+0x19D); hits / adv_*_last = last hit of a combo where every hit connects",
                      "code: timing from the move's handler, not the frame list alone (Guile far HK hop + Bazooka Knee; DP air arc + landing: Ryu, Ken, Akuma, Evil Ryu, Shin Akuma, Sakura, Dan, Sagat, Joe)",
                 "jump normals: advantage for the deepest hit (last airborne frame), landing recovery 0 (pl_land_set); airborne hits use dm_set_h_back (LP/LK 10-frame hitstun, M/H 12); total depends on the jump arc (UNVERIFIED model)",
                      "freeze (Yuri 2/0x32..34, Orochi Iori 2/0x3E..40): frames are the attacker's own invocation-frames; the freeze record gives the own 0x1A4 set/release ticks, opponent 0x14D hold and the two conditional resume ticks (player_move_main order); advantages null (docs/chardata.md session 45)",
                      "damage: atck_level_tbl[level][PLW+0x1DD] * 100 before modifiers; col16 is the damage for human players in every mode (round_nando/stage_vs_nando set +0x1DD = 16; live 2026-12-02), min/max the range a CPU's difficulty column (nando_em_set_sub) can give",
                      "groove_damage: calc_main 0x14AE00 multipliers on the attacker's groove (+0x1E9), applied to damage and to guard_damage alike (damage_set): C by meter 56/112/168 -> 101/102/105%; S MAX 115%; N MAX 120%; K rage 135% (atk_kind 0) / 130% (atk_kind 1); K atk_kind 2 always 110%; A and P none; defender in K rage takes 1/8 less (damage only)",
                      "stun: points added to the defender's stun counter (+0x19E) on hit (piyo_calc 0x148380), x120% on a counter hit (stun_counter); none on guard; a dizzy happens when the counter reaches the character's stun_threshold (pl_piyo_tbl 0x3D0480, +0x19F; +3 after each dizzy, cap 150); the counter resets to 0 after 180 frames without being hit or guarding (+0x20A, damage_set / timer_dec_sub)",
                      "guard_damage: guard bar (+0x1A9, max 48; P 38, K 43) lost on a standing guard with no groove modifier (damage_set 0x148620); null = the box never damages the bar; airborne guard x150% before halving",
                      "meter: attacker gauge units (+0x1E2) from sp_point_set 0x14BD40 -> super_add: hit_first = [L, M, H] by attacker strength (+0x142), hit_combo = later hits of a combo, guard = guarded; C, A (not during a custom combo), P and N only (super_add ignores S and K); meter_start = super_add on starting the special (its handler, hit or whiff; 0 for normals); the defender gains 2 per hit taken outside MAX (damage_point_set 0x14BE80 -> super_calc; K instead by level + 2, scaled by its life); hitstun/blockstun from hit_back lists",
                      "labels UNVERIFIED unless the name comes from the code (handler names)",
                      "name: the game's own command list (training menu COMMAND LIST, cmdlistNN) for specials and supers (name_source game), matched to special ids by input; SuperCombo community names for command normals (name_source community, tools/framedata_names.json); entries split by the strength written in them and by air-only checkers (+0x157), follow-ups and other hand-traced entries from tools/framedata_names.json \"cmdlist\" (indices and code evidence only); name_source code: Counter Attack (guard-cancel checkers), Taunt (Start checkers), Throw (throw handlers); ' / ' still joins names one animation serves (Hibiki's Going My Way routes)",
                      "alias_of: an unlabelled animation number whose list entry points at a labelled animation's frame data (same move, number set by no code)",
                      "input: numpad notation from the original symbol of the motion helper each input checker calls ([4]6P = charge back then forward + P, 360/720, PP = any two punches, Start, P (rapid)); input_checked: the steps the helper's table really requires (often one step shorter, e.g. 236236P is checked as 23623P); normals 5X/2X/nj.X/j.X by slot; null where not decoded (docs/chardata.md \"Command inputs\")",
                      "geometry: the move's PL_FRAME records in list order as stored (D60), not the code-driven timeline: frame = 1-based first frame of the record when played straight through, t = record byte 0 (s8; pl_char_move counts it down to 0, so t <= 0 lasts 256 + t frames, in practice records a handler leaves early), flags (0x40 hold, 0x80 jump), spr = sprite frame in the character's sprite set (AFS02 349 + 3 x id, tools/ss.py; negative = none drawn from the set), hurt = head/body/foot boxes present, atk = ATKBOX index and box; end = hold, loop (loop_to = record index) or cut. Boxes are [x, y, w, h] = centre and half-sizes (hit_range_ck 0x14D510, src/dm.c: |dx| <= w1 + w2 and |dy| <= h1 + h2), relative to the character position, y up; x < 0 is in front, mirrored when PLW+0x0A4 dir is set"]}
    export_doc.last = {"meta": meta, "characters": chars}
    return export_doc.last


def dump(ch, only, rec=None):
    print(f"# {ch:#04x} {NAMES[ch][0]} {NAMES[ch][1]}")
    cache = all_labels()
    labels = {**{(3, k): v for k, v in NML.items()}, **SYS_ANIM}
    for key, v in cache["char"][ch].items():
        labels.setdefault(key, v)
    for key, v in cache["shared"].items():
        labels.setdefault(key, v)
    for key, v in cache["list"][ch].items():
        labels.setdefault(key, v)
    anim = entry(elf_u16(PL_TBL_TBL + ch * 2))
    hit = entry(elf_u16(PL_HIT_TBL + ch * 2))

    stun = stun_tables()
    hurtsets = u32(hit, 4)
    attr_tbl = u32(hit, 0)  # frame attribute records (pl_type_set 0x272A10 -> PLW+0x3A8)
    tbls = [u32(hit, u32(hit, 8) + 4 * i) for i in range(5)]  # head, body, foot, ?, atk

    kind_tbl = u32(anim, 0)
    kinds = []
    o = kind_tbl
    while o < kind_tbl + 4 * 64 and (not kinds or o < min(kinds)):
        kinds.append(u32(anim, o))
        o += 4
    # header u32[2] = projectile list (shell_char_set via pshlNN), u32[3] = effect list
    # (plsNN_char_set -> ef_char_set); they can follow a kind list directly, so bound it too
    hdr = [u32(anim, 4 * i) for i in range(2, 6)]
    starts = sorted(set(kinds) | set(hdr)) + [min(u32(anim, s) for s in set(kinds))]
    lists = list(enumerate(kinds)) + [("proj", hdr[0]), ("eff", hdr[1])]

    def bound(ks):
        end = min([s for s in starts if s > ks] + [len(anim)])
        n = 0
        while ks + 4 * n < end:  # a list also ends where the frame data it points to begins
            e = u32(anim, ks + 4 * n)
            if ks < e < end:
                end = e
            n += 1
        return (end - ks) // 4

    # PL_FRAME+0x12 = attached effect animation (efctNN/free*_char_set: ef_char_set(ef,
    # anim + hdr[3], owner frame+0x12) while the owner's frame has it non-zero)
    attach = {}
    for k, ks in lists:
        if not isinstance(k, int) or ks in kinds[:k]:
            continue
        for no in range(bound(ks)):
            fo = u32(anim, ks + 4 * no)
            for i in range(256):
                f = anim[fo + 20 * i: fo + 20 * i + 20]
                if len(f) < 20:
                    break
                if f[0x12]:
                    attach.setdefault(f[0x12], set()).add(f"{k}/{no}")
                if f[1] & 0xC0:
                    break
    for e, src in attach.items():
        labels.setdefault(("eff", e), "attached by frame+0x12 of kind/no " + " ".join(sorted(src, key=lambda x: tuple(map(int, x.split("/"))))[:6]) + (" ..." if len(src) > 6 else ""))
    # D61: unlabelled animation numbers whose list entry points at a labelled animation's frame data
    # (e.g. Ken 2/48, 2/49 = 2/47): the same move under a number no code sets
    first_at = {}
    for k, ks in lists:
        if isinstance(k, int) and ks not in kinds[:k]:
            for no in range(bound(ks)):
                if (k, no) in labels:
                    first_at.setdefault((k, u32(anim, ks + 4 * no)), (k, no))
    for k, ks in lists:
        if only is not None and k != only:
            continue
        if isinstance(k, int) and ks in kinds[:k]:
            print(f"kind {k}: same table as kind {kinds.index(ks)}")
            continue
        for no in range(bound(ks)):
            summ, hs_rec = [], []
            fo = u32(anim, ks + 4 * no)
            inp, nm = move_input(cache, ch, k, no), move_name(cache, ch, k, no)
            if nm is None and k == 2 and re.search(r"\b\w*(nage|catch)\w*", labels.get((k, no)) or ""):
                nm = ("code", "Throw")  # D61: started by a throw handler (plNN_nage*, nage_* shared, *catch*)
            alias = None if (k, no) in labels else first_at.get((k, fo))
            print(f"kind {k} no {no} @{fo:#x}" + (f"  = {labels[(k, no)]}" if (k, no) in labels else "")
                  + (f"  alias of {alias[0]}/{alias[1]}" if alias else "")
                  + (f"  input {inp[0]}" + (f" (checked {inp[1]})" if inp[1] != inp[0] else "") if inp else "")
                  + (f"  name {nm[1]}" + (" (community)" if nm[0] == "community" else "") if nm else ""))
            if k == "eff":  # ef_char_set / ef_char_move: 8-byte records (time, flags, b2, b3, sprite, sound)
                for i in range(256):
                    f = anim[fo + 8 * i: fo + 8 * i + 8]
                    if len(f) < 8:
                        break
                    tm, fl, b2, b3, spr, snd = struct.unpack_from("<bBbbhh", f)
                    print(f"  {i:2d} t={tm:3d} fl={fl:02x} spr={spr:#x}" + (f" snd={snd}" if snd != -1 else ""))
                    if fl & 0x40:
                        break
                    if fl & 0x80:
                        print(f"  -> loop to @{u32(anim, fo + 8 * (i + 1)):#x}")
                        break
                continue
            geo = {"records": [], "end": "cut", "loop_to": None}  # D60: per-record geometry (export only)
            start = 1
            for i in range(256):
                f = anim[fo + 20 * i: fo + 20 * i + 20]
                if len(f) < 20:
                    break
                tm, fl, b2, b3, spr, snd, hs, ai, b10, b11, b12, gd, b14 = struct.unpack_from("<bBbbhhBBBBBbB", f)
                hi = hit[hurtsets + 8 * hs: hurtsets + 8 * hs + 8]
                parts = []
                hurt = {}
                for p, name in enumerate(("head", "body", "foot")):
                    if hi[p]:
                        parts.append(f"{name}{box(hit, tbls[p] + 8 * hi[p])}")
                        hurt[name] = list(box(hit, tbls[p] + 8 * hi[p]))
                g = {"frame": start, "t": tm, "flags": fl, "spr": spr, "hurt_set": hs, "hurt": hurt, "atk": None}
                geo["records"].append(g)
                start += tm & 0xFF or 256  # pl_char_move: s8 timer decremented to 0 (t <= 0 = 256 + t)
                line = f"  {i:2d} t={tm:3d} fl={fl:02x} spr={spr:#x} grd={gd:2d} hurt={hs}:{' '.join(parts) or '-'}"
                if snd != -1:
                    line += f" snd={snd}"
                if f[0x12]:
                    line += f" eff={f[0x12]}"
                a = hit[tbls[4] + 32 * ai: tbls[4] + 32 * ai + 32] if ai else b""
                if ai and len(a) < 32:
                    line += f"\n       ATK {ai}: out of range (not a PL_FRAME list?)"
                    ai = 0
                if ai:
                    g["atk"] = {"index": ai, "box": list(box(a, 0))}
                    line += (f"\n       ATK {ai}: box={box(a, 0)} lv={a[8]:#x} hitstop={struct.unpack_from('b', a, 0x10)[0]}"
                             f" kind={a[0x13]} grd_at={struct.unpack_from('b', a, 0x1A)[0]} raw={a[8:].hex(' ')}")
                print(line)
                summ.append((tm, fl, ai, a[9] if ai else 0, a[0x13] if ai else 0, a[8] & 0x7F if ai else 0, a[0x0E] if ai else 0))
                # D68: frame_attr[1] bit 0x01 (char_set3 0x1A33C0: hit + u32[0] + frame[0x0A] * 4) = hs_char_move 0x1A3090
                # steps the record during hitstop; hitstop by ATKBOX+0x10 (hs_timer_set)
                hs_rec.append((hit[attr_tbl + 4 * b10 + 1] & 1, struct.unpack_from('b', a, 0x10)[0] if ai else -1))
                if fl & 0x40:  # terminal frame (held)
                    geo["end"] = "hold"
                    break
                if fl & 0x80:  # next record is a jump: u32 offset from the anim base
                    tgt = u32(anim, fo + 20 * (i + 1))
                    print(f"  -> loop to @{tgt:#x}")
                    geo["end"] = "loop"
                    if fo <= tgt <= fo + 20 * i and (tgt - fo) % 20 == 0:
                        geo["loop_to"] = (tgt - fo) // 20
                    if tgt == fo + 20 * i:
                        # self-loop = hold (e.g. Guile's normals): move handlers end on
                        # (s8)frm_flags < 0, true on entering a 0x80 record as for 0x40
                        summ[-1] = (tm, fl | 0x40, *summ[-1][2:])
                    break
            fd = frame_summary(summ, stun, CODE_DRIVEN.get((ch, k, no)), hs_rec)
            if fd:
                print("  = " + fd)
                if rec is not None:
                    n = frame_numbers(summ, stun, CODE_DRIVEN.get((ch, k, no)), hs_rec)
                    freeze = (CODE_DRIVEN.get((ch, k, no)) or {}).get("freeze")
                    if freeze:
                        _freeze_numbers(n, freeze, ch)
                    elif n:
                        knockdown_boxes(n, ch)
                    # the frame list frame_numbers used: a code-driven timeline replaces summ
                    used = (CODE_DRIVEN.get((ch, k, no)) or {}).get("timeline", summ)
                    lvl = next((a for t, fl, ai, st, kd, a, g in used if ai), None)
                    ai0 = next((x[2] for x in used if x[2]), None)
                    extra = atk_extras(hit[tbls[4] + 32 * ai0: tbls[4] + 32 * ai0 + 32]) if ai0 else {
                        "stun": None, "guard_damage": None, "meter": None}
                    extra["meter_start"] = cache["meter"][ch].get((k, no)) if k == 2 else 0 if k == 3 else None
                    rec.append({"kind": k, "no": no, "label": labels.get((k, no)),
                                "alias_of": alias and f"{alias[0]}/{alias[1]}",
                                "name": nm and nm[1], "name_source": nm and nm[0],
                                "input": inp and inp[0], "input_checked": inp and inp[1],
                                **n, "dmg_level": lvl, "atk_kind": next((kd for t, fl, ai, st, kd, a, g in used if ai), None),
                                **extra, "geometry": geo})
