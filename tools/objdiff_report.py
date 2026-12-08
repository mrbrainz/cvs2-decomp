#!/usr/bin/env python3
"""D52: write the project's progress as an objdiff report (report.proto version 2, the JSON objdiff-cli writes).

  objdiff_report.py [-o build/report.json]     needs a finished `ninja` build (reads build/SLUS_202.46.elf)

Functions, TUs, game/library and asm/matched come from match_progress.function_map, so the counts are the ones
match_progress.py prints; the tool stops if they differ. It writes names, addresses and sizes, never code bytes.
- Categories: `game` and `library` (config/library_tus.txt through tools/library.py). objdiff categories are per unit, so
  a TU holding both gets a second unit, NAME.library. TUs match_progress counts in neither (crt0) have no category.
- matched = compiled from C in the byte-identical build: 100, or 0 for INCLUDE_ASM. Functions matched only in
  tools/libmatch stay asm in the build, so they are not matched here.
- complete = no INCLUDE_ASM left in the unit. Data is not measured (total_data is absent).
`objdiff-cli report generate` gives close but different numbers: it skips 3 size-0 functions and scores 45 INCLUDE_ASM
functions as matched (docs/matching/mwcc-upstream-issues.md, issue 1)."""
import argparse
import json
from pathlib import Path
import struct
import sys

import match_progress

ROOT = Path(__file__).resolve().parents[1]
OUT = 'build/report.json'  # gitignored
VERSION = 2
CATEGORIES = (('game', 'Game code'), ('library', 'Library / SDK'))


def function_sizes(path):
    """{address: st_size} of the STT_FUNC symbols in an ELF32 little-endian symtab."""
    d = path.read_bytes()
    shoff, = struct.unpack_from('<I', d, 0x20)
    size, count = struct.unpack_from('<HH', d, 0x2e)
    out = {}
    for i in range(count):
        sh = struct.unpack_from('<IIIIIIIIII', d, shoff + i * size)
        if sh[1] == 2:  # SHT_SYMTAB
            for j in range(sh[5] // 16):
                _, address, length, info, _, _ = struct.unpack_from('<IIIBBH', d, sh[4] + j * 16)
                if info & 15 == 2:
                    out[address] = max(length, out.get(address, 0))
    return out


def measures(functions, units):
    """objdiff Measures. functions: [(size, matched)], units: [complete]. uint64 fields are strings (protobuf JSON)."""
    code, done = sum(s for s, _ in functions), sum(s for s, ok in functions if ok)
    matched = sum(ok for _, ok in functions)
    percent = 100.0 * done / code if code else 100.0
    return dict(fuzzy_match_percent=percent, total_code=str(code), matched_code=str(done), matched_code_percent=percent,
                matched_data_percent=100.0, total_functions=len(functions), matched_functions=matched,
                matched_functions_percent=100.0 * matched / len(functions) if functions else 100.0,
                total_units=len(units), complete_units=sum(units))


def with_complete(m, functions):
    """Add complete_code: functions = [(size, unit complete)]."""
    total, done = int(m['total_code']), sum(s for s, ok in functions if ok)
    return dict(m, complete_code=str(done), complete_code_percent=100.0 * done / total if total else 100.0,
                complete_data_percent=100.0)


def build(functions, sizes, uncounted=()):
    """Report dict from match_progress.function_map functions."""
    groups, libraries = {}, {}
    for f in functions:
        if f['tu'] is None or f['name'] is None or f['state'] == 'unknown':
            raise ValueError('function at %#x has no TU, name or state' % f['address'])
        groups.setdefault((f['tu'], f['library']), []).append(f)
        libraries.setdefault(f['tu'], set()).add(f['library'])
    units, rows = [], []
    for (tu, library), members in groups.items():
        category = None if tu in uncounted else CATEGORIES[library][0]
        items = [(sizes.get(f['address'], 0), f['state'] != 'asm') for f in members]
        complete = all(ok for _, ok in items)
        start = members[0]['address']
        units.append(dict(
            name=tu + '.library' if library and len(libraries[tu]) > 1 else tu,
            measures=with_complete(measures(items, [complete]), [(s, complete) for s, _ in items]),
            functions=[dict(name=f['name'], size=str(size), fuzzy_match_percent=100.0 if ok else 0.0,
                            metadata=dict(virtual_address=str(f['address'])), address=str(f['address'] - start))
                       for f, (size, ok) in zip(members, items)],
            metadata=dict(complete=complete, source_path='src/%s.c' % tu,
                          progress_categories=[category] if category else [])))
        rows.append((category, complete, items))

    def total(chosen):
        items = [i for _, _, unit in chosen for i in unit]
        return with_complete(measures(items, [c for _, c, _ in chosen]), [(s, c) for _, c, unit in chosen for s, _ in unit])
    return dict(measures=total(rows), units=units, version=VERSION,
                categories=[dict(id=i, name=name, measures=total([r for r in rows if r[0] == i])) for i, name in CATEGORIES])


def check_totals(report, inventory):
    """Stop unless the whole, game and library counts equal match_progress.inventory."""
    got = dict(whole=report['measures'], **{c['id']: c['measures'] for c in report['categories']})
    for scope, want in (('whole', inventory), ('game', inventory['game']), ('library', inventory['library'])):
        have = got[scope]['total_functions'], got[scope]['matched_functions']
        if have != (want['functions'], want['matched']):
            raise ValueError('%s: report has %d functions, %d matched; match_progress has %s, %s'
                             % (scope, *have, want['functions'], want['matched']))


def generate(root=ROOT):
    elf = root / match_progress.ELF
    if not elf.is_file():
        raise ValueError('no %s: run ninja first' % match_progress.ELF)
    mapped = match_progress.function_map([], root)
    if mapped['error']:
        raise ValueError(mapped['error'])
    inventory = match_progress.inventory(root)
    report = build(mapped['functions'], function_sizes(elf), inventory['uncounted_tus'])
    check_totals(report, inventory)
    return report


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('-o', '--output', type=Path, default=ROOT / OUT, help='default %s' % OUT)
    a = ap.parse_args(argv)
    try:
        report = generate()
    except ValueError as e:
        print('objdiff_report: %s' % e, file=sys.stderr)
        return 1
    a.output.parent.mkdir(parents=True, exist_ok=True)
    a.output.write_text(json.dumps(report, separators=(',', ':')) + '\n')
    for name, m in [('whole', report['measures'])] + [(c['id'], c['measures']) for c in report['categories']]:
        print('%-8s %6d of %6d functions, %.2f%% of code bytes, %d of %d units complete'
              % (name, m['matched_functions'], m['total_functions'], m['matched_code_percent'],
                 m['complete_units'], m['total_units']))
    print(a.output)
    return 0


if __name__ == '__main__':
    sys.exit(main())
