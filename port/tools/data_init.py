#!/usr/bin/env python3
"""P65: host definitions for the asm-side data a native slice reads, initialised from the PS2 ELF.

hole_stubs.py gives every undefined data symbol a zeroed array; that is right for .bss but wrong for tables
the boot path reads (jump tables, strings, parameter tables). This generator emits real definitions instead,
so hole_stubs sees them as defined:

  zero        all bytes 0 in the ELF            -> zeroed array (as hole_stubs would)
  plain       no word looks like a guest address -> bytes copied (array of twice the PS2 size, like holes)
  functions   every word 0 or a function address -> host `void (*NAME[])()` of those functions
  pointers    every word 0 or a guest address    -> host `void *NAME[]` of &target + offset; data targets
                                                    are emitted too (copied), so strings and tables resolve
  mixed       addresses mixed with other words   -> bytes copied (strings often look like this), listed in
                                                    port_data_unresolved[]: any guest address inside is not
                                                    translated, so the slice reports it

Usage: data_init.py ELF SYMBOL_ADDRS OUT.c NAME...   (NAMEs: data symbols, e.g. hole_stubs' data list)"""
import re
import struct
import sys


def load_elf(path):
    elf = open(path, 'rb').read()
    phoff, = struct.unpack_from('<I', elf, 0x1C)
    count, = struct.unpack_from('<H', elf, 0x2C)
    segs = []
    for i in range(count):
        kind, off, vaddr, _paddr, filesz, memsz = struct.unpack_from('<6I', elf, phoff + i * 32)
        if kind == 1:
            segs.append((vaddr, off, filesz, memsz))
    return elf, segs


def read(elf, segs, address, size):
    for vaddr, off, filesz, memsz in segs:
        if vaddr <= address and address + size <= vaddr + memsz:
            start = address - vaddr
            data = elf[off + start: off + min(start + size, filesz)] if start < filesz else b''
            return data + bytes(size - len(data))
    return None


def load_symbols(path):
    """name -> (address, is_function, size or None)."""
    out = {}
    with open(path) as f:
        lines = f.readlines()
    for line in lines:
        m = re.match(r'(\w+)\s*=\s*0x([0-9A-Fa-f]+);\s*//(.*)', line)
        if m:
            size = re.search(r'size:0x([0-9A-Fa-f]+)', m.group(3))
            out[m.group(1)] = (int(m.group(2), 16), 'type:func' in m.group(3), int(size.group(1), 16) if size else None)
    return out


def classify(blob, address, lo, hi, functions):
    if not any(blob):
        return 'zero'
    if address % 4 or len(blob) % 4:
        return 'plain'
    words = struct.unpack('<%dI' % (len(blob) // 4), blob)
    addressy = [w for w in words if lo <= w < hi]
    if not addressy:
        return 'plain'
    if all(w == 0 or lo <= w < hi for w in words):
        return 'functions' if all(w == 0 or w in functions for w in words) else 'pointers'
    return 'mixed'


def generate(elf, segs, symbols, names):
    lo = min(v for v, _, _, _ in segs)
    hi = max(v + m for v, _, _, m in segs)
    functions = {a: n for n, (a, f, _) in symbols.items() if f}
    data = sorted((a, s, n) for n, (a, f, s) in symbols.items() if not f and s)
    def owner(address):
        for a, s, n in data:
            if a <= address < a + s:
                return n, address - a
        return None
    lines, externs, targets, unresolved, kinds = [], set(), set(), [], {}
    pending, done = list(names), set()
    while pending:
        name = pending.pop(0)
        if name in done:
            continue
        done.add(name)
        if name not in symbols or symbols[name][1] or not symbols[name][2]:
            unresolved.append((name, 'no sized data symbol'))
            continue
        address, _, size = symbols[name]
        blob = read(elf, segs, address, size)
        if blob is None:
            unresolved.append((name, 'outside PT_LOAD'))
            continue
        kind = classify(blob, address, lo, hi, functions)
        kinds[name] = kind
        if kind in ('zero', 'plain', 'mixed'):
            body = '' if kind == 'zero' else ' = {' + ','.join(str(b) for b in blob) + '}'
            lines.append('unsigned char %s[%d] __attribute__((aligned(16)))%s;  /* %s 0x%06X */'
                         % (name, 2 * size, body, kind, address))
            if kind == 'mixed':
                unresolved.append((name, 'mixed: bytes copied, guest addresses inside not translated'))
            continue
        words = struct.unpack('<%dI' % (size // 4), blob)
        items = []
        for w in words:
            if w == 0:
                items.append('0')
            elif kind == 'functions':
                externs.add('void %s();' % functions[w])
                items.append(functions[w])
            elif w in functions:
                externs.add('void %s();' % functions[w])
                items.append('(void *)%s' % functions[w])
            else:
                hit = owner(w)
                if not hit:
                    unresolved.append((name, 'address 0x%06X has no sized symbol' % w))
                    items.append('0')
                    continue
                target, offset = hit
                targets.add(target)
                items.append('(void *)((char *)%s + %d)' % (target, offset))
                pending.append(target)
        decl = 'void (*%s[%d])()' % (name, len(words)) if kind == 'functions' else 'void *%s[%d]' % (name, len(words))
        lines.append('%s = {%s};  /* %s 0x%06X */' % (decl, ', '.join(items), kind, address))
    for target in targets:   # declared with the type its own definition gets
        kind = kinds.get(target)
        externs.add('extern void (*%s[])();' % target if kind == 'functions' else
                    'extern void *%s[];' % target if kind == 'pointers' else 'extern unsigned char %s[];' % target)
    out = ['/* GENERATED by port/tools/data_init.py from the PS2 ELF: asm-side data of a native slice. */']
    out += sorted(externs)
    out += lines
    out.append('const char *const port_data_unresolved[] = {%s0};'
               % ''.join('"%s: %s", ' % u for u in unresolved))
    return '\n'.join(out) + '\n', kinds, unresolved


def main(argv):
    if len(argv) < 4:
        print(__doc__, file=sys.stderr)
        return 2
    elf, segs = load_elf(argv[0])
    text, kinds, unresolved = generate(elf, segs, load_symbols(argv[1]), argv[3:])
    open(argv[2], 'w').write(text)
    counts = {}
    for kind in kinds.values():
        counts[kind] = counts.get(kind, 0) + 1
    print('data_init: %s; %d unresolved -> %s' % (', '.join('%s %d' % kv for kv in sorted(counts.items())),
                                                  len(unresolved), argv[2]))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
