#!/usr/bin/env python3
"""R45: CVS2 legacy dashboard payloads -> portable contract 1.0 records.

Pure mapping over the sanitized legacy snapshot/detail (tools/match_dashboard_cvs2.py);
no file, git or network access of its own. Every record is built from an allowlist,
then checked with tools/match_dashboard_contract.validate by the caller."""
from datetime import datetime, timezone
import hashlib

from match_dashboard_contract import VERSION

PROJECT_ID = 'cvs2'
TIMEZONE = 'Europe/London'
WORKFLOW = {'pending': 'queued', 'claimed': 'working', 'running': 'working', 'submitted': 'submitted',
            'verified': 'verifying', 'integrating': 'integrating', 'integrated': 'integrated',
            'blocked': 'blocked', 'excluded': 'excluded', 'parked': 'parked'}
ATTEMPT_KINDS = ('call', 'cpu', 'summary')
QUEUE_SOURCE = 'try/matching queue and attempt log (read-only)'


def now():
    return datetime.now(timezone.utc).isoformat()


def meta(source, measured_at=None, revision=None, limitations=(), stale_after_s=None):
    out = dict(source=source, measured_at=measured_at, revision=revision,
               freshness='unknown', limitations=list(limitations))
    if stale_after_s is not None:
        out['stale_after_s'] = stale_after_s
    return out


def count(value, reason='Not recorded'):
    if type(value) is int and value >= 0:
        return dict(state='available', value=value)
    return dict(state='unknown', value=None, reason=reason)


def amount(value, reason='Not recorded'):
    if type(value) in (int, float) and value >= 0 and value == value and value != float('inf'):
        return dict(state='available', value=value)
    return dict(state='unknown', value=None, reason=reason)


def text(value, limit=1000):
    return value[:limit] if isinstance(value, str) and value else None


def target_id(target):
    return f'{PROJECT_ID}:{target}'


def opaque(*parts):
    return hashlib.sha256('\0'.join(str(p) for p in parts).encode()).hexdigest()[:24]


def line_diff(value, provenance):
    return dict(kind='line_diff', unit='lines', direction='lower', value=count(value, 'No scored attempt'),
                meaning='Differing lines from the CVS2 function comparator; 0 is a candidate match, not integration',
                tool='tools/cmpfn.py line comparator', provenance=provenance)


def panel(items, provenance, total=None, truncated=None):
    out = dict(state='available', items=items, provenance=provenance)
    if total is not None:
        out['total'] = count(total)
    if truncated is not None:
        out['truncated'] = truncated
    return out


def missing(state, reason, provenance):
    return dict(state=state, items=None, reason=reason, provenance=provenance)


def project(progress):
    inventory = (progress or {}).get('project') or {}
    return dict(id=PROJECT_ID, name='Capcom vs. SNK 2', platform='PlayStation 2',
                revision=text(inventory.get('revision')), timezone=TIMEZONE, links=[])


def progress_panel(progress):
    inventory = (progress or {}).get('project')
    if not inventory:
        return missing('unavailable', 'Source/ELF inventory unavailable (missing build or config)',
                       meta('ELF symbols and source INCLUDE_ASM scan'))
    provenance = meta('ELF STT_FUNC symbols and source INCLUDE_ASM scan', text(inventory.get('scanned')),
                      text(inventory.get('revision')),
                      ['Source state only: no INCLUDE_ASM is not a fresh byte-equality check',
                       'Scope totals use config/cvs2.yaml per-TU counts; ELF symbol counts can differ'])
    scopes = []
    for scope, label, meaning in (('game', 'Game code', 'Game translation units'),
                                  ('library', 'Libraries', 'SDK and middleware translation units')):
        data = inventory.get(scope) or {}
        scopes.append(dict(id=scope, label=label, meaning=meaning, metrics=[dict(
            id='implemented-functions', label='Functions in C', unit='functions',
            value=count(data.get('matched'), 'Scope inventory not scanned'),
            denominator=count(data.get('functions'), 'Scope inventory not scanned'),
            meaning='Functions without INCLUDE_ASM in source (matching build is the project gate)',
            provenance=provenance)]))
    return panel(scopes, provenance)


