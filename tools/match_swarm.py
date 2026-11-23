#!/usr/bin/env python3
"""Swarm orchestrator helpers (docs/matching-swarm.md), promoted from the R230 scratch scripts; part of R231.

A run directory (try/scratch/swarm_<id>/) holds:
  groups.txt   one line per worker: `W TU/FN TU/FN ...`  (worker number, then its targets in order)
  notes.txt    optional hints: `TU/FN|free text`
  prior.txt    optional, written by `prior`: `TU/FN (score, '/abs/draft.c')` or `TU/FN None`
Workers are owners `swarm-<TAG>-w<W>`.

  match_swarm.py claim RUN TAG [--attempt-limit 8] [--reason TEXT]
        per groups.txt target: `matching.py recover` a blocked claim (expected owner from matching.db), then
        `matching.py claim` (--retry-submitted for a submitted one); one line per target
  match_swarm.py brief RUN TAG
        writes RUN/w<W>/brief.txt: `TARGET TOKEN SCRATCH` lines, each followed by a `  hint:` line from
        prior.txt (best earlier TU-context draft) and notes.txt; creates the SCRATCH dirs
  match_swarm.py prior TARGETS_FILE --runs GLOB [--out FILE] [--timeout 60]
        scores every earlier draft (a*.c, best.c) under GLOB/w*/TU_FN with tools/tucmp.py in TU context and
        keeps the best per target (MATCH = 0, else diff lines)
  match_swarm.py tokens [AGENT_ID ...] (--session ID | --dir PATH)
        worker cache read / cache write / output / input tokens, counted once per unique message id, from the
        session's subagents/agent-<id>.jsonl (all agents when no id is given)
"""
import argparse
import ast
import glob
import json
import os
from pathlib import Path
import re
import sqlite3
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
DB = 'try/matching/matching.db'


def groups(run):
    out = []
    for line in (Path(run) / 'groups.txt').read_text().splitlines():
        if line.strip() and not line.lstrip().startswith('#'):
            w, *targets = line.split()
            out.append((w, targets))
    return out


def owner(tag, w):
    return f'swarm-{tag}-w{w}'


def run_matching(args, root):
    return subprocess.run([sys.executable, 'tools/matching.py', *args], cwd=root, stdin=subprocess.DEVNULL,
                          capture_output=True, text=True)


def claim(run, tag, attempt_limit=8, reason=None, root=ROOT, matching=run_matching):
    reason = reason or f'{tag} swarm revisit'
    db = sqlite3.connect(Path(root) / DB)
    lines = []
    try:
        for w, targets in groups(run):
            for t in targets:
                row = db.execute('select status, owner from targets where target=?', (t,)).fetchone()
                if row is None:
                    lines.append(f'{t} unknown target')
                    continue
                status, prev = row
                if status == 'blocked':
                    r = matching(['recover', t, '--expected-owner', prev or '', '--reason', reason], root)
                    if r.returncode:
                        lines.append(f'{t} blocked -> recover failed: {(r.stderr or r.stdout).strip()[-200:]}')
                        continue
                cmd = ['claim', '--owner', owner(tag, w), '--target', t, '--attempt-limit', str(attempt_limit)]
                if status == 'submitted':
                    cmd.append('--retry-submitted')
                r = matching(cmd, root)
                lines.append(f'{t} {status} -> {r.returncode} {r.stdout.strip()[:80]} {r.stderr.strip()[-200:]}'.rstrip())
    finally:
        db.close()
    return lines


def read_notes(run):
    p = Path(run) / 'notes.txt'
    notes = {}
    if p.is_file():
        for line in p.read_text().splitlines():
            if '|' in line:
                k, v = line.split('|', 1)
                notes[k.strip()] = v.strip()
    return notes


def read_prior(path):
    prior = {}
    p = Path(path)
    if p.is_file():
        for line in p.read_text().splitlines():
            if not line.strip():
                continue
            t, rest = line.split(' ', 1)
            rest = rest.strip()
            if rest != 'None':
                prior[t] = ast.literal_eval(rest)
    return prior


def brief(run, tag, root=ROOT):
    run = Path(run).resolve()
    notes, prior = read_notes(run), read_prior(run / 'prior.txt')
    db = sqlite3.connect(Path(root) / DB)
    written = {}
    try:
        for w, targets in groups(run):
            out = []
            for t in targets:
                row = db.execute('select token from targets where target=? and owner=?', (t, owner(tag, w))).fetchone()
                if not row or not row[0]:
                    raise ValueError(f'{t} is not claimed by {owner(tag, w)}; run `claim` first')
                scratch = run / f'w{w}' / t.replace('/', '_')
                scratch.mkdir(parents=True, exist_ok=True)
                out.append(f'{t} {row[0]} {scratch}')
                hints = []
                if t in prior:
                    hints.append(f'best earlier TU-context draft {prior[t][1]} (tucmp {prior[t][0]}); '
                                 'start from it, not best-draft')
                if t in notes:
                    hints.append(notes[t])
                if hints:
                    out.append('  hint: ' + '; '.join(hints))
            path = run / f'w{w}' / 'brief.txt'
            path.write_text('\n'.join(out) + '\n')
            written[f'w{w}'] = len(targets)
    finally:
        db.close()
    return written


