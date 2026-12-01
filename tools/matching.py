#!/usr/bin/env python3
"""Shared local queue for Codex/Claude matching. See docs/parallel-matching.md."""
import match_phase
import argparse
from contextlib import contextmanager
import contextvars
from datetime import datetime, timezone
import xplat
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import threading
from types import SimpleNamespace
import uuid

ROOT = Path(__file__).resolve().parent.parent
TARGET = re.compile(r'\w+/\w+\Z')


def unmatchable(target):
    """Reason a target can't be queued, or None. Missing files mean unknown, not excluded."""
    from library import is_library
    tu, fn = target.split('/')
    asm = ROOT / 'asm/nonmatchings' / (target + '.s')
    if asm.is_file():
        text = asm.read_text(errors='replace')
        if text.startswith('/* Handwritten function */') and re.search(
                r'^\s*/\*[^\n]*?\*/\s*(?:syscall|ei|di|sync|break|mtc0|mfc0)\b[^\n]*'
                r'/\* handwritten instruction \*/', text, re.M):
            return 'handwritten asm'
    if is_library(tu, fn):
        return 'SDK/library code (stays asm, CONTEXT open decision)'
    src = ROOT / 'src' / (tu + '.c')
    if src.is_file() and not re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', src.read_text()):
        return 'not INCLUDE_ASM in src/' + tu + '.c'
    return None


def now():
    return datetime.now(timezone.utc).isoformat()


def command(args, **kw):
    return subprocess.run(args, cwd=ROOT, stdin=subprocess.DEVNULL, check=True, **kw)


BUILD_GATES = [['ninja'], [sys.executable, 'tools/check.py', 'build/SLUS_202.46', 'disc/SLUS_202.46'],
               [sys.executable, 'tools/coverage.py', '--check']]


def build_gates(logpath):
    """Full build, byte check and coverage check; raises on the first failure."""
    with Path(logpath).open('w') as log:
        for args in BUILD_GATES:
            command(args, stdout=log, stderr=subprocess.STDOUT)


def build_key():
    """Content hash of everything the gates build from (asm/ excluded: it only changes on a
    re-split, which is a coordinator step that must not overlap integration)."""
    paths = [*ROOT.glob('src/*.c'), *ROOT.glob('include/**/*'), *ROOT.glob('config/**/*'),
             *ROOT.glob('tools/*.py'), *ROOT.glob('tools/*.sh'), ROOT / 'build.ninja', ROOT / 'configure.py']
    return hash_paths(paths)


def revision():
    return command(['git', 'rev-parse', 'HEAD'], capture_output=True, text=True).stdout.strip()


def matching_inputs():
    """Content hash of shared matching inputs; unrelated commits do not reset retries."""
    paths = [*ROOT.glob('include/**/*'), *ROOT.glob('config/**/*'),
             *ROOT.glob('tools/*.py'), ROOT / 'docs/matching-worker.md', ROOT / 'tools/mwcc.sh']
    return hash_paths(paths)


def hash_paths(paths):
    h = hashlib.sha256()
    for p in sorted(set(paths)):
        if p.is_file():
            h.update(str(p.relative_to(ROOT)).encode() + b'\0' + p.read_bytes() + b'\0')
    return h.hexdigest()


def target_inputs(target, shared):
    tu = target.split('/')[0]
    return shared + ':' + hash_paths([ROOT / 'src' / (tu + '.c'),
                                      ROOT / 'asm/nonmatchings' / (target + '.s')])


class Queue:
    def __init__(self, path):
        self.path = Path(path)
        self.path.mkdir(parents=True, exist_ok=True)

    @contextmanager
    def state(self):
        """R144: tasks live in <queue>/matching.db; yields the same {'version','tasks'} dict, saved atomically."""
        import match_db
        with match_db.tasks_state(self.path) as data:
            yield data

    @contextmanager
    def integration(self, shared=False):
        with (self.path / 'integration.lock').open('a+') as lock:
            try:
                xplat.lock(lock, shared=shared, block=False)
            except BlockingIOError:
                raise ValueError('integration/context lock busy; continue other work and retry later')
            yield

    def add(self, targets):
        added = []
        with self.state() as s:
            for target in targets:
                if not TARGET.fullmatch(target):
                    raise ValueError('invalid target: ' + target)
                if target not in s['tasks']:
                    added.append(target)
                s['tasks'].setdefault(target, {'status': 'available', 'history': [], 'created': now()})
            self.exclude(s)
        return added

    @staticmethod
    def exclude(s):
        for target, task in s['tasks'].items():
            if task['status'] == 'available' and (reason := unmatchable(target)):
                task.update(status='excluded', result=reason)
                task['history'].append({'event': 'excluded', 'time': now(), 'reason': reason})

    def claim(self, owner, supervisor=False, retry_reason='', evidence=None, prefer_tu=None, supervisor_run=None,
              targets=None, retry_submitted=False, max_diff=None, max_visits=None, attempt_limit=None):
        shared = matching_inputs() if supervisor else None
        info = band_info(self.path) if max_diff is not None or supervisor else None
        band = max_diff is not None
        rank = band_info_tu(self.path) if band else None  # R198: route on the TU-context diff
        claimed = unpark = None
        with self.state() as s:
            self.exclude(s)
            rows = list(s['tasks'].items())
            if band:
                # R181: model band only (0 < best diff <= max_diff, unparked), nearest bucket first,
                # same TU preferred inside a bucket so batches keep family context. R182: a new
                # --retry-reason also offers parked targets (one more visit per hypothesis).
                def key(t):
                    diff, parked = rank.get(t, (None, None))
                    return band_index(diff, parked and not retry_reason, max_diff)
                rows = [(t, task) for t, task in rows if key(t) is not None]
                rows.sort(key=lambda row: (key(row[0]), bool(prefer_tu) and row[0].split('/')[0] != prefer_tu,
                                           rank[row[0]][0], row[0]))
            elif prefer_tu:
                rows.sort(key=lambda row: row[0].split('/')[0] != prefer_tu)
            for target, task in rows:
                if targets and target not in targets:
                    continue
                if retry_submitted and not supervisor and task['status'] == 'submitted' and task.get('result') != 'MATCH':
                    retry_seed(task, self.path)
                # R182: supervised band runs also revisit near misses other runners left submitted.
                near_miss = (supervisor and band and task['status'] == 'submitted'
                             and task.get('result') != 'MATCH')
                if task['status'] != 'available' and not near_miss:
                    continue
                if supervisor:
                    best_now, parked = info.get(target, (None, None))
                    if parked and not retry_reason:
                        continue
                    fingerprint = target_inputs(target, shared)
                    attempts = task.get('supervisor_attempts', [])
                    if visit_block(attempts, fingerprint, retry_reason, best_now, max_visits, supervisor_run):
                        continue
                    if near_miss:
                        retry_seed(task, self.path)
                    previous = attempts[-1].get('evidence') if attempts else None
                    task.setdefault('supervisor_attempts', []).append(dict(
                        inputs=fingerprint, hypothesis=retry_reason, evidence=evidence,
                        run=supervisor_run, time=now(), best_before=best_now))
                    task['previous_evidence'] = previous
                    unpark = target if parked else None
                task.update(status='claimed', owner=owner, token=uuid.uuid4().hex,
                            claimed=now(), heartbeat=now(), phase=None,
                            attempt_limit=attempt_limit, visit_runs=0)
                task['history'].append({'event': 'claimed', 'owner': owner, 'time': now()})
                claimed = {'target': target, **task}
                break
            else:
                claimed = None
        if claimed:
            if unpark:
                import match_db
                con = match_db.connect(match_db.db_path(self.path))
                try:
                    match_db.unpark(con, unpark, f'claimed by {owner} with retry reason: {retry_reason}')
                finally:
                    con.close()
            return claimed
        if targets:
            # R53: an exact target that exists is not an empty queue; say why it was skipped.
            raise ValueError('target not available: ' + '; '.join(
                f"{t}: {skip_reason(s['tasks'][t])}" if t in s['tasks'] else f'{t}: not seeded' for t in targets))
        if max_diff is not None:
            raise ValueError(f'no available tasks in the model band (0 < best diff <= {max_diff}, unparked); '
                             'run CPU tiers on no-draft targets or inspect `matching.py bands`')
        raise ValueError('no available tasks; seed more work or inspect blocked attempts')

    def owned(self, s, target, owner, token):
        task = s['tasks'][target]
        if task.get('owner') != owner or task.get('token') != token:
            raise ValueError('claim owner/token mismatch')
        return task


def diff_score(result):
    """'MATCH' -> 0, 'diff=N' -> N, anything else None."""
    if result == 'MATCH':
        return 0
    m = re.fullmatch(r'diff=(\d+)', str(result or ''))
    return int(m.group(1)) if m else None


