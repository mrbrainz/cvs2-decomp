#!/usr/bin/env python3
"""R188: end-of-run digest for a matching supervisor run: the only thing a coordinator reads afterwards.

Reads the run's summary.json (if the run got that far) and its kind=visit attempts rows in matching.db
(R182), and writes digest.json + digest.md next to them:
  matches and integrated commits, game INCLUDE_ASM before -> after, tokens per match by diff band,
  cache hit rate, parked targets with reasons, stop code and reason.

Usage: match_digest.py [RUN_DIR | latest] [--json] [--write]
"""
import argparse
import json
from pathlib import Path
import sqlite3
import sys

ROOT = Path(__file__).resolve().parent.parent
QUEUE = ROOT / 'try/matching'
BANDS = (('1-5', 1, 5), ('6-20', 6, 20), ('21-60', 21, 60), ('>60', 61, None))


def stop_code(reason):
    from match_supervisor import stop_code as code  # one mapping (R183)
    return code(reason)


def band(diff):
    if diff is None:
        return 'no draft'
    if diff == 0:
        return 'match'
    return next(name for name, lo, hi in BANDS if diff >= lo and (hi is None or diff <= hi))


def visits(queue, run_id):
    db = Path(queue) / 'matching.db'
    if not db.is_file():
        return []
    con = sqlite3.connect(f'file:{db}?mode=ro', uri=True, timeout=30)
    con.row_factory = sqlite3.Row
    try:
        rows = [dict(r) for r in con.execute(
            "SELECT target, model, tokens_in, tokens_out, cost_usd, diff_before, diff_after, outcome, extra_json"
            " FROM attempts WHERE kind='visit' AND run_id=? ORDER BY rowid", (run_id,))]
        parked = {r['target']: r['parked_reason'] for r in con.execute(
            'SELECT target, parked_reason FROM targets WHERE parked_reason IS NOT NULL AND target IN (%s)'
            % ','.join('?' * len(rows)), [r['target'] for r in rows])} if rows else {}
    finally:
        con.close()
    for r in rows:
        try:
            extra = json.loads(r.pop('extra_json') or '{}')
        except ValueError:
            extra = {}
        r['cache_read'] = extra.get('cache_read')
        r['parked_reason'] = parked.get(r['target'])
        for k in ('diff_before', 'diff_after'):
            try:
                r[k] = int(r[k]) if r[k] is not None else None
            except (TypeError, ValueError):
                r[k] = None
    return rows


def build(run_dir, queue=QUEUE):
    run_dir = Path(run_dir)
    try:
        summary = json.loads((run_dir / 'summary.json').read_text())
    except (OSError, ValueError):
        summary = None
    rows = visits(queue, run_dir.name)
    by_band = {}
    for r in rows:
        b = by_band.setdefault(band(r['diff_before']), dict(visits=0, matches=0, tokens=0, cache_read=0, cost_usd=0.0))
        b['visits'] += 1
        b['matches'] += r['outcome'] == 'match'
        b['tokens'] += (r['tokens_in'] or 0) + (r['tokens_out'] or 0)
        b['cache_read'] += r['cache_read'] or 0
        b['cost_usd'] += r['cost_usd'] or 0.0
    for b in by_band.values():
        b['tokens_per_match'] = round(b['tokens'] / b['matches']) if b['matches'] else None
        b['cost_usd'] = round(b['cost_usd'], 4)
    tokens_in = sum(r['tokens_in'] or 0 for r in rows)
    cache = sum(r['cache_read'] or 0 for r in rows)
    s = summary or {}
    return dict(
        run=run_dir.name, complete=summary is not None,
        stop_code=s.get('stop_code') or ('crashed' if summary is None else stop_code(s.get('stop'))),
        stop=s.get('stop') or ('no summary.json: the run ended before writing it' if summary is None else 'rounds complete'),
        accepted=s.get('accepted', []), commits=s.get('commits', []),
        include_asm_before=s.get('include_asm_before'), include_asm_after=s.get('include_asm_after'),
        seconds=s.get('seconds'), model_visits=len(rows), matches=sum(r['outcome'] == 'match' for r in rows),
        tokens=sum((r['tokens_in'] or 0) + (r['tokens_out'] or 0) for r in rows),
        cache_hit_rate=round(cache / tokens_in, 3) if tokens_in else None,
        cost_usd=round(sum(r['cost_usd'] or 0.0 for r in rows), 4),
        by_band=by_band,
        parked=[dict(target=r['target'], reason=r['parked_reason']) for r in rows if r['outcome'] == 'parked'])


def render(d):
    lines = [f"# Matching run {d['run']}", '',
             f"- Stop: `{d['stop_code']}`: {d['stop']}",
             f"- Integrated: {len(d['accepted'])}" + (f" ({', '.join(d['accepted'])})" if d['accepted'] else '')
             + (f"; commits {', '.join(c[:8] for c in d['commits'])}" if d['commits'] else ''),
             f"- Game INCLUDE_ASM: {d['include_asm_before']} -> {d['include_asm_after']}",
             f"- Model visits: {d['model_visits']}, matches {d['matches']}, tokens {d['tokens']:,}, "
             f"cost ${d['cost_usd']}, cache hit rate "
             + (f"{d['cache_hit_rate']:.0%}" if d['cache_hit_rate'] is not None else 'n/a')]
    if d['by_band']:
        lines += ['', '| Band | Visits | Matches | Tokens/match | Cost |', '|---|---|---|---|---|']
        order = [name for name, _, _ in BANDS] + ['no draft', 'match']
        for name in sorted(d['by_band'], key=lambda n: order.index(n) if n in order else 99):
            b = d['by_band'][name]
            lines.append(f"| {name} | {b['visits']} | {b['matches']} | "
                         f"{b['tokens_per_match'] if b['tokens_per_match'] is not None else '-'} | ${b['cost_usd']} |")
    if d['parked']:
        lines += ['', f"Parked ({len(d['parked'])}):"] + [f"- {p['target']}: {p['reason']}" for p in d['parked']]
    if not d['complete']:
        lines += ['', 'Run ended without summary.json (crash or kill): counts come from matching.db only.']
    return '\n'.join(lines) + '\n'


def write(run_dir, queue=QUEUE):
    d = build(run_dir, queue)
    (Path(run_dir) / 'digest.json').write_text(json.dumps(d, indent=2))
    (Path(run_dir) / 'digest.md').write_text(render(d))
    return d


def latest(root):
    runs = sorted(p for p in Path(root).iterdir()
                  if p.is_dir() and ((p / 'run.json').exists() or (p / 'summary.json').exists()))
    if not runs:
        raise SystemExit(f'no supervisor runs under {root}')
    return runs[-1]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('run', nargs='?', default='latest', help='run directory, or latest (default)')
    ap.add_argument('--json', action='store_true'); ap.add_argument('--write', action='store_true')
    ap.add_argument('--queue', default=str(QUEUE))
    a = ap.parse_args(argv)
    run = latest(Path(a.queue) / 'supervisor') if a.run == 'latest' else Path(a.run)
    d = write(run, a.queue) if a.write else build(run, a.queue)
    print(json.dumps(d, indent=2) if a.json else render(d), end='' if not a.json else '\n')
    return 0


if __name__ == '__main__':
    sys.exit(main())
