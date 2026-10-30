#!/usr/bin/env python3
"""Frozen matching-session baselines and offline progress reports (R86). Never calls a model.

  freeze SESSION [--out DIR]   copy one session's recorded evidence into try/baselines/SESSION
  report DIR [--json]          categorise targets and calls from the frozen manifest only
  compare A B [--json]         paired arms; refuses unless both froze identical inputs

Evidence comes from try/matching/attempts.jsonl (call rows: diff_before = retained best,
diff_after = this proposal's score, limitations = rejection reason) and the session's
model-attempts scratch runs under try/runs (attempts/<i>/<fn>.c, one per call).
Seed drafts were read from the mutable try/am/<fn>.c and were not hashed at run time, so a
seed is frozen only as UNVERIFIED when its mtime predates the target's first record; a seed
modified later, or absent, is reported missing and never substituted.
"""
import argparse
from collections import Counter
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import shutil
import sys

ROOT = Path(__file__).resolve().parent.parent
ATTEMPTS = ROOT / 'try/matching/attempts.jsonl'
RUNS = ROOT / 'try/runs'
SEEDS = ROOT / 'try/am'
NEAR = 10  # retained best diff at or below this counts as a near miss


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def when(value):
    t = datetime.fromisoformat(value)
    return t if t.tzinfo else t.replace(tzinfo=timezone.utc)


def session_rows(session, attempts=ATTEMPTS):
    rows = []
    with open(attempts) as f:
        for line in f:
            if session in line:
                row = json.loads(line)
                if row.get('session') == session:
                    rows.append(row)
    return rows


def model_runs(rows, runs=RUNS):
    """target -> model-attempts run dirs (oldest first) created inside the session window."""
    if not rows:
        return {}
    start = min(when(r['time']) for r in rows)
    end = max(when(r['time']) for r in rows)
    targets = {r['target'] for r in rows}
    found = {}
    for meta in Path(runs).glob('**/*_model-attempts_*/run.json'):
        data = json.loads(meta.read_text())
        created = when(data['created'])
        tgt = (data.get('targets') or [None])[0]
        if tgt in targets and start <= created <= end:
            found.setdefault(tgt, []).append((created, meta.parent, data))
    return {t: sorted(v, key=lambda x: x[0]) for t, v in found.items()}


def freeze(session, out, attempts=ATTEMPTS, runs=RUNS, seeds=SEEDS):
    out = Path(out)
    if out.exists():
        raise SystemExit(f'{out} exists; a frozen baseline is never overwritten')
    rows = session_rows(session, attempts)
    if not rows:
        raise SystemExit(f'no attempt rows for session {session}')
    found = model_runs(rows, runs)
    out.mkdir(parents=True)
    targets, revisions, inputs = {}, set(), set()
    for tgt in sorted({r['target'] for r in rows}):
        trows = sorted((r for r in rows if r['target'] == tgt), key=lambda r: r['time'])
        fn = tgt.split('/')[1]
        dest = out / 'targets' / tgt
        dest.mkdir(parents=True)
        # Seed: only frozen when it demonstrably predates the session's first record for it.
        seed = dict(path=f'try/am/{fn}.c', status='missing', sha256=None)
        src = Path(seeds) / f'{fn}.c'
        if src.is_file():
            mtime = datetime.fromtimestamp(src.stat().st_mtime, timezone.utc)
            if mtime <= when(trows[0]['time']):
                shutil.copy2(src, dest / 'seed.c')
                seed.update(status='UNVERIFIED (mtime predates session)', sha256=sha(src))
            else:
                seed.update(status='missing (modified after session start)')
        files = []
        for _, run, data in found.get(tgt, []):
            revisions.add(data.get('source_revision'))
            inputs.add(data.get('inputs_sha256'))
            folder = run / 'targets' / tgt / 'attempts'
            files += sorted(folder.glob(f'*/{fn}.c'), key=lambda p: int(p.parent.name))
        calls = [r for r in trows if r['kind'] == 'call']
        call_out = []
        for i, row in enumerate(calls):
            entry = {k: row.get(k) for k in ('time', 'model', 'tier', 'outcome', 'diff_before', 'diff_after',
                                              'limitations', 'tokens_in', 'tokens_out', 'wall_s')}
            if len(files) == len(calls):
                (dest / 'calls').mkdir(exist_ok=True)
                shutil.copy2(files[i], dest / 'calls' / f'{i}.c')
                entry['draft_sha256'] = sha(files[i])
            else:
                entry['draft_sha256'] = None  # file count disagrees with call rows: no guessed mapping
            call_out.append(entry)
        targets[tgt] = dict(seed=seed, calls=call_out, draft_files=len(files),
                            other=[{k: r.get(k) for k in ('kind', 'model', 'tier', 'outcome', 'diff_before',
                                                          'diff_after', 'limitations', 'wall_s', 'time')}
                                   for r in trows if r['kind'] != 'call'])
    manifest = dict(schema='cvs2-match-baseline-v1', session=session, frozen=datetime.now(timezone.utc).isoformat(),
                    selection='every target recorded under this session id, in recorded order; no filtering',
                    source_revisions=sorted(x for x in revisions if x), inputs_sha256=sorted(x for x in inputs if x),
                    models=sorted({r['model'] for r in rows if r['kind'] == 'call'}),
                    options='UNVERIFIED: model options, prompt template and context size were not recorded per call',
                    targets=targets)
    manifest['frozen_inputs_sha256'] = frozen_inputs(manifest)
    (out / 'manifest.json').write_text(json.dumps(manifest, indent=1) + '\n')
    return manifest