def visit_block(attempts, fingerprint, retry_reason, best_now, max_visits=None, supervisor_run=None):
    """R182: None when another supervised visit is allowed, else why the target is skipped.

    A new retry reason (per input version) always earns one visit, even past the cap. Otherwise a revisit
    needs fewer than max_visits earlier visits and either a lower best diff than at the last visit's start
    or changed inputs. Visits recorded before R182 carry no best_before and never count as improved."""
    if supervisor_run and any(a.get('run') == supervisor_run for a in attempts):
        return 'already assigned in this run'
    seen = any(a.get('inputs') == fingerprint and a.get('hypothesis') == retry_reason for a in attempts)
    if retry_reason and not seen:
        return None
    if not attempts:
        return None
    if max_visits is not None and len(attempts) >= max_visits:
        return f'visit cap {max_visits} reached'
    last = attempts[-1]
    improved = ('best_before' in last and best_now is not None
                and (last['best_before'] is None or best_now < last['best_before']))
    if improved or not seen:
        return None
    return 'no improvement and inputs unchanged since the last visit'


def improved_since(before, after):
    return after is not None and (before is None or after < before)


def record_visit(q, target, run, hypotheses='', model=None, tokens_in=None, tokens_out=None, cost=None,
                 max_visits=None, cache_read=None):
    """R182: close a supervised visit: best diff after, tried hypotheses, tokens; park when it did not help."""
    import match_db
    best_after = band_info(q.path).get(target, (None, None))[0]
    with q.state() as s:
        task = s['tasks'][target]
        visits = task.get('supervisor_attempts', [])
        visit = next((v for v in reversed(visits) if v.get('run') == run), None)
        if visit is None:
            raise ValueError(f'{target}: no visit recorded for run {run}')
        before = visit.get('best_before')
        visit.update(best_after=best_after, tokens_in=tokens_in, tokens_out=tokens_out, cost_usd=cost, model=model,
                     cache_read=cache_read)
        text = ' '.join(str(hypotheses or '').split())[:400]
        if text:
            visit['hypotheses'] = text
            task['hypotheses'] = (task.get('hypotheses', []) + [text])[-8:]
        n = len(visits)
        if best_after == 0:
            park = None
        elif not improved_since(before, best_after):
            park = f'R182: visit {n} did not improve (best {before} -> {best_after})'
        elif max_visits is not None and n >= max_visits:
            park = f'R182: visit cap {max_visits} reached (best {best_after})'
        else:
            park = None
        fingerprint = visit.get('inputs')
    if park:
        con = match_db.connect(match_db.db_path(q.path))
        try:
            match_db.park(con, target, park, fingerprint)
        finally:
            con.close()
    log_attempt(q, kind='visit', target=target, model=model, tokens_in=tokens_in, tokens_out=tokens_out,
                cost_usd=cost, cache_read=cache_read, diff_before=before, diff_after=best_after, run_id=run,
                outcome='match' if best_after == 0 else 'parked' if park else 'improved')
    return {'target': target, 'visit': n, 'best_before': before, 'best_after': best_after, 'parked': park}


BAND_EDGES = (5, 20)  # R181: nearest-first buckets; 2026-11-20 yield 39% / 20% / 13% per attempt


def band_info(path):
    """R181: {target: (best_diff, parked_reason)} for queued targets (read-only, outside the claim tx)."""
    import match_db
    db = match_db.db_path(path)
    if not db.is_file():
        return {}
    con = match_db.connect(db, readonly=True)
    try:
        return {r['target']: (r['best_diff'], r['parked_reason'])
                for r in con.execute('SELECT target,best_diff,parked_reason FROM targets WHERE queued=1')}
    finally:
        con.close()


TU_CAUSES = ROOT / 'try/reports/diff_causes/cache.json'  # R198: tools/diff_causes.py TU-context re-scores
TU_SRC = ROOT / 'src'
TU_COMPILE = -1  # band_info(tu_context=True): the retained draft does not compile in its TU (repair first)


def band_info_tu(path):
    """R198: band_info with the TU-context diff (tools/diff_causes.py, the integration splice) in place of the
    isolated best_diff, where the cache scored the draft text stored now against the current TU source.
    A draft that does not compile in its TU gets TU_COMPILE, so band routing skips it; no valid re-score keeps
    the stored diff. Record keeping (visits, parking) keeps using band_info."""
    import match_db
    info = band_info(path)
    db = match_db.db_path(path)
    if not info or not db.is_file() or not TU_CAUSES.is_file():
        return info
    from diff_causes import sha as short_sha
    from mwcc_seeded import cache_epoch
    try:
        cache = json.loads(TU_CAUSES.read_text())
    except (OSError, ValueError):
        return info
    con = match_db.connect(db, readonly=True)
    try:
        texts = {r['target']: r['best_draft_text'] for r in con.execute(
            'SELECT target, best_draft_text FROM targets WHERE queued=1 AND best_draft_text IS NOT NULL')}
    finally:
        con.close()
    src_sha = {}
    out = dict(info)
    for t, text in texts.items():
        rec = cache.get(t)
        if not rec or not rec.get('key') or t not in out:
            continue
        tu = t.split('/')[0]
        if tu not in src_sha:
            f = TU_SRC / (tu + '.c')
            src_sha[tu] = short_sha(f.read_text(errors='replace')) if f.is_file() else None
        if rec['key'] != short_sha(text) + ':' + str(src_sha[tu]) + cache_epoch(tu):
            continue  # stale: the draft or the TU changed since the re-score
        diff = TU_COMPILE if rec.get('primary') == 'compile' else rec.get('diff')
        out[t] = (diff, out[t][1])
    return out


def band_index(diff, parked, max_diff):
    """Bucket for a model-eligible target, else None (no draft, MATCH, over max_diff or parked)."""
    if parked or diff is None or diff <= 0 or diff > max_diff:
        return None
    return next((i for i, edge in enumerate(BAND_EDGES) if diff <= edge), len(BAND_EDGES))


def band_label(diff, parked, max_diff):
    if parked:
        return 'parked'
    if diff == TU_COMPILE:
        return 'tu-compile (repair first)'
    if diff is None:
        return 'no-draft (CPU tiers first)'
    if diff == 0:
        return 'match (integrate)'
    i = band_index(diff, parked, max_diff)
    if i is None:
        return f'far (>{max_diff}, not sent to models)'
    lo = ([0] + [e for e in BAND_EDGES])[i] + 1
    hi = BAND_EDGES[i] if i < len(BAND_EDGES) else max_diff
    return f'{lo}-{hi}'


def band_plan(q, max_diff, limit=20):
    """R181 dry-run view: band counts over available targets and the first `limit` in claim order."""
    import match_db
    info = band_info_tu(q.path)
    avail = [t for t, task in match_db.read_tasks(q.path).items() if task.get('status') == 'available']
    counts = {}
    for t in avail:
        label = band_label(*info.get(t, (None, None)), max_diff)
        counts[label] = counts.get(label, 0) + 1
    eligible = sorted((t for t in avail if band_index(*info.get(t, (None, None)), max_diff) is not None),
                      key=lambda t: (band_index(*info[t], max_diff), info[t][0], t))
    return {'max_diff': max_diff, 'available': len(avail), 'eligible': len(eligible), 'counts': counts,
            'order': [{'target': t, 'best_diff': info[t][0], 'band': band_label(*info[t], max_diff)}
                      for t in eligible[:limit]]}


def skip_reason(task):
    status = task['status']
    if status == 'submitted' and task.get('result') != 'MATCH':
        return f"already submitted ({task.get('result')}); use --retry-submitted"
    if status in ('claimed', 'running'):
        return f"{status} by {task.get('owner')}"
    return status + (f" ({task['result']})" if task.get('result') else '')


def retry_seed(task, queue_path=None):
    """R52: return a submitted non-MATCH task to available, keeping the best draft so far as seed."""
    import match_db
    try:
        qp = queue_path or default_queue()
        draft = (match_db.materialize(qp, task['draft_sha256']) if task.get('draft_sha256') else None) \
            or match_db.task_draft(qp, task)
    except (OSError, ValueError, KeyError, IndexError, TypeError):
        draft = None
    score, seed = diff_score(task.get('result')), task.get('seed') or {}
    if draft and Path(draft).is_file() and score is not None and (seed.get('score') is None or score <= seed['score']):
        seed = {'draft': str(draft), 'score': score}
    task['history'].append({'event': 'retry submitted', 'time': now(), 'seed': seed or None,
                            'previous': {k: v for k, v in task.items() if k != 'history'}})
    task.update(status='available', owner=None, token=None, worker_pid=None, phase=None, seed=seed or None)


def default_queue():
    # Worktrees use their common main repository, not independent queues.
    common = command(['git', 'rev-parse', '--git-common-dir'], capture_output=True, text=True).stdout.strip()
    return (ROOT / common).resolve().parent / 'try' / 'matching'


def ensure_inputs():
    dirty = command(['git', 'status', '--porcelain', '--', 'src', 'include', 'config',
                     'tools/automatch.py', 'tools/automatch_variants.py',
                     'tools/match_worker.py', 'tools/cmpfn.py', 'tools/mwcc_seeded.py',
                     'tools/tucmp.py'], capture_output=True, text=True).stdout
    if dirty:
        raise ValueError('matching inputs have uncommitted changes; wait for their owner')


