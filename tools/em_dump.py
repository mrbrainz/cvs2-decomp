"""Decode CPU AI scripts (em file, em_tbl_tbl) per character. Disc-derived output: keep under assets/ or try/.
usage: python3 tools/em_dump.py CH [CH...]   (CH decimal or 0x..)"""
import struct, sys
sys.path.insert(0, __import__("os").path.dirname(__file__))
from framedata import elf_u16, elf_u32, NAMES
from afs import entry

EM_TBL_TBL = 0x003CC270
EMLIB_LIMIT = 0x00389800
# operand words per opcode, from the skip scanner tables (if_read*/es_read60_tbl)
G0 = {0: 1, 4: 1, 6: 1, 7: 1, 0xd: 1, 0xe: 2, 0xf: 2}
G1 = {0: 1, 1: 1, 2: 1, 3: 1, 4: 1, 5: 2, 6: 2, 7: 2, 0xb: 1, 0xc: 1}
COND1 = {0, 1, 3, 8, 9, 0xf, 0x10, 0x12, 0x16, 0x17, 0x1a, 0x1c, 0x1d, 0x28, 0x29}
COND = {0: "dist<={}", 1: "dist>={}", 2: "rnd 1/2", 3: "meter {:#x}", 4: "opp air", 5: "opp crouch",
        6: "opp down/getup", 7: "opp proj active", 8: "opp proj dist<{}", 9: "opp proj dist>={}",
        0xa: "opp hitbox live", 0xb: "opp jump fwd", 0xc: "opp jump neutral", 0xd: "opp jump back",
        0xe: "throw range", 0xf: "level<={}", 0x10: "level>={}", 0x11: "own proj free",
        0x12: "opp vital<{}", 0x13: "opp vital<own", 0x14: "opp rising", 0x15: "opp falling",
        0x16: "opp height<={}", 0x17: "opp height>={}", 0x1a: "own vital<{}", 0x1b: "rnd 1/4",
        0x1c: "opp char=={:#x}", 0x1d: "own char=={:#x}", 0x1e: "own 0x153", 0x25: "own 0x153",
        0x26: "own CC", 0x28: "own 0x1D7=={}", 0x29: "rnd<={}/32", 0x2a: "own MAX", 0x2b: "atck_ritu roll"}
NAMES0 = {1: "stand", 2: "crouch", 5: "normal", 6: "normal_t", 7: "approach<", 8: "react_wait", 0xa: "throw?",
          0xb: "react_wait", 0xd: "wait", 0xe: "wait2", 0xf: "wait2b", 0x10: "throw2?", 0x11: "auto_atck0f"}
NAMES1 = {0: "walk_to<=", 1: "back_to>", 2: "walk_toward", 3: "walk_t", 4: "back_t", 5: "walk_to<=,t",
          6: "back_to>,t", 7: "walk_toward,t", 8: "roll", 9: "fdash", 0xa: "bdash", 0xb: "run", 0xc: "run_until"}


