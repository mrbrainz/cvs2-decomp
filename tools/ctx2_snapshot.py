#!/usr/bin/env python3
"""Compare local PCSX2 EE RAM with the local ELF; a snapshot is NOT a trace.

No game bytes are emitted or saved. Run from the repository root:
  python3 tools/ctx2_snapshot.py '/path/to/SLUS-20246 (...).01.p2s'
"""
import argparse
import json
from pathlib import Path
import re
import struct
import zipfile


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('savestate', type=Path)
    ap.add_argument('--elf', type=Path, default=Path('disc/SLUS_202.46'))
    args = ap.parse_args()
    elf = args.elf.read_bytes()
    if elf[:5] != b'\x7fELF\x01' or elf[5] != 1:
        ap.error('requires ELF32 little endian')
    baseline = bytearray(32 * 1024 * 1024)
    phoff = struct.unpack_from('<I', elf, 28)[0]
    entsize, count = struct.unpack_from('<HH', elf, 42)
    for i in range(count):
        kind, offset, address, _, size, memsize, _, _ = struct.unpack_from('<8I', elf, phoff + i * entsize)
        if kind == 1:
            if address + memsize > len(baseline) or offset + size > len(elf):
                ap.error('ELF segment outside EE RAM/file')
            baseline[address:address + size] = elf[offset:offset + size]
    with zipfile.ZipFile(args.savestate) as archive:
        ram = archive.read('eeMemory.bin')
    if len(ram) != len(baseline):
        ap.error('requires 32 MiB eeMemory.bin')
    packets = [(0x36B080, 0x36BB10), (0x375990, 0x376610)]
    symbols = Path('config/symbol_addrs.txt').read_text()
    descriptors = [(name, int(address, 16)) for name, address in re.findall(
        r'^(param_\w+) = 0x([0-9a-fA-F]+);', symbols, re.M)
        if 0x37F560 <= int(address, 16) <= 0x37FE60]
    result = {'kind': 'saved RAM snapshot; no executed writer/submission evidence',
              'packets': [{'start': hex(a), 'end_exclusive': hex(b),
                           'changed_bytes': sum(x != y for x, y in zip(ram[a:b], baseline[a:b]))}
                          for a, b in packets],
              'descriptor_count': len(descriptors), 'changed_descriptor_words': [],
              'orphan_descriptor_words': []}
    for name, a in descriptors:
        value = struct.unpack_from('<I', ram, a)[0]
        old = struct.unpack_from('<I', baseline, a)[0]
        entry = {'symbol': name, 'address': hex(a), 'value': hex(value)}
        if value != old:
            result['changed_descriptor_words'].append(entry)
        if any(lo <= (value & 0x0FFFFFFF) < hi for lo, hi in packets):
            result['orphan_descriptor_words'].append(entry)
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
