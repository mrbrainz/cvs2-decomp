#!/usr/bin/env python3
"""Loopback-only, read-only matching telemetry. No queue imports or writes."""
import argparse
import fcntl
import hashlib
import os
import signal
import socket
from collections import Counter
from datetime import datetime, timezone
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
import time
import threading
import webbrowser
from urllib.request import urlopen
from urllib.parse import parse_qs, urlsplit
import re

from match_telemetry import LogCache, aggregate, kind, known, read_rows
import hand_matches
import match_progress
import match_runs
import match_phase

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
        records = scored([r for r in rows if r.get('run_id') == latest['run']])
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


def recent_matches(tasks, rows, series):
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
            out.append(dict(target=target, state='committed' if commit else 'candidate MATCH',
                            commit=commit, time=timestamp or attempt.get('time'),
                            tier=attempt.get('tier'), model=attempt.get('model'),
                            cost_usd=attempt.get('cost_usd'), git_recorded=git is not None))
    return sorted(out, key=lambda r: r.get('time') or '', reverse=True)[:20]


def snapshot(root=ROOT, range_='all', run=None):
    queue = root / 'try/matching/queue.json'
    log = root / 'try/matching/attempts.jsonl'
    warnings, tasks, attempts = [], [], []
    try:
        raw = json.loads(queue.read_text())['tasks']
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
        if not log.exists():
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
                recent_matches=guarded(warnings, 'Recent matches', lambda: recent_matches(tasks, rows, match_progress.commit_series(root))) or [],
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
        task = json.loads((root / 'try/matching/queue.json').read_text())['tasks'].get(target)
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
        note='Availability only; manifests, drafts, logs, source and assembly are not served.')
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


