"""Frame data, label layer: names, inputs and meter for each animation (D55).

Move labels from the code (charset_calls over asm/), the game's command list, community names
(tools/framedata_names.json) and the motion-table inputs, cached for all characters in
build/framedata_labels.pkl (all_labels). Uses the disc layer only."""
import functools, json, os, pickle, re, struct
from symbol_addrs import iter_symbols
from charset_calls import _callers, asm_glob, calls, full_asm, command_conditions, elf_offset, table_calls, values
from fd_disc import ELF, NAMES, _elf, elf_u16, elf_u32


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
                # D80: super_ok_ck2 0x297C50 and pl_sp_ok_ck2 0x297D80 return 0 unless +0x157 is set (Yun
                # cmd_sp_ranbu_ck, Athena cmd_sp_arrow_ck / cmd_arrow_ck, the air tatsus and air fireballs)
                # air-only when it calls no ground check too (Ken cmd_senpu_ck calls both: 214K works standing)
                fns = {re.sub(r"_[0-9A-F]{8}$", "", c) for c in re.findall(r"\bjal\s+(\w+)", text)}
                air = air or (bool(fns & {"super_ok_ck2", "pl_sp_ok_ck2"}) and not fns & {"super_ok_ck", "pl_sp_ok_ck"})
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
    cpu = cpu_specials(ch)  # D67: ids the CPU scripts set (no input checker; labels say "CPU")
    SPECIALS[ch] = {"ids": sp_ids, "inputs": sp_inputs, "super": sp_super, "air": sp_air, "handlers": handler_ids,
                    "names": sp_names, "cpu": cpu}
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

    def cpu_sets(fn, i):  # the CPU sets special id i and its handler for that id reaches fn
        return i in cpu["ids"] and (i not in cpu["steps"] or fn in cpu["steps"][i])

    def ids_text(fn):
        return "special " + "/".join(f"{i}" + (f" {sp_ids[i]}" if i in sp_ids else " CPU" if cpu_sets(fn, i) else "")
                                     for i in handler_ids_of(fn))

    def describe(fn):
        return f"{ids_text(fn)} [{fn}]" if handler_ids_of(fn) else fn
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
        ids = handler_ids_of(fn)
        vals = [x for i in ids for x in sp_inputs.get(i, [])]
        if not vals or None in vals:
            return None
        # D81: an air-only checker (sp_air: +0x157 gate) takes its motion in a jump (Rugal / God Rugal jdsmash)
        pre = "j." if all(sp_air.get(i) for i in ids if i in sp_inputs) else ""
        return tuple(" / ".join(dict.fromkeys(pre + v[i] for v in vals)) for i in (0, 1))
    chains = {}
    src = {}  # (kind, no) -> handler that labelled it

    def rank(fn):  # 2: an input checker sets a special id of this handler, 1: only the CPU does (D67), 0: neither
        ids = handler_ids_of(fn)
        return 2 if any(i in sp_ids for i in ids) else 1 if any(cpu_sets(fn, i) for i in ids) else 0
    # D62: call sites traced by hand (tools/framedata_names.json "char_set") join the resolved ones
    traced = [(tu, e["fn"], frozenset({(int(m.split("/")[0]), 0)}), frozenset({(int(m.split("/")[1]), 0)}))
              for e in _traced_char_set(ch) for m in e["moves"]]
    unreachable = {(e["fn"], tuple(int(x) for x in m.split("/"))) for e in _traced_char_set(ch)
                   for m in e.get("unreachable", [])}  # resolver over-approximations, with evidence
    for t, fn, kind, no in list(calls(tu + "*")) + traced:
        what = describe(fn)
        if fn not in chains:
            chains[fn] = {}
            for path in asm_glob(f"{t}/{fn}.s"):
                chains[fn] = strength_chain(path)
        for kd, _ in values(kind):
            for n, st in values(no):
                if (fn, (kd, n)) in unreachable:
                    continue
                # first handler wins, except that a special id an input checker sets wins over one
                # no checker sets (D62: King's special 2 pl1d_sp20 shares Trap Shot's 2/15, 2/16),
                # and one only the CPU sets wins over one nothing sets (D67)
                if (kd, n) not in out or (kd, n) in src and rank(src[(kd, n)]) < rank(fn):
                    st = st or chains[fn].get(n, "")   # D81: a constant set on one strength's branch (2/0x4D H)
                    inputs[(kd, n)], names[(kd, n)] = ids_input(fn), ids_name(fn, st)
                    meter[(kd, n)] = ids_meter(fn)
                    out[(kd, n)], src[(kd, n)] = f"{what} {st}".rstrip(), fn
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
            what = f"{ids_text(fn)} [{fn} via {tbl}]"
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
BTN_GROUP = {"cmd_PP_check": "PP", "cmd_PPP_check": "PP", "cmd_KK_check": "KK", "cmd_KKK_check": "KK",
             # D80: one fixed button, +0x4FE & 0x10 / 0x400 (Geese com_dead / com_dead_sw, Rock cmd_sp_rave_ck / _ck2)
             "lk_sp_ck": "LK", "hp_sp_ck": "HP"}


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
    # D80: a button-group check after pl_special_set only picks a variant (Yun cmd_tora_ck: 214P sets timer 1,
    # cmd_PP_check clears it to 0 when it fails, and pl2c_sp30 plays 2/0x12 + strength at timer 0, 2/0x15 at 1)
    if "pl_special_set" in calls_:
        i = calls_.index("pl_special_set")
        calls_ = calls_[:i] + [c for c in calls_[i:] if c not in BTN_GROUP]
    calls_ = [c for c in calls_ if c.endswith("_check") or c in BTN_GROUP]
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


