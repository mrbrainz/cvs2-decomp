"""Local dashboard plans and durable run funnels (R90/R91). No model dispatch here."""
from collections import Counter
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import re
import time

from atomic_write import write_atomic
import match_runs
import scratch_runs


def now():
    return datetime.now(timezone.utc).isoformat()


def read(path, default=None):
    if path is not None and Path(path).name == 'queue.json':  # R144: the queue is matching.db
        import match_db
        tasks = match_db.read_tasks(path)
        return {'version': 1, 'tasks': tasks} if tasks else default
    try:
        return json.loads(Path(path).read_text())
    except (OSError, ValueError, TypeError):
        return default


def save(path, data):
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    write_atomic(str(path), json.dumps(data, indent=2) + '\n')


def settings(data):
    preset = data.get('preset', 'baseline')
    if preset not in ('baseline', 'smart'):
        raise ValueError('Choose baseline or smart.')
    values = dict(preset=preset, count=data.get('count', 1), attempts=data.get('attempts', 1),
                  max_calls=data.get('max_calls', 10), repair_seconds=data.get('repair_seconds', 30),
                  repair_cpu_seconds=data.get('repair_cpu_seconds', 120))
    for key, low, high in (('count', 1, 100), ('attempts', 1, 10), ('max_calls', 0, 1000),
                           ('repair_seconds', 0, 120), ('repair_cpu_seconds', 0, 3600)):
        if type(values[key]) is not int or not low <= values[key] <= high:
            raise ValueError(f'{key} must be {low}–{high}.')
    policy = 'progress' if preset == 'smart' else data.get('policy', 'progress')
    if policy not in ('progress', 'baseline'):
        raise ValueError('Retries must be progress or baseline.')
    until = data.get('until', '')
    if not re.fullmatch(r'(?:[01]\d|2[0-3]):[0-5]\d', until):
        raise ValueError('Set a time limit HH:MM.')
    if type(data.get('commit', False)) is not bool:
        raise ValueError('Commit must be a checkbox value.')
    return dict(values, policy=policy, context='rich' if preset == 'smart' else 'baseline',
                until=until, commit=data.get('commit', False), backend='local-qwen14b',
                model='qwen2.5-coder:14b', temperature=0.2, num_ctx=16384, num_predict=2048,
                concurrency=1, repair_variants=12)


def seed_draft(task, root=None):
    seed = task.get('seed') or {}
    if task.get('status') == 'submitted':
        import match_db
        path = match_db.task_draft(Path(root or Path(__file__).resolve().parent.parent) / 'try/matching', task)
        result = re.fullmatch(r'diff=(\d+)', task.get('result') or '')
        if path and Path(path).is_file() and result and (seed.get('score') is None or int(result[1]) <= seed['score']):
            return path
    return seed.get('draft')


