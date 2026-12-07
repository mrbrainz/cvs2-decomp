#!/usr/bin/env python3
"""P152: the asm-side data of the wasm32 build at its PS2 addresses.

The game's data and bss become one block of wasm linear memory that starts at the same address as on the PS2
(wasm-ld --global-base = LO, the block's object first on the link line). Every asm-side data symbol is an alias
into it, so a pointer to data, packed numbers that look like one, and offsets past the end of a symbol all mean
what they meant on the PS2: nothing is classified or rewritten. The module holds the block as zeros (P216): at
start-up port_guest_image_init (generated C) has boot_slice.c read the initialised part from SLUS_202.46 on the
player's disc, checked by its SHA-256. Then it writes the two kinds of word that cannot stay as they are:

  function pointers   a function's address is a table index on the host. Which words are function addresses comes
                      from the matching build's relocations (build/, relinked with --emit-relocs), plus tables
                      whose words are all 0 or a function address (static functions have no relocation)
  moved data          a pointer to a symbol that C or a shim defines must reach that definition, not the stale
                      copy in the block: a word equal to such a symbol's address is rewritten when relocated

port_data_unresolved[] lists what is left, apart from the words of NOT_POINTERS: marked words into the middle of
a moved symbol (only a relocation says so, and packed numbers get relocations too) and words equal to the address
of a symbol that is static in C or a shim, which cannot be named from here. Both are left as they are.

The native build needs neither the disc nor the matching build for this (P217): config/guest_pointers.txt lists the
words that are pointers, by address and the symbol they point at, with the size and SHA-256 of the initialised
bytes. It holds no data words. Which data pointers are moved is worked out in each build from what C and the shims
define. Where the matching build exists, wasm_boot.sh checks the list against it.

Usage: guest_image.py update     write config/guest_pointers.txt (needs disc/SLUS_202.46 and the matching build)
       guest_image.py check      exit 1 when the list differs from the matching build; nothing to check without one
Imported by wasm_link.py: generate(); by psp_build.py: block(), relocations(), pointer_words()."""
import bisect
import hashlib
import os
import re
import struct
import subprocess
import sys
import tempfile

import data_init

LO = 0x37C780       # first asm-side data symbol of SLUS-20246; checked against the symbol table
HI = 0x56B300       # end of the loaded segment's bss

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LIST = 'config/guest_pointers.txt'
SYMBOLS = 'config/symbol_addrs.txt'
ELF = 'disc/SLUS_202.46'
LINK_SCRIPT = 'build/SLUS_202.46.ld'

AUTO_DATA = re.compile(r'D_([0-9A-F]{8})$')

# Marked words reviewed as data (SLUS-20246): address -> why it is not a pointer. A word here that equals a function's
# address stays a number too (P157: packed halfwords splat labelled with a function name; as a table index on the
# host, load_adrs_tbl+0x20 sent the arcade select's dm01 model load to a wild address).
NOT_POINTERS = {
    0x382B1C: 'dm02_00_tbl+0x6C: 0x220050 (pl1a_spd2), packed halfwords',
    0x3861C0: 'dm20_01_tbl_01_0f+0x10: 0x1E0190 (cmd_provoke_ck_001E0190), packed halfwords',
    0x386220: 'dm20_01_tbl_01_12+0x10: 0x130190 (flPS2AddMatrix_0015), packed halfwords',
    0x386FF0: 'dm23_tbl_00_08+0x0: 0x1E00F0 (cmd_gshot_ck), packed halfwords',
    0x387010: 'dm23_tbl_00_09+0x10: 0x1E00F0 (cmd_gshot_ck), packed halfwords',
    0x387030: 'dm23_tbl_00_0a+0x10: 0x1B00F0 (mv07_00), packed halfwords',
    0x387200: 'dm23_tbl_01_09+0x0: 0x2000F0 (em11_special), packed halfwords',
    0x387210: 'dm23_tbl_01_09+0x10: 0x1F00F0 (pl0d_sp042), packed halfwords',
    0x38A590: 'load_adrs_tbl+0x20: 0x2A4000 (pshl11_00_die0), an offset into RAM_FREE_WORK_START',
    0x38A5DC: 'load_adrs_tbl+0x6C: 0x254000 (cmd_syoryu_ck_00254000), an offset into RAM_FREE_WORK_START',
    0x395FAC: 'type00_alp_00395FA0+0xC: 0x190000 (exbs_set12), packed halfwords',
    0x3BBE04: 'dc11_model_tbl0+0x14: 0x350040 (goku_connect), packed halfwords',
    0x3BC140: 'null_chmem+0x0: 0x190000 (exbs_set12), packed halfwords',
    0x38A5F0: 'load_adrs_tbl: one of a run of 0x2000 multiples, some past the end of memory (sizes)',
    0x3965DC: 'two halfwords (19, 56)',
    0x3CC860: 'the string "JOE"',
    0x3DA650: 'two halfwords (55, 56) in a Keycode table',
    0x3DB290: 'two halfwords (96, 56) in a Keycode table',
    0x3E35D0: 'the string "DIE"',
}