def frozen_inputs(manifest):
    """Identity of what an arm starts from: targets, seed bytes, source fingerprints."""
    h = hashlib.sha256()
    h.update(json.dumps([manifest['source_revisions'], manifest['inputs_sha256']]).encode())
    for tgt in sorted(manifest['targets']):
        h.update(f"{tgt}\0{manifest['targets'][tgt]['seed']['sha256']}\0".encode())
    return h.hexdigest()


def valid_score(value):
    return type(value) is int and value >= 0


def best_score(values):
    return min((v for v in values if valid_score(v)), default=None)


def classify(tgt, entry):
    """Retained scores by stage; CPU and model contributions may share one target.

    A model-stage best includes the seed: a worse proposal never replaces it.
    Unknown legacy starting scores cannot establish a strict improvement.
    """
    calls, other = entry['calls'], entry['other']
    cpu = [o for o in other if o.get('kind') == 'cpu']
    initial = entry.get('initial_score')
    if not valid_score(initial):
        initial = next((c['diff_before'] for c in calls if valid_score(c.get('diff_before'))), None)
    if initial is None and not calls:
        initial = next((o['diff_before'] for o in cpu if valid_score(o.get('diff_before'))), None)
    scores = [c.get('diff_after') for c in calls]
    model_match = any(c.get('outcome') == 'model-match' or (valid_score(c.get('diff_after')) and c['diff_after'] == 0) for c in calls)
    cpu_match = any(o.get('outcome') in ('MATCH', 'match') or (valid_score(o.get('diff_after')) and o['diff_after'] == 0) for o in cpu)
    model_best = best_score([initial, entry.get('model_score'), *scores, *([0] if model_match else [])])
    cpu_best = best_score([o.get('diff_after') for o in cpu] + ([0] if cpu_match else []))
    best = best_score([model_best, cpu_best, entry.get('final_score')])
    model_improved = bool(calls) and model_best < initial if model_best is not None and initial is not None else None
    cpu_improved = cpu_best < model_best if cpu_best is not None and model_best is not None else None
    sources = [name for name, improved in (('model', model_improved), ('cpu', cpu_improved)) if improved]
    improved = best < initial if best is not None and initial is not None else bool(sources) or None
    progress_source = '+'.join(sources) or ('UNVERIFIED' if improved else None)
    integrated = any(o.get('kind') == 'result' and o.get('outcome') == 'integrated' for o in other)
    if model_match or cpu_match or best == 0:
        progress = 'exact'
    elif improved:
        progress = 'strict improvement'
    elif best is not None and initial is None:
        progress = 'scored (initial unknown)'
    elif not calls and best is None:
        progress = 'skipped'
    elif not any(valid_score(v) for v in scores) and cpu_best is None:
        progress = 'no scored proposal'
    else:
        progress = 'unchanged/worse'
    return dict(target=tgt, progress=progress, integrated=integrated, initial=initial,
                model_best=model_best, cpu_best=cpu_best, best=best,
                improved=improved, model_improved=model_improved, cpu_improved=cpu_improved,
                progress_source=progress_source,
                attribution='model' if model_match else 'cpu' if cpu_match else None,
                seed=entry['seed']['status'])


def dispatch_info(manifest):
    """Missing legacy metadata is unknown, never inferred from page options."""
    fields = ('global_call_cap', 'arm_call_cap', 'allocated_global_call_cap', 'seconds', 'started_utc', 'deadline_utc')
    recorded = manifest.get('dispatch')
    if not isinstance(recorded, dict):
        return dict.fromkeys(fields) | dict(status='UNVERIFIED: effective dispatch limits not recorded in this manifest')
    return {key: recorded.get(key) for key in fields} | dict(
        status=recorded.get('status') or 'UNVERIFIED: incomplete recorded dispatch metadata')


def report_options(manifest):
    options = manifest['options']
    if isinstance(options, dict) and manifest.get('session', '').startswith('paired-'):
        options = dict(options)
        options.pop('until', None)  # a benchmark deadline is an epoch, not the page's HH:MM
        options['max_calls'] = dispatch_info(manifest)['arm_call_cap']
    return options


