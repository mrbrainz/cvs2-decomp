#!/usr/bin/env python3
"""Worker and run activity for the dashboard (R30). Read-only; never dispatches or recovers.

States are taken from recorded events only:
  active       active queue task with a heartbeat younger than STALE seconds
  integrating  task in integrating/verified (build gates or awaiting commit)
  stale        active task whose heartbeat is older than STALE (process may still be alive)
  unknown      active task without a heartbeat, or a supervisor run without a final record
  stopped      supervisor run with summary.json or a final "done:" log line
  idle         no active queue tasks
Heartbeat age never establishes process death. Claim tokens, worker logs, draft
paths and raw manifests are not returned; local paths in reasons are redacted.
"""
from datetime import datetime, timezone
import match_phase
import json
from pathlib import Path
import re

from match_telemetry import kind

STALE = 120
ACTIVE = ('claimed', 'running', 'integrating', 'verified')
GATES = ('claimed', 'submitted', 'verified', 'integrated')
RUN_DIR = re.compile(r'\d{8}-\d{6}(?:-\d+)?')
PATH = re.compile(r'(?:~|/(?:Users|private|tmp|var|home|Volumes|opt))/.*?(?=;|, |\)|\n|$)')
_cache = {}


def redact(text):
    return PATH.sub('[path]', text) if isinstance(text, str) else text


def parse_time(value):
    try:
        t = datetime.fromisoformat(value)
        return t if t.tzinfo else t.replace(tzinfo=timezone.utc)
    except (TypeError, ValueError):
        return None


SWARM_OWNER = re.compile(r'^swarm-(.+)-w(\d+)$')


def swarm_current(tasks):
    """R233: the target each swarm worker is on: its running claim, else its claim with the latest heartbeat
    (first in queue order on a tie). Other claims of that owner are queued, not workers."""
    best = {}
    for i, t in enumerate(tasks):
        owner = t.get('owner') or ''
        if t.get('status') not in ('claimed', 'running') or not SWARM_OWNER.match(owner):
            continue
        key = (t['status'] == 'running', t.get('heartbeat') or '', -i)
        if owner not in best or key > best[owner][0]:
            best[owner] = (key, t['target'])
    return {owner: target for owner, (_, target) in best.items()}


def workers(tasks, now):
    """One row per active queue task (the queue records one owner per claimed target); R233: a swarm worker's
    queued claims are left out (one row per swarm worker, its current target)."""
    out = []
    current = swarm_current(tasks)
    for t in tasks:
        if t.get('status') not in ACTIVE:
            continue
        owner = t.get('owner') or ''
        if SWARM_OWNER.match(owner) and t.get('status') in ('claimed', 'running') and current.get(owner) != t['target']:
            continue
        claimed = next((h.get('time') for h in reversed(t.get('history', [])) if h.get('event') == 'claimed'), None)
        started, beat = parse_time(claimed), parse_time(t.get('heartbeat'))
        age = (now - beat).total_seconds() if beat else None
        state = ('integrating' if t['status'] in ('integrating', 'verified') else
                 'unknown' if age is None else 'stale' if age > STALE else 'active')
        last = next((h for h in reversed(t.get('history', [])) if h.get('event') != 'claimed'), None)
        out.append(dict(target=t['target'], owner=t.get('owner'), status=t['status'], state=state,
                        elapsed_s=round((now - started).total_seconds()) if started else None,
                        heartbeat_age_s=round(age) if age is not None else None,
                        last_event=last.get('event') if last else None, result=t.get('result'),
                        phase=match_phase.clean(t.get('phase'))))
    return out


def supervisor_runs(root, limit=20):
    """Newest supervisor runs from try/matching/supervisor/<run>/ (summary.json or log tail)."""
    base = root / 'try/matching/supervisor'
    try:
        dirs = sorted((d for d in base.iterdir() if d.is_dir() and RUN_DIR.fullmatch(d.name)), reverse=True)[:limit]
    except OSError:
        return []
    out = []
    for d in dirs:
        summary, log = d / 'summary.json', d / 'supervisor.log'
        stamp = tuple(p.stat().st_mtime_ns if p.exists() else None for p in (summary, log))
        if _cache.get(d, (None,))[0] != stamp:
            _cache[d] = (stamp, read_run(d, summary, log))
        out.append(_cache[d][1])
    return out


