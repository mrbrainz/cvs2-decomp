#!/usr/bin/env python3
"""Bounded prompt bundle for one matching target (roadmap R04).

Holds everything a model needs for one attempt so it never reads files itself:
target asm (address/encoding columns stripped), the first differing instructions from
tools/cmpfn.py led by a one-line cause guess, the current C draft (self-contained
externs from automatch) and the C of a matched exact twin/look-alike if one exists (R25).
Compiler notes and lessons belong in the backend's cached system prefix, not here.

  match_bundle.py TU/FN [--draft F] [--max-chars N]
"""
import argparse
from pathlib import Path
import re
import subprocess
import scratch_runs
import sys

ROOT = Path(__file__).resolve().parent.parent
FLAGS = '-c -O3,p -Iinclude'
ENCODING = re.compile(r'/\*[^*]*\*/\s*')  # "/* 226750 003266D0 F0FFBD27 */"


def compact_asm(target):
    lines = []
    for l in (ROOT / 'asm/nonmatchings' / (target + '.s')).read_text(errors='replace').splitlines():
        l = ENCODING.sub('', l).strip()
        if l and not l.startswith(('nonmatching', 'endlabel', '.size', '.end')):
            lines.append(l if l.endswith(':') or l.startswith('glabel') else '  ' + re.sub(r'\s+', ' ', l))
    return '\n'.join(lines)


def default_draft(target):
    p = ROOT / 'try/am' / (target.split('/')[1] + '.c')
    return p if p.is_file() else None


def diff(target, draft, max_lines=20):
    """(summary line, first max_lines diff lines) from cmpfn -v; compiles in its own scratch dir."""
    r = subprocess.run([sys.executable, str(ROOT / 'tools/cmpfn.py'), str(ROOT / 'asm/nonmatchings' / (target + '.s')),
                        str(draft), FLAGS, '-v'], cwd=ROOT, stdin=subprocess.DEVNULL,
                       capture_output=True, text=True, timeout=120, env=scratch_runs.environment())
    out = (r.stdout + r.stderr).splitlines()
    head = out[0] if out else 'no output'
    body = [l for l in out[1:] if not l.startswith(('---', '+++'))]
    return head, body[:max_lines], len(body) > max_lines


def bundle(target, draft=None, max_chars=8000, diff_lines=20, with_score=False, score_draft=True):
    """Prompt text; with_score also returns the draft score.
    score_draft=False is read-only evidence retrieval: no compile or hidden attempt.
    """
    draft = Path(draft) if draft else default_draft(target)
    score = None
    asm = compact_asm(target)
    parts = [f'TARGET {target}  (MWCC 2.4.1 {FLAGS}, PS2 EE R5900)']
    if draft:
        if score_draft:
            head, body, more = diff(target, draft, diff_lines)
            score = parse_score(head)
            parts += [f'## Diff vs target ({head}; - target, + draft)\nLikely cause: {cause(body)}',
                      '\n'.join(body) + ('\n…' if more else '')]
        parts += ['## Current C draft', draft.read_text().strip()]
    else:
        parts += ['## Current C draft', '(none: write from the asm)']
    if twin := twin_c(target):
        parts += [f'## Matched {twin[0]} ({twin[1]}): same asm modulo symbols/constants'
                  + (' and registers' if twin[0] == 'look-alike' else ''), twin[2]]
    fixed = sum(len(p) + 2 for p in parts) + 20
    if len(asm) > max_chars - fixed:
        asm = asm[:max(max_chars - fixed, 500)] + '\n… (asm truncated)'
    parts[1:1] = ['## Target asm', asm]
    text = '\n\n'.join(parts) + '\n'
    return (text, score) if with_score else text


def cause(body):
    """One-line guess at the diff's cause from -/+ lines (heuristic, UNVERIFIED)."""
    minus = [l[1:].strip() for l in body if l.startswith('-')]
    plus = [l[1:].strip() for l in body if l.startswith('+')]
    ops = lambda xs: [x.split()[0] for x in xs if x]
    if not minus and not plus:
        return 'none visible in shown lines'
    if len(minus) == len(plus) and ops(minus) == ops(plus):
        regs = sorted({w for m, p in zip(minus, plus) for w, v in zip(re.split(r'[ ,()]+', m), re.split(r'[ ,()]+', p))
                       if w != v})
        return 'register allocation (same ops, different registers: ' + ' '.join(regs[:6]) + ')'
    if sorted(minus) == sorted(plus):
        return 'instruction order'
    missing = sorted(set(ops(minus)) - set(ops(plus)))
    extra = sorted(set(ops(plus)) - set(ops(minus)))
    parts = (['target-only ' + ' '.join(missing)] if missing else []) + (['draft-only ' + ' '.join(extra)] if extra else [])
    return ', '.join(parts) or f'{len(minus)} target vs {len(plus)} draft lines differ'


def twin_c(target, max_chars=1500):
    """(kind, matched target, C text) of a matched exact twin or look-alike, else None."""
    try:
        from match_twins import scan, unmatched
    except ImportError:
        return None
    rows = scan()
    me = next((r for r in rows if r[0] == target), None)
    if not me:
        return None
    todo = unmatched()
    for kind, key in (('exact twin', 2), ('look-alike', 3)):
        for r in rows:
            if r[key] == me[key] and r[0] not in todo and r[0] != target:
                tu, fn = r[0].split('/')
                src = (ROOT / 'src' / (tu + '.c')).read_text(errors='replace')
                m = re.search(r'^[^\n;#]*\b' + re.escape(fn) + r'\s*\([^;{]*\)\s*\{', src, re.M)
                if not m:
                    continue
                depth, i = 0, m.end() - 1
                for i in range(m.end() - 1, len(src)):
                    depth += {'{': 1, '}': -1}.get(src[i], 0)
                    if depth == 0:
                        break
                return kind, r[0], src[m.start():i + 1][:max_chars]
    return None


def parse_score(head):
    """0 for MATCH, N for 'N diff lines', None for compile errors/other output."""
    if head.endswith(': MATCH'):
        return 0
    m = re.search(r': (\d+) diff lines$', head)
    return int(m.group(1)) if m else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('target'); ap.add_argument('--draft'); ap.add_argument('--max-chars', type=int, default=8000)
    a = ap.parse_args()
    sys.stdout.write(bundle(a.target, a.draft, a.max_chars))


if __name__ == '__main__':
    main()
