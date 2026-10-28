"""Offline telemetry and HTTP boundary checks; never open the real queue for writing."""
import json
from pathlib import Path
import tempfile
import threading
import unittest
from urllib.error import HTTPError
from urllib.request import urlopen
from http.server import ThreadingHTTPServer

from match_dashboard import snapshot, handler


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


if __name__ == '__main__':
    unittest.main()
