#!/usr/bin/env python3
"""List pl_char_set(wk, kind, no) / pl_atck_nml(wk, no) call sites with their kind/no.

Scans splat asm (asm/nonmatchings/<tu>/*.s). Each argument register is resolved by walking
back through the basic block before the jal (delay slot first): constants, `paddub r,zero,zero`
(= 0), `lbu r, 0x142(wk)` (= "str", attack strength 0/1/2 = L/M/H), `addiu r, s, K` and
`addu r, s, t`. Anything else prints '?'.
Usage: charset_calls.py [tu-glob]   e.g. 'pl00'  (default: all)"""
import glob, re, sys

INS = re.compile(r"\s+/\*.*?\*/\s+(\S+)\s*(.*)")
STOP = ("jal", "jalr", "jr", "j")


def block(seq, i):
    """Instructions that execute before the jal at i: delay slot, then backwards to a label/branch."""
    out = [seq[i + 1]]
    for op, a in reversed(seq[max(0, i - 24):i]):
        if op == "LABEL" or op in STOP or (op.startswith("b") and op not in ("break",)):
            break
        out.append((op, a))
    return out


STORES = ("sb", "sh", "sw", "sd", "sq", "swc1", "sdc1")


# A value is a frozenset of (const, m) pairs = const + m * str: e.g. {(6, 1), (9, 1)} = str+6 | str+9.
UNK = None


def _combine(x, y):
    if x is UNK or y is UNK:
        return UNK
    out = {(a + b, sa + sb) for a, sa in x for b, sb in y if not (sa and sb)}
    return frozenset(out) if len(out) == len(x) * len(y) else UNK


def _value(op, args, rest, fn_defs, depth):
    if op in ("addiu", "ori") and args[1] == "$zero":
        return frozenset({(int(args[2], 0), 0)})
    if op == "paddub" and args[1:] == ["$zero", "$zero"]:
        return frozenset({(0, 0)})
    if op == "lbu" and args[1].startswith("0x142("):
        return frozenset({(0, 1)})
    if depth > 4:
        return UNK
    if op == "paddub" and args[2] == "$zero":
        return resolve(rest, args[1][1:], fn_defs, depth + 1)
    if op == "addiu":
        return _combine(resolve(rest, args[1][1:], fn_defs, depth + 1), frozenset({(int(args[2], 0), 0)}))
    if op == "sll":
        v = resolve(rest, args[1][1:], fn_defs, depth + 1)
        sh = int(args[2], 0)
        return UNK if v is UNK else frozenset({(c << sh, m << sh) for c, m in v})
    if op == "addu":
        return _combine(*(resolve(rest, r[1:], fn_defs, depth + 1) for r in args[1:3]))
    if op in ("movn", "movz"):  # rd = rs if cond else rd: either value
        a, b = resolve(rest, args[1][1:], fn_defs, depth + 1), resolve(rest, args[0][1:], fn_defs, depth + 1)
        return UNK if a is UNK or b is UNK else a | b
    if op in ("lb", "lbu", "lh", "lhu") and fn_defs and re.match(r"0x[0-9A-F]+\(\$s", args[1]):
        # PLW field written earlier in the same function: union of the stored values
        # (straight-line backwards from each store; ignores which store reaches the load)
        st = {"lb": "sb", "lbu": "sb", "lh": "sh", "lhu": "sh"}[op]
        vals = set()
        for k, (op2, a2) in enumerate(fn_defs):
            a2s = [x.strip() for x in a2.split(",")]
            if op2 == st and len(a2s) == 2 and a2s[1] == args[1]:
                v = frozenset({(0, 0)}) if a2s[0] == "$zero" else \
                    resolve(fn_defs[k - 1::-1] if k else [], a2s[0][1:], fn_defs, depth + 1)
                if v is UNK:
                    return UNK
                vals |= v
        return frozenset(vals) or UNK
    return UNK


def resolve(insns, reg, fn_defs=(), depth=0):
    """insns: the block before the use, nearest first. Falls back to every definition of a
    callee-saved $s register in the function (fn_defs: (op, args) list) when the block has none."""
    for k, (op, a) in enumerate(insns):
        args = [x.strip() for x in a.split(",")]
        if args and args[0] == "$" + reg and op not in STORES:
            return _value(op, args, insns[k + 1:], fn_defs, depth)
    if reg.startswith("s") and fn_defs:
        vals = set()
        for op, a in fn_defs:
            args = [x.strip() for x in a.split(",")]
            if args and args[0] == "$" + reg and op not in STORES + ("lq",):
                v = _value(op, args, (), (), depth + 1)
                if v is UNK:
                    return UNK
                vals |= v
        return frozenset(vals) or UNK
    return UNK


