#!/usr/bin/env python3
"""CVS2 dashboard adapter (R44): read-only access to this checkout's queue, attempt log,
hand matches, git history and ELF/splat inventory. Every CVS2 path, layout, score and
workflow rule lives here; tools/match_dashboard.py only serves what an adapter returns.
Writes are the backlog board (TD-096/TD-099) and the opt-in local Qwen launcher (R84)."""
from collections import Counter
from datetime import datetime, timezone
import fcntl
import hashlib
import secrets
import signal
from urllib.request import urlopen
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import threading
import time

from match_telemetry import LogCache, aggregate, kind, known
import hand_matches
import match_progress
import match_runs
import match_phase
import match_db
import match_local
import match_queue_integrate as queue_integrate
import match_dashboard_cvs2_contract as contract
from match_dashboard_contract import validate

ROOT = Path(__file__).resolve().parents[1]
ACTIVE = {'claimed', 'running', 'integrating', 'verified'}
ATTEMPT_KEYS = ('time', 'target', 'owner', 'tier', 'model', 'tokens_in', 'tokens_out',
                'cost_usd', 'wall_s', 'diff_before', 'diff_after', 'outcome', 'limitations',
                'run_id', 'attempt_id')


def age(value):
    try:
        return max(0, time.time() - datetime.fromisoformat(value).timestamp())
    except (TypeError, ValueError):
        return None


HISTORY_LIMIT = 50  # per task in /api/status; /api/target has the full (bounded) record
LOGS = {}


def log_cache(path):
    if str(path) not in LOGS:
        LOGS[str(path)] = LogCache()
    return LOGS[str(path)]


def plain(value):
    """JSON scalars pass through; anything else (lists, dicts) becomes a short string."""
    if value is None or isinstance(value, (str, int, float, bool)):
        return value if not isinstance(value, float) or value == value and abs(value) != float('inf') else None
    return str(value)[:200]


def text(value):
    return value if isinstance(value, str) else None


OWNER_STATES = ('claimed', 'running', 'integrating')  # R233/R168: an old queue owner is not shown on other rows


def clean_task(target, task):
    if not isinstance(task, dict) or not isinstance(target, str):
        raise TypeError('task is not an object')
    history = [h for h in task.get('history') or [] if isinstance(h, dict)]
    return dict(target=target, status=text(task.get('status')) or 'unknown', owner=text(task.get('owner')),
                result=plain(task.get('result')), heartbeat=text(task.get('heartbeat')),
                commit=text(task.get('commit')), phase=match_phase.clean(task.get('phase')), heartbeat_age=age(task.get('heartbeat')),
                history_total=len(history),
                history=[{k: redact(plain(h[k])) for k in ('event', 'time', 'owner', 'reason', 'commit') if k in h}
                         for h in history[-HISTORY_LIMIT:]])


def guarded(warnings, name, compute):
    """One malformed section must not blank the page: warn and return None instead."""
    try:
        return compute()
    except Exception as error:  # noqa: BLE001 - reported to the viewer, never raised
        warnings.append(f'{name} unavailable ({type(error).__name__}); other panels still current.')
        return None


def now_panel(tasks, rows, activity):
    def usage(records):
        costs = [r.get('cost_usd') for r in records]
        known = [c for c in costs if type(c) in (int, float) and c >= 0]
        return dict(cost_usd=sum(known), known_cost=len(known), unknown_cost=len(costs)-len(known))
    def scored(records):
        return [r for r in records if kind(r) in ('call', 'cpu')]
    cards = []
    for worker in (activity or {}).get('workers', []):
        task = next(t for t in tasks if t['target'] == worker['target'])
        claimed = next((h.get('time') for h in reversed(task['history']) if h.get('event') == 'claimed'), None)
        records = scored([r for r in rows if r.get('target') == worker['target']
                          and (not claimed or (r.get('time') or '') >= claimed)])
        diffs = [score(r.get('diff_after')) for r in records]
        cards.append(dict(worker, scores=[d for d in diffs if d is not None][-40:], **usage(records)))
    runs = (activity or {}).get('daemon_runs') or []
    last = None
    if runs:
        latest = runs[0]
        # R55: the whole invocation (every target run), not only its last target run.
        ids = set(latest.get('run_ids') or [latest['run']])
        records = scored([r for r in rows if r.get('run_id') in ids])
        targets = set(latest['targets'])
        committed = {t['target'] for t in tasks if t['target'] in targets and any(
            h.get('event') in ('integrated', 'hand-integrated') and
            (h.get('time') or '') >= (latest['first'] or '') for h in t['history'])}
        last = dict(time=latest['last'], targets=latest['targets'],
                    candidate_matches=len({r['target'] for r in records if score(r.get('diff_after')) == 0}),
                    committed_matches=len(committed), **usage(records))
    skipped = {r.get('target') for r in rows if 'target-only paddub' in str(r.get('limitations') or '')}
    candidates = [dict(target=t['target'], diff=t.get('latest') or score(t.get('result')))
                  for t in tasks if t['target'] not in skipped and t['status'] not in (*ACTIVE, 'integrated', 'excluded')
                  and (t.get('latest') or score(t.get('result')) or 0) > 0]
    candidates.sort(key=lambda t: (t['diff'], t['target']))
    return dict(workers=cards, last_run=last, candidates=candidates[:5])


def ladder_matches(root):
    """Ladder integrations are recorded on the target's ladder record in matching.db."""
    out = []
    for state in [match_db.ladder_load(Path(root) / 'try/matching')]:
        for target, rec in state.items():
            done = rec.get('integrated') if isinstance(rec, dict) else None
            if not isinstance(done, dict) or not isinstance(done.get('commit'), str):
                continue
            tiers = rec.get('tiers') if isinstance(rec.get('tiers'), dict) else {}
            tier = next((k for k, t in tiers.items() if isinstance(t, dict) and t.get('score') == 0), None)
            out.append(dict(target=target, commit=done['commit'], time=text(done.get('time')),
                            tier=tier, model=text((tiers.get(tier) or {}).get('model'))))
    return out


def recent_matches(tasks, rows, series, ladder=()):
    """Queue integration is the authority; git supplies commit dates when available."""
    commits = {c['commit']: c for c in series}
    out, seen = [], set()
    for task in tasks:
        target = task['target']
        integrations = [h for h in task['history']
                        if h.get('event') in ('integrated', 'hand-integrated') and h.get('commit')]
        if not integrations and task.get('status') == 'integrated' and task.get('commit'):
            integrations = [dict(commit=task['commit'], time=None)]
        for event in integrations or ([dict(time=None)] if task.get('result') == 'MATCH'
                                      and task.get('status') in ('submitted', 'verified', 'integrating') else []):
            commit = event.get('commit')
            key = (target, commit)
            if key in seen:
                continue
            seen.add(key)
            timestamp = event.get('time')
            git = next((v for k, v in commits.items() if commit and
                        (commit.startswith(k) or k.startswith(commit))), None)
            timestamp = timestamp or (git or {}).get('time')
            evidence = [r for r in rows if r.get('target') == target and kind(r) in ('call', 'cpu')
                        and score(r.get('diff_after')) == 0
                        and (not timestamp or not r.get('time') or r['time'] <= timestamp)]
            attempt = evidence[-1] if evidence else {}
            # R55: cost of the target run that produced the match (all its attempts), not
            # only the final attempt; unknown if any attempt's cost is unknown.
            cost = attempt.get('cost_usd')
            if attempt.get('run_id'):
                costs = [r.get('cost_usd') for r in rows if r.get('run_id') == attempt['run_id']
                         and r.get('target') == target and kind(r) in ('call', 'cpu')]
                cost = sum(costs) if all(type(c) in (int, float) and c >= 0 for c in costs) else None
            out.append(dict(target=target, state='committed' if commit else 'candidate MATCH',
                            commit=commit, time=timestamp or attempt.get('time'),
                            tier=attempt.get('tier'), model=attempt.get('model'),
                            cost_usd=cost, git_recorded=git is not None))
    for match in ladder:
        commit = match['commit']
        if (match['target'], commit) in seen:
            continue
        seen.add((match['target'], commit))
        git = next((v for k, v in commits.items() if commit.startswith(k) or k.startswith(commit)), None)
        out.append(dict(target=match['target'], state='committed', commit=commit,
                        time=(git or {}).get('time') or match['time'], tier=match['tier'] or 'ladder',
                        model=match['model'], cost_usd=None, git_recorded=git is not None))
    return sorted(out, key=lambda r: r.get('time') or '', reverse=True)[:20]


