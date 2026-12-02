#!/usr/bin/env python3
"""Dump per-character animation frames with hurtboxes and attack boxes.

Reads the character's files straight from the AFS archives (see tools/afs.py) using the
tables in the ELF: pl_tbl_tbl (animation file) and pl_hit_tbl (hitbox file), 48 entries
each. Layouts (evidence in NOTES.md "Character data files"):
  anim file: u32[0] -> u32 kind_off[]; kind_off[k] -> u32 frame_off[no]; frames are 20-byte
             PL_FRAME records at base + frame_off (pl_char_set 0x1A31F0, pl_char_move 0x1A3110)
  hit file:  u32[1] -> 8-byte hurt sets; u32[2] -> u32[5] tables: head, body, foot boxes
             (HITBOX), table 3 (unknown, PLW+0x16C), ATKBOX[] (32 bytes) (pl_type_set 0x272A10)
Output is derived from the disc: write it under assets/ (gitignored), never commit it.

Usage: framedata.py <char 0..47 | code e.g. RYU> [kind|proj|eff]
       framedata.py kyo-paths FIRST|- SECOND|-  (explicit accepted-input frames; JSON stdout)
       framedata.py all [outdir]   (default assets/fd: writes <outdir>/<ch>.txt for 0..47)
       framedata.py export --json [out]   (default try/framedata.json: all characters, every
             animation with a frame summary; same numbers as the "  = " lines of `all`)
Move labels (charset_calls over asm/) are cached in build/framedata_labels.pkl, rebuilt when
tools/framedata.py, tools/charset_calls.py, config/symbol_addrs.txt, the ELF or asm/ change."""
import contextlib, functools, glob, json, os, pickle, re, struct, sys
sys.path.insert(0, "tools")
from afs import entry
from symbol_addrs import iter_symbols
from charset_calls import _callers, asm_glob, calls, full_asm, command_conditions, elf_offset, table_calls, values

ELF = "disc/SLUS_202.46"
PL_TBL_TBL, PL_HIT_TBL = 0x3CC1B0, 0x3CC210
# chr_id -> code from up_name (0x38AE30, Japanese naming) and US name. Index == TU plNN
# (move names in each TU confirm several: pl08 barcelona_set, pl0a psy_hand, pl20 trnp, pl2f delta).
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


# kind 3 (pl_atck_nml): shared layout, verified on pl00 and pl0a (nml_p00/nml_k00/sit_*/jatck_set)
NML = {}
for i, b in enumerate(("LP", "MP", "HP", "LK", "MK", "HK")):
    NML[2 * i], NML[2 * i + 1] = f"close {b}", f"far {b}"
for i, b in enumerate(("LP", "MP", "HP", "LK", "MK", "HK")):
    NML[12 + i] = f"crouch {b}"
    NML[18 + i] = f"neutral jump {b}"
    NML[24 + i] = f"diagonal jump {b}"
# kind 0/1: from the shared setter that uses the constant (tools/charset_calls.py)
SYS_ANIM = {(0, 0): "stand", (0, 1): "crouch (pl_mv000)", (0, 2): "walk (em_mv20)", (0, 3): "walk (pl_walk_set)",
            (0, 10): "turn", (0, 16): "jump start", (0, 17): "land", (0, 21): "guard (pl_guard_set)",
            (0, 24): "guard (pl_guard_set)", (0, 27): "guard (pl_guard_set)", (0, 30): "escape/roll",
            (0, 32): "forward dash", (0, 33): "back dash", (0, 37): "run", (0, 38): "run",
            (0, 52): "ukemi", (0, 53): "ukemi", (0, 58): "throw (pl_nage_on)", (0, 59): "throw (pl_nage_on)",
            (1, 12): "guard reaction (grd_enable_ck: standing)", (1, 15): "guard reaction (crouching)",
            (1, 18): "guard reaction (dm_grd_init)", (1, 36): "dm_vec0", (1, 37): "dm_vec1", (1, 39): "dm_vec2",
            (1, 41): "dm_vec3", (1, 42): "dm_vec4"}


def shared_labels():
    """(kind, no) -> 'shared: fn1, fn2' from constant pl_char_set calls outside the plNN TUs."""
    out = {}
    for tu, fn, kind, no in calls("*"):
        if re.match(r"pl[0-9a-f]{2}", tu):
            continue
        for kd, _ in values(kind):
            for n, st in values(no):
                out.setdefault((kd, n), set()).add(fn)
    for tu, fn, kind, vals, tbl in table_calls_ok("*"):
        if re.match(r"pl[0-9a-f]{2}", tu):
            continue
        for kd, _ in values(kind):
            for n in vals:
                out.setdefault((kd, n), set()).add(f"{fn} [{tbl}]")
    return {k: "shared: " + ", ".join(sorted(v)[:4]) + (" ..." if len(v) > 4 else "") for k, v in out.items()}


SPECIALS = {}  # ch -> {"ids", "inputs", "super", "handlers", "names"} per special id (char_labels; debugging)
DESCRIBE = {}  # ch -> fn name -> "special N name [fn]" (filled by char_labels)


def char_labels(ch):
    """(kind, no) -> label from the character's own code (TU pl<NN>*): specials via plNN_spXY."""
    tu = f"pl{ch:02x}"
    sp_ids = {}  # special id (PLW+0x200) -> input checker name
    sp_inputs = {}  # special id -> inputs of every checker that sets it (D56)
    sp_super = {}  # special id -> its checker starts a super (pl_super_set)
    sp_air = {}  # special id -> every checker that sets it requires the air flag +0x157 (D61)
    for path in asm_glob(f"{tu}*/*.s"):  # input checkers: cmd_*_ck, or com_* (pl02 and others)
        with open(path) as f:
            text = f.read()
        if not re.search(r"\bsh\s+\$\w+, 0x200\(", text) or not re.search(r"\bjal\s+\w+_check\b", text):
            continue
        inp = checker_input(path)
        lines = text.splitlines()
        for k, l in enumerate(lines):
            m = re.search(r"\bsh\s+\$(\w+), 0x200\(", l)
            if not m:
                continue
            v = 0 if m.group(1) == "zero" else None
            for prev in reversed(lines[max(0, k - 10):k]):
                mm = re.search(r"addiu\s+\$" + m.group(1) + r", \$zero, (0x[0-9A-F]+|\d+)", prev)
                if mm:
                    v = int(mm.group(1), 0)
                    break
            if v is not None:
                base = re.sub(r"_[0-9A-F]{8}$", "", path.split("/")[-1][:-2])  # cmd_<name>_ck[_ADDR]
                sp_ids.setdefault(v, re.sub(r"^(cmd|com)_|_ck$", "", base))
                sp_inputs.setdefault(v, []).append(inp)
                sp_super[v] = sp_super.get(v, False) or "pl_super_set" in text
                # air-only checker: lb +0x157 then beqz to the fail path (com_jsenpu_ck, cmd_jdsmash_ck)
                gate = re.search(r"\blbu?\s+\$(\w+), 0x157\(\$\w+\)\n(?:.*\n){0,2}?.*\b(beqz|bnez)\s+\$\1,", text)
                air = bool(gate and gate.group(2) == "beqz")
                sp_air[v] = air if v not in sp_air else (sp_air[v] and air)
    # special id -> handler, from the jump table plNN_special indexes with PLW+0x200
    handler_ids = {}
    syms = {name: address for name, address, _ in iter_symbols()}
    by_addr = {v: k for k, v in syms.items()}
    for path in asm_glob(f"{tu}*/{tu}_special.s"):
        m = re.search(r"%lo\((\w+)\)", open(path).read())
        tbl = m and syms.get(m.group(1))
        sid = 0
        while tbl:
            fn = by_addr.get(elf_u32(tbl + 4 * sid))
            if not fn or not fn.startswith(tu):
                break
            handler_ids.setdefault(fn, []).append(sid)
            sid += 1
    sp_names = cmdlist_names(ch, sp_inputs, sp_super, sp_air)  # D57: special id -> official names
    SPECIALS[ch] = {"ids": sp_ids, "inputs": sp_inputs, "super": sp_super, "air": sp_air, "handlers": handler_ids,
                    "names": sp_names}
    out = {}
    # D59: special handlers that call super_add(wk, N) (dm 0x14C590): meter on starting the move
    start_meter = {}  # handler fn -> N
    for path in asm_glob(f"{tu}*/{tu}_sp*.s"):
        lines = [l for l in open(path).read().splitlines() if l.strip()]
        for k, l in enumerate(lines):
            if re.search(r"\bjal\s+super_add$", l):
                for prev in reversed(lines[max(0, k - 4):k + 2]):
                    mm = re.search(r"addiu\s+\$a1, \$zero, (0x[0-9A-F]+|\d+)$", prev)
                    if mm:
                        fn = path.split("/")[-1][:-2]
                        start_meter[fn] = max(start_meter.get(fn, 0), int(mm.group(1), 0))
                        break

    def handler_ids_of(fn):  # plNN_spX + step digit; tables with 2-digit entries (pl0d_sp00 + step)
        for n in (len("plNN_spX"), len("plNN_spXX")):
            if re.match(r"pl[0-9a-f]{2}_sp[0-9a-f]", fn) and fn[:n] in handler_ids:
                return handler_ids[fn[:n]]
        return []

    def describe(fn):
        ids = handler_ids_of(fn)
        if ids:
            return "special " + "/".join(f"{i}" + (f" {sp_ids[i]}" if i in sp_ids else "") for i in ids) + f" [{fn}]"
        return fn
    DESCRIBE[ch] = describe
    inputs = INPUTS[ch] = {}
    names = MOVE_NAMES[ch] = {}
    meter = START_METER[ch] = {}
    meter_ids = {}  # special id -> N, from any step handler of that id
    for fn, n in start_meter.items():
        for i in handler_ids_of(fn):
            meter_ids[i] = max(meter_ids.get(i, 0), n)

    def ids_meter(fn):
        vals = [meter_ids.get(i, 0) for i in handler_ids_of(fn)]
        return max(vals) if vals else None

    community = _community_names()

    def ids_name(fn, st=""):
        ids = handler_ids_of(fn)
        vals = [x for i in ids for x in sp_names.get(i, [])]
        if not vals and ids:  # D61: guard cancel and Start taunt checkers (no command-list entry)
            kinds = {CODE_NAMES.get(x[0]) for i in ids for x in sp_inputs.get(i, []) if x}
            if len(kinds) == 1 and None not in kinds:
                return ("code", kinds.pop())
        if st and any(x.strengths for x in vals):  # D61: names whose entry allows this strength
            vals = [x for x in vals if not x.strengths or st in x.strengths] or vals
        return ("game", " / ".join(dict.fromkeys(str(x) for x in vals))) if vals else None

    def ids_input(fn):  # inputs of the checkers that set the ids reaching handler fn
        vals = [x for i in handler_ids_of(fn) for x in sp_inputs.get(i, [])]
        if not vals or None in vals:
            return None
        return tuple(" / ".join(dict.fromkeys(v[i] for v in vals)) for i in (0, 1))
    chains = {}
    for t, fn, kind, no in calls(tu + "*"):
        what = describe(fn)
        if fn not in chains:
            chains[fn] = {}
            for path in asm_glob(f"{t}/{fn}.s"):
                chains[fn] = strength_chain(path)
        for kd, _ in values(kind):
            for n, st in values(no):
                if (kd, n) not in out:
                    inputs[(kd, n)], names[(kd, n)] = ids_input(fn), ids_name(fn, st or chains[fn].get(n, ""))
                    meter[(kd, n)] = ids_meter(fn)
                out.setdefault((kd, n), f"{what} {st}".rstrip())
    # command normals (kind 3, >= 30): button/strength/direction from the handler's structure
    for path in asm_glob(f"{tu}*/*.s"):
        fn = path.split("/")[-1][:-2]
        if "pl_atck_nml" not in open(path).read():
            continue
        btn = "K" if re.search(r"_k\d|kick", fn) else "P" if re.search(r"_p\d|punch", fn) else "?"
        pre = "j." if "jatck" in fn else "d+" if "sit" in fn else ""
        for v, (strs, dirs) in command_conditions(path).items():
            st = "/".join("LMH"[x] for x in sorted(strs) if 0 <= x <= 2)
            d = "/".join(sorted(x for x in dirs if len(x) <= 2))  # a mask of 3+ directions = "any"
            if not st and not d:
                continue  # no button/direction structure: keep the plain handler label
            p = pre
            if p == "d+" and d:
                p, d = "", "/".join("d" + x for x in d.split("/"))
            cmd = f"{p}{d + '+' if d else ''}{st or '?'}{btn}"
            out[(3, v)] = f"{cmd} [{fn}]"
            pad = {"": "5", "f": "6", "b": "4", "d": "2", "u": "8", "df": "3", "db": "1", "uf": "9", "ub": "7"}
            digits = [pad.get(x) for x in d.split("/")] if d else ["2" if p == "d+" else "5"]
            ok = st and btn != "?" and None not in digits
            cn = " / ".join(f"{'j.' if p == 'j.' else ''}{dg}{s}{btn}" for dg in digits for s in st.split("/"))
            inputs[(3, v)] = (cn, cn) if ok else None
            cnames = community.get(NAMES[ch][0], {})
            hit = [cnames[a] for a in cn.split(" / ") if ok and a in cnames]
            names[(3, v)] = ("community", " / ".join(dict.fromkeys(hit))) if hit else None
    for t, fn, kind, vals, tbl in table_calls_ok(tu + "*"):
        ids = handler_ids_of(fn)
        what = f"{fn} [{tbl}]"
        if ids:
            what = "special " + "/".join(f"{i}" + (f" {sp_ids[i]}" if i in sp_ids else "") for i in ids) + f" [{fn} via {tbl}]"
        for kd, _ in (values(kind) if kind else [(2, "")]):
            for n in vals:
                if (kd, n) not in out:
                    inputs[(kd, n)], names[(kd, n)] = ids_input(fn), ids_name(fn)
                    meter[(kd, n)] = ids_meter(fn)
                out.setdefault((kd, n), what)
    lst = cmdlist(ch)
    for e in _traced(ch):  # D61: traced follow-ups name their own animations, over the parent's name
        if "moves" in e and e["entry"] < len(lst):
            for kn in e["moves"]:
                kd, n = (int(x) for x in kn.split("/"))
                names[(kd, n)] = ("game", re.sub(r"^\((Air|In air)\) ", "", lst[e["entry"]][0]))
    return out


