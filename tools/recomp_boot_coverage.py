#!/usr/bin/env python3
"""P65: classify the guest bodies a recomp boot executes before a cut function.

Input is a CVS2_BOOT_COVERAGE log from the coverage probe (`make -C port/recomp OPT=1 COVERAGE=1 all`,
port/tools/boot_coverage.h): one "<flip> <generated name>" line per body, the first time it runs. Generated
names end in _0x<address>. Each address is mapped through tools/match_progress.function_map (ELF symbols,
splat TU ranges, INCLUDE_ASM lines, candidates.LIB) to:

  game-matched   game TU, C in src/ (a native body exists)
  game-asm       game TU, still INCLUDE_ASM (needs a native fallback)
  library        library/SDK TU per candidates.LIB (shim, HLE or runtime territory)
  unmapped       no ELF symbol/TU at that address
  hle-override   a host HLE override (port/tools/override_log.h; log name "override:<handler>")

  python3 tools/recomp_boot_coverage.py LOG [--until demo_wait00] [--json]
  python3 tools/recomp_boot_coverage.py LOG --from-flip 1773 [--to-flip 2600] [--json]

P68 phase inventory: run the probe with CVS2_BOOT_COVERAGE_FROM=<flip> (the hook re-arms every first-hit flag at
that flip, port/tools/boot_coverage.h), then --from-flip <same flip> lists every body that ran in [from, to).
"""
import argparse
import json
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

NAME = re.compile(r'^(\d+) (\S+?)_0x([0-9a-fA-F]+)$')


def parse(lines):
    """[(flip, name, address)] in log order; malformed lines raise ValueError with the line number."""
    rows = []
    for number, line in enumerate(lines, 1):
        line = line.strip()
        if not line:
            continue
        m = NAME.match(line)
        if not m:
            raise ValueError(f'line {number}: not "<flip> <name>_0x<addr>": {line!r}')
        rows.append((int(m[1]), m[2], int(m[3], 16)))
    return rows


def cut(rows, until):
    """Rows before the first hit of `until` (the cut body itself excluded); the cut row or None."""
    for i, row in enumerate(rows):
        if row[1] == until:
            return rows[:i], row
    return rows, None


def window(rows, start, end=None):
    """Rows with start <= flip < end (end None: no upper bound)."""
    return [r for r in rows if r[0] >= start and (end is None or r[0] < end)]


def classify(rows, functions):
    """functions: match_progress.function_map()['functions']; returns {category: [row dicts]}."""
    by_address = {f['address']: f for f in functions}
    out = {'game-matched': [], 'game-asm': [], 'library': [], 'hle-override': [], 'unmapped': []}
    for flip, name, address in rows:
        f = by_address.get(address)
        if name.startswith('override:'):
            out['hle-override'].append(dict(flip=flip, name=name[len('override:'):], address=f'0x{address:06X}',
                                             tu=f.get('tu') if f else None, replaces=f.get('name') if f else None))
            continue
        if not f or not f.get('tu') or f.get('state') == 'unknown':
            category = 'unmapped'
        elif f['library']:
            category = 'library'
        else:
            category = 'game-asm' if f['state'] in ('asm', 'queued', 'active') else 'game-matched'
        out[category].append(dict(flip=flip, name=name, address=f'0x{address:06X}',
                                  tu=f.get('tu') if f else None))
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('log', type=pathlib.Path)
    ap.add_argument('--until', default='demo_wait00', help='stop before the first hit of this body (default: title entry)')
    ap.add_argument('--from-flip', type=int, help='P68: bodies logged at flips >= N (log recorded with '
                    'CVS2_BOOT_COVERAGE_FROM=N); replaces --until')
    ap.add_argument('--to-flip', type=int, help='with --from-flip: only flips < N')
    ap.add_argument('--json', action='store_true', help='full classified lists as JSON')
    args = ap.parse_args(argv)
    if args.to_flip is not None and args.from_flip is None:
        ap.error('--to-flip needs --from-flip')
    rows = parse(args.log.read_text().splitlines())
    if args.from_flip is not None:
        before = window(rows, args.from_flip, args.to_flip)
        if not before:
            print(f'recomp_boot_coverage: no bodies logged from flip {args.from_flip} in {args.log}', file=sys.stderr)
            return 2
        span = f'flips {args.from_flip}..{"end" if args.to_flip is None else args.to_flip - 1}'
        stop = None
    else:
        before, stop = cut(rows, args.until)
        if stop is None:
            print(f'recomp_boot_coverage: {args.until} never ran in {args.log}', file=sys.stderr)
            return 2
        span = f'before {args.until} (first hit at flip {stop[0]})'
    import match_progress
    fmap = match_progress.function_map([])
    if fmap['error']:
        print(f'recomp_boot_coverage: {fmap["error"]}', file=sys.stderr)
        return 2
    result = classify(before, fmap['functions'])
    if args.json:
        head = (dict(from_flip=args.from_flip, to_flip=args.to_flip) if stop is None
                else dict(until=args.until, until_flip=stop[0]))
        json.dump(dict(head, bodies=len(before), **result), sys.stdout, indent=1)
        print()
        return 0
    print(f'{len(before)} bodies ran {span}:')
    for category, items in result.items():
        tus = len({i['tu'] for i in items if i['tu']})
        print(f'  {category:13} {len(items):5}  ({tus} TUs)')
    print('hle-override (host shims), first-hit order:')
    for i in result['hle-override']:
        print(f'  flip {i["flip"]:4}  {i["address"]}  {i["name"]} (replaces {i["replaces"]})')
    print('game-asm (native fallback set), first-hit order:')
    for i in result['game-asm']:
        print(f'  flip {i["flip"]:4}  {i["address"]}  {i["tu"]}/{i["name"]}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
