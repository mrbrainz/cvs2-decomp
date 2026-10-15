#!/usr/bin/env python3
"""Rewrite M2C_FIELD(x, T *, off) -> x->field where x is declared `PLW *x` in the
enclosing function and include/fields/PLW.txt has a field of type T at off
(scalar start, or an array element -> field[i]).

Usage: plw_fields.py [--dry] src/a.c ...   (prints per-file counts)
Pure renaming; verify with ninja (byte-identical). Lines with a
`/* keep M2C_FIELD */` comment are left alone (member form changed codegen there)."""
import re, sys

SIZES = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "HITBOX": 8, "HITPOS": 8}


def load(path):
    by_off = {}
    for line in open(path):
        line = line.partition("#")[0]
        if not line.strip():
            continue
        off, rest = line.split(None, 1)
        typ, fld = rest.rsplit(None, 1)
        off = off.rstrip("+")  # union member overlaying the previous field
        m = re.match(r"(\w+)(?:\[(\w+)\])?$", fld)
        n = int(m.group(2), 0) if m.group(2) else 0
        size = 4 if typ.endswith("*") or "(*)" in typ else SIZES[typ]
        typ = typ.replace(" ", "")
        base = int(off, 16)
        if n:
            for i in range(n):
                by_off.setdefault(base + i * size, []).append((typ, f"{m.group(1)}[{i}]"))
        else:
            by_off.setdefault(base, []).append((typ, m.group(1)))
    return by_off


# access types that read/write a field identically (same width; pointer vs int vs void *)
COMPAT = {"PLW*": ("void**", "s32*"), "u16": ("s16*",)}

FIELD = re.compile(r"M2C_FIELD\((\w+), ([\w ]+\*+|[\w ]+\(\*\*\)\([\w *]*\)), (0x[0-9A-Fa-f]+|\d+)\)")
FUNC = re.compile(r"^[A-Za-z_][\w \*]*\b(\w+)\(([^;]*)\)\s*\{\s*$")


def fnptr_access(ftyp):
    """`void(*)(PLW*)` -> access type `void(**)(PLW*)` (spaces stripped)."""
    return ftyp.replace("(*)", "(**)", 1)


# m2c access types of a function-pointer field (stores of `(void *)X`, `(s32) X`, bare functions)
FNPTR_ACCESS = ("M2C_UNK**", "void**", "s32*", "void(**)()", "void(**)(PLW*)")


def rewrite(text, plw):
    out, n, ptrs = [], 0, set()
    lines = text.split("\n")
    for i, line in enumerate(lines):
        m = FUNC.match(line)
        if m:
            ptrs = set(re.findall(r"\bPLW \*(\w+)", m.group(2)))
            # field_alias (fa_*) functions: mixing direct members with the alias changes codegen
            end = next((j for j in range(i, len(lines)) if lines[j].startswith("}")), len(lines))
            if any("fa_" in l for l in lines[i:end]):
                ptrs = set()
        elif line.startswith("}"):
            ptrs = set()
        else:
            ptrs |= set(re.findall(r"^\s+PLW \*(\w+);", line))

        def sub(mm):
            nonlocal n
            var, tp, off = mm.group(1), mm.group(2), int(mm.group(3), 0)
            if var not in ptrs or off not in plw:
                return mm.group(0)
            acc = tp.replace(" ", "")
            # exact type first, then same-width compatible spellings (overlaid union members)
            cands = [c for c in plw[off] if c[0] + "*" == acc] or \
                    [c for c in plw[off] if acc in COMPAT.get(c[0], ())
                     or ("(*)" in c[0] and (acc in FNPTR_ACCESS or acc == fnptr_access(c[0])))]
            if not cands:
                return mm.group(0)
            ftyp, fname = cands[0]
            if "(*)" in ftyp:
                fncast.append(ftyp)
            n += 1
            return f"{var}->{fname}"

        fncast = []
        if "keep M2C_FIELD" in line:  # member access changes regalloc here (pls1e)
            out.append(line)
            continue
        line = FIELD.sub(sub, line)
        if fncast:  # retype the stored value: void * / int -> function pointer
            head, eq, tail = line.partition("->")
            m2 = re.match(r"(\w+)(\s*=\s*)\((?:void \*|s32)\) ?(.*)$", tail)
            cast = fncast[0].replace("PLW*", "PLW *").replace("void(", "void (")
            if m2:
                line = f"{head}->{m2.group(1)}{m2.group(2)}({cast}){m2.group(3)}"
            else:  # bare function: mwcc rejects `void ()` -> `void (*)(PLW *)` implicitly
                line = re.sub(r"->(\w+)(\s*=\s*)(\w+;)", lambda m3: f"->{m3.group(1)}{m3.group(2)}({cast}){m3.group(3)}", line, count=1)
        out.append(line)
    return "\n".join(out), n


def main():
    args = sys.argv[1:]
    dry = "--dry" in args
    args = [a for a in args if a != "--dry"]
    plw = load("include/fields/PLW.txt")
    total = 0
    for p in args:
        src = open(p).read()
        new, n = rewrite(src, plw)
        if n:
            total += n
            print(f"{p}: {n}")
            if not dry:
                open(p, "w").write(new)
    print(f"total {total}")


if __name__ == "__main__":
    main()