def call_kind(call, prior):
    if call['outcome'] not in ('model-match', 'model-fail'):
        return 'error'
    if call['limitations']:
        return 'rejected'
    if call['diff_after'] is None:
        return 'compile failure'
    if call['diff_after'] == 0:
        return 'exact'
    if call['diff_before'] is not None and call['diff_after'] < call['diff_before']:
        return 'improved'
    if call['diff_after'] == call['diff_before']:
        # Equal scores do not prove equal C; only identical bytes do.
        if call['draft_sha256'] is None:
            return 'same score (C unknown)'
        return 'same score, identical C' if call['draft_sha256'] in prior else 'same score, different C'
    return 'worse'


def report(manifest):
    per_target = [classify(t, e) for t, e in manifest['targets'].items()]
    calls = Counter()
    tokens = Counter()
    wall = Counter()
    for entry in manifest['targets'].values():
        prior = {entry['seed']['sha256']} - {None}
        for c in entry['calls']:
            calls[call_kind(c, prior)] += 1
            if c['draft_sha256']:
                prior.add(c['draft_sha256'])
            tokens['in'] += c['tokens_in'] or 0
            tokens['out'] += c['tokens_out'] or 0
            wall['model calls'] += c['wall_s'] or 0
        for o in entry['other']:
            if o['kind'] == 'cpu':
                wall['compiler (cpu tier)'] += o['wall_s'] or 0
    totals = dict(targets=len(per_target), calls=sum(len(e['calls']) for e in manifest['targets'].values()),
                  integrated=sum(t['integrated'] for t in per_target),
                  exact_model=sum(t['attribution'] == 'model' for t in per_target),
                  exact_cpu=sum(t['attribution'] == 'cpu' for t in per_target),
                  improved_targets=sum(t['improved'] is True for t in per_target),
                  model_improved_targets=sum(t['model_improved'] is True for t in per_target),
                  cpu_improved_targets=sum(t['cpu_improved'] is True for t in per_target),
                  both_improved_targets=sum(t['progress_source'] == 'model+cpu' for t in per_target))
    return dict(session=manifest['session'], frozen_inputs_sha256=manifest['frozen_inputs_sha256'],
                models=manifest['models'], options=report_options(manifest), selection=manifest['selection'],
                dispatch=dispatch_info(manifest), elapsed_s=manifest.get('elapsed_s'),
                targets_by_progress_source=dict(Counter(t['progress_source'] for t in per_target if t['progress_source'])),
                totals=totals, targets_by_progress=dict(Counter(t['progress'] for t in per_target)),
                calls_by_kind=dict(calls), tokens=dict(tokens), wall_s={k: round(v, 1) for k, v in wall.items()},
                seeds=dict(Counter(t['seed'] for t in per_target)),
                near_misses=sorted((t['best'], t['target']) for t in per_target
                                   if t['progress'] != 'exact' and t['best'] is not None and t['best'] <= NEAR),
                exact=[t['target'] for t in per_target if t['progress'] == 'exact'],
                hardest=sorted(((t['best'], t['target']) for t in per_target if t['best'] is not None),
                               reverse=True)[:5],
                per_target=per_target)


def compare(a, b):
    if a['frozen_inputs_sha256'] != b['frozen_inputs_sha256']:
        raise SystemExit('arms did not start from identical frozen inputs; refusing to pair them')
    keys = ('models', 'options', 'dispatch', 'elapsed_s', 'totals', 'targets_by_progress',
            'targets_by_progress_source', 'per_target', 'calls_by_kind', 'tokens', 'wall_s')
    return {k: dict(a=a[k], b=b[k]) for k in keys}


def show(rep):
    print(f"session {rep['session']}  models {', '.join(rep['models'])}")
    print(f"selection: {rep['selection']}")
    print(f"options: {rep['options']}")
    for k in ('dispatch', 'totals', 'targets_by_progress', 'targets_by_progress_source', 'calls_by_kind', 'tokens', 'wall_s', 'seeds'):
        print(f"{k}: " + ', '.join(f'{x}={y}' for x, y in rep[k].items()))
    print('exact: ' + ', '.join(rep['exact']))
    print(f'near misses (best <= {NEAR}): {len(rep["near_misses"])}; hardest: ' +
          ', '.join(f'{t} ({d})' for d, t in rep['hardest']))


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest='cmd', required=True)
    f = sub.add_parser('freeze')
    f.add_argument('session')
    f.add_argument('--out')
    r = sub.add_parser('report')
    r.add_argument('dir')
    r.add_argument('--json', action='store_true')
    c = sub.add_parser('compare')
    c.add_argument('a')
    c.add_argument('b')
    a = p.parse_args(argv)
    load = lambda d: report(json.loads((Path(d) / 'manifest.json').read_text()))
    if a.cmd == 'freeze':
        m = freeze(a.session, a.out or ROOT / 'try/baselines' / a.session)
        show(report(m))
    elif a.cmd == 'report':
        rep = load(a.dir)
        print(json.dumps(rep, indent=1)) if a.json else show(rep)
    else:
        print(json.dumps(compare(load(a.a), load(a.b)), indent=1))


if __name__ == '__main__':
    sys.exit(main())