@contextmanager
def worker_heartbeat(q, a, interval=15):
    stop = threading.Event()
    errors = []
    def refresh():
        while not stop.wait(interval):
            try:
                with q.state() as s:
                    task = q.owned(s, a.target, a.owner, a.token)
                    if task['status'] != 'running': return
                    task['heartbeat'] = now()
            except Exception as exc:
                errors.append(exc)
                return
    thread = threading.Thread(target=refresh, daemon=True)
    thread.start()
    try:
        yield
    finally:
        stop.set()
        thread.join()
    if errors: raise errors[0]


def set_phase(q, target, owner, token, value):
    phase = match_phase.clean(value) if value is not None else None
    if value is not None and phase is None:
        raise ValueError('invalid phase')
    with q.state() as state:
        task = q.owned(state, target, owner, token)
        if phase and task['status'] not in ('claimed', 'running', 'submitted', 'integrating', 'verified'):
            raise ValueError('phase requires an active claim')
        task['phase'] = phase
        task['heartbeat'] = now()


def recover(q, a):
    with q.integration():
        with q.state() as s:
            task = s['tasks'][a.target]
            if task.get('owner') != a.expected_owner: raise ValueError('owner changed')
            if task['status'] in ('integrated', 'verified', 'integrating'):
                raise ValueError('integration recovery needs manual source/build inspection; see manual')
            if task['status'] in ('claimed', 'running') and not a.force:
                try:
                    age = (datetime.now(timezone.utc) - datetime.fromisoformat(task['heartbeat'])).total_seconds()
                except (KeyError, ValueError, TypeError):
                    raise ValueError('missing/invalid heartbeat; inspect worker and use --force if stopped')
                if age < a.stale_after:
                    raise ValueError('worker heartbeat is fresh; wait or inspect worker before --force')
            task['history'].append({'event': 'explicit recovery', 'time': now(), 'reason': a.reason,
                                    'previous': {k: v for k, v in task.items() if k != 'history'}})
            task.update(status='available', owner=None, token=None, worker_pid=None, phase=None)


def reopen(q, a):
    """Return a rejected task to the queue (e.g. after fixing the tool that rejected it)."""
    with q.state() as s:
        task = s['tasks'][a.target]
        if task['status'] != 'rejected':
            raise ValueError('only rejected tasks can be reopened; task is ' + task['status'])
        task['history'].append({'event': 'reopened', 'time': now(), 'reason': a.reason,
                                'previous': {k: v for k, v in task.items() if k != 'history'}})
        task.update(status='available', owner=None, token=None, worker_pid=None, result=None)


ATTEMPT_FIELDS = ('time', 'target', 'owner', 'tier', 'model', 'tokens_in', 'tokens_out', 'cost_usd',
                  'wall_s', 'diff_before', 'diff_after', 'outcome', 'evidence', 'limitations',
                  'kind', 'run_id', 'attempt_id', 'cache_read', 'session')
# R29: one id per target run, shared by its call/cpu records and its matching.py run summary.
RUN_ID = contextvars.ContextVar('match_run_id', default=None)


def log_attempt(q, **rec):
    """Record one scored attempt in matching.db (schema: docs/matching/attempts.md)."""
    row = {k: rec.get(k) for k in ATTEMPT_FIELDS}
    row['time'] = row['time'] or now()
    row['attempt_id'] = row['attempt_id'] or uuid.uuid4().hex
    row['run_id'] = row['run_id'] or RUN_ID.get() or os.environ.get('MATCH_RUN_ID') or row['attempt_id']
    # R55: one id per daemon invocation, so a run's targets and spend can be totalled.
    row['session'] = row['session'] or os.environ.get('MATCH_SESSION_ID')
    import match_db
    match_db.append_attempt(q.path, row)
    return row


def record_tucmp(q, target, owner, token, result, draft_text):
    """R232: one kind='tucmp' attempt for a TU-context score (tools/tucmp.py --record), so the dashboard shows the
    score integration uses instead of `run`'s standalone diff. The claim must be the caller's; nothing else changes
    (no visit_runs, no status, no best draft)."""
    with q.state() as s:
        if target not in s['tasks']:
            raise ValueError('unknown target: ' + target)
        q.owned(s, target, owner, token)
    import hashlib as _hashlib
    return log_attempt(q, target=target, owner=owner, kind='tucmp', diff_after=result,
                       outcome='match' if result == 'MATCH' else 'compile' if result == 'compile' else 'diff',
                       evidence='sha256:' + _hashlib.sha256(draft_text.encode()).hexdigest())


def attempt_meta(a):
    return {k: getattr(a, k, None) for k in ('tier', 'model', 'tokens_in', 'tokens_out', 'cost_usd', 'limitations')}


def run_task(q, a):
    # Readers may run concurrently; integration cannot change context beneath them.
    with q.integration(shared=True):
        if legacy_claim():
            raise ValueError('legacy Match ownership row is claimed; wait for its release')
        ensure_inputs()
        with q.state() as s:
            task = q.owned(s, a.target, a.owner, a.token)
            if task['status'] not in ('claimed', 'submitted', 'blocked', 'rejected'):
                raise ValueError('task is already running or in integration')
            # R182: the claim's scored-run budget is enforced here, not trusted to the worker.
            if task.get('attempt_limit') is not None and task.get('visit_runs', 0) >= task['attempt_limit']:
                raise ValueError(f"attempt limit reached for this claim ({task['attempt_limit']} scored runs)")
            if task.get('attempt_limit') is not None:
                task['visit_runs'] = task.get('visit_runs', 0) + 1
            diff_before = task.get('result')
            task.update(status='running', heartbeat=now(), worker_pid=os.getpid())
        started = datetime.now(timezone.utc)
        run = q.path  # evidence directory if attempt setup itself fails
        try:
            run = Path(tempfile.mkdtemp(prefix='cvs2-work-attempt-', dir=scratch_work_root()))  # R145: ephemeral
            assignments = run / 'assignments.json'
            assignments.write_text(json.dumps({a.owner: [a.target]}))
            py = ROOT / '.venv/bin/python'
            py_bin = str(py) if (py.is_file() and os.access(py, os.X_OK)) else sys.executable
            args = [py_bin, str(ROOT / 'tools/match_worker.py'),
                    str(assignments), a.owner]
            if a.draft:
                args += ['--draft', str(Path(a.draft).resolve())]
            with worker_heartbeat(q, a), (run / 'worker.log').open('w') as log:
                result = subprocess.run(args, cwd=ROOT, stdin=subprocess.DEVNULL,
                                        stdout=log, stderr=subprocess.STDOUT)
            output = (run / 'worker.log').read_text()
            # stderr shares the log: take the first line naming an existing .json, not line 1
            manifest_path = next((Path(l) for l in output.splitlines()
                                  if l.endswith('.json') and Path(l).is_file()), run / 'missing-manifest.json')
            manifest = json.loads(manifest_path.read_text())
            rows = manifest['candidates']
            row = rows[0] if rows else {}
            draft = Path(row.get('draft_path', run / 'missing.c'))
            comparison = row.get('comparison_result', '')
            ready = (result.returncode == 0 and manifest['smoke'] == 'MATCH' and draft.is_file()
                     and (comparison == 'MATCH' or re.fullmatch(r'diff=\d+', comparison) is not None))
            with q.state() as s:
                task = q.owned(s, a.target, a.owner, a.token)
                task.update(status='submitted' if ready else 'blocked', manifest=str(manifest_path),
                            result=row.get('comparison_result', manifest['smoke']), heartbeat=now(), phase=None)
                if ready:
                    task['draft_sha256'] = hashlib.sha256(draft.read_bytes()).hexdigest()
                task['history'].append({'event': task['status'], 'time': now(),
                                        'manifest': str(manifest_path), 'log_tail': log_tail(run / 'worker.log')})
            log_attempt(q, kind='summary', target=a.target, owner=a.owner, diff_before=diff_before,
                        diff_after=row.get('comparison_result', manifest['smoke']),
                        outcome='submitted' if ready else 'blocked', evidence=str(manifest_path),
                        wall_s=round((datetime.now(timezone.utc) - started).total_seconds(), 1),
                        **attempt_meta(a))
            print(json.dumps({'target': a.target, 'status': 'submitted' if ready else 'blocked',
                              'manifest': str(manifest_path), 'log_tail': log_tail(run / 'worker.log')}))
            if not ready:
                raise ValueError('worker failed; inspect retained log; no candidate accepted')
        except BaseException as exc:
            if 'manifest' not in locals():  # setup/worker crash: no record written above
                log_attempt(q, kind='summary', target=a.target, owner=a.owner, diff_before=diff_before, outcome='error',
                            evidence=log_tail(run / 'worker.log'), limitations=f'{type(exc).__name__}: {exc}',
                            wall_s=round((datetime.now(timezone.utc) - started).total_seconds(), 1),
                            **{k: v for k, v in attempt_meta(a).items() if k != 'limitations'})
            with q.state() as s:
                task = s['tasks'].get(a.target)
                # A recovered/reclaimed task belongs to the new worker. Never clobber it.
                if (task and task.get('owner') == a.owner and task.get('token') == a.token
                        and task['status'] == 'running'):
                    task.update(status='blocked', result=f'{type(exc).__name__}: {exc}',
                                log_tail=log_tail(run / 'worker.log'), heartbeat=now(), phase=None)
                    task['history'].append({'event': 'blocked', 'time': now(),
                                            'reason': task['result'], 'log_tail': task['log_tail']})
            raise
        finally:
            if run != q.path and not os.environ.get('MATCH_KEEP_WORK'):
                shutil.rmtree(run, ignore_errors=True)  # promoted: draft by hash into matching.db, log tail above