def sp_names(ch):
    """special id (PLW 0x200) -> 'checker/handler' from cmd_*_ck stores and the plNN_sp_tbl jump table."""
    import glob, re
    tu = f"pl{ch:02x}"
    ids = {}
    for path in glob.glob(f"asm/nonmatchings/{tu}*/cmd_*_ck*.s"):
        lines = open(path).read().splitlines()
        for k, l in enumerate(lines):
            m = re.search(r"\bsh\s+\$(\w+), 0x200\(", l)
            if not m:
                continue
            v = 0 if m.group(1) == "zero" else None
            for prev in reversed(lines[max(0, k - 10):k]):
                mm = re.search(r"addiu\s+\$" + m.group(1) + r", \$zero, (0x[0-9A-F]+|\d+)", prev)
                if mm:
                    v = int(mm.group(1), 0); break
            if v is not None:
                ids.setdefault(v, re.sub(r"_[0-9A-F]{8}$", "", path.split("/")[-1][4:-5]))
    syms, tbl = {}, None
    for l in open("config/symbol_addrs.txt"):
        m = re.match(r"(\w+) = (0x[0-9A-Fa-f]+);(?:.*size:(0x[0-9A-Fa-f]+))?", l)
        if m:
            a = int(m.group(2), 16); syms[a] = m.group(1)
            if m.group(1).startswith(tu + "_sp_tbl__") and m.group(3) and int(m.group(3), 16) > 8 and tbl is None:
                tbl = (a, int(m.group(3), 16) // 4)
    out = {}
    for i in range(tbl[1] if tbl else 0):
        fn = syms.get(elf_u32(tbl[0] + 4 * i), "?")
        out[i] = f"{ids[i]}/{fn}" if i in ids else fn
    for i, n in ids.items():
        out.setdefault(i, n)
    return out


def special_gates(ch):
    """Read jump targets from the ELF; symbolically follow each asm case, including delay slots.

    Conditions are literal PLW field comparisons. Unknown instructions fail closed to
    UNVERIFIED rather than assigning a plausible ground/super label.
    """
    import glob, re
    paths = glob.glob(f"asm/nonmatchings/pl{ch:02x}*/em{ch:02x}_special_ck.s")
    if len(paths) != 1:
        return ["UNVERIFIED: special checker asm missing or ambiguous"]
    source = open(paths[0]).read()
    code = {}
    for m in re.finditer(r"/\* [0-9A-F]+ ([0-9A-F]+) [0-9A-F]+ \*/[ \t]+(\w+)[ \t]*([^\n]*)", source):
        code[int(m[1], 16)] = (m[2], [x.strip() for x in m[3].split(",") if x.strip()])
    count = re.search(r"sltiu\s+\$at, \$\w+, (0x[0-9A-F]+|\d+)", source)
    table = re.search(r"%hi\(([^)]+)\)", source)
    symbols = dict(re.findall(r"^(\w+) = (0x[0-9A-Fa-f]+);", open("config/symbol_addrs.txt").read(), re.M))
    base = int(symbols[table[1]], 16) if table and table[1] in symbols else None
    if table and base is None:
        suffix = re.search(r"_([0-9A-F]{8})$", table[1])
        base = int(suffix[1], 16) if suffix else None
    if table and (base is None or not count):
        return [f"UNVERIFIED: unresolved checker table @{min(code):#x}"]
    n = int(count[1], 0) if count else max(SP, default=-1) + 1

    def trace(start, special_id):
        answers, total = [], [20000]  # global step cap: per-path budgets alone grow per branch
        def run(pc, regs, conditions, budget):
            def val(x):
                return 0 if x == "$zero" else regs[x] if x.startswith("$") else int(x, 0)
            def step(addr):
                op, a = code[addr]
                if op in ("nop", "sq", "lq", "sb", "sh"): return
                if op in ("lb", "lbu", "lh", "lhu", "lw"):
                    off, reg = re.fullmatch(r"(0x[0-9A-F]+)\((\$\w+)\)", a[1]).groups()
                    owner, offset = val(reg), int(off, 16)
                    if owner == "wk":
                        regs[a[0]] = special_id if offset == 0x200 else {0x157: "air", 0x1D6: "projectile"}.get(offset, f"PLW[{off}]")
                    elif owner == "PLW[0x3AC]":
                        regs[a[0]] = f"shell[{off}]"
                    else: raise ValueError(f"load {off}({owner})")
                elif op == "paddub":
                    if val(a[2]) != 0: raise ValueError(op)
                    regs[a[0]] = val(a[1])
                elif op in ("xor", "andi", "subu", "addu", "slti", "slt", "dsll32", "dsra32"):
                    x, y = val(a[1]), val(a[2])
                    sign = {"xor": "^", "andi": "&", "subu": "-", "addu": "+", "slti": "<", "slt": "<", "dsll32": "dsll32", "dsra32": "dsra32"}[op]
                    regs[a[0]] = f"{op}({x},{y})" if op.startswith("ds") else f"({x}{sign}{y})"
                elif op == "addiu":
                    x, y = val(a[1]), val(a[2])
                    regs[a[0]] = x + y if isinstance(x, int) else x if y == 0 else f"({x}+{y})"
                else: raise ValueError(op)
            while budget:
                budget -= 1
                total[0] -= 1
                if total[0] < 0: raise ValueError("trace path limit")
                op, a = code[pc]
                if op == "jr":
                    step(pc + 4)
                    result = regs["$v0"]
                    if result != 0:
                        if result != 1: conditions = conditions + [str(result)]
                        answers.append(" & ".join(conditions) or "always")
                    return
                if op == "jal":
                    step(pc + 4)
                    if a[0] not in ("em_super_ck", "em_super3_ck", "catch_check", "Rnd"):
                        raise ValueError(a[0])
                    regs["$v0"] = {"em_super_ck": "super", "em_super3_ck": "super3"}.get(a[0], a[0])
                    pc += 8; continue
                if op == "b":
                    step(pc + 4); pc = int(a[0].split(".L")[-1], 16); continue
                if op in ("beqz", "bnez", "beq", "bne", "beql", "bgez", "blez"):
                    x = val(a[0]); y = val(a[1]) if op in ("beq", "bne", "beql") else 0
                    cmp = "==" if op in ("beqz", "beq", "beql") else "!=" if op in ("bnez", "bne") else ">=" if op == "bgez" else "<="
                    target = int(a[-1].split(".L")[-1], 16)
                    original = regs.copy()
                    step(pc + 4)
                    taken = regs.copy()
                    regs.clear(); regs.update(original if op == "beql" else taken)
                    if isinstance(x, int) and isinstance(y, int):
                        yes = {"==": x == y, "!=": x != y, ">=": x >= y, "<=": x <= y}[cmp]
                        if yes: regs.clear(); regs.update(taken)
                        pc = target if yes else pc + 8; continue
                    inverse = {"==": "!=", "!=": "==", ">=": "<", "<=": ">"}[cmp]
                    run(target, taken, conditions + [f"{x}{cmp}{y}"], budget)
                    conditions = conditions + [f"{x}{inverse}{y}"]
                    pc += 8; continue
                step(pc); pc += 4
            raise ValueError("trace limit")
        initial = {"$a0": "wk", "$sp": 0}
        if base is not None:
            # Preserve player/id/shell registers prepared before the table dispatch.
            for addr, (op, args) in sorted(code.items()):
                if op == "jr": break
                if op == "paddub" and args[2] == "$zero" and args[1] in initial:
                    initial[args[0]] = initial[args[1]]
                elif op in ("lw", "lhu") and args[1] in ("0x200($a0)", "0x3AC($a0)"):
                    initial[args[0]] = special_id if op == "lhu" else "PLW[0x3AC]"
        run(start, initial, [], 150)
        return " | ".join(dict.fromkeys(answers)) or "never"

    out = [f"special gates: em{ch:02x}_special_ck @{min(code):#x}, table {hex(base) if base is not None else 'none (branch dispatch)'} ({n} ids)"]
    for i in range(n):
        target = elf_u32(base + i * 4) if base is not None else min(code)
        try:
            gate = trace(target, i)
        except (ValueError, KeyError, AttributeError) as exc:
            gate = f"UNVERIFIED ({exc})"
        gate = gate.replace("air==0", "ground").replace("air!=0", "air").replace("projectile==0", "no-projectile")
        out.append(f"  sp{i}: {SP.get(i, '?')} -> {gate} [case {target:#x}]")
    return out


def atk(w, sp):
    """attack word (em_atck_read 0x18B5E0): specials/supers by id, normals by lever/buttons."""
    if w & 0x1800:
        i = (w >> 4) & 0x3F
        return f"{'super' if w & 0x1000 else 'sp'}{i}:{sp.get(i, '?')} lv{w >> 13}{' b10' if w & 0x400 else ''}"
    lv = "LMH"[w >> 13] if w >> 13 < 3 else str(w >> 13)
    return (f"{'c.' if w & 0x100 else ''}{lv}{'K' if w & 0x400 else 'P'}" + (f" lever{w & 0xF:x}" if w & 0xF else "")
            + (f" f{(w >> 8) & 3:x}" if w & 0x200 else "") + (" hmin" if w & 0xF0 else ""))


def u16(d, o): return struct.unpack_from("<H", d, o)[0]
def u32(d, o): return struct.unpack_from("<I", d, o)[0]


def cond(c, args):
    s = COND.get(c, f"cond{c:#x}")
    return s.format(*args) if "{" in s else s


def decode(d, o, out, limit=2000, hdr=True):
    depth = 0
    if hdr:
        out.append(f"  [reset={u16(d, o)}]"); o += 2
    for _ in range(limit):
        if o + 2 > len(d):
            out.append("  <eof>"); return
        w = u16(d, o); g, s = w >> 8, w & 0xFF
        o += 2
        def rd(n):
            nonlocal o
            r = [u16(d, o + 2 * i) for i in range(n)]; o += 2 * n; return r
        ind = "  " * (depth + 1)
        if g == 0xFF:
            out.append(f"{ind}END {['->attack', '->wait', '->rnd wait/attack'][s] if s < 3 else s}"); return
        if g == 0:
            a = rd(G0.get(s, 0)); out.append(f"{ind}{NAMES0.get(s, f'op00{s:02x}')} {a if a else ''}")
        elif g == 1:
            a = rd(G1.get(s, 0)); out.append(f"{ind}{NAMES1.get(s, f'move1{s:x}')} {a if a else ''}")
        elif g == 2:
            a = rd(3); out.append(f"{ind}{'jump_atk' if s < 2 else f'act2{s:x}'} atk={a[0]:#06x} ({atk(a[0], SP) if s < 2 else ''}) kind={a[1]:#06x} t={a[2]}")
        elif g in (3, 4, 5, 0xB):
            a = rd(1)
            nm = {(3, 0): "attack", (3, 1): "attack_c", (3, 2): "charge", (3, 3): "max",
                  (4, s): "special", (5, 0): "super", (5, 1): "custom_combo", (0xB, s): "throw"}.get((g, s), f"op{g:x}{s:x}")
            out.append(f"{ind}{nm} {a[0]:#06x}" + (f" ({atk(a[0], SP)})" if nm in ("attack", "attack_c", "special", "throw") else ""))
        elif g == 6:
            s &= 0xF
            if s == 0:
                c = rd(1)[0]; a = rd(1) if c in COND1 else []
                out.append(f"{ind}IF {cond(c, a)}"); depth += 1
            elif s == 1:
                out.append(f"{'  ' * depth}ELSE")
            else:
                depth -= 1; out.append(f"{'  ' * (depth + 1)}ENDIF")
        elif g == 7:
            out.append(f"{ind}{'GOTO_ATTACK' if s == 0 else 'MAYBE_ATTACK'}")
        elif g == 8:
            out.append(f"{ind}guard_if_needed")
        elif g == 9:
            a = rd(2) if s < 2 else []
            out.append(f"{ind}" + (f"eye_enable lvl<{a[0]} bits={a[1]:#x}" if s == 0 else
                                   f"eye_disable lvl<{a[0]} bits={a[1]:#x}" if s == 1 else f"evade {'on' if s == 2 else 'off'}"))
        elif g == 0xA:
            if s in (0, 1):
                c = rd(1)[0]; a = rd(1) if c in COND1 else []
                if s == 0: out.append(f"{ind}SEL {cond(c, a)}"); depth += 1
                else: out.append(f"{'  ' * depth}ELIF {cond(c, a)}")
            elif s == 2: out.append(f"{'  ' * depth}OTHERWISE")
            elif s == 3: out.append(f"{ind}BREAK")
            else: depth -= 1; out.append(f"{'  ' * (depth + 1)}ENDSEL")
        elif g == 0xC:
            s &= 0xF
            if s == 0: out.append(f"{ind}CALL lib{rd(1)[0]}")
            else: out.append(f"{ind}RET"); return
        else:
            out.append(f"{ind}?? {w:#06x} (stop)"); return


SP = {}


def dump(ch):
    global SP
    SP = sp_names(ch)
    d = entry(elf_u16(EM_TBL_TBL + ch * 2))
    h = [u32(d, 4 * i) for i in range(8)]
    out = [f"# {ch:#04x} {NAMES[ch][0]}  em file {len(d)} bytes, header {[hex(x) for x in h]}"]
    out.extend(special_gates(ch))
    T, A, Y, E, R, L, A2 = h[:7]
    for t in range(4):
        out.append(f"\n## wait tier {t}"); decode(d, T + u32(d, T + 4 * t), out)
    for nm, base, nblk in (("attack", A, 4), ("attack_alt", A2, 4 if ch == 0x16 else 0), ("evade", Y, None)):
        if nblk is None:  # evade blocks: count until offsets stop looking valid
            nblk = 0
            while nblk < 64 and 4 * (nblk + 1) <= u32(d, base) and base + u32(d, base + 4 * nblk) < len(d): nblk += 1
        for b in range(nblk):
            B = base + u32(d, base + 4 * b)
            roll = list(d[B:B + 0x60])
            out.append(f"\n## {nm} block {b}: roll col0 {roll[:32]} col20 {roll[32:64]} col40 {roll[64:96]}")
            for i in sorted(set(roll)):
                out.append(f"### {nm} {b} script {i}"); decode(d, base + u32(d, B + 0x60 + 4 * i), out)
    for k in range(4):
        out.append(f"\n## reaction kind {k}"); decode(d, E + u32(d, E + 4 * k), out)
    out.append(f"\n## evade chance by level (popcount/32): {[bin(u32(d, R + 4 * i)).count('1') for i in range(32)]}")
    return out, (L, d)


if __name__ == "__main__":
    import framedata
    for a in sys.argv[1:]:
        ch = int(a, 0)
        out, (L, d) = dump(ch)
        n = framedata.elf_u32(EMLIB_LIMIT + (ch & ~3)) >> (8 * (ch & 3)) & 0xFF
        for i in range(n):
            out.append(f"\n## lib {i}"); decode(d, L + u32(d, L + 4 * i), out, hdr=False)
        print("\n".join(out))
