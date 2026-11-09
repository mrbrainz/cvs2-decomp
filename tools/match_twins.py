#!/usr/bin/env python3
"""Twin / look-alike report over asm/nonmatchings (roadmap R25).

Each function's asm is normalized and hashed at two levels:
  exact: opcodes + registers kept; symbols, labels and immediates masked. Two functions
         with equal exact hashes differ only in referenced symbols/constants, so a matched
         one's C with symbols swapped is a strong candidate (still verify: cmpfn + full ELF).
  shape: registers masked too (look-alike; a seed for the bundle, not a candidate).
A group is useful when it holds a matched function and at least one INCLUDE_ASM one.

  match_twins.py report [--json]       group counts among remaining INCLUDE_ASM
  match_twins.py of TU/FN              matched twins/look-alikes of one target
"""
import argparse
from collections import defaultdict
from functools import lru_cache
import hashlib
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parent.parent
ASM = ROOT / 'asm/nonmatchings'
INSN = re.compile(r'^\s*/\*.*?\*/\s*(.*)$')
REG = re.compile(r'\$\w+')
SYM = re.compile(r'%(?:hi|lo|gp_rel)\([^)]*\)|\.L\w+|\b[A-Za-z_][\w.]*\b')
NUM = re.compile(r'-?\b(?:0x[0-9a-fA-F]+|\d+)\b')


def edit_distance(s1, s2, max_dist=2):
    """Levenshtein edit distance between two sequences, capped at max_dist + 1."""
    if abs(len(s1) - len(s2)) > max_dist:
        return max_dist + 1
    dp = list(range(len(s2) + 1))
    for i, c1 in enumerate(s1):
        new_dp = [i + 1] * (len(s2) + 1)
        min_v = new_dp[0]
        for j, c2 in enumerate(s2):
            cost = 0 if c1 == c2 else 1
            v = min(dp[j + 1] + 1, new_dp[j] + 1, dp[j] + cost)
            new_dp[j + 1] = v
            if v < min_v:
                min_v = v
        if min_v > max_dist:
            return max_dist + 1
        dp = new_dp
    return dp[len(s2)]


@lru_cache(maxsize=None)
def target_opcodes(target):
    """Tuple of opcodes in target's assembly."""
    p = ASM / f'{target}.s'
    if not p.exists():
        return ()
    return tuple(op for op, _ in insns(p))


def insns(path):
    out = []
    for line in path.read_text(errors='replace').splitlines():
        m = INSN.match(line)
        if not m or not m.group(1):
            continue
        op, _, args = m.group(1).partition(' ')
        out.append((op, args.strip()))
    return out


def norm(ins, keep_regs):
    rows = []
    for op, args in ins:
        regs = []
        def reg(m):
            regs.append(m.group(0))
            return '\0'
        a = REG.sub(reg, args)
        a = NUM.sub('N', SYM.sub('S', a))
        a = a.replace('\0', 'R') if not keep_regs else re.sub('\0', lambda _: regs.pop(0), a)
        rows.append(op + ' ' + a)
    return hashlib.sha1('\n'.join(rows).encode()).hexdigest()


def unmatched():
    """{TU/FN} still INCLUDE_ASM in src/."""
    out = set()
    pat = re.compile(r'INCLUDE_ASM\("[^"]*?([^"/]+)",\s*(\w+)\);')
    for p in (ROOT / 'src').glob('*.c'):
        for m in pat.finditer(p.read_text(errors='replace')):
            out.add(f'{p.stem}/{m.group(2)}')
    return out


@lru_cache(maxsize=None)  # asm/ is fixed for a process; src/ (unmatched()) is not cached
def scan(min_insns=4):
    """[(target, n_insns, exact, shape)] for every function asm file."""
    rows = []
    for p in sorted(ASM.glob('*/*.s')):
        ins = insns(p)
        if len(ins) >= min_insns:
            rows.append((f'{p.parent.name}/{p.stem}', len(ins), norm(ins, True), norm(ins, False)))
    return tuple(rows)


