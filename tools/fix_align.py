#!/usr/bin/env python3
"""Set each per-function .text section's alignment to match the original layout.
MWCC/mwccgap emit every function section with align 16, but 618 functions in the
original (GCC-built SDK libs) are only 8-aligned. For each .text section, look up
the function symbol at offset 0 in config/symbol_addrs.txt and use 16 if its
original address is 16-aligned, else 8. Patches the object in place.
Usage: fix_align.py <obj.o> <symbol_addrs.txt>"""
import re, struct, sys

obj, syms = sys.argv[1], sys.argv[2]
orig = {}
for line in open(syms):
    m = re.match(r"(\S+)\s*=\s*0x([0-9A-Fa-f]+);\s*//.*\btype:func\b", line)  # any spacing / extra attributes
    if m:
        orig[m[1]] = int(m[2], 16)

d = bytearray(open(obj, "rb").read())
shoff, = struct.unpack_from("<I", d, 0x20)
shnum, shstrndx = struct.unpack_from("<HH", d, 0x30)
sh = [struct.unpack_from("<10I", d, shoff + i * 40) for i in range(shnum)]
cstr = lambda off: d[off:d.index(b"\0", off)].decode("latin1")
secname = lambda s: cstr(sh[shstrndx][4] + s[0])

first = {}  # section index -> name of func symbol at offset 0
for s in sh:
    if s[1] != 2:  # SHT_SYMTAB
        continue
    strtab = sh[s[6]][4]
    for i in range(s[5] // 16):
        n, v, _, info, _, shn = struct.unpack_from("<IIIBBH", d, s[4] + i * 16)
        if info & 15 == 2 and v == 0 and 0 < shn < shnum:
            first[shn] = cstr(strtab + n)

for i, name in first.items():
    m = re.fullmatch(r"func_([0-9A-F]{8})", name)  # splat auto-named functions
    if m:
        orig.setdefault(name, int(m[1], 16))

for i, s in enumerate(sh):
    if secname(s) == ".text" and i in first and first[i] in orig:
        align = 16 if orig[first[i]] % 16 == 0 else 8
        struct.pack_into("<I", d, shoff + i * 40 + 32, align)  # sh_addralign
open(obj, "wb").write(d)