def scratch_work_root():
    import scratch_runs
    return scratch_runs.WORK_ROOT


def log_tail(path, size=4000):
    """Compact diagnostic kept after the work directory is deleted."""
    try:
        return Path(path).read_text(errors='replace')[-size:]
    except OSError:
        return ''


def legacy_claim():
    line = next((x for x in (ROOT / 'CONTEXT.md').read_text().splitlines()
                 if '| Match | Matching / automatch |' in x), None)
    if line is None:
        raise ValueError('CONTEXT.md has no "| Match | Matching / automatch |" ownership row')
    owner = line.split('|')[-3].strip()
    # The row's own holder may run the queue unattended (match_daemon.py --row-owner).
    return line.split('|')[-2].strip() != 'free' and owner != os.environ.get('MATCH_ROW_OWNER')


def integrate(q, a):
    """Single-target integration: a batch of one; failures re-raise for callers (match_daemon)."""
    result = integrate_batch(q, SimpleNamespace(targets=[a.target], owner=a.owner))
    if a.target in result['skipped']:
        raise result['skipped'][a.target]
    if a.target in result['rejected']:
        raise result['rejected'][a.target]
    print('Verified byte-identical replacement. Review and commit: ' + ', '.join(result.get(
        'commit_paths', ['src/' + a.target.split('/')[0] + '.c'])))
    print('Then: python3 tools/matching.py finish ' + a.target + ' --commit COMMIT')


def switch_transaction(q, target, owner, draft, original, tables, logdir):
    """Prepare and gate one switch-table replacement; retain durable rollback evidence."""
    import automatch as am
    tu, fn = target.split('/')
    config = ROOT / 'config/c_data.txt'
    src = ROOT / 'src' / (tu + '.c')
    work = logdir / 'switch'
    work.mkdir()
    data = work / 'data'
    shutil.copytree(ROOT / 'asm/data', data)
    before = config.read_text()
    names = {line.split('#')[0].strip() for line in before.splitlines()}
    if any(sym in names for _, sym, _ in tables):
        raise ValueError('switch table already listed in c_data.txt; inspect manually')
    if before and not before.endswith('\n'):
        raise ValueError('c_data.txt must end with a newline')
    candidate_config = before + ''.join(f'{sym}  # {fn} switch table ({tu}.{sec}, queue)\n'
                                        for sec, sym, _ in tables)
    temp_config = work / 'c_data.txt'
    temp_config.write_text(candidate_config)
    command([sys.executable, 'tools/strip_c_data.py', str(temp_config), str(data)])
    allowed = {f'{tu}.{sec}.s' for sec, _, _ in tables}
    changes = {}
    for original_data in (ROOT / 'asm/data').glob('*.s'):
        staged = data / original_data.name
        if staged.read_bytes() != original_data.read_bytes():
            if original_data.name not in allowed:
                raise ValueError('strip changed unrelated data: ' + original_data.name)
            changes[original_data] = staged.read_bytes()
    if set(x.name for x in changes) != allowed:
        raise ValueError('strip did not migrate every expected data section')
    new = am.splice_draft(original, tu, fn, draft)
    if not new or new.count('INCLUDE_ASM(') != original.count('INCLUDE_ASM(') - 1:
        raise ValueError('candidate did not replace exactly one assembly function')
    for sec, sym, _ in tables:
        data_file = ROOT / 'asm/data' / f'{tu}.{sec}.s'
        if not re.search(r'^nonmatching ' + re.escape(sym) + r'\b', data_file.read_text(), re.M):
            raise ValueError('switch table missing from expected data file: ' + sym)
        if re.search(r'^nonmatching ' + re.escape(sym) + r'\b', changes[data_file].decode(), re.M):
            raise ValueError('strip did not remove switch table: ' + sym)
    changes[src] = new.encode()
    changes[config] = candidate_config.encode()
    records = []
    for i, (path, after) in enumerate(changes.items()):
        prior = path.read_bytes()
        backup, candidate = work / f'{i}.before', work / f'{i}.after'
        backup.write_bytes(prior)
        candidate.write_bytes(after)
        records.append(dict(path=str(path), backup=str(backup), candidate=str(candidate),
                            before=hashlib.sha256(prior).hexdigest(), after=hashlib.sha256(after).hexdigest()))
    manifest = work / 'transaction.json'
    manifest.write_text(json.dumps(records))
    with q.state() as state:
        task = state['tasks'][target]
        task.update(status='integrating', integrator=owner, log_directory=str(logdir),
                    source_path=str(src), backup=next(x['backup'] for x in records if x['path'] == str(src)),
                    switch_transaction=str(manifest))
    try:
        from atomic_write import write_atomic
        for row in records:
            write_atomic(row['path'], Path(row['candidate']).read_text())
        command([sys.executable, 'configure.py'])
        build_gates(logdir / 'candidate.log')
    except BaseException:
        try:
            restore_switch_transaction(records, check=False)
            build_gates(logdir / 'recovery.log')
        except BaseException as recovery:
            with q.state() as state:
                state['tasks'][target]['result'] = 'switch recovery failed; manual recovery required: ' + str(recovery)
            raise
        with q.state() as state:
            state['tasks'][target].update(status='rejected', result='integration failed; switch transaction restored')
        raise
    with q.state() as state:
        task = state['tasks'][target]
        task.update(status='verified', verified_revision=revision(),
                    verified_sha256=next(x['after'] for x in records if x['path'] == str(src)),
                    candidate_sha256=next(x['after'] for x in records if x['path'] == str(src)),
                    verified_config_sha256=next(x['after'] for x in records if x['path'] == str(config)))
        task['history'].append({'event': 'verified', 'time': now(), 'logs': str(logdir), 'switch': True})
    return {'verified': [target], 'rejected': {}, 'skipped': {}, 'builds': 2,
            'logs': str(logdir), 'commit_paths': [f'src/{tu}.c', 'config/c_data.txt']}


def restore_switch_transaction(records, check=True):
    """Restore only a known tree; reject intervening edits before writing anything."""
    for row in records:
        if hashlib.sha256(Path(row['backup']).read_bytes()).hexdigest() != row['before']:
            raise ValueError('switch transaction backup changed: ' + row['backup'])
    if check:
        for row in records:
            path = Path(row['path'])
            digest = hashlib.sha256(path.read_bytes()).hexdigest()
            if digest not in (row['before'], row['after']):
                raise ValueError('switch transaction file has additional edits: ' + str(path))
            if path.is_relative_to(ROOT / 'src') or path == ROOT / 'config/c_data.txt':
                committed = command(['git', 'show', 'HEAD:' + str(path.relative_to(ROOT))], capture_output=True).stdout
                if hashlib.sha256(committed).hexdigest() != row['before']:
                    raise ValueError('HEAD changed switch transaction input: ' + str(path))
    from atomic_write import write_atomic
    for row in records:
        write_atomic(row['path'], Path(row['backup']).read_text())
    command([sys.executable, 'configure.py'])