def _fn_table(tbl, prefix, limit=64):
    """function names of a jump table at symbol tbl, read until an entry is not a `prefix*` function
    or another symbol (the next table) starts."""
    syms = {name: address for name, address, _ in iter_symbols()}
    by_addr = {v: k for k, v in syms.items()}
    out, base = [], syms.get(tbl)
    while base and len(out) < limit and not (out and base + 4 * len(out) in by_addr):
        fn = by_addr.get(elf_u32(base + 4 * len(out)))
        if not fn or not fn.startswith(prefix):
            break
        out.append(fn)
    return out


def _sp_rewrites(path):
    """{case id: id stored} for `sh K, 0x200` in an emNN_special_ck (D67). The case is the one whose
    target is the nearest label before the store: jump table `%lo(T)` bounded by `sltiu N`, or a
    `addiu $r, $zero, K; beq $x, $r, L` compare chain."""
    with open(path) as f:
        lines = [re.sub(r"/\*.*?\*/", "", l).strip() for l in f.read().splitlines()]
    cases = {}  # label address -> case ids
    t = re.search(r"%lo\((\w+_([0-9A-F]{8}))\)", "\n".join(lines))
    n = re.search(r"sltiu\s+\$at, \$\w+, (0x[0-9A-F]+|\d+)", "\n".join(lines))
    if t and n:
        for i in range(int(n.group(1), 0)):
            cases.setdefault(elf_u32(int(t.group(2), 16) + 4 * i), set()).add(i)
    for k, l in enumerate(lines):
        m = re.match(r"beq\s+\$\w+, \$(\w+), \.L([0-9A-F]{8})$", l)
        if m:
            for prev in reversed(lines[max(0, k - 2):k]):
                mm = re.match(r"addiu\s+\$" + m.group(1) + r", \$zero, (0x[0-9A-F]+|\d+)$", prev)
                if mm:
                    cases.setdefault(int(m.group(2), 16), set()).add(int(mm.group(1), 0))
                    break
    out = {}
    for k, l in enumerate(lines):
        m = re.match(r"sh\s+\$(\w+), 0x200\(", l)
        if not m:
            continue
        v = next((int(mm.group(1), 0) for prev in reversed(lines[max(0, k - 3):k])
                  for mm in [re.match(r"addiu\s+\$" + m.group(1) + r", \$zero, (0x[0-9A-F]+|\d+)$", prev)] if mm), None)
        lab = next((int(mm.group(1), 16) for prev in reversed(lines[:k])
                    for mm in [re.match(r"(?:jlabel )?\.L([0-9A-F]{8}):?$", prev)] if mm), None)
        for c in cases.get(lab, ()) if v is not None else ():
            out[c] = v
    return out