def read_run(d, summary, log):
    run = dict(run=d.name, kind='supervisor', state='unknown', stop=None, seconds=None, accepted=None,
               targets=[], models=[], tokens=None, log_age_s=None, record='none')
    try:
        tail = log.read_bytes()[-4096:].decode(errors='replace').splitlines()
        done = next((l for l in reversed(tail) if ' done: ' in l), None)
        run['log_age_s'] = round(datetime.now(timezone.utc).timestamp() - log.stat().st_mtime)
        if done:
            run.update(state='stopped', record='log', stop=redact(done.split('stop: ', 1)[-1].split('; logs ')[0]))
    except OSError:
        pass
    try:
        s = json.loads(summary.read_text())
        run.update(state='stopped', record='summary', stop=redact(s.get('stop')) or 'rounds complete',
                   seconds=s.get('seconds'), accepted=len(s.get('accepted') or []),
                   targets=[dict(target=t.get('target'), result=t.get('result'), model=t.get('model'),
                                 summary=redact(t.get('summary'))) for t in s.get('targets') or []],
                   models=sorted({str(p.get('worker_model') or p.get('model')) for p in s.get('processes') or []}),
                   tokens=s.get('codex_reported_tokens') if s.get('codex_usage_complete') else None)
    except (OSError, ValueError, AttributeError, TypeError):
        pass
    if run['state'] == 'unknown' and run['log_age_s'] is not None and run['log_age_s'] <= STALE:
        run['state'] = 'active'  # log written recently; still not proof the process is alive
    return run


LEGACY_RUN_GAP_S = 600  # R55: pre-session rows of one owner, split at gaps longer than this


def invocation_keys(rows):
    """R55: R29 run_ids are per target. Group them into daemon invocations by the
    R55 session id, else (older rows) by owner and time, split at LEGACY_RUN_GAP_S."""
    keys, last = {}, {}  # last: owner -> (group key, latest row time in that group)
    for r in sorted((r for r in rows if r.get('run_id')), key=lambda r: r.get('time') or ''):
        rid, owner, t = r['run_id'], r.get('owner'), r.get('time') or ''
        if rid not in keys:
            prev = last.get(owner)
            try:
                gap = (datetime.fromisoformat(t) - datetime.fromisoformat(prev[1])).total_seconds() if prev else None
            except ValueError:
                gap = None
            keys[rid] = r.get('session') or (prev[0] if gap is not None and gap <= LEGACY_RUN_GAP_S else rid)
        if not r.get('session'):
            last[owner] = (keys[rid], t)
    return keys


def daemon_runs(rows, limit=20):
    """Daemon invocations (R55 session, else owner/time groups of R29 run_ids); their stop
    reasons go to stdout, so are unknown here."""
    runs, keys = {}, invocation_keys(rows)
    for r in rows:
        rid = r.get('run_id')
        if not rid or kind(r) not in ('call', 'cpu', 'summary', 'park') or r.get('tier') == 'permuter':
            continue  # R73: permute_batch rows are shown by permuter_runs
        key = keys.get(rid, rid)
        x = runs.setdefault(key, dict(run=key, kind='daemon', owner=r.get('owner'), first=r.get('time'),
                                      last=r.get('time'), targets=set(), tiers=set(), models=set(), run_ids=set(),
                                      last_outcome=None, parked=None, state='unknown', stop=None,
                                      cost_usd=0.0, known_cost=0, unknown_cost=0, matched=set()))
        x['first'] = min(x['first'] or r.get('time') or '', r.get('time') or x['first'] or '')
        x['last'] = max(x['last'] or '', r.get('time') or '')
        x['run_ids'].add(rid)
        x['targets'].add(r.get('target'))
        if kind(r) in ('call', 'cpu'):  # R55: invocation totals from scored records only
            c = r.get('cost_usd')
            if type(c) in (int, float) and c >= 0:
                x['cost_usd'] += c
                x['known_cost'] += 1
            else:
                x['unknown_cost'] += 1
            if r.get('diff_after') in (0, 'MATCH'):
                x['matched'].add(r.get('target'))
        if r.get('tier'):
            x['tiers'].add(str(r['tier']))
        if r.get('model'):
            x['models'].add(str(r['model']))
        x['last_outcome'] = r.get('outcome')
        if kind(r) == 'park':
            x['parked'] = redact(r.get('limitations'))
    out = sorted(runs.values(), key=lambda x: x['last'] or '', reverse=True)[:limit]
    for x in out:
        x.update(targets=sorted(t for t in x['targets'] if t), tiers=sorted(x['tiers']), models=sorted(x['models']), run_ids=sorted(x['run_ids']),
                 candidate_matches=len(x.pop('matched')), cost_usd=round(x['cost_usd'], 6))
    return out