def integrate_batch(q, a):
    """R20: rescore each submitted candidate, gate all MATCHes in one build, bisect only on failure.
    Accepted targets end verified (one pending set); failing singletons end rejected."""
    with q.integration():
        with q.state() as s:
            if any(t['status'] in ('verified', 'integrating') for t in s['tasks'].values()):
                raise ValueError('finish or explicitly repair pending integration first')
            if any(t['status'] == 'running' for t in s['tasks'].values()):
                raise ValueError('worker still running or interrupted; finish or explicitly recover its claim first')
        if legacy_claim():
            raise ValueError('legacy Match ownership row is claimed; wait for its release')
        ensure_inputs()
        import automatch as am
        logdir = Path(tempfile.mkdtemp(prefix='integration-', dir=q.path))
        originals, drafts, skipped = {}, {}, {}
        for target in dict.fromkeys(a.targets):
            try:
                with q.state() as s:
                    task = s['tasks'][target]
                    if task['status'] != 'submitted':
                        raise ValueError('integration requires a submitted candidate')
                    import match_db
                    draft = match_db.task_draft(q.path, task)
                    if draft is None:
                        raise ValueError('submitted draft is missing from the store; re-run before integration')
                    if hashlib.sha256(draft.read_bytes()).hexdigest() != task['draft_sha256']:
                        raise ValueError('submitted draft changed; re-run before integration')
                tu, fn = target.split('/')
                path = ROOT / 'src' / (tu + '.c')
                original = originals.setdefault(tu, path.read_text())
                if not re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', original):
                    raise ValueError('target is no longer unmatched')
                import draft_gate  # R186: rules before the re-score; the reason stays on the task
                reasons = draft_gate.check(target, draft.read_text(errors='replace'), original, ROOT)
                if reasons:
                    with q.state() as s:
                        s['tasks'][target]['gate_rejected'] = dict(reasons=reasons, time=now(),
                                                                   draft_sha256=s['tasks'][target].get('draft_sha256'))
                    raise ValueError('quality gate: ' + '; '.join(reasons))
                if re.search(r'^[ \t]+static\s+(?!const\b)[^=;(]*;', draft.read_text(), re.M):
                    # Uninitialized function-local static: lands in .sbss/.bss, which asm data
                    # already owns (e.g. dtx cnt.15) -> "defined in discarded section" at link.
                    raise ValueError('draft defines an uninitialized local static; use the asm data symbol via extern')
                # Re-score against current TU/context, even when original revision is old;
                # before the gates so a stale candidate skips the build.
                log = logdir / (tu + '.' + fn + '.rescore.log')
                with log.open('w') as out:
                    try:  # tucmp exits 1 on compile errors; the log says why
                        command([sys.executable, 'tools/tucmp.py', tu, fn, str(draft), '--base', revision()],
                                stdout=out, stderr=subprocess.STDOUT)
                    except subprocess.CalledProcessError:
                        pass
                text = log.read_text()
                if not text.rstrip().endswith(target + ': MATCH'):
                    if 'does not match' in text:
                        # R56 (s94 cmd_sippu_ck): a TU prototype/call with other parameters, not the batch.
                        raise ValueError('re-score compile: draft signature clashes with an existing '
                                         'declaration or call in the TU; fix the caller first; see ' + str(log))
                    raise ValueError('re-score is not MATCH against current source; see ' + str(log))
                drafts[target] = draft
            except (ValueError, KeyError, subprocess.CalledProcessError) as exc:
                skipped[target] = exc
        result = {'verified': [], 'rejected': {}, 'skipped': skipped, 'builds': 0, 'logs': str(logdir)}
        if not drafts:
            return result

        switch_targets = {t: am._fn_tables(originals[t.split('/')[0]], t.split('/')[1]) for t in drafts}
        switch_targets = {t: tables for t, tables in switch_targets.items() if tables}
        if switch_targets:
            if len(drafts) != 1:
                raise ValueError('switch-table integration requires a singleton batch')
            target, tables = next(iter(switch_targets.items()))
            build_gates(logdir / 'baseline.log')
            try:
                return switch_transaction(q, target, a.owner, drafts[target], originals[target.split('/')[0]], tables, logdir)
            except (ValueError, subprocess.CalledProcessError) as exc:
                with q.state() as state:
                    status = state['tasks'][target]['status']
                if status == 'rejected':
                    result['rejected'][target] = exc
                    return result
                if status == 'submitted':
                    result['skipped'][target] = exc
                    return result
                raise  # recovery is incomplete; retain integrating state for manual repair

        made_static = {}  # R178: target -> declarations made static
        static_ok = static_policy(drafts, originals) if getattr(a, 'auto_static', True) else {}

        def sources(chosen):
            """TU texts with the chosen candidates applied cumulatively on the originals.
            R178: an ELF-LOCAL target that static_safe accepts is declared static, so later
            callers in the TU compile against its clobber set; the gates build that tree."""
            import match_callee_order as mco
            texts = dict(originals)
            for target in chosen:
                tu, fn = target.split('/')
                new = am.splice_draft(texts[tu], tu, fn, drafts[target])
                if not new or new.count('INCLUDE_ASM(') != texts[tu].count('INCLUDE_ASM(') - 1:
                    raise ValueError('candidate did not replace exactly one assembly function')
                if static_ok.get(target):
                    new, n = mco.make_static(new, fn)
                    made_static[target] = n
                texts[tu] = new
            return texts

        green = q.path / 'green.json'  # build_key of the last tree that passed every gate (R20)
        def gates(label):
            result['builds'] += 1
            build_gates(logdir / (label + '.log'))
            green.write_text(json.dumps({'key': build_key(), 'time': now()}))
        def write(texts):
            for tu, text in texts.items():
                (ROOT / 'src' / (tu + '.c')).write_text(text)
        try:
            last = json.loads(green.read_text())['key']
        except (OSError, ValueError, KeyError):
            last = None
        if last and last == build_key():
            (logdir / 'baseline.log').write_text('skipped: tree identical to last passing gates\n')
        else:
            gates('baseline')
        for tu, text in originals.items():
            (logdir / (tu + '.original.c')).write_text(text)
        with q.state() as s:
            for target in drafts:
                s['tasks'][target].update(status='integrating', integrator=a.owner, log_directory=str(logdir),
                                          backup=str(logdir / (target.split('/')[0] + '.original.c')),
                                          source_path=str(ROOT / 'src' / (target.split('/')[0] + '.c')))
        state = {'gated': []}  # the candidate set currently on disk, and whether it passed

        def trial(chosen, label):
            try:
                write(sources(chosen))
                gates(label)
                state['gated'] = list(chosen)
                return None
            except BaseException as exc:
                if not isinstance(exc, (ValueError, subprocess.CalledProcessError)):
                    raise
                state['gated'] = None
                return exc

        def bisect(chosen, accepted, label, failed=None):
            """Find the candidates that build together with `accepted`. `failed` is the known
            failure of accepted + chosen, so that set is not rebuilt."""
            exc = failed or trial(accepted + chosen, label)
            if exc is None:
                return accepted + chosen
            if len(chosen) == 1:
                result['rejected'][chosen[0]] = exc
                return accepted
            half = len(chosen) // 2
            left = bisect(chosen[:half], accepted, label + 'a')
            # Whole left half passed: accepted + right half is the set that just failed.
            return bisect(chosen[half:], left, label + 'b', exc if left == accepted + chosen[:half] else None)

        try:
            accepted = bisect(list(drafts), [], 'candidate')
            if state['gated'] != accepted:
                write(sources(accepted))
                gates('restored' if not accepted else 'accepted')
        except BaseException:
            write(originals)
            with q.state() as s:
                for target in drafts:
                    s['tasks'][target].update(result='source restored but build recovery failed; manual recovery required')
            raise
        result['verified'] = accepted
        result['static'] = {t: made_static[t] for t in accepted if made_static.get(t)}
        if result['static'] and getattr(a, 'rescore_callers', True):
            result['rescored'] = rescore_callers(q, list(result['static']), logdir)
        with q.state() as s:
            for target in drafts:
                task = s['tasks'][target]
                tu = target.split('/')[0]
                if target in accepted:
                    text = (ROOT / 'src' / (tu + '.c')).read_bytes()
                    task.update(status='verified', verified_revision=revision(),
                                verified_sha256=hashlib.sha256(text).hexdigest(), candidate_sha256=hashlib.sha256(text).hexdigest())
                    task['history'].append({'event': 'verified', 'time': now(), 'logs': str(logdir),
                                            'batch': len(drafts), 'builds': result['builds']})
                else:
                    task.update(status='rejected', result='integration failed; source restored')
                    task['history'].append({'event': 'rejected', 'time': now(), 'logs': str(logdir)})
        return result


def callee_ready_rows(rows, ready, limit=None):
    """R178: keep rows whose target is callee-ready, add callers_blocked, order by callers
    unblocked (desc) then the incoming order (best diff)."""
    out = []
    for i, r in enumerate(rows):
        info = ready.get(r['target'])
        if info and info['ready']:
            out.append((-info['callers_blocked'], i, dict(r, callers_blocked=info['callers_blocked'])))
    out.sort(key=lambda x: x[:2])
    out = [r for _, _, r in out]
    return out[:limit] if limit else out


def static_policy(drafts, originals, root=None):
    """R178: {target: bool} - may the matched target be declared static (ELF-LOCAL, no
    asm/data or other-TU reference, not already static)? Judged on the pre-splice tree."""
    import match_callee_order as mco
    root = root or ROOT
    try:
        local, data = mco.local_funcs(root), mco.data_refs(root)
    except (OSError, subprocess.CalledProcessError):
        return {}
    local_addr = {v[0] for v in local.values()}
    texts = {p.stem: p.read_text(errors='replace') for p in sorted((root / 'src').glob('*.c'))}
    texts.update(originals)
    out = {}
    for target in drafts:
        tu, fn = target.split('/')
        p = root / 'asm/nonmatchings' / tu / (fn + '.s')
        e = mco.parse_asm(p.read_text(errors='replace'))[0] if p.exists() else None
        out[target] = mco.static_safe(fn, tu, e in local_addr, data, texts)[0]
    return out