def target(task, progress_provenance):
    name = task['target']
    unit, _, function = name.partition('/')
    provenance = meta(QUEUE_SOURCE, text(task.get('heartbeat')))
    evidence = []
    if task.get('best') == 0 or task.get('score') == 0:
        evidence.append(dict(id=opaque(name, 'candidate'), level='candidate', result='passed', target_id=target_id(name),
                             provenance=meta(QUEUE_SOURCE, limitations=['Comparator result recorded by a worker'])))
    if task.get('status') == 'integrated' and task.get('commit'):
        evidence.append(dict(id=opaque(name, 'integration', task['commit']), level='integration', result='passed',
                             target_id=target_id(name), commit=task['commit'],
                             provenance=meta(QUEUE_SOURCE, limitations=['Queue integration record; commit ancestry not rechecked'])))
    workflow = dict(state=WORKFLOW.get(task.get('status'), 'unknown'))
    if task.get('owner'):
        workflow['owner'] = task['owner']
    if (task.get('phase') or {}).get('stage'):
        workflow['phase'] = task['phase']['stage']
    scores = [line_diff(task.get('latest') if task.get('latest') is not None else task.get('score'), provenance)]
    return dict(id=target_id(name), name=function or name, source_unit=unit or None,
                source=dict(state='unknown', provenance=meta(
                    QUEUE_SOURCE, limitations=['Queue records workflow, not current source state'])),
                workflow=workflow, evidence=evidence, scores=scores)


def attempt(row, _index):
    name = row.get('target')
    if not isinstance(name, str) or row.get('kind') not in (*ATTEMPT_KINDS, 'park'):
        return None  # incomplete records are not attempts
    provenance = meta(QUEUE_SOURCE, text(row.get('time')), limitations=[row['limitations']] if text(row.get('limitations'), 1000) else [])
    out = dict(id=opaque(row.get('attempt_id'), name, row.get('time'), row['kind'], row.get('tier'), row.get('model')),
               target_id=target_id(name), kind=row['kind'] if row['kind'] in ATTEMPT_KINDS else 'other', time=text(row.get('time')),
               scores=[line_diff(score(row.get('diff_after')), provenance)], provenance=provenance)
    for key in ('run_id', 'outcome', 'model', 'tier'):
        if text(row.get(key)):
            out[key] = text(row[key])
    if text(row.get('owner')):
        out['worker_id'] = row['owner']
    out['cost'] = dict(currency='USD', amount=amount(row.get('cost_usd'), 'Cost not reported'))
    if row.get('wall_s') is not None:
        out['duration_s'] = amount(row.get('wall_s'))
    for key in ('tokens_in', 'tokens_out'):
        if row.get(key) is not None:
            out[key] = count(row.get(key))
    return out


def score(value):
    from match_dashboard_cvs2 import score as legacy
    return legacy(value)


def attempts_panel(rows, total, windowed):
    items, seen = [], set()
    for i, row in enumerate(rows):
        record = attempt(row, i)
        if record:  # attempt_id is per run, so IDs hash the row; exact repeats get a suffix
            base, n = record['id'], 1
            while record['id'] in seen:
                n += 1
                record['id'] = f'{base}-{n}'
            seen.add(record['id'])
            items.append(record)
    limitations = ['Newest 200 attempt records; summaries are not extra calls']
    if windowed:
        limitations.append('Attempt log read through a bounded window')
    return panel(items, meta(QUEUE_SOURCE, limitations=limitations), total=total, truncated=total > len(items))


def runs_panel(activity):
    if activity is None:
        return missing('unavailable', 'Run activity unreadable', meta(QUEUE_SOURCE))
    items = []
    for r in activity.get('daemon_runs') or []:
        items.append(dict(id=r['run'], kind='daemon', state=r.get('state') if r.get('state') in ('active', 'stopped') else 'unknown',
                          started_at=r.get('first'), ended_at=None,
                          target_ids=[target_id(t) for t in r.get('targets') or []],
                          provenance=meta(QUEUE_SOURCE, r.get('last'), limitations=['Daemon runs grouped by invocation (R55 session, else owner within 10 min) from attempts'])))
    for r in activity.get('permuter_runs') or []:  # R73
        items.append(dict(id=str(r['run']), kind='permuter', state=r.get('state') if r.get('state') in ('active', 'stopped') else 'unknown',
                          started_at=r.get('first'), ended_at=None,
                          target_ids=[target_id(x['target']) for x in r.get('results') or [] if '/' in str(x.get('target'))],
                          provenance=meta('try/runs permuter-batch manifests (read-only)', r.get('last'),
                                          limitations=['Results from the batch summary file; per-function rows also in attempts'])))
    for r in activity.get('supervisor_runs') or []:
        record = dict(id=str(r['run']), kind='supervisor', state=r.get('state') if r.get('state') in ('active', 'stopped') else 'unknown',
                      target_ids=[target_id(t['target']) for t in r.get('targets') or [] if t.get('target')],
                      provenance=meta('try/matching supervisor summaries (read-only)'))
        if text(r.get('stop')):
            record['stop_reason'] = r['stop'][:1000]
        items.append(record)
    return panel(items, meta(QUEUE_SOURCE, limitations=['Latest daemon and supervisor runs only']))


