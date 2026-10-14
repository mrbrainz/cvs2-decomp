#!/usr/bin/env python3
"""Rewrite VU0 macro-mode (COP2) instructions in splat asm as raw .word.
spimdisasm's VU0 syntax isn't accepted by GNU as; bytes are taken from the
listing comment, so output is byte-identical. Mnemonic kept as a comment.
Usage: fix_vu0.py <asm dir>"""
import pathlib, re, sys

LINE = re.compile(r"^(\s*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/)\s+(.*)$")

for p in pathlib.Path(sys.argv[1]).rglob("*.s"):
    src = p.read_text()
    out, changed = [], False
    for line in src.splitlines():
        m = LINE.match(line)
        if m:
            w = int.from_bytes(bytes.fromhex(m[2]), "little")
            if w >> 26 == 0x12:  # COP2
                line = f"{m[1]}  .word 0x{w:08X} /* {m[3].strip()} */"
                changed = True
        out.append(line)
    if changed:
        p.write_text("\n".join(out) + "\n")
