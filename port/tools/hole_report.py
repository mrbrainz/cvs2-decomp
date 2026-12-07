#!/usr/bin/env python3
"""P161: why each function hole of the wasm32 build is one, and which guest functions the host libc supplies.

  asm       INCLUDE_ASM (or an MWCC `asm` body) in a linked TU: no C yet
  asm-lib   INCLUDE_ASM in a library TU
  lib-c     matched C in a library TU that is not linked: no shim yet (docs/native-port.md section 5)
  ERROR     anything else, such as matched C of a linked TU that did not reach the link: the build stops

Writes OUT/hole_report.txt. Usage: hole_report.py SRC SYMBOL_ADDRS SPLAT_YAML OUT LLVM_BIN
(SPLAT_YAML = config/cvs2.yaml, whose C subsegments say which TU holds an address)"""
import bisect
import collections
import os
import re
import subprocess
import sys

INCLUDE_ASM = re.compile(r'INCLUDE_ASM\("[^"]+", *(\w+)\)')
STUB = re.compile(r'^int (\w+)\(\) \{', re.M)
SEGMENT = re.compile(r'^ +- \[0x([0-9A-Fa-f]+), (\w+)(?:, (\w+))?', re.M)
START = re.compile(r'^    start: 0x([0-9A-Fa-f]+)\n    vram: 0x([0-9A-Fa-f]+)', re.M)


def text_ranges(yaml):
    """[(start, end, tu)] of the splat config's C subsegments; each ends where the next subsegment starts."""
    start, vram = (int(v, 16) for v in START.search(yaml).groups())
    rows = [(int(a, 16) - start + vram, kind, tu) for a, kind, tu in SEGMENT.findall(yaml) if int(a, 16) >= start]
    return [(a, end, tu) for (a, kind, tu), (end, _, _) in zip(rows, rows[1:]) if kind == 'c']


def owner(ranges, address):
    i = bisect.bisect_right(ranges, (address, float('inf'), '')) - 1
    return ranges[i][2] if i >= 0 and address < ranges[i][1] else None


def classify(holes, sources, linked, ranges, addresses):
    """[(hole, kind, tu)]. sources = {tu: text of src/tu.c}, linked = TUs of the build."""
    included = {name: tu for tu, text in sources.items() for name in INCLUDE_ASM.findall(text)}
    out = []
    for name in sorted(holes):
        tu = included.get(name)
        if tu:
            out.append((name, 'asm' if tu in linked else 'asm-lib', tu))
            continue
        tu = owner(ranges, addresses[name]) if name in addresses else None
        body = sources.get(tu, '')
        if re.search(r'^(?:static\s+)?asm\s[^;{()]*\b%s\s*\(' % name, body, re.M):
            kind = 'asm' if tu in linked else 'asm-lib'
        elif tu and tu not in linked and re.search(r'\b%s\s*\(' % name, body):
            kind = 'lib-c'
        else:
            kind = 'ERROR'
        out.append((name, kind, tu))
    return out


def symbols(llvm, flag, paths):
    r = subprocess.run([llvm + '/llvm-nm', '-gj', flag, *paths], capture_output=True, text=True, check=True)
    return {line.strip() for line in r.stdout.splitlines() if line.strip() and not line.endswith(':')}


def main(argv):
    src, symbol_path, yaml_path, out, llvm = argv
    sources = {}
    for name in os.listdir(src):
        if name.endswith('.c'):
            with open(os.path.join(src, name), errors='surrogateescape') as f:
                sources[name[:-2]] = f.read()
    with open(symbol_path) as f:
        addresses = {m.group(1): int(m.group(2), 16)
                     for m in re.finditer(r'^(\w+)\s*=\s*0x([0-9A-Fa-f]+);.*type:func', f.read(), re.M)}
    with open(yaml_path) as f:
        ranges = text_ranges(f.read())
    with open(os.path.join(out, 'game_tus.txt')) as f:
        linked = set(f.read().split())
    with open(os.path.join(out, 'holes.c')) as f:
        holes = STUB.findall(f.read())
    rows = classify(holes, sources, linked, ranges, addresses)

    # guest function names nothing of ours defines and no stub covers: the module's libc answers them
    objects = [os.path.join(out, d, f) for d in ('game', 'libm') for f in os.listdir(os.path.join(out, d))
               if f.endswith('.o')]
    objects += [os.path.join(out, f) for f in ('boot_slice.o', 'live_arg.o', 'guest_main.o', 'guest_fixups.o')]
    objects += [os.path.join(out, f) for f in sorted(os.listdir(out)) if f.endswith('_holes.o')]  # P164/P166 host bodies
    ours = symbols(llvm, '-U', [*objects, os.path.join(out, 'libport_shims.a'), os.path.join(out, 'holes.o')])
    libc = sorted((symbols(llvm, '-u', objects) - ours) & set(addresses))
    for name in libc:
        tu = owner(ranges, addresses[name])
        rows.append((name, 'ERROR' if tu in linked else 'libc', tu))

    counts = collections.Counter(kind for _, kind, _ in rows)
    with open(os.path.join(out, 'hole_report.txt'), 'w') as f:
        f.write(''.join('%s %s %s\n' % (kind, tu, name) for name, kind, tu in sorted(rows, key=lambda r: (r[1], r[2] or '', r[0]))))
    print('hole_report: %s' % ', '.join('%s %d' % (k, counts[k]) for k in ('asm', 'asm-lib', 'lib-c', 'libc', 'ERROR')))
    bad = ['%s (%s)' % (name, tu) for name, kind, tu in rows if kind == 'ERROR']
    if bad:
        sys.exit('hole_report: unexplained holes: %s' % ' '.join(bad))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