def rescore_callers(q, static_targets, logdir, root=None):
    """R178: re-score the stored best draft of every still-asm caller of a newly static
    function in its TU against the integrated tree. Records new best diffs; returns
    {caller: 'MATCH' | diff | 'compile' | 'no draft'}."""
    import match_callee_order as mco
    import match_db
    root = root or ROOT
    texts = {p.stem: p.read_text(errors='replace') for p in sorted((root / 'src').glob('*.c'))}
    con = match_db.connect(match_db.db_path(q.path), readonly=True)
    out = {}
    try:
        for target in static_targets:
            tu, fn = target.split('/')
            for caller in mco.callers_in_tu(fn, tu, texts, root):
                key = tu + '/' + caller
                if key in out:
                    continue
                row = con.execute('SELECT best_draft_text FROM targets WHERE target=?', (key,)).fetchone()
                if not row or not row[0]:
                    out[key] = 'no draft'
                    continue
                draft = Path(logdir) / (tu + '.' + caller + '.caller.c')
                draft.write_text(row[0])
                r = subprocess.run([sys.executable, 'tools/tucmp.py', tu, caller, str(draft)], cwd=root,
                                   capture_output=True, text=True, stdin=subprocess.DEVNULL)
                (Path(logdir) / (tu + '.' + caller + '.caller.log')).write_text(r.stdout + r.stderr)
                out[key] = parse_tucmp(r.stdout, key)
    finally:
        con.close()
    return out


def parse_tucmp(text, target):
    """'MATCH', an int diff, or 'compile' from tucmp output for target."""
    for line in reversed(text.splitlines()):
        if line.startswith(target + ':'):
            v = line.split(':', 1)[1].strip()
            if v == 'MATCH':
                return 'MATCH'
            m = re.search(r'(\d+) diff', v)
            return int(m.group(1)) if m else v
    return 'compile'


def index_game_catalog(q, force=False):
    """R160: every game-code function still INCLUDE_ASM is a queued, unworked row in matching.db, so any of them can be
    selected and run without a seed step. Existing rows (attempts, status) are untouched; unmatchable ones become excluded.
    A fingerprint of the target list (meta `catalog_fp`) makes the call free when nothing changed. Returns the newly added."""
    import hashlib
    import match_db
    from library import is_library_tu
    from match_classify import remaining
    targets = sorted(t for t in remaining() if not is_library_tu(t.split('/')[0]))
    fp = hashlib.sha1('\n'.join(targets).encode()).hexdigest()
    if not force and match_db.meta_get(q.path, 'catalog_fp') == fp:
        return []
    added = q.add(targets)
    match_db.meta_set(q.path, 'catalog_fp', fp)
    return added


def cmd_index_catalog(q, a):
    synced = sync_with_source(q)
    added = index_game_catalog(q, a.force)
    print(json.dumps(dict(added=len(added), **synced)))


def cmd_seed(q, a):
    targets = a.targets
    if not targets and a.order == 'value':
        from match_classify import classify_all, rank
        with q.state() as s: existing = set(s['tasks'])
        targets = rank(classify_all(), exclude=existing, limit=a.limit)
    elif not targets:
        rows = command([sys.executable, 'tools/candidates.py', '--game', '--max', '400'], capture_output=True, text=True).stdout.splitlines()
        with q.state() as s: existing = set(s['tasks'])
        targets = [f'{tu}/{fn}' for _, tu, fn in (r.split() for r in rows) if f'{tu}/{fn}' not in existing and not unmatchable(f'{tu}/{fn}')][:a.limit]
    for t in targets:
        if not TARGET.fullmatch(t) or not (ROOT / 'asm/nonmatchings' / (t + '.s')).is_file():
            raise ValueError('unknown target: ' + t)
        if reason := unmatchable(t):
            raise ValueError(t + ': ' + reason)
    q.add(targets); print('Seeded', len(targets), 'targets')


BUNDLE_HEADROOM = 4000  # room for TU declarations and siblings once the required evidence fits


def cmd_bundle(q, a):
    """R230: a bundle whose required asm/draft/diff exceed --max-chars is rebuilt at the size
    it needs (+ headroom) instead of failing, so a worker never stops on the cap."""
    from match_bundle import bundle, BundleTooLarge
    try:
        text = bundle(a.target, a.draft, a.max_chars)
    except BundleTooLarge as error:
        if not error.needed:
            raise
        size = error.needed + BUNDLE_HEADROOM
        print(f'bundle: required evidence is {error.needed} chars > --max-chars {a.max_chars}; '
              f'rebuilt with --max-chars {size}', file=sys.stderr)
        text = bundle(a.target, a.draft, size)
    sys.stdout.write(text)


def cmd_query(q, a):
    import match_db
    con = match_db.connect(match_db.db_path(q.path), readonly=True)
    rows = match_db.query(con, a.max_diff, a.status, a.unparked, a.tu, None if getattr(a, 'callee_ready', False) else a.limit)
    if getattr(a, 'callee_ready', False):
        import match_callee_order as mco
        rows = callee_ready_rows(rows, mco.readiness_now(), a.limit)
    if a.json:
        print(json.dumps(rows))
    else:
        for r in rows:
            print(r['target'], r['status'], r['best_diff'], r['parked_reason'] or '',
                  *(['unblocks=%d' % r['callers_blocked']] if 'callers_blocked' in r else []))


def cmd_status(q, a):
    with q.state() as s:
        if a.target:
            result = s['tasks'][a.target]
        else:
            result = {t: {k: row[k] for k in ('status', 'owner', 'result') if k in row}
                      for t, row in s['tasks'].items()}
        print(json.dumps(result, indent=2))


def cmd_claim(q, a):
    if not re.fullmatch(r'[A-Za-z0-9_-]+', a.owner): raise ValueError('use an alphanumeric/hyphen/underscore owner')
    print(json.dumps(q.claim(a.owner, a.supervisor, a.retry_reason, a.evidence, a.prefer_tu,
                             a.supervisor_run, a.target, a.retry_submitted, a.max_diff, a.max_visits,
                             a.attempt_limit), indent=2))


def cmd_record_run(q, a):
    """R183: write one finished run row (status, stop reason, summary) to matching.db `runs`."""
    import match_db
    summary = None
    if a.summary:
        try:
            summary = json.loads(Path(a.summary).read_text())
            summary = {k: summary.get(k) for k in ('accepted', 'stop', 'stop_code', 'seconds', 'model_visits',
                                                   'model_visit_matches', 'accepted_per_hour')} | {'path': a.summary}
        except (OSError, ValueError):
            summary = {'path': a.summary}
    match_db.runs_upsert(q.path, a.run_id, purpose=a.purpose, status=a.status, stop_reason=a.stop_reason,
                         summary=summary, finished_at=now())


def cmd_visit(q, a):
    print(json.dumps(record_visit(q, a.target, a.run, a.hypotheses, a.model, a.tokens_in, a.tokens_out,
                                  a.cost, a.max_visits, a.cache_read)))


def cmd_best_draft(q, a):
    """R191: write the target's retained best draft (matching.db best_draft_text) to --out.
    Run manifests live in temp folders that get cleaned up; the DB copy is the durable one."""
    import match_db
    db = match_db.db_path(q.path)
    con = match_db.connect(db, readonly=True) if db.is_file() else None
    try:
        row = con.execute('SELECT best_diff, best_draft_text FROM targets WHERE target=?',
                          (a.target,)).fetchone() if con else None
    finally:
        if con:
            con.close()
    if not row or not row[1]:
        sys.exit('STOP: no stored best draft for ' + a.target)
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(row[1])
    print(json.dumps({'target': a.target, 'best_diff': row[0], 'path': str(out.resolve())}))


def cmd_bands(q, a):
    plan = band_plan(q, a.max_diff, a.limit)
    if a.json:
        print(json.dumps(plan))
        return
    print(f"available {plan['available']}, model-eligible {plan['eligible']} (0 < best diff <= {a.max_diff}, unparked; "
          "TU-context diff where diff_causes has a current re-score)")
    for label, n in sorted(plan['counts'].items()):
        print(f'  {label:32} {n}')
    for i, r in enumerate(plan['order'], 1):
        print(f"{i:4} {r['target']:48} diff={r['best_diff']:<4} {r['band']}")


def cmd_phase(q, a):
    set_phase(q, a.target, a.owner, a.token, json.loads(a.value))


def cmd_heartbeat(q, a):
    with q.state() as s:
        q.owned(s, a.target, a.owner, a.token)['heartbeat'] = now()


def cmd_run(q, a):
    run_task(q, a)


def cmd_integrate(q, a):
    integrate(q, a)


