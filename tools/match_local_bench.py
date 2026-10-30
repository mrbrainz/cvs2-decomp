#!/usr/bin/env python3
"""Prepare a verified frozen local paired benchmark; inference requires explicit --execute.

No queue writes or integration. Reuses R86 reports and identical-input comparison.
Candidate yield is measurable here; production integrated yield remains unverified.
"""
import argparse
import hashlib
import json
from pathlib import Path
import sys
import time

import match_baseline as baseline
import match_bundle as bundle
import match_daemon as daemon
import match_local as local
import scratch_runs

ROOT = Path(__file__).resolve().parent.parent


def prepare(targets, out, root=ROOT):
    out, root = Path(out), Path(root)
    if not targets or len(targets) != len(set(targets)):
        raise ValueError('Supply distinct targets')
    if out.exists():
        raise ValueError('Frozen benchmark folder already exists')
    tasks = local.read(root / 'try/matching/queue.json', {'tasks': {}})['tasks']
    options = local.settings(dict(preset='smart', until='23:59', count=len(targets), attempts=2))
    plan = local.smart_plan(root, dict(preset='smart', until='23:59', count=len(targets), attempts=2), targets)
    if set(plan['targets']) != set(targets):
        raise ValueError('Benchmark targets are not all eligible game targets: ' + json.dumps(plan['skipped']))
    seeds = {}
    for target in targets:
        path = local.seed_draft(tasks.get(target, {})) or root / 'try/am' / (target.split('/')[1] + '.c')
        path = Path(path)
        if not path.is_file():
            raise ValueError('No retained seed: ' + target)
        seeds[target] = path.read_bytes()
    source = scratch_runs.fingerprint(root)
    if not source.get('inputs_sha256'):
        raise ValueError('Cannot verify compiler/context input fingerprint')
    out.mkdir(parents=True)
    frozen = dict(schema='cvs2-local-pair-v1', source=source, seeds={},
                  options=options, selection='explicit retained current game targets; not a representative hit-rate estimate',
                  limits=dict(targets=len(targets), attempts_per_target=2,
                              proposed_max_calls=4*len(targets), proposed_seconds=900),
                  status='prepared; live comparison unrun', integration='not run; scratch candidate scores only')
    for target, data in seeds.items():
        path = out / 'seeds' / target
        path = path.with_suffix('.c')
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
        frozen['seeds'][target] = dict(path=str(path.relative_to(out)), sha256=hashlib.sha256(data).hexdigest())
    identity = dict(source=source, seeds={t: r['sha256'] for t, r in frozen['seeds'].items()})
    frozen['frozen_inputs_sha256'] = hashlib.sha256(json.dumps(identity, sort_keys=True).encode()).hexdigest()
    local.save(out / 'frozen.json', frozen)
    local.save(out / 'comparison.json', dict(status=frozen['status'], limits=frozen['limits'],
                                            integration=frozen['integration'], recommendation='keep smart opt-in'))
    return frozen


