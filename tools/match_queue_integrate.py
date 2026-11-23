#!/usr/bin/env python3
"""Integrate queue MATCHes (status submitted, result MATCH) and ladder matches together (R153, R172).

The dashboard's Integrate button used to see only ladder results. Daemon and supervisor runs leave their
MATCHes as `submitted` queue tasks; this module finds them and runs the existing daemon batch path
(matching.py integrate-batch -> path-limited commit -> finish), so one button covers both.

  match_queue_integrate.py list                       JSON list of integrable queue targets
  match_queue_integrate.py stage <TU/FN>[=<DRAFT>]... [--draft PATH] [--jobs N] [--flush] [--min-batch M]
        fast parallel staging: runs isolated tucmp.py verification across CPU cores without touching src/
        or running ninja; records diff=0 MATCHes in try/matching/matching.db as submitted queue MATCHes;
        flushes/integrates all accumulated candidates if --flush and count >= min-batch.
  match_queue_integrate.py integrate --result PATH [--ladder-all | --ladder-targets FILE] [--no-queue]
        ladder integration first (when requested), then the queue MATCHes; writes
        {integrated:[...], commit, failed:{target: reason}} or {error}
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from datetime import datetime, timezone
import hashlib
import json
import os
import re
import sqlite3
import subprocess
import sys
from pathlib import Path
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))

SQL = ("SELECT target, json_extract(extra_json,'$.draft_sha256'), integration_failed_json FROM targets WHERE queued=1 AND status='submitted' AND parked_reason IS NULL "
       "AND json_extract(extra_json,'$.result')='MATCH' ORDER BY target")
OWNER = 'dashboard-integrate'
STAGE_OWNER = 'stage-worker'


def resolve_draft(target, draft_arg=None, root=ROOT):
    """Find draft file path for target (TU/FN): explicit arg, try/am/<fn>.c, or matching.db best draft."""
    root = Path(root)
    if draft_arg:
        p = Path(draft_arg)
        if not p.is_absolute():
            p = root / p
        if p.is_file():
            return p
        raise FileNotFoundError(f"specified draft not found: {draft_arg}")

    tu, fn = target.split('/')
    am_path = root / 'try/am' / f"{fn}.c"
    if am_path.is_file():
        return am_path

    # Try matching.db best draft or materialized draft
    import match_db
    store = root / 'try/matching'
    db_file = store / 'matching.db'
    if db_file.is_file():
        con = sqlite3.connect(f'file:{db_file}?mode=ro', uri=True, timeout=30)
        try:
            row = con.execute("SELECT best_draft_text, best_draft_sha, extra_json FROM targets WHERE target=?", (target,)).fetchone()
        finally:
            con.close()
        if row:
            best_text, best_sha, extra_json = row
            if best_sha:
                mat = match_db.materialize(store, best_sha)
                if mat and mat.is_file():
                    return mat
            if best_text:
                digest = match_db.put_draft_text(store, best_text)
                mat = match_db.materialize(store, digest)
                if mat and mat.is_file():
                    return mat
            if extra_json:
                try:
                    ex = json.loads(extra_json)
                    d_sha = ex.get('draft_sha256')
                    if d_sha:
                        mat = match_db.materialize(store, d_sha)
                        if mat and mat.is_file():
                            return mat
                except (ValueError, TypeError):
                    pass

    raise FileNotFoundError(f"no draft found for {target} (checked --draft, try/am/{fn}.c, and matching.db)")


def verify_target(target, draft_path, root=ROOT):
    """Run isolated tucmp verification on target without touching src/ or ninja.

    Returns dict(target=target, draft=str(draft_path), result='MATCH'|'diff=N'|'compile',
                 diff=0|N|None, error=str|None).
    """
    root = Path(root)
    tu, fn = target.split('/')
    import draft_gate  # R186: rules before any compile; a rejected draft is never staged
    try:
        reasons = draft_gate.check_target(target, draft_path, root)
    except OSError as exc:
        reasons = [f'draft unreadable: {exc}']
    if reasons:
        return dict(target=target, draft=str(draft_path), result='gate', diff=None, error='; '.join(reasons),
                    gate=reasons)
    src = root / 'src' / (tu + '.c')
    if src.is_file():  # R230: a sibling landed the same typedef first; stage the draft without the copy
        text = Path(draft_path).read_text(errors='replace')
        tu_text = src.read_text(errors='replace')
        # D25 run 4: only declarations the TU makes before FN's INCLUDE_ASM are visible to FN; a copy of a
        # declaration that comes later (vms Ps2_card_work) must stay in the draft or it no longer compiles.
        at = re.search(r'INCLUDE_ASM\("[^"]*",\s*' + re.escape(fn) + r'\);', tu_text)
        clean, stripped = draft_gate.strip_tu_duplicates(text, tu_text[:at.start()] if at else tu_text)
        if stripped:
            import match_db
            store = root / 'try/matching'
            draft_path = match_db.materialize(store, match_db.put_draft_text(store, clean))
    try:
        proc = subprocess.run([sys.executable, 'tools/tucmp.py', tu, fn, str(draft_path)],
                              cwd=root, stdin=subprocess.DEVNULL, capture_output=True, text=True, timeout=400)
    except subprocess.TimeoutExpired:
        return dict(target=target, draft=str(draft_path), result='compile', diff=None, error='compile timeout')
    except Exception as exc:
        return dict(target=target, draft=str(draft_path), result='compile', diff=None, error=str(exc))

    out = proc.stdout + proc.stderr
    last = out.strip().splitlines()[-1] if out.strip() else ''
    if last.endswith(f'{target}: MATCH') or last.endswith(': MATCH') or re.search(r'MATCH\s*$', last):
        return dict(target=target, draft=str(draft_path), result='MATCH', diff=0, error=None)

    m = re.search(r'(\d+) diff lines', last)
    if m:
        diff_count = int(m.group(1))
        return dict(target=target, draft=str(draft_path), result=f'diff={diff_count}', diff=diff_count, error=None)

    return dict(target=target, draft=str(draft_path), result='compile', diff=None,
                error=last if last else (out[-200:].strip() if out else f'exit {proc.returncode}'))


def stage_targets(specs, default_draft=None, jobs=4, flush=False, min_batch=1, row_owner=None, root=ROOT):
    """Parallel stage candidates: verify with tucmp, record MATCHes in matching.db, optionally flush."""
    root = Path(root)
    import match_db

    # Parse specs into list of (target, draft_path)
    parsed = []
    for spec in specs:
        if '=' in spec:
            t, d = spec.split('=', 1)
            parsed.append((t.strip(), resolve_draft(t.strip(), d.strip(), root=root)))
        else:
            t = spec.strip()
            parsed.append((t, resolve_draft(t, default_draft, root=root)))

    # Run isolated tucmp verifications in parallel
    workers = min(jobs, len(parsed)) if parsed else 1
    with ThreadPoolExecutor(max_workers=max(1, workers)) as pool:
        verifications = list(pool.map(lambda pair: verify_target(pair[0], pair[1], root=root), parsed))

    staged_matches = []
    near_misses = []
    compile_failures = []
    gate_rejected = []
    unparked = []

    store = root / 'try/matching'
    now_iso = datetime.now(timezone.utc).isoformat()

    # Record passing MATCH candidates in matching.db
    for v in verifications:
        target = v['target']
        draft_file = Path(v['draft'])
        res = v['result']
        if res == 'MATCH':
            staged_matches.append(target)
            draft_text = draft_file.read_text()
            sha256 = match_db.put_draft_text(store, draft_text)
            con = match_db.connect(match_db.db_path(store))
            try:
                with match_db.tx(con):
                    con.execute("UPDATE targets SET integration_failed_json=NULL WHERE target=?", (target,))
                # R211: a park from an earlier model visit (R182) would keep the verified MATCH out of the flush
                row = con.execute("SELECT parked_reason FROM targets WHERE target=?", (target,)).fetchone()
                if row and row[0]:
                    match_db.unpark(con, target, reason='R211: staged as a verified TU-context MATCH')
                    unparked.append(target)
            finally:
                con.close()
            with match_db.tasks_state(store) as data:
                task = data['tasks'].setdefault(target, {'history': []})
                history = task.setdefault('history', [])
                history.append({'event': 'claimed', 'time': now_iso, 'owner': STAGE_OWNER})
                history.append({'event': 'submitted', 'time': now_iso, 'result': 'MATCH', 'draft_sha256': sha256})
                task.update(
                    status='submitted',
                    owner=None,
                    token=None,
                    manifest=None,
                    result='MATCH',
                    draft_sha256=sha256,
                    heartbeat=now_iso,
                    phase=None,
                )
        elif v['diff'] is not None and v['diff'] > 0:
            near_misses.append(dict(target=target, diff=v['diff'], result=res))
        elif res == 'gate':
            gate_rejected.append(dict(target=target, reasons=v['gate']))
            with match_db.tasks_state(store) as data:  # R186: reason visible in matching.py status
                if target in data['tasks']:
                    data['tasks'][target]['gate_rejected'] = dict(reasons=v['gate'], time=now_iso, draft=str(draft_file))
        else:
            compile_failures.append(dict(target=target, error=v.get('error') or 'compile failure'))

    waiting_candidates = candidates(root=root)
    waiting_count = len(waiting_candidates)

    summary = {
        'staged': staged_matches,
        'near_misses': near_misses,
        'compile_failures': compile_failures,
        'gate_rejected': gate_rejected,
        'unparked': unparked,
        'waiting_candidates': waiting_count,
        'integrated': [],
        'integration_commit': None,
        'integration_failed': {},
    }

    if flush and waiting_count >= min_batch:
        step = integrate_queue(waiting_candidates, row_owner=row_owner)
        summary['integrated'] = step['integrated']
        summary['integration_commit'] = step['commit']
        summary['integration_failed'] = step['failed']
        summary['waiting_candidates'] = len(candidates(root=root))

    return summary


def candidates(root=ROOT, include_sdk=()):
    """Submitted MATCH targets still INCLUDE_ASM in game code (library and SDK code stays asm)."""
    from candidates import LIB
    import matching
    import match_ladder_integrate as integration
    db = Path(root) / 'try/matching/matching.db'
    if not db.is_file():
        return []
    con = sqlite3.connect(f'file:{db}?mode=ro', uri=True, timeout=30)
    try:
        found = list(con.execute(SQL))
    finally:
        con.close()
    out = []
    for target, draft_sha, failed in found:
        if not re.fullmatch(r'\w+/\w+', target):
            continue
        tu, fn = target.split('/')
        if (LIB.match(tu) or tu in matching.SDK_TUS or matching.SDK_FN.match(fn) or re.match(r'_?sce', fn)) and target not in include_sdk:
            continue
        if failed:  # a draft integration already rejected is retried only once it or its TU source changes
            try:
                if (json.loads(failed).get('reason') != 'switch-table migration requires a dedicated legacy coordinator; no changes made'
                        and json.loads(failed).get('key') == integration.fingerprint(root, target, draft_sha)):
                    continue
            except ValueError:
                pass
        if integration.unmatched(root, target):
            out.append(target)
    return out


def record_failures(root, outs):
    """Keep a refused draft out of the candidate count until it or its TU source changes."""
    import match_ladder_integrate as integration
    from datetime import datetime
    db = Path(root) / 'try/matching/matching.db'
    con = sqlite3.connect(db, timeout=30)
    try:
        for o in outs:
            if o['status'] == 'integrated':
                continue
            row = con.execute("SELECT json_extract(extra_json,'$.draft_sha256') FROM targets WHERE target=?", (o['target'],)).fetchone()
            if not row:
                continue
            failed = dict(reason=str(o.get('error') or o['status'])[:300], time=datetime.now().astimezone().isoformat(timespec='seconds'),
                          key=integration.fingerprint(root, o['target'], row[0]))
            con.execute('UPDATE targets SET integration_failed_json=? WHERE target=?', (json.dumps(failed), o['target']))
        con.commit()
    finally:
        con.close()


def integrate_queue(targets, owner=OWNER, row_owner=None):
    """One gated batch for `targets`; returns {integrated, commit, failed}."""
    import match_daemon as daemon
    outs = [dict(target=t, tier='dashboard') for t in targets]
    args = SimpleNamespace(owner=owner, row_owner=row_owner, commit=True, backend='dashboard',
                           coauthor='match_daemon <noreply@anthropic.com>')
    daemon.flush_batch(args, outs)
    record_failures(ROOT, outs)
    done = [o for o in outs if o['status'] == 'integrated']
    return dict(integrated=[o['target'] for o in done], commit=done[-1]['commit'] if done else None,
                failed={o['target']: o.get('error') or o['status'] for o in outs if o['status'] != 'integrated'})


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    sub.add_parser('list')
    s = sub.add_parser('stage')
    s.add_argument('targets', nargs='+', help='target specifications: TU/FN or TU/FN=/path/to/draft.c')
    s.add_argument('--draft', help='default draft file to use for targets without an explicit =/path/to/draft.c')
    s.add_argument('--jobs', type=int, default=4, help='number of parallel tucmp worker processes')
    s.add_argument('--flush', action='store_true', help='integrate all accumulated submitted MATCH targets when threshold is reached')
    s.add_argument('--min-batch', type=int, default=1, help='minimum number of waiting submitted MATCHes required to flush (default 1)')
    s.add_argument('--row-owner', help='optional owner string for CONTEXT table gating during integration')
    r = sub.add_parser('integrate')
    r.add_argument('--result', required=True)
    r.add_argument('--ladder-all', action='store_true')
    r.add_argument('--ladder-targets', help='legacy: file of TU/FN lines')
    r.add_argument('--ladder-run', help='read the ladder matches to integrate from this matching.db runs row (settings.targets)')
    r.add_argument('--no-queue', action='store_true')
    r.add_argument('--row-owner')
    r.add_argument('--include-sdk', action='append', default=[], metavar='TU/FN',
                   help='explicitly include a submitted SDK/library MATCH for this integration only')
    a = ap.parse_args()
    if a.cmd == 'list':
        print(json.dumps(candidates()))
        return 0
    if a.cmd == 'stage':
        summary = stage_targets(a.targets, default_draft=a.draft, jobs=a.jobs, flush=a.flush,
                                min_batch=a.min_batch, row_owner=a.row_owner, root=ROOT)
        print(json.dumps(summary, indent=1))
        return 0
    import match_ladder_integrate as integration
    import match_local
    result = dict(integrated=[], failed={}, commit=None)
    try:
        if a.ladder_all or a.ladder_targets or a.ladder_run:
            if a.ladder_run:
                import match_db
                listed = ((match_db.run_get(ROOT / 'try/matching', a.ladder_run) or {}).get('settings') or {}).get('targets')
                if not isinstance(listed, list) or not listed:
                    raise ValueError(f'run {a.ladder_run} has no targets in matching.db')
                only = {str(t).split()[0] for t in listed}
            else:
                only = {l.split()[0] for l in Path(a.ladder_targets).read_text().splitlines() if l.strip()} if a.ladder_targets else None
            paths = integration.states(ROOT)[:None if a.ladder_all else 1]
            if integration.candidates(ROOT, paths, only=only):
                step = integration.integrate(ROOT, paths, only)
                result['integrated'] += step['integrated']
                result['failed'].update(step['failed'])
                result['commit'] = step['commit'] or result['commit']
        if not a.no_queue:
            targets = candidates(include_sdk=set(a.include_sdk)) if a.include_sdk else candidates()
            missing = set(a.include_sdk) - set(targets)
            if missing:
                raise ValueError('explicitly included targets are not eligible submitted MATCHes: ' + ', '.join(sorted(missing)))
            if targets:
                step = integrate_queue(targets, row_owner=a.row_owner)
                result['integrated'] += step['integrated']
                result['failed'].update(step['failed'])
                result['commit'] = step['commit'] or result['commit']
    except (ValueError, OSError, RuntimeError) as error:
        result = dict(error=str(error)[-500:])
    match_local.save(a.result, result)
    print(json.dumps(result, indent=1))
    return 1 if 'error' in result else 0


if __name__ == '__main__':
    sys.exit(main())
