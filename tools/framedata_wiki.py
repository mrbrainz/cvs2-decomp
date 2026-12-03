#!/usr/bin/env python3
"""Compare a framedata.py JSON export with the stored SuperCombo wiki normals (D70).

tools/framedata_wiki.tsv holds the wiki's ground normals for Ryu, Terry, Sagat, Guile, Sakura and Cammy (read
2026-12-03), so later checks need no re-read. Each row is matched to the export move with the same label
(5X = "far X", clX = "close X", 2X = "crouch X"). Startup is compared in the wiki's convention
(startup_community). Advantage matches when the wiki equals the first box (adv_hit/adv_block) or, for a
multi-hit move, the last hit (adv_*_last). Knockdown rows (-DWN/KND) compare block only. A wiki total
that is not its own startup + active + recovery is not compared.
Reads the export only (no game assets): python3 tools/framedata.py export --json OUT first.
"""
import argparse
import json
import os
import re
from collections import Counter

WIKI = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'framedata_wiki.tsv')
COLS = ('char', 'move', 'version', 'damage', 'startup', 'active', 'recovery', 'total', 'adv_hit', 'adv_block')
LABEL = {'5': 'far', 'cl': 'close', '2': 'crouch'}


def load_wiki(path=WIKI):
    rows = []
    with open(path) as f:
        for line in f:
            if line.startswith('#') or not line.strip():
                continue
            rows.append(dict(zip(COLS, line.rstrip('\n').split('\t'))))
    return rows


def num(s):
    """Wiki cell -> int, or None when it is not a plain number (-, KND, -DWN, 9,4 ...)."""
    try:
        return int(s)
    except ValueError:
        return None


def wiki_sum(r):
    """startup + active + recovery as the wiki writes them (active "9,4" / "5(28)5" summed), or None."""
    parts = [num(r['startup']), num(r['recovery'])]
    act = re.findall(r'\d+', r['active'])
    if None in parts or not act or re.search(r'[^\d,()\s]', r['active']):
        return None
    return sum(parts) + sum(map(int, act))


def export_label(move):
    pre = move[:-2]
    return LABEL[pre] + ' ' + move[-2:]


def find(export, char, label):
    for c in export['characters']:
        if c['name'].lower() == char.lower():
            for m in c['moves']:
                if m['kind'] == 3 and m['no'] < 18 and m['label'] == label:
                    return m
    return None


def adv_ok(wiki, m, key):
    w = num(wiki)
    if w is None:
        return None
    vals = [m.get(key)]
    if (m.get('hits') or 1) > 1:
        vals.append(m.get(key + '_last'))
    return w in vals


def compare(export, rows):
    """Per row: (row, move or None, {field: True/False/None}); None = not comparable."""
    out = []
    for r in rows:
        m = find(export, r['char'], export_label(r['move']))
        res = {}
        if m:
            for key, ours in (('startup', m['startup_community']), ('active', m['active']),
                              ('recovery', m['recovery']), ('total', m['total'])):
                w = num(r[key])
                if key == 'total' and w is not None and w != wiki_sum(r):
                    w = None                          # the wiki row's total is not its own sum: not compared
                res[key] = None if w is None else w == ours
            res['adv_hit'] = adv_ok(r['adv_hit'], m, 'adv_hit')
            res['adv_block'] = adv_ok(r['adv_block'], m, 'adv_block')
        out.append((r, m, res))
    return out


def fmt(m, key):
    v = m.get(key)
    last = m.get(key + '_last')
    return f'{v}' if (m.get('hits') or 1) == 1 or last == v else f'{v}/{last}'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('export', help='framedata.py export --json output')
    ap.add_argument('--all', action='store_true', help='print matching rows too')
    args = ap.parse_args()
    with open(args.export) as f:
        export = json.load(f)
    counts = Counter()
    for r, m, res in compare(export, load_wiki()):
        ch = r['char']
        if not m:
            print(f"{ch} {r['move']}: no export move '{export_label(r['move'])}'")
            continue
        adv = [res['adv_hit'], res['adv_block']]
        counts[ch, 'adv'] += any(x is not None for x in adv)
        counts[ch, 'adv_ok'] += any(x is not None for x in adv) and all(x is not False for x in adv)
        counts[ch, 'rows'] += 1
        bad = [k for k, v in res.items() if v is False]
        if bad or args.all:
            print(f"{ch:6} {r['move']:4} {'MISS ' + ','.join(bad) if bad else 'ok':28} wiki "
                  f"{r['startup']}/{r['active']}/{r['recovery']} tot {r['total']} {r['adv_hit']}/{r['adv_block']}"
                  f" | ours {m['startup_community']}/{m['active']}/{m['recovery']} tot {m['total']}"
                  f" {fmt(m, 'adv_hit')}/{fmt(m, 'adv_block')} hits {m.get('hits')}")
    print('advantage equal (rows with a numeric wiki advantage):')
    for ch in dict.fromkeys(r['char'] for r in load_wiki()):
        print(f"  {ch}: {counts[ch, 'adv_ok']}/{counts[ch, 'adv']} of {counts[ch, 'rows']} rows")


if __name__ == '__main__':
    main()