def cmd_integrate_batch(q, a):
    if a.all_submitted:
        with q.state() as s: a.targets += [t for t, row in s['tasks'].items() if row['status'] == 'submitted']
    r = integrate_batch(q, a)
    print(json.dumps({'verified': r['verified'], 'builds': r['builds'], 'logs': r['logs'],
                      'rejected': {t: str(e)[-200:] for t, e in r['rejected'].items()},
                      'skipped': {t: str(e)[-200:] for t, e in r['skipped'].items()},
                      'static': r.get('static', {}), 'rescored': r.get('rescored', {}),
                      'commit_paths': r.get('commit_paths', [])}, indent=2))
    if r['verified']:
        print('Commit the verified paths together, then finish each target with that commit.')


def cmd_finish(q, a):
    with q.integration():
        with q.state() as s:
            task = s['tasks'][a.target]
            if task['status'] != 'verified': raise ValueError('task is not verified')
            tu = a.target.split('/')[0]
            committed = command(['git', 'show', f'{a.commit}:src/{tu}.c'], capture_output=True).stdout
            command(['git', 'merge-base', '--is-ancestor', a.commit, 'HEAD'])
            if hashlib.sha256(committed).hexdigest() != task['verified_sha256']:
                raise ValueError('commit does not contain verified source')
            if task.get('verified_config_sha256'):
                records = json.loads(Path(task['switch_transaction']).read_text())
                for row in records:
                    if hashlib.sha256(Path(row['path']).read_bytes()).hexdigest() != row['after']:
                        raise ValueError('verified switch transaction file changed: ' + row['path'])
                config = command(['git', 'show', f'{a.commit}:config/c_data.txt'], capture_output=True).stdout
                if hashlib.sha256(config).hexdigest() != task['verified_config_sha256']:
                    raise ValueError('commit does not contain verified switch data configuration')
            task.update(status='integrated', commit=a.commit, phase=None)
            task['history'].append({'event': 'integrated', 'time': now(), 'commit': a.commit})


def cmd_mark_integrated(q, a):
    with q.integration():
        tu, fn = a.target.split('/')
        command(['git', 'merge-base', '--is-ancestor', a.commit, 'HEAD'])
        pattern = r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);'
        def at(rev):
            return command(['git', 'show', f'{rev}:src/{tu}.c'], capture_output=True, text=True).stdout
        if re.search(pattern, at(a.commit)) or not re.search(pattern, at(a.commit + '^')):
            raise ValueError('commit does not replace INCLUDE_ASM for ' + fn)
        with q.state() as s:
            task = s['tasks'][a.target]
            if task['status'] in ('claimed', 'integrating', 'verified'):
                raise ValueError('task is ' + task['status'] + '; finish, rollback or recover it first')
            task.update(status='integrated', commit=a.commit, owner=None, token=None, result='hand-integrated')
            task['history'].append({'event': 'hand-integrated', 'time': now(), 'commit': a.commit, 'reason': a.reason})


STALE_STATES = ('submitted', 'available', 'blocked', 'rejected')
# After the name: the parameter list, K&R parameter declarations if any (`f(wk) PLW *wk; {`), then the body.
DEFINITION_TAIL = r'\s*\([^;{)]*\)\s*(?:[^;{}()]*;\s*)*\{'


def reconcile(q, source_at, commit_for, apply=False):
    """Queue entries lag src/: a task still submitted/available/blocked/rejected whose function is
    no longer INCLUDE_ASM (and has a C definition) in HEAD was integrated outside the queue.
    source_at(tu) -> HEAD text of src/<tu>.c ('' if absent); commit_for(tu, fn) -> hash or None.
    Library rows are left to Queue.exclude. Returns [(target, old status, commit)]; with apply, marks them
    hand-integrated."""
    from library import is_library_target
    found = []
    with q.state() as s:
        for target, task in sorted(s['tasks'].items()):
            if task['status'] not in STALE_STATES or not re.fullmatch(r'\w+/\w+', target) or is_library_target(target):
                continue
            tu, fn = target.split('/')
            text = source_at(tu)
            if not text or re.search(r'INCLUDE_ASM\("[^"\n]+",\s*' + re.escape(fn) + r'\);', text):
                continue
            if not re.search(r'(?m)^[\w *]+\b' + re.escape(fn) + DEFINITION_TAIL, text):
                continue
            commit = commit_for(tu, fn)
            if not commit:
                continue
            found.append((target, task['status'], commit))
            if apply:
                task.update(status='integrated', commit=commit, owner=None, token=None, result='hand-integrated')
                task['history'].append({'event': 'hand-integrated', 'time': now(), 'commit': commit,
                                        'reason': 'reconcile: function left INCLUDE_ASM in src/'})
    return found


def head_source():
    """source_at for reconcile: HEAD text of src/<tu>.c ('' if absent), one git call per TU."""
    cache = {}

    def source_at(tu):
        if tu not in cache:
            r = subprocess.run(['git', 'show', f'HEAD:src/{tu}.c'], cwd=ROOT, capture_output=True, text=True,
                               stdin=subprocess.DEVNULL)
            cache[tu] = r.stdout if r.returncode == 0 else ''
        return cache[tu]
    return source_at


def commit_for(tu, fn):
    """commit_for for reconcile: the commit that removed fn's INCLUDE_ASM line, or None."""
    r = subprocess.run(['git', 'log', '-1', '--format=%h', f'-SINCLUDE_ASM("asm/nonmatchings/{tu}", {fn});', '--', f'src/{tu}.c'],
                       cwd=ROOT, capture_output=True, text=True, stdin=subprocess.DEVNULL)
    return r.stdout.strip() or None


def cmd_reconcile(q, a):
    with q.integration():
        for target, old, commit in reconcile(q, head_source(), commit_for, a.apply):
            print(f"{target}: {old} -> integrated ({commit}){'' if a.apply else ' [dry run]'}")


def sync_with_source(q):
    """The queue follows the sources of truth: game rows whose function already left INCLUDE_ASM in HEAD become
    integrated (reconcile; skipped while an integration holds the lock), then open rows that cannot be queued
    (library code per config/library_tus.txt, handwritten asm) become excluded. Run by index-catalog, which both
    dashboards call at start. Returns what changed."""
    try:
        with q.integration():
            integrated = reconcile(q, head_source(), commit_for, apply=True)
    except ValueError:  # integration lock busy: the next index-catalog catches up
        integrated = None
    with q.state() as s:
        before = sum(t['status'] == 'excluded' for t in s['tasks'].values())
        q.exclude(s)
        excluded = sum(t['status'] == 'excluded' for t in s['tasks'].values()) - before
    return dict(excluded=excluded, integrated=None if integrated is None else [t for t, _, _ in integrated])


def cmd_rollback(q, a):
    with q.integration():
        if legacy_claim(): raise ValueError('legacy Match row is claimed')
        with q.state() as s:
            task = s['tasks'][a.target]
            if task['status'] not in ('integrating', 'verified') or task.get('integrator') != a.expected_owner:
                raise ValueError('integration state/owner mismatch')
            if task.get('switch_transaction'):
                records = json.loads(Path(task['switch_transaction']).read_text())
                restore_switch_transaction(records)
                logpath = Path(task['log_directory']) / 'recovery.log'
            else:
                path = Path(task['source_path'])
                backup = Path(task['backup']).read_bytes()
                hashes = {hashlib.sha256(backup).hexdigest(), task.get('candidate_sha256')}
                if hashlib.sha256(path.read_bytes()).hexdigest() not in hashes:
                    raise ValueError('source has additional edits; inspect manually before recovery')
                committed = command(['git', 'show', 'HEAD:src/' + a.target.split('/')[0] + '.c'], capture_output=True).stdout
                if committed != backup:
                    raise ValueError('HEAD changed this source; inspect commits and use finish if already committed')
                path.write_bytes(backup)
                logpath = Path(task['log_directory']) / 'recovery.log'
        build_gates(logpath)
        with q.state() as s:
            task = s['tasks'][a.target]
            task.update(status='rejected', result='explicit rollback: ' + a.reason)
            task['history'].append({'event': 'rollback', 'time': now(), 'reason': a.reason})


def cmd_recover(q, a):
    recover(q, a)


def cmd_reopen(q, a):
    reopen(q, a)


def rescore_targets(q, a):
    """R199: live game targets to rescore: the given ones, or with --seeded every non-integrated one in a seeded TU
    that still has a stored draft and an INCLUDE_ASM."""
    import match_db
    from diff_causes import game_targets
    from mwcc_seeded import seeded
    con = match_db.connect(match_db.db_path(q.path), readonly=True)
    try:
        rows = {r['target']: r for r in con.execute(
            "SELECT target, status, best_diff, best_draft_text FROM targets WHERE best_draft_text IS NOT NULL")}
    finally:
        con.close()
    if a.targets:
        names = a.targets
    else:
        names = [t for t in game_targets() if seeded(t.split('/')[0])] if a.seeded else []
    return [(t, rows[t]['best_diff'], rows[t]['best_draft_text']) for t in names
            if t in rows and rows[t]['status'] != 'integrated']