def snapshot(root=ROOT, range_='all', run=None):
    queue = root / 'try/matching/queue.json'
    log = root / 'try/matching/attempts.jsonl'
    warnings, tasks, attempts = [], [], []
    try:
        if not match_db.db_path(queue).is_file() and not queue.is_file():
            raise FileNotFoundError('matching store missing')
        raw = match_db.read_tasks(queue)
        if not isinstance(raw, dict):
            raise TypeError('tasks is not an object')
        bad = 0
        for target, task in raw.items():  # whitelisted fields only: never token/manifest paths
            try:
                tasks.append(clean_task(target, task))
            except (TypeError, ValueError, AttributeError):
                bad += 1
        if bad:
            warnings.append(f'{bad} malformed queue tasks skipped.')
    except (OSError, ValueError, KeyError, TypeError):
        warnings.append('Queue unavailable or unreadable; retrying on next refresh.')
    try:
        # R33: incremental cached read; rotation/truncation/replacement trigger a full reread.
        cache = log_cache(log)
        rows, invalid, truncated = cache.read(log)
        if cache.pending:
            warnings.append(f'Partial final attempt record ({cache.pending} bytes) held until its write completes.')
        if not match_db.db_path(log).is_file() and not log.exists():
            warnings.append('No attempt log available yet.')
        if invalid:
            warnings.append(f'{invalid} incomplete/invalid attempt records skipped.')
    except OSError:
        rows, truncated = [], False
        warnings.append('Attempt log unreadable; retrying on next refresh.')
    typed = [r for r in rows if isinstance(r.get('target'), (str, type(None)))
             and isinstance(r.get('run_id'), (str, type(None))) and isinstance(r.get('time'), (str, type(None)))]
    if len(typed) < len(rows):
        warnings.append(f'{len(rows) - len(typed)} attempt records with wrong field types skipped.')
    rows = [{k: plain(v) for k, v in r.items()} for r in typed]  # lists/dicts/NaN -> str/None per field
    index = guarded(warnings, 'Target scores', lambda: target_index(rows)) or {}
    for t in tasks:
        t.update(index.get(t['target'], dict(best=None, latest=None, tiers=[], attempts=0)))
        t['score'] = score(t['result'])
    # Same aggregation as match_daemon report (tools/match_telemetry.py).
    tiers, coverage = guarded(warnings, 'Tier statistics', lambda: aggregate(rows)) or ({}, None)
    attempts = [dict({k: plain(redact(row.get(k))) for k in ATTEMPT_KEYS}, kind=kind(row) or 'incomplete')
                for row in rows[-200:]]
    # R35: hand-match annotations, separate from queue totals; no file contents served.
    hand = None
    try:
        data = hand_matches.load(root)
        hand = dict(summary=hand_matches.report(data, root), records=[
            dict({k: r[k] for k in hand_matches.FIELDS}, src=hand_matches.src_evidence(r, root))
            for r in data['records']])
    except (OSError, ValueError, KeyError, TypeError, AttributeError):
        warnings.append('No readable hand-match records (docs/hand-matches.json).')
    # R31: project-wide inventory (cached scans) kept apart from queue-only counts.
    progress = guarded(warnings, 'Progress', lambda: dict(
        project=match_progress.inventory(root),
        function_map=match_progress.function_map(tasks, root),
        session=match_progress.session(rows, tasks, match_progress.commit_series(root), range_, run),
        runs=match_progress.runs(rows),
        headlines=match_progress.headlines(rows, tasks, match_progress.match_changes(root))))
    # R30: recorded activity only; heartbeat age never proves a worker stopped.
    activity = guarded(warnings, 'Run activity', lambda: match_runs.activity(root, tasks, rows))
    events = [dict(target=t['target'], **h) for t in tasks for h in t['history']]
    events.sort(key=lambda e: e.get('time') or '', reverse=True)
    tasks.sort(key=lambda t: (t['status'] not in ACTIVE, t['target']))
    return dict(time=datetime.now(timezone.utc).isoformat(), tasks=tasks,
                counts=dict(Counter(t['status'] for t in tasks)), tiers=tiers,
                attempts=attempts[::-1], events=events[:100],
                now=guarded(warnings, 'Now', lambda: now_panel(tasks, rows, activity)),
                recent_matches=guarded(warnings, 'Recent matches', lambda: recent_matches(tasks, rows, match_progress.commit_series(root), ladder_matches(root))) or [],
                attempt_count=len(rows), coverage=coverage, hand_matches=hand, progress=progress, activity=activity, truncated=truncated, warnings=warnings)


redact = match_runs.redact


def score(value):
    """Differing lines: MATCH/0 -> 0, 'diff=N'/N -> N, anything else -> None."""
    if value in (0, 'MATCH'):
        return 0
    if isinstance(value, int) and not isinstance(value, bool):
        return value
    m = re.fullmatch(r'diff=(\d+)', str(value))
    return int(m.group(1)) if m else None


def target_index(rows):
    """Per-target best/latest scored result and tiers from call/cpu/summary records."""
    out = {}
    for row in rows:
        k, value = kind(row), score(row.get('diff_after'))
        if k not in ('call', 'cpu', 'summary') or not row.get('target'):
            continue
        t = out.setdefault(row['target'], dict(best=None, latest=None, tiers=set(), attempts=0))
        t['attempts'] += k != 'summary'
        if row.get('tier'):
            t['tiers'].add(str(row['tier']))
        if value is not None:
            t['latest'] = value
            t['best'] = value if t['best'] is None else min(t['best'], value)
    for t in out.values():
        t['tiers'] = sorted(t['tiers'])
    return out


def exists(path):
    try:
        return bool(path) and Path(path).exists()
    except (OSError, TypeError, ValueError):
        return False


def target_detail(target, root=ROOT):
    """Chronological attempts and an evidence-availability summary for one target.
    Paths, tokens, raw manifests and nested recovery records are never returned."""
    log = root / 'try/matching/attempts.jsonl'
    rows, _, windowed = log_cache(log).read(log)  # same window as /api/status
    mine = [r for r in rows if r.get('target') == target]
    try:
        task = match_db.read_tasks(root / 'try/matching').get(target)
    except (OSError, ValueError, KeyError, TypeError, AttributeError):
        task = None
    if task is None and not mine:
        return None
    history = (task or {}).get('history', [])
    timeline = [dict({k: redact(r.get(k)) for k in ATTEMPT_KEYS if k not in ('target', 'owner')},
                     kind=kind(r) or 'incomplete', score=score(r.get('diff_after')),
                     evidence_recorded=bool(r.get('evidence'))) for r in mine]
    scored = [t for t in timeline if t['kind'] in ('call', 'cpu', 'summary') and t['score'] is not None]
    counted = [t for t in timeline if t['kind'] in ('call', 'cpu')]
    reasons = [dict(time=h.get('time'), event=h.get('event'), reason=redact(h.get('reason')))
               for h in history if h.get('event') in ('blocked', 'excluded', 'rejected', 'explicit recovery', 'rollback')]
    reasons += [dict(time=r.get('time'), event='parked', reason=redact(r.get('limitations'))) for r in mine if kind(r) == 'park']
    commits = [dict(time=h.get('time'), event=h.get('event'), commit=h.get('commit'))
               for h in history if h.get('commit')]
    evidence = dict(
        manifest='recorded, file present' if exists((task or {}).get('manifest')) else
                 'recorded, file missing' if (task or {}).get('manifest') else 'none recorded',
        draft_hash='recorded' if (task or {}).get('draft_sha256') else 'none recorded',
        worker_logs=sum(1 for h in history if h.get('log')),
        attempt_evidence=sum(1 for t in timeline if t['evidence_recorded']),
        note='Availability only; manifests and logs are not served. Open IDE in the app shows drafts, source and assembly.')
    known_cost = [t['cost_usd'] for t in counted if known(t.get('cost_usd'))]
    return dict(target=target, gates=match_runs.gates(history), claim_cycles=match_runs.cycles(history), status=(task or {}).get('status'), result=(task or {}).get('result'),
                commit=(task or {}).get('commit'), in_queue=task is not None,
                first=timeline[0]['time'] if timeline else None,
                best=min((t['score'] for t in scored), default=None),
                latest=scored[-1]['score'] if scored else None,
                tiers=sorted({str(t['tier']) for t in counted if t.get('tier')}),
                models=sorted({str(t['model']) for t in counted if t.get('model')}),
                attempts=len(counted), known_cost=len(known_cost), cost_usd=round(sum(known_cost), 6),
                unknown_cost=len(counted) - len(known_cost),
                timeline=timeline[-300:], truncated=len(timeline) > 300, log_windowed=windowed,
                reasons=reasons, commits=commits, evidence=evidence)


TARGET_ID = re.compile(r'[\w.-]+/[\w.-]+')  # TU/function; anything else is never looked up
RUN_ID = re.compile(r'[0-9a-f]{32}|legacy')
LADDER_PROVIDERS = ('codex', 'claude', 'gemini')
MODEL_ID = re.compile(r'[A-Za-z0-9._:-]{1,80}')


BACKLOG_FILES = ('matching-roadmap', 'tech-debt', 'port-backlog', 'research-backlog')
BACKLOG_KEY = re.compile(r'\(window\.BACKLOGS \|\|= \{\}\)\["([^"]+)"\]')
BACKLOG_EXIT = {0: 200, 2: 400, 3: 409}
BACKLOG_ROW = re.compile(r'^\| Backlog \| [^|]+\|[^|]+\| ([^|]+?) \| ([^|]+?) \|$', re.M)
GIT_LOCK = threading.Lock()  # one sync/commit/push at a time per server


def run(root, *args, timeout=60, env=None):
    done = subprocess.run(args, cwd=root, capture_output=True, text=True, timeout=timeout, stdin=subprocess.DEVNULL, env=env)
    return done.returncode, (done.stdout + done.stderr).strip()


