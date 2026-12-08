#!/usr/bin/env python3
"""Target planning for the native run controller (R149).

The Rust controller owns HTTP guards, token, spend and row-ownership checks, the file lock, child
processes and run records. Which functions a run should take is matching-domain logic that lives in
tools/ (match_local, match_daemon, candidates, match_ladder_integrate); this helper exposes exactly that
selection by calling the same functions the Python dashboard uses.

Usage: control_helper.py ROOT OP   (JSON request on stdin, one JSON object on stdout)
Errors the user caused (ValueError, OSError, TypeError, KeyError, timeout) are {"error": text}; anything else exits non-zero.
"""
import json
import os
import secrets
import sys
from pathlib import Path

root = Path(sys.argv[1]).resolve()
op = sys.argv[2]
sys.path.insert(0, str(root / 'tools'))
req = json.loads(sys.stdin.read() or '{}')

import match_dashboard_cvs2 as cvs2  # noqa: E402
import match_db  # noqa: E402
import match_local  # noqa: E402


def adapter():
    a = cvs2.Cvs2Adapter.__new__(cvs2.Cvs2Adapter)  # selection only: no restore / waiter threads
    a.root, a.store = root, root / 'try/matching'
    return a


def folder(a):
    f = a.pipeline_folder(secrets.token_hex(8))
    return f


def main():
    a = adapter()
    if op == 'ladder-targets':
        return dict(tiers=cvs2.ladder_steps(req['data'], req['llm']), targets=a.ladder_targets(req['data'], req['max_diff']))
    if op == 'ladder-prepare':
        tiers = cvs2.ladder_steps(req['data'], req['llm'])
        targets = a.ladder_targets(req['data'], req['max_diff'])
        f = folder(a)
        return dict(targets=targets, tiers=tiers, folder=str(f), run_id=f.name)
    if op == 'qwen-plan':
        return dict(plan=a.local_plan(req['data']))
    if op == 'qwen-prepare':
        import match_daemon
        data = req['data']
        options = match_local.settings(data)
        plan = a.local_plan(data)
        targets = plan['targets']
        if not targets:
            raise ValueError('No eligible targets. ' + '; '.join(r['reason'] for r in plan['skipped'][:5]))
        f = folder(a)
        owner = 'dashboard-local-' + f.name.rsplit('-', 1)[1]
        session = secrets.token_hex(16)
        manifest_path = f / 'run.json'
        manifest = dict(schema='cvs2-local-run-v1', session=session, owner=owner, state='launching',
                        started=match_local.now(), plan=plan, seeded=[],
                        deadline=match_daemon.until_ts(options['until']),
                        source=match_local.scratch_runs.fingerprint(root) if (root / '.git').exists() else {})
        match_local.save(manifest_path, manifest)
        row_owner = req.get('row_authority') or owner
        run_id = 'qwen-' + session
        # the daemon reads its targets from this row (R156); the app rewrites it with the full settings after spawn
        match_db.runs_upsert(root / 'try/matching', run_id, purpose='pipeline-qwen', owner=owner, status='launching',
                             started_at=manifest['started'], settings=dict(targets=targets, folder=str(f), mode='qwen'))
        args = ['python3', 'tools/match_daemon.py', 'run', '--backend', 'local-qwen14b',
                '--run', run_id, '--attempts', str(options['attempts']), '--until', options['until'],
                '--retry-submitted', '--owner', owner, '--row-owner', row_owner,
                '--retry-policy', options['policy'], '--prompt-context', options['context'],
                '--max-calls', str(options['max_calls']), '--repair-seconds', str(options['repair_seconds']),
                '--repair-cpu-seconds', str(options['repair_cpu_seconds']), '--repair-variants', '12',
                '--local-run-manifest', str(manifest_path)]
        if options['commit']:
            args.append('--commit')
        return dict(plan=plan, targets=targets, options=options, folder=str(f), manifest=str(manifest_path),
                    owner=owner, session=session, run_id=run_id, started=manifest['started'], args=args)
    if op == 'gatefix-list':
        import match_gate_fix
        return match_gate_fix.listing(req.get('limit'))
    if op == 'gatefix-fix':
        import match_gate_fix
        return match_gate_fix.fix_one(req['target'])
    if op == 'qwen-fail':
        m = match_local.read(req['manifest'], {})
        m.update(state='failed', finished=match_local.now(), stop='launch failed', error=req.get('error', '')[:500])
        match_local.save(req['manifest'], m)
        return dict(ok=True)
    if op == 'qwen-finish':
        a.local_manifest = Path(req['manifest'])
        a.local_run_id = req['run_id']
        a.local_child = None
        owner = req['owner']
        try:
            tasks = match_db.read_tasks(root / 'try/matching')
            for target, task in tasks.items():
                if task.get('owner') != owner or task.get('status') not in {'claimed', 'running'}:
                    continue
                pid = task.get('worker_pid')
                if pid:
                    try:
                        os.kill(pid, 0)
                        continue  # a surviving worker must drain before recovery
                    except ProcessLookupError:
                        pass
                cvs2.run(root, 'python3', 'tools/matching.py', 'recover', target,
                         '--expected-owner', owner, '--force', '--reason', 'dashboard child confirmed stopped')
        except (OSError, ValueError, KeyError):
            pass
        summary = a.local_summary()
        return dict(state=(summary or {}).get('state'))
    if op == 'qwen-summary':
        a.local_manifest = Path(req['manifest'])
        a.local_run_id = req.get('run_id')
        a.local_child = None
        a.local_log = None
        return dict(summary=a.local_summary(), result=a.local_run_result())
    if op == 'pending':
        import match_ladder_integrate as integration
        paths = a.ladder_states()
        only = set(req.get('only') or [])
        needs = {}
        pending = integration.candidates(root, paths, only=only)
        pending_all = integration.candidates(root, paths, needs)
        import match_queue_integrate as queue_integrate
        queued = len(queue_integrate.candidates(root))
        return dict(pending=len(pending) + queued, pending_all=len(pending_all) + queued, paths=len(paths))
    if op == 'round-stats':
        import match_ladder
        a.ladder_target_set = set(req.get('targets') or [])
        a.ladder_settings = {}
        state = a.ladder_records()
        rep = match_ladder.report(state) if state else {}
        return dict(calls=rep.get('llm_calls', rep.get('codex_calls', 0)), limit=a.ladder_round_limit())
    raise ValueError('unknown op ' + op)


try:
    print(json.dumps(main()))
except (ValueError, OSError, TypeError, KeyError, cvs2.subprocess.TimeoutExpired) as error:
    print(json.dumps(dict(error=cvs2.redact(str(error))[:500])))