def _execute(folder, max_calls, seconds, backend_factory=None):
    folder = Path(folder)
    frozen = local.read(folder / 'frozen.json')
    if not frozen or type(max_calls) is not int or not 2 <= max_calls <= frozen['limits']['proposed_max_calls'] or not 0 < seconds <= 900:
        raise ValueError('Supply explicit bounded calls (at least 2) and seconds (at most 900)')
    if scratch_runs.fingerprint(ROOT).get('inputs_sha256') != frozen['source']['inputs_sha256']:
        raise ValueError('Frozen compiler/context inputs changed; prepare a new pair')
    for target, row in frozen['seeds'].items():
        if baseline.sha(folder / row['path']) != row['sha256']:
            raise ValueError('Frozen seed changed: ' + target)
    if (folder / 'baseline/manifest.json').exists() or (folder / 'smart/manifest.json').exists():
        raise ValueError('Pair already executed; never overwrite an arm')
    deadline = time.time() + seconds
    reports = []
    factory = backend_factory or (lambda: daemon.ollama_backend('qwen2.5-coder:14b', timeout=max(1, min(900, deadline-time.time()))))
    for arm in ('baseline', 'smart'):
        if scratch_runs.fingerprint(ROOT).get('inputs_sha256') != frozen['source']['inputs_sha256']:
            raise ValueError('Frozen context changed between arms')
        repair_budget = daemon.RepairBudget(frozen['options']['repair_cpu_seconds'])
        manifest = dict(schema='cvs2-match-baseline-v1', session='paired-'+arm,
                        source_revisions=[frozen['source']['source_revision']], inputs_sha256=[frozen['source']['inputs_sha256']],
                        frozen_inputs_sha256=frozen['frozen_inputs_sha256'], models=['qwen2.5-coder:14b'],
                        options=dict(frozen['options'], preset=arm, context='rich' if arm == 'smart' else 'baseline',
                                     policy='progress' if arm == 'smart' else 'baseline'),
                        selection=frozen['selection'], targets={}, integration='not run; scratch only')
        arm_dir = folder / arm
        arm_dir.mkdir(exist_ok=True)
        policy = daemon.RETRY_POLICY.set('progress' if arm == 'smart' else 'baseline')
        context = bundle.PROMPT_CONTEXT.set('rich' if arm == 'smart' else 'baseline')
        cap = daemon.CALL_BUDGET.set({'left': max_calls//2})
        until = daemon.RUN_DEADLINE.set(deadline)
        started = time.monotonic()
        try:
            for target, seed in frozen['seeds'].items():
                if scratch_runs.fingerprint(ROOT).get('inputs_sha256') != frozen['source']['inputs_sha256']:
                    raise ValueError('Frozen context changed during arm')
                if time.time() >= deadline:
                    break
                scratch = arm_dir / 'targets' / target
                calls = []
                def log(row):
                    entry = dict(row)
                    entry.update(outcome='model-match' if row['score'] == 0 else 'model-fail',
                                 diff_before=row['best'], diff_after=row['score'], limitations=row.get('rejected'),
                                 model='qwen2.5-coder:14b', tier=arm,
                                 draft_sha256=baseline.sha(scratch / str(len(calls)) / (target.split('/')[1]+'.c')))
                    calls.append(entry)
                score, best, usage = daemon.attempt_loop(target, lambda p, s: factory()(p, s), 2,
                                                        scratch=scratch, draft=folder / seed['path'], log=log, progress={})
                other = []
                if not calls and score == 0:
                    other.append(dict(kind='cpu', tier='tier0', outcome='match', diff_after=0, wall_s=0))
                if score != 0:
                    score, best, info = daemon.repair_best(target, best, score, seconds=min(30, max(0, deadline-time.time())),
                                                         budget=repair_budget, stop=lambda: time.time() >= deadline)
                    other.append(dict(kind='cpu', tier='cpu-repair', outcome='match' if score == 0 else 'fail',
                                      diff_after=score, wall_s=info.get('wall_s')))
                manifest['targets'][target] = dict(seed=dict(status='verified frozen retained seed', sha256=seed['sha256']),
                                                   calls=calls, other=other)
                local.save(arm_dir / 'manifest.json', manifest)
                if daemon.CALL_BUDGET.get()['left'] <= 0:
                    break
        finally:
            daemon.RETRY_POLICY.reset(policy)
            bundle.PROMPT_CONTEXT.reset(context)
            daemon.CALL_BUDGET.reset(cap)
            daemon.RUN_DEADLINE.reset(until)
            manifest['elapsed_s'] = round(time.monotonic()-started, 3)
            local.save(arm_dir / 'manifest.json', manifest)
        report = baseline.report(manifest)
        report['integrated_matches_per_hour'] = None
        report['calls_per_integration'] = None
        report['candidate_matches_per_hour'] = 3600*(report['totals']['exact_cpu']+report['totals']['exact_model'])/max(manifest['elapsed_s'], .001)
        reports.append(report)
    if scratch_runs.fingerprint(ROOT).get('inputs_sha256') != frozen['source']['inputs_sha256']:
        raise ValueError('Frozen context changed before comparison')
    if {t['target'] for t in reports[0]['per_target']} != set(frozen['seeds']) or {t['target'] for t in reports[1]['per_target']} != set(frozen['seeds']):
        raise ValueError('Budget ended before both arms covered identical targets; pair is incomplete, do not compare yields')
    comparison = baseline.compare(*reports)
    comparison.update(status='scratch comparison only', limits=dict(max_calls=max_calls, seconds=seconds),
                      actual_calls=sum(r['totals']['calls'] for r in reports),
                      candidate_matches_per_hour=[r['candidate_matches_per_hour'] for r in reports],
                      integrated_matches_per_hour=None, calls_per_integration=None,
                      integration='not run; scratch candidates require normal integration gates',
                      recommendation='keep smart opt-in; no integrated-yield evidence')
    local.save(folder / 'comparison.json', comparison)
    return comparison


def execute(folder, max_calls, seconds, backend_factory=None):
    try:
        return _execute(folder, max_calls, seconds, backend_factory)
    except BaseException as error:
        path = Path(folder) / 'comparison.json'
        prior = local.read(path, {})
        if Path(folder).is_dir() and prior.get('status') != 'scratch comparison only':
            local.save(path, dict(status='incomplete/blocked', error=str(error),
                                  limits=dict(max_calls=max_calls, seconds=seconds),
                                  recommendation='keep smart opt-in; do not compare incomplete arms'))
        raise


def main():
    p = argparse.ArgumentParser(description=__doc__)
    sub = p.add_subparsers(dest='cmd', required=True)
    prep = sub.add_parser('prepare')
    prep.add_argument('targets', type=Path)
    prep.add_argument('--out', type=Path, required=True)
    run = sub.add_parser('run')
    run.add_argument('folder', type=Path)
    run.add_argument('--execute', action='store_true', required=True)
    run.add_argument('--max-calls', type=int, required=True)
    run.add_argument('--seconds', type=int, required=True)
    a = p.parse_args()
    if a.cmd == 'prepare':
        print(json.dumps(prepare(daemon.read_targets(a.targets), a.out)['limits']))
    else:
        print(json.dumps(execute(a.folder, a.max_calls, a.seconds)))


if __name__ == '__main__':
    main()