def cpu_words(ch):
    """Attack words (em_atck_read 0x18B5E0) of the special, super and jump-attack ops in every CPU script
    of character ch (tools/em_dump.py: em file sections and the character's lib scripts)."""
    import em_dump
    out, (L, d) = em_dump.dump(ch)
    n = elf_u32(em_dump.EMLIB_LIMIT + (ch & ~3)) >> (8 * (ch & 3)) & 0xFF
    for i in range(n):
        em_dump.decode(d, L + em_dump.u32(d, L + 4 * i), out, hdr=False)
    return [int(m.group(1), 16) for l in out
            for m in [re.match(r"\s*(?:special|super|jump_atk atk=)\s*(0x[0-9a-f]{4})", l)] if m]


def cpu_specials(ch):
    """D67: special ids (PLW+0x200) the CPU sets. em_read4/em_read50 (and em_jatck_ck for jump attacks) pass
    the script's attack word to em_atck_read: bits 0x1800 = special, id (w >> 4) & 0x3F, strength w >> 13
    (docs/mechanics.md). emNN_special_ck may then store another id (Evil Ryu 3 -> 15 at 0x1F83A4). The CPU runs
    em_mv8_jmp -> emNN_special, which is plNN_special except for three characters with their own table
    (Kim pl15_sp_tbl__381, Yamazaki em17_sp_tbl, Raiden pl18_emsp_tbl).
    {"ids": {id: {strength}}, "rewrites": {from: to}, "steps": {id: {fn}} where the CPU's handler differs}."""
    tu = f"pl{ch:02x}"
    ids = {}
    for w in cpu_words(ch):
        if w & 0x1800:
            ids.setdefault((w >> 4) & 0x3F, set()).add(w >> 13)
    rewrites = {}
    for path in asm_glob(f"{tu}*/em{ch:02x}_special_ck.s"):
        rewrites = _sp_rewrites(path)
    for a, b in rewrites.items():
        if a in ids:
            ids.setdefault(b, set()).update(ids[a])
    def table(name):  # the handler table a dispatcher indexes with +0x200 (None: `j plNN_special`)
        for path in asm_glob(f"{tu}*/{name}.s"):
            m = re.search(r"%lo\((\w+)\)", open(path).read())
            return m and _fn_table(m.group(1), tu)
    em_tbl, pl_tbl = table(f"em{ch:02x}_special"), table(f"{tu}_special") or []
    steps = {}
    for i in ids:
        if em_tbl and i < len(em_tbl) and (i >= len(pl_tbl) or em_tbl[i] != pl_tbl[i]):
            fn = em_tbl[i]
            steps[i] = {fn}
            for path in asm_glob(f"{tu}*/{fn}.s"):
                for t in re.findall(r"%lo\((\w+)\)", open(path).read()):
                    steps[i].update(_fn_table(t, tu))
    return {"ids": ids, "rewrites": rewrites, "steps": steps}


def _traced_char_set(ch):
    """Hand-traced pl_char_set call sites of a character: [{"fn", "moves", "evidence"}] (D62)."""
    with open(NAMES_JSON) as f:
        return json.load(f).get("char_set", {}).get(NAMES[ch][0], [])


def _traced(ch):
    """Hand-traced command-list entries of a character: [{"entry", "ids" | "moves", "evidence"}]."""
    with open(NAMES_JSON) as f:
        return json.load(f).get("cmdlist", {}).get(NAMES[ch][0], [])


def strength_chain(path):
    """{animation: "L"/"M"/"H"} for a handler that picks the animation by strength with a compare
    chain: lbu $r, 0x142(wk); [addiu $k, $zero, K;] beq $r, $k, L / beqz $r, L with
    `addiu $a2, $zero, N` in the delay slot (Ken pl01_spb0: L 0x2F, M 0x32, H 0x35). D61. D81: also
    `bne $r, $k, L` whose fall-through sets `addiu $a2, $zero, N` before its first jal pl_char_set
    (God Rugal pl2e_sp31: H 0x4D)."""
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
        m = re.match(r"bne\s+\$(\w+), \$(\w+), \.L\w+$", l)
        if m and m.group(1) == reg and consts.get(m.group(2)) in (0, 1, 2):
            a2 = None
            for f in lines[k + 2:]:   # the fall-through: strength == K
                d = re.match(r"addiu\s+\$a2, \$zero, (0x[0-9A-F]+|\d+)$", f)
                if d:
                    a2 = int(d.group(1), 0)
                if re.match(r"(jal|jr|b|beq|bne|beqz|bnez)\s", f):
                    if a2 is not None and re.match(r"jal\s+pl_char_set$", f):
                        out.setdefault(a2, "LMH"[consts[m.group(2)]])
                    break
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


