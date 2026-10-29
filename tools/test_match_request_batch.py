"""R59 offline partial replies, isolation, per-target budgets and process accounting."""
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import Mock, patch

import match_request_batch as b
from match_request_bench import summarize


class RequestBatchTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(); self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.rows = []
        for fn in ('a', 'b'):
            root = self.root / fn; root.mkdir()
            seed = root / (fn + '.c'); seed.write_text('extern int shared;\nint ' + fn + '(void) { return 0; }\n')
            self.rows.append(dict(target='tu/'+fn, owner='owner', token=fn, scratch=str(root),
                                  best_draft=str(seed), score=5, remaining_attempts=2, feedback='diff=5'))
        self.assembly = {'tu/a':'glabel a\n jr ra', 'tu/b':'glabel b\n jr ra'}

    def reply(self, *names):
        return json.dumps({'tu/'+fn:'int '+fn+'(void) { return 1; }' for fn in names})

    def run_batch(self, backend, scorer, rows=None):
        with patch('match_family.compact_asm', side_effect=AssertionError('must use frozen assembly')):
            return b.attempt_batch(rows or self.rows, 'owner', backend, scorer, self.assembly, system='system')

    def test_partial_then_remaining_only_and_same_tu_separate_files(self):
        backend = Mock(side_effect=[(self.reply('a'), {'tokens_in':100}), (self.reply('b'), {'tokens_in':80})])
        scorer = Mock(return_value=(0, 'MATCH'))
        result = self.run_batch(backend, scorer)
        self.assertEqual(backend.call_count, 2)
        self.assertIn('## Shared C prefix', backend.call_args_list[0].args[0])
        self.assertNotIn('## TARGET tu/a', backend.call_args_list[1].args[0])
        self.assertEqual(result['targets']['tu/a']['attempts_used'], 1)
        self.assertEqual(result['targets']['tu/b']['attempts_used'], 2)
        paths = [call.args[1] for call in scorer.call_args_list]
        self.assertEqual([p.name for p in paths], ['a.c','b.c'])
        self.assertFalse(paths[0].is_relative_to(self.root/'b'))
        self.assertEqual(len(result['calls']), 2)  # Not one usage row per target.

    def test_individual_budgets_and_worse_reply_keep_best(self):
        self.rows[0]['remaining_attempts'] = 1
        backend = Mock(side_effect=[(self.reply('a','b'), {}), (self.reply('b'), {})])
        scorer = Mock(side_effect=[(9,'worse'),(3,'improved'),(4,'worse')])
        result = self.run_batch(backend, scorer)
        self.assertEqual(result['targets']['tu/a']['best_score'], 5)
        self.assertEqual(result['targets']['tu/a']['attempts_used'], 1)
        self.assertEqual(result['targets']['tu/a']['best_draft'], self.rows[0]['best_draft'])
        self.assertEqual(result['targets']['tu/b']['best_score'], 3)
        self.assertIn('attempt-1',result['targets']['tu/b']['best_draft'])
        self.assertEqual(result['targets']['tu/b']['attempts_used'], 2)

    def test_malformed_replies_consume_limits_without_scoring(self):
        for reply in ('not JSON', '[]', '{"tu/a":"x","tu/a":"y"}', '{"other/f":"x"}'):
            with self.subTest(reply=reply):
                backend = Mock(return_value=(reply, {})); scorer = Mock()
                result = self.run_batch(backend, scorer)
                self.assertEqual(backend.call_count, 2)
                scorer.assert_not_called()
                self.assertEqual(result['targets']['tu/a']['remaining_attempts'], 0)

    def test_parse_per_target_inline_asm_wrong_definition_and_partial(self):
        valid, errors = b.parse_reply(json.dumps({'tu/a':'int a(void) { return 1; }','tu/b':'int wrong(void) {}'}),['tu/a','tu/b'])
        self.assertEqual(list(valid),['tu/a']); self.assertIn('tu/b',errors)
        for code in ('void a(void) { asm("nop"); }', '```c\nvoid a(void) {}\n```',
                     'void a(void) {}\nvoid b(void) {}', 'void a(void);'):
            valid, errors = b.parse_reply(json.dumps({'tu/a':code}), ['tu/a'], ['tu/a','tu/b'])
            self.assertFalse(valid); self.assertIn('tu/a',errors)

    def test_limits_zero_and_existing_match_never_dispatched(self):
        self.rows[0]['remaining_attempts']=0; self.rows[1]['score']=0
        backend=Mock(); scorer=Mock()
        result=self.run_batch(backend,scorer)
        backend.assert_not_called(); scorer.assert_not_called()
        self.assertEqual(result['calls'],[])

    def test_invalid_assignment_authority_scratch_and_mixed_tu_refused(self):
        for change in (dict(owner='other'),dict(token=''),dict(token='a'),dict(scratch=str(self.root)),
                       dict(best_draft='/tmp/foreign.c'),dict(remaining_attempts=-1),dict(remaining_attempts=True),
                       dict(target='other/b')):
            rows=[dict(r) for r in self.rows]; rows[1].update(change)
            backend=Mock()
            with self.subTest(change=change), self.assertRaises(ValueError):
                self.run_batch(backend,Mock(),rows)
            backend.assert_not_called()

    def test_infrastructure_failure_stops_entire_batch(self):
        backend=Mock(side_effect=RuntimeError('transport failed'))
        with self.assertRaisesRegex(RuntimeError,'transport failed'):
            self.run_batch(backend,Mock())
        self.assertEqual(backend.call_count,1)
        backend=Mock(return_value=(self.reply('a','b'),{}))
        with self.assertRaisesRegex(RuntimeError,'compiler failed'):
            self.run_batch(backend,Mock(side_effect=RuntimeError('compiler failed')))
        self.assertEqual(backend.call_count,1)

    def test_process_usage_not_multiplied_by_target_count(self):
        result=self.run_batch(Mock(return_value=(self.reply('a','b'),dict(tokens_in=100,cache_read=80,tokens_out=10))),
                              Mock(return_value=(0,'MATCH')))
        report=summarize({'batch':result})['modes']['batch']
        self.assertEqual(report['tokens_in'],100)
        self.assertEqual(report['input_excluding_cache_reads'],20)
        self.assertEqual(report['candidate_matches'],2)
        self.assertEqual(report['per_candidate_match']['tokens_in'],50)
        self.assertIsNone(report['integrated_matches'])
        self.assertIsNone(report['per_integrated_match']['tokens_in'])
        result['calls'][0]['cache_read']=None
        self.assertIsNone(summarize({'batch':result})['modes']['batch']['input_excluding_cache_reads'])

    def test_both_misses_have_null_efficiency_ratios(self):
        result=self.run_batch(Mock(return_value=(self.reply('a','b'),{})),Mock(return_value=(9,'worse')))
        report=summarize({'batch':result})['modes']['batch']
        self.assertEqual(report['candidate_matches'],0)
        self.assertIsNone(report['per_candidate_match']['tokens_in'])

    def test_json_protocol_replaces_single_c_contract(self):
        system=b.instructions()
        self.assertIn('JSON object',system)
        self.assertNotIn('Reply with ONE complete C file',system)

    def test_optional_outer_json_fence_is_unambiguous(self):
        valid, errors = b.parse_reply('```json\n' + self.reply('a') + '\n```', ['tu/a'])
        self.assertIn('tu/a', valid); self.assertFalse(errors)

    def test_oversized_context_fails_before_dispatch(self):
        self.assembly['tu/a'] = 'x' * 30000
        backend = Mock()
        with self.assertRaisesRegex(ValueError, 'context exceeds'):
            self.run_batch(backend, Mock())
        backend.assert_not_called()
