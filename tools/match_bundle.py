#!/usr/bin/env python3
"""Bounded prompt bundle for one matching target (roadmap R04).

Holds everything a model needs for one attempt so it never reads files itself:
target asm (address/encoding columns stripped), current C draft (self-contained
externs from automatch), and the first differing instructions from tools/cmpfn.py.
Compiler notes and lessons belong in the backend's cached system prefix, not here.

  match_bundle.py TU/FN [--draft F] [--max-chars N]
"""
import argparse
from pathlib import Path
import re
import subprocess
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
                       capture_output=True, text=True, timeout=120)
    out = (r.stdout + r.stderr).splitlines()
    head = out[0] if out else 'no output'
    body = [l for l in out[1:] if not l.startswith(('---', '+++'))]
    return head, body[:max_lines], len(body) > max_lines


def bundle(target, draft=None, max_chars=8000, diff_lines=20, with_score=False):
    """Prompt text; with_score also returns parse_score() of the draft (None without a draft)."""
    draft = Path(draft) if draft else default_draft(target)
    score = None
    asm = compact_asm(target)
    parts = [f'TARGET {target}  (MWCC 2.4.1 {FLAGS}, PS2 EE R5900)']
    if draft:
        head, body, more = diff(target, draft, diff_lines)
        score = parse_score(head)
        parts += ['## Current C draft', draft.read_text().strip(),
                  f'## Diff vs target ({head}; - target, + draft)', '\n'.join(body) + ('\n…' if more else '')]
    else:
        parts += ['## Current C draft', '(none: write from the asm)']
    fixed = sum(len(p) + 2 for p in parts) + 20
    if len(asm) > max_chars - fixed:
        asm = asm[:max(max_chars - fixed, 500)] + '\n… (asm truncated)'
    parts[1:1] = ['## Target asm', asm]
    text = '\n\n'.join(parts) + '\n'
    return (text, score) if with_score else text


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
