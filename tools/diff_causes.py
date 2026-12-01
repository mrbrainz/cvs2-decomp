#!/usr/bin/env python3
"""Diff-cause report: why do the remaining game near misses differ? (CPU only, no model tokens.)

For every game function still INCLUDE_ASM (library TUs per config/library_tus.txt excluded) that has a retained
best draft in try/matching/matching.db, re-score the draft in TU context with tools/tucmp.py -v (the same
splice and normalisation integration uses) and classify the instruction diff:

  regalloc       same instructions in the same order, only register names differ
  reorder        same instructions (registers masked), different order (scheduling / statement order)
  offsets        same instructions, only immediates/offsets differ (struct field offsets, constants)
  stack-layout   frame size or only stack-slot offsets differ (locals, spills, saved registers)
  moves          only extra/missing register moves (temporaries, copy propagation)
  type-width     extension or load/store width changes (s8/u8/s16/u16 types, casts, field types)
  fpu            floating-point instruction counts differ (or only FPU lines reorder)
  calls          call count differs (arguments, missing/extra calls)
  control-flow   branch count differs (if/else shape, loops, switch, early returns)
  memory-access  load/store count differs (struct access shape, re-reads)
  other          none of the above
  structural     >40 diff lines and 3+ of the count-based causes at once: needs a rewrite, not a tweak
  compile        the draft no longer compiles in TU context (compile-error kind recorded)

Tags come from what changed (instruction-count deltas), not from context lines; each target gets one primary
cause (structural first, then the order above) plus every matching tag.
Results are cached per (target, draft sha, TU source sha) so a rerun only re-scores what changed.

  diff_causes.py run [--jobs N] [--limit N] [--max-diff N]   re-score and classify (background-friendly)
  diff_causes.py report [--json]                             summary from the cache
Output: try/reports/diff_causes/{cache.json,report.md}
"""
import argparse
import collections
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import re
import sqlite3
import subprocess
import sys
import threading

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from mwcc_seeded import cache_epoch  # noqa: E402  (R199)
OUT = ROOT / 'try/reports/diff_causes'
INCLUDE = re.compile(r'INCLUDE_ASM\("[^"\n]+",\s*(\w+)\);')
REG = re.compile(r'\b(zero|at|v[01]|a[0-3]|t[0-9]|s[0-8]|k[01]|gp|sp|fp|ra|f[0-9]{1,2})\b')
FPU_OP = re.compile(r'^(lwc1|swc1|mtc1|mfc1|ctc1|cfc1|bc1[ft]l?|c\.\w+\.s|\w+\.s|cvt\.\w+|madd\.s|msub\.s)$')
BRANCH_OP = re.compile(r'^(b|beq|bne|beqz|bnez|blez|bgtz|bltz|bgez|beql|bnel|beqzl|bnezl|blezl|bgtzl|bltzl|bgezl|j)$')
EXT_OP = re.compile(r'^(lb|lbu|lh|lhu|sb|sh|seb|seh)$')
LOADSTORE = re.compile(r'^(lw|sw|ld|sd|lq|sq|lwu)$')
MOVE_OP = re.compile(r'^(addu|daddu|or|move)$')
ORDER = ('regalloc', 'reorder', 'offsets', 'stack-layout', 'moves', 'type-width', 'fpu', 'calls', 'control-flow',
         'memory-access', 'other')


def game_targets(root=ROOT):
    from library import is_library_tu
    out = []
    for src in sorted((root / 'src').glob('*.c')):
        if is_library_tu(src.stem):
            continue
        out += [src.stem + '/' + fn for fn in INCLUDE.findall(src.read_text(errors='replace'))]
    return out


def parse_diff(text):
    """(target-only lines, draft-only lines) from tucmp -v's unified diff (--- target / +++ tu)."""
    minus, plus = [], []
    for line in text.splitlines():
        if line.startswith(('---', '+++', '@@')):
            continue
        if line.startswith('-'):
            minus.append(line[1:].strip())
        elif line.startswith('+'):
            plus.append(line[1:].strip())
    return minus, plus