def parked(rows):
    """Latest parking per target, cleared by a later MATCH (same rule as match_daemon parked)."""
    out = {}
    for r in rows:
        t = r.get('target')
        if kind(r) == 'park':
            out[t] = dict(target=t, time=r.get('time'), reason=redact(r.get('limitations')))
        elif r.get('diff_after') in (0, 'MATCH'):
            out.pop(t, None)
    return sorted(out.values(), key=lambda x: x['time'] or '', reverse=True)


def gates(history):
    """Candidate-to-integration stages of the latest claim cycle (from the last
    `claimed` event), with the commit; earlier cycles are counted, not shown."""
    claims = [i for i, h in enumerate(history) if h.get('event') == 'claimed']
    seen = {}
    for h in history[claims[-1] if claims else 0:]:
        e = 'integrated' if h.get('event') == 'hand-integrated' else h.get('event')
        if e in GATES and e not in seen:
            seen[e] = dict(stage=e, time=h.get('time'), commit=h.get('commit'))
    return [seen.get(g, dict(stage=g, time=None, commit=None)) for g in GATES]


def cycles(history):
    return sum(1 for h in history if h.get('event') == 'claimed')


def permuter_runs(root, limit=10):
    """R73/R146: permute_batch runs from the matching.db runs table: status, process
    liveness and the batch summary lines. Per-function scores also reach attempts.jsonl."""
    import os
    import match_db
    out = []
    for row in match_db.runs_list(Path(root) / 'try/matching', purpose='permuter-batch', limit=limit):
        m = dict(row.get('summary') or {})
        settings = row.get('settings') or m.get('settings') or {}
        status = row.get('status') or m.get('status')
        alive = None
        pid = row.get('pid')
        if type(pid) is int:
            try:
                os.kill(pid, 0)
                alive = True
            except ProcessLookupError:
                alive = False
            except OSError:
                alive = None
        state = ('active' if alive else 'unknown' if alive is None else 'stopped') if status == 'running' else \
                'stopped' if status in ('completed', 'failed', 'interrupted') else 'unknown'
        lines = [l.split() for l in m.get('results') or [] if l.strip()] if 'results' in m else None
        results = None if lines is None else [dict(target=l[0], result=l[1] if len(l) > 1 else 'unknown') for l in lines]
        out.append(dict(run=row['run_id'], kind='permuter', state=state, status=status, first=row.get('started_at'),
                        last=m.get('updated') or row.get('finished_at'), total=settings.get('total'),
                        started=None if results is None else len(results),
                        finished=None if results is None else len(results),
                        matches=None if results is None else sum(r['result'] == 'MATCH' for r in results),
                        time_s=settings.get('time'), results=(results or [])[-12:]))
    return out


def _score(value):
    if value in (0, 'MATCH'):
        return 0
    if isinstance(value, int) and not isinstance(value, bool):
        return value
    m = re.fullmatch(r'diff=(\d+)', str(value))
    return int(m.group(1)) if m else None


def _done_result(task, recorded):
    """Final per-target result: the run's RESULT line when recorded, else the queue task."""
    if recorded:
        return recorded.get('result'), recorded.get('diff')
    if task is None:
        return None, None
    value = _score(task.get('result'))
    if task.get('status') == 'blocked' and value is None:
        return 'blocked', None
    if value == 0:
        return 'MATCH', 0
    return ('diff', value) if value is not None else (None, None)


