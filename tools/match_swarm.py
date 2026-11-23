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

Run record (R231): one matching.db `runs` row per swarm run (purpose 'swarm', run_id `swarm-<id>`), for the dashboard
and the docs/matching-swarm.md Runs table.
  match_swarm.py start ID --band TEXT [--run-dir RUN] [--tag TAG] [--workers N] [--model M] [--window PCT]
        status running; owner = the Matching / automatch row owner (or MATCH_ROW_OWNER); settings: band, workers,
        model, targets (from RUN/groups.txt), 5-hour window at start
  match_swarm.py result ID [LINE ...] [--file F] [--session S --agents A,B]
        adds worker `RESULT TARGET <MATCH|diff=N|blocked> attempts_used=K best=P [prep: "OLD=>NEW"]` lines to the
        summary (latest line per target wins); --agents reads the last RESULT report from each worker transcript
  match_swarm.py finish ID --integrated N --include-asm "1,032 -> 1,025" [--staged N] [--prep-commits N]
        [--scored-runs TEXT] [--window PCT] [--stop-reason TEXT] [--tokens R W OUT | --session S --agents A,B]
        status completed; tokens from the worker transcripts when --agents is given
  match_swarm.py show ID      the row as a docs/matching-swarm.md Runs table line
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
    if scratch:
        # tucmp's mkdtemp fails on a missing MATCH_SCRATCH, which scored every draft None (d25-3).
        Path(scratch).mkdir(parents=True, exist_ok=True)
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


STORE = 'try/matching'
RESULT = re.compile(r'^RESULT\s+(\S+)\s+(MATCH|diff=\d+|blocked)\b(.*)$')


def run_id(ident):
    return ident if ident.startswith('swarm-') else 'swarm-' + ident


def row_owner(root):
    if os.environ.get('MATCH_ROW_OWNER'):
        return os.environ['MATCH_ROW_OWNER']
    line = next((x for x in (Path(root) / 'CONTEXT.md').read_text().splitlines()
                 if '| Match | Matching / automatch |' in x), '')
    cells = line.split('|')
    return cells[-3].strip() if len(cells) > 3 and cells[-2].strip() != 'free' else None


def _db(root):
    import match_db
    return match_db, Path(root) / STORE


def start(ident, band, root=ROOT, run_dir=None, workers=None, model='sonnet', window=None, tag=None):
    """tag = the owner tag `claim` used (owners swarm-TAG-wN; default: the run id); groups give the dashboard
    its worker lanes (R233)."""
    match_db, store = _db(root)
    rid = run_id(ident)
    if match_db.run_get(store, rid):
        raise ValueError(f'{rid} already exists')
    grouped = groups(run_dir) if run_dir else []
    targets = [t for _, ts in grouped for t in ts]
    settings = dict(run=ident.removeprefix('swarm-'), tag=tag or ident.removeprefix('swarm-'),
                    groups={w: ts for w, ts in grouped}, band=band, model=model,
                    workers=workers or (len(groups(run_dir)) if run_dir else None),
                    targets=len(targets), target_list=targets,
                    run_dir=str(Path(run_dir).resolve()) if run_dir else None, window_start=window)
    match_db.runs_upsert(store, rid, purpose='swarm', owner=row_owner(root), pid=None, status='running',
                         settings=settings, summary=dict(results={}))
    return rid


def parse_results(text):
    """{target: {result, diff, attempts, best, prep}} from RESULT lines (last line per target wins)."""
    out = {}
    for line in text.splitlines():
        m = RESULT.match(line.strip())
        if not m:
            continue
        target, result, rest = m.groups()
        attempts = re.search(r'attempts_used=(\d+)', rest)
        best = re.search(r'best=(\S+)', rest)
        out[target] = dict(result='MATCH' if result == 'MATCH' else 'blocked' if result == 'blocked' else 'diff',
                           diff=0 if result == 'MATCH' else int(result[5:]) if result.startswith('diff=') else None,
                           attempts=int(attempts.group(1)) if attempts else None,
                           best=best.group(1) if best else None,
                           prep=re.findall(r'prep:\s*"((?:[^"\\]|\\.)*)"', rest))
    return out


def _strings(node):
    if isinstance(node, str):
        yield node
    elif isinstance(node, dict):
        for v in node.values():
            yield from _strings(v)
    elif isinstance(node, list):
        for v in node:
            yield from _strings(v)


def transcript_report(path):
    """The last assistant text or tool input in a worker transcript that holds RESULT lines."""
    last = ''
    for line in Path(path).read_text(errors='replace').splitlines():
        try:
            msg = json.loads(line).get('message') or {}
        except (ValueError, AttributeError):
            continue
        if isinstance(msg, dict) and msg.get('role') == 'assistant':
            for text in _strings(msg.get('content')):
                if RESULT.search(text) or re.search(r'(?m)^RESULT\s', text):
                    last = text
    return last


def agent_folder(session=None, folder=None, root=ROOT):
    return Path(folder) if folder else session_dir(session, root)