def op(line):
    return line.split(None, 1)[0] if line.strip() else ''


def mask(line):
    return REG.sub('R', line)


def is_ext(line):
    o = op(line)
    if EXT_OP.match(o):
        return True
    args = line[len(o):]
    if o in ('sll', 'sra', 'srl', 'dsll32', 'dsra32', 'dsrl32') and re.search(r',(16|24|0x10|0x18)$', args.strip()):
        return True
    return o == 'andi' and re.search(r',(0xff|0xffff|255|65535)$', args.strip()) is not None


def touches_stack(line):
    return re.search(r'\bsp\b', line) is not None


NUM = re.compile(r'-?\b(0x[0-9a-fA-F]+|\d+)\b')
STRUCTURAL_LINES = 40  # beyond this, with several delta causes, the draft needs a rewrite rather than a tweak


def frame(lines):
    return sorted(x for x in lines if re.match(r'(d?addiu) sp,sp,', x))


def classify(minus, plus):
    """(primary cause, sorted tags) for one target's diff lines; tags come from what changed, not context."""
    if not minus and not plus:
        return 'match', []
    tags = set()
    ops_m, ops_p = collections.Counter(map(op, minus)), collections.Counter(map(op, plus))
    delta = (ops_m - ops_p) + (ops_p - ops_m)
    mm, mp = list(map(mask, minus)), list(map(mask, plus))
    if not delta:
        if mm == mp:
            tags.add('regalloc')
        elif collections.Counter(mm) == collections.Counter(mp):
            tags.add('reorder')
        elif [NUM.sub('N', x) for x in mm] == [NUM.sub('N', x) for x in mp]:
            tags.add('stack-layout' if all(touches_stack(x) for x in minus + plus) else 'offsets')
    if frame(minus) != frame(plus):
        tags.add('stack-layout')
    if any(EXT_OP.match(o) for o in delta) or any(is_ext(x) for x in minus + plus if op(x) in delta):
        tags.add('type-width')
    if any(BRANCH_OP.match(o) for o in delta):
        tags.add('control-flow')
    if 'jal' in delta or 'jalr' in delta:
        tags.add('calls')
    if any(FPU_OP.match(o) for o in delta) or (not delta and any(FPU_OP.match(op(x)) for x in minus + plus)):
        tags.add('fpu')
    if delta and all(MOVE_OP.match(o) for o in delta):
        tags.add('moves')
    if any(LOADSTORE.match(o) for o in delta):
        tags.add('memory-access')
    if not tags:
        tags.add('other')
    if max(len(minus), len(plus)) > STRUCTURAL_LINES and len(tags & {'type-width', 'control-flow', 'calls', 'fpu',
                                                                     'memory-access', 'stack-layout'}) >= 3:
        return 'structural', sorted(tags)
    primary = next(t for t in ORDER if t in tags)
    return primary, sorted(tags)


COMPILE_KINDS = (('undefined identifier', 'undefined-identifier'), ('redeclared', 'redeclared'),
                 ('does not match', 'call-signature'), ('illegal implicit conversion', 'implicit-conversion'), ('type mismatch', 'type-mismatch'),
                 ('not a struct/union', 'struct-member'), ('undefined', 'undefined'), ('syntax error', 'syntax'),
                 ('timeout', 'timeout'), ('draft has no definition', 'no-definition'))


def compile_kind(text):
    low = text.lower()
    return next((k for p, k in COMPILE_KINDS if p in low), 'other')


def sha(text):
    return hashlib.sha256(text.encode('utf-8', 'replace')).hexdigest()[:16]


def drafts(db):
    con = sqlite3.connect(f'file:{db}?mode=ro', uri=True)
    try:
        return {t: (d, txt) for t, d, txt in con.execute(
            'SELECT target, best_diff, best_draft_text FROM targets WHERE best_draft_text IS NOT NULL')}
    finally:
        con.close()