def table_calls_ok(pat):
    """charset_calls.table_calls without 0 (sequence terminator) and bit-flag tables."""
    for tu, fn, kind, vals, tbl in table_calls(pat):
        vals = {v for v in vals if v > 0}
        if vals and all(v & (v - 1) == 0 for v in vals):
            continue
        yield tu, fn, kind, vals, tbl


# D56 inputs. Every motion helper in TU cmd is a stub `j <checker>` with its table in $a2
# (`addiu $a2, $gp, %gp_rel(<tbl>)` or a %hi/%lo pair); the table, not the helper's name, is decoded (docs/chardata.md
# "Command inputs"; layout docs/mechanics.md "Input words"). Direction nibble: 1 up, 2 down, 4 fwd, 8 back.
NUMPAD = {0x0: "5", 0x1: "8", 0x2: "2", 0x4: "6", 0x5: "9", 0x6: "3", 0x8: "4", 0x9: "7", 0xA: "1"}
SEQ_BTN = ((0x100, "LP"), (0x200, "MP"), (0x400, "HP"), (0x010, "LK"), (0x020, "MK"), (0x040, "HK"))
# button groups in cmd.c: cmd_PP/PPP_check accept any two punches (0x300/0x500/0x600 on PLW+0x4FE),
# cmd_KK/KKK_check any two kicks; PPP/KKK differ from PP/KK only in their work buffer
BTN_GROUP = {"cmd_PP_check": "PP", "cmd_PPP_check": "PP", "cmd_KK_check": "KK", "cmd_KKK_check": "KK"}
FIXED_INPUT = {"cmd_start_check": ("", "Start"),        # PLW+0x504 & 0x8000 (taunt)
               "cmd_gc_check": ("6", "PK")}             # guard cancel: lever2 fwd + a punch and a kick


@functools.lru_cache(None)
def motion_input(helper):
    """Input helper -> (motion, checked, button): `motion` in the notation of the helper's original
    symbol (the ELF keeps Capcom's names, e.g. cmd_236236p_check -> "236236"), `checked` = the steps
    its table really requires ("23623": tables often stop a step early), e.g. ("[4]6", "[4]6", "K"),
    ("LP LP 6 LK HP", "LP LP 6 LK HP", ""); None when not decoded (schg_* held-button checks)."""
    if helper in FIXED_INPUT:
        return (FIXED_INPUT[helper][0],) + FIXED_INPUT[helper]
    paths = asm_glob(f"*/{helper}.s")
    if not paths:
        return None
    with open(paths[0]) as f:
        t = f.read()
    j, tbl = re.search(r"\bj\s+(\w+)", t), re.search(r"%(?:gp_rel|lo)\((\w+)\)", t)
    if not j:
        return None
    named = re.match(r"(cmd|chg)_(\d+)[pks]_check$", helper)
    if not tbl:  # alias, e.g. cmd_6321463214k_check -> cmd_632163214k_check: own name, target's table
        m = motion_input(j.group(1)) if j.group(1).endswith("_check") else None
        return m and ((named.group(2) if named else m[0]),) + m[1:]
    target, a = j.group(1), _syms()[tbl.group(1)]

    def w(i):
        return elf_u16(a + 2 * i)
    btn = {0x700: "P", 0x070: "K"}
    if target in ("command_check", "command_st_check", "charge_check"):
        i = 1 if target == "charge_check" else 0  # charge tables start with the charge time (0x3C)
        steps = []
        while i < 16:
            s = w(i)
            i += 1
            steps.append(NUMPAD[s & 0xF])
            if s & 0x2000:  # last direction step, then the button word
                break
        else:
            return None
        if target == "charge_check":
            if w(0) != 0x3C:
                return None  # every table holds 60 frames; anything else needs a look
            checked = f"[{steps[0]}]" + "".join(steps[1:])
            motion = f"[{named.group(2)[0]}]{named.group(2)[1:]}" if named else checked
        else:  # neutral steps between repeats (22: 0000 1002 0000 3002) are not written
            checked = "".join(x for x in steps if x != "5")
            motion = named.group(2) if named else checked
        if not _subsequence(checked, motion):  # the name does not fit its table (632163214 reads
            motion = checked                    # 632143214): trust the table
        if target == "command_st_check":  # cmd_st_ck_shot tests the Start bit, not attack buttons
            return (motion, checked, "Start") if w(i) == 0 else None
        return (motion, checked, btn[w(i)]) if w(i) in btn else None
    if target == "button1_check":  # button sequence (btn_aa6cd: LP LP 6 LK HP)
        seq = []
        for i in range(16):
            s = w(i)
            seq += [NUMPAD[s & 0xF]] if s & 0xF else []
            seq += [n for b, n in SEQ_BTN if s & b]
            if s & 0x2000:
                return (" ".join(seq), " ".join(seq), "")
        return None
    if target == "round_check":  # word 1 = button; rotations from the helper name (table layout UNVERIFIED)
        m = re.match(r"round([12])_", helper)
        rot = m and ("360", "720")[int(m.group(1)) - 1]
        return (rot, rot, btn[w(1)]) if m and w(1) in btn else None
    if target == "rapid_check":  # word 0 = button, pressed repeatedly
        return ("", "", btn[w(0)] + " (rapid)") if w(0) in btn else None
    return None


def _subsequence(short, long):
    it = iter(long.replace("[", "").replace("]", ""))
    return all(c in it for c in short.replace("[", "").replace("]", ""))


def checker_input(path):
    """cmd_*_ck asm -> (input, input_checked): each motion helper call is one alternative; a
    button-group check right after it replaces the motion's button (cmd_ashura_f_ck: 623 + PP)."""
    with open(path) as f:
        calls_ = [re.sub(r"_[0-9A-F]{8}$", "", c) for c in re.findall(r"\bjal\s+(\w+)", f.read())]
    calls_ = [c for c in calls_ if c.endswith("_check")]
    alts, k = [], 0
    while k < len(calls_):
        c = calls_[k]
        if c in BTN_GROUP:
            alts.append((BTN_GROUP[c], BTN_GROUP[c]))
            k += 1
            continue
        m = motion_input(c)
        nxt = calls_[k + 1] if k + 1 < len(calls_) else None
        if m is None:
            alts.append(None)
        elif nxt in BTN_GROUP:
            alts.append((m[0] + BTN_GROUP[nxt], m[1] + BTN_GROUP[nxt]))
            k += 1
        else:
            alts.append(tuple(f"{x}+Start" if m[2] == "Start" and x else x + m[2] for x in m[:2]))
        k += 1
    if not alts or None in alts:
        return None
    return tuple(" / ".join(dict.fromkeys(a[i] for a in alts)) for i in (0, 1))


