#!/usr/bin/env python3
"""Loopback-only, read-only matching telemetry. No queue imports or writes."""
import argparse
from collections import Counter
from datetime import datetime, timezone
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
import time
import threading
import webbrowser
from urllib.request import urlopen
from urllib.parse import urlsplit

ROOT = Path(__file__).resolve().parents[1]
ACTIVE = {'claimed', 'running', 'integrating', 'verified'}
ATTEMPT_KEYS = ('time', 'target', 'owner', 'tier', 'model', 'tokens_in', 'tokens_out',
                'cost_usd', 'wall_s', 'diff_before', 'diff_after', 'outcome', 'limitations')


def age(value):
    try:
        return max(0, time.time() - datetime.fromisoformat(value).timestamp())
    except (TypeError, ValueError):
        return None


def counted(row):
    # Same call/summary exclusions as match_daemon.report; no billing inference.
    tier, outcome = row.get('tier'), row.get('outcome')
    return not (tier in ('cheap-skipped', 'parking') or
                (tier == 'tier0' and outcome == 'submitted') or
                (tier in ('cheap', 'strong', 'cross-primary', 'cross-retry') and
                 outcome not in ('model-match', 'model-fail')))


def snapshot(root=ROOT):
    queue = root / 'try/matching/queue.json'
    log = root / 'try/matching/attempts.jsonl'
    warnings, tasks, attempts = [], [], []
    try:
        raw = json.loads(queue.read_text())['tasks']
        for target, task in raw.items():
            history = [{k: h[k] for k in ('event', 'time', 'owner', 'reason', 'commit') if k in h}
                       for h in task.get('history', [])]
            tasks.append(dict(target=target, **{k: task.get(k) for k in
                         ('status', 'owner', 'result', 'heartbeat', 'commit')},
                         heartbeat_age=age(task.get('heartbeat')), history=history))
    except (OSError, ValueError, KeyError, TypeError):
        warnings.append('Queue unavailable or unreadable; retrying on next refresh.')
    truncated = False
    try:
        with log.open('rb') as f:
            size = f.seek(0, 2)
            truncated = size > 4 * 1024 * 1024
            f.seek(max(0, size - 4 * 1024 * 1024))
            if truncated:
                f.readline()
            lines = f.read().splitlines()
        invalid = 0
        for line in lines:
            try:
                row = json.loads(line)
                if not isinstance(row, dict):
                    raise ValueError('not a record')
                attempts.append({k: row.get(k) for k in ATTEMPT_KEYS})
            except (ValueError, UnicodeError):
                invalid += 1
        if invalid:
            warnings.append(f'{invalid} incomplete/invalid attempt records skipped.')
    except OSError:
        warnings.append('No attempt log available yet.')
    tiers = {}
    for row in filter(counted, attempts):
        tier = str(row.get('tier') or 'unknown')
        s = tiers.setdefault(tier, dict(attempts=0, matches=0, cost=0, unknown_cost=0))
        s['attempts'] += 1
        s['matches'] += row.get('diff_after') in (0, 'MATCH')
        cost = row.get('cost_usd')
        if isinstance(cost, (float, int)) and not isinstance(cost, bool):
            s['cost'] += cost
        else:
            s['unknown_cost'] += 1
    events = [dict(target=t['target'], **h) for t in tasks for h in t['history']]
    events.sort(key=lambda e: e.get('time') or '', reverse=True)
    tasks.sort(key=lambda t: (t['status'] not in ACTIVE, t['target']))
    return dict(time=datetime.now(timezone.utc).isoformat(), tasks=tasks,
                counts=dict(Counter(t['status'] for t in tasks)), tiers=tiers,
                attempts=attempts[-200:][::-1], events=events[:100],
                attempt_count=len(attempts), truncated=truncated, warnings=warnings)


def handler(root=ROOT):
    class Handler(BaseHTTPRequestHandler):
        def do_GET(self):
            path = urlsplit(self.path).path
            if path == '/api/status':
                body = json.dumps(snapshot(root), allow_nan=False).encode()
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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port', type=int, default=8765)
    parser.add_argument('--open-browser', action='store_true', help='open the page after HTTP readiness')
    parser.add_argument('--snapshot', action='store_true', help='print sanitized JSON and exit')
    args = parser.parse_args()
    if args.snapshot:
        print(json.dumps(snapshot(), indent=2))
        return
    try:
        server = ThreadingHTTPServer(('127.0.0.1', args.port), handler())
    except OSError as error:
        parser.exit(1, f'Cannot start dashboard: {error}. Close the existing dashboard terminal or retry with --port 8766.\n')
    print(f'Matching dashboard: http://127.0.0.1:{server.server_port} (Ctrl-C to stop)', flush=True)
    if args.open_browser:
        threading.Thread(target=open_when_ready, args=(server,), daemon=True).start()
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()


if __name__ == '__main__':
    main()
