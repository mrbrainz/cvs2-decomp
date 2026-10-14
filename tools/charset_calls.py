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
    if any(x[1].split(",")[0].strip() == "$" + reg and x[0] not in STORES for x in pre):
        return UNK  # defined in-block but not resolvable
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
            if dv is UNK:
                if da.split(",")[0].strip() == "$" + reg and dop not in STORES:
                    return UNK
                dv = resolve_at(seq, b, reg, defs, depth + 1, set(seen))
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


if __name__ == "__main__":
    for row in calls(sys.argv[1] if len(sys.argv) > 1 else "*"):
        print("\t".join(list(row[:2]) + [fmt(row[2]), fmt(row[3])]))