def smart_plan(root, data, candidates):
    """Read-only selection; filter before limiting and never reopen failed/foreign work."""
    from candidates import LIB
    import match_daemon as daemon
    import matching
    root = Path(root)
    options = settings(data)
    tasks = read(root / 'try/matching/queue.json', {'tasks': {}})['tasks']
    parked = daemon.parked_targets(root / 'try/matching')
    fingerprint = scratch_runs.fingerprint(root).get('inputs_sha256')
    selected, skipped = [], []
    ordered = list(dict.fromkeys(candidates))
    # Keep rank order inside each group, with fresh inputs ahead of submitted retries.
    ordered.sort(key=lambda t: tasks.get(t, {}).get('status') == 'submitted')
    for target in ordered:
        if len(selected) >= options['count']:
            break
        reason = None
        if not re.fullmatch(r'\w+/\w+', target):
            reason = 'invalid target'
        else:
            tu, fn = target.split('/')
            source = root / 'src' / (tu + '.c')
            asm = root / 'asm/nonmatchings' / (target + '.s')
            task = tasks.get(target)
            if LIB.match(tu) or tu == 'lobby' or tu in matching.SDK_TUS or matching.SDK_FN.match(fn):
                reason = 'library excluded'
            elif not source.is_file() or not re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', source.read_text()):
                reason = 'not remaining game asm'
            elif not asm.is_file() or asm.read_text().startswith('/* Handwritten function */'):
                reason = 'missing/handwritten asm'
            elif task and not (task.get('status') == 'available' or (task.get('status') == 'submitted' and task.get('result') != 'MATCH')):
                reason = 'queue ' + str(task.get('status'))
            elif task and task.get('status') == 'available' and task.get('owner'):
                reason = 'foreign owner'
            elif task and target in parked:
                default = root / 'try/am' / (fn + '.c')
                if fingerprint is None:
                    reason = 'cannot verify parked input fingerprint'
                else:
                    fp = daemon.target_fingerprint(target, [default if default.is_file() else None, seed_draft(task, root)],
                                                    context='rich', inputs=fingerprint)
                    if f'fp={fp}' in (parked[target].get('limitations') or ''):
                        reason = 'parked unchanged inputs'
        if reason:
            skipped.append(dict(target=target, reason=reason))
        else:
            selected.append(dict(target=target, seed=target not in tasks))
    return dict(schema='cvs2-local-plan-v1', options=options,
                targets=[row['target'] for row in selected],
                to_seed=[row['target'] for row in selected if row['seed']], skipped=skipped,
                stages=['seed missing targets', 'CPU preflight', 'Qwen with rich context/progress retries',
                        'repair retained best', 'worker/TU/full-byte/coverage gates'],
                limitations=['Until stops new stages/calls; in-flight model calls and validation drain.',
                             'CPU cap covers deferred repair; preflight and integration are separate.',
                             'Smart is opt-in; live paired quality comparison has not run.'])


def session_rows(root, manifest):
    """All committed JSONL records for this exact session; deduplicate resumed/replayed rows."""
    import match_db
    seen = set()
    for row in match_db.iter_attempts(Path(root) / 'try/matching'):
        if row.get('session') != manifest['session'] or row.get('owner') != manifest['owner'] or row.get('target') not in manifest['plan']['targets']:
            continue
        key = row.get('attempt_id') or hashlib.sha256(json.dumps(row, sort_keys=True).encode()).hexdigest()
        if key not in seen:
            seen.add(key)
            yield row