def score(target, text, workdir):
    tu, fn = target.split('/')
    path = workdir / 'drafts' / (tu + '.' + fn + '.c')
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text)
    env = dict(os.environ, TUN='100000', MATCH_SCRATCH=str(workdir / 'tmp'))
    (workdir / 'tmp').mkdir(parents=True, exist_ok=True)
    try:
        r = subprocess.run([sys.executable, 'tools/tucmp.py', tu, fn, str(path), '-v'], cwd=ROOT, env=env,
                           capture_output=True, text=True, stdin=subprocess.DEVNULL, timeout=420)
        out = r.stdout + r.stderr
    except subprocess.TimeoutExpired:
        out = 'compile timeout\ncompile'
    head = re.search(re.escape(target) + r': (MATCH|(\d+) diff lines)', out)
    if head:
        minus, plus = parse_diff(out[head.end():])
        n = 0 if head.group(1) == 'MATCH' else int(head.group(2))
        primary, tags = classify(minus, plus)
        lui = 'LUI MISMATCH' in out
        return dict(diff=n, primary=primary, tags=tags + (['lui'] if lui else []),
                    minus=minus, plus=plus, n_minus=len(minus), n_plus=len(plus))
    return dict(diff=None, primary='compile', tags=[compile_kind(out)], error=out[-600:])


def stale_compile(rec, a):
    """--rescore-compile: a cached compile failure is re-scored even with an unchanged draft and TU (the key does
    not cover the splice code in tools/automatch.py; R203 changed it)."""
    return bool(getattr(a, 'rescore_compile', False) and rec and rec.get('primary') == 'compile')


def run(a):
    OUT.mkdir(parents=True, exist_ok=True)
    cache_path = OUT / 'cache.json'
    cache = json.loads(cache_path.read_text()) if cache_path.is_file() else {}
    have = drafts(ROOT / 'try/matching/matching.db')
    todo, srcsha = [], {}
    for t in game_targets():
        tu = t.split('/')[0]
        if tu not in srcsha:
            srcsha[tu] = sha((ROOT / 'src' / (tu + '.c')).read_text(errors='replace'))
        if t not in have:
            cache[t] = dict(primary='no-draft', tags=[], key=None)
            continue
        best, text = have[t]
        if a.max_diff is not None and (best is None or best > a.max_diff):
            continue
        key = sha(text) + ':' + srcsha[tu] + cache_epoch(tu)  # R199: seeded TUs invalidate pre-D27 scores
        if cache.get(t, {}).get('key') == key and not stale_compile(cache.get(t), a):
            continue
        todo.append((t, text, key, best))
    todo = todo[:a.limit] if a.limit else todo
    lock = threading.Lock()
    done = [0]

    def one(item):
        t, text, key, best = item
        rec = score(t, text, OUT)
        rec.update(key=key, stored_diff=best)
        if 'Refusing to start MWCC' in rec.get('error', ''):
            rec['key'] = None  # mwcc_guard refused (stuck wibo): not a draft failure, re-score next run
        with lock:
            cache[t] = rec
            done[0] += 1
            if done[0] % 25 == 0 or done[0] == len(todo):
                cache_path.write_text(json.dumps(cache, indent=1, sort_keys=True))
                print(f'{done[0]}/{len(todo)} scored', flush=True)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(one, todo))
    cache_path.write_text(json.dumps(cache, indent=1, sort_keys=True))
    write_report(cache)


def band(d):
    if d is None:
        return 'compile/none'
    return '0' if d == 0 else '1-5' if d <= 5 else '6-20' if d <= 20 else '21-60' if d <= 60 else '>60'


