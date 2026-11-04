#!/usr/bin/env python3
"""Loopback-only matching telemetry server. Project data comes from an adapter
(default: CVS2, tools/match_dashboard_cvs2.py); no queue imports or writes. The only write
is the backlog board: POST /api/backlog (edit), /api/backlog/sync and /api/backlog/publish
(commit + push backlog files), plus opt-in local matching controls (R84),
each offered only when the adapter has the method."""
import argparse
import fcntl
import hashlib
import os
import signal
import socket
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
import time
import threading
import webbrowser
from urllib.request import urlopen
from urllib.parse import parse_qs, urlsplit

from match_dashboard_contract import ContractError
from match_dashboard_json import JsonAdapter

# CVS2 code loads only when the CVS2 adapter is used, so another project needs just
# this file, match_dashboard_contract.py, match_dashboard_json.py and the page (R47).
# The names below were defined here before the R44 extraction and stay importable.
LEGACY = {'Cvs2Adapter', 'ATTEMPT_KEYS', 'HISTORY_LIMIT', 'LOGS', 'LogCache', 'clean_task', 'now_panel',
          'recent_matches', 'score', 'snapshot', 'target_detail', 'target_index'}


def __getattr__(name):
    if name in LEGACY:
        import match_dashboard_cvs2
        return getattr(match_dashboard_cvs2, name)
    raise AttributeError(name)


def cvs2_adapter(root=None):
    try:
        from match_dashboard_cvs2 import Cvs2Adapter
    except ImportError:
        raise SystemExit('No CVS2 adapter in this checkout: pass --project-json FILE.') from None
    return Cvs2Adapter(root or ROOT)

ROOT = Path(__file__).resolve().parents[1]