def workers_panel(activity):
    if activity is None:
        return missing('unavailable', 'Run activity unreadable', meta(QUEUE_SOURCE))
    states = {'active': 'active', 'stale': 'stale', 'integrating': 'active'}
    items = [dict(id=opaque('worker', w['target'], w.get('owner')), state=states.get(w.get('state'), 'unknown'),
                  target_id=target_id(w['target']), **({'owner': w['owner']} if text(w.get('owner')) else {}),
                  workflow=dict(state=WORKFLOW.get(w.get('status'), 'unknown')),
                  provenance=meta(QUEUE_SOURCE, limitations=['Heartbeat age does not prove a process stopped'],
                                  stale_after_s=activity.get('stale_after_s')))
             for w in activity.get('workers') or []]
    return panel(items, meta(QUEUE_SOURCE, limitations=['One worker per claimed queue target']))


def events_panel(events):
    items, seen = [], set()
    for e in reversed(events):  # legacy is newest first; contract is oldest first
        record = dict(id=opaque(e.get('target'), e.get('event'), e.get('time'), e.get('commit')),
                      kind=text(e.get('event')) or 'unknown', time=text(e.get('time')),
                      target_id=target_id(e['target']), provenance=meta(QUEUE_SOURCE, text(e.get('time'))))
        if text(e.get('commit')):
            record['commit'] = e['commit']
        if text(e.get('reason')):
            record['message'] = e['reason'][:1000]
        if record['id'] not in seen:
            seen.add(record['id'])
            items.append(record)
    return panel(items, meta(QUEUE_SOURCE, limitations=['Newest 100 queue events']))


def envelope(kind, progress, panels, **extra):
    doc = dict(contract_version=VERSION, kind=kind, generated_at=now(), project=project(progress),
               capabilities={k: v['state'] for k, v in panels.items()}, panels=panels, **extra)
    return doc


def evidence_panel():
    return missing('unsupported', 'CVS2 attaches evidence to targets and events, not a separate list',
                   meta(QUEUE_SOURCE))


def snapshot(legacy):
    progress = legacy.get('progress')
    progress_meta = meta('ELF STT_FUNC symbols and source INCLUDE_ASM scan')
    panels = dict(progress=progress_panel(progress),
                  targets=panel([target(t, progress_meta) for t in legacy['tasks']],
                                meta(QUEUE_SOURCE, limitations=['Queued targets only, not the whole function inventory'])),
                  attempts=attempts_panel(legacy['attempts'][::-1], legacy['attempt_count'], legacy.get('truncated')),
                  workers=workers_panel(legacy.get('activity')), runs=runs_panel(legacy.get('activity')),
                  events=events_panel(legacy['events']), evidence=evidence_panel())
    return envelope('snapshot', progress, panels)


def detail(legacy_detail, task, progress=None):
    """Detail for one target from the legacy detail plus its sanitized queue task."""
    name = legacy_detail['target']
    base = dict(task or dict(target=name, status=legacy_detail.get('status')),
                best=legacy_detail.get('best'), latest=legacy_detail.get('latest'),
                commit=legacy_detail.get('commit'))
    base.setdefault('target', name)
    rows = [dict(r, target=name) for r in legacy_detail['timeline']]
    history = [dict(target=name, event=c.get('event'), time=c.get('time'), commit=c.get('commit'))
               for c in legacy_detail.get('commits') or []]
    history += [dict(target=name, event=r.get('event'), time=r.get('time'), reason=r.get('reason'))
                for r in legacy_detail.get('reasons') or []]
    history.sort(key=lambda e: e.get('time') or '', reverse=True)
    panels = dict(targets=panel([target(base, None)], meta(QUEUE_SOURCE)),
                  attempts=attempts_panel(rows, len(rows), legacy_detail.get('log_windowed')),
                  events=events_panel(history), evidence=evidence_panel())
    return envelope('target_detail', progress, panels, target_id=target_id(name))
