#!/usr/bin/env python3
"""R15 learned routing: per failure class, the cheapest model that matches it.

  match_route.py report [--log try/matching/attempts.jsonl] [--min-targets 20] [--out FILE]

Reads attempts.jsonl (R01), buckets each model attempt by its starting diff
(the R02 classes: diff_small/diff_medium/diff_large/untried/compile_error/...),
and per class picks the model with the lowest known cost per solved target among
models tried on at least --min-targets distinct targets with at least one MATCH.
Classes without enough evidence get no route, so the daemon keeps its default.
tier0 (cpu) rows are skipped: tier 0 always runs first. Models that report no
dollar cost (Codex on a ChatGPT plan) are listed but never chosen.
`match_daemon.py run --learned-routes FILE` uses the written routes.
"""
import argparse
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
from match_classify import SMALL, MEDIUM  # noqa: E402

MODEL_BACKEND = {'claude-haiku': 'claude-haiku', 'haiku': 'claude-haiku',
                 'claude-sonnet': 'claude-sonnet', 'sonnet': 'claude-sonnet',
                 'claude-opus': 'claude-opus', 'opus': 'claude-opus',
                 'codex': 'codex', 'codex-default': 'codex'}


def diff_class(before):
    """R02 class for a starting score: int diff count, 'diff=N', 'compile', 'm2c' or None."""
    if before is None:
        return 'untried'
    if isinstance(before, str):
        if before == 'compile':
            return 'compile_error'
        if before == 'm2c':
            return 'm2c_fail'
        if not before.startswith('diff='):
            return 'other'
        before = int(before.split('=')[1])
    n = int(before)
    return 'diff_small' if n <= SMALL else 'diff_medium' if n <= MEDIUM else 'diff_large'


def report(rows, min_targets=20):
    stats = {}
    for r in rows:
        backend = MODEL_BACKEND.get(r.get('model'))
        if backend is None or r.get('tier') == 'tier0':
            continue
        s = stats.setdefault(diff_class(r.get('diff_before')), {}).setdefault(
            backend, dict(targets=set(), solved=set(), attempts=0, cost_usd=0.0, cost_known=True))
        s['targets'].add(r.get('target'))
        s['attempts'] += 1
        if r.get('diff_after') == 'MATCH':
            s['solved'].add(r.get('target'))
        if r.get('cost_usd') is None:
            s['cost_known'] = False
        else:
            s['cost_usd'] += r['cost_usd']
    classes, routes = {}, {}
    for cls, models in sorted(stats.items()):
        out = {}
        for backend, s in sorted(models.items()):
            n, k = len(s['targets']), len(s['solved'])
            per = round(s['cost_usd'] / k, 6) if k and s['cost_known'] else None
            out[backend] = dict(targets=n, solved=k, attempts=s['attempts'], match_rate=round(k / n, 3),
                                cost_usd=round(s['cost_usd'], 6) if s['cost_known'] else None,
                                usd_per_solve=per)
        classes[cls] = out
        ok = [(v['usd_per_solve'], b) for b, v in out.items()
              if v['targets'] >= min_targets and v['usd_per_solve'] is not None]
        if ok:
            routes[cls] = min(ok)[1]
    return dict(min_targets=min_targets, attempts=len(rows), routes=routes, classes=classes)


def load_routes(path):
    return json.loads(Path(path).read_text()).get('routes', {})


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('report')
    p.add_argument('--log', default=str(ROOT / 'try/matching/attempts.jsonl'))
    p.add_argument('--min-targets', type=int, default=20, help='distinct targets per (class, model) before routing')
    p.add_argument('--out', help='write the JSON report here (input for match_daemon --learned-routes)')
    a = ap.parse_args()
    path = Path(a.log)
    rows = [json.loads(l) for l in path.read_text().splitlines() if l.strip()] if path.is_file() else []
    rep = report(rows, a.min_targets)
    text = json.dumps(rep, indent=1, sort_keys=True)
    if a.out:
        Path(a.out).write_text(text + '\n')
    print(text)


if __name__ == '__main__':
    main()
