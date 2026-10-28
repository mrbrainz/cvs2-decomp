#!/usr/bin/env python3
"""R44: CVS2 adapter parity and the generic server/adapter boundary."""
import ast
import json
from pathlib import Path
import tempfile
import threading
import unittest
from http.server import ThreadingHTTPServer
from urllib.error import HTTPError
from urllib.request import urlopen

import match_dashboard
import match_dashboard_cvs2 as cvs2

TOOLS = Path(__file__).resolve().parent
CLOCK = ('time', 'heartbeat_age', 'since', 'log_age_s')  # wall-clock derived, not parity


def stable(value):
    if isinstance(value, dict):
        return {k: stable(v) for k, v in value.items() if k not in CLOCK}
    if isinstance(value, list):
        return [stable(v) for v in value]
    return value


class AdapterTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        queue = self.root / 'try/matching'
        queue.mkdir(parents=True)
        history = [dict(event='claimed', time='2026-10-28T10:00:00+00:00', owner='w'),
                   dict(event='integrated', time='2026-10-28T11:00:00+00:00', commit='abc1234')]
        (queue / 'queue.json').write_text(json.dumps(dict(tasks={
            'tu/done': dict(status='integrated', result='MATCH', commit='abc1234', history=history),
            'tu/near': dict(status='pending', result='diff=3', history=[]),
            'tu/bad': 'not an object'})))
        rows = [dict(time='2026-10-28T10:30:00+00:00', target='tu/done', tier='t1', model='m',
                     diff_after=0, kind='call', cost_usd=0.5, run_id='a' * 32),
                dict(time='2026-10-28T10:31:00+00:00', target='tu/done', tier='t1', diff_after=0,
                     kind='summary', run_id='a' * 32),
                dict(time='2026-10-28T10:32:00+00:00', target='tu/near', tier='cpu', model=None,
                     diff_after='diff=3', kind='cpu', cost_usd=None, run_id='a' * 32)]
        (queue / 'attempts.jsonl').write_text(''.join(json.dumps(r) + '\n' for r in rows))

    def test_adapter_matches_legacy_entry_points(self):
        adapter = cvs2.Cvs2Adapter(self.root)
        self.assertEqual(stable(adapter.snapshot()), stable(match_dashboard.snapshot(self.root)))
        self.assertEqual(stable(adapter.target_detail('tu/done')),
                         stable(match_dashboard.target_detail('tu/done', self.root)))
        snap = adapter.snapshot()
        self.assertEqual(snap['counts'], dict(integrated=1, pending=1))
        self.assertIn('1 malformed queue tasks skipped.', snap['warnings'])
        self.assertEqual({t['target']: t['best'] for t in snap['tasks']}, {'tu/done': 0, 'tu/near': 3})
        detail = adapter.target_detail('tu/near')
        self.assertEqual((detail['unknown_cost'], detail['best']), (1, 3))
        # Missing ELF/inventory degrades to an explicit state, not an exception.
        self.assertIsInstance(snap['warnings'], list)

    def test_adapter_validates_ids_and_queries(self):
        adapter = cvs2.Cvs2Adapter(self.root)
        for bad in ('../CONTEXT.md', 'tu', 'tu/f/g', '', None, 'tu/f\n'):
            self.assertIsNone(adapter.target_detail(bad))
        self.assertIsNone(adapter.target_detail('tu/absent'))
        self.assertEqual(adapter.status_query({}), dict(range_='all', run=None))
        self.assertEqual(adapter.status_query(dict(run=['legacy'])), dict(range_='all', run='legacy'))
        self.assertIsNone(adapter.status_query(dict(range=['forever'])))
        self.assertIsNone(adapter.status_query(dict(run=['../x'])))

    def test_server_has_no_project_knowledge(self):
        tree = ast.parse((TOOLS / 'match_dashboard.py').read_text())
        imported = {a.name for n in ast.walk(tree) if isinstance(n, ast.Import) for a in n.names}
        imported |= {n.module for n in ast.walk(tree) if isinstance(n, ast.ImportFrom)}
        self.assertFalse(imported & {'match_progress', 'match_runs', 'hand_matches', 'match_phase',
                                     'match_telemetry'})
        source = (TOOLS / 'match_dashboard.py').read_text()
        for cvs2_detail in ('try/matching', 'attempts.jsonl', 'queue.json', 'INCLUDE_ASM', 'src/'):
            self.assertNotIn(cvs2_detail, source)

    def test_server_serves_any_adapter(self):
        page = self.root / 'page.html'
        page.write_text('<p>other project</p>')

        class Fake:
            def __init__(self):
                self.page = page

            def status_query(self, query):
                return dict(scope=query.get('scope', ['all'])[0])

            def snapshot(self, scope):
                return dict(project='other', scope=scope)

            def target_detail(self, target):
                return dict(id=target) if target == 'opaque-1' else None

        server = ThreadingHTTPServer(('127.0.0.1', 0), match_dashboard.handler(self.root, Fake()))
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()
        base = f'http://127.0.0.1:{server.server_port}'
        try:
            with urlopen(base + '/api/status?scope=lib') as response:
                self.assertEqual(json.load(response), dict(project='other', scope='lib'))
            with urlopen(base + '/api/target?name=opaque-1') as response:
                self.assertEqual(json.load(response), dict(id='opaque-1'))
            with urlopen(base + '/') as response:
                self.assertEqual(response.read(), b'<p>other project</p>')
            with self.assertRaises(HTTPError) as caught:
                urlopen(base + '/api/target?name=tu/f')
            self.assertEqual(caught.exception.code, 404)
            caught.exception.close()
        finally:
            server.shutdown()
            server.server_close()
            thread.join()


if __name__ == '__main__':
    unittest.main()
