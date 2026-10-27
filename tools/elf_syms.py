#!/usr/bin/env python3
"""Export .symtab of the game ELF to splat's symbol_addrs.txt format.
Usage: elf_syms.py <ELF> <out symbol_addrs.txt>"""
import struct, sys

def read_syms(path):
    d = open(path, "rb").read()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, shstrndx = struct.unpack_from("<HH", d, 0x30)
    sh = [struct.unpack_from("<10I", d, shoff + i * 40) for i in range(shnum)]
    for s in sh:
        if s[1] == 2:  # SHT_SYMTAB
            strtab = sh[s[6]]
            for i in range(s[5] // 16):
                n, v, sz, info, _, shn = struct.unpack_from("<IIIBBH", d, s[4] + i * 16)
                o = strtab[4] + n
                name = d[o:d.index(b"\0", o)].decode("latin1")
                yield name, v, sz, info & 15, info >> 4, shn

if __name__ == "__main__":
    import os
    # Bootstrap only: symbol_addrs.txt is hand-curated after this, so never append to or
    # overwrite an existing file (appending per line duplicated every rerun).
    if os.path.exists(sys.argv[2]):
        sys.exit(f"elf_syms: {sys.argv[2]} exists; write to a new file and merge by hand")
    out = open(sys.argv[2], "w")
    seen = {}
    for name, v, sz, t, bind, shn in read_syms(sys.argv[1]):
        if t not in (1, 2) or not name or shn == 0:
            continue
        kind = "func" if t == 2 else None
        # MWCC static locals ("tbl$57") and anonymous consts ("@150") aren't valid
        # GNU as identifiers; "$" -> "__", "@" -> "anon_".
        name = name.replace("$", "__").replace("@", "anon_")
        # Duplicate local names, or names differing only by case (would collide as
        # asm filenames on case-insensitive macOS filesystems): suffix with address.
        if name.lower() in seen:
            name = f"{name}_{v:08X}"
        seen[name.lower()] = v
        size = f" size:0x{sz:X}" if sz else ""
        print(f"{name} = 0x{v:08X}; //" + (f" type:{kind}" if kind else "") + f"{size}", file=out)
    out.close()
