#!/usr/bin/env python3
"""Quick disassembly of .text in a MIPS ELF .o (for flag hunting). Usage: dis_o.py file.o"""
import struct, sys, rabbitizer as r
d = open(sys.argv[1], "rb").read()
shoff, = struct.unpack_from("<I", d, 0x20); shnum, shstr = struct.unpack_from("<HH", d, 0x30)
sh = [struct.unpack_from("<10I", d, shoff + i * 40) for i in range(shnum)]
nm = lambda o: d[sh[shstr][4] + o:d.index(b"\0", sh[shstr][4] + o)].decode()
for s in sh:
    if nm(s[0]) == ".text":
        for i in range(s[5] // 4):
            w, = struct.unpack_from("<I", d, s[4] + i * 4)
            print(r.Instruction(w, vram=i * 4, category=r.InstrCategory.R5900).disassemble())
