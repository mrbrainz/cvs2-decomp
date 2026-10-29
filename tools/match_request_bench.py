#!/usr/bin/env python3
"""R59 frozen same-TU request-batching comparison; no queue/integration mutations.

prepare scores seed drafts locally. run needs a separately authorized launch
allowance; it reuses the production Codex adapter and R21 context factoring.
"""
import argparse
import json
from pathlib import Path
import subprocess
import uuid

from match_bundle import ROOT, compact_asm, diff, parse_score
from match_codex_bench import compiler_inputs, digest, user_config
from match_daemon import codex_backend
from match_request_batch import TARGET, attempt_batch, instructions, prompt_context
from match_telemetry import known


def dump(path, data):
    path.write_text(json.dumps(data, indent=2) + '\n')


def prepare(path, targets, model, attempts):
    if not 2 <= len(targets) <= 4 or len(set(targets)) != len(targets) or any(not TARGET.fullmatch(t) for t in targets):
        raise ValueError('at least two distinct valid targets required')
    if len({t.split('/')[0] for t in targets}) != 1:
        raise ValueError('related batch must be within one TU')
    if type(attempts) is not int or attempts < 1 or attempts > 3:
        raise ValueError('pilot attempts must be 1..3 per target per arm')
    path.mkdir(parents=True, exist_ok=False)
    rows = []
    for target in targets:
        seed = ROOT / 'try/am' / (target.split('/')[1] + '.c')
        head, body, more = diff(target, seed)
        score = parse_score(head)
        if score is None or score == 0:
            raise ValueError('seed must compile with a known nonzero score: ' + target + ': ' + head)
        frozen = path / 'frozen' / target.replace('/', '__') / (target.split('/')[1] + '.c')
        frozen.parent.mkdir(parents=True); frozen.write_text(seed.read_text())
        rows.append(dict(target=target, seed=seed.read_text(), best_draft=str(frozen), assembly=compact_asm(target),
                         asm_sha256=digest((ROOT / 'asm/nonmatchings' / (target + '.s')).read_text()),
                         score=score, feedback=head + '\n' + '\n'.join(body) + ('\n(diff excerpt truncated)' if more else '')))
    assembly = {r['target']:r['assembly'] for r in rows}
    previews = {}
    for name, group in [(r['target'].replace('/', '__'), [r]) for r in rows] + [('batch', rows)]:
        prompt, metrics = prompt_context(group, assembly)
        (path / (name + '.prompt')).write_text(instructions() + '\n\n' + prompt)
        previews[name] = metrics
    manifest = dict(prompt_metrics=previews, model=model, effort='low', attempts=attempts, targets=rows,
                    max_cli_launches=(len(rows) + 1) * attempts,
                    system=instructions(), config_sha256=digest(json.dumps(user_config(), sort_keys=True)),
                    compiler_inputs=compiler_inputs(targets),
                    cli_version=subprocess.run(['codex', '--version'], capture_output=True, text=True, check=True).stdout.strip())
    dump(path / 'manifest.json', manifest)
    (path / 'manifest.sha256').write_text(digest((path / 'manifest.json').read_text()))
    return dict(targets=targets, seed_scores=[r['score'] for r in rows],
                max_cli_launches=manifest['max_cli_launches'], attempts_per_target_per_arm=attempts,
                model=model, integration='never', live_calls=0)


def load(path):
    text = (path / 'manifest.json').read_text()
    if digest(text) != (path / 'manifest.sha256').read_text():
        raise ValueError('frozen manifest changed')
    manifest = json.loads(text)
    if digest(json.dumps(user_config(), sort_keys=True)) != manifest['config_sha256']:
        raise ValueError('CLI configuration changed')
    if compiler_inputs([r['target'] for r in manifest['targets']]) != manifest['compiler_inputs']:
        raise ValueError('scoring inputs changed')
    for row in manifest['targets']:
        if digest((ROOT / 'asm/nonmatchings' / (row['target'] + '.s')).read_text()) != row['asm_sha256']:
            raise ValueError('assembly changed')
    return manifest


def summarize(results):
    """Usage belongs to requests, never copied to each target in a batch."""
    report = {}
    for mode, result in results.items():
        calls = result['calls']
        def total(key):
            values = [r.get(key) for r in calls]
            return sum(values) if all(known(v) for v in values) else None
        inputs, cached = total('tokens_in'), total('cache_read')
        valid_cache = all(known(r.get('tokens_in')) and known(r.get('cache_read'))
                          and r['cache_read'] <= r['tokens_in'] for r in calls)
        usage = dict(tokens_in=inputs, cache_read=cached,
                     input_excluding_cache_reads=inputs-cached if valid_cache and inputs is not None and cached is not None else None,
                     tokens_out=total('tokens_out'))
        matches = sum(r['best_score'] == 0 and r['attempts_used'] > 0 for r in result['targets'].values())
        report[mode] = dict(usage, cli_launches=len(calls), candidate_matches=matches,
                            targets=len(result['targets']), model_wall_s=round(total('model_wall_s'), 3),
                            candidate_match_rate=matches/len(result['targets']) if result['targets'] else None,
                            per_candidate_match={k: v/matches if matches and v is not None else None for k,v in usage.items()},
                            integrated_matches=None, per_integrated_match={k: None for k in usage},
                            scores={t:r['best_score'] for t,r in result['targets'].items()})
    return dict(modes=report, limitations=[
        'No integration performed; integrated match efficiency is unmeasured.',
        'Usage belongs to each request; no per-target token apportioning.',
        'Input excluding cache reads is not dollar cost or ChatGPT plan allowance.',
        'Requested model pinned; effective identity unknown unless emitted by CLI.',
        'Small fixed pilot; no cache reset or statistically strong quality claim.'])