def fmt(v):
    if v is UNK:
        return "?"
    def one(c, m):
        t = "str" if m == 1 else f"{m}*str" if m else ""
        return f"{t}+{c}" if t and c else (t or str(c))
    parts = sorted(one(c, m) for c, m in v)
    return "|".join(parts)


def values(v):
    """Concrete animation numbers: str expands to +0/+1/+2 (L/M/H)."""
    if v is UNK:
        return []
    return sorted({(c + m * j, "LMH"[j] if m else "") for c, m in v for j in (range(3) if m else [0])})


def resolve_at(seq, i, reg, defs, depth=0, seen=None):
    """Value of reg just before seq[i] executes (i = a jal: its delay slot counts), following
    every path into the block: fall-through and branches to its label (with their delay slot;
    for branch-likely the delay slot runs only on the taken path)."""
    seen = set() if seen is None else seen
    if i in seen or depth > 6:
        return UNK
    seen.add(i)
    pre = [seq[i + 1]] if seq[i][0] == "jal" else []
    j = i - 1
    while j >= 0:
        op, a = seq[j]
        if op == "LABEL":
            break
        if op == "jal" and reg.startswith("s"):  # callee-saved: survives the call
            j -= 1
            continue
        if op in STOP:
            j = -2
            break
        if op.startswith("b") and op not in ("break",):
            break
        pre.append((op, a))
        j -= 1
    v = resolve(pre, reg, defs, 0)
    if v is not UNK:
        return v
    # in-block plain copy (reg = src) with src not redefined earlier in the block: follow src
    for k, (op, a) in enumerate(pre):
        args = [x.strip() for x in a.split(",")]
        if args and args[0] == "$" + reg and op not in STORES:
            if op in ("paddub", "addu", "or", "daddu") and len(args) == 3 and args[2] == "$zero" \
                    and args[1] not in ("$zero", "$" + reg) \
                    and not any(x[1].split(",")[0].strip() == args[1] and x[0] not in STORES for x in pre[k + 1:]):
                return resolve_at(seq, i, args[1][1:], defs, depth + 1, set(seen) - {i})
            break
    if any(x[1].split(",")[0].strip() == "$" + reg and x[0] not in STORES for x in pre):
        return UNK  # defined in-block but not resolvable
    if j >= 0 and seq[j][0] != "LABEL" and seq[j][0] not in ("b", "j") and not seq[j][0].endswith("l") and not seq[j][1].startswith("$zero, $zero"):
        # block entered by falling through a conditional branch (its delay slot is in pre)
        return resolve_at(seq, j, reg, defs, depth + 1, seen)
    if j < 0 or seq[j][0] != "LABEL":
        return resolve(pre, reg, defs) if reg.startswith("s") else UNK
    label = seq[j][1]
    vals = set()
    # fall-through into the label (unless the previous instruction pair is an unconditional jump)
    k = j - 1
    if k >= 1 and not (seq[k - 1][0] in ("b", "j", "jr") or seq[k - 1][0] == "beq" and seq[k - 1][1].startswith("$zero, $zero")):
        v = resolve_at(seq, j, reg, defs, depth + 1, seen)
        if v is UNK:
            return UNK
        vals |= v
    for b, (op, a) in enumerate(seq):
        if op.startswith("b") and a.split(",")[-1].strip() == label:
            dop, da = seq[b + 1]
            dv = resolve([(dop, da)], reg, (), 0)
            das = [x.strip() for x in da.split(",")]
            if dop in ("movn", "movz") and das[0] == "$" + reg:
                src = frozenset({(0, 0)}) if das[1] == "$zero" else resolve_at(seq, b, das[1][1:], defs, depth + 1, set(seen))
                old = resolve_at(seq, b, reg, defs, depth + 1, set(seen))
                dv = UNK if src is UNK or old is UNK else src | old
                if dv is UNK:
                    return UNK
                vals |= dv
                continue
            if dv is UNK:
                if da.split(",")[0].strip() == "$" + reg and dop not in STORES:
                    return UNK
                dv = resolve_at(seq, b, reg, defs, depth + 1, set(seen))
            if dv is UNK and reg.startswith("s") and not any(
                    x[1].split(",")[0].strip() == "$" + reg and x[0] not in STORES + ("sq",) for x in seq[:b] if x[0] != "LABEL"):
                continue  # reg never set before this branch: impossible path (e.g. switch default)
            if dv is UNK:
                return UNK
            vals |= dv
    return frozenset(vals) if vals else UNK


