#!/usr/bin/env python3
"""P91: inventory of the flib VU1 microprograms.

Static part: every flib shader descriptor `param_KKKK_MMMM` (config/symbol_addrs.txt; layout in port/FLIB.md,
Clay pipeline) points at a one-tag DMA chain whose VIF stream (tag upper half + body) uploads its microprogram
with MPG. For each descriptor this lists the chain, MPG VU address and size, E-bit addresses, and the
AddMatrix / material / input / GIF-format fields.

Dynamic part (optional): a CVS2_VU1_TRACE directory (port/recomp/vu1_trace.cpp) holds inventory.txt and one
code_<fnv>.bin per VU1 code image seen at an execution. Each image is matched to the descriptor whose MPG
bytes it starts with (a shorter program leaves the previous program's tail behind, so images are compared
by MPG prefix, not whole), and executions, resumes, start PCs, TOP values and the EE function that started
them are summed per descriptor.

  python3 tools/recomp_vu1_inventory.py build/SLUS_202.46.elf [--trace try/scratch/p91/rec] [--markdown]
"""
import argparse
import collections
import pathlib
import re
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import vudis  # noqa: E402

DESCRIPTOR = re.compile(r'param_[0-9a-f]{4}_[0-9a-f]{4}')


def read_symbols(path):
    """(data symbols by address, sorted function list of (start, size, name))."""
    data, funcs = {}, []
    for line in pathlib.Path(path).read_text().splitlines():
        m = re.match(r'(\S+) = 0x([0-9A-Fa-f]+);(.*)', line)
        if not m:
            continue
        address = int(m[2], 16)
        data[address] = m[1]
        f = re.search(r'type:func size:0x([0-9A-Fa-f]+)', m[3])
        if f:
            funcs.append((address, int(f[1], 16), m[1]))
    funcs.sort()
    return data, funcs


def function_at(funcs, address):
    for start, size, name in funcs:
        if start <= address < start + size:
            return name
    return f'0x{address:x}'


def parse_mpgs(stream):
    """MPG uploads in a VIF stream (NOPs skipped; stops at the first other VIFcode).
    Returns [(vu_address, instructions, code_bytes)]. MPG data starts 64-bit aligned in the stream."""
    i, out = 0, []
    while i + 4 <= len(stream):
        code = struct.unpack_from('<I', stream, i)[0]
        cmd = (code >> 24) & 0x7F
        if cmd == 0:
            i += 4
            continue
        if cmd != 0x4A:
            break
        num = (code >> 16) & 0xFF or 256
        address = (code & 0xFFFF) * 8
        i += 4
        if i % 8:
            i += 4
        out.append((address, num, stream[i:i + num * 8]))
        i += num * 8
    return out


