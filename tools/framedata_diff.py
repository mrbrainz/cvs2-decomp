#!/usr/bin/env python3
"""Compare two framedata.py JSON exports (promoted from try/fd_diff.py).

Reports changed move keys and timing summaries; reads exports without game assets.
"""
import argparse
import json

TIMINGS = ('startup', 'active', 'recovery', 'total', 'adv_hit', 'adv_block',
           'adv_counter', 'hits', 'adv_block_last')


def index(data):
    return {(c['id'], m['kind'], m['no']): m
            for c in data['characters'] for m in c['moves']}


def compare(before, after):
    """Return counts and added/removed/changed moves, including non-timing fields."""
    a, b = index(before), index(after)
    changes = []
    for key in sorted(a.keys() | b.keys(), key=str):
        x, y = a.get(key), b.get(key)
        if x != y:
            fields = sorted(k for k in (x or {}).keys() | (y or {}).keys()
                            if (x or {}).get(k) != (y or {}).get(k))
            changes.append((key, x, y, fields))
    return len(a), len(b), changes


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('before'); ap.add_argument('after')
    args = ap.parse_args()
    with open(args.before) as f:
        before = json.load(f)
    with open(args.after) as f:
        after = json.load(f)
    n, m, changes = compare(before, after)
    print(n, '->', m)
    def timings(move):
        return move and '/'.join(str(move.get(k)) for k in TIMINGS)
    for key, x, y, fields in changes:
        print(key, timings(x), '->', timings(y), fields)


if __name__ == '__main__':
    main()
