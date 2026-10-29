#!/usr/bin/env python3
"""R60 API/CLI comparison over the R59 frozen single-target feedback harness.

No network during prepare. run requires credentials, dollar and generation-call
allowances. No queue, source integration, fallback, or production backend migration.
"""
import argparse
from decimal import Decimal
import json
import os
from pathlib import Path

import match_request_bench as bench
from match_codex_bench import digest
from match_openai_api import ApiBackend, SOL_PRICES, money


def prepare(path, targets, model, attempts=2):
    if model != SOL_PRICES['model']:
        raise ValueError('API pilot requires a verified price card for the requested model')
    bench.prepare(path, targets, model, attempts)
    file = path / 'manifest.json'
    manifest = json.loads(file.read_text())
    api_calls = len(targets) * attempts
    manifest.update(max_dispatches=2*api_calls, max_api_calls=api_calls, max_cli_launches=api_calls,
                    max_input_tokens=10000, max_output_tokens=4096, api_prices=dict(SOL_PRICES))
    bench.dump(file, manifest)
    (path / 'manifest.sha256').write_text(digest(file.read_text()))
    maximum = api_calls * (Decimal(10000)*Decimal(SOL_PRICES['write_30m']) +
                           Decimal(4096)*Decimal(SOL_PRICES['output'])) / Decimal(1000000)
    return dict(targets=targets, requested_model=model, max_api_generations=api_calls,
                max_api_input_counts=api_calls, max_cli_launches=api_calls,
                generation_reservation_usd=str(maximum), proposed_allowance_usd='0.30',
                key_configured=bool(os.environ.get('OPENAI_API_KEY')), network_calls=0)


def run(path, max_usd, allowance):
    manifest = bench.load(path)
    if allowance < manifest['max_dispatches']:
        raise ValueError('insufficient frozen generation/CLI allowance')
    # Credential and limits validate before creating output or spending CLI plan usage.
    current = {}
    def observe(event, value):
        if event == 'budget':
            bench.dump(path / 'live/api-budget.json', value)
        else:
            bench.dump(current['stem'].with_suffix('.api-' + event + '.json'), value)
    api = ApiBackend(manifest['model'], max_usd, manifest['max_api_calls'],
                     max_input_tokens=manifest['max_input_tokens'], max_output_tokens=manifest['max_output_tokens'],
                     prices=manifest['api_prices'], observer=observe)
    # Require enough approved dollars for the worst-case frozen workload before CLI starts.
    rates = api.rates
    required = manifest['max_api_calls'] * (manifest['max_input_tokens'] * max(rates[k] for k in ('input','cached','write_30m')) +
                                           manifest['max_output_tokens'] * rates['output']) / Decimal(1000000)
    if required > money(max_usd):
        raise ValueError('dollar allowance below frozen worst-case reservation')
    def override(mode, prompt, system, stem):
        if mode != 'api':
            return None
        current['stem'] = stem
        return api(prompt, system)
    report = bench.run(path, allowance, modes=('cli','api'), override=override)
    rows = [json.loads(line) for line in (path / 'live/calls.jsonl').read_text().splitlines()]
    for mode, values in report['modes'].items():
        values['generation_calls'] = values.pop('cli_launches')
        costs = [row.get('cost_usd') for row in rows if row['mode'] == mode]
        values['usage_derived_cost_usd'] = sum(costs) if all(type(c) in (int,float) for c in costs) else None
    report.update(api_budget=api.state(), api_prices=manifest['api_prices'],
                  billing='API costs calculated from response usage and verified rates; invoice unverified. CLI uses ChatGPT plan; no dollar cost inferred.',
                  model_comparison='Same requested model; CLI effective identity may be absent, API effective identity must match the frozen price card.')
    bench.dump(path / 'live/report.json', report)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest='command', required=True)
    p = sub.add_parser('prepare'); p.add_argument('path', type=Path); p.add_argument('--model', required=True)
    p.add_argument('--target', action='append', required=True); p.add_argument('--attempts', type=int, default=2)
    p = sub.add_parser('run'); p.add_argument('path', type=Path)
    p.add_argument('--max-usd', required=True); p.add_argument('--allow-calls', type=int, required=True)
    args = parser.parse_args()
    result = prepare(args.path.resolve(), args.target, args.model, args.attempts) if args.command == 'prepare' else run(args.path.resolve(), args.max_usd, args.allow_calls)
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
