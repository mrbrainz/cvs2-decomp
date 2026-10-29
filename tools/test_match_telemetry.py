"""Offline token accounting and integration provenance regressions."""
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
import matching as m
import match_daemon as d
from match_telemetry import aggregate, efficiency_report


class EfficiencyTest(unittest.TestCase):
    def test_s94_totals_summaries_and_rejected_match(self):
        rows = []
        for backend, count, inputs, cache, outputs, integrated in (
                ('codex', 18, 318434, 237312, 8227, 6),
                ('sonnet', 20, 41855, 3721, 9359, 1)):
            for i in range(count):
                rows.append(dict(kind='call', model=backend, tier=backend, run_id=f'{backend}{i}',
                                 target=f't/f{i}', tokens_in=inputs if i == 0 else 0,
                                 cache_read=cache if i == 0 else 0, tokens_out=outputs if i == 0 else 0,
                                 diff_after=0 if i < integrated + 1 else 5))
                result = dict(kind='result', run_id=f'{backend}{i}', target=f't/f{i}',
                              outcome='integrated' if i < integrated else 'rejected')
                rows.extend([result, dict(rows[-1], kind='summary')])
        report = efficiency_report(rows)['by_backend']
        self.assertEqual(report['codex']['input_excluding_cache_reads'], 81122)
        self.assertEqual(report['sonnet']['input_excluding_cache_reads'], 38134)
        self.assertEqual(report['codex']['calls'], 18)
        self.assertEqual(report['codex']['integrated_matches'], 6)
        self.assertEqual(report['codex']['function_matches'], 7)
        self.assertAlmostEqual(report['codex']['per_integrated_match']['tokens_in'], 318434 / 6)

    def test_unknown_cache_and_integration_and_zero_denominator(self):
        row = dict(kind='call', model='codex', run_id='r', target='t/f', tokens_in=12, tokens_out=2)
        report = lambda rows: efficiency_report(rows)['by_backend']['codex']
        self.assertIsNone(report([row])['cache_read'])
        self.assertIsNone(report([row])['integrated_matches'])
        result = dict(kind='result', run_id='r', target='t/f', outcome='rejected')
        stat = report([row, result])
        self.assertEqual(stat['integrated_matches'], 0)
        self.assertIsNone(stat['per_integrated_match']['tokens_in'])
        self.assertIsNone(report([dict(row, cache_read=13)])['input_excluding_cache_reads'])
        self.assertIsNone(report([dict(row, tokens_in=None, cache_read=0)])['tokens_in'])

    def test_persistence_and_result_linkage(self):
        import json
        with tempfile.TemporaryDirectory() as tmp:
            q = m.Queue(Path(tmp))
            with patch.object(m, 'default_queue', return_value=q.path):
                d.call_recorder('t/f', 'owner', 'codex', 'codex')(
                    dict(tokens_in=10, cache_read=8, tokens_out=1, cost_usd=None,
                         wall_s=1, best=5, score=0))
                first = json.loads((q.path / 'attempts.jsonl').read_text().splitlines()[0])
                d.record_result(dict(target='t/f', tier='codex', run_id=first['run_id'],
                                     status='integrated', commit='abc'), 'owner')
            rows = [json.loads(l) for l in (q.path / 'attempts.jsonl').read_text().splitlines()]
        self.assertEqual(rows[0]['cache_read'], 8)
        self.assertEqual(efficiency_report(rows)['by_backend']['codex']['integrated_matches'], 1)
        self.assertEqual(aggregate(rows)[0]['codex']['attempts'], 1)

    def test_terminal_result_waits_for_batch_and_uses_run_id(self):
        from types import SimpleNamespace
        args = SimpleNamespace(owner='owner')
        with patch.object(d, '_run_one', return_value=dict(target='t/f', status='integrated')), \
                patch.object(d, 'record_result') as record:
            out = d.run_one(args, None)
            self.assertTrue(out['run_id'])
            record.assert_called_once_with(out, 'owner')
        with patch.object(d, '_run_one', return_value=dict(target='t/f', status='submitted MATCH')), \
                patch.object(d, 'record_result') as record:
            d.run_one(args, None)
            record.assert_not_called()
        out = dict(target='t/f', status='submitted MATCH', run_id='r')
        args = SimpleNamespace(owner='owner', row_owner=None, commit=False)
        with patch.object(d, 'matching', return_value='{"verified": [], "rejected": {"t/f": "gate"}, "skipped": {}, "builds": 1}'), \
                patch.object(d, 'include_asm_count', return_value=1), \
                patch.object(d, 'batch_phase'), patch.object(d, 'record_result') as record:
            d.flush_batch(args, [out])
            self.assertEqual(out['status'], 'rejected')
            self.assertEqual(out['run_id'], 'r')
            record.assert_called_once_with(out, 'owner')