# D72: per-character kind-3 layouts that differ from NML, (label, input) per animation. Dhalsim (pl05, src/pl05.c):
# pl05_sit_p00 / pl05_sit_k00 pick NML_ANIM_CROUCH_* (12-17) only while lever_act & 8 (back) and otherwise 0x1E-0x23
# (30-35; the kicks are slides that pl05_sit_k02 ends in 36-38); pl05_jatck_set picks 18-29 only with back held and
# otherwise adds 0x15 (39-50). The harness saw it (try/fd_measure 05_hit_0: 1LP plays 3/12, 2LP 3/30, nj.LP 3/39).
# D80: the standing normals too: pl05_nml_p00 / pl05_nml_k00 pick the even slot (0-10, NML's "close") only while
# +0x206 & 8 (back held) and the odd one otherwise, at any range (no distance test), so 5MK never played 3/8.
# D83: Blanka pl07_nml_p00 0x1D7440 plays 0x1F for MP under distance 0x30 while +0x206 & 0xC (forward or back). Kyosuke
# pl25_nml_k00 0x2407D0 plays 0xB for every standing HK (no distance test); 0xA is pl25_sit_k00 0x240980's, HK while
# crouching with +0x206 & 4 (down-forward), its step 2 = pl25_nml_k02 0x240870 (jump cancel on hit).
NML_CHAR = {5: {},
            7: {31: ("close f/b+MP [pl07_nml_p00]", "6MP / 4MP")},
            37: {10: ("df+HK [pl25_sit_k00]", "3HK"), 11: ("stand HK [pl25_nml_k00]", "5HK")}}
for i, b in enumerate(("LP", "MP", "HP", "LK", "MK", "HK")):
    NML_CHAR[5][2 * i] = (f"back {b} [pl05_nml_{b[1].lower()}00]", "4" + b)
    NML_CHAR[5][2 * i + 1] = (f"stand {b} [pl05_nml_{b[1].lower()}00]", "5" + b)  # D74: not "far", any range
    NML_CHAR[5][12 + i] = (f"back crouch {b} [pl05_sit_{b[1].lower()}00]", "1" + b)
    NML_CHAR[5][18 + i] = (f"neutral jump back+{b} [pl05_jatck_set]", "nj.4" + b)
    NML_CHAR[5][24 + i] = (f"diagonal jump back+{b} [pl05_jatck_set]", "j.4" + b)
    NML_CHAR[5][30 + i] = (f"crouch {b} [pl05_sit_{b[1].lower()}00]" + (" (slide)" if i >= 3 else ""), "2" + b)
    NML_CHAR[5][39 + i] = (f"neutral jump {b} [pl05_jatck_set]", "nj." + b)
    NML_CHAR[5][45 + i] = (f"diagonal jump {b} [pl05_jatck_set]", "j." + b)


def nml_labels(ch):
    """(3, no) -> label of the shared kind-3 layout with the character's NML_CHAR entries over it."""
    out = {(3, k): v for k, v in NML.items()}
    out.update({(3, k): v[0] for k, v in NML_CHAR.get(ch, {}).items()})
    return out


CACHE = "build/framedata_labels.pkl"


def _cache_key():
    # Stats every asm file (~50 ms warm, measured 2026-10-27): cheap next to a cache miss, and
    # dir mtimes alone would miss in-place .s edits.
    key = [os.stat(p).st_mtime_ns for p in
           ("tools/framedata.py", "tools/fd_disc.py", "tools/fd_labels.py", "tools/charset_calls.py",
            "tools/symbol_addrs.py", "config/symbol_addrs.txt", "tools/em_dump.py", "tools/afs.py", ELF,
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


def move_input(cache, ch, k, no):
    """(input, input_checked) or None for an animation, following the label's source (dump: NML and
    SYS_ANIM first, then the character's own labels)."""
    if k == 3 and no in NML_CHAR.get(ch, {}):
        return (NML_CHAR[ch][no][1],) * 2
    if k == 3 and no in NML:
        return (NML_INPUT[no], NML_INPUT[no])
    if (k, no) in SYS_ANIM:
        return None
    return cache["input"][ch].get((k, no))


def move_name(cache, ch, k, no):
    """(source, name) or None, following the label's source like move_input."""
    if (k == 3 and (no in NML or no in NML_CHAR.get(ch, {}))) or (k, no) in SYS_ANIM:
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
