#!/usr/bin/env python3
"""Recover switch jump-table case labels for the recomp (P02/P35 input, rebuilt as a tool in P62).

  python3 tools/recomp_switch_labels.py [--elf build/SLUS_202.46.elf] [--generated port/build/recomp-gen/out2]
                                        [--out port/build/recomp/switch_resume_labels.json]

Writes {"<entry hex>": ["<label hex>", ...]}: for every recompiled function (range from the `// Address: A - B`
header of its generated .cpp), the targets of jump tables that point into it. recomp_build.py registers each label
as an entry and recomp_resume_patch.py adds the matching `case` to the function's entry switch.

A jump table is a run of >= 2 consecutive aligned words, outside every function's code, whose values are 4-aligned
addresses inside one and the same function. Code words are never read as table entries (an R-type instruction can
look like an address). Output is derived from the disc ELF: it lives in the ignored port/build tree only.
"""
import argparse
import bisect
import json
import pathlib
import re
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
ADDR_RE = re.compile(r'^// Address: 0x([0-9a-fA-F]+) - 0x([0-9a-fA-F]+)', re.M)


def load_sections(elf_bytes):
    """[(vaddr, bytes)] for PROGBITS sections of a 32-bit little-endian ELF."""
    if elf_bytes[:4] != b'\x7fELF' or elf_bytes[4] != 1 or elf_bytes[5] != 1:
        raise ValueError('not a 32-bit little-endian ELF')
    shoff, = struct.unpack_from('<I', elf_bytes, 0x20)
    shentsize, shnum = struct.unpack_from('<HH', elf_bytes, 0x2E)
    out = []
    for i in range(shnum):
        _name, typ, _flags, addr, off, size = struct.unpack_from('<IIIIII', elf_bytes, shoff + i * shentsize)
        if typ == 1 and addr and size:  # SHT_PROGBITS with a load address
            out.append((addr, elf_bytes[off:off + size]))
    return out


def function_ranges(generated):
    """Sorted [(start, end, entry)] from generated .cpp headers (end exclusive)."""
    ranges = {}
    for path in pathlib.Path(generated).glob('*.cpp'):
        head = path.read_text(errors='replace')[:400]
        m = ADDR_RE.search(head)
        if m:
            start, end = int(m[1], 16), int(m[2], 16)
            if end > start:
                ranges[start] = (start, end, start)
    return sorted(ranges.values())


def find_tables(sections, ranges, min_len=2):
    """{entry: set(labels)} from runs of in-function pointers in non-code words."""
    starts = [r[0] for r in ranges]

    def owner(addr):
        i = bisect.bisect_right(starts, addr) - 1
        if i >= 0 and ranges[i][0] <= addr < ranges[i][1]:
            return ranges[i]
        return None

    labels = {}
    tables = 0
    for base, data in sections:
        run, run_fn = [], None

        def flush():
            nonlocal tables
            if run_fn is not None and len(run) >= min_len:
                labels.setdefault(run_fn[2], set()).update(run)
                tables += 1

        for off in range(0, len(data) - 3, 4):
            addr = base + off
            if owner(addr):          # code word: ends any run
                flush(); run, run_fn = [], None
                continue
            v, = struct.unpack_from('<I', data, off)
            fn = owner(v) if v % 4 == 0 else None
            if fn is not None and fn == run_fn:
                run.append(v)
                continue
            flush()
            run, run_fn = ([v], fn) if fn is not None else ([], None)
        flush()
    return labels, tables


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--elf', type=pathlib.Path, default=ROOT / 'build/SLUS_202.46.elf')
    ap.add_argument('--generated', type=pathlib.Path, default=ROOT / 'port/build/recomp-gen/out2')
    ap.add_argument('--out', type=pathlib.Path, default=ROOT / 'port/build/recomp/switch_resume_labels.json')
    args = ap.parse_args(argv)
    ranges = function_ranges(args.generated)
    if not ranges:
        sys.exit(f'no generated functions with address headers in {args.generated}')
    labels, tables = find_tables(load_sections(args.elf.read_bytes()), ranges)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    data = {f'{e:x}': [f'{l:x}' for l in sorted(ls)] for e, ls in sorted(labels.items())}
    args.out.write_text(json.dumps(data, indent=0) + '\n')
    print(f'{len(ranges)} functions, {tables} tables, {len(data)} functions with tables, '
          f'{sum(len(v) for v in data.values())} labels -> {args.out}')


if __name__ == '__main__':
    main()