def calls(pat):
    for path in sorted(glob.glob(f"asm/nonmatchings/{pat}/*.s")):
        seq = []
        for l in open(path):
            if l.strip().startswith(".L"):
                seq.append(("LABEL", l.strip().rstrip(":")))
            elif m := INS.match(l):
                seq.append((m.group(1), m.group(2)))
        for i, (op, a) in enumerate(seq[:-1]):
            if op != "jal":
                continue
            fn = a.strip()
            defs = [x for x in seq[:i + 2] if x[0] != "LABEL"]  # for $s regs set in other blocks
            if fn == "pl_char_set":
                yield path.split("/")[-2], path.split("/")[-1][:-2], resolve_at(seq, i, "a1", defs), resolve_at(seq, i, "a2", defs)
            elif fn == "pl_atck_nml":  # pl_char_set(wk, 3, no)
                yield path.split("/")[-2], path.split("/")[-1][:-2], frozenset({(3, 0)}), resolve_at(seq, i, "a1", defs)


LOADS = {"lb": "b", "lbu": "B", "lh": "h", "lhu": "H", "lw": "i"}


def _syms():
    out = {}
    for l in open("config/symbol_addrs.txt"):
        m = re.match(r"(\w+) = (0x[0-9A-Fa-f]+);.*?size:(0x[0-9A-Fa-f]+)", l)
        if m:
            out[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    return out


def table_calls(pat, elf="disc/SLUS_202.46", target="pl_char_set", reg0="$a2", kind_reg="a1"):
    """Fallback for pl_char_set calls whose `no` is unresolved: follow a2 back through register
    moves to its load (lb/lbu/lh/lhu/lw), and read every %lo() table the function references
    at that width. Yields (tu, fn, kind, values, table). Over-approximates (whole table)."""
    import struct
    syms = _syms()
    d = open(elf, "rb").read()
    phoff, = struct.unpack_from("<I", d, 0x1C)
    off, va = struct.unpack_from("<II", d, phoff + 4)
    for path in sorted(glob.glob(f"asm/nonmatchings/{pat}/*.s")):
        text = open(path).read()
        seq = [(m.group(1), m.group(2)) for l in text.splitlines() if (m := INS.match(l))]
        tbls = [t for t in dict.fromkeys(re.findall(r"%lo\((\w+)\)", text)) if t in syms]
        if not tbls:
            continue
        for i, (op, a) in enumerate(seq[:-1]):
            if op not in ("jal", "j") or a.strip() not in ((target,) if isinstance(target, str) else target):
                continue
            reg, width, tried_field = reg0, None, False
            for op2, a2 in [seq[i + 1]] + seq[i - 1::-1]:
                args = [x.strip() for x in a2.split(",")]
                if not args or args[0] != reg or op2 in STORES or op2.startswith("b") or op2 in STOP:
                    continue
                if op2 in ("paddub", "addu", "or", "daddu") and len(args) == 3 and args[2] == "$zero":
                    reg = args[1]
                    continue
                if op2 in LOADS and re.match(r"0x[0-9A-F]+\(\$(a0|s\d)\)$", args[1]) and not tried_field:
                    # loaded back from an object field: continue from the matching store
                    st = [x for x in seq[:i] if x[0] in ("sb", "sh", "sw") and x[1].split(",")[-1].strip() == args[1]]
                    if st:
                        reg, tried_field = st[-1][1].split(",")[0].strip(), True
                        k = seq.index(st[-1])
                        walk = list(reversed(seq[:k]))
                        for op3, a3 in walk:
                            a3s = [x.strip() for x in a3.split(",")]
                            if a3s and a3s[0] == reg and op3 not in STORES and not op3.startswith("b") and op3 not in STOP:
                                width = LOADS.get(op3)
                                break
                        break
                width = LOADS.get(op2)
                break
            if not width:
                continue
            kind = resolve_at(seq, i, kind_reg, [x for x in seq[:i + 2]]) if kind_reg else None
            n = struct.calcsize(width)
            for t in tbls:
                addr, size = syms[t]
                vals = {struct.unpack_from("<" + width, d, addr - va + off + k)[0] for k in range(0, size - n + 1, n)}
                yield path.split("/")[-2], path.split("/")[-1][:-2], kind, vals, t


# Projectile / effect animation lists: anim file header slot (byte offset) 0x8 = projectiles
# (shell_char_set(shell, anim + hdr[2], no)), 0xC = effects (ef_char_set(ef, anim + hdr[3], no)).
# Per-character wrappers plsNN_char_set / pshlNN_char_set(wk, no) do the header lookup.
LIST_FNS = {"shell_char_set": ("a2", None), "ef_char_set": ("a2", None)}


def _owner(tu):
    """pshlNN / plsNN TU -> character id NN (None for shared code)."""
    m = re.match(r"(?:pshl|pls|efct|pet|smoke|free)([0-9a-f]{2})$|(?:pshl|pls)([0-9a-f]{2})", tu)
    return int(m.group(1) or m.group(2), 16) if m else None


_SEQ = {}


def _seq(path):
    if path not in _SEQ:
        seq = []
        for l in open(path):
            if l.strip().startswith(".L"):
                seq.append(("LABEL", l.strip().rstrip(":")))
            elif m := INS.match(l):
                seq.append((m.group(1), m.group(2)))
        _SEQ[path] = seq
    return _SEQ[path]


_CALLERS = None


def _callers(fn):
    """[(path, index of the jal)] for every call to fn in the whole asm tree (cached index)."""
    global _CALLERS
    if _CALLERS is None:
        _CALLERS = {}
        for path in glob.glob("asm/nonmatchings/*/*.s"):
            for l in open(path):
                if "jal " in l:
                    m = INS.match(l)
                    if m and m.group(1) == "jal":
                        _CALLERS.setdefault(m.group(2).strip(), set()).add(path)
    out = []
    for path in sorted(_CALLERS.get(fn, ())):
        seq = _seq(path)
        out += [(path, i) for i, (op, a) in enumerate(seq[:-1]) if op == "jal" and a.strip() == fn]
    return out


def _param(seq, reg, upto):
    """If reg holds an incoming argument ($a1..$a3) at seq[upto], return that arg name."""
    if reg in ("a1", "a2", "a3") and not any(
            [x.strip() for x in a.split(",")][0] == "$" + reg for op, a in seq[:upto] if op not in STORES and op != "LABEL" and not op.startswith("b")):
        return reg
    for op, a in seq[:upto]:
        args = [x.strip() for x in a.split(",")]
        if op == "paddub" and args[0] == "$" + reg and args[2] == "$zero" and args[1] in ("$a1", "$a2", "$a3"):
            return args[1][1:]
    return None


def arg_values(fn, arg, depth=0):
    """Union of the values every caller passes in arg ($a1..$a3) to fn; follows callers that
    just forward their own argument (depth 2)."""
    vals = set()
    calls = _callers(fn)
    if not calls or depth > 2:
        return UNK
    for path, i in calls:
        seq = _seq(path)
        defs = [x for x in seq[:i + 2] if x[0] != "LABEL"]
        v = resolve_at(seq, i, arg, defs)
        if v is UNK:
            p = _param(seq, arg, i)
            v = arg_values(path.split("/")[-1][:-2], p, depth + 1) if p else UNK
        if v is UNK:
            return UNK
        vals |= v
    return frozenset(vals)


def field_values(tu, off):
    """Values stored to object field +off (sb/sh) anywhere in TU tu: constants, or arguments of
    the storing function resolved at its callers."""
    vals = set()
    for path in glob.glob(f"asm/nonmatchings/{tu}/*.s"):
        seq = _seq(path)
        for i, (op, a) in enumerate(seq):
            args = [x.strip() for x in a.split(",")]
            if op in ("sb", "sh") and len(args) == 2 and args[1].startswith(f"{off}(") and not args[1].endswith("($sp)"):
                r = args[0][1:]
                if r == "zero":
                    vals.add((0, 0))
                    continue
                v = resolve_at(seq, i, r, [x for x in seq[:i] if x[0] != "LABEL"])
                if v is UNK:
                    p = _param(seq, r, i)
                    v = arg_values(path.split("/")[-1][:-2], p) if p else UNK
                if v is UNK:
                    return UNK
                vals |= v
    return frozenset(vals) or UNK


def list_calls(pat="*"):
    """Yields (char, tu, fn, slot, no) for projectile/effect animation calls: char from the TU
    name, slot = header byte offset (8 or 0xC), no = resolved value set (UNK if not)."""
    for path in sorted(glob.glob(f"asm/nonmatchings/{pat}/*.s")):
        tu = path.split("/")[-2]
        ch = _owner(tu)
        if ch is None:
            continue
        seq = []
        for l in open(path):
            if l.strip().startswith(".L"):
                seq.append(("LABEL", l.strip().rstrip(":")))
            elif m := INS.match(l):
                seq.append((m.group(1), m.group(2)))
        fn = path.split("/")[-1][:-2]
        for i, (op, a) in enumerate(seq[:-1]):
            if op not in ("jal", "j"):
                continue
            callee = a.strip()
            defs = [x for x in seq[:i + 2] if x[0] != "LABEL"]
            if re.fullmatch(r"(pls|pshl)[0-9a-f]{2}_char_set", callee):
                slot, reg = (0xC if callee.startswith("pls") else 0x8), "a1"
            elif callee in LIST_FNS:
                reg = "a2"
                # header slot: last `lw r, 0x8/0xC(base)` before the call
                slot = 0x8 if callee == "shell_char_set" else 0xC
                found = False
                for k, (op2, a2) in reversed(list(enumerate(defs[:-1]))):
                    mm = re.match(r"\$\w+, (0x8|0xC)\((\$\w+)\)$", a2.strip())
                    if op2 == "lw" and mm:
                        # base must be the animation file: `lw base, 0x14(cd)` shortly before
                        if any(o == "lw" and x.strip() == f"{mm.group(2)}, 0x14(" + x.split("(")[-1].strip()
                               for o, x in defs[max(0, k - 6):k]):
                            slot, found = int(mm.group(1), 16), True
                        break
                if not found and not re.match(r"(pshl|pls)", tu):
                    continue  # shared effect TUs often pass their own data, not a header list
                if fn.endswith("_char_set") and re.match(r"(pls|pshl)[0-9a-f]{2}_char_set$", fn):
                    continue  # the wrapper itself
            else:
                continue
            v = resolve_at(seq, i, reg, defs) if op == "jal" else UNK
            if v is UNK:
                # number read from the object's own field: lb $reg, OFF($obj) -> stores to OFF in the TU
                for op2, a2 in [seq[i + 1]] + list(reversed(defs[:i])):
                    a2s = [x.strip() for x in a2.split(",")]
                    if a2s and a2s[0] == "$" + reg and op2 not in STORES and not op2.startswith("b"):
                        mm = re.match(r"(0x[0-9A-F]+)\(\$(a0|s\d)\)$", a2s[1]) if len(a2s) == 2 else None
                        if op2 in ("lb", "lbu", "lh", "lhu") and mm:
                            v = field_values(tu, mm.group(1))
                        break
            if v is UNK:
                from_tbl = set()
                for t, f2, _, vals, tbl in table_calls(tu, target=callee, reg0="$" + reg, kind_reg=None):
                    if f2 == fn:
                        from_tbl |= {(x, 0) for x in vals if x >= 0}
                v = frozenset(from_tbl) or UNK
            yield ch, tu, fn, slot, v


# PLW+0x206 = held pad bits relative to facing (pl_lever_set copies +0x4F4, swapping bits 2/3
# when +0xA4 is set): 1 up (UNVERIFIED), 2 down, 4 forward, 8 back.
DIRS = {1: "u", 2: "d", 4: "f", 8: "b"}


def command_conditions(path):
    """For a normal-attack handler: {animation number >= 30: (strengths, direction)} from the
    textual structure: the 0x142 (strength) compare chain gives each region's strength, and the
    nearest preceding `lhu x, 0x206(wk)` + `andi x, x, M` in that region gives the direction."""
    seq = _seq(path)
    # strength regions: label -> strength, from branches on the lbu 0x142 value
    regions = {}
    sreg, consts = None, {}
    for k, (op, a) in enumerate(seq):
        args = [x.strip() for x in a.split(",")]
        if op == "lbu" and args[1].startswith("0x142("):
            sreg = args[0]
        elif op in ("addiu",) and args[1] == "$zero":
            consts[args[0]] = int(args[2], 0)
        if sreg and op in ("beq", "beql") and args[0] == sreg and args[1] in consts:
            regions[args[2]] = consts[args[1]]
        elif sreg and op in ("beqz", "beqzl") and args[0] == sreg:
            regions[args[1]] = 0
    out = {}
    cur, mask = None, None
    for k, (op, a) in enumerate(seq):
        args = [x.strip() for x in a.split(",")]
        if op == "LABEL":
            if a in regions:
                cur, mask = regions[a], None
            continue
        if op == "andi" and k >= 1 and len(args) == 3:
            for op0, a0 in seq[max(0, k - 3):k]:
                if op0 in ("lhu", "lh") and a0.split(",")[0].strip() == args[1] and "0x206(" in a0:
                    mask = int(args[2], 0)
        if op == "addiu" and args[1] == "$zero" and int(args[2], 0) >= 30:
            v = int(args[2], 0)
            out.setdefault(v, (set(), set()))
            if cur is not None:
                out[v][0].add(cur)
            if mask:
                out[v][1].add("".join(d for b, d in DIRS.items() if mask & b))
    return out


if __name__ == "__main__":
    for row in calls(sys.argv[1] if len(sys.argv) > 1 else "*"):
        print("\t".join(list(row[:2]) + [fmt(row[2]), fmt(row[3])]))