def run(path, allowance, *, modes=('single', 'batch'), override=None):
    manifest = load(path)
    dispatch_limit = manifest.get('max_dispatches', manifest['max_cli_launches'])
    if allowance < dispatch_limit:
        raise ValueError('allowance below frozen worst-case launch count')
    output = path / 'live'; output.mkdir()  # No automatic retries or overwrites.
    launches = 0
    def backend(prompt, system):
        nonlocal launches
        if launches >= dispatch_limit:
            raise ValueError('global dispatch allowance exhausted')
        launches += 1
        stem = output / f'dispatch-{launches}'
        (output / f'dispatch-{launches}.prompt').write_text(system + '\n\n' + prompt)
        dump(output / 'dispatch-ledger.json', dict(launches=launches, limit=dispatch_limit))
        if override is not None:
            selected = override(mode, prompt, system, stem)
            if selected is not None:
                return selected
        effective_model, warnings = None, []
        def capture(result, args):
            nonlocal effective_model
            stem.with_suffix('.jsonl').write_text(result.stdout)
            stem.with_suffix('.stderr').write_text(result.stderr)
            dump(stem.with_suffix('.command.json'), args)
            if result.returncode:
                raise RuntimeError('CLI failed; stopping entire comparison')
            for line in result.stdout.splitlines():
                try:
                    event = json.loads(line)
                except ValueError:
                    continue
                if isinstance(event.get('model'), str):
                    effective_model = event['model']
                if event.get('type') == 'turn.failed':
                    raise RuntimeError('CLI turn failed; stopping entire comparison')
                if event.get('type') == 'item.completed' and event.get('item', {}).get('type') == 'error':
                    warnings.append(event['item'].get('message', ''))
                if event.get('type') == 'item.completed' and event.get('item', {}).get('type') not in ('agent_message','reasoning','error'):
                    raise RuntimeError('unexpected tools; stopping entire comparison')
        try:
            kwargs = dict(capture=capture, timeout=180)
            if mode in manifest.get('profiles', {}):
                kwargs['config'] = manifest['profiles'][mode]
            reply, usage = codex_backend(manifest['model'], 'low', **kwargs)(prompt, system)
            return reply, dict(usage, requested_model=manifest['model'], effective_model=effective_model, cli_warnings=warnings)
        except subprocess.TimeoutExpired as error:
            for suffix, content in (('.jsonl', error.stdout), ('.stderr', error.stderr)):
                content = content or b''
                stem.with_suffix(suffix).write_bytes(content.encode() if isinstance(content, str) else content)
            raise RuntimeError('CLI timeout; partial evidence saved; no retry') from error
    results = {}
    assembly = {r['target']:r['assembly'] for r in manifest['targets']}
    owner = manifest.get('owner', 'r59-frozen-comparison')
    # One arm uses independent requests; the other groups the exact same initial evidence.
    # Never infer speed/cache benefit from this fixed ordering alone.
    for mode in modes:
        assignments = []
        for frozen in manifest['targets']:
            scratch = output / mode / frozen['target'].replace('/', '__'); scratch.mkdir(parents=True)
            seed = scratch / 'seed' / (frozen['target'].split('/')[1] + '.c'); seed.parent.mkdir()
            seed.write_text(frozen['seed'])
            assignments.append(dict(target=frozen['target'], owner=owner, token=uuid.uuid4().hex,
                                    scratch=str(scratch), best_draft=str(seed), score=frozen['score'],
                                    feedback=frozen['feedback'], remaining_attempts=manifest['attempts']))
        authority = {a['target']:dict(a) for a in assignments}
        def scorer(row, candidate):
            assigned = authority[row['target']]
            if row['owner'] != owner or row['token'] != assigned['token'] or not candidate.resolve().is_relative_to(Path(assigned['scratch']).resolve()):
                raise ValueError('per-target authority violation')
            head, body, more = diff(row['target'], candidate)
            dump(candidate.with_suffix('.score.json'), dict(head=head, body=body, more=more))
            return parse_score(head), head + '\n' + '\n'.join(body) + ('\n(diff excerpt truncated)' if more else '')
        groups = [assignments] if mode == 'batch' else [[a] for a in assignments]
        combined = dict(calls=[], targets={})
        def log(record):
            with (output / 'calls.jsonl').open('a') as file:
                file.write(json.dumps(dict(record, mode=mode)) + '\n')
        for group in groups:
            result = attempt_batch(group, owner, backend, scorer, assembly, system=manifest['system'], log=log)
            combined['calls'] += result['calls']; combined['targets'].update(result['targets'])
        results[mode] = combined
        dump(output / (mode + '.json'), combined)
    report = summarize(results)
    report['requested_model'] = manifest['model']; report['launches'] = launches
    dump(output / 'report.json', report)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest='command', required=True)
    p = sub.add_parser('prepare'); p.add_argument('path', type=Path); p.add_argument('--model', required=True)
    p.add_argument('--target', required=True, action='append'); p.add_argument('--attempts', type=int, default=2)
    p = sub.add_parser('run'); p.add_argument('path', type=Path); p.add_argument('--allow-calls', type=int, required=True)
    args = parser.parse_args()
    result = prepare(args.path.resolve(), args.target, args.model, args.attempts) if args.command == 'prepare' else run(args.path.resolve(), args.allow_calls)
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