@functools.lru_cache(None)
def _syms():
    return {name: address for name, address, _ in iter_symbols()}


# D57 move names: the game's own command list (training menu COMMAND LIST), cmdlistNN in the ELF:
# 20-byte entries {name *, input *, 0, 0, kind} (kind 0xFF = special, else a super), NULL-name ended.
# Strings mix ASCII runs (between 0xFF bytes), arrow/button glyphs and Shift-JIS letters (82 6B = L).
# Names are read at export time and never stored in the repo (disc-derived).
CMD_GLYPH = {0x93: "236", 0x96: "41236", 0x98: "623", 0x97: "360", 0xB3: "214", 0xB6: "63214",
             0xB8: "421", 0xB4: "64", 0x90: "2", 0x91: "6", 0x92: "3", 0xB1: "4", 0xB2: "1", 0xD0: "8",
             0xD2: "9", 0x99: "P", 0x9A: "K"}
CMD_SJIS = {0x8267: "H", 0x826B: "L", 0x826C: "M", 0x81A8: " -> "}


def _cmdlist_text(v):
    d = _elf()
    o = elf_offset(d, v)
    b, out, txt = d[o:d.index(b"\0", o)], [], False
    i = 0
    while i < len(b):
        c = b[i]
        if c == 0xFF:
            txt = not txt
        elif c in (0x81, 0x82) and i + 1 < len(b):
            out.append(CMD_SJIS.get(c << 8 | b[i + 1], "?"))
            i += 1
        elif txt or c < 0x80:
            out.append(chr(c))
        else:
            out.append(CMD_GLYPH.get(c, "?"))
        i += 1
    return "".join(out).strip()


@functools.lru_cache(None)
def cmdlist(ch):
    """[(name, input text, is_super)] from cmdlistNN, in the game's order."""
    a, res = _syms().get(f"cmdlist{ch:02x}"), []
    for i in range(64 if a else 0):
        w = struct.unpack_from("<5I", _elf(), elf_offset(_elf(), a + 20 * i))
        if not w[0]:
            break
        res.append((_cmdlist_text(w[0]), _cmdlist_text(w[1]) if w[1] else "", w[4] != 0xFF))
    return res


def _norm_input(s):
    """Comparable form: digits + P/K/PP/KK (+r for rapid); 720 = 360360; a final 7/9 = 8."""
    s = s.replace("[", "").replace("]", "").replace("720", "360360").replace(" (rapid)", "r")
    s = s.replace("+", "").replace(" ", "")
    s = re.sub(r"[79]([PK])", r"8\1", s)
    return s


def _cmdlist_keys(text):
    s = re.sub(r"\(?(In air|Near an opponent|With a claw)\)?", "", text)
    s = re.sub(r"Charge (\d),", r"\1", s)
    s = re.sub(r"\(Chargeable\)|\(Chain up to 3 times\)|, then press .*|simultaneous(ly)?|\s{2,}.*", "", s)
    s = s.replace("Taunt", "Start")
    if re.fullmatch(r"\s*[LMH][PK](,\s*([LMH][PK]|\d))+\s*", s):  # button sequence (Shungokusatsu)
        return {s.replace(",", "").replace(" ", "")}
    m = re.match(r"\s*Press ([PK])\1* rapidly", s) or re.match(r"\s*Press ([PK])\1\1? ", s + " ")
    if m:
        return {m.group(1) + ("r" if "rapidly" in s else m.group(1))}
    s = s.replace(" ", "").replace("+", "")
    alt = re.match(r"(\d+)\((\d+)\)([LMH]?[PK]+)(?:\(([LMH]?[PK]+)\))?$", s)
    if alt:
        a, b, x, y = alt.groups()
        return {_norm_input(dg + re.sub("[LMH]", "", z)[:2]) for dg in (a, b) for z in (x, y or x)}
    m = re.match(r"(\d*)Start$", s)
    if m:
        return {m.group(1) + "Start"}
    m = re.match(r"(\d*)[LMH]?([PK]+)", s)
    return {_norm_input(m.group(1) + m.group(2)[:2])} if m else set()


def cmdlist_names(ch, sp_inputs, sp_super, sp_air=None):
    """special id -> [official names]: a cmdlist entry names the ids whose input (either notation)
    equals the entry's; failing that, the one unnamed id of the same kind (special/super) and button
    whose motion is a subsequence of the entry's or the other way round, closest in length."""
    forms, named = {}, {}  # all notations / the helper-name notation only
    for i, ins in sp_inputs.items():
        if None in ins:
            continue
        forms[i] = {_norm_input(a) for x in ins for form in x for a in form.split(" / ")}
        named[i] = {_norm_input(a) for x in ins for a in x[0].split(" / ")}
    names, left = {}, []
    for name, text, sup in cmdlist(ch):
        keys = _cmdlist_keys(text)
        # the name notation first: 236236P is checked as 23623P, which is also a real 23623P super
        hit = [i for i, f in named.items() if f & keys and sp_super.get(i, False) == sup] or \
              [i for i, f in forms.items() if f & keys and sp_super.get(i, False) == sup]
        air = bool(re.search(r"\bIn air\b|^\(Air\)", name + " " + text))
        if sp_air and len({sp_air.get(i) for i in hit}) > 1:  # ground and air ids share the input (D61)
            hit = [i for i in hit if sp_air.get(i) == air] or hit
        for i in hit:
            names.setdefault(i, []).append(_Name(re.sub(r"^\((Air|In air)\) ", "", name), _cmdlist_strength(text)))
        if not hit and keys:
            left.append((name, keys, sup))

    def subseq(a, b):
        it = iter(b)
        return all(c in it for c in a)
    for name, keys, sup in left:
        best = []
        for i, f in forms.items():
            if i in names or sp_super.get(i, False) != sup:
                continue
            for a in f:
                for k in keys:
                    da, dk = re.match(r"\d*", a).group(), re.match(r"\d*", k).group()
                    if a[len(da):] == k[len(dk):] and da and dk and da[0] == dk[0] and da[-1] == dk[-1] \
                            and (subseq(da, dk) or subseq(dk, da)):
                        best.append((abs(len(da) - len(dk)), i))
        best.sort()
        if best and (len(best) == 1 or best[0][0] < best[1][0] or best[0][1] == best[1][1]):
            names.setdefault(best[0][1], []).append(_Name(re.sub(r"^\((Air|In air)\) ", "", name), None))
    lst = cmdlist(ch)
    for e in _traced(ch):  # D61: entries traced by hand to special ids (tools/framedata_names.json "cmdlist")
        if "ids" in e and e["entry"] < len(lst):
            name, text, sup = lst[e["entry"]]
            for i in e["ids"]:
                n = _Name(re.sub(r"^\((Air|In air)\) ", "", name), _cmdlist_strength(text))
                if e.get("replace"):  # the automatic match gave this id another entry's name
                    names[i] = []
                if n not in names.get(i, []):
                    names.setdefault(i, []).append(n)
    return names


def _traced(ch):
    """Hand-traced command-list entries of a character: [{"entry", "ids" | "moves", "evidence"}]."""
    with open(NAMES_JSON) as f:
        return json.load(f).get("cmdlist", {}).get(NAMES[ch][0], [])


def strength_chain(path):
    """{animation: "L"/"M"/"H"} for a handler that picks the animation by strength with a compare
    chain: lbu $r, 0x142(wk); [addiu $k, $zero, K;] beq $r, $k, L / beqz $r, L with
    `addiu $a2, $zero, N` in the delay slot (Ken pl01_spb0: L 0x2F, M 0x32, H 0x35). D61."""
    lines = [l.split("*/", 1)[-1].strip() for l in open(path) if "*/" in l]
    out, reg, consts = {}, None, {}
    for k, l in enumerate(lines):
        m = re.match(r"lbu\s+\$(\w+), 0x142\(\$\w+\)", l)
        if m:
            reg, consts = m.group(1), {}
            continue
        if reg is None:
            continue
        m = re.match(r"addiu\s+\$(\w+), \$zero, (0x[0-9A-F]+|\d+)$", l)
        if m:
            consts[m.group(1)] = int(m.group(2), 0)
        m = re.match(r"beq\s+\$(\w+), \$(\w+), \.L\w+$", l) or re.match(r"beqz\s+\$(\w+)(), \.L\w+$", l)
        if m and m.group(1) == reg and k + 1 < len(lines):
            st = 0 if not m.group(2) else consts.get(m.group(2))
            d = re.match(r"addiu\s+\$a2, \$zero, (0x[0-9A-F]+|\d+)$", lines[k + 1])
            if d and st in (0, 1, 2):
                out.setdefault(int(d.group(1), 0), "LMH"[st])
        if re.match(r"(jal|jr|b)\s", l):
            reg = None if l.startswith(("jal", "jr")) else reg
    return out


CODE_NAMES = {"6PK": "Counter Attack", "Start": "Taunt"}  # cmd_gc_check / Start-button checkers (D61)


class _Name(str):
    """A command-list name with the button strengths its entry names (None = any): D61 gives an
    animation started at strength L only the names whose entry allows L (Kyo 236+LP(MP) vs 236+HP)."""
    def __new__(cls, name, strengths):
        o = str.__new__(cls, name)
        o.strengths = strengths
        return o

    def __reduce__(self):
        return (_Name, (str(self), self.strengths))


def _cmdlist_strength(text):
    """Strengths written in an entry's button part: '236+LP(MP)' -> 'LM', '214+HK' -> 'H', '236+P' -> None."""
    s = re.sub(r"\(Chargeable\)|\(Chain up to 3 times\)", "", text)
    m = re.search(r"\+((?:[LMH][PK])(?:\([LMH][PK]\))?)\s*$", s.split(",")[0].strip())
    return "".join(sorted(set(re.findall(r"([LMH])[PK]", m.group(1))), key="LMH".index)) if m else None


