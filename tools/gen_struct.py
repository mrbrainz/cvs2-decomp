#!/usr/bin/env python3
"""Regenerate a padded C struct body from a field list.

Usage: gen_struct.py include/plw.h
Each `/* @fields NAME */ ... /* @end NAME */` block in the header is rebuilt from
`include/fields/NAME.txt`. Line format (`#` starts a comment carried into the header):
    0x03E  s16      pos_x          # evidence
    0x160  HITBOX*  hurt_tbl[3]
Gaps are filled with `s8 unk_XXX[n]`; overlaps and unknown type sizes are errors.
A PLW_CHECK is emitted for each field so the compiler verifies the offsets."""
import re, sys

SIZES = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "HITBOX": 8, "HITPOS": 8}

def size_of(t):
    return 4 if t.endswith("*") else SIZES[t]

def gen(name, path, total):
    out, checks, pos = [], [], 0
    for line in open(path):
        line, _, cmt = line.partition("#")
        if not line.strip():
            continue
        off, typ, fld = line.split()
        off = int(off, 16)
        m = re.match(r"(\w+)(?:\[(\w+)\])?$", fld)
        n = int(m.group(2), 0) if m.group(2) else 1
        if off < pos:
            sys.exit(f"{name}: {fld} at {off:#x} overlaps previous field ending {pos:#x}")
        if off > pos:
            out.append(f"    /* 0x{pos:03X} */ s8 unk_{pos:03X}[{off - pos:#x}];")
        c = f" /* {cmt.strip()} */" if cmt.strip() else ""
        ctyp = typ if not typ.endswith("*") else typ[:-1] + " *"
        ctyp = re.sub(r"^PLW ", "struct PLW ", ctyp)  # self-reference inside the typedef
        sep = "" if ctyp.endswith("*") else " "
        out.append(f"    /* 0x{off:03X} */ {ctyp}{sep}{fld};{c}")
        checks.append(f"PLW_CHECK({name}, {m.group(1)}, {off:#x});")
        pos = off + size_of(typ) * n
    if total is not None and pos < total:
        out.append(f"    /* 0x{pos:03X} */ s8 unk_{pos:03X}[{total - pos:#x}];")
    return out, checks

def main():
    hdr = sys.argv[1]
    s = open(hdr).read()
    def repl(m):
        name, total = m.group(1), m.group(2)
        body, checks = gen(name, f"include/fields/{name}.txt", int(total, 16) if total else None)
        return f"{m.group(0).splitlines()[0]}\n" + "\n".join(body) + f"\n    /* @end {name} */"
    s = re.sub(r"/\* @fields (\w+)(?: size=(0x[0-9A-Fa-f]+))? \*/.*?/\* @end \1 \*/", repl, s, flags=re.S)
    def crepl(m):
        name = m.group(1)
        _, checks = gen(name, f"include/fields/{name}.txt", None)
        return f"/* @checks {name} */\n" + "\n".join(checks) + f"\n/* @endchecks {name} */"
    s = re.sub(r"/\* @checks (\w+) \*/.*?/\* @endchecks \1 \*/", crepl, s, flags=re.S)
    open(hdr, "w").write(s)

main()
