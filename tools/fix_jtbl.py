#!/usr/bin/env python3
"""Jump tables in splat's data asm reference code labels (`.word .L00100FDC`),
which forces those labels global; GNU as then emits R_MIPS_PC16 relocations for
branches to them that the mwccgap/ld pipeline resolves wrongly ("relocation
truncated"). Replace each such entry with its raw address (taken from the
listing comment, so byte-identical); include/macro.inc makes jlabel local.
Revisit once jump tables move into their C files with the functions.
Usage: fix_jtbl.py <asm/data dir>"""
import pathlib, re, sys

LINE = re.compile(r"^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/)\s+\.word (\.L[0-9A-F]{8})\s*$")

for p in pathlib.Path(sys.argv[1]).rglob("*.s"):
    src = p.read_text()
    out, n = [], 0
    for line in src.splitlines():
        m = LINE.match(line)
        if m:
            w = int.from_bytes(bytes.fromhex(m[2]), "little")
            assert f".L{w:08X}" == m[3], line
            line = f"{m[1]} .word 0x{w:08X} /* {m[3]} */"
            n += 1
        out.append(line)
    if n:
        p.write_text("\n".join(out) + "\n")
        print(f"{p}: {n} jump table entries")
