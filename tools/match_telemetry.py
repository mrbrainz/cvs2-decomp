#!/usr/bin/env python3
"""Read-only attempt-log aggregation shared by match_daemon report and the dashboard (R29).

Record kinds (docs/matching/attempts.md):
  call     one scored model call (cheap/strong/cross-*/serial backend)
  cpu      one tier-0 CPU pass (automatch + permuter), cost 0
  summary  matching.py run submission; repeats scores already logged by calls/cpu
  park     parking marker, not an attempt
Rows written before R29 have no `kind`; it is inferred and the row counts as legacy.
Rows whose kind cannot be inferred are `incomplete`: shown, never counted as attempts.
Unknown costs/tokens stay unknown; summary rows never add cost (no double counting).
"""
import json
import math
from pathlib import Path

KINDS = ('call', 'cpu', 'summary', 'park', 'result', 'tucmp')  # R232: tucmp = TU-context score (tucmp.py --record)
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
    return (isinstance(value, (int, float)) and not isinstance(value, bool)
            and math.isfinite(value) and value >= 0)


def read_rows(path, strict=True, max_bytes=None):
    """(rows, invalid, truncated). strict raises on a bad line (CLI); else skips (dashboard)."""
    path = Path(path)
    if path.with_name('matching.db').is_file():  # R144: attempts live in the unified store
        import match_db
        rows = list(match_db.iter_attempts(path))
        truncated = max_bytes is not None and len(rows) > max_bytes // 300
        return (rows[-(max_bytes // 300):] if truncated else rows), 0, truncated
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
        if k in ('park', 'result'):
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


class LogCache:
    """Incremental reader for the append-only attempt log (R33). Appends are parsed
    from the last offset; a smaller file, new inode or rewritten prefix (rotation,
    truncation, replacement) forces a full windowed reread. A partial last line is
    held back until its newline arrives. At most `max_bytes` of rows are kept."""
    def __init__(self, max_bytes=4 * 1024 * 1024):
        self.max_bytes, self.key, self.offset, self.rows, self.invalid = max_bytes, None, 0, [], 0
        self.truncated, self.kept, self.pending = False, 0, 0

    def _read_db(self, path):
        import match_db
        db = path.with_name('matching.db')
        st = db.stat()
        if self.key is None or self.key[0] != ('db', st.st_ino):
            self.__init__(self.max_bytes)
            self.key = (('db', st.st_ino), 0, b'')
        for rowid, row in match_db.attempts_since(path, self.offset):
            self.rows.append(row)
            self.offset = rowid
        cap = self.max_bytes // 300  # ~300 bytes per row, matching the old byte window
        if len(self.rows) > cap:
            del self.rows[:len(self.rows) - cap]
            self.truncated = True
        self.kept = len(self.rows)
        return self.rows, 0, self.truncated

    def read(self, path):
        path = Path(path)
        if path.with_name('matching.db').is_file():
            return self._read_db(path)
        try:
            st = path.stat()
        except FileNotFoundError:
            self.__init__(self.max_bytes)
            return [], 0, False
        with path.open('rb') as f:
            head = f.read(64)
            if self.key and (self.key[0], self.key[2]) == (st.st_ino, head) and st.st_size >= self.offset:
                f.seek(self.offset)
                data = f.read(st.st_size - self.offset)
            else:
                self.__init__(self.max_bytes)
                self.truncated = st.st_size > self.max_bytes
                f.seek(st.st_size - self.max_bytes if self.truncated else 0)
                data = f.read(st.st_size - (st.st_size - self.max_bytes if self.truncated else 0))
                if self.truncated:
                    data = data.split(b'\n', 1)[1] if b'\n' in data else b''
                self.offset = st.st_size - len(data)
        complete = data[:data.rfind(b'\n') + 1]  # hold back a partial final line
        self.offset += len(complete)
        self.key = (st.st_ino, st.st_size, head)
        self.pending = st.st_size - self.offset  # bytes of an unfinished final line
        for line in complete.splitlines():
            if not line.strip():
                continue
            try:
                row = json.loads(line)
                if not isinstance(row, dict):
                    raise ValueError('not a record')
            except (ValueError, UnicodeError):
                self.invalid += 1
                continue
            self.rows.append((len(line) + 1, row))
            self.kept += len(line) + 1
        while self.kept > self.max_bytes and self.rows:  # sliding window over long-lived growth
            self.kept -= self.rows.pop(0)[0]
            self.truncated = True
        return [r for _, r in self.rows], self.invalid, self.truncated


def efficiency_report(rows):
    """Usage by backend and target-run. No dollars or plan allowance inferred.

    A run is the existing per-target run_id, not a whole daemon invocation.
    Result records are required to establish integration coverage. Mixed-backend
    runs share a successful denominator; their token attribution stays separate.
    """
    results = {(r.get('run_id'), r.get('target')): r.get('outcome')
               for r in rows if kind(r) == 'result'}
    calls = [r for r in rows if kind(r) == 'call']
    def summarize(group):
        keys = {(r.get('run_id'), r.get('target')) for r in group}
        complete = all(run and (run, target) in results for run, target in keys)
        integrated = sum(results.get(key) == 'integrated' for key in keys) if complete else None
        def total(field):
            values = [r.get(field) for r in group]
            return sum(values) if all(known(v) and v >= 0 for v in values) else None
        inputs, cached, outputs = (total(f) for f in ('tokens_in', 'cache_read', 'tokens_out'))
        valid_cache = all(known(r.get('tokens_in')) and known(r.get('cache_read'))
                          and 0 <= r['cache_read'] <= r['tokens_in'] for r in group)
        excluded = inputs - cached if inputs is not None and cached is not None and valid_cache else None
        usage = dict(tokens_in=inputs, cache_read=cached, input_excluding_cache_reads=excluded,
                     tokens_out=outputs)
        return dict(calls=len(group), target_runs=len(keys),
                    function_matches=sum(matched(r) for r in group), integrated_matches=integrated,
                    unknown_integration_runs=sum(not run or (run, target) not in results for run, target in keys),
                    **usage, per_integrated_match={k: v / integrated if integrated and v is not None else None
                                                 for k, v in dict(usage, calls=len(group)).items()})
    backends, runs = {}, {}
    for r in calls:
        backend = str(r.get('model') or r.get('tier') or 'unknown')
        backends.setdefault(backend, []).append(r)
        if r.get('run_id'):
            runs.setdefault(r['run_id'], []).append(r)
    return dict(by_backend={k: summarize(v) for k, v in backends.items()},
                by_target_run={k: summarize(v) for k, v in runs.items()},
                accounting='Input includes cache reads; input excluding cache reads is not billed cost or ChatGPT plan allowance. '
                           'Unknown integration evidence yields null; zero integrated matches yields null ratios. '
                           'Backend integration denominators may overlap for mixed-backend target runs.')