def result(ident, lines=(), file=None, agents=(), session=None, folder=None, root=ROOT):
    match_db, store = _db(root)
    rid = run_id(ident)
    row = match_db.run_get(store, rid)
    if not row:
        raise ValueError(f'{rid} does not exist; run `start` first')
    text = '\n'.join(lines)
    if file:
        text += '\n' + Path(file).read_text()
    for a in agents:
        text += '\n' + transcript_report(agent_folder(session, folder, root) / f'agent-{a}.jsonl')
    found = parse_results(text)
    summary = row.get('summary') or {}
    summary.setdefault('results', {}).update(found)
    match_db.runs_upsert(store, rid, summary=summary)
    return found


def finish(ident, integrated, include_asm, root=ROOT, staged=None, prep_commits=None, scored_runs=None, window=None,
           stop_reason=None, tokens_rwo=None, agents=(), session=None, folder=None, status='completed'):
    match_db, store = _db(root)
    rid = run_id(ident)
    row = match_db.run_get(store, rid)
    if not row:
        raise ValueError(f'{rid} does not exist; run `start` first')
    summary = row.get('summary') or {}
    results = summary.get('results') or {}
    if agents:
        t = tokens(agent_folder(session, folder, root), agents)['total']
        tokens_rwo = (t[1], t[2], t[3])
        summary['worker_turns'] = t[0]
    summary.update(integrated=integrated, include_asm=include_asm, prep_commits=prep_commits,
                   staged=staged if staged is not None else sum(r['result'] == 'MATCH' for r in results.values()),
                   scored_runs=scored_runs, window_end=window,
                   tokens=dict(cache_read=tokens_rwo[0], cache_write=tokens_rwo[1], output=tokens_rwo[2])
                   if tokens_rwo else None)
    match_db.runs_upsert(store, rid, summary=summary, status=status, stop_reason=stop_reason,
                         finished_at=match_db.now())
    return match_db.run_get(store, rid)


def _m(n):
    return f'{n / 1e6:.2f}M'


def table_row(row):
    """A docs/matching-swarm.md Runs line: Date | Band | Workers | Targets | Scored runs | Matches | tokens | window | asm."""
    st, sm = row.get('settings') or {}, row.get('summary') or {}
    tok = sm.get('tokens')
    tok_text = f"{_m(tok['cache_read'])} / {_m(tok['cache_write'])}, {_m(tok['output'])}" if tok else '—'
    window = (f"{st.get('window_start')} → {sm.get('window_end')}%"
              if st.get('window_start') is not None and sm.get('window_end') is not None else '—')
    matches = f"{sm.get('integrated', '—')} integrated"
    if sm.get('prep_commits'):
        matches += f" (+{sm['prep_commits']} TU prep commit{'s' if sm['prep_commits'] != 1 else ''})"
    date = (row.get('started_at') or '')[:10]
    return (f"| {date} {st.get('run', '')} | {st.get('band', '')} | {st.get('workers')} × swarm-matcher | "
            f"{st.get('targets')} | {sm.get('scored_runs') or '—'} | {matches} | {tok_text} | {window} | "
            f"{sm.get('include_asm', '—')} |")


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
    p = sub.add_parser('start'); p.add_argument('id'); p.add_argument('--band', required=True)
    p.add_argument('--run-dir'); p.add_argument('--workers', type=int); p.add_argument('--model', default='sonnet')
    p.add_argument('--window', type=int, help='5-hour window %% at start')
    p.add_argument('--tag', help='owner tag used by claim (swarm-TAG-wN); default: ID')
    for name in ('result', 'finish'):
        p = sub.add_parser(name); p.add_argument('id')
        p.add_argument('--session'); p.add_argument('--dir', help='subagents directory')
        p.add_argument('--agents', default='', help='comma-separated worker agent ids')
        if name == 'result':
            p.add_argument('lines', nargs='*'); p.add_argument('--file')
        else:
            p.add_argument('--integrated', type=int, required=True); p.add_argument('--include-asm', required=True)
            p.add_argument('--staged', type=int); p.add_argument('--prep-commits', type=int)
            p.add_argument('--scored-runs'); p.add_argument('--window', type=int, help='5-hour window %% at the end')
            p.add_argument('--stop-reason'); p.add_argument('--tokens', nargs=3, type=int, metavar=('READ', 'WRITE', 'OUT'))
    p = sub.add_parser('show'); p.add_argument('id'); p.add_argument('--json', action='store_true')
    a = ap.parse_args(argv)
    agents = [x for x in getattr(a, 'agents', '').split(',') if x]
    if a.cmd == 'start':
        print(start(a.id, a.band, run_dir=a.run_dir, workers=a.workers, model=a.model, window=a.window, tag=a.tag))
        return 0
    if a.cmd == 'result':
        found = result(a.id, a.lines, a.file, agents, a.session, a.dir)
        print(f'{len(found)} result(s):', ', '.join(f"{t} {r['result']}" for t, r in found.items()))
        return 0
    if a.cmd == 'finish':
        row = finish(a.id, a.integrated, a.include_asm, staged=a.staged, prep_commits=a.prep_commits,
                     scored_runs=a.scored_runs, window=a.window, stop_reason=a.stop_reason, tokens_rwo=a.tokens,
                     agents=agents, session=a.session, folder=a.dir)
        print(table_row(row))
        return 0
    if a.cmd == 'show':
        import match_db
        row = match_db.run_get(ROOT / STORE, run_id(a.id))
        if not row:
            print(f'no run {run_id(a.id)}', file=sys.stderr)
            return 1
        print(json.dumps(row, indent=1, default=str) if a.json else table_row(row))
        return 0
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
