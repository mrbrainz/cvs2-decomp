"""Offline resilience fixtures for the dashboard (R33): bad data, log churn, size, HTTP limits."""
import http.client
import json
import os
from pathlib import Path
import tempfile
import threading
import time
import unittest
from http.server import ThreadingHTTPServer
from unittest.mock import patch

import match_dashboard as d


class ResilienceTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.q = self.root / 'try/matching'
        self.q.mkdir(parents=True)
        self.queue, self.log = self.q / 'queue.json', self.q / 'attempts.jsonl'

    def test_wrong_field_types_degrade_per_record(self):
        self.queue.write_text(json.dumps(dict(tasks={
            'tu/ok': dict(status='running', history=[dict(event='claimed', time='2026-10-28T00:00:00+00:00')]),
            'tu/odd': dict(status=7, owner=['x'], result={'a': 1}, heartbeat=5, history='nope'),
            'tu/mixed': dict(status='blocked', history=[['bad'], dict(event='blocked', reason=['r'])]),
            'tu/bad': 'not an object'})))
        self.log.write_text('\n'.join(json.dumps(r) for r in [
            dict(kind='call', target='tu/ok', tier={'x': 1}, diff_after='diff=3', cost_usd='free', time='t'),
            dict(kind='call', target=['tu/ok'], diff_after=0),
            dict(kind=['call'], target='tu/ok', outcome='model-fail', diff_after=float('nan')),
            [1, 2]]) + '\n')
        s = d.snapshot(self.root)
        json.dumps(s, allow_nan=False)  # still serialisable
        by = {t['target']: t for t in s['tasks']}
        self.assertEqual(set(by), {'tu/ok', 'tu/odd', 'tu/mixed'})
        self.assertEqual((by['tu/odd']['status'], by['tu/odd']['owner'], by['tu/odd']['history']), ('unknown', None, []))
        self.assertEqual(by['tu/mixed']['history'], [dict(event='blocked', reason="['r']")])
        text = ' '.join(s['warnings'])
        for expected in ('1 malformed queue tasks', '1 incomplete/invalid attempt', '1 attempt records with wrong field types'):
            self.assertIn(expected, text)
        self.assertEqual(s['tiers']["{'x': 1}"]['unknown_cost'], 1)
        self.queue.write_text('{"tasks": {"tu/f": ')  # torn queue write
        s = d.snapshot(self.root)
        self.assertEqual(s['tasks'], [])
        self.assertTrue(any('Queue unavailable' in w for w in s['warnings']))
        self.assertEqual(s['attempt_count'], 2)  # other panels still current

    def test_append_partial_rotation_truncation_replacement(self):
        self.log.write_text('{"kind": "call", "target": "a/f", "diff_after": 3}\n{"kind": "ca')
        s = d.snapshot(self.root)
        self.assertEqual(s['attempt_count'], 1)
        self.assertTrue(any('Partial final attempt record' in w for w in s['warnings']))
        with self.log.open('a') as f:
            f.write('ll", "target": "a/f", "diff_after": 0}\n')
        self.assertEqual(d.snapshot(self.root)['attempt_count'], 2)
        rotated = self.q / 'attempts.jsonl.1'
        os.replace(self.log, rotated)
        self.log.write_text('{"kind": "cpu", "target": "b/g", "diff_after": 1}\n')
        s = d.snapshot(self.root)
        self.assertEqual([a['target'] for a in s['attempts']], ['b/g'])
        self.log.write_text('')  # truncated in place
        self.assertEqual(d.snapshot(self.root)['attempt_count'], 0)
        self.log.write_text('{"kind": "cpu", "target": "c/h", "diff_after": 2}\n')  # same size class, new content
        self.assertEqual([a['target'] for a in d.snapshot(self.root)['attempts']], ['c/h'])
        self.queue.write_text(json.dumps(dict(tasks={'x/a': dict(status='available')})))
        self.assertEqual([t['target'] for t in d.snapshot(self.root)['tasks']], ['x/a'])
        tmp = self.q / 'queue.tmp'
        tmp.write_text(json.dumps(dict(tasks={'y/b': dict(status='claimed')})))
        os.replace(tmp, self.queue)  # atomic replacement
        self.assertEqual([t['target'] for t in d.snapshot(self.root)['tasks']], ['y/b'])

    def test_large_history_is_bounded_and_incremental(self):
        history = [dict(event='claimed', time=f'2026-10-28T00:{i % 60:02d}:00+00:00', reason='x' * 40) for i in range(400)]
        self.queue.write_text(json.dumps(dict(tasks={f'tu{i % 50}/f{i}': dict(status='available', history=history)
                                                    for i in range(3000)})))
        row = dict(kind='call', tier='cheap', model='m', outcome='model-fail', diff_after=4, cost_usd=None,
                   limitations='y' * 120, time='2026-10-28T00:00:00+00:00')
        with self.log.open('w') as f:
            for i in range(40000):  # ~10 MB, over the 4 MiB window
                f.write(json.dumps(dict(row, target=f'tu{i % 50}/f{i % 3000}')) + '\n')
        started = time.monotonic()
        s = d.snapshot(self.root)
        first = time.monotonic() - started
        payload = len(json.dumps(s))
        self.assertTrue(s['truncated'])
        self.assertLess(s['attempt_count'], 40000)
        self.assertEqual(len(s['attempts']), 200)
        self.assertTrue(all(len(t['history']) <= d.HISTORY_LIMIT and t['history_total'] == 400 for t in s['tasks']))
        self.assertLessEqual(len(s['events']), 100)
        self.assertLess(payload, 40 * 1024 * 1024)
        self.assertLess(first, 30)
        with self.log.open('a') as f:
            f.write(json.dumps(dict(row, target='tu0/f0')) + '\n')
        with patch.object(d.LogCache, '__init__', side_effect=AssertionError('full reread')):
            d.snapshot(self.root)  # appended line read incrementally, no reset

    def test_http_host_origin_methods_and_errors(self):
        server = ThreadingHTTPServer(('127.0.0.1', 0), d.handler(self.root))
        threading.Thread(target=server.serve_forever, daemon=True).start()
        port = server.server_port

        def request(method='GET', path='/api/status', **headers):
            c = http.client.HTTPConnection('127.0.0.1', port, timeout=10)
            c.putrequest(method, path, skip_host=True)
            c.putheader('Host', headers.pop('Host', f'127.0.0.1:{port}'))
            for k, v in headers.items():
                c.putheader(k, v)
            c.endheaders()
            r = c.getresponse()
            body = r.read()
            c.close()
            return r.status, body
        try:
            self.assertEqual(request()[0], 200)
            self.assertEqual(request(Host=f'localhost:{port}')[0], 200)
            self.assertEqual(request(Host='evil.example')[0], 403)
            self.assertEqual(request(Host=f'evil.example:{port}')[0], 403)
            self.assertEqual(request(Origin='http://evil.example')[0], 403)
            self.assertEqual(request(Origin=f'http://127.0.0.1:{port}')[0], 200)
            for method in ('POST', 'PUT', 'DELETE'):
                self.assertEqual(request(method)[0], 501)
            with patch.object(d.Cvs2Adapter, 'snapshot', side_effect=RuntimeError('boom')):
                status, body = request()
            self.assertEqual((status, json.loads(body)), (503, dict(error='RuntimeError')))
            self.assertEqual(request()[0], 200)  # still serving
        finally:
            server.shutdown()
            server.server_close()

    def test_page_polling_contract(self):
        script = (Path(__file__).resolve().parents[1] / 'docs/matching-dashboard.html').read_text().split('<script>', 1)[1]
        self.assertIn('if(paused||inflight)return;inflight=true;', script)
        self.assertIn('finally{inflight=false;}', script)
        self.assertIn("addEventListener('visibilitychange'", script)
        self.assertIn('Math.min(30000,3000*2**', script)
        self.assertNotIn('setInterval(refresh', script)


if __name__ == '__main__':
    unittest.main()