NAMES_JSON = "tools/framedata_names.json"  # community names for command normals (tracked)


@functools.lru_cache(None)
def _community_names():
    with open(NAMES_JSON) as f:
        return json.load(f)["command_normals"]


MOVE_NAMES = {}  # ch -> (kind, no) -> (source "game" | "community", name) (filled by char_labels)
INPUTS = {}  # ch -> (kind, no) -> input (filled by char_labels)
START_METER = {}  # ch -> (kind, no) -> super_add argument of the special's handlers (filled by char_labels, D59)
NML_INPUT = {k: ("5" if k < 12 else "2" if k < 18 else "nj." if k < 24 else "j.") + v.split()[-1]
             for k, v in NML.items()}  # close/far 5X, crouch 2X, neutral jump nj.X, diagonal jump j.X


@functools.lru_cache(None)
def _elf():
    return open(ELF, "rb").read()


def elf_u32(addr):
    d = _elf()
    o = elf_offset(d, addr)
    return struct.unpack_from("<I", d, o)[0] if 0 <= o <= len(d) - 4 else 0


def elf_u16(addr):
    """Raises on an address outside the file: a wrong table address must not read garbage."""
    d = _elf()
    o = elf_offset(d, addr)
    if not 0 <= o <= len(d) - 2:
        raise ValueError(f"elf_u16: 0x{addr:X} outside the ELF")
    return struct.unpack_from("<H", d, o)[0]


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def box(d, o):
    return struct.unpack_from("<4h", d, o)


HIT_BACK_KIND = 0x3C71B0  # s8[63][2]: (hit, guard) -> hit_back_tbl row, indexed by ATKBOX+0x09
HIT_BACK_TBL = 0x3C7DB0   # u32[52] -> s16 per-frame pushback lists, -1 terminated


@functools.lru_cache(None)
def stun_tables():
    """Stun frames per ATKBOX+0x09 value: (hit, guard). pl_dm01/pl_dm11 run hit_back_sub
    each frame until the list hits -1, so stun = list length (standing; UNVERIFIED +-1)."""
    out = []
    for st in range(63):
        r = []
        for g in (0, 1):
            k = struct.unpack("b", bytes([elf_u16(HIT_BACK_KIND + 2 * st) >> (8 * g) & 0xFF]))[0]
            if k < 0:
                raise ValueError(f"stun_tables: negative hit_back kind {k} for 0x{st:X}")
            a = elf_u32(HIT_BACK_TBL + 4 * k)
            n = 0
            while elf_u16(a + 2 * n) < 0x8000:
                n += 1
                if n > 1000:
                    raise ValueError(f"stun_tables: no -1 end in list 0x{a:X}")
            r.append(n)
        out.append(tuple(r))
    return out


CACHE = "build/framedata_labels.pkl"


def _cache_key():
    # Stats every asm file (~50 ms warm, measured 2026-10-27): cheap next to a cache miss, and
    # dir mtimes alone would miss in-place .s edits.
    key = [os.stat(p).st_mtime_ns for p in
           ("tools/framedata.py", "tools/charset_calls.py", "tools/symbol_addrs.py", "config/symbol_addrs.txt", ELF,
            NAMES_JSON)]
    newest, n, todo = 0, 0, [full_asm()]
    while todo:  # newest mtime and file count over the asm tree (edits, additions, removals)
        d = todo.pop()
        newest = max(newest, os.stat(d).st_mtime_ns)
        for e in os.scandir(d):
            if e.is_dir():
                todo.append(e.path)
            else:
                newest, n = max(newest, e.stat().st_mtime_ns), n + 1
    return tuple(key) + (newest, n)


@functools.lru_cache(None)
def all_labels():
    """{"shared": shared_labels(), "char": {ch: char_labels(ch)}, "list": {ch: list_labels(ch)},
    "input": {ch: (kind, no) -> input}},
    built once for all characters and cached in CACHE."""
    key = _cache_key()
    try:
        with open(CACHE, "rb") as f:
            c = pickle.load(f)
        if c["key"] == key and "meter" in c:
            return c
    except Exception:
        pass
    c = {"key": key, "char": {}, "list": {}, "input": {}, "name": {}, "meter": {}}
    for ch in range(len(NAMES)):
        c["char"][ch] = char_labels(ch)
        c["input"][ch] = INPUTS[ch]  # filled by char_labels (D56)
        c["name"][ch] = MOVE_NAMES[ch]  # filled by char_labels (D57)
        c["meter"][ch] = START_METER[ch]  # filled by char_labels (D59)
        c["list"][ch] = list_labels(ch)  # uses DESCRIBE[ch] from char_labels
    c["shared"] = shared_labels()
    os.makedirs(os.path.dirname(CACHE), exist_ok=True)
    with open(CACHE + ".tmp", "wb") as f:
        pickle.dump(c, f)
    os.replace(CACHE + ".tmp", CACHE)
    return c


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)
    a = sys.argv[1].upper()
    if a == "KYO-PATHS":
        frames = [None if x == "-" else int(x) for x in sys.argv[2:]]
        if len(frames) != 2:
            raise SystemExit("usage: framedata.py kyo-paths FIRST|- SECOND|-")
        print(json.dumps(kyo_path(*frames), indent=2))
        return
    CODE_DRIVEN.update(_code_driven())  # not needed for kyo-paths
    if a == "EXPORT":
        args = [x for x in sys.argv[2:] if x != "--json"]
        export_json(args[0] if args else "try/framedata.json")
        return
    if a == "ALL":
        out = sys.argv[2] if len(sys.argv) > 2 else "assets/fd"
        os.makedirs(out, exist_ok=True)
        for ch in range(len(NAMES)):
            with open(f"{out}/{ch}.txt", "w") as f, contextlib.redirect_stdout(f):
                dump(ch, None)
        return
    codes = [c for c, _ in NAMES]
    if not (a.isdigit() and int(a) < len(NAMES)) and a not in codes:
        raise SystemExit(f"unknown character {sys.argv[1]!r}: 0..{len(NAMES) - 1} or one of {' '.join(codes)}")
    ch = int(a) if a.isdigit() else codes.index(a)
    only = sys.argv[2] if len(sys.argv) > 2 else None  # kind number, "proj" or "eff"
    dump(ch, int(only) if only and only.isdigit() else only)


def atk_extras(a):
    """Per-hit values from one 32-byte ATKBOX (D59; src/dm.c, matched):
    stun: piyo_calc 0x148380: s8 +0x0C, -1 = none, 0 = level & 0x7F for kind 0/1 (0 for kind 2/3 or
      level bit 0x80); added to defender +0x19E on hit, x120% on a counter hit.
    guard_damage: damage_set 0x148620 guard path: s8 +0x1A, 0 = level & 0x7F, < 0 = none (None);
      standing guard with no groove modifier: halved (g - g/2), /4 for kind 2, min 1; subtracted
      from defender +0x1A9.
    meter: sp_point_set 0x14BD40: s8 +0x11, -1 = 0, 0 = default by kind (kind 0: first hit
      2/4/6 by attacker strength +0x142, later combo hits 2, guarded 1; kind 1: 4 / 2 / 1; kind 2/3
      0); super_add(atk, pt * 2), so gauge units (+0x1E2) are pt * 2; hit_first is [L, M, H]."""
    lv, kind = a[8], a[0x13]
    raw = struct.unpack_from("b", a, 0x0C)[0]
    if raw == -1:
        stun = 0
    elif raw == 0:
        stun = lv & 0x7F if not lv & 0x80 and kind in (0, 1) else 0
    else:
        stun = raw & 0xFF
    g = struct.unpack_from("b", a, 0x1A)[0]
    if g < 0:
        guard = None
    else:
        g = (g or lv) & 0x7F
        g -= g * 100 // 2 // 100
        if kind == 2:
            g //= 4
        guard = g or 1
    pt = struct.unpack_from("b", a, 0x11)[0]
    if pt == -1:
        meter = {"hit_first": [0, 0, 0], "hit_combo": 0, "guard": 0}
    elif pt == 0:
        first = {0: [4, 8, 12], 1: [8, 8, 8]}.get(kind)
        meter = {"hit_first": first or [0, 0, 0], "hit_combo": 4 if first else 0, "guard": 2 if first else 0}
    else:
        meter = {"hit_first": [pt * 2] * 3, "hit_combo": pt * 2, "guard": pt * 2}
    return {"stun": stun, "stun_counter": stun * 120 // 100, "guard_damage": guard, "meter": meter}


PL_PIYO_TBL = 0x3D0480  # u8[48]: starting stun threshold per character (pl_type_set -> PLW+0x19F)
ATCK_LEVEL_TBL = 0x3C88C0  # u8[128][32]: base damage / 100 by (ATKBOX+0x08 & 0x7F, PLW+0x1DD)


def export_json(out):
    """All characters -> one JSON file (disc-derived: keep it under try/ or assets/)."""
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
                      "input: numpad notation from the original symbol of the motion helper each input checker calls ([4]6P = charge back then forward + P, 360/720, PP = any two punches, Start, P (rapid)); input_checked: the steps the helper's table really requires (often one step shorter, e.g. 236236P is checked as 23623P); normals 5X/2X/nj.X/j.X by slot; null where not decoded (docs/chardata.md \"Command inputs\")"]}
    os.makedirs(os.path.dirname(out) or ".", exist_ok=True)
    with open(out, "w") as f:
        json.dump({"meta": meta, "characters": chars}, f, separators=(",", ":"))
    print(f"{out}: {sum(len(c['moves']) for c in chars)} moves, {len(chars)} characters")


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
            summ = []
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
            for i in range(256):
                f = anim[fo + 20 * i: fo + 20 * i + 20]
                if len(f) < 20:
                    break
                tm, fl, b2, b3, spr, snd, hs, ai, b10, b11, b12, gd, b14 = struct.unpack_from("<bBbbhhBBBBBbB", f)
                hi = hit[hurtsets + 8 * hs: hurtsets + 8 * hs + 8]
                parts = []
                for p, name in enumerate(("head", "body", "foot")):
                    if hi[p]:
                        parts.append(f"{name}{box(hit, tbls[p] + 8 * hi[p])}")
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
                    line += (f"\n       ATK {ai}: box={box(a, 0)} lv={a[8]:#x} hitstop={struct.unpack_from('b', a, 0x10)[0]}"
                             f" kind={a[0x13]} grd_at={struct.unpack_from('b', a, 0x1A)[0]} raw={a[8:].hex(' ')}")
                print(line)
                summ.append((tm, fl, ai, a[9] if ai else 0, a[0x13] if ai else 0, a[8] & 0x7F if ai else 0, a[0x0E] if ai else 0))
                if fl & 0x40:  # terminal frame (held)
                    break
                if fl & 0x80:  # next record is a jump: u32 offset from the anim base
                    tgt = u32(anim, fo + 20 * (i + 1))
                    print(f"  -> loop to @{tgt:#x}")
                    if tgt == fo + 20 * i:
                        # self-loop = hold (e.g. Guile's normals): move handlers end on
                        # (s8)frm_flags < 0, true on entering a 0x80 record as for 0x40
                        summ[-1] = (tm, fl | 0x40, *summ[-1][2:])
                    break
            fd = frame_summary(summ, stun, CODE_DRIVEN.get((ch, k, no)))
            if fd:
                print("  = " + fd)
                if rec is not None:
                    n = frame_numbers(summ, stun, CODE_DRIVEN.get((ch, k, no)))
                    freeze = (CODE_DRIVEN.get((ch, k, no)) or {}).get("freeze")
                    if freeze:
                        _freeze_numbers(n, freeze, ch)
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
                                **extra})