def swarm_runs(root, tasks, rows, now, limit=10):
    """R233: swarm runs (match_swarm.py runs rows, purpose 'swarm', plus live swarm-TAG-wN owners without a row) as
    worker lanes: current (running / latest heartbeat), queued (other claims of the worker), done (the rest, with
    result, attempts and scores). Scores are TU-context tucmp attempts (kind 'tucmp', R232) when recorded, else the
    worker's `matching.py run` diffs, labelled by scores_source."""
    import match_db
    by_target = {t['target']: t for t in tasks}
    current = swarm_current(tasks)
    owned = {}
    for t in tasks:
        m = SWARM_OWNER.match(t.get('owner') or '')
        if m and t.get('status') in ('claimed', 'running'):
            owned.setdefault(m.group(1), {}).setdefault(m.group(2), []).append(t['target'])
    records = {}
    for r in rows:
        owner, target = r.get('owner') or '', r.get('target')
        if target and SWARM_OWNER.match(owner) and r.get('kind') in ('tucmp', 'summary'):
            records.setdefault((owner, target), []).append(r)
    runs = [dict(row, tag=(row.get('settings') or {}).get('tag') or row['run_id'].removeprefix('swarm-'))
            for row in match_db.runs_list(Path(root) / 'try/matching', purpose='swarm', limit=limit)]
    known = {r['tag'] for r in runs}
    for tag in sorted(set(owned) - known):  # a live run the orchestrator did not open with match_swarm.py start
        runs.insert(0, dict(run_id='swarm-' + tag, tag=tag, status=None, settings={}, summary=None,
                            started_at=None, finished_at=None, stop_reason=None))
    out = []
    for row in runs:
        tag, settings, summary = row['tag'], row.get('settings') or {}, row.get('summary') or {}
        results = summary.get('results') or {}
        lanes_in = {str(w): list(ts) for w, ts in (settings.get('groups') or {}).items()}
        for w, ts in owned.get(tag, {}).items():
            lane = lanes_in.setdefault(w, [])
            lane += [t for t in ts if t not in lane]
        lanes, live = [], False
        for w in sorted(lanes_in, key=lambda x: (len(x), x)):
            owner = f'swarm-{tag}-w{w}'
            cur, beat_age, items = None, None, []
            for target in lanes_in[w]:
                task = by_target.get(target)
                mine = task is not None and task.get('owner') == owner and task.get('status') in ('claimed', 'running')
                state = ('current' if current.get(owner) == target else 'queued') if mine else 'done'
                if state == 'current':
                    cur = target
                    beat = parse_time(task.get('heartbeat'))
                    beat_age = round((now - beat).total_seconds()) if beat else None
                recs = records.get((owner, target), [])
                tucmp = [_score(r.get('diff_after')) for r in recs if r.get('kind') == 'tucmp']
                run = [_score(r.get('diff_after')) for r in recs if r.get('kind') == 'summary']
                tucmp, run = [x for x in tucmp if x is not None], [x for x in run if x is not None]
                scores, source = (tucmp, 'tucmp') if tucmp else (run, 'run') if run else ([], None)
                recorded = results.get(target)
                result, diff = _done_result(task, recorded) if state == 'done' else (None, None)
                attempts = recorded.get('attempts') if recorded and recorded.get('attempts') is not None else \
                    len([r for r in recs if r.get('kind') == 'summary'])
                items.append(dict(target=target, state=state, status=task.get('status') if task else None,
                                  result=result, diff=diff, attempts=attempts, scores=scores[-40:], scores_source=source))
            cur_state = None
            if cur is not None:
                cur_state = 'unknown' if beat_age is None else 'stale' if beat_age > STALE else 'active'
                live = live or cur_state == 'active'
            lanes.append(dict(worker='w' + w, owner=owner, current=cur, current_state=cur_state,
                              heartbeat_age_s=beat_age, targets=items))
        every = [i for lane in lanes for i in lane['targets']]
        status = row.get('status')
        state = 'active' if live else 'stopped' if status in ('completed', 'failed', 'interrupted') else 'unknown'
        integrated = summary.get('integrated')
        if integrated is None:
            integrated = sum(by_target.get(i['target'], {}).get('status') == 'integrated' for i in every)
        staged = summary.get('staged')
        if staged is None:
            staged = sum(i['result'] == 'MATCH' for i in every)
        out.append(dict(run=row['run_id'], kind='swarm', tag=tag, state=state, status=status,
                        band=settings.get('band'), model=settings.get('model'), first=row.get('started_at'),
                        last=row.get('finished_at'), stop=row.get('stop_reason'), total=len(every),
                        done=sum(i['state'] == 'done' for i in every), staged=staged, integrated=integrated,
                        prep_commits=summary.get('prep_commits'), include_asm=summary.get('include_asm'),
                        tokens=summary.get('tokens'), lanes=lanes))
    return out


def activity(root, tasks, rows, now=None):
    now = now or datetime.now(timezone.utc)
    w = workers(tasks, now)
    sup = supervisor_runs(root)
    return dict(state='active' if w else 'idle', workers=w, supervisor_runs=sup,
                daemon_runs=daemon_runs(rows), permuter_runs=permuter_runs(root), swarm_runs=swarm_runs(root, tasks, rows, now),
                parked=parked(rows), stale_after_s=STALE)