def handler(root=ROOT):
    class Handler(BaseHTTPRequestHandler):
        def do_GET(self):
            # R33: loopback viewer only; refuse other Host names (DNS rebinding) and cross-site Origins.
            port = self.server.server_address[1]
            allowed = {f'127.0.0.1:{port}', f'localhost:{port}'}
            origin = self.headers.get('Origin')
            if self.headers.get('Host') not in allowed or (origin and origin.split('//', 1)[-1] not in allowed):
                self.send_error(403)
                return
            try:
                self.respond()
            except (BrokenPipeError, ConnectionResetError):
                pass
            except Exception as error:  # noqa: BLE001 - keep the server up; the page keeps its last data
                body = json.dumps(dict(error=type(error).__name__)).encode()
                self.send_response(503)
                self.send_header('Content-Type', 'application/json')
                self.send_header('Cache-Control', 'no-store')
                self.send_header('Content-Length', str(len(body)))
                self.end_headers()
                self.wfile.write(body)

        def respond(self):
            path = urlsplit(self.path).path
            if path == '/api/status':
                query = parse_qs(urlsplit(self.path).query)
                range_ = query.get('range', ['all'])[0]
                run = query.get('run', [''])[0] or None
                if range_ not in ('all', *match_progress.RANGES) or (
                        run and not re.fullmatch(r'[0-9a-f]{32}|legacy', run)):
                    self.send_error(400)
                    return
                body = json.dumps(snapshot(root, range_, run), allow_nan=False).encode()
                mime = 'application/json'
            elif path == '/api/target':
                name = parse_qs(urlsplit(self.path).query).get('name', [''])[0]
                detail = target_detail(name, root) if re.fullmatch(r'[\w.-]+/[\w.-]+', name) else None
                if detail is None:
                    self.send_error(404)
                    return
                body = json.dumps(detail, allow_nan=False).encode()
                mime = 'application/json'
            elif path in ('/', '/index.html'):
                body = (ROOT / 'docs/matching-dashboard.html').read_bytes()
                mime = 'text/html; charset=utf-8'
            else:
                self.send_error(404)
                return
            self.send_response(200)
            self.send_header('Content-Type', mime)
            self.send_header('Cache-Control', 'no-store')
            self.send_header('X-Content-Type-Options', 'nosniff')
            self.send_header('Content-Security-Policy', "default-src 'self'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; connect-src 'self'; frame-ancestors 'none'")
            self.send_header('Content-Length', str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def log_message(self, *_):
            pass
    return Handler


def open_when_ready(server, opener=webbrowser.open, timeout=10):
    """Probe our bound listener before asking the OS to open its page."""
    url = f'http://127.0.0.1:{server.server_port}'
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        try:
            with urlopen(url + '/api/status', timeout=0.5) as response:
                if response.status == 200:
                    break
        except OSError:
            time.sleep(0.05)
    else:
        print(f'Browser readiness timed out. Open {url} manually.', flush=True)
        return
    try:
        if not opener(url):
            print(f'Browser could not open. Open {url} manually.', flush=True)
    except Exception as error:
        print(f'Browser could not open ({error}). Open {url} manually.', flush=True)


def control_path(root=ROOT):
    # Canonical checkout identity; short enough for macOS Unix socket paths.
    identity = hashlib.sha256(str(root.resolve()).encode()).hexdigest()[:24]
    directory = Path('/tmp') / f'cvs2-dashboard-{os.getuid()}'
    directory.mkdir(mode=0o700, exist_ok=True)
    if directory.is_symlink() or directory.stat().st_uid != os.getuid() or directory.stat().st_mode & 0o077:
        raise OSError('Dashboard control directory must be private and owned by this user')
    return directory / identity


def control_request(path, command):
    with socket.socket(socket.AF_UNIX) as client:
        client.settimeout(2)
        client.connect(str(path) + '.sock')
        client.sendall(command.encode() + b'\n')
        data = client.recv(4096)
        return json.loads(data)


def lifecycle(args):
    path = control_path()
    with open(str(path) + '.lock', 'a') as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            # The first launcher may still be binding its listeners.
            for _ in range(50):
                try:
                    status = control_request(path, 'stop' if args.stop else 'status')
                    break
                except (OSError, ValueError):
                    time.sleep(0.1)
            else:
                raise OSError('Owned dashboard is not responding; check its original Terminal')
            print(('Stopping' if args.stop else 'Reusing') + ' matching dashboard: ' + status['url'], flush=True)
            if args.stop:
                # Do not return success until this instance has released ownership.
                for _ in range(50):
                    try:
                        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
                        return
                    except BlockingIOError:
                        time.sleep(0.1)
                raise OSError('Dashboard stop timed out; check its original Terminal')
            if args.open_browser and not args.status:
                open_when_ready(type('Listener', (), {'server_port': status['port']})())
            return
        if args.stop or args.status:
            print('Matching dashboard is stopped for this checkout.', flush=True)
            return
        try:
            server = ThreadingHTTPServer(('127.0.0.1', args.port), handler())
        except OSError:
            if args.port == 0:
                raise
            server = ThreadingHTTPServer(('127.0.0.1', 0), handler())
        server.daemon_threads = True
        url = f'http://127.0.0.1:{server.server_port}'
        address = str(path) + '.sock'
        # Exclusive lock proves no live dashboard owns this stale socket.
        Path(address).unlink(missing_ok=True)
        control = socket.socket(socket.AF_UNIX)
        control.bind(address)
        control.listen()
        control.settimeout(0.2)
        finished = threading.Event()

        def commands():
            while not finished.is_set():
                try:
                    client, _ = control.accept()
                except socket.timeout:
                    continue
                except OSError:
                    return
                with client:
                    client.settimeout(1)
                    try:
                        command = client.recv(32).strip()
                        if command not in (b'status', b'stop'):
                            continue
                        client.sendall(json.dumps(dict(url=url, port=server.server_port)).encode())
                        if command == b'stop':
                            server.shutdown()
                            return
                    except OSError:
                        continue

        worker = threading.Thread(target=commands, daemon=True)
        worker.start()
        print(f'Matching dashboard: {url} (Ctrl-C or launcher --stop to stop)', flush=True)
        print('Keep this Terminal open. Closing browser tabs does not stop the server.', flush=True)
        def interrupted(*_):
            raise KeyboardInterrupt

        previous = {sig: signal.signal(sig, interrupted)
                    for sig in (signal.SIGTERM, signal.SIGHUP)}
        if args.open_browser:
            threading.Thread(target=open_when_ready, args=(server,), daemon=True).start()
        try:
            server.serve_forever(poll_interval=0.1)
        except KeyboardInterrupt:
            pass
        finally:
            finished.set()
            control.close()
            worker.join(2)
            server.server_close()
            Path(address).unlink(missing_ok=True)
            for sig, callback in previous.items():
                signal.signal(sig, callback)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port', type=int, default=8765)
    parser.add_argument('--open-browser', action='store_true', help='open the page after HTTP readiness')
    actions = parser.add_mutually_exclusive_group()
    actions.add_argument('--stop', action='store_true', help='stop only this checkout dashboard')
    actions.add_argument('--status', action='store_true', help='show this checkout dashboard URL or stopped state')
    actions.add_argument('--snapshot', action='store_true', help='print sanitized JSON and exit')
    args = parser.parse_args()
    if not 0 <= args.port <= 65535:
        parser.error('port must be between 0 and 65535')
    if args.snapshot:
        print(json.dumps(snapshot(), indent=2))
        return
    try:
        lifecycle(args)
    except OSError as error:
        parser.exit(1, f'Cannot manage dashboard: {error}.\n')


if __name__ == '__main__':
    main()
