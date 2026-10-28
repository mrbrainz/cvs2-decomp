"""Offline telemetry and HTTP boundary checks; never open the real queue for writing."""
import json
import os
import shutil
import subprocess
import time
from pathlib import Path
import tempfile
import threading
import unittest
from urllib.error import HTTPError
from urllib.request import urlopen
from http.server import ThreadingHTTPServer

from match_dashboard import snapshot, handler, open_when_ready


class DashboardTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.queue = self.root / 'try/matching'
        self.queue.mkdir(parents=True)

    def test_empty_missing_state(self):
        s = snapshot(self.root)
        self.assertEqual(s['tasks'], [])
        self.assertEqual(len(s['warnings']), 2)
        self.assertFalse((self.queue / 'queue.lock').exists())

    def test_sanitized_readonly_and_lifecycle(self):
        tasks = {'tu/f': dict(status='submitted', result='MATCH', token='secret-claim',
                             history=[dict(event='recovered', previous={'token': 'nested-secret'},
                                           time='2026-10-28T00:00:00+00:00')])}
        path = self.queue / 'queue.json'
        path.write_text(json.dumps(dict(tasks=tasks)))
        before = path.read_bytes()
        s = snapshot(self.root)
        self.assertEqual(s['counts'], {'submitted': 1})
        self.assertNotIn('secret', json.dumps(s))
        self.assertEqual(path.read_bytes(), before)
        self.assertFalse((self.queue / 'queue.lock').exists())

    def test_partial_log_and_duplicate_summaries(self):
        rows = [dict(tier='cheap', outcome='model-match', diff_after='MATCH', cost_usd=None),
                dict(tier='cheap', outcome='submitted', diff_after='MATCH', cost_usd=5),
                dict(tier='tier0', outcome='tier0-match', diff_after=0, cost_usd=0),
                dict(tier='tier0', outcome='submitted', diff_after='MATCH', cost_usd=0)]
        (self.queue / 'attempts.jsonl').write_text('\n'.join(map(json.dumps, rows))+'\n{"partial":')
        s = snapshot(self.root)
        self.assertEqual(s['attempt_count'], 4)
        self.assertEqual(s['tiers']['cheap'], dict(attempts=1, matches=1, cost=0, unknown_cost=1))
        self.assertEqual(s['tiers']['tier0']['attempts'], 1)
        self.assertTrue(any('invalid' in w for w in s['warnings']))

    def test_http_routes_never_serve_project_files(self):
        server = ThreadingHTTPServer(('127.0.0.1', 0), handler(self.root))
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()
        base = f'http://127.0.0.1:{server.server_port}'
        try:
            with urlopen(base+'/api/status') as response:
                self.assertEqual(json.load(response)['tasks'], [])
                self.assertEqual(response.headers['Cache-Control'], 'no-store')
            with urlopen(base+'/') as response:
                self.assertIn(b'Target radar', response.read())
            for route in ('/try/matching/queue.json', '/src/adns.c', '/../CONTEXT.md'):
                with self.assertRaises(HTTPError) as caught:
                    urlopen(base+route)
                self.assertEqual(caught.exception.code, 404)
        finally:
            server.shutdown()
            server.server_close()
            thread.join()

    def test_browser_readiness(self):
        server = ThreadingHTTPServer(('127.0.0.1', 0), handler(self.root))
        opened = []
        browser = threading.Thread(target=open_when_ready,
                                   args=(server, lambda url: opened.append(url) or True))
        browser.start()
        time.sleep(0.1)
        self.assertEqual(opened, [])
        serving = threading.Thread(target=server.serve_forever)
        serving.start()
        try:
            browser.join(3)
            self.assertFalse(browser.is_alive())
            self.assertEqual(opened, [f'http://127.0.0.1:{server.server_port}'])
        finally:
            server.shutdown()
            serving.join()
            server.server_close()

    def test_browser_timeout_and_open_failure(self):
        from contextlib import redirect_stdout
        from io import StringIO
        from unittest.mock import Mock, patch
        server = Mock(server_port=12345)
        opener = Mock()
        output = StringIO()
        with redirect_stdout(output):
            open_when_ready(server, opener, timeout=0)
        opener.assert_not_called()
        self.assertIn('timed out', output.getvalue())
        response = Mock()
        response.__enter__ = Mock(return_value=Mock(status=200))
        response.__exit__ = Mock(return_value=False)
        for failure in (Mock(return_value=False), Mock(side_effect=OSError('no browser'))):
            with patch('match_dashboard.urlopen', return_value=response), redirect_stdout(output):
                open_when_ready(server, failure)
            failure.assert_called_once_with('http://127.0.0.1:12345')
        self.assertIn('Open http://127.0.0.1:12345 manually', output.getvalue())

    def test_launcher(self):
        root = self.root / 'Checkout with spaces'
        root.mkdir()
        launcher = root / 'Matching Dashboard.command'
        shutil.copy2(Path(__file__).resolve().parents[1] / launcher.name, launcher)
        self.assertTrue(os.access(launcher, os.X_OK))
        binaries = self.root / 'bin'
        binaries.mkdir()
        (binaries / 'dirname').symlink_to('/usr/bin/dirname')
        env = dict(os.environ, PATH=str(binaries))
        def run(cwd='/'):
            return subprocess.run([str(launcher), '--port', '0'], cwd=cwd, env=env,
                                  text=True, capture_output=True, timeout=5)
        missing = run()
        self.assertNotEqual(missing.returncode, 0)
        self.assertIn('Python 3 was not found', missing.stderr)
        self.assertIn('python.org', missing.stderr)
        python = binaries / 'python3'
        python.write_text('#!/bin/sh\nexit 1\n')
        python.chmod(0o755)
        self.assertIn('Python 3.9 or newer is required', run().stderr)
        python.write_text('#!/bin/sh\nif [ "$1" = "-c" ]; then exit 0; fi\nprintf "%s\\n" "$@"\n')
        for cwd in ('/', str(self.root)):
            result = run(cwd)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(result.stdout.splitlines(),
                             [str(root / 'tools/match_dashboard.py'),
                              '--open-browser', '--port', '0'])


if __name__ == '__main__':
    unittest.main()