def groups(rows, key):
    g = defaultdict(list)
    for r in rows:
        g[r[key]].append(r)
    return [v for v in g.values() if len(v) > 1]


def report(rows, todo, near=False, max_dist=2):
    out = {'functions': len(rows), 'unmatched': sum(r[0] in todo for r in rows)}
    for name, key in (('exact', 2), ('shape', 3)):
        gs = groups(rows, key)
        seeded = [g for g in gs if any(r[0] not in todo for r in g) and any(r[0] in todo for r in g)]
        pure = [g for g in gs if all(r[0] in todo for r in g)]
        out[name] = {
            'groups': len(gs),
            # unmatched functions with a matched twin: verify-only candidates (exact) / seeds (shape)
            'unmatched_with_matched_twin': sum(sum(r[0] in todo for r in g) for g in seeded),
            'insns_with_matched_twin': sum(sum(r[1] for r in g if r[0] in todo) for g in seeded),
            # all-unmatched groups: one match would unlock the others
            'all_unmatched_groups': len(pure),
            'unmatched_in_all_unmatched_groups': sum(len(g) for g in pure),
            'largest': sorted(([len(g), g[0][1], g[0][0]] for g in gs), reverse=True)[:5],
        }
    if near:
        matched = [r for r in rows if r[0] not in todo]
        by_len = defaultdict(list)
        ops = {}
        for r in matched:
            o = target_opcodes(r[0])
            ops[r[0]] = o
            by_len[len(o)].append(r[0])
        unmatched_targets = [r for r in rows if r[0] in todo]
        near_hits = 0
        near_insns = 0
        for r in unmatched_targets:
            t_ops = target_opcodes(r[0])
            L = len(t_ops)
            cands = []
            for dL in range(-max_dist, max_dist + 1):
                cands.extend(by_len[L + dL])
            for m in cands:
                d = edit_distance(t_ops, ops[m], max_dist=max_dist)
                if 0 < d <= max_dist:
                    near_hits += 1
                    near_insns += r[1]
                    break
        out['near'] = {
            'max_distance': max_dist,
            'unmatched_with_matched_near_twin': near_hits,
            'insns_with_matched_near_twin': near_insns,
        }
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('report'); p.add_argument('--json', action='store_true'); p.add_argument('--min-insns', type=int, default=4)
    p.add_argument('--near', action='store_true', help='include near-twin statistics (opcode edit distance <= max-distance)')
    p.add_argument('--max-distance', type=int, default=2, help='maximum opcode edit distance for near-twins (default: 2)')
    p = sub.add_parser('of'); p.add_argument('target')
    p.add_argument('--near', action='store_true', help='find near-twins with opcode edit distance <= max-distance')
    p.add_argument('--max-distance', type=int, default=2, help='maximum opcode edit distance for near-twins (default: 2)')
    a = ap.parse_args()
    todo = unmatched()
    rows = scan(getattr(a, 'min_insns', 4))
    if a.cmd == 'report':
        r = report(rows, todo, near=getattr(a, 'near', False), max_dist=getattr(a, 'max_distance', 2))
        print(json.dumps(r, indent=None if a.json else 1))
    else:
        me = next((r for r in rows if r[0] == a.target), None)
        if not me:
            sys.exit('unknown target (or under --min-insns): ' + a.target)
        for name, key in (('exact', 2), ('shape', 3)):
            for r in rows:
                if r[key] == me[key] and r[0] != a.target and r[0] not in todo:
                    print(name, r[0])
        if getattr(a, 'near', False):
            t_ops = target_opcodes(a.target)
            L = len(t_ops)
            for r in rows:
                if r[0] != a.target and r[0] not in todo:
                    m_ops = target_opcodes(r[0])
                    if abs(L - len(m_ops)) <= a.max_distance:
                        d = edit_distance(t_ops, m_ops, max_dist=a.max_distance)
                        if 0 < d <= a.max_distance:
                            print(f'near {d} {r[0]}')


if __name__ == '__main__':
    main()