def handler(root=ROOT, adapter=None):
    adapter = adapter or cvs2_adapter(root)

    class Handler(BaseHTTPRequestHandler):
        def refuse(self, require_origin=False):
            # R33: loopback viewer only; refuse other Host names (DNS rebinding) and cross-site Origins.
            port = self.server.server_address[1]
            allowed = {f'127.0.0.1:{port}', f'localhost:{port}'}
            origin = self.headers.get('Origin')
            if (self.headers.get('Host') not in allowed or (origin and origin.split('//', 1)[-1] not in allowed)
                    or (require_origin and not origin)):
                self.send_error(403)
                return True
            return False

        def send_json(self, status, payload):
            body = json.dumps(payload).encode()
            self.send_response(status)
            self.send_header('Content-Type', 'application/json')
            self.send_header('X-Content-Type-Options', 'nosniff')
            self.send_header('Cache-Control', 'no-store')
            self.send_header('Content-Length', str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def do_POST(self):
            action = dict(zip(('/api/backlog', '/api/backlog/sync', '/api/backlog/publish'),
                              ('backlog_save', 'backlog_sync', 'backlog_publish'))).get(urlsplit(self.path).path)
            action = action or {'/api/local-run/start': 'local_run_start', '/api/local-run/stop': 'local_run_stop', '/api/local-run/seed': 'local_run_seed', '/api/local-run/plan': 'local_run_plan', '/api/ladder/start': 'ladder_start', '/api/ladder/stop': 'ladder_stop', '/api/ladder/loop': 'ladder_loop_start', '/api/ladder/integrate': 'ladder_integrate',
                                '/api/pipeline/plan': 'pipeline_plan', '/api/pipeline/start': 'pipeline_start', '/api/pipeline/stop': 'pipeline_stop',
                                '/api/pipeline/integrate': 'pipeline_integrate', '/api/pipeline/seed': 'pipeline_seed'}.get(urlsplit(self.path).path)
            if not action or not hasattr(adapter, action):
                self.send_error(501)
                return
            # Writes also need a same-origin Origin header and a JSON body (no simple cross-site form posts).
            if self.refuse(require_origin=True):
                return
            length = int(self.headers.get('Content-Length') or 0)
            if self.headers.get('Content-Type', '').split(';')[0] != 'application/json' or not 0 < length <= 1_000_000:
                self.send_error(400)
                return
            try:
                self.send_json(*getattr(adapter, action)(self.rfile.read(length)))
            except (BrokenPipeError, ConnectionResetError):
                pass

        def do_GET(self):
            if self.refuse():
                return
            try:
                self.respond()
            except (BrokenPipeError, ConnectionResetError):
                pass
            except Exception as error:  # noqa: BLE001 - keep the server up; the page keeps its last data
                payload = dict(error=type(error).__name__)
                if isinstance(error, ContractError):  # validator text only: no paths or data
                    payload['message'] = str(error)[:300]
                self.send_json(503, payload)

        def respond(self):
            path = urlsplit(self.path).path
            script = "'unsafe-inline'"
            if path == '/api/v1/snapshot' and hasattr(adapter, 'contract_snapshot'):
                body = json.dumps(adapter.contract_snapshot(), allow_nan=False).encode()
                mime = 'application/json'
            elif path == '/api/v1/targets' and hasattr(adapter, 'contract_detail'):
                ident = parse_qs(urlsplit(self.path).query).get('id', [''])[0]
                detail = adapter.contract_detail(ident) if 0 < len(ident) <= 1000 else None
                if detail is None:
                    self.send_error(404)
                    return
                body = json.dumps(detail, allow_nan=False).encode()
                mime = 'application/json'
            elif path == '/api/status' and hasattr(adapter, 'status_query'):
                args = adapter.status_query(parse_qs(urlsplit(self.path).query))
                if args is None:
                    self.send_error(400)
                    return
                body = json.dumps(adapter.snapshot(**args), allow_nan=False).encode()
                mime = 'application/json'
            elif path == '/api/target' and hasattr(adapter, 'target_detail'):
                name = parse_qs(urlsplit(self.path).query).get('name', [''])[0]
                detail = adapter.target_detail(name)
                if detail is None:
                    self.send_error(404)
                    return
                body = json.dumps(detail, allow_nan=False).encode()
                mime = 'application/json'
            elif path in ('/', '/index.html') and adapter.page:
                body = adapter.page.read_bytes()
                mime = 'text/html; charset=utf-8'
            elif path == '/api/pipeline/targets' and hasattr(adapter, 'pipeline_targets'):
                grid = adapter.pipeline_targets(parse_qs(urlsplit(self.path).query))
                if grid is None:
                    self.send_error(400)
                    return
                body = json.dumps(grid, allow_nan=False).encode()
                mime = 'application/json'
            elif path in ('/api/pipeline/status',) and hasattr(adapter, 'pipeline_status'):
                body = json.dumps(adapter.pipeline_status(), allow_nan=False).encode()
                mime = 'application/json'
            elif path == '/api/local-run/status' and hasattr(adapter, 'local_run_status'):
                body = json.dumps(adapter.local_run_status()).encode()
                mime = 'application/json'
            elif path == '/api/ladder/status' and hasattr(adapter, 'ladder_status'):
                body = json.dumps(adapter.ladder_status(), allow_nan=False).encode()
                mime = 'application/json'
            elif path == '/api/backlog/status' and hasattr(adapter, 'backlog_status'):
                body = json.dumps(adapter.backlog_status()).encode()
                mime = 'application/json'
            elif path == '/api/backlog' and hasattr(adapter, 'backlog_hashes'):
                body = json.dumps(adapter.backlog_hashes()).encode()
                mime = 'application/json'
            elif path.startswith('/backlog/') and hasattr(adapter, 'backlog_file'):
                # The board loads its data as same-origin scripts; only allowlisted docs/ files.
                file = adapter.backlog_file(path[len('/backlog/'):] or 'backlogs.html')
                if file is None or not file.is_file():
                    self.send_error(404)
                    return
                body = file.read_bytes()
                mime = 'text/html; charset=utf-8' if file.suffix == '.html' else 'text/javascript; charset=utf-8'
                script = "'self' 'unsafe-inline'"
            elif path == '/backlog' and hasattr(adapter, 'backlog_file'):
                self.send_response(308)
                self.send_header('Location', '/backlog/')
                self.send_header('Content-Length', '0')
                self.end_headers()
                return
            elif path == '/favicon.ico':
                self.send_response(204)
                self.end_headers()
                return
            else:
                self.send_error(404)
                return
            self.send_response(200)
            self.send_header('Content-Type', mime)
            self.send_header('Cache-Control', 'no-store')
            self.send_header('X-Content-Type-Options', 'nosniff')
            self.send_header('Content-Security-Policy', f"default-src 'self'; script-src {script}; style-src 'unsafe-inline'; connect-src 'self'; frame-ancestors 'none'")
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
            with urlopen(url + '/', timeout=0.5) as response:  # every adapter serves the page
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


def control_path(root=ROOT, project=None):
    # Canonical checkout (plus optional JSON export) identity; short enough for macOS Unix socket paths.
    key = str(root.resolve()) + ('' if project is None else '\0' + str(Path(project).resolve()))
    identity = hashlib.sha256(key.encode()).hexdigest()[:24]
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
    project = getattr(args, 'project_json', None)
    path = control_path(ROOT, project)
    with open(str(path) + '.lock', 'a') as lock:
        owned, status = False, None
        # The lock holder is either a dashboard (answers on its socket, perhaps once it has bound its
        # listeners) or another launcher's brief --status/--stop check. Retry both, so a transient
        # check never makes a starting dashboard give up (TD-100).
        for _ in range(50):
            try:
                fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
                owned = True
                break
            except BlockingIOError:
                pass
            try:
                status = control_request(path, 'stop' if args.stop else 'status')
                break
            except (OSError, ValueError):
                time.sleep(0.1)
        else:
            raise OSError('Owned dashboard is not responding; check its original Terminal')
        if not owned:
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
        adapter = JsonAdapter(project) if project else cvs2_adapter()  # only needed to serve
        if not project:
            adapter.local_enabled = args.allow_local_run
            adapter.local_row_authority = args.local_row_owner
        try:
            server = ThreadingHTTPServer(('127.0.0.1', args.port), handler(ROOT, adapter))
        except OSError:
            if args.port == 0:
                raise
            server = ThreadingHTTPServer(('127.0.0.1', 0), handler(ROOT, adapter))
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
    parser.add_argument('--local-row-owner', help='explicit existing Matching row owner this launcher acts for')
    parser.add_argument('--allow-local-run', action='store_true', help='enable local Qwen run controls')
    parser.add_argument('--port', type=int, default=8765)
    parser.add_argument('--open-browser', action='store_true', help='open the page after HTTP readiness')
    actions = parser.add_mutually_exclusive_group()
    actions.add_argument('--stop', action='store_true', help='stop only this checkout dashboard')
    actions.add_argument('--status', action='store_true', help='show this checkout dashboard URL or stopped state')
    actions.add_argument('--snapshot', action='store_true', help='print sanitized JSON and exit')
    parser.add_argument('--contract', action='store_true',
                        help='with --snapshot: print the validated contract 1.0 snapshot')
    parser.add_argument('--project-json', metavar='PATH',
                        help='serve (or with --snapshot, validate) a local normalized-JSON project export')
    args = parser.parse_args()
    if not 0 <= args.port <= 65535:
        parser.error('port must be between 0 and 65535')
    if args.contract and not args.snapshot:
        parser.error('--contract needs --snapshot')
    if args.snapshot:
        adapter = JsonAdapter(args.project_json) if args.project_json else cvs2_adapter()
        try:
            data = adapter.contract_snapshot() if args.contract or args.project_json else adapter.snapshot()
        except ContractError as error:
            parser.exit(1, f'Invalid project data: {error}\n')
        print(json.dumps(data, indent=2))
        return
    try:
        lifecycle(args)
    except OSError as error:
        parser.exit(1, f'Cannot manage dashboard: {error}.\n')


if __name__ == '__main__':
    main()
