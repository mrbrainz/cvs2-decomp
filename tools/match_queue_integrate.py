#!/usr/bin/env python3
"""Integrate queue MATCHes (status submitted, result MATCH) and ladder matches together (R153).

The dashboard's Integrate button used to see only ladder results. Daemon and supervisor runs leave their
MATCHes as `submitted` queue tasks; this module finds them and runs the existing daemon batch path
(matching.py integrate-batch -> path-limited commit -> finish), so one button covers both.

  match_queue_integrate.py list                       JSON list of integrable queue targets
  match_queue_integrate.py integrate --result PATH [--ladder-all | --ladder-targets FILE] [--no-queue]
        ladder integration first (when requested), then the queue MATCHes; writes
        {integrated:[...], commit, failed:{target: reason}} or {error}
"""
import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))

SQL = ("SELECT target, json_extract(extra_json,'$.draft_sha256'), integration_failed_json FROM targets WHERE queued=1 AND status='submitted' AND parked_reason IS NULL "
       "AND json_extract(extra_json,'$.result')='MATCH' ORDER BY target")
OWNER = 'dashboard-integrate'


def candidates(root=ROOT):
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
        if LIB.match(tu) or tu in matching.SDK_TUS or matching.SDK_FN.match(fn) or re.match(r'_?sce', fn):
            continue
        if failed:  # a draft integration already rejected is retried only once it or its TU source changes
            try:
                if json.loads(failed).get('key') == integration.fingerprint(root, target, draft_sha):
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
    r = sub.add_parser('integrate')
    r.add_argument('--result', required=True)
    r.add_argument('--ladder-all', action='store_true')
    r.add_argument('--ladder-targets', help='legacy: file of TU/FN lines')
    r.add_argument('--ladder-run', help='read the ladder matches to integrate from this matching.db runs row (settings.targets)')
    r.add_argument('--no-queue', action='store_true')
    r.add_argument('--row-owner')
    a = ap.parse_args()
    if a.cmd == 'list':
        print(json.dumps(candidates()))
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
            targets = candidates()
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