def tucmp_score(tu, fn, draft, root=ROOT, timeout=60, scratch=None):
    """0 for MATCH, diff lines otherwise, None when it does not compile or times out."""
    env = dict(os.environ)
    if scratch:
        env['MATCH_SCRATCH'] = str(scratch)
    try:
        r = subprocess.run([sys.executable, 'tools/tucmp.py', tu, fn, str(draft)], cwd=root, capture_output=True,
                           text=True, timeout=timeout, stdin=subprocess.DEVNULL, env=env)
    except subprocess.TimeoutExpired:
        return None
    s = r.stdout + r.stderr
    m = re.search(r'(\d+) diff lines', s)
    if m:
        return int(m.group(1))
    return 0 if re.search(r'\bMATCH\b', s) else None


def prior(targets, runs_glob, root=ROOT, timeout=60, scratch=None, score=tucmp_score):
    """[(target, (score, abs draft) | None)] for every target."""
    out = []
    for t in targets:
        tu, fn = t.split('/')
        best = None
        for d in sorted(glob.glob(str(Path(root) / runs_glob / 'w*' / f'{tu}_{fn}'))):
            for f in sorted(glob.glob(d + '/a*.c') + glob.glob(d + '/best.c')):
                n = score(tu, fn, f, root=root, timeout=timeout, scratch=scratch)
                if n is not None and (best is None or n < best[0]):
                    best = (n, os.path.abspath(f))
        out.append((t, best))
    return out


def session_dir(session, root=ROOT):
    slug = re.sub(r'[^A-Za-z0-9]', '-', str(Path(root).resolve()))
    return Path.home() / '.claude/projects' / slug / session / 'subagents'


def tokens(folder, ids=()):
    """{agent: [turns, cache_read, cache_write, output, input]} plus 'total'."""
    folder = Path(folder)
    files = [folder / f'agent-{a}.jsonl' for a in ids] if ids else sorted(folder.glob('agent-*.jsonl'))
    keys = ('cache_read_input_tokens', 'cache_creation_input_tokens', 'output_tokens', 'input_tokens')
    result, total = {}, [0] * 5
    for f in files:
        seen = {}
        for line in f.read_text(errors='replace').splitlines():
            try:
                msg = json.loads(line).get('message') or {}
            except (ValueError, AttributeError):
                continue
            if isinstance(msg, dict) and msg.get('usage') and msg.get('id'):
                seen[msg['id']] = msg['usage']  # streamed parts repeat one message id; count it once
        row = [len(seen)] + [sum(u.get(k) or 0 for u in seen.values()) for k in keys]
        result[f.stem.removeprefix('agent-')] = row
        total = [x + y for x, y in zip(total, row)]
    result['total'] = total
    return result


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('claim'); p.add_argument('run'); p.add_argument('tag')
    p.add_argument('--attempt-limit', type=int, default=8); p.add_argument('--reason')
    p = sub.add_parser('brief'); p.add_argument('run'); p.add_argument('tag')
    p = sub.add_parser('prior'); p.add_argument('targets_file')
    p.add_argument('--runs', required=True, help="run-dir glob relative to the repo, e.g. 'try/scratch/swarm_r226_*'")
    p.add_argument('--out'); p.add_argument('--timeout', type=int, default=60)
    p.add_argument('--scratch', help='MATCH_SCRATCH for tucmp (default: next to --out)')
    p = sub.add_parser('tokens'); p.add_argument('ids', nargs='*')
    g = p.add_mutually_exclusive_group(required=True)
    g.add_argument('--session', help='orchestrator session id'); g.add_argument('--dir', help='subagents directory')
    a = ap.parse_args(argv)
    if a.cmd == 'claim':
        for line in claim(a.run, a.tag, a.attempt_limit, a.reason):
            print(line, flush=True)
    elif a.cmd == 'brief':
        for w, n in brief(a.run, a.tag).items():
            print(w, n)
    elif a.cmd == 'prior':
        targets = Path(a.targets_file).read_text().split()
        scratch = a.scratch or (str(Path(a.out).resolve().parent / 'tmp') if a.out else None)
        rows = prior(targets, a.runs, timeout=a.timeout, scratch=scratch)
        text = ''.join(f'{t} {best}\n' for t, best in rows)
        if a.out:
            Path(a.out).write_text(text)
        sys.stdout.write(text)
    else:
        folder = Path(a.dir) if a.dir else session_dir(a.session)
        res = tokens(folder, a.ids)
        total = res.pop('total')
        for agent, row in res.items():
            print(agent, row)
        print('total: %d turns; cache read %.2fM write %.2fM, out %.2fM, in %.3fM'
              % (total[0], total[1] / 1e6, total[2] / 1e6, total[3] / 1e6, total[4] / 1e6))
    return 0


if __name__ == '__main__':
    sys.exit(main())