class RestoredLocalChild:
    """Only signal a PID whose current command still identifies this exact manifest."""
    def __init__(self, pid, manifest):
        self.pid, self.manifest = pid, Path(manifest)

    def identity(self):
        try:
            result = subprocess.run(['ps', '-p', str(self.pid), '-o', 'command='], capture_output=True,
                                    text=True, timeout=2, stdin=subprocess.DEVNULL)
            if result.returncode == 0:
                return 'matched' if 'match_daemon.py' in result.stdout and str(self.manifest) in result.stdout else 'different'
            os.kill(self.pid, 0)
        except ProcessLookupError:
            return 'dead'
        except (OSError, subprocess.TimeoutExpired):
            return 'unknown'
        return 'unknown'

    def poll(self):
        return 0 if self.identity() in ('dead', 'different') else None

    def wait(self):
        while self.poll() is None:
            time.sleep(0.25)
        return 0

    def send_signal(self, sig):
        if self.identity() != 'matched':
            raise OSError('Cannot verify this local daemon PID; no signal sent.')
        os.kill(self.pid, sig)


def library_target(target):
    """Library code stays assembly: TUs and function names in config/library_tus.txt."""
    from library import is_library_target
    return is_library_target(target)


def asm_targets(root, targets):
    """Keep live INCLUDE_ASM targets, scanning each source once per selection.

    Queue scores can outlive matches integrated outside the shared queue. Missing
    or unreadable sources cannot establish eligibility and are skipped.
    """
    sources = {}
    for target in targets:
        if not re.fullmatch(r'\w+/\w+', target):
            continue
        tu, fn = target.split('/')
        if tu not in sources:
            try:
                text = (root / 'src' / (tu + '.c')).read_text()
            except OSError:
                text = ''
            sources[tu] = set(re.findall(r'^INCLUDE_ASM\([^\n]*,\s*(\w+)\s*\);', text, re.M))
        if fn in sources[tu]:
            yield target


PICK_LIMIT = 300  # the grid shows at most this many rows
GATE_BLOCKERS = ('compile', 'diff', 'parked', 'unchanged', 'rejected')


def picked_targets(root, data):
    """R163: functions ticked in the grid, in that order: only game code that is still INCLUDE_ASM."""
    picked = data.get('targets')
    if not isinstance(picked, list) or not 1 <= len(picked) <= PICK_LIMIT or not all(
            isinstance(t, str) and re.fullmatch(r'[A-Za-z0-9_]+/[A-Za-z0-9_]+', t) for t in picked):
        raise ValueError(f'Select 1–{PICK_LIMIT} functions in the grid.')
    out = [t for t in asm_targets(root, dict.fromkeys(picked)) if not library_target(t)]
    if not out:
        raise ValueError('None of the selected functions is waiting: they are already matched or library code.')
    return out


def ladder_steps(data, llm):
    """R163: match_ladder --tiers value for the steps ticked in the runner (none given = the full pass)."""
    import match_ladder
    steps = data.get('stages')
    if steps is None:
        return '0-5' if llm else '0-3'
    if not isinstance(steps, list) or not steps or not all(s in match_ladder.STEPS for s in steps):
        raise ValueError('Choose at least one step.')
    if llm != ('t4' in steps) or ('t5' in steps and not llm):
        raise ValueError('The Model step and CPU + Model go together.')
    return ','.join(s for s in match_ladder.STEPS if s in steps or (s == 't5' and llm))


def gate_blocker(row, rec, cells, gate):
    """Why an open target is stuck, as one GATE_BLOCKERS class, else None."""
    if gate == 'rejected':
        return 'rejected'
    if gate != 'waiting':
        return None
    if row['parked_reason']:
        return 'parked'
    if row['best_diff'] is None and (rec['best_score'] is None if rec and rec.get('tiers') else cells['t0'] == 'skip'):
        return 'compile'
    why = str((rec or {}).get('gate') or '')
    return 'diff' if why.startswith('diff ') else 'unchanged' if why.startswith('unchanged-since') else None


def ladder_retry_pool(root, max_diff):
    """Functions the ladder already took through the free steps that are still asm, got within
    max_diff, and never had a Codex attempt; closest first."""
    import match_ladder_integrate as integration
    best, codex = {}, set()
    for state in [match_db.ladder_load(Path(root) / 'try/matching')]:
        for target, rec in state.items():
            if not isinstance(rec, dict) or not isinstance(rec.get('tiers'), dict):
                continue
            t4 = rec['tiers'].get('t4')
            if isinstance(t4, dict) and 'skipped' not in t4 and 'blocked' not in t4:
                codex.add(target)
            elif isinstance(t4, dict) and str(t4.get('skipped', '')).startswith('prompt too large'):
                codex.add(target)  # permanent: retrying only respins the same oversized prompt
            score_ = rec.get('best_score')
            if type(score_) is int and (target not in best or score_ < best[target]):
                best[target] = score_
    pool = sorted((s_, t) for t, s_ in best.items() if 0 < s_ <= max_diff and t not in codex
                  and re.fullmatch(r'\w+/\w+', t) and not library_target(t) and integration.unmatched(root, t))
    return [t for _, t in pool]


RANK_EXHAUSTED = 'Every Value ranked function has been tried or parked.'


def parked_targets(root):
    import match_daemon
    return set(match_daemon.parked_targets(Path(root) / 'try/matching'))


def ladder_tried(root):
    """Functions any earlier ladder run already took through the free steps."""
    return {t for t, r in match_db.ladder_load(Path(root) / 'try/matching').items()
            if isinstance(r, dict) and r.get('tiers', {}).get('t0')}