def ebit_addresses(address, code):
    return [address + k * 8 for k in range(len(code) // 8)
            if struct.unpack_from('<I', code, k * 8 + 4)[0] & (1 << 30)]


def descriptors(elf, symbols, funcs):
    rows = []
    for address, name in sorted(symbols.items()):
        if not DESCRIPTOR.match(name):
            continue
        words = struct.unpack('<11I', vudis.elf_read(elf, address, 0x2C))
        tag = vudis.elf_read(elf, words[0], 16)
        qwc = struct.unpack_from('<Q', tag)[0] & 0xFFFF
        stream = tag[8:] + vudis.elf_read(elf, words[0] + 16, qwc * 16)
        mpgs = parse_mpgs(stream)
        rows.append(dict(name=DESCRIPTOR.match(name)[0], address=address, chain=words[0], mpgs=mpgs,
                         ebits=[e for a, _, c in mpgs for e in ebit_addresses(a, c)],
                         add_matrix=function_at(funcs, words[4]), material=words[5], input=words[6], gif=words[7]))
    return rows


def read_trace(directory):
    """inventory.txt -> {fnv: dict(executions, resumes, first_flip, pcs, tops, callers)}."""
    images = {}
    for line in (pathlib.Path(directory) / 'inventory.txt').read_text().splitlines():
        if not line or line.startswith('#'):
            continue
        fields = line.split()
        if len(fields) < 7:
            raise ValueError(f'inventory line has {len(fields)} fields: {line!r}')
        images[fields[0]] = dict(executions=int(fields[1]), resumes=int(fields[2]), first_flip=int(fields[3]),
                                 pcs={int(x, 16) for x in fields[4].split(',') if x},
                                 tops={int(x, 16) for x in fields[5].split(',') if x},
                                 callers=[tuple(int(v, 16) for v in c.split('/')) for c in fields[6].split(',')
                                          if '/' in c])
    return images


def match_images(rows, directory, images):
    """Attach trace totals to descriptors. Returns the image hashes no descriptor matched."""
    unmatched = []
    for h, info in images.items():
        code = (pathlib.Path(directory) / f'code_{h}.bin').read_bytes()
        hits = [r for r in rows if r['mpgs'] and all(code[a:a + len(c)] == c for a, _, c in r['mpgs'])]
        if not hits:
            unmatched.append(h)
            continue
        # Several descriptors can only match the same image if one program is a prefix of another; the
        # longest upload is the one that was loaded.
        best = max(hits, key=lambda r: sum(len(c) for _, _, c in r['mpgs']))
        total = best.setdefault('trace', dict(executions=0, resumes=0, first_flip=None, pcs=set(), tops=set(),
                                              callers=set(), images=0))
        total['executions'] += info['executions']
        total['resumes'] += info['resumes']
        total['first_flip'] = min(f for f in (total['first_flip'], info['first_flip']) if f is not None)
        total['pcs'] |= info['pcs']
        total['tops'] |= info['tops']
        total['callers'] |= {pc for pc, _ in info['callers']}
        total['images'] += 1
    return unmatched


def render(rows, funcs, unmatched, markdown):
    head = ['descriptor', 'chain', 'MPG at+instrs', 'E-bit pcs', 'AddMatrix', 'mat', 'in', 'gif',
            'runs', 'resumes', 'start pcs', 'TOPs', 'started by', 'first flip']
    lines = []
    if markdown:
        lines += ['| ' + ' | '.join(head) + ' |', '|' + '---|' * len(head)]
    for r in rows:
        t = r.get('trace')
        cells = [r['name'], f"0x{r['chain']:x}", ' '.join(f'0x{a:x}+{n}' for a, n, _ in r['mpgs']),
                 ','.join(f'0x{e:x}' for e in r['ebits']), r['add_matrix'], str(r['material']),
                 f"0x{r['input']:x}", f"0x{r['gif']:x}"]
        if t:
            cells += [str(t['executions']), str(t['resumes']), ','.join(f'0x{p:x}' for p in sorted(t['pcs'])),
                      ','.join(f'0x{p:x}' for p in sorted(t['tops'])),
                      ','.join(sorted({function_at(funcs, pc) for pc in t['callers']})), str(t['first_flip'])]
        else:
            cells += ['0', '0', '', '', '', '']
        lines.append(('| ' + ' | '.join(cells) + ' |') if markdown else '\t'.join(cells))
    used = sum(1 for r in rows if r.get('trace'))
    lines.append('')
    lines.append(f'{len(rows)} descriptors, {len({b"".join(c for _, _, c in r["mpgs"]) for r in rows})} distinct '
                 f'programs; {used} executed in the trace; {len(unmatched)} trace images match no descriptor'
                 + (f': {", ".join(unmatched)}' if unmatched else ''))
    return '\n'.join(lines)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('elf')
    ap.add_argument('--symbols', default=ROOT / 'config/symbol_addrs.txt')
    ap.add_argument('--trace', help='CVS2_VU1_TRACE directory')
    ap.add_argument('--markdown', action='store_true')
    args = ap.parse_args(argv)
    symbols, funcs = read_symbols(args.symbols)
    rows = descriptors(args.elf, symbols, funcs)
    unmatched = match_images(rows, args.trace, read_trace(args.trace)) if args.trace else []
    print(render(rows, funcs, unmatched, args.markdown))


if __name__ == '__main__':
    main()