def relocation_addresses(elf):
    """Addresses of the R_MIPS_32 words of an ELF32 LE linked with --emit-relocs."""
    shoff, = struct.unpack_from('<I', elf, 0x20)
    count, = struct.unpack_from('<H', elf, 0x30)
    out = set()
    for i in range(count):
        section = struct.unpack_from('<10I', elf, shoff + i * 40)
        if section[1] != 9:     # SHT_REL
            continue
        offset, size = section[4], section[5]
        for k in range(size // 8):
            address, info = struct.unpack_from('<II', elf, offset + k * 8)
            if info & 255 == 2:  # R_MIPS_32
                out.add(address)
    return out


def relocations(root, out=None, ld='mipsel-linux-gnu-ld'):
    """Relink the matching build's objects with relocations kept; build/ is only read. The linked file holds disc data,
    so it goes to a temporary folder, not to a build's output (out is unused: psp_build.py passes it)."""
    script = os.path.join(root, LINK_SCRIPT)
    if not os.path.exists(script):
        raise SystemExit('guest_image: %s missing: run the matching build (ninja) first' % script)
    with tempfile.TemporaryDirectory() as d:
        target = os.path.join(d, 'relocs.elf')
        subprocess.run([ld, '-EL', '-T', 'config/undefined_syms_auto.txt', '-T', 'config/undefined_funcs_auto.txt',
                        '-T', script, '--no-check-sections', '--emit-relocs', '-o', target],
                       cwd=root, check=True, stdin=subprocess.DEVNULL)
        with open(target, 'rb') as f:
            return relocation_addresses(f.read())


def sized_data(symbols, lo):
    return sorted((a, s, n) for n, (a, f, s) in symbols.items() if not f and s and a >= lo)


def covering(data, starts, word):
    """The sized data symbol that word points at or into, or None."""
    i = bisect.bisect_right(starts, word) - 1
    return data[i][2] if i >= 0 and word < data[i][0] + data[i][1] else None


def find_pointers(blob, symbols, relocated, lo=LO, reviewed=NOT_POINTERS):
    """blob = the block's bytes from lo. Returns three {address of a word: symbol}: function pointers, pointers to the
    start of a data symbol, pointers into one."""
    functions = {a: n for n, (a, f, _) in symbols.items() if f}
    names = {a: n for n, (a, f, _) in symbols.items() if not f}
    data = sized_data(symbols, lo)
    starts = [a for a, _, _ in data]
    # sized symbols made of function pointers only
    tables = set()
    for a, s, _ in data:
        if a % 4 or s % 4 or a - lo + s > len(blob):
            continue
        words = struct.unpack_from('<%dI' % (s // 4), blob, a - lo)
        if any(words) and all(w == 0 or w in functions for w in words):
            tables.update(range(a, a + s, 4))
    calls, exact, inside = {}, {}, {}
    for offset in range((-lo) % 4, len(blob) - 3, 4):
        address = lo + offset
        word, = struct.unpack_from('<I', blob, offset)
        if address in reviewed:
            continue
        if word in functions:
            if address in relocated or address in tables:
                calls[address] = functions[word]
        elif address in relocated:
            if word in names:
                exact[address] = names[word]
            elif covering(data, starts, word):
                inside[address] = covering(data, starts, word)
    return calls, exact, inside


def resolve(exact, inside, symbols, moved, static=(), lo=LO):
    """({address: moved symbol}, [unresolved]) of the data pointers, given the data names that C and the shims define
    globally (moved) and as statics."""
    moved = set(moved)
    static = set(static) - moved
    moved_at = {symbols[n][0]: n for n in sorted(moved) if n in symbols and not symbols[n][1]}
    static_at = {symbols[n][0]: n for n in static if n in symbols and not symbols[n][1]}
    data = sized_data(symbols, lo)
    starts = [a for a, _, _ in data]
    redirect, unresolved = {}, []
    for address in sorted([*exact, *inside]):
        owner = inside.get(address)
        if owner is None:
            word = symbols[exact[address]][0]
            if word in static_at:
                unresolved.append('0x%06X: points at %s, static outside the block' % (address, static_at[word]))
                continue
            if word in moved_at:
                redirect[address] = moved_at[word]
                continue
            owner = covering(data, starts, word)
        if owner in moved or owner in static:
            unresolved.append('0x%06X: points inside %s, defined outside the block' % (address, owner))
    return redirect, unresolved


def pointer_words(blob, symbols, relocated, moved, static=(), lo=LO, reviewed=NOT_POINTERS):
    """Returns ({address: function}, {address: moved symbol}, [unresolved]) straight from the block's bytes."""
    calls, exact, inside = find_pointers(blob, symbols, relocated, lo, reviewed)
    return (calls, *resolve(exact, inside, symbols, moved, static, lo))


KINDS = ('call', 'data', 'into')
HEADER = '''# GENERATED by port/tools/guest_image.py update (P217): the pointers in the data block of SLUS-20246.
# Addresses and symbol names only, no data words. KIND SYMBOL ADDRESS...: the words at these addresses point at a
# function (call), at the start of a data symbol (data) or into one (into).
# size, sha256: the block's initialised bytes from 0x%X, which the game reads from the player's disc.
''' % LO


def list_text(pointers, size, sha256):
    """The text of LIST; pointers = find_pointers()' result."""
    lines = ['size %d' % size, 'sha256 %s' % sha256]
    for kind, words in zip(KINDS, pointers):
        at = {}
        for address, name in sorted(words.items()):
            at.setdefault(name, []).append('%X' % address)
        lines += ['%s %s %s' % (kind, name, ' '.join(at[name])) for name in sorted(at)]
    return HEADER + '\n'.join(lines) + '\n'


def read_list(text, symbols):
    """((calls, exact, inside), size, sha256) of LIST's text; stops on a name that symbol_addrs.txt lacks."""
    words, size, sha256, lost = {k: {} for k in KINDS}, None, None, set()
    for line in text.splitlines():
        f = line.split()
        if not f or f[0].startswith('#'):
            continue
        if f[0] == 'size':
            size = int(f[1])
        elif f[0] == 'sha256':
            sha256 = f[1]
        else:
            if f[1] not in symbols or symbols[f[1]][1] != (f[0] == 'call'):
                lost.add(f[1])
            words[f[0]].update((int(a, 16), f[1]) for a in f[2:])
    if lost or not size or not sha256:
        raise SystemExit('guest_image: %s is out of date (not in %s: %s): run port/tools/guest_image.py update beside '
                         'the matching build' % (LIST, SYMBOLS, ' '.join(sorted(lost)[:8]) or '-'))
    return tuple(words[k] for k in KINDS), size, sha256


def current_text(root=ROOT):
    """What LIST should hold, from the disc's ELF and the matching build."""
    elf, segs = data_init.load_elf(os.path.join(root, ELF))
    symbols = data_init.load_symbols(os.path.join(root, SYMBOLS))
    blob, size = block(elf, segs), initialised(segs)
    return list_text(find_pointers(blob, symbols, relocations(root)), size, hashlib.sha256(blob[:size]).hexdigest())


def block(elf, segs, lo=LO, hi=HI):
    blob = data_init.read(elf, segs, lo, hi - lo)
    if blob is None:
        raise SystemExit('guest_image: 0x%X-0x%X is not in a loaded segment' % (lo, hi))
    return blob


def initialised(segs, lo=LO, hi=HI):
    """Bytes from lo that the ELF file holds (.data and .rodata); the rest of the block is bss."""
    for vaddr, _off, filesz, _memsz in segs:
        if vaddr <= lo < vaddr + filesz:
            return min(vaddr + filesz, hi) - lo
    raise SystemExit('guest_image: no file data at 0x%X' % lo)


def assembly(symbols, aliases, size, lo=LO):
    """wasm assembly: the block as zeros (no disc data; .rodata keeps it first in memory), then one alias per name
    in aliases."""
    lines = ['\t.section\t.rodata.port_guest_image,"",@', '\t.globl\tport_guest_image', '\t.p2align\t4',
             'port_guest_image:', '\t.skip\t%d' % size, '\t.size\tport_guest_image, %d' % size]
    for name in sorted(aliases):
        address, _, length = symbols[name]
        length = min(length or 4, lo + size - address)
        lines += ['\t.globl\t%s' % name, '\t.set\t%s, port_guest_image+%d' % (name, address - lo),
                  '\t.size\t%s, %d' % (name, length)]
    return '\n'.join(lines) + '\n'


def fixups(calls, redirect, unresolved, lo=LO, shadows=(), size=0, sha256=''):
    """C source of port_guest_image_init() and port_data_unresolved[]. size and sha256 describe the block's initialised
    bytes, which the player's disc supplies. shadows = [(address, size, name)] of block
    symbols that C or a shim defines elsewhere: port_guest_shadows[] lets a dump read the live copy (P158)."""
    out = ['/* GENERATED by port/tools/guest_image.py from config/guest_pointers.txt. */',
           '#include <stdio.h>', '#include <stdlib.h>', '#include <stdint.h>', 'extern unsigned char port_guest_image[];',
           'void port_guest_image_load(void *to, unsigned address, unsigned size, const char *sha256);']
    out += ['extern void %s();' % n for n in sorted(set(calls.values()))]
    out += ['extern unsigned char %s[];' % n for n in sorted(set(redirect.values()) | {n for _, _, n in shadows})]
    out.append('static const struct { uint32_t at; void (*to)(); } calls[] = {')
    out += ['    {0x%X, %s},' % item for item in sorted(calls.items())]
    out.append('    {0, 0}};')
    out.append('static const struct { uint32_t at; unsigned char *to; } moved[] = {')
    out += ['    {0x%X, %s},' % item for item in sorted(redirect.items())]
    out.append('    {0, 0}};')
    out.append('const struct port_guest_shadow { uint32_t at, size; const unsigned char *live; } port_guest_shadows[] = {')
    out += ['    {0x%X, 0x%X, %s},' % item for item in sorted(shadows)]
    out.append('    {0, 0, 0}};')
    out.append('const char *const port_data_unresolved[] = {%s0};' % ''.join('"%s", ' % u for u in unresolved))
    out.append('''void port_guest_image_init(void) {
    unsigned i;
    if ((uintptr_t)port_guest_image != 0x%Xu) {
        printf("guest image at %%p, not at its PS2 address: link order or --global-base\\n", (void *)port_guest_image);
        exit(3);
    }
    port_guest_image_load(port_guest_image, 0x%Xu, %uu, "%s");
    for (i = 0; calls[i].at; i++) *(void (**)())(uintptr_t)calls[i].at = calls[i].to;
    for (i = 0; moved[i].at; i++) *(unsigned char **)(uintptr_t)moved[i].at = moved[i].to;
}''' % (lo, lo, size, sha256))
    return '\n'.join(out) + '\n'


def auto_address(name):
    """The address in a splat data name (D_003866FC), which config/symbol_addrs.txt does not list; else None."""
    m = AUTO_DATA.match(name)
    return int(m.group(1), 16) if m else None


def add_auto_data(symbols, names):
    """P161: symbols plus an entry (address, data, size unknown) for each unlisted splat data name."""
    out = dict(symbols)
    for name in names:
        if name not in out and auto_address(name) is not None:
            out[name] = (auto_address(name), False, 0)
    return out


def generate(root, wanted, defined, static, out):
    """Writes out/guest_image.s and out/guest_fixups.c from root's LIST and SYMBOLS. wanted = data names the link still
    needs; defined / static = names the compiled C and the shims define, globally / as statics. Returns (aliases, calls,
    redirect, unresolved)."""
    listed = data_init.load_symbols(os.path.join(root, SYMBOLS))
    with open(os.path.join(root, LIST)) as f:
        (calls, exact, inside), size, sha256 = read_list(f.read(), listed)
    symbols = add_auto_data(listed, wanted)
    below = [n for n in wanted if n in symbols and not symbols[n][1] and symbols[n][0] < LO]
    if below:
        raise SystemExit('guest_image: data below the block: %s' % ' '.join(sorted(below)))
    aliases = {n for n in wanted if n in symbols and not symbols[n][1] and LO <= symbols[n][0] < HI}
    redirect, unresolved = resolve(exact, inside, symbols, defined, static)
    shadows = sorted((symbols[n][0], symbols[n][2], n) for n in set(defined)
                     if n in symbols and not symbols[n][1] and symbols[n][2] and LO <= symbols[n][0] < HI)
    with open(os.path.join(out, 'guest_image.s'), 'w') as f:
        f.write(assembly(symbols, aliases, HI - LO))
    with open(os.path.join(out, 'guest_fixups.c'), 'w') as f:
        f.write(fixups(calls, redirect, unresolved, shadows=shadows, size=size, sha256=sha256))
    return aliases, calls, redirect, unresolved


def main(argv, root=ROOT, current=current_text):
    if argv not in (['update'], ['check']):
        print(__doc__, file=sys.stderr)
        return 2
    path = os.path.join(root, LIST)
    if argv == ['check'] and not all(os.path.exists(os.path.join(root, f)) for f in (ELF, LINK_SCRIPT)):
        print('guest_image: no matching build here: %s used as it is' % LIST)
        return 0
    text = current(root)
    if argv == ['update']:
        with open(path, 'w') as f:
            f.write(text)
        print('guest_image: wrote %s' % LIST)
        return 0
    with open(path) as f:
        have = f.read()
    if have != text:
        changed = sorted(set(have.splitlines()) ^ set(text.splitlines()))
        print('guest_image: %s differs from the matching build (%d lines, first: %s): run python3 '
              'port/tools/guest_image.py update and commit it' % (LIST, len(changed), changed[0][:100] if changed else 'order'),
              file=sys.stderr)
        return 1
    print('guest_image: %s is current' % LIST)
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
