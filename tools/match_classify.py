#!/usr/bin/env python3
"""Classify every remaining INCLUDE_ASM function from existing evidence (roadmap R02).

Sources: src/*.c (what is still asm), try/am/results.txt (latest automatch result per
function), try/matching/queue.json (shared queue status) and asm/nonmatchings (size).
Reasons are coarse: the register stores only a status and instruction diff count, so
finer causes (regalloc vs ordering vs types) are not derivable here and stay UNVERIFIED.

  match_classify.py            # summary counts per class
  match_classify.py --json F   # write {target: {class, reason, size, result}} to F
  match_classify.py --rank N   # top N by expected value per token, TU-grouped (R03)
"""
import argparse
from collections import Counter
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
from matching import unmatchable  # noqa: E402

INCLUDE = re.compile(r'INCLUDE_ASM\("[^"\n]+",\s*(\w+)\);')
SMALL, MEDIUM = 5, 30  # diff thresholds (instructions)


def remaining():
    for src in sorted((ROOT / 'src').glob('*.c')):
        for fn in INCLUDE.findall(src.read_text(errors='replace')):
            yield f'{src.stem}/{fn}'


def latest_automatch(path):
    """{tu/fn: status} keeping the last line per function (later runs supersede)."""
    out = {}
    if path.is_file():
        for line in path.read_text().splitlines():
            parts = line.split()
            if len(parts) >= 3:
                out[f'{parts[1]}/{parts[0]}'] = parts[2]
    return out


def asm_size(target):
    p = ROOT / 'asm/nonmatchings' / (target + '.s')
    if not p.is_file():
        return None
    return sum(1 for l in p.read_text(errors='replace').splitlines() if re.match(r'\s*/\* [0-9A-F]+ ', l))


def classify(target, am, queue):
    """(class, reason) for one remaining function."""
    why = unmatchable(target)
    if why:
        return 'excluded', why
    task = queue.get(target, {})
    if task.get('status') in ('submitted', 'integrating'):
        return 'queue_pending', f"queue {task['status']}: {task.get('result')}"
    r = am.get(target)
    if r is None:
        return 'untried', 'no automatch result'
    if r == 'MATCH':
        return 'match_unapplied', 'automatch MATCH but still INCLUDE_ASM (stale draft or apply conflict; UNVERIFIED)'
    if r.startswith('diff='):
        n = int(r.split('=')[1])
        cls = 'diff_small' if n <= SMALL else 'diff_medium' if n <= MEDIUM else 'diff_large'
        return cls, r
    if r == 'compile':
        return 'compile_error', 'draft does not compile'
    if r == 'm2c':
        return 'm2c_fail', 'm2c produced no draft'
    return 'other', r


# Expected match chance per class (judgement, UNVERIFIED until R15 learns it from attempts.jsonl).
WEIGHT = {'diff_small': 1.0, 'diff_medium': 0.5, 'untried': 0.4, 'compile_error': 0.3,
          'diff_large': 0.2, 'm2c_fail': 0.1, 'other': 0.1}


def classify_all():
    am = latest_automatch(ROOT / 'try/am/results.txt')
    qpath = ROOT / 'try/matching/queue.json'
    queue = json.loads(qpath.read_text())['tasks'] if qpath.is_file() else {}
    rows = {}
    for t in remaining():
        cls, reason = classify(t, am, queue)
        rows[t] = {'class': cls, 'reason': reason, 'size': asm_size(t), 'result': am.get(t)}
    return rows


def rank(rows, exclude=(), limit=30):
    """Top targets by expected value per token, then grouped by TU so families run together.

    value = class weight / (size + 20) * (1 + fraction of the TU already matched)
            * (1 + other unmatched exact twins) * (3 if a matched exact twin exists).
    One target per exact-twin group (R25, tools/match_twins.py): its match unlocks the rest.
    Twin weights are judgement (UNVERIFIED) until R15.
    """
    from match_twins import scan, unmatched
    todo, group, members = unmatched(), {}, Counter()
    for t, _, exact, _ in scan():
        group[t] = exact
        members[exact, t in todo] += 1
    left = Counter(t.split('/')[0] for t in rows)
    total = {tu: len(list((ROOT / 'asm/nonmatchings' / tu).glob('*.s'))) or left[tu] for tu in left}
    def value(t):
        r = rows[t]
        done = 1 - left[t.split('/')[0]] / max(total[t.split('/')[0]], 1)
        g = group.get(t)
        twins = (members[g, True] - 1, members[g, False]) if g else (0, 0)
        return (WEIGHT.get(r['class'], 0) / ((r['size'] or 100) + 20) * (1 + done)
                * (1 + twins[0]) * (3 if twins[1] else 1))
    pool = [t for t in rows if t not in exclude and WEIGHT.get(rows[t]['class'], 0) > 0]
    top, seen = [], set()
    for t in sorted(pool, key=value, reverse=True):
        g = group.get(t)
        if g in seen:
            continue
        if g:
            seen.add(g)
        top.append(t)
        if len(top) == limit:
            break
    best = {}
    for t in top:
        best.setdefault(t.split('/')[0], value(t))
    return sorted(top, key=lambda t: (-best[t.split('/')[0]], -value(t)))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--json', help='write per-target classification here')
    ap.add_argument('--rank', type=int, metavar='N', help='print the top N targets by value per token')
    a = ap.parse_args()
    rows = classify_all()
    counts = Counter(r['class'] for r in rows.values())
    for cls, n in counts.most_common():
        sizes = [r['size'] for r in rows.values() if r['class'] == cls and r['size']]
        med = sorted(sizes)[len(sizes) // 2] if sizes else '-'
        print(f'{cls:16} {n:5}  median insns {med}')
    print(f'{"total":16} {len(rows):5}')
    if a.rank:
        for t in rank(rows, limit=a.rank):
            print(t, rows[t]['class'], rows[t]['size'])
    if a.json:
        Path(a.json).write_text(json.dumps(rows, indent=1, sort_keys=True))


if __name__ == '__main__':
    main()