def funnel(root, manifest):
    rows = list(session_rows(root, manifest))
    plan = manifest['plan']
    calls = [r for r in rows if r.get('kind') == 'call']
    cpu = [r for r in rows if r.get('kind') == 'cpu']
    results = {r['target']: r for r in rows if r.get('kind') == 'result' and r.get('target')}
    numeric = lambda value: type(value) is int and value >= 0
    exact = {r['target'] for r in rows if r.get('kind') in ('cpu', 'call') and r.get('diff_after') == 0}
    exact |= {t for t, r in results.items() if r.get('outcome') in ('integrated', 'verified', 'submitted MATCH')}
    integrated = {t for t, r in results.items() if r.get('outcome') == 'integrated'}
    parked = {r['target'] for r in rows if r.get('kind') == 'park'}
    parked = {t for t in parked if results.get(t, {}).get('outcome') in (None, 'parked')}
    failed = {t for t, r in results.items() if r.get('outcome') in ('blocked', 'rejected', 'error')}
    closest = {}
    for row in rows:
        target, value = row.get('target'), row.get('diff_after')
        if row.get('kind') not in ('call', 'cpu', 'park') or not target or not numeric(value) or value == 0 or target in exact:
            continue
        if target not in closest or value < closest[target]['diff']:
            closest[target] = dict(target=target, diff=value, provenance=row.get('attempt_id'),
                                   stage=row.get('tier'), reason=match_runs.redact(row.get('limitations')))
    for target, item in closest.items():
        result = results.get(target, {})
        item['reason'] = match_runs.redact(result.get('limitations')) or item['reason']
    totals = dict(selected=len(plan['targets']), without_result=max(0, len(plan['targets'])-len(results)), seeded=len(manifest.get('seeded', [])),
                  skipped=len(plan['skipped']) + sum(r.get('outcome') == 'skipped' for r in results.values()),
                  finished=len(results), cpu_matches=len({r['target'] for r in cpu if r.get('tier') != 'cpu-repair' and r.get('diff_after') == 0}),
                  model_calls=len(calls), model_improvements=sum(numeric(r.get('diff_after')) and numeric(r.get('diff_before')) and r['diff_after'] < r['diff_before'] for r in calls),
                  repair_improvements=sum(numeric(r.get('diff_after')) and numeric(r.get('diff_before')) and r['diff_after'] < r['diff_before'] for r in cpu if r.get('tier') == 'cpu-repair'),
                  repair_matches=len({r['target'] for r in cpu if r.get('tier') == 'cpu-repair' and r.get('diff_after') == 0}),
                  exact_candidates=len(exact), integrations=len(integrated), parked=len(parked), failures=len(failed))
    if manifest.get('state') in ('failed', 'interrupted') and not failed:
        totals['run_failures'] = 1
    start = match_runs.parse_time(manifest.get('started'))
    end = match_runs.parse_time(manifest.get('finished')) or datetime.now(timezone.utc)
    elapsed = max(0, (end-start).total_seconds()) if start else None
    return dict(id=manifest['session'], state=manifest.get('state'), stop=match_runs.redact(manifest.get('stop')),
                error=match_runs.redact(manifest.get('error')), totals=totals, options=plan['options'],
                elapsed_s=round(elapsed, 1) if elapsed is not None else None,
                integrations_per_hour=len(integrated)*3600/elapsed if elapsed else None,
                calls_per_integration=len(calls)/len(integrated) if integrated else None,
                closest=sorted(closest.values(), key=lambda r: (r['diff'], r['target']))[:10],
                skips=plan['skipped'], comparison='unrun; smart remains opt-in')


def refresh(root, manifest_path):
    manifest = read(manifest_path)
    if not manifest:
        return None
    summary = funnel(root, manifest)
    save(Path(manifest_path).with_name('summary.json'), summary)
    try:  # R146: the history outlives the temp run folder
        import match_db
        match_db.runs_upsert(Path(root) / 'try/matching', 'qwen-' + str(manifest.get('session')), purpose='pipeline-qwen',
                             summary=summary)
    except Exception:  # noqa: BLE001 - history is best effort
        pass
    return summary


def execute(daemon, args, targets):
    """Called only by the local daemon; the existing queue/worker/gates own all changes."""
    path = Path(args.local_run_manifest)
    manifest = read(path)
    if not manifest or manifest['plan']['targets'] != targets or manifest['owner'] != args.owner:
        raise ValueError('Local run manifest does not match launch')
    if manifest['session'] != __import__('os').environ.get('MATCH_SESSION_ID'):
        raise ValueError('Local run session mismatch')
    args.local_deadline = manifest['deadline']
    manifest.update(state='running', started=now())
    save(path, manifest)
    try:
        for target in manifest['plan']['to_seed']:
            if args.until and time.time() >= manifest['deadline']:
                manifest.update(stop='until during seeding', state='completed')
                return
            daemon.matching('seed', target, env=dict(__import__('os').environ, MATCH_ROW_OWNER=args.row_owner or args.owner))
            manifest.setdefault('seeded', []).append(target)
            save(path, manifest)
        daemon.run_session(args, targets)
        manifest['stop'] = args.accounting.reason
        manifest['state'] = 'completed'
    except BaseException as error:
        manifest.update(state='interrupted' if isinstance(error, (KeyboardInterrupt, SystemExit)) else 'failed',
                        stop=type(error).__name__, error=str(error)[:1000])
        raise
    finally:
        manifest['finished'] = now()
        save(path, manifest)
        refresh(daemon.ROOT, path)