def cmd_rescore(q, a):
    """R199: score each stored best draft in TU context with the current compiler (tools/tucmp.py through
    diff_causes.score); with --apply, store the score in matching.db even when it is higher than the stored one."""
    import match_db
    from concurrent.futures import ThreadPoolExecutor
    from diff_causes import score
    todo = rescore_targets(q, a)
    if not todo:
        sys.exit('STOP: nothing to rescore (give targets or --seeded)')
    work = Path(tempfile.mkdtemp(prefix='rescore-', dir=os.environ.get('MATCH_SCRATCH')))
    with ThreadPoolExecutor(a.jobs) as ex:
        scored = list(ex.map(lambda item: (item, score(item[0], item[2], work)['diff']), todo))
    changed, written = [], 0
    con = match_db.connect(match_db.db_path(q.path)) if a.apply else None
    try:
        for (t, old, text), diff in scored:
            if diff is not None and diff != old:
                changed.append({'target': t, 'old': old, 'new': diff})
                if con is not None:
                    with match_db.tx(con):
                        written += match_db.rescore(con, t, diff, source=a.source)
    finally:
        if con is not None:
            con.close()
    print(json.dumps({'scored': len(scored), 'no_score': sum(d is None for _, d in scored),
                      'changed': len(changed), 'written': written, 'apply': a.apply, 'changes': changed}, indent=1))


# Subcommand -> handler (TD-020: one function per command instead of one long if/elif).
COMMANDS = {
    'seed': cmd_seed,
    'index-catalog': cmd_index_catalog,
    'bundle': cmd_bundle,
    'status': cmd_status,
    'query': cmd_query,
    'claim': cmd_claim,
    'bands': cmd_bands,
    'best-draft': cmd_best_draft,
    'visit': cmd_visit,
    'record-run': cmd_record_run,
    'phase': cmd_phase,
    'heartbeat': cmd_heartbeat,
    'run': cmd_run,
    'integrate': cmd_integrate,
    'integrate-batch': cmd_integrate_batch,
    'finish': cmd_finish,
    'mark-integrated': cmd_mark_integrated,
    'reconcile': cmd_reconcile,
    'rollback': cmd_rollback,
    'recover': cmd_recover,
    'reopen': cmd_reopen,
    'rescore': cmd_rescore,
}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('seed'); p.add_argument('targets', nargs='*'); p.add_argument('--limit', type=int, default=30)
    p.add_argument('--order', choices=('size', 'value'), default='size', help='size: shortest first (candidates.py); value: tools/match_classify.py rank')
    p = sub.add_parser('index-catalog', help='R160: queue every game-code INCLUDE_ASM function as unworked (no seed step); free when unchanged')
    p.add_argument('--force', action='store_true')
    p = sub.add_parser('status'); p.add_argument('--target')
    p = sub.add_parser('query', help='R144: compact indexed candidate query on matching.db')
    p.add_argument('--max-diff', type=int); p.add_argument('--status'); p.add_argument('--tu'); p.add_argument('--limit', type=int)
    p.add_argument('--unparked', action='store_true'); p.add_argument('--json', action='store_true')
    p.add_argument('--callee-ready', action='store_true', help='R178: only targets with no unmatched ELF-LOCAL callee, most callers unblocked first')
    p = sub.add_parser('bundle', help='bounded prompt bundle for one target (tools/match_bundle.py)')
    p.add_argument('target'); p.add_argument('--draft'); p.add_argument('--max-chars', type=int, default=8000)
    p = sub.add_parser('claim'); p.add_argument('--owner', required=True)
    p.add_argument('--supervisor', action='store_true', help='skip targets already assigned with unchanged inputs/hypothesis')
    p.add_argument('--retry-reason', default='', help='new, explicit hypothesis; permits one assignment per input version')
    p.add_argument('--evidence', help='supervisor-owned compact evidence JSON path retained with the assignment')
    p.add_argument('--prefer-tu', help='prefer related available targets, retaining atomic claims')
    p.add_argument('--supervisor-run', help='also permit at most one assignment per target within this run')
    p.add_argument('--target', action='append', help='restrict claims to these exact targets (repeatable)')
    p.add_argument('--retry-submitted', action='store_true',
                   help='R52: also claim submitted non-MATCH targets; best draft kept as seed')
    p.add_argument('--max-diff', type=int,
                   help='R181: model band only: unparked targets with 0 < best diff <= N, nearest bucket first')
    p.add_argument('--max-visits', type=int, help='R182: supervised visits per target before a retry reason is needed')
    p.add_argument('--attempt-limit', type=int, help='R182: scored runs this claim may make (enforced by run)')
    p = sub.add_parser('record-run', help='R183: record a finished supervisor run (status, stop reason, summary)')
    p.add_argument('run_id'); p.add_argument('--purpose', default='supervisor'); p.add_argument('--status', default='completed')
    p.add_argument('--stop-reason'); p.add_argument('--summary', help='summary.json path')
    p = sub.add_parser('visit', help='R182: close a supervised visit (best after, hypotheses, tokens; parks no-progress)')
    p.add_argument('target'); p.add_argument('--run', required=True); p.add_argument('--hypotheses', default='')
    p.add_argument('--model'); p.add_argument('--tokens-in', type=int); p.add_argument('--tokens-out', type=int)
    p.add_argument('--cost', type=float); p.add_argument('--max-visits', type=int)
    p.add_argument('--cache-read', type=int, help='R184: cache-read input tokens (share of the worker)')
    p = sub.add_parser('best-draft', help='R191: write the retained best draft from matching.db to --out (read-only)')
    p.add_argument('target'); p.add_argument('--out', required=True)
    p = sub.add_parser('bands', help='R181: model-band counts and claim order for available targets (read-only)')
    p.add_argument('--max-diff', type=int, default=60); p.add_argument('--limit', type=int, default=20)
    p.add_argument('--json', action='store_true')
    for name in ['run', 'heartbeat', 'phase']:
        p = sub.add_parser(name); p.add_argument('target'); p.add_argument('--owner', required=True); p.add_argument('--token', required=True)
        if name == 'phase':
            p.add_argument('--value', required=True, help='whitelisted phase JSON, or null to clear')
        if name == 'run':
            p.add_argument('--draft')
            # Attempt-log metadata (docs/matching/attempts.md); callers that know cost supply it.
            p.add_argument('--tier'); p.add_argument('--model'); p.add_argument('--limitations')
            p.add_argument('--tokens-in', type=int); p.add_argument('--tokens-out', type=int)
            p.add_argument('--cost-usd', type=float)
    p = sub.add_parser('recover'); p.add_argument('target'); p.add_argument('--expected-owner', required=True); p.add_argument('--reason', required=True)
    p.add_argument('--stale-after', type=float, default=120, help='minimum heartbeat age in seconds')
    p.add_argument('--force', action='store_true', help='recover a confirmed stopped worker despite a fresh heartbeat')
    p = sub.add_parser('rescore', help='R199: rescore stored best drafts in TU context with the current compiler (dry run unless --apply)')
    p.add_argument('targets', nargs='*'); p.add_argument('--seeded', action='store_true', help='every live target in a seeded TU')
    p.add_argument('--jobs', type=int, default=6); p.add_argument('--apply', action='store_true')
    p.add_argument('--source', default='matching.py rescore')
    p = sub.add_parser('reopen', help='return a rejected task to available'); p.add_argument('target'); p.add_argument('--reason', required=True)
    p = sub.add_parser('integrate-batch', help='R20: gate several submitted MATCHes per build, bisect on failure')
    p.add_argument('targets', nargs='*'); p.add_argument('--owner', required=True)
    p.add_argument('--all-submitted', action='store_true', help='every submitted task')
    p.add_argument('--no-auto-static', dest='auto_static', action='store_false',
                   help='R178: do not declare newly matched ELF-LOCAL functions static')
    p.add_argument('--no-rescore-callers', dest='rescore_callers', action='store_false',
                   help='R178: skip re-scoring later callers of newly static functions')
    p = sub.add_parser('integrate'); p.add_argument('target'); p.add_argument('--owner', required=True)
    p = sub.add_parser('rollback'); p.add_argument('target'); p.add_argument('--expected-owner', required=True); p.add_argument('--reason', required=True)
    p = sub.add_parser('finish'); p.add_argument('target'); p.add_argument('--commit', required=True)
    p = sub.add_parser('reconcile', help='mark queue tasks whose function already left INCLUDE_ASM in HEAD (dry run unless --apply)')
    p.add_argument('--apply', action='store_true')
    p = sub.add_parser('mark-integrated', help='record a target matched outside the runner (legacy Match row)')
    p.add_argument('target'); p.add_argument('--commit', required=True); p.add_argument('--reason', required=True)
    a = ap.parse_args()
    os.chdir(ROOT)
    queue_path = default_queue()
    if ROOT.resolve() != queue_path.parent.parent.resolve():
        raise ValueError('run shared matching from the main checkout; worktree inputs may differ')
    q = Queue(queue_path)
    COMMANDS[a.cmd](q, a)


if __name__ == '__main__':
    try:
        main()
    except (ValueError, KeyError, subprocess.CalledProcessError) as exc:
        sys.exit('STOP: ' + str(exc))