def summarize(cache, targets=None):
    targets = set(targets or game_targets())
    rows = {}
    for t, r in cache.items():
        if t not in targets:
            continue
        if 'minus' in r:  # re-classify from the stored diff so rule changes need no re-score
            primary, tags = classify(r['minus'], r['plus'])
            r = dict(r, primary=primary, tags=tags + (['lui'] if 'lui' in r.get('tags', []) else []))
        rows[t] = r
    by_primary = collections.Counter(r['primary'] for r in rows.values())
    by_tag = collections.Counter(tag for r in rows.values() if r['primary'] not in ('compile', 'no-draft')
                                 for tag in r['tags'])
    by_band = collections.defaultdict(collections.Counter)
    for r in rows.values():
        by_band[band(r.get('diff'))][r['primary']] += 1
    compile_kinds = collections.Counter(r['tags'][0] for r in rows.values() if r['primary'] == 'compile' and r['tags'])
    by_tu = collections.defaultdict(collections.Counter)
    for t, r in rows.items():
        by_tu[t.split('/')[0]][r['primary']] += 1
    stale = sum(1 for r in rows.values() if r.get('diff') is not None and r.get('stored_diff') is not None
                and r['diff'] != r['stored_diff'])
    return dict(targets=len(targets), classified=len(rows), primary=dict(by_primary), tags=dict(by_tag),
                bands={b: dict(c) for b, c in by_band.items()}, compile_kinds=dict(compile_kinds),
                tus={tu: dict(c) for tu, c in sorted(by_tu.items(), key=lambda kv: -sum(kv[1].values()))[:25]},
                rescored_differs_from_stored=stale)


def write_report(cache):
    s = summarize(cache)
    lines = ['# Diff-cause report (CPU only)', '',
             f"Game targets still asm: {s['targets']}; classified: {s['classified']}; re-score differs from "
             f"stored best diff: {s['rescored_differs_from_stored']}.", '', '## Primary cause', '',
             '| Cause | Targets |', '|---|---|']
    lines += [f'| {k} | {v} |' for k, v in sorted(s['primary'].items(), key=lambda kv: -kv[1])]
    lines += ['', '## Tags (a target can carry several)', '', '| Tag | Targets |', '|---|---|']
    lines += [f'| {k} | {v} |' for k, v in sorted(s['tags'].items(), key=lambda kv: -kv[1])]
    lines += ['', '## Compile failures by kind', '', '| Kind | Targets |', '|---|---|']
    lines += [f'| {k} | {v} |' for k, v in sorted(s['compile_kinds'].items(), key=lambda kv: -kv[1])]
    lines += ['', '## Primary cause by re-scored diff band', '']
    causes = [c for c in list(ORDER) + ['structural', 'compile', 'no-draft', 'match'] if any(c in b for b in s['bands'].values())]
    lines += ['| Band | ' + ' | '.join(causes) + ' |', '|---|' + '---|' * len(causes)]
    for b in ('0', '1-5', '6-20', '21-60', '>60', 'compile/none'):
        if b in s['bands']:
            lines.append(f'| {b} | ' + ' | '.join(str(s['bands'][b].get(c, 0)) for c in causes) + ' |')
    lines += ['', '## Top TUs', '', '| TU | Remaining | Causes |', '|---|---|---|']
    for tu, c in s['tus'].items():
        lines.append(f'| {tu} | {sum(c.values())} | ' + ', '.join(f'{k} {v}' for k, v in sorted(c.items(), key=lambda kv: -kv[1])) + ' |')
    (OUT / 'report.md').write_text('\n'.join(lines) + '\n')
    (OUT / 'summary.json').write_text(json.dumps(s, indent=1))
    return s


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    r = sub.add_parser('run')
    r.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 2) // 2))
    r.add_argument('--limit', type=int)
    r.add_argument('--max-diff', type=int, help='only drafts whose stored best diff is at most this')
    r.add_argument('--rescore-compile', action='store_true',
                   help='also re-score cached compile failures (after a splice change in tools/automatch.py)')
    p = sub.add_parser('report')
    p.add_argument('--json', action='store_true')
    a = ap.parse_args(argv)
    os.chdir(ROOT)
    if a.cmd == 'run':
        run(a)
        print((OUT / 'report.md').read_text())
    else:
        cache = json.loads((OUT / 'cache.json').read_text())
        s = write_report(cache)
        print(json.dumps(s, indent=1) if a.json else (OUT / 'report.md').read_text())


if __name__ == '__main__':
    main()