def move_input(cache, ch, k, no):
    """(input, input_checked) or None for an animation, following the label's source (dump: NML and
    SYS_ANIM first, then the character's own labels)."""
    if k == 3 and no in NML:
        return (NML_INPUT[no], NML_INPUT[no])
    if (k, no) in SYS_ANIM:
        return None
    return cache["input"][ch].get((k, no))


def move_name(cache, ch, k, no):
    """(source, name) or None, following the label's source like move_input."""
    if (k == 3 and no in NML) or (k, no) in SYS_ANIM:
        return None
    return cache["name"][ch].get((k, no))


def list_labels(ch):
    """("proj"|"eff", no) -> 'fn, fn' from shell_char_set / ef_char_set (+ per-character
    wrappers) calls in the character's pshlNN / plsNN TUs (charset_calls.list_calls)."""
    from charset_calls import list_calls, values
    out = {}
    import re
    from charset_calls import arg_values
    describe = DESCRIBE.get(ch, lambda f: f)
    spawn = {}  # pshlNN_set / plsNN_set type -> spawning functions of the character
    for kind in ("pshl", "pls"):
        for path, i in _callers(f"{kind}{ch:02x}_set"):
            caller = path.split("/")[-1][:-2]
            from charset_calls import _seq, resolve_at
            seq = _seq(path)
            v = resolve_at(seq, i, "a1", [x for x in seq[:i + 2] if x[0] != "LABEL"])
            for t, _ in values(v):
                spawn.setdefault((kind, t), set()).add(describe(caller))
    for c, tu, fn, slot, no in list_calls(f"*{ch:02x}*"):
        if c != ch:
            continue
        name = {0x8: "proj", 0xC: "eff"}.get(slot)
        m = re.match(r"(pshl|pls)[0-9a-f]{2}_(\d\d)_", fn)
        who = spawn.get((m.group(1), int(m.group(2))), ()) if m else ()
        who = f" <- {'; '.join(sorted(who))}" if who else ""
        for n, st in values(no):
            out.setdefault((name, n), set()).add(f"{fn} {st}".rstrip() + who)
    return {k: ", ".join(sorted(v)[:4]) + (" ..." if len(v) > 4 else "") for k, v in out.items()}


def frame_numbers(summ, stun, code=None):
    """startup/active/recovery from the frame list, and advantage if the first active
    frame connects (docs/mechanics.md "Hitstun / blockstun / pushback", timing).
    recovery/total add END_FRAMES: the 0x40 hold record is entered at t, the player acts
    2 frames later (matches the wiki recovery for 34 of 37 Ryu/Terry/Sagat normals). Hitstop
    freezes both sides equally (pl_move0 vs pl_dm_init0 + pl_dm_init1; guard's pl_dm_init2
    waits one frame more, which cancels hit's extra pl_dm02 frame, so hit == block).
    adv = hit_back list length + ADV_EXTRA - remaining attacker frames (from the asm trace).
    boxes: one entry per attack box change, with the advantage if that box is the one that
    connects on its first frame; new_hit marks where the move can hit again (pl_ck_sub:
    def+0x19D != ATKBOX+0x0E; damage_set stores 0x0E & 0x7F, hit_type_clr clears it on a
    frame without a box). adv_*_last = the last hit, for a combo where every hit connects.
    code: CODE_DRIVEN override for timing the frame list alone does not give."""
    if code and "timeline" in code:
        summ = code["timeline"]
    if code and "rec0" in code:
        summ = [(code["rec0"], *summ[0][1:])] + summ[1:]
    total = code.get("total") if code else None
    jump = bool(code and code.get("jump"))
    if not summ or (summ[-1][1] & 0xC0 == 0x80 and total is None and not jump):
        return None
    t = 0
    act = []
    for tm, fl, ai, st, kd, _, grp in summ:
        if fl & 0xC0 and total is None:
            break
        if ai:
            act.append((t, t + tm, st, kd, ai, grp))
        if fl & 0xC0:
            break
        t += tm
    if total is not None:
        t = total - END_FRAMES
    if not act or t <= 0 or act[0][2] >= 63:
        return None
    s0, e0, st, kd = act[0][0], min(act[-1][1], t), act[0][2], act[0][3]
    if code and code.get("act_end"):  # sim: a box record held past its frame count
        e0 = max(e0, code["act_end"])
    hs, gs = stun[st]
    rem = t - s0 - ADV_EXTRA
    if jump:  # deepest jump-in: the box connects on the last airborne frame L - 1
        rem = -1  # pl_land_set (wait_timer 0): pl_mv032 acts on L + 1 = suki exit at L
    # startup_community: frames before the first active frame (SuperCombo convention; D58)
    n = {"startup": s0 + 1, "startup_community": s0, "active": e0 - s0, "recovery": t - e0 + END_FRAMES, "total": t + END_FRAMES,
         "str": st, "hitstun": hs, "blockstun": gs, "adv_hit": hs - rem, "adv_block": gs - rem, "adv_counter": None}
    air = code.get("air_btn") if code else None

    def hit_str(bst, bkd):  # dm_set_h_back (hit only): airborne attacker (+0x157) -> 0x20 / 0
        return (0x20 if air == 0 else 0) if air is not None and bst < 3 and bkd == 0 else bst
    hs = stun[hit_str(st, kd)][0]
    n["hitstun"], n["adv_hit"] = hs, hs - rem
    if st < 3 and kd == 0 and air is None:  # dm_set_h_back: counter hit (def+0x15F) -> str 0x22 + st
        n["adv_counter"] = stun[0x22 + st][0] - rem
    elif air is not None and st < 3 and kd == 0:  # 0x20 / 0 then go through the counter switch
        n["adv_counter"] = (hs if air == 0 else stun[0x22][0]) - rem
    boxes, prev = [], None
    for b0, b1, bst, bkd, ai, grp in act:
        if prev and prev[4] == ai and prev[1] == b0:
            prev = (b0, b1, bst, bkd, ai, grp)
            continue  # same box continues
        new = prev is None or prev[1] != b0 or grp & 0x80 or (prev[5] & 0x7F) != grp
        if bst < 63:
            r = -1 if jump else t - b0 - ADV_EXTRA
            boxes.append({"frame": b0 + 1, "atk": ai, "str": bst, "new_hit": bool(new),
                          "adv_hit": stun[hit_str(bst, bkd)][0] - r, "adv_block": stun[bst][1] - r})
        prev = (b0, b1, bst, bkd, ai, grp)
    n["hits"] = sum(x["new_hit"] for x in boxes)
    n["boxes"] = boxes
    last = [x for x in boxes if x["new_hit"]][-1:] or [None]
    n["adv_hit_last"] = last[0] and last[0]["adv_hit"]
    n["adv_block_last"] = last[0] and last[0]["adv_block"]
    if jump:  # lands when the jump arc does: no total; landing recovery 0 (pl_land_set)
        n["recovery"], n["total"] = 0, None
    if code:
        n["code"] = code["why"]
    return n


END_FRAMES = 2  # frames from entering the 0x40 hold record to the first actionable frame
ADV_EXTRA = 1   # defender: list + terminator frame + exit frames, net of the attacker's END_FRAMES


def land_frame(vy, ay, start=2):
    """First frame (1-based) a pl_rate_add_y + land_pos_ck loop starting at `start` lands
    (pos_y + frame byte 0x0B < ground_y; byte 0x0B is 0 in the records used here)."""
    y, f = 0, start
    while True:
        y += vy
        vy += ay
        if vy < 0 and y >> 16 < 0:
            return f
        f += 1


class _Anim:
    """pl_char_set / pl_char_move stepper over a character's anim records (kind, no)."""

    def __init__(self, ch, kind, no):
        self.anim = entry(elf_u16(PL_TBL_TBL + ch * 2))
        self.ks = u32(self.anim, u32(self.anim, 0) + 4 * kind)
        self.act_end = None
        self.set(no)

    def seen(self, f, held_box=False):  # code-driven arcs may keep a 0x40 attack box out
        if self.anim[self.cur + 9] and (held_box or self.b3 != 0xFF):
            self.act_end = f

    def set(self, no):  # pl_char_set
        self.setr(u32(self.anim, self.ks + 4 * no))

    def setr(self, o):
        r = self.anim[o:o + 20]
        self.cur, self.b2, self.b3 = o, struct.unpack("b", r[0:1])[0], r[1]
        self.b0 = struct.unpack("b", r[3:4])[0]  # frm_03

    def move(self):  # char_move
        anim = self.anim
        if anim[self.cur + 1] & 0x40:
            self.b3 = 0xFF
            return
        self.b2 -= 1
        if self.b2:
            return
        nxt = self.cur + 20
        self.setr(u32(anim, nxt) if self.b3 & 0x80 else nxt)
        if anim[self.cur + 1] & 0x40:
            self.b3 = 0xFF