class Cvs2Adapter:
    """CVS2 telemetry, backlog actions and opt-in local matching controls.
    Caches are keyed by absolute path; local-run lifecycle is private to this adapter.
    """
    name = 'cvs2'
    page = ROOT / 'docs/matching-dashboard.html'  # ships with the tools, not the project

    def __init__(self, root=ROOT, local_run=False):
        self.root = Path(root)
        self.local_enabled = local_run
        self.local_token = secrets.token_urlsafe(32)
        self.local_lock = threading.RLock()
        self.code_mtimes = self.tool_mtimes()
        self.local_child = None
        self.local_owner = None
        self.local_row_authority = None
        self.local_stopping = False
        self.local_cleaning = False
        self.local_log = None
        self.local_manifest = None
        self.store = self.root / 'try/matching'
        self.index_catalog()
        self.restore_pipeline()

    def index_catalog(self):
        """R160: queue every game-code function as unworked in matching.db (free when unchanged); best effort."""
        try:
            run(self.root, 'python3', 'tools/matching.py', 'index-catalog', timeout=120)
        except (OSError, subprocess.TimeoutExpired):
            pass

    def restore_pipeline(self):
        """R146: the latest Qwen run comes from the matching.db runs table; a live PID is re-adopted."""
        rows = match_db.runs_list(self.store, purpose='pipeline-qwen', limit=1)
        if not rows:
            return
        row = rows[0]
        settings = row.get('settings') or {}
        manifest = Path(settings['manifest']) if settings.get('manifest') else None
        if manifest and manifest.is_file():
            self.local_manifest = manifest
            self.local_owner = settings.get('owner')
            self.local_log = manifest.with_name('daemon.log')
            if row.get('status') == 'running' and type(row.get('pid')) is int:
                self.local_child = RestoredLocalChild(row['pid'], manifest)
                self.local_cleaning = True
                threading.Thread(target=self.local_wait, args=(self.local_child, self.local_owner), daemon=True).start()
        elif row.get('status') == 'running':
            match_db.runs_upsert(self.store, row['run_id'], status='interrupted', stop_reason='work directory gone',
                                 finished_at=match_local.now())

    def local_row_owner(self):
        line = next(l for l in (self.root / 'CONTEXT.md').read_text().splitlines()
                    if '| Match | Matching / automatch |' in l)
        return line.split('|')[-3].strip() if line.split('|')[-2].strip() != 'free' else None

    def local_file_lock(self):
        self.store.mkdir(parents=True, exist_ok=True)
        lock = (self.store / 'pipeline.lock').open('a')
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            lock.close()
            raise ValueError('A local Qwen run from another dashboard is still active.') from None
        return lock

    def local_run_status(self):
        with self.local_lock:
            active = self.local_child is not None and self.local_child.poll() is None
            reason = None
            if not self.local_enabled:
                reason = 'Restart dashboard with --allow-local-run to enable local Qwen.'
            else:
                try:
                    with urlopen('http://127.0.0.1:11434/api/version', timeout=1) as r:
                        json.load(r)
                    with urlopen('http://127.0.0.1:11434/api/tags', timeout=1) as r:
                        models = json.load(r)['models']
                    if not any(m.get('name') == 'qwen2.5-coder:14b' for m in models):
                        reason = 'Ollama is missing qwen2.5-coder:14b.'
                except (OSError, ValueError, KeyError, TypeError):
                    reason = 'Ollama is unavailable on 127.0.0.1:11434.'
            if self.local_enabled and not active and not self.local_cleaning:
                try:
                    lock = self.local_file_lock()
                    lock.close()
                except ValueError as error:
                    reason = str(error)
            row = self.local_row_owner()
            if row and row != self.local_row_authority:
                reason = 'Matching / automatch is claimed by ' + row
            return dict(enabled=self.local_enabled, token=self.local_token if self.local_enabled else None,
                        active=active or self.local_cleaning, stopping=active and self.local_stopping, reason=reason,
                        exit_code=self.local_child.poll() if self.local_child else None,
                        result=self.local_run_result() if not active else None,
                        summary=self.local_summary(), history=self.local_history(),
                        launch_error=match_db.meta_get(self.store, 'pipeline_last_error') or None)

    def local_run_result(self):
        """Bounded, sanitized completion feedback, including runs too short for telemetry polling."""
        if self.local_manifest:
            summary = self.local_summary()
            if summary:
                t = summary['totals']
                return (f"Last run: {t['finished']} target(s), {t['model_calls']} model call(s); "
                        f"{t['exact_candidates']} exact, {t['integrations']} integrated, {t['parked']} parked; "
                        f"stopped: {summary.get('stop') or summary['state']}. " + (summary.get('error') or ''))
        if not self.local_log or not self.local_child:
            return None
        code = self.local_child.poll()
        if code is None:
            return None
        records, lines = [], []
        try:
            with self.local_log.open('rb') as log:
                lines = log.read().decode(errors='replace').splitlines()
            for line in lines:
                try:
                    record = json.loads(line)
                    if isinstance(record, dict):
                        records.append(record)
                except ValueError:
                    pass
        except OSError:
            pass
        calls = sum('attempt' in r for r in records)
        outcomes = [r for r in records if 'target' in r and 'status' in r]
        stop = next((r['stopped'] for r in reversed(records) if 'stopped' in r), 'unknown')
        message = f'Last run: {len(outcomes)} target(s), {calls} model call(s); stopped: {stop}.'
        if outcomes:
            last = outcomes[-1]
            mismatch = (last.get('status') == 'blocked'
                        and last.get('error') == 'matching.py run: STOP: worker failed; inspect retained log; no candidate accepted'
                        and type(last.get('score')) is int and last['score'] > 0)
            if mismatch:
                message += (f" {last['target']}: No exact match (best candidate diff={last['score']})."
                            ' Candidate not accepted by worker validation; nothing integrated.')
            else:
                message += ' ' + str(last['target']) + ': ' + str(last['status']) + '.'
                if last.get('reason') or last.get('error'):
                    message += ' ' + str(last.get('reason') or last.get('error'))
        if code:
            message += f' Daemon exited with code {code}.'
            if lines:
                message += ' ' + lines[-1]
        return redact(message)[:1000]

    def local_history(self):
        return [r['summary'] for r in match_db.runs_list(self.store, purpose='pipeline-qwen', limit=10) if r.get('summary')]

    def local_summary(self):
        if not self.local_manifest:
            return None
        manifest = match_local.read(self.local_manifest)
        if not manifest:
            return None
        if manifest.get('state') in ('launching', 'running') and self.local_child and self.local_child.poll() is not None:
            manifest.update(state='interrupted', finished=match_local.now(), stop='process ended without final record')
            match_local.save(self.local_manifest, manifest)
        summary = match_local.refresh(self.root, self.local_manifest)
        if summary and self.local_run_id:
            match_db.runs_upsert(self.store, self.local_run_id, summary=summary,
                                 status=summary.get('state') if summary.get('state') in ('running', 'completed', 'failed', 'interrupted') else None)
        return summary

    local_run_id = None

    def pipeline_folder(self, token):
        """Ephemeral run folder (targets, logs, manifest) in the OS temp area; the record lives in matching.db."""
        import scratch_runs
        folder = scratch_runs.WORK_ROOT / ('cvs2-work-pipeline-' + token)
        folder.mkdir(parents=True)
        return folder

    def local_plan(self, data):
        options = match_local.settings(data)
        if options['preset'] == 'baseline':
            return dict(schema='cvs2-local-plan-v1', options=options, targets=self.local_targets(data),
                        to_seed=[], skipped=[], stages=['CPU preflight', 'Qwen', 'retained-best repair', 'normal integration gates'],
                        limitations=['Until stops new stages/calls; current work drains.', 'No live paired quality comparison has run.'])
        mode = data.get('set')
        tasks = match_db.read_tasks(self.root / 'try/matching')
        if mode == 'rank':
            code, output = run(self.root, 'python3', 'tools/match_classify.py', '--rank', '10000', timeout=120)
            if code:
                raise ValueError('Value ranking failed.')
            candidates = [line.split()[0] for line in output.splitlines() if re.match(r'^\w+/\w+ ', line)]
        elif mode == 'blocked':
            candidates = [t for t in match_db.compile_blocked(self.store) if re.fullmatch(r'\w+/\w+', t)]
        elif mode == 'near':
            candidates = [t for t, task in tasks.items() if 0 < (score(task.get('result')) or 999) <= 8]
        elif mode == 'picked':
            candidates = picked_targets(self.root, data)
            data = dict(data, count=min(len(candidates), 100))
        elif mode == 'tu' and re.fullmatch(r'[A-Za-z0-9_]+', data.get('tu', '')):
            tu = data['tu']
            candidates = [tu + '/' + fn for fn in re.findall(r'INCLUDE_ASM\([^;]*?\b(\w+)\s*\);', (self.root / 'src' / (tu + '.c')).read_text())]
        else:
            raise ValueError('Choose near, rank, compile-blocked or a valid TU.')
        return match_local.smart_plan(self.root, data, candidates)

    def local_run_plan(self, body):
        try:
            data = json.loads(body)
            if not isinstance(data, dict) or not self.local_enabled or not secrets.compare_digest(str(data.get('token', '')), self.local_token):
                return 403, dict(error='Local-run token required.')
            return 200, dict(plan=self.local_plan(data))
        except (ValueError, OSError, TypeError, KeyError, subprocess.TimeoutExpired) as error:
            return 400, dict(error=redact(str(error))[:500])

    def local_targets(self, data, skip=()):
        mode, limit = data.get('set'), data.get('count', 1)
        if mode == 'retry':
            raise ValueError('Retry is for Auto-match only.')
        if mode == 'picked':
            data = dict(data, count=min(len(data['targets']), 100) if isinstance(data.get('targets'), list) else 1)
            limit = data['count']
        tasks = match_db.read_tasks(self.root / 'try/matching')
        if type(limit) is not int or not 1 <= limit <= 100:
            raise ValueError('Target count must be 1–100.')
        if mode == 'rank':
            code, output = run(self.root, 'python3', 'tools/match_classify.py', '--rank', '10000', timeout=120)
            if code:
                raise ValueError('Value ranking failed.')
            targets = [line.split()[0] for line in output.splitlines() if re.match(r'^\w+/\w+ ', line)]
        elif mode == 'near':
            targets = [t for t, v in tasks.items() if 0 < (score(v.get('result')) or 999) <= 8
                       ]
        elif mode == 'picked':
            targets = picked_targets(self.root, data)
        elif mode == 'tu':
            tu = data.get('tu', '')
            if not re.fullmatch(r'[A-Za-z0-9_]+', tu):
                raise ValueError('Choose a valid TU name.')
            source = self.root / 'src' / (tu + '.c')
            targets = [tu + '/' + fn for fn in re.findall(r'INCLUDE_ASM\([^;]*?\b(\w+)\s*\);', source.read_text())]
        else:
            raise ValueError('Choose near, rank or tu.')
        # Match Queue.claim eligibility before applying the requested count. Blocked,
        # unseeded and candidate-MATCH records require separate review, never auto-recovery.
        targets = [t for t in asm_targets(self.root, targets) if re.fullmatch(r'\w+/\w+', t)
                   and not library_target(t) and t in tasks and t not in skip
                   and (tasks[t].get('status') == 'available'
                        or (tasks[t].get('status') == 'submitted' and tasks[t].get('result') != 'MATCH'))][:limit]
        if not targets:
            raise ValueError('No claimable game targets in this set. Blocked, unseeded and active targets are excluded.')
        return targets

    def local_run_start(self, body):
        file_lock = None
        created_manifest = None
        with self.local_lock:
            try:
                data = json.loads(body)
                if not isinstance(data, dict):
                    raise ValueError('Expected a JSON object.')
                if not self.local_enabled or not secrets.compare_digest(str(data.get('token', '')), self.local_token):
                    return 403, dict(error='Local-run token required.')
                options = match_local.settings(data)
                state = self.local_run_status()
                if state['active'] or state['reason']:
                    return 409, dict(error=state['reason'] or 'A local run is already active.')
                file_lock = self.local_file_lock()
                plan = self.local_plan(data)
                targets = plan['targets']
                if not targets:
                    raise ValueError('No eligible targets. ' + '; '.join(r['reason'] for r in plan['skipped'][:5]))
                row = self.local_row_owner()
                if row and row != self.local_row_authority:
                    raise ValueError('Matching row ownership changed.')
                folder = self.pipeline_folder(secrets.token_hex(8))
                self.local_owner = 'dashboard-local-' + folder.name.rsplit('-', 1)[1]
                import match_daemon
                session = secrets.token_hex(16)
                self.local_run_id = 'qwen-' + session
                self.local_manifest = folder / 'run.json'
                created_manifest = self.local_manifest
                manifest = dict(schema='cvs2-local-run-v1', session=session, owner=self.local_owner,
                                state='launching', started=match_local.now(), plan=plan, seeded=[],
                                deadline=match_daemon.until_ts(options['until']),
                                source=match_local.scratch_runs.fingerprint(self.root) if (self.root / '.git').exists() else {})
                match_local.save(self.local_manifest, manifest)
                match_db.runs_upsert(self.store, self.local_run_id, purpose='pipeline-qwen', owner=self.local_owner, status='launching',
                                     started_at=manifest['started'], settings=dict(targets=targets, folder=str(folder), mode='qwen'))
                args = ['python3', 'tools/match_daemon.py', 'run', '--backend', 'local-qwen14b',
                        '--run', self.local_run_id, '--attempts', str(options['attempts']), '--until', options['until'],
                        '--retry-submitted', '--owner', self.local_owner, '--row-owner', self.local_row_authority or self.local_owner,
                        '--retry-policy', options['policy'], '--prompt-context', options['context'],
                        '--max-calls', str(options['max_calls']), '--repair-seconds', str(options['repair_seconds']),
                        '--repair-cpu-seconds', str(options['repair_cpu_seconds']), '--repair-variants', '12',
                        '--local-run-manifest', str(self.local_manifest)]
                if options['commit']:
                    args.append('--commit')
                self.local_log = folder / 'daemon.log'
                child_env = dict(os.environ, MATCH_SESSION_ID=session)
                with self.local_log.open('w') as log:
                    self.local_child = subprocess.Popen(args, cwd=self.root, stdin=subprocess.DEVNULL,
                                                        stdout=log, stderr=log, start_new_session=True, env=child_env,
                                                        pass_fds=(file_lock.fileno(),))
                # The child owns lifecycle state after launch; PID identity is a separate
                # sidecar so a very short child cannot lose its terminal record in a race.
                match_db.runs_upsert(self.store, self.local_run_id, purpose='pipeline-qwen', owner=self.local_owner,
                                     pid=self.local_child.pid if type(self.local_child.pid) is int else None,
                                     status='running', started_at=manifest['started'],
                                     settings=dict(owner=self.local_owner, manifest=str(self.local_manifest),
                                                   folder=str(folder), targets=targets, mode='qwen', **{k: options[k] for k in options if k in ('attempts', 'until', 'policy', 'context', 'commit')}))
                match_db.meta_set(self.store, 'pipeline_last_error', '')
                self.local_stopping = False
                self.local_cleaning = True
                threading.Thread(target=self.local_wait, args=(self.local_child, self.local_owner, file_lock), daemon=True).start()
                return 200, dict(started=True, plan=plan)
            except (ValueError, OSError, TypeError, subprocess.TimeoutExpired) as error:
                match_db.meta_set(self.store, 'pipeline_last_error', redact(str(error))[:500])
                if created_manifest and (self.local_child is None or self.local_child.poll() is not None):
                    manifest = match_local.read(created_manifest, {})
                    manifest.update(state='failed', finished=match_local.now(), stop='launch failed', error=redact(str(error))[:500])
                    match_local.save(created_manifest, manifest)
                if file_lock:
                    file_lock.close()
                return 400, dict(error=str(error))

    def local_wait(self, child, owner, file_lock=None):
        child.wait()  # only this exact child; never recover based on heartbeat age
        try:
            tasks = match_db.read_tasks(self.root / 'try/matching')
            for target, task in tasks.items():
                if task.get('owner') != owner or task.get('status') not in {'claimed', 'running'}:
                    continue
                pid = task.get('worker_pid')
                if pid:
                    try:
                        import os
                        os.kill(pid, 0)
                        continue  # a surviving worker must drain before recovery
                    except ProcessLookupError:
                        pass
                run(self.root, 'python3', 'tools/matching.py', 'recover', target,
                    '--expected-owner', owner, '--force', '--reason', 'dashboard child confirmed stopped')
        except (OSError, ValueError, KeyError):
            pass  # retain claims on uncertain state; manual inspection remains safe
        finally:
            with self.local_lock:
                self.local_cleaning = False
                if file_lock:
                    file_lock.close()
            try:  # R146: the run's final state outlives its temp folder
                summary = self.local_summary()
                if self.local_run_id:
                    state = (summary or {}).get('state')
                    match_db.runs_upsert(self.store, self.local_run_id, finished_at=match_local.now(),
                                         status=state if state in ('completed', 'failed', 'interrupted') else 'interrupted')
            except Exception:  # noqa: BLE001 - bookkeeping must not break the waiter
                pass

    def local_run_stop(self, body):
        with self.local_lock:
            try:
                data = json.loads(body)
                if not isinstance(data, dict):
                    raise ValueError('Expected a JSON object.')
                if not self.local_enabled or not secrets.compare_digest(str(data.get('token', '')), self.local_token):
                    return 403, dict(error='Local-run token required.')
                if self.local_child and self.local_child.poll() is None and not self.local_stopping:
                    self.local_child.send_signal(signal.SIGINT)
                    self.local_stopping = True
                return 200, dict(stopping=self.local_stopping)
            except (ValueError, OSError) as error:
                return 400, dict(error=str(error))

    # ---- R102 ladder: CPU tiers by default, Codex only with an explicit spend confirmation ----
    ladder_child = None
    ladder_integration_child = None
    ladder_integration_result = None
    ladder_integration_log = None

    def ladder_states(self):
        """R146: one store instead of per-run state files."""
        return [self.store / 'matching.db'] if (self.store / 'matching.db').is_file() else []

    ladder_run_id = None
    ladder_target_set = None

    def ladder_current(self):
        """(targets, settings) of the current/latest ladder run: memory, else the newest pipeline-ladder row."""
        if self.ladder_target_set is not None:
            return self.ladder_target_set, self.ladder_settings
        rows = match_db.runs_list(self.store, purpose='pipeline-ladder', limit=1)
        if not rows:
            return set(match_db.ladder_recent(self.store)), {}  # no run yet: the latest ladder activity
        settings = rows[0].get('settings') or {}
        return set(settings.get('targets') or []), settings

    ladder_settings = {}

    def ladder_records(self):
        targets, _ = self.ladder_current()
        return match_db.ladder_load(self.store, targets) if targets else {}

    def tool_mtimes(self):
        """{file name: mtime} of the loaded tools/ modules (the code this server actually runs)."""
        out = {}
        for mod in list(sys.modules.values()):
            f = getattr(mod, '__file__', None)
            try:
                path = Path(f).resolve() if f else None
                if path and path.parent == (self.root / 'tools').resolve():
                    out[path.name] = path.stat().st_mtime
            except (OSError, TypeError, ValueError):
                continue
        return out

    def stale_code(self):
        """Loaded modules whose file changed on disk after this server loaded them (restart needed)."""
        now = self.tool_mtimes()
        return sorted(n for n, m in self.code_mtimes.items() if now.get(n, m) > m)

    def ladder_status(self):
        import match_ladder
        import match_ladder_integrate as integration
        with self.local_lock:
            active = (self.ladder_child is not None and self.ladder_child.poll() is None) or bool(integration.active_runs(self.root))
            integrating = self.ladder_integration_child is not None and self.ladder_integration_child.poll() is None
            row = self.local_row_owner()
            reason = ('Run control is off: open the dashboard app from its build folder, or start the Python dashboard with --allow-local-run.' if not self.local_enabled
                      else 'Integrating matches.' if integrating
                      else 'Someone else is matching right now (' + row + ').' if row and row != self.local_row_authority
                      else 'A local Qwen run is in progress.' if self.local_run_active() else None)
            paths = self.ladder_states()
            current, settings = self.ladder_current()
            state = self.ladder_records()
            rows = [match_ladder.grid_row(r) for r in state.values() if isinstance(r, dict) and 'tiers' in r]
            if not active:
                for r in rows:
                    r['current'] = None
            for r in rows:  # older/manual commits carry no integration marker: reconcile with tracked source
                if r['best'] == 0 and not r.get('integrated'):
                    r['source'] = integration.source_status(self.root, r['target'])
            pending = integration.candidates(self.root, paths, only=current)
            needs_fix = {}
            pending_all = integration.candidates(self.root, paths, needs_fix)
            queued = len(queue_integrate.candidates(self.root))  # R153: daemon/supervisor MATCHes left `submitted`
            integration_result = None
            if self.ladder_integration_child and not integrating and self.ladder_integration_result:
                integration_result = match_local.read(self.ladder_integration_result, {})
                if not integration_result:
                    integration_result = dict(error='Integration stopped; see ' + str(self.ladder_integration_log.relative_to(self.root)))
            ladder_error = None
            if paths and not active and self.ladder_folder:
                log_file = self.ladder_folder / 'ladder.log'
                if log_file.is_file():
                    try:
                        for line in reversed(log_file.read_text(errors='replace').splitlines()):
                            sline = line.strip()
                            if any(k in sline for k in ('BackendError:', 'Error:', 'Traceback')):
                                ladder_error = sline
                                break
                    except Exception:
                        pass
            return dict(enabled=self.local_enabled, token=self.local_token if self.local_enabled else None,
                        integrating=integrating, pending=len(pending) + queued, pending_all=len(pending_all) + queued, integration_result=integration_result,
                        needs_fix=[dict(target=t, reason=redact(str(r or ''))[:300]) for t, r in sorted(needs_fix.items())],
                        active=active, reason=reason, tiers=match_ladder.TIERS, rows=rows[:200],
                        report=match_ladder.report(state) if state else None, settings=settings,
                        loop=dict(self.ladder_loop, remaining_s=max(0, round(self.ladder_loop['until'] - time.time()))) if self.ladder_loop else None,
                        source='try/matching/matching.db' if paths else None,
                        ladder_error=ladder_error, stale_code=self.stale_code(),
                        exit_code=self.ladder_child.poll() if self.ladder_child else None)

    def local_run_active(self):
        return (self.local_child is not None and self.local_child.poll() is None) or self.local_cleaning

    @classmethod
    def for_selection(cls, root):
        """Target selection only (no restore or waiter threads): what the CLI and the native helper call."""
        a = cls.__new__(cls)
        a.root, a.store = Path(root), Path(root) / 'try/matching'
        return a

    def ladder_targets(self, data, max_diff):
        """Auto-match picks: no library code, nothing parked or already tried by the ladder;
        near misses smallest diff first and only within the Codex cut-off."""
        import match_daemon
        if data.get('set') == 'picked':
            return picked_targets(self.root, data)
        limit = data.get('count', 1)
        if type(limit) is not int or not 1 <= limit <= 100:
            raise ValueError('How many must be 1–100.')
        skip = set(parked_targets(self.root)) | ladder_tried(self.root)
        if data.get('set') == 'retry':
            pool = [t for t in ladder_retry_pool(self.root, max_diff) if t not in parked_targets(self.root)][:limit]
            if not pool:
                pn = {'codex': 'Codex', 'claude': 'Claude', 'gemini': 'Gemini'}.get(data.get('llm_provider'), 'Codex')
                raise ValueError(f'No tried function within diff {max_diff} is waiting for {pn}. '
                                 f'Raise "Send to {pn} if diff ≤" to retry further misses.')
            return pool
        if data.get('set') == 'blocked':
            blocked_skip = parked_targets(self.root)  # compile-blocked ones were tried before; a model run is the retry
            pool = [t for t in match_db.compile_blocked(self.store) if re.fullmatch(r'\w+/\w+', t) and not library_target(t)
                    and t not in blocked_skip]
            picked = [t for t in asm_targets(self.root, pool)][:limit]
            if not picked:
                raise ValueError('No compile-blocked functions are waiting: every one has been tried or parked.')
            return picked
        if data.get('set') == 'near':
            tasks = match_db.read_tasks(self.root / 'try/matching')
            pool = sorted((score(v.get('result')), t) for t, v in tasks.items()
                          if 0 < (score(v.get('result')) or 999) <= max_diff
                          and (v.get('status') == 'available' or (v.get('status') == 'submitted' and v.get('result') != 'MATCH')))
            pool = [t for _, t in pool if re.fullmatch(r'\w+/\w+', t) and not library_target(t)]
        else:
            # Skip before the count cut, or earlier runs exhaust the first 100 picks.
            try:
                pool = self.local_targets(dict(data, count=limit), skip)
            except ValueError:
                if data.get('set') == 'rank':
                    raise ValueError(RANK_EXHAUSTED) from None
                raise
        picked = [t for t in asm_targets(self.root, pool) if t not in skip][:limit]
        if not picked and data.get('set') == 'rank':
            raise ValueError(RANK_EXHAUSTED)
        if not picked:
            raise ValueError('No new functions to try in this set: everything close enough has been tried or parked. '
                             'Try Value ranked or One TU.')
        return picked

    def ladder_start(self, body):
        with self.local_lock:
            try:
                data = json.loads(body)
                if not isinstance(data, dict):
                    raise ValueError('Expected a JSON object.')
                if not self.local_enabled or not secrets.compare_digest(str(data.get('token', '')), self.local_token):
                    return 403, dict(error='Local-run token required.')
                state = self.ladder_status()
                if state['active'] or state['reason']:
                    return 409, dict(error=state['reason'] or 'A ladder run is already active.')
                llm = data.get('llm') is True or data.get('codex') is True
                calls = data.get('llm_calls', data.get('codex_calls', 20))
                provider = (data.get('llm_provider') or 'codex').strip().lower() if isinstance(data.get('llm_provider'), (str, type(None))) else ''
                model = (data.get('llm_model') or '').strip() or None if isinstance(data.get('llm_model'), (str, type(None))) else ''
                if provider not in LADDER_PROVIDERS or (model is not None and not MODEL_ID.fullmatch(model)):
                    raise ValueError('Choose a valid LLM provider (codex, claude, gemini) and model.')
                pn = {'codex': 'Codex', 'claude': 'Claude', 'gemini': 'Gemini'}.get(provider, 'Codex')
                if data.get('set') == 'retry' and not llm:
                    raise ValueError(f'Retry sends functions the free pass already tried to {pn}: choose CPU + Model.')
                if llm and data.get('confirm') != 'spend':
                    return 400, dict(error=f'{pn} tier needs the spend confirmation.')
                if llm and (type(calls) is not int or not 1 <= calls <= 100):
                    raise ValueError(f'{pn} call cap must be 1-100.')
                perm, max_diff = data.get('perm_time', 0), data.get('max_diff', 8)
                if type(perm) is not int or not 0 <= perm <= 900 or type(max_diff) is not int or not 1 <= max_diff <= 40:
                    raise ValueError('Permuter 0-900 s, gate diff 1-40.')
                tiers = ladder_steps(data, llm)
                targets = self.ladder_targets(data, max_diff)
                folder = self.pipeline_folder(secrets.token_hex(8))
                settings = dict(set=data.get('set'), tu=data.get('tu') if data.get('set') == 'tu' else None,
                                llm=llm, llm_calls=calls if llm else None, codex=llm, codex_calls=calls if llm else None,
                                perm_time=perm, max_diff=max_diff,
                                llm_provider=provider if llm else None, llm_model=model if llm else None,
                                targets=len(targets), started=match_local.now())
                self.ladder_target_set, self.ladder_settings = set(targets), settings
                self.ladder_run_id = folder.name
                match_db.runs_upsert(self.store, folder.name, purpose='pipeline-ladder', owner='dashboard', status='running',
                                     started_at=settings['started'], settings=dict(settings, targets=targets, folder=str(folder), mode='llm' if llm else 'cpu'))
                args = ['python3', 'tools/match_ladder.py', 'run', '--run', folder.name,
                        '--perm-time', str(perm), '--max-diff', str(max_diff), '--tiers', tiers]
                if data.get('set') == 'picked':
                    args.append('--rerun')
                if llm:
                    args += ['--llm', '--llm-calls', str(calls), '--llm-provider', provider]
                    if model:
                        args += ['--llm-model', model]
                with (folder / 'ladder.log').open('w') as log:
                    self.ladder_child = subprocess.Popen(args, cwd=self.root, stdin=subprocess.DEVNULL, stdout=log,
                                                         stderr=log, start_new_session=True)
                self.ladder_folder = folder
                threading.Thread(target=self.ladder_finish, args=(self.ladder_child, folder.name), daemon=True).start()
                return 200, dict(started=True, targets=targets, llm=llm, codex=llm,
                                 llm_provider=provider if llm else None, llm_model=model if llm else None)
            except (ValueError, OSError, TypeError, KeyError, subprocess.TimeoutExpired) as error:
                return 400, dict(error=redact(str(error))[:500])

    def ladder_finish(self, child, run_id):
        code = child.wait()
        try:
            match_db.runs_upsert(self.store, run_id, finished_at=match_local.now(),
                                 status='completed' if code == 0 else 'interrupted' if code in (-2, 130) else 'failed')
        except Exception:  # noqa: BLE001
            pass

    # ---- Ladder loop: repeated seeded Codex rounds until a deadline or a total call budget ----
    ladder_folder = None
    ladder_loop = None
    ladder_loop_stop = None

    def ladder_loop_start(self, body):
        try:
            data = json.loads(body)
            if not isinstance(data, dict):
                raise ValueError('Expected a JSON object.')
            if not self.local_enabled or not secrets.compare_digest(str(data.get('token', '')), self.local_token):
                return 403, dict(error='Local-run token required.')
            provider = (data.get('llm_provider') or 'codex').strip().lower() if isinstance(data.get('llm_provider'), (str, type(None))) else 'codex'
            pn = {'codex': 'Codex', 'claude': 'Claude', 'gemini': 'Gemini'}.get(provider, 'Codex')
            if data.get('confirm') != 'spend':
                return 400, dict(error=f'The {pn} loop needs the spend confirmation.')
            minutes, total = data.get('minutes'), data.get('total_calls')
            if type(minutes) is not int or not 1 <= minutes <= 720 or type(total) is not int or not 1 <= total <= 1000:
                raise ValueError('Loop 1-720 minutes, total Codex calls 1-1000.')
            with self.local_lock:
                if self.ladder_loop and self.ladder_loop['active']:
                    return 409, dict(error='A ladder loop is already running.')
            round_ = dict(data, codex=True)
            round_.pop('minutes'); round_.pop('total_calls')
            code, res, seeded = self.ladder_round(round_, total)
            if code != 200:
                return code, res
            with self.local_lock:
                self.ladder_loop_stop = threading.Event()
                self.ladder_loop = dict(active=True, until=time.time() + minutes * 60, total_calls=total, used_calls=0,
                                        rounds=1, targets=len(res['targets']), seeded=seeded, stopped=None)
                threading.Thread(target=self.ladder_loop_run, args=(round_, self.ladder_loop_stop), daemon=True).start()
            return 200, dict(started=True, targets=res['targets'], minutes=minutes, total_calls=total)
        except (ValueError, TypeError) as error:
            return 400, dict(error=redact(str(error))[:500])

    def ladder_round(self, round_, calls):
        """Start one loop round (R160: every game function is already indexed in matching.db, so no seeding)."""
        body = json.dumps(dict(round_, codex_calls=min(round_.get('codex_calls', 20), calls))).encode()
        code, res = self.ladder_start(body)
        return code, res, 0

    def ladder_round_calls(self):
        import match_ladder
        state = self.ladder_records()
        rep = match_ladder.report(state) if state else {}
        return rep.get('llm_calls', rep.get('codex_calls', 0))

    LIMIT_RE = re.compile(r'(usage|session|rate|quota|token)[ _-]?limit|limit (reached|exceeded)|hit your limit|too many requests|\b429\b|quota', re.I)
    claim_wait_s, claim_poll_s = 600, 15

    def ladder_round_limit(self):
        """First tier-4 error in the last round's state that is a provider limit (not our own max-N-calls cap), else None."""
        for rec in self.ladder_records().values():
            blocked = ((rec.get('tiers') or {}).get('t4') or {}).get('blocked') or ''
            if blocked and not (blocked.startswith('max-') and blocked.endswith('-calls')) and self.LIMIT_RE.search(blocked):
                return blocked[:200]
        return None

    def ladder_round_wait(self, round_, calls, stop):
        """ladder_round, retried while another agent holds the Matching row (bounded by claim_wait_s)."""
        deadline = time.time() + self.claim_wait_s
        while True:
            code, res, seeded = self.ladder_round(round_, calls)
            if code != 409 or 'is claimed by' not in str(res.get('error', '')) or time.time() >= deadline or stop.is_set():
                return code, res, seeded
            if stop.wait(self.claim_poll_s):
                return code, res, seeded

    def ladder_loop_run(self, round_, stop):
        loop = self.ladder_loop
        reason = None
        try:
            while True:
                while self.ladder_child.poll() is None:
                    if stop.wait(5) or time.time() >= loop['until']:
                        try:
                            os.killpg(self.ladder_child.pid, signal.SIGINT)  # state is saved after every tier
                        except ProcessLookupError:
                            pass  # Stop already ended it
                        self.ladder_child.wait()
                        break
                round_calls = self.ladder_round_calls()
                limit = self.ladder_round_limit()
                loop['used_calls'] += round_calls
                remaining = loop['total_calls'] - loop['used_calls']
                reason = ('Stopped.' if stop.is_set() else 'Time limit reached.' if time.time() >= loop['until']
                          else f'Provider limit reached: {limit}' if limit
                          else 'Total Codex call budget used.' if remaining <= 0
                          else f'Round stopped with an error (code {self.ladder_child.poll()}).' if self.ladder_child.poll()
                          else 'Last round made no model calls; nothing left to try.' if round_calls == 0 else None)
                if reason:
                    break
                code, res, seeded = self.ladder_round_wait(round_, remaining, stop)
                loop['seeded'] += seeded
                if code != 200:
                    reason = res.get('error') or 'Could not start the next round.'
                    break
                loop['rounds'] += 1
                loop['targets'] += len(res['targets'])
        except Exception as error:  # noqa: BLE001 - shown on the dashboard, never raised
            reason = f'Loop failed ({type(error).__name__}).'
        finally:
            with self.local_lock:
                loop.update(active=False, stopped=reason)

    def ladder_integrate(self, body):
        with self.local_lock:
            try:
                data = json.loads(body)
                if not isinstance(data, dict) or not self.local_enabled or not secrets.compare_digest(str(data.get('token', '')), self.local_token):
                    return 403, dict(error='Local-run token required.')
                status = self.ladder_status()
                if status['active'] or status['reason']:
                    return 409, dict(error=status['reason'] or 'A ladder run is active.')
                all_runs = data.get('all') is True
                paths = self.ladder_states()
                pending = status['pending_all'] if all_runs else status['pending']
                if not paths or not pending:
                    return 400, dict(error='No matches to integrate.')
                folder = self.pipeline_folder(secrets.token_hex(8))
                self.ladder_integration_log = folder / 'integration.log'
                self.ladder_integration_result = folder / 'result.json'
                args = ['python3', 'tools/match_queue_integrate.py', 'integrate',
                        *(['--ladder-all'] if all_runs else ['--ladder-run', self.record_integrate_targets(folder)]),
                        '--result', str(self.ladder_integration_result),
                        *(['--row-owner', self.local_row_authority] if self.local_row_authority else [])]
                with self.ladder_integration_log.open('w') as log:
                    self.ladder_integration_child = subprocess.Popen(args, cwd=self.root, stdin=subprocess.DEVNULL,
                                                                    stdout=log, stderr=log, start_new_session=True)
                return 202, dict(started=True, count=pending)
            except (ValueError, OSError, TypeError) as error:
                return 400, dict(error=redact(str(error))[:500])

    def record_integrate_targets(self, folder):
        """Selected ladder matches go into a matching.db runs row (R156); returns its id for --ladder-run."""
        run_id = 'integrate-' + folder.name.rsplit('-', 1)[-1]
        match_db.runs_upsert(self.store, run_id, purpose='integrate-select', owner='dashboard', status='running',
                             settings=dict(targets=sorted(self.ladder_current()[0]), folder=str(folder)))
        return run_id

    def ladder_stop(self, body):
        with self.local_lock:
            try:
                data = json.loads(body)
                if not isinstance(data, dict) or not self.local_enabled or not secrets.compare_digest(str(data.get('token', '')), self.local_token):
                    return 403, dict(error='Local-run token required.')
                if self.ladder_loop_stop:
                    self.ladder_loop_stop.set()
                if self.ladder_child and self.ladder_child.poll() is None:
                    os.killpg(self.ladder_child.pid, signal.SIGINT)  # state is saved after every tier
                return 200, dict(stopping=True)
            except (ValueError, OSError) as error:
                return 400, dict(error=str(error))

    # ---- R146: one pipeline controller over matching.db (cpu t0-t3, local Qwen t4, CLI LLM t4-t5) ----
    PIPELINE_MODES = ('cpu', 'qwen', 'llm')

    def pipeline_body(self, body):
        data = json.loads(body)
        if not isinstance(data, dict):
            raise ValueError('Expected a JSON object.')
        return data

    def pipeline_status(self):
        """Everything the Run/Integrate panel needs, from the store: grid rows, tiers, pending matches, runs."""
        ladder = self.ladder_status()
        qwen = self.local_run_status()
        qwen_active = bool(qwen.get('active'))
        active = bool(ladder['active'] or qwen_active)
        return dict(
            enabled=self.local_enabled, token=ladder['token'], store='try/matching/matching.db',
            active=active, mode='qwen' if qwen_active else 'ladder' if ladder['active'] else None,
            reason=ladder['reason'] or qwen.get('reason'), tiers=ladder['tiers'], rows=ladder['rows'],
            report=ladder['report'], settings=ladder['settings'], loop=ladder['loop'],
            pending=ladder['pending'], pending_all=ladder['pending_all'], needs_fix=ladder['needs_fix'],
            integrating=ladder['integrating'], integration_result=ladder['integration_result'],
            ladder_error=ladder['ladder_error'], stale_code=ladder['stale_code'],
            qwen=dict(active=qwen_active, stopping=qwen.get('stopping'), result=qwen.get('result'), summary=qwen.get('summary'),
                      history=qwen.get('history'), launch_error=qwen.get('launch_error')),
            runs=[dict(run_id=r['run_id'], purpose=r['purpose'], status=r['status'], started_at=r['started_at'],
                       finished_at=r['finished_at']) for r in match_db.runs_list(self.store, limit=10)
                  if str(r['purpose']).startswith('pipeline')])

    GRID_LIMIT = 300

    def pipeline_targets(self, query):
        """Filterable grid of every queued function: stage cells from ladder tiers or recorded attempts, gate state."""
        import match_ladder
        get = lambda k, d='': (query.get(k) or [d])[0]
        status, sort = get('status', 'open'), get('sort', 'active')
        stage, tu, q = get('stage'), get('tu'), get('q')[:80]
        max_diff, blocker = get('max_diff'), get('blocker')
        if status not in match_db.PIPELINE_STATES or sort not in ('active', 'near', 'name') or stage not in ('', *match_ladder.TIERS) \
                or (tu and not re.fullmatch(r'[A-Za-z0-9_]+', tu)) or not re.fullmatch(r'[0-9]{0,4}', max_diff) \
                or blocker not in ('', *GATE_BLOCKERS):
            return None
        narrow = bool(stage or max_diff or blocker)  # filtered here, not in SQL
        total, counts, found = match_db.pipeline_rows(self.store, q, status, tu, sort, None if narrow else self.GRID_LIMIT)
        ladder = match_db.ladder_load(self.store, {r['target'] for r in found})
        derived = match_db.attempt_stages(self.store, [r['target'] for r in found if r['target'] not in ladder])
        rows = []
        for r in found:
            rec = ladder.get(r['target'])
            if rec:
                cells = match_ladder.grid_row(rec)
                cells, notes = cells['cells'], cells['notes']
            else:
                got = derived.get(r['target'], {})
                cells, notes = {t: got.get(t) if t in got else None for t in match_ladder.TIERS}, {}
                for t in match_ladder.TIERS:
                    if t in got and got[t] is None:
                        cells[t], notes[t] = 'skip', 'Tried; no compiling result'
            am = (json.loads(r['extra_json']) if r['extra_json'] else {}).get('_am') or {}
            if cells['t0'] is None and am.get('result') is not None:
                v = score(am['result'])
                cells['t0'] = v if v is not None else 'skip'
                if v is None:
                    notes['t0'] = 'No compile' if am['result'] == 'compile' else str(am['result'])
            if stage and cells.get(stage) is None:
                continue
            best = r['best_diff']
            ladder_rejected = bool(rec and isinstance(rec.get('integration_failed'), dict))  # same source as the Needs hand-fix list
            gate = ('integrated' if r['status'] == 'integrated' else 'rejected' if r['integration_failed_json'] or ladder_rejected
                    else 'ready' if best == 0 else 'waiting')
            if (max_diff and (best is None or best > int(max_diff))) or (blocker and gate_blocker(r, rec, cells, gate) != blocker):
                continue
            live = rec.get('current') if rec and isinstance(rec.get('current'), str) else None
            rows.append(dict(target=r['target'], status=r['status'],
                             owner=r['owner'] if r['status'] in OWNER_STATES else None, best=best, cells=cells, notes=notes, current=live,
                             gate=gate, parked=r['parked_reason'], commit=(r['commit_sha'] or '')[:7] or None,
                             heartbeat_age=age(datetime.fromtimestamp(r['heartbeat_at'], timezone.utc).isoformat()) if r['heartbeat_at'] else None,
                             active=r['status'] in ('claimed', 'running') or live is not None))
        shown = rows[:self.GRID_LIMIT]
        return dict(total=len(rows) if narrow else total, shown=len(shown), counts=counts, tiers=list(match_ladder.TIERS), rows=shown)

    def pipeline_mode(self, data):
        mode = data.get('mode') or ('llm' if (data.get('llm') is True or data.get('codex') is True) else 'cpu')
        if mode not in self.PIPELINE_MODES:
            raise ValueError('mode must be cpu, qwen or llm.')
        return mode

    def pipeline_plan(self, body):
        """Read-only: which targets a start with this body would use."""
        try:
            data = self.pipeline_body(body)
            if not self.local_enabled or not secrets.compare_digest(str(data.get('token', '')), self.local_token):
                return 403, dict(error='Local-run token required.')
            mode = self.pipeline_mode(data)
            if mode == 'qwen':
                return self.local_run_plan(body)
            max_diff = data.get('max_diff', 8)
            if type(max_diff) is not int or not 1 <= max_diff <= 40:
                raise ValueError('Gate diff 1-40.')
            return 200, dict(plan=dict(mode=mode, tiers=ladder_steps(data, mode == 'llm'), targets=self.ladder_targets(data, max_diff)))
        except (ValueError, OSError, TypeError, KeyError, subprocess.TimeoutExpired) as error:
            return 400, dict(error=redact(str(error))[:500])

    def pipeline_start(self, body):
        """One entry point: mode cpu (free tiers), qwen (local Ollama) or llm (codex/claude/gemini, needs confirm=spend)."""
        try:
            data = self.pipeline_body(body)
            mode = self.pipeline_mode(data)
        except (ValueError, TypeError) as error:
            return 400, dict(error=redact(str(error))[:500])
        if self.local_enabled and secrets.compare_digest(str(data.get('token', '')), self.local_token):
            if self.local_run_active() or self.ladder_child is not None and self.ladder_child.poll() is None:
                return 409, dict(error='A pipeline run is already active.')
        if mode == 'qwen':
            return self.local_run_start(body)
        data['llm'] = mode == 'llm'
        if data.get('minutes') is not None and mode == 'llm':
            return self.ladder_loop_start(json.dumps(data).encode())
        return self.ladder_start(json.dumps(data).encode())

    def pipeline_stop(self, body):
        code, res = self.ladder_stop(body)
        if code != 200:
            return code, res
        code2, res2 = self.local_run_stop(body)
        return code2, dict(res, **res2)

    def pipeline_integrate(self, body):
        return self.ladder_integrate(body)

    def status_query(self, query):
        """Validated snapshot arguments from a parsed query string, or None (HTTP 400)."""
        range_ = query.get('range', ['all'])[0]
        run = query.get('run', [''])[0] or None
        if range_ not in ('all', *match_progress.RANGES) or (run and not RUN_ID.fullmatch(run)):
            return None
        return dict(range_=range_, run=run)

    def snapshot(self, range_='all', run=None):
        return snapshot(self.root, range_, run)

    def target_detail(self, target):
        """Bounded detail for a safe target ID, or None (HTTP 404)."""
        if not isinstance(target, str) or not TARGET_ID.fullmatch(target):
            return None
        return target_detail(target, self.root)

    def contract_snapshot(self):
        """Contract 1.0 snapshot as validate() output: {document, errors}."""
        return validate(contract.snapshot(self.snapshot()))

    def contract_detail(self, target_id):
        prefix = contract.PROJECT_ID + ':'
        if not isinstance(target_id, str) or not target_id.startswith(prefix):
            return None
        target = target_id[len(prefix):]
        legacy = self.target_detail(target)
        if legacy is None:
            return None
        try:
            raw = match_db.read_tasks(self.root / 'try/matching').get(target)
            task = clean_task(target, raw) if raw is not None else None
        except (OSError, ValueError, KeyError, TypeError, AttributeError):
            task = None
        progress = guarded([], 'Progress', lambda: dict(project=match_progress.inventory(self.root)))
        return validate(contract.detail(legacy, task, progress))

    def backlog_file(self, name):
        """docs/ path for the board page, an active backlog or its archive, or None (HTTP 404)."""
        allowed = {'backlogs.html', *(f + '.js' for f in BACKLOG_FILES), *(f'archive/{f}-done.js' for f in BACKLOG_FILES)}
        return self.root / 'docs' / name if name in allowed else None

    def backlog_hashes(self):
        """{backlog key: sha256 of its active file}: the base a board edit must quote."""
        hashes = {}
        for f in BACKLOG_FILES:
            text = (self.root / 'docs' / (f + '.js')).read_bytes()
            key = BACKLOG_KEY.search(text.decode())
            if key:
                hashes[key.group(1)] = hashlib.sha256(text).hexdigest()
        return hashes

    def backlog_save(self, body):
        """Pass one edit to backlog.mjs save; (HTTP status, JSON payload). 409 = stale, 400 = invalid."""
        try:
            done = subprocess.run(['node', str(self.root / 'tools/backlog.mjs'), 'save'], input=body,
                                  capture_output=True, timeout=30, cwd=self.root)
        except (OSError, subprocess.TimeoutExpired):
            return 500, dict(code='error', error='backlog save did not run')
        status = BACKLOG_EXIT.get(done.returncode, 500)
        out = done.stdout if status == 200 else done.stderr
        try:
            return status, json.loads(out.decode().strip().splitlines()[-1])
        except (ValueError, IndexError):
            return 500, dict(code='error', error='backlog save failed')

    def backlog_paths(self):
        return [f'docs/{f}.js' for f in BACKLOG_FILES] + [f'docs/archive/{f}-done.js' for f in BACKLOG_FILES]

    def backlog_status(self):
        """What Commit & push would do: changed backlog files, commits ahead of upstream, Backlog row owner."""
        _, changed = run(self.root, 'git', 'ls-files', '--modified', '--others', '--exclude-standard', '--', *self.backlog_paths())
        code, upstream = run(self.root, 'git', 'rev-parse', '--abbrev-ref', '@{u}')
        ahead = None
        if code == 0:
            _, count = run(self.root, 'git', 'rev-list', '--count', '@{u}..HEAD')
            ahead = int(count) if count.isdigit() else None
        _, branch = run(self.root, 'git', 'rev-parse', '--abbrev-ref', 'HEAD')
        row = BACKLOG_ROW.search((self.root / 'CONTEXT.md').read_text()) if (self.root / 'CONTEXT.md').exists() else None
        owner = row.group(1) if row and row.group(2) != 'free' else None
        return dict(changed=sorted(set(changed.splitlines())), branch=branch,
                    upstream=upstream if code == 0 else None, ahead=ahead, owner=owner)

    def backlog_sync(self, body=b''):
        with GIT_LOCK:
            code, out = run(self.root, 'node', str(self.root / 'tools/backlog.mjs'), 'sync')
        return (200, dict(ok=True, output=out)) if code == 0 else (400, dict(code='invalid', error=out[-300:]))

    def backlog_publish(self, body=b''):
        """Sync, commit only changed backlog files (by name), push the branch to its upstream."""
        with GIT_LOCK:
            status = self.backlog_status()
            if status['owner']:
                return 409, dict(code='claimed', error=f"Backlog row is claimed by {status['owner']}; try again after it is released.")
            if not status['upstream']:
                return 400, dict(code='invalid', error=f"Branch {status['branch']} has no upstream to push to.")
            code, out = run(self.root, 'node', str(self.root / 'tools/backlog.mjs'), 'sync')
            if code:
                return 400, dict(code='invalid', error=out[-300:])
            changed = self.backlog_status()['changed']
            commit = None
            if changed:
                code, out = run(self.root, 'git', 'add', '--', *changed)
                if not code:
                    code, out = run(self.root, 'git', 'commit', '-q', '-m', 'Docs: backlog board edits, +0 matched (INCLUDE_ASM unchanged)', '--', *changed)
                if code:
                    return 500, dict(code='error', error='Commit failed: ' + out[-300:])
                commit = run(self.root, 'git', 'rev-parse', '--short', 'HEAD')[1]
            elif not status['ahead']:
                return 400, dict(code='invalid', error='Nothing to commit or push.')
            _, ahead = run(self.root, 'git', 'rev-list', '--count', '@{u}..HEAD')
            code, out = run(self.root, 'git', 'push', timeout=120)
            if code:
                return 502, dict(code='push', commit=commit, error='Committed locally but push failed: ' + out[-300:])
            return 200, dict(ok=True, commit=commit, files=changed, pushed=int(ahead) if ahead.isdigit() else None)
