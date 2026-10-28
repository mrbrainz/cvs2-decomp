#!/usr/bin/env python3
"""Read-only attempt-log aggregation shared by match_daemon report and the dashboard (R29).

Record kinds (docs/matching-attempts.md):
  call     one scored model call (cheap/strong/cross-*/serial backend)
  cpu      one tier-0 CPU pass (automatch + permuter), cost 0
  summary  matching.py run submission; repeats scores already logged by calls/cpu
  park     parking marker, not an attempt
Rows written before R29 have no `kind`; it is inferred and the row counts as legacy.
Rows whose kind cannot be inferred are `incomplete`: shown, never counted as attempts.
Unknown costs/tokens stay unknown; summary rows never add cost (no double counting).
"""
import json
from pathlib import Path

KINDS = ('call', 'cpu', 'summary', 'park')
COUNTED = ('call', 'cpu')


def kind(row):
    """Explicit kind, else inferred from pre-R29 fields; None = incomplete."""
    if row.get('kind') in KINDS:
        return row['kind']
    tier, outcome = row.get('tier'), row.get('outcome')
    if outcome in ('model-match', 'model-fail'):
        return 'call'
    if tier == 'tier0' and outcome in ('match', 'fail'):
        return 'cpu'
    if tier == 'parking' or outcome == 'parked':
        return 'park'
    if outcome in ('submitted', 'blocked', 'error'):
        return 'summary'
    return None


def matched(row):
    return row.get('diff_after') in (0, 'MATCH')


def known(value):
    return isinstance(value, (int, float)) and not isinstance(value, bool)


def read_rows(path, strict=True, max_bytes=None):
    """(rows, invalid, truncated). strict raises on a bad line (CLI); else skips (dashboard)."""
    path = Path(path)
    if not path.exists():
        return [], 0, False
    with path.open('rb') as f:
        size = f.seek(0, 2)
        truncated = max_bytes is not None and size > max_bytes
        f.seek(size - max_bytes if truncated else 0)
        if truncated:
            f.readline()  # drop the partial first line of the window
        lines = f.read().splitlines()
    rows, invalid = [], 0
    for number, line in enumerate(lines, 1):
        if not line.strip():
            continue
        try:
            row = json.loads(line)
            if not isinstance(row, dict):
                raise ValueError('not a record')
        except (ValueError, UnicodeError) as e:
            if strict:
                raise ValueError(f'{path}:{number}: invalid attempt JSON') from e
            invalid += 1
            continue
        rows.append(row)
    return rows, invalid, truncated


def aggregate(rows):
    """Per-tier candidate statistics plus log coverage. Candidate MATCH != integrated."""
    tiers, coverage = {}, dict(records=len(rows), legacy=0, incomplete=0, unlinked_summaries=0)
    linked_runs, linked_targets = set(), set()
    for row in rows:
        if kind(row) in COUNTED:
            linked_runs.add(row.get('run_id'))
            linked_targets.add((row.get('tier'), row.get('target')))
    for row in rows:
        k = kind(row)
        coverage['legacy'] += 'kind' not in row
        if k is None:
            coverage['incomplete'] += 1
        if k == 'park':
            continue
        tier = str(row.get('tier') or 'unknown')
        stat = tiers.setdefault(tier, dict(attempts=0, matches=0, cost_usd=0.0, unknown_cost=0,
                                           tokens_in=0, tokens_out=0, unknown_tokens=0,
                                           targets=set(), matched_targets=set(),
                                           summaries=0, summary_matches=0, incomplete=0))
        if k is None:
            stat['incomplete'] += 1
            continue
        if k == 'summary':
            stat['summaries'] += 1
            stat['summary_matches'] += matched(row)
            # With run ids, link exactly; legacy rows fall back to the same tier/target.
            run = row.get('run_id')
            if not ((run and run in linked_runs) or
                    (not run and (row.get('tier'), row.get('target')) in linked_targets)):
                coverage['unlinked_summaries'] += 1
            continue
        stat['attempts'] += 1
        stat['matches'] += matched(row)
        stat['targets'].add(row.get('target'))
        if matched(row):
            stat['matched_targets'].add(row.get('target'))
        cost = row.get('cost_usd')
        if known(cost):
            stat['cost_usd'] += cost
        else:
            stat['unknown_cost'] += 1
        if known(row.get('tokens_in')) and known(row.get('tokens_out')):
            stat['tokens_in'] += row['tokens_in']
            stat['tokens_out'] += row['tokens_out']
        else:
            stat['unknown_tokens'] += 1
    for stat in tiers.values():
        stat['targets'] = len(stat['targets'])
        stat['matched_targets'] = len(stat['matched_targets'])
        stat['match_rate'] = stat['matches'] / stat['attempts'] if stat['attempts'] else None
        stat['target_match_rate'] = stat['matched_targets'] / stat['targets'] if stat['targets'] else None
        stat['cost_usd'] = round(stat['cost_usd'], 6)
    return tiers, coverage
