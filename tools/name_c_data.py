#!/usr/bin/env python3
"""Name compiler-emitted data sections of a C object after their original symbols.

MWCC emits each static/anonymous table (switch jump tables `@N`, function-local
statics `name$N`) in its own section, all called `.data`/`.rodata`/... . For every
such section referenced from a function's code, this finds the original symbol via
the original ELF's .relmain entry at the same instruction (function address from
config/symbol_addrs.txt + reloc offset), renames the section to `<sec>.<orig name>`
and sets its alignment to 1 (the asm data around it carries the original padding).
configure.py's linker-script patch then places `<obj>(<sec>.<name>)` exactly where
the symbol was in the TU's asm data (see tools/strip_c_data.py).

Usage: name_c_data.py <obj.o> <original.elf> <symbol_addrs.txt>
Prints nothing on success; fails if a referenced section can't be mapped."""
import re, struct, sys

DATA_SECS = (".data", ".rodata", ".sdata", ".sbss", ".bss")


def sections(d):
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, shstrndx = struct.unpack_from("<HH", d, 0x30)
    return shoff, shstrndx, [list(struct.unpack_from("<10I", d, shoff + i * 40)) for i in range(shnum)]


def cstr(d, off):
    return d[off:d.index(b"\0", off)].decode("latin1")


def orig_relocs(path):
    """address -> referenced symbol value, from the original ELF's REL sections."""
    d = open(path, "rb").read()
    _, _, sh = sections(d)
    symtab = next(s for s in sh if s[1] == 2)
    vals = [struct.unpack_from("<I", d, symtab[4] + i * 16 + 4)[0] for i in range(symtab[5] // 16)]
    out = {}
    for s in sh:
        if s[1] == 9:
            for k in range(s[5] // 8):
                off, info = struct.unpack_from("<II", d, s[4] + k * 8)
                if info >> 8:
                    out[off] = vals[info >> 8]
    return out


def main():
    obj, elf, syms = sys.argv[1:4]
    addr = {}
    name_at = {}
    for line in open(syms):
        m = re.match(r"(\S+) = 0x([0-9A-Fa-f]+);(.*)", line)
        if m:
            a = int(m[2], 16)
            if "type:func" in m[3]:
                addr[m[1]] = a
            else:
                name_at.setdefault(a, m[1])
    d = bytearray(open(obj, "rb").read())
    shoff, shstrndx, sh = sections(d)
    secname = lambda s: cstr(d, sh[shstrndx][4] + s[0])
    symtab_i = next(i for i, s in enumerate(sh) if s[1] == 2)
    st = sh[symtab_i]
    syms_o = [struct.unpack_from("<IIIBBH", d, st[4] + i * 16) for i in range(st[5] // 16)]
    strtab = sh[st[6]][4]
    func_of = {}  # text section index -> function name
    for n, v, _, info, _, shn in syms_o:
        if info & 15 == 2 and v == 0:
            func_of[shn] = cstr(d, strtab + n)

    rel = None
    want = {}  # data section index -> original symbol name
    for s in sh:
        if s[1] != 9 or secname(sh[s[7]]) != ".text" or s[7] not in func_of:
            continue
        fn = func_of[s[7]]
        if fn not in addr:
            continue
        for k in range(s[5] // 8):
            off, info = struct.unpack_from("<II", d, s[4] + k * 8)
            shn = syms_o[info >> 8][5]
            if not (0 < shn < len(sh)) or secname(sh[shn]) not in DATA_SECS:
                continue
            sym = syms_o[info >> 8]
            if sym[3] >> 4 != 0:  # global data symbols are linked by name already
                continue
            if rel is None:
                rel = orig_relocs(elf)
            target = rel.get(addr[fn] + off)
            if target is None or target not in name_at:
                sys.exit(f"{obj}: {fn}+{off:#x}: no original reloc/symbol for {secname(sh[shn])}")
            prev = want.setdefault(shn, name_at[target])
            if prev != name_at[target]:
                sys.exit(f"{obj}: section {shn} maps to both {prev} and {name_at[target]}")
    if not want:
        return
    # append new names to .shstrtab (moved to the end of the file)
    names = bytearray(d[sh[shstrndx][4]:sh[shstrndx][4] + sh[shstrndx][5]])
    for shn, nm in want.items():
        new = f"{secname(sh[shn])}.{nm}".encode() + b"\0"
        sh[shn][0] = len(names)
        names += new
        sh[shn][8] = 1  # sh_addralign
    sh[shstrndx][4], sh[shstrndx][5] = len(d), len(names)
    d += names
    for i, s in enumerate(sh):
        struct.pack_into("<10I", d, shoff + i * 40, *s)
    open(obj, "wb").write(d)


main()
