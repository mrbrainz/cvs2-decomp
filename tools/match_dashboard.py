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