def syoryu_total(ch, kind, no, vx, vy, ax, ay, land):
    """pl00_sp00..sp03 + pl_suki_move frame-step: sp01 leaves on the first frame whose record
    has frm_03 (byte 3) == 0, sp02 = pl_rate_add until vel_x == 0, sp03 = pl_rate_add_y until
    land_pos_ck, then pl_char_set(2, land) and pl_char_move in the same frame; pl_suki_move
    exits when frm_flags < 0. Returns (exit frame = total (END_FRAMES convention), last frame with a box)."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 1:
            step += a.b0 == 0
        elif step == 2:
            vx += ax
            y += vy
            vy += ay
            step += vx == 0
        elif step == 3:
            y += vy
            vy += ay
            if y >> 16 < 0:
                step = 4
                a.set(land)
        elif a.b3 & 0x80:
            return f, a.act_end
        a.move()
    return None, None


def guile_hop_total(ch, kind, no, vx, vy, ay, land):
    """pl03_nml_k05/k06 + pl_suki_move: k05 = char_move, then jump (vel/acc set) once the
    record has frm_03 != 0; k06 = char_move + pl_rate_add until vel_y < 0 and land_pos_ck,
    then pl_char_set(3, land) without a move; pl_suki_move exits on frm_flags < 0."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 5, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 5:
            a.move()
            step += a.b0 != 0
        elif step == 6:
            a.move()
            y += vy
            vy += ay
            if vy < 0 and y >> 16 < 0:
                step = 4
                a.set(land)
        elif a.b3 & 0x80:
            return f, a.act_end
        else:
            a.move()
    return None, None


def sakura_total(ch, kind, no, vy, land):
    """pl0b_sp10..sp13 (Shououken): sp11 = char_move, then slide (frm_03 < 0) or jump once
    frm_03 > 0 (vel_y by strength, acc_y -0x6000); sp12 = acc_y -0x5000 once falling,
    pl_rate_add_y, on land_pos_ck pl_char_set(2, land) without a move, else char_move;
    sp13 = exit on frm_flags < 0, else char_move."""
    a = _Anim(ch, kind, no)
    y, ay, step, f = 0, -0x6000, 1, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 1:
            a.move()
            if a.b0 > 0:
                step = 2
        elif step == 2:
            if vy < 0:
                ay = -0x5000
            y += vy
            vy += ay
            if y >> 16 < 0:
                step = 3
                a.set(land)
            else:
                a.move()
        elif a.b3 & 0x80:
            return f, a.act_end
        else:
            a.move()
    return None, None


def dan_total(ch, kind, no, vx, vy, ax, ay):
    """pl21_sp00..sp03 + pl_suki_move (Koryuken): like syoryu_total, but sp03 only char_moves
    while frm_03 == 0 (the frm_03 = 1 record holds in the air) and landing sets no anim."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 1:
            step += a.b0 == 0
        elif step == 2:
            vx += ax
            y += vy
            vy += ay
            step += vx == 0
        elif step == 3:
            y += vy
            vy += ay
            if y >> 16 < 0:
                step = 4
                continue
            if a.b0 != 0:
                continue
        elif a.b3 & 0x80:
            return f, a.act_end
        a.move()
    return None, None


def sagat_total(ch, kind, no, vx, vy, ax, ay, land):
    """pl09_sp00..sp05 (Tiger Uppercut): sp01 = char_move, leave once frm_03 != 0; sp02 =
    leave on frm_03 == 0, char_move; sp03 = if vel_x < 0 stop x, else pl_rate_dir, char_move;
    sp04 = pl_rate_dir, on land_pos_ck pl_char_set(2, land) without a move, else char_move;
    sp05 = exit on frm_flags < 0, else char_move."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 1:
            a.move()
            step += a.b0 != 0
            continue
        if step == 2:
            step += a.b0 == 0
        elif step == 3:
            if vx < 0:
                step = 4
            else:
                vx += ax
                y += vy
                vy += ay
        elif step == 4:
            y += vy
            vy += ay
            if y >> 16 < 0:
                step = 5
                a.set(land)
                continue
        elif a.b3 & 0x80:
            return f, a.act_end
        a.move()
    return None, None


def joe_total(ch, kind, no, vx, vy, ax, ay):
    """pl22_sp00..sp03 + pl_suki_move: sp01 = char_move, leave on frm_03 == 0; sp02 =
    pl_rate_dir, on vel_x <= 0 leave and clear frm_03, char_move only while frm_03 == 0;
    sp03 = pl_rate_add_y, on land_pos_ck frm_time = 1 + char_move, else char_move only
    while frm_03 == 0 and falling."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        a.seen(f)
        f += 1
        if step == 1:
            a.move()
            step += a.b0 == 0
            continue
        if step == 2:
            vx += ax
            y += vy
            vy += ay
            if vx <= 0:
                step, a.b0 = 3, 0
            if a.b0 != 0:
                continue
        elif step == 3:
            y += vy
            vy += ay
            if y >> 16 < 0:
                step, a.b2 = 4, 1
            elif a.b0 != 0 or vy >= 0:
                continue
        elif a.b3 & 0x80:
            return f, a.act_end
        a.move()
    return None, None


def terry_total(ch, kind, no, vy, trace=None):
    """pl12_sp20..23 + pl_suki_move: move then jump on frm_03 == 0; move +
    pl_rate_add until vel_y <= 0, set apex anim 2/0xE; move + rate_y until
    landing, set 2/0xF without moving it that frame. Horizontal offsets do not
    affect timing. Returns (total, act_end)."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        if trace is not None:
            trace.append(a.anim[a.cur + 9])
        a.seen(f, held_box=True)
        f += 1
        if step == 1:
            a.move()
            step += a.b0 == 0
        elif step == 2:
            a.move()
            y += vy
            vy -= 0x6000
            if vy <= 0:
                step = 3
                a.set(0xE)
        elif step == 3:
            a.move()
            y += vy
            vy -= 0x6000
            if y >> 16 < 0:
                step = 4
                a.set(0xF)
        elif a.b3 & 0x80:
            return f, a.act_end
        else:
            a.move()
    return None, None


