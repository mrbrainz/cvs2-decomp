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


def resolve(insns, reg, depth=0):
    for k, (op, a) in enumerate(insns):
        args = [x.strip() for x in a.split(",")]
        if not args or args[0] != "$" + reg:
            continue
        rest = insns[k + 1:]
        if op in ("addiu", "ori") and args[1] == "$zero":
            return int(args[2], 0)
        if op == "paddub" and args[1:] == ["$zero", "$zero"]:
            return 0
        if op == "paddub" and args[2] == "$zero":
            return resolve(rest, args[1][1:], depth + 1) if depth < 4 else "?"
        if op == "lbu" and args[1].startswith("0x142("):
            return "str"
        if op == "addiu" and depth < 4:
            v = resolve(rest, args[1][1:], depth + 1)
            k2 = int(args[2], 0)
            return v + k2 if isinstance(v, int) else (f"{v}+{k2}" if v != "?" else "?")
        if op == "addu" and depth < 4:
            x, y = (resolve(rest, r[1:], depth + 1) for r in args[1:3])
            if isinstance(x, int) and isinstance(y, int):
                return x + y
            return f"{x}+{y}" if "?" not in (x, y) else "?"
        return "?"
    return "?"


def calls(pat):
    for path in sorted(glob.glob(f"asm/nonmatchings/{pat}/*.s")):
        seq = []
        for l in open(path):
            if l.strip().startswith(".L"):
                seq.append(("LABEL", ""))
            elif m := INS.match(l):
                seq.append((m.group(1), m.group(2)))
        for i, (op, a) in enumerate(seq[:-1]):
            if op != "jal":
                continue
            fn = a.strip()
            if fn == "pl_char_set":
                b = block(seq, i)
                yield path.split("/")[-2], path.split("/")[-1][:-2], resolve(b, "a1"), resolve(b, "a2")
            elif fn == "pl_atck_nml":  # pl_char_set(wk, 3, no)
                b = block(seq, i)
                yield path.split("/")[-2], path.split("/")[-1][:-2], 3, resolve(b, "a1")


if __name__ == "__main__":
    for row in calls(sys.argv[1] if len(sys.argv) > 1 else "*"):
        print("\t".join(map(str, row)))
