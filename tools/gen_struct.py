#!/usr/bin/env python3
"""Regenerate a padded C struct body from a field list.

Usage: gen_struct.py include/plw.h
Each `/* @fields NAME */ ... /* @end NAME */` block in the header is rebuilt from
`include/fields/NAME.txt`. Line format (`#` starts a comment carried into the header):
    0x03E  s16      pos_x          # evidence
    0x160  HITBOX*  hurt_tbl[3]
    0x010  void (*)(PLW *)  move    # function pointer: `(*)` marks where the name goes
An offset written `0x03E+` overlays the preceding plain field: the plain field and
the `+` lines become an anonymous `union { T f; struct { ... }; }` (s32 fixed-point
word vs its s16 halves):
    0x03C   s32  pos_fx_x
    0x03C+  s16  pos_x_frac
    0x03E+  s16  pos_x
Gaps are filled with `s8 unk_XXX[n]`; overlaps and unknown type sizes are errors.
A PLW_CHECK is emitted for each field so the compiler verifies the offsets."""
import re, sys
from atomic_write import write_atomic

SIZES = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "HITBOX": 8, "HITPOS": 8}

def size_of(t):
    return 4 if t.endswith("*") or "(*)" in t else SIZES[t]

def split_line(line):
    """`OFF TYPE NAME` where TYPE may contain spaces (function pointers)."""
    off, rest = line.split(None, 1)
    typ, fld = rest.rsplit(None, 1)
    return off, typ, fld

def parse(path):
    rows = []
    for lineno, line in enumerate(open(path), 1):
        line, _, cmt = line.partition("#")
        if not line.strip():
            continue
        if "*/" in cmt:
            raise ValueError(f"{path}:{lineno}: comment contains C comment terminator")
        off, typ, fld = split_line(line)
        inner = off.endswith("+")
        m = re.match(r"(\w+)(?:\[(\w+)\])?$", fld)
        n = int(m.group(2), 0) if m.group(2) else 1
        rows.append(dict(off=int(off.rstrip("+"), 16), typ=typ, fld=fld, base=m.group(1),
                         n=n, cmt=cmt.strip(), inner=inner))
    return rows

def decl(r):
    typ, fld = r["typ"], r["fld"]
    c = f" /* {r['cmt']} */" if r["cmt"] else ""
    if "(*)" in typ:
        d = re.sub(r"\bPLW\b", "struct PLW", typ).replace("(*)", f"(*{fld})", 1)
    else:
        ctyp = typ if not typ.endswith("*") else typ[:-1] + " *"
        ctyp = re.sub(r"^PLW ", "struct PLW ", ctyp)  # self-reference inside the typedef
        sep = "" if ctyp.endswith("*") else " "
        d = f"{ctyp}{sep}{fld}"
    return f"{d};{c}"

def gen(name, path, total):
    out, checks, pos = [], [], 0
    rows = parse(path)
    i = 0
    while i < len(rows):
        r = rows[i]
        off, fld = r["off"], r["fld"]
        if r["inner"]:
            sys.exit(f"{name}: {fld} at {off:#x}+ does not follow a plain field")
        if off < pos:
            sys.exit(f"{name}: {fld} at {off:#x} overlaps previous field ending {pos:#x}")
        if off > pos:
            out.append(f"    /* 0x{pos:03X} */ s8 unk_{pos:03X}[{off - pos:#x}];")
        end = off + size_of(r["typ"]) * r["n"]
        checks.append(f"PLW_CHECK({name}, {r['base']}, {off:#x});")
        inner = []
        while i + 1 < len(rows) and rows[i + 1]["inner"]:
            i += 1
            inner.append(rows[i])
        if not inner:
            out.append(f"    /* 0x{off:03X} */ {decl(r)}")
        else:
            out.append(f"    /* 0x{off:03X} */ union {{")
            out.append(f"        {decl(r)}")
            out.append("        struct {")
            ipos = off
            for q in inner:
                if q["off"] < ipos or q["off"] + size_of(q["typ"]) * q["n"] > end:
                    sys.exit(f"{name}: {q['fld']} at {q['off']:#x}+ outside/overlapping in {fld}")
                if q["off"] > ipos:
                    out.append(f"            /* 0x{ipos:03X} */ s8 unk_{ipos:03X}[{q['off'] - ipos:#x}];")
                out.append(f"            /* 0x{q['off']:03X} */ {decl(q)}")
                checks.append(f"PLW_CHECK({name}, {q['base']}, {q['off']:#x});")
                ipos = q["off"] + size_of(q["typ"]) * q["n"]
            if ipos < end:
                out.append(f"            /* 0x{ipos:03X} */ s8 unk_{ipos:03X}[{end - ipos:#x}];")
            out.append("        };")
            out.append("    };")
        pos = end
        i += 1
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
    write_atomic(hdr, s)

if __name__ == "__main__":
    main()
