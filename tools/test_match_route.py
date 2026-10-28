#!/usr/bin/env python3
"""Tests for tools/match_route.py (R15) and the daemon's --learned-routes hook."""
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_route as r  # noqa: E402
import match_daemon as d  # noqa: E402


def row(target, model, before, after, cost):
    return dict(target=target, model=model, tier=model, diff_before=before, diff_after=after, cost_usd=cost)


class RouteTest(unittest.TestCase):
    def test_diff_class(self):
        self.assertEqual([r.diff_class(x) for x in (None, 3, 'diff=5', 'diff=6', 30, 'diff=31', 'compile', 'm2c', 'x')],
                         ['untried', 'diff_small', 'diff_small', 'diff_medium', 'diff_medium', 'diff_large',
                          'compile_error', 'm2c_fail', 'other'])

    def test_cheapest_per_solve_with_enough_targets(self):
        rows = []
        for i in range(4):  # small diffs: haiku solves 2/4 at $0.01, sonnet 4/4 at $0.10
            rows.append(row('t/s%d' % i, 'claude-haiku', 'diff=2', 'MATCH' if i < 2 else 'diff=1', .01))
            rows.append(row('t/s%d' % i, 'claude-sonnet', 'diff=2', 'MATCH', .10))
        for i in range(4):  # large diffs: haiku never solves, sonnet 1/4
            rows.append(row('t/l%d' % i, 'claude-haiku', 'diff=40', 'diff=40', .01))
            rows.append(row('t/l%d' % i, 'claude-sonnet', 'diff=40', 'MATCH' if i == 0 else 'diff=9', .10))
        rows += [row('t/m%d' % i, 'codex-default', 'diff=10', 'MATCH', None) for i in range(4)]
        rows.append(row('t/s0', 'cpu', 'diff=2', 'MATCH', 0))  # tier0 ignored
        rep = r.report(rows, min_targets=4)
        self.assertEqual(rep['routes'], {'diff_small': 'claude-haiku', 'diff_large': 'claude-sonnet'})
        self.assertEqual(rep['classes']['diff_small']['claude-haiku']['usd_per_solve'], .02)
        self.assertIsNone(rep['classes']['diff_medium']['codex']['usd_per_solve'])  # unknown cost never routed
        self.assertEqual(r.report(rows, min_targets=5)['routes'], {})  # too few samples: default stays

    def test_cli_report_on_empty_log(self):
        with tempfile.TemporaryDirectory() as tmp, patch('builtins.print'):
            out = Path(tmp, 'routes.json')
            with patch.object(sys, 'argv', ['match_route.py', 'report', '--log', str(Path(tmp, 'none')), '--out', str(out)]):
                r.main()
            self.assertEqual(json.loads(out.read_text())['routes'], {})


class DaemonRouteTest(unittest.TestCase):
    def run_one(self, routes, tier0_score):
        a = d.argparse.Namespace(row_owner=None, owner='me', target=None, backend='claude-sonnet', attempts=1,
                                 tier0=True, perm_time=0, routes=routes, batch=2)
        used = []
        def matching(*args, env=None):
            return json.dumps({'target': 'tu/fn', 'token': 'k'}) if args[0] == 'claim' else ''
        def backend(name, budget=None):
            used.append(name)
            return d.stub_backend
        with patch.object(d, 'matching', side_effect=matching), \
                patch.object(d, 'tier0', return_value=(tier0_score, None, [])), patch.object(d, 'log_tier0'), \
                patch.object(d, 'configured_backend', side_effect=backend), \
                patch.object(d, 'attempt_loop', return_value=(3, None, {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0})):
            out = d._run_one(a, log=lambda x: None)
        return used, out

    def test_route_by_class_and_fallback(self):
        routes = {'diff_small': 'claude-haiku'}
        self.assertEqual(self.run_one(routes, 2)[0], ['claude-haiku'])
        self.assertEqual(self.run_one(routes, 2)[1]['tier'], 'claude-haiku')
        self.assertEqual(self.run_one(routes, 50)[0], ['claude-sonnet'])
        self.assertEqual(self.run_one(None, 2)[0], ['claude-sonnet'])

    def test_soft_usage_stop_covers_routes(self):
        a = d.argparse.Namespace(usage_cmd='echo 50', claude_soft_stop=10, claude_hard_stop=90,
                                 routes={'diff_small': 'claude-haiku'})
        self.assertIn('claude-5h-soft', d.usage_gate(a, ['codex'])[0])


if __name__ == '__main__':
    unittest.main()