def rugal_total(ch, kind, no, vy, strength, trace=None):
    """pl19_sp30..32 + pl_suki_move (Genocide Cutter). sp31 tests frm_03
    before moving; apex and landing animations both move in their set frame."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        if trace is not None:
            trace.append(a.anim[a.cur + 9])
        a.seen(f, held_box=True)
        f += 1
        if step == 1:
            if a.b0 == 0:
                y += vy
                vy -= 0x6000
                if vy <= 0:
                    step = 2
                    a.set(0x11 + strength)
        elif step == 2:
            y += vy
            vy -= 0x6000
            if (y >> 16) + struct.unpack_from("b", a.anim, a.cur + 11)[0] < 0:
                step = 3
                a.set(0x14 + strength)
        elif a.b3 & 0x80:
            return f, a.act_end
        a.move()
    return None, None


def terry_crack_total(ch, kind, no, vy, trace=None):
    """pl12_sp30..32 + pl_suki_move: char_move then takeoff; char_move +
    pl_jump_sub until landing, set 2/0x13 without moving that new anim."""
    a = _Anim(ch, kind, no)
    y, step, f = 0, 1, 1
    while f < 300:
        if trace is not None:
            trace.append(a.anim[a.cur + 9])
        a.seen(f, held_box=True)
        f += 1
        if step == 1:
            a.move()
            step += a.b0 == 0
        elif step == 2:
            a.move()
            y += vy
            vy -= 0x8000
            if (y >> 16) + struct.unpack_from("b", a.anim, a.cur + 11)[0] < 0:
                step = 3
                a.set(0x13)
        elif a.b3 & 0x80:
            return f, a.act_end
        else:
            a.move()
    return None, None


def kyo_path(first=None, second=None):
    """Uninterrupted pl10_spb0..5 / pl_suki_move, flat ground, no contact.

    first: invocation-frame where cmd_63214p_check returns 1 (not raw motion
    start); checker runs before the handler. second: frame of forward+P trigger
    (lever 4, trigger 0x100), read inside spb2 after char_move. None = no input.
    Frame 1 is spb0's pl_char_set. See docs/chardata.md session 40.
    """
    if any(v is not None and (not isinstance(v, int) or v < 2) for v in (first, second)):
        raise ValueError("input frames must be integers >= 2, or None")
    a = _Anim(16, 2, 0xF)
    step, count, pending, y, vx, vy = 1, 0, False, 0, 0, 0
    trace, events = [], []
    for f in range(1, 301):
        if f > 1:
            # cmd_dokutuika_ck: first input may latch before the frm_03 gate.
            if f == first and not pending and count == 0:
                pending = True
                events.append((f, "63214+P accepted"))
            if step in (1, 2, 6) and a.b3 & 0x80:
                return {"inputs": {"63214p_result_frame": first,
                                   "forward_p_trigger_frame": second},
                        "extensions": count, "events": events,
                        **frame_numbers([], stun_tables(),
                                        {"why": "explicit input path (pl10_spb0..5)",
                                         "total": f, "act_end": a.act_end,
                                         "timeline": _box_timeline(16, trace)})}
            if step in (1, 2):
                a.move()
                if step == 1 and a.b0 == -1 and pending:
                    pending, count, step = False, 1, 2
                    a.set(0x56)
                    events.append((f, "set 2/0x56"))
                elif step == 2:
                    if f == second and not pending:
                        pending = True
                        events.append((f, "forward+P latched"))
                    if a.b0 != 0 and count == 1 and pending:
                        pending, count, step = False, 2, 3
                        a.set(0x57)
                        events.append((f, "set 2/0x57"))
            elif step == 3:
                a.move()
                if a.b0 != 0:
                    step, vx, vy = 4, 0x40000, 0x70000
                    events.append((f, "takeoff"))
            elif step == 4:
                # pl_jump_sub = pl_rate_add + pure land_pos_ck; no clamp.
                y += vy
                vy -= 0x6000
                vx -= 0x8000
                if vx == 0:
                    step = 5
                a.move()
            elif step == 5:
                y += vy
                vy -= 0x6000
                a.move()
                if (y >> 16) + struct.unpack_from("b", a.anim, a.cur + 11)[0] < 0:
                    step, y = 6, 0
                    a.set(0x58)
                    events.append((f, "land; set 2/0x58"))
            else:
                a.move()
        trace.append(a.anim[a.cur + 9])
        a.seen(f, held_box=True)
    raise RuntimeError("Kyo path did not finish in 300 frames")


DM_BOUND_TBL = 0x3C7E80   # u8[.][2]: (fall, bounce) dm_vector_tbl index per ATKBOX+0x0A (dm_rate_set)
DM_VECTOR_TBL = 0x3C7FB0  # s32[.][4]: vel_x, acc_x, vel_y, acc_y
DAMAGE_TBL = 0x3CFEF0     # u8 by def+0x187: kind-1 anim set by dm_down_init


KNOCKDOWN_187 = {0x12: 18, 0x18: 24}  # grounded dm_set_nml_jmp__536: dkihon -> dm_down, pdown -> dm_dpsy


def knockdown_exit(dch, launch, ground_time, kind, quick_rise=False):
    """Defender dispatches of pl_dm40..45 (0x186 = 4: dm_down / dm_dpsy) up to and including
    the one that calls move1_exit_set; dispatch 1 = pl_dm40 (+ pl_dm41 in the same call).
    41: fall (dm_rate_set 0) until land_pos_ck with vel_y < 0, anim 0x14, 6-tick timer (42);
    then dm_rate_set 1 + anim 0x15 bounce (43) until landing, ground timer 0x1B0 += 8, anim 0x16
    (44 counts it down, no move on the tick it ends), anim 0x19 get-up (45) exits on frm_flags < 0.
    Grounded defender on flat ground, no quick rise (down_esc_ck), no 0x1E7 +15 extension.
    Checked against the original MIPS (try/session51_wakeup.py, all 48 defenders x 2 kinds).
    quick_rise (training menu SAFE FALL): down_esc_ck fires on the first pl_dm42 dispatch
    (the earliest two-punch input, def +0x1E6 == 1); down_esc_set -> routine (0, 0xC): pl_mv0C0 lands and sets anim (0, 0x3E),
    pl_mv0C1 plays it until frm_flags < 0, pl_mv0C2 counts 0x1C = 6 and calls move1_exit_set.
    The pl_dm43 +15 option (TACTICAL RECOVERY) is ground_time + 15. Both checked by try/session52_quickrise.py."""
    def vec(i):
        o = DM_VECTOR_TBL + 16 * (elf_u16(DM_BOUND_TBL + (2 * launch + i & ~1)) >> 8 * (2 * launch + i & 1) & 0xFF)
        return [struct.unpack("<i", struct.pack("<I", elf_u32(o + 4 * k)))[0] for k in (2, 3)]
    anim = elf_u32(DAMAGE_TBL + (kind & ~3)) >> 8 * (kind & 3) & 0xFF
    a = _Anim(dch, 1, anim)
    lands = lambda: (y >> 16) + struct.unpack("b", a.anim[a.cur + 11:a.cur + 12])[0] < 0
    y, (vy, ay), step, t, g = 0, vec(0), 1, 0, ground_time
    for f in range(1, 400):
        if step in (1, 3):
            y += vy
            vy += ay
            if lands() and vy < 0:
                y = 0
                if step == 1:
                    step, t = 2, 6
                    a.set(0x14)
                else:
                    step, g = 4, g + 8
                    a.set(0x16)
            a.move()
        elif step == 2:
            if quick_rise:
                q = _Anim(dch, 0, 0x3E)
                q.move()
                n = 1
                while not q.b3 & 0x80:
                    q.move()
                    n += 1
                return f + 1 + n + 6
            a.move()
            t -= 1
            if t == 0:
                step, (vy, ay) = 3, vec(1)
                a.set(0x15)
        elif step == 4:
            g -= 1
            if g <= 0:
                step = 5
                a.set(0x19)
            else:
                a.move()
        else:
            if a.b3 & 0x80:
                return f
            a.move()
    raise AssertionError("knockdown did not end")


def super_freeze_path(ch, base, strength):
    """Yuri pl1c_sp80..85 / Orochi Iori pl1f_sp70..75 + pl_suki_move, flat ground, no contact.

    Frames are the attacker's own invocation-frames (frame 1 = sp80/sp70 pl_char_set): its
    own 0x1A4 lets it dispatch throughout the freeze (pl_move_2 0x267BE8). Returns
    (total, act_end, trace, set_frame, release_frame). See docs/chardata.md session 45.
    """
    yuri = ch == 28
    tbl = 0x38FA20 if yuri else 0x3900A0  # pl1c_sp82_tbl / pl1f_sp72_tbl: (vel_x, vel_y)
    a = _Anim(ch, 2, base + strength)
    step, frozen, y, vx, ax, vy, ay = 1, False, 0, 0x80000, -0x8000, 0, 0
    s_frame = r_frame = None
    trace = []
    for f in range(1, 301):
        if f > 1:
            if step == 1:  # sp81/sp71: frm_03 != 0 sets own 0x1A4 before char_move
                if a.b0 != 0:
                    step, frozen, s_frame = 2, True, f
                a.move()
            elif step == 2:  # sp82/sp72: char_move first
                a.move()
                if a.b0 < 0:
                    step, ax, ay = 3, -0x8000, -0x6000
                    vx, vy = elf_u32(tbl + 8 * strength), elf_u32(tbl + 8 * strength + 4)
                else:
                    if a.b0 == 2:
                        a.b0, vx, ax = 0, 0x80000, -0x8000
                    if a.b0 == 0:
                        if frozen:  # clear 0x1A4, super_time_set
                            frozen, r_frame = False, f
                        vx += ax
                        if vx < 0:
                            vx = ax = 0
            elif step == 3:  # sp83/sp73: vel_x < 0 ends the slide; char_move either way
                if vx < 0:
                    step = 4
                else:
                    if a.b0 == 0:
                        y += vy
                        vy += ay
                    vx += ax
                a.move()
            elif step == 4:  # sp84 switches to 2/(0x35+str) when falling; sp74 keeps the anim
                y += vy
                vy += ay
                if vy < 0:
                    step = 5
                    if yuri:
                        a.set(0x35 + strength)
                a.move()
            elif step == 5:  # sp85/sp75: landing sets 2/(0x38|0x41 + str) without char_move
                y += vy
                vy += ay
                if (y >> 16) + struct.unpack_from("b", a.anim, a.cur + 11)[0] < 0:
                    step, y = 6, 0
                    a.set((0x38 if yuri else 0x41) + strength)
                elif a.b0 == 0:
                    a.move()
            else:  # pl_suki_move
                if a.b3 & 0x80:
                    return f, a.act_end, trace, s_frame, r_frame
                a.move()
        trace.append(a.anim[a.cur + 9])
        a.seen(f, held_box=True)
    raise RuntimeError("super path did not finish in 300 frames")


def _freeze_numbers(n, fz, ch):
    """Attach the explicit freeze record. Collision is skipped while either 0x1A4 is set
    (check 0x14611C); a hit during the 0x14D hold replaces it (hs_timer_set).
    Block advantage is kept for boxes after the later resume tick R+N+1: every hit or
    guard resets the defender to routine 1/1/0 step 0 (damage_set), pl_dm_init0 clears
    hb_step, so blockstun restarts per guarded hit; hs_timer_set gives both players the
    same hitstop on hit and guard (lv 2/4, ee_interp). Earlier boxes can land while the
    opponent is still held in its pre-freeze state (guardability unknown): null.
    The last box is dm_kind 0x12 (dm_set_dkihon -> 18 dm_down) or 0x18 (dm_set_pdown ->
    24 dm_dpsy): a knockdown (pl_dm40..45), so only adv_hit_last is given, from
    knockdown_exit per defender (exit dispatch D plays the role of hit_back length + 1, as
    pl_dm11 exits on the dispatch that reads the -1): adv = D - 1 - remaining frames;
    adv_hit_last = the minimum over the 48 defenders, all of them in n["knockdown"].
    Earlier boxes stay null (0x10/0x11 on an airborne defender go to dm_set_down, and
    whether every hit connects as hitstun is not simulated)."""
    n["freeze"] = fz
    late = fz["opponent_resume"]["opponent_first_at_release"]
    for b in n.get("boxes") or []:
        for key in ("adv_hit", "adv_counter"):
            if key in b:
                b[key] = None
        if b["frame"] <= late:
            b["adv_block"] = None
    for key in ("adv_hit", "adv_counter", "adv_hit_last"):
        if key in n:
            n[key] = None
    boxes = n.get("boxes") or [{}]
    n["adv_block"] = boxes[0].get("adv_block")
    last = [b for b in boxes if b.get("new_hit")][-1:]
    n["adv_block_last"] = last[0]["adv_block"] if last else None
    if not last:
        return
    hit = entry(elf_u16(PL_HIT_TBL + ch * 2))
    atk = u32(hit, u32(hit, 8) + 16)
    a = hit[atk + 32 * last[0]["atk"]:atk + 32 * (last[0]["atk"] + 1)]
    kind = KNOCKDOWN_187.get(a[0x0D])
    if kind is None:
        return
    rem = n["total"] - last[0]["frame"] - END_FRAMES
    by = {NAMES[d][0]: knockdown_exit(d, a[0x0A], a[0x1C], kind) - 1 - rem for d in range(len(NAMES))}
    qr = {NAMES[d][0]: knockdown_exit(d, a[0x0A], a[0x1C], kind, quick_rise=True) - 1 - rem
          for d in range(len(NAMES))}
    ext = {NAMES[d][0]: knockdown_exit(d, a[0x0A], a[0x1C] + 15, kind) - 1 - rem for d in range(len(NAMES))}
    n["adv_hit_last"] = last[0]["adv_hit"] = min(by.values())
    n["adv_hit_last_safe_fall"] = min(qr.values())
    n["adv_hit_last_tactical_recovery"] = min(ext.values())
    n["knockdown"] = {"reaction": {18: "dm_down", 24: "dm_dpsy"}[kind], "def_0x187": kind,
                      "launch": a[0x0A], "ground_time": a[0x1C] + 8,
                      "adv_hit_last": {"min": min(by.values()), "max": max(by.values()), "by_defender": by},
                      "safe_fall": {"min": min(qr.values()), "max": max(qr.values()),
                                    "grooves": "A N K (def +0x1E6)",
                                    "input": "two punches on the first pl_dm42 tick (earliest; CPU only on the last)"},
                      "tactical_recovery": {"min": min(ext.values()), "max": max(ext.values()),
                                            "grooves": "C P S (def +0x1E7)", "input": "two punches held on landing (pl_dm43 +15)"},
                      "assumes": "grounded defender, flat ground, every hit connects; adv_hit_last = no option; "
                                 "versus Sys+0x182 == 0 (training sets other cases); original-MIPS checks "
                                 "try/session51_wakeup.py, try/session52_quickrise.py"}


def _box_timeline(ch, trace):
    """Frame-step attack indices -> the summary format, preserving airborne loops.
    No animation flags: this is an executed sequence, including early anim switches."""
    hit = entry(elf_u16(PL_HIT_TBL + ch * 2))
    atk = u32(hit, u32(hit, 8) + 16)
    out = []
    for ai in trace:
        a = hit[atk + 32 * ai:atk + 32 * (ai + 1)] if ai else b""
        fields = (0, ai, a[9] if ai else 0, a[0x13] if ai else 0,
                  a[8] & 0x7F if ai else 0, a[0x0E] if ai else 0)
        if out and out[-1][1:] == fields:
            out[-1] = (out[-1][0] + 1, *fields)
        else:
            out.append((1, *fields))
    return out


def _sim(r):
    """(total, act_end) from a frame-step sim -> override keys."""
    return {"total": r[0], "act_end": r[1]}


def _code_driven():
    """(ch, kind, no) -> override, each traced in the character's handler (docs/chardata.md)."""
    out = {}
    # Guile far HK (pl03_nml_k00, 0x202 >= 0x36): step 3 = pl03_nml_k03, a hop (vel_y 0x20000,
    # acc_y -0x9C00) with no pl_char_move: record 0 holds until landing, then frm_time = 1
    out[(3, 3, 11)] = {"rec0": land_frame(0x20000, -0x9C00) - 1,
                       "why": "hop: record 0 held until landing (pl03_nml_k03)"}
    # Guile fb+LK (pl03_nml_k00 str 0, lever_act & 0xC, 0x1B5 == 0): step 5 = pl03_nml_k05
    # jumps (vel 4.0/3.0, acc_y -0x8000) on frm_03; k06 lands into anim 3/0x22, then step 4
    out[(3, 3, 0x21)] = {**_sim(guile_hop_total(3, 3, 0x21, 0x40000, 0x30000, -0x8000, 0x22)),
                         "air_btn": 0,  # k05 sets 0x157 on frame 3, box frames 7-11; LK (0x142 = 0)
                         "why": "jump on frm_03 + landing anim 0x22 (pl03_nml_k05/k06); hit str 0x20 (airborne LK, dm_set_h_back)"}
    # Ryu Shoryuken (pl00_sp00 vel/acc by strength 0x142, landing anim 2/(3 + str))
    # Same 4-step handler (sp0_tbl ends in pl_suki_move): Ken pl01_sp00 (own speeds), Akuma
    # pl0d_sp000, Evil Ryu pl0f_sp000, Shin Akuma pl2d_sp000 (Ryu's speeds)
    ryu = ((0x40000, 0x50000), (0x60000, 0x70000), (0x80000, 0x90000))
    ken = ((0x40000, 0x50000), (0x78000, 0x78000), (0xB0000, 0xA0000))
    for ch, tag, vels in ((0, "pl00_sp00", ryu), (1, "pl01_sp00", ken), (13, "pl0d_sp000", ryu),
                          (15, "pl0f_sp000", ryu), (45, "pl2d_sp000", ryu)):
        for s, (vx, vy) in enumerate(vels):
            out[(ch, 2, s)] = {**_sim(syoryu_total(ch, 2, s, vx, vy, -0x8000, -0x6000, 3 + s)),
                               "why": f"air arc + landing anim ({tag}..)"}
    # Sakura Shououken (pl0b_sp10 anim 2/(0xA + str), vel_x 6.0 slide; pl0b_sp11 jump
    # vel_y 5.0/6.0/7.5 by 0x142; pl0b_sp12 lands into 2/0xD)
    for s, vy in enumerate((0x50000, 0x60000, 0x78000)):
        out[(11, 2, 0xA + s)] = {**_sim(sakura_total(11, 2, 0xA + s, vy, 0xD)),
                                 "why": "slide + jump on frm_03 > 0, landing anim 2/0xD (pl0b_sp10..13)"}
    # Dan Koryuken (pl21_sp00 anim 2/(4 + str), vel 3/5, 5/7, 7/9, acc -0x8000/-0x6000)
    for s, v in enumerate(((0x30000, 0x50000), (0x50000, 0x70000), (0x70000, 0x90000))):
        out[(33, 2, 4 + s)] = {**_sim(dan_total(33, 2, 4 + s, *v, -0x8000, -0x6000)),
                               "why": "air arc, frm_03 hold until landing (pl21_sp00..03)"}
    # Sagat Tiger Uppercut (pl09_sp00 anim 2/str, vel 4/6, 6/7.5, 8/9, landing anim 2/(3 + str))
    for s, v in enumerate(((0x40000, 0x60000), (0x60000, 0x78000), (0x80000, 0x90000))):
        out[(9, 2, s)] = {**_sim(sagat_total(9, 2, s, *v, -0x8000, -0x6000, 3 + s)),
                          "why": "air arc + landing anim (pl09_sp00..05)"}
    # Joe Tiger Kick (pl22_sp00 anim 2/(5 + str), vel 4/5, 6/7, 8/9)
    for s, v in enumerate(((0x40000, 0x50000), (0x60000, 0x70000), (0x80000, 0x90000))):
        out[(34, 2, 5 + s)] = {**_sim(joe_total(34, 2, 5 + s, *v, -0x8000, -0x6000)),
                               "why": "air arc, frm_03 hold until landing (pl22_sp00..03)"}
    # Terry Rising Tackle: the first box precedes takeoff; all boxes are kind 1,
    # outside dm_set_h_back's kind-0 airborne override.
    for strength, vy in enumerate((0x50000, 0x70000, 0x90000)):
        trace = []
        result = terry_total(18, 2, 0xB + strength, vy, trace)
        out[(18, 2, 0xB + strength)] = {**_sim(result),
                                       "timeline": _box_timeline(18, trace),
                                       "why": "air arc + apex 2/0xE + landing 2/0xF (pl12_sp20..23)"}
    # Rugal Genocide Cutter: first box precedes takeoff; all boxes are kind 1.
    for strength, vy in enumerate((0x50000, 0x70000, 0x90000)):
        trace = []
        result = rugal_total(25, 2, 0xE + strength, vy, strength, trace)
        out[(25, 2, 0xE + strength)] = {**_sim(result), "timeline": _box_timeline(25, trace),
                                       "why": "air arc + apex/landing anims (pl19_sp30..32)"}
    # Terry Crack Shoot: sp31 sets 0x157 before the boxes; sp32 clears on land.
    for strength, vy in enumerate((0x60000, 0x70000, 0x80000)):
        trace = []
        result = terry_crack_total(18, 2, 0x10 + strength, vy, trace)
        out[(18, 2, 0x10 + strength)] = {**_sim(result), "timeline": _box_timeline(18, trace),
                                        "air_btn": strength,
                                        "why": "air arc + landing 2/0x13 (pl12_sp30..32); airborne hit rule"}
    # Yuri Haoh Shoukou Ken-style super 2/0x32.. (pl1c_sp80..85) and Orochi Iori 2/0x3E..
    # (pl1f_sp70..75): own-clock sims; opponent freeze/hold timing is conditional on
    # player_move_main order (docs/chardata.md sessions 34/40/45), so it is exported as a
    # separate record and advantages are left null
    for ch, base in ((28, 0x32), (31, 0x3E)):
        for strength in range(3):
            total, act_end, trace, s, r = super_freeze_path(ch, base, strength)
            hold = 2 + 2 * strength  # super_time_set 0x298CB0: opponent 0x14D
            out[(ch, 2, base + strength)] = {
                "total": total, "act_end": act_end, "timeline": _box_timeline(ch, trace),
                "why": f"super-freeze path ({'pl1c_sp80..85' if ch == 28 else 'pl1f_sp70..75'}); own-clock frames",
                "freeze": {"clock": "attacker invocation-frames",
                           "set_frame": s, "release_frame": r, "opponent_hold": hold,
                           "own_throw_protect": (4, 10, 18)[strength],
                           "opponent_dispatch_skipped": {"min": 48, "max": 50},
                           "opponent_resume": {"attacker_first_at_release": r + hold,
                                               "opponent_first_at_release": r + hold + 1},
                           "assumes": "flat ground, no contact/interruption/simultaneous super, +0x15E zero; "
                                      "order per player_move_main (Rnd()&1); pls1f_set objects (Iori) are effect-pool works with no hit-chain entry (no attack boxes)"}}
    # Jump normals (kind 3 no 18..29, pl_jatck_set): the anim runs until the jump arc lands;
    # pl_land_set leaves wait_timer 0, so pl_mv032 takes input on the next frame. Advantage
    # is for the deepest hit (last airborne frame); the hit uses dm_set_h_back's airborne rule
    # (0x157 is set for the whole jump): LP/LK (0x142 = 0) -> 0x20, M/H -> 0
    for ch in range(len(NAMES)):
        for no in range(18, 30):
            out.setdefault((ch, 3, no), {"jump": True, "air_btn": 0 if (no - 18) % 3 == 0 else 1,
                                         "why": "jump normal: deepest hit, landing recovery 0 (pl_land_set); airborne hit rule"})
    return out


CODE_DRIVEN = {}


def frame_summary(summ, stun, code=None):
    n = frame_numbers(summ, stun, code)
    if not n:
        return None
    r = (f"startup {n['startup']} (community {n['startup_community']}) active {n['active']} recovery {n['recovery']} total {n['total']}"
         f" | str {n['str']}: hitstun {n['hitstun']} blockstun {n['blockstun']} adv hit {n['adv_hit']:+d} block {n['adv_block']:+d}")
    if n["adv_counter"] is not None:
        r += f" counter {n['adv_counter']:+d}"
    if len(n["boxes"]) > 1:
        r += " | boxes " + " ".join(f"{'+' if x['new_hit'] else '/'}f{x['frame']}:{x['adv_hit']:+d}/{x['adv_block']:+d}" for x in n["boxes"])
    if "code" in n:
        r += f" | {n['code']}"
    return r


if __name__ == "__main__":
    main()
