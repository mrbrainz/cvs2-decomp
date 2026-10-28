"""R21 offline prompt factoring, accounting and supervisor wiring tests."""
import json
from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import Mock, patch

import match_family as f
import match_supervisor as s


class FamilyTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.prefix = '#include "common.h"\nextern s32 shared;\n\n'
        self.rows = []
        for fn in ('a', 'b'):
            draft = self.root / (fn + '.c')
            draft.write_text(self.prefix + f'void {fn}(void) {{ shared++; }}\n')
            self.rows.append(dict(target='tu/' + fn, best_draft=str(draft),
                                  owner=fn, token=fn, scratch=str(self.root / fn),
                                  remaining_attempts=2, prepared=True))

    def context(self, rows=None, **kwargs):
        with patch.object(f, 'compact_asm', side_effect=lambda t: 'glabel ' + t.split('/')[1] + '\n jr $ra'):
            return f.context(rows or self.rows, **kwargs)

    def test_shared_prefix_once_and_each_independent_body_asm(self):
        text, metrics = self.context()
        self.assertEqual(text.count(self.prefix), 1)
        for fn in ('a', 'b'):
            self.assertIn(f'void {fn}(void) {{ shared++; }}', text)
            self.assertIn('glabel ' + fn, text)
        self.assertEqual(metrics['shared_chars_saved'], len(self.prefix))
        self.assertEqual(metrics['prompt_mode'], 'family')
        self.assertLess(metrics['context_chars'], metrics['repeated_context_chars'])
        self.assertEqual(self.context(self.rows[:1])[1]['prompt_mode'], 'single')

    def test_prefix_is_literal_and_target_specific_declarations_retained(self):
        path = Path(self.rows[1]['best_draft'])
        path.write_text(self.prefix + 'extern s32 different;\nvoid b(void) {}\n')
        text, metrics = self.context()
        self.assertIn('extern s32 different;', text)
        self.assertEqual(metrics['shared_prefix_chars'], len(self.prefix))
        # Multiline declarations and conditional directives are retained literally,
        # never parsed/merged into a new declaration set or compiled together.
        for row in self.rows:
            p = Path(row['best_draft'])
            p.write_text('#if A\nstruct X {\n int x;\n};\n#endif\n' + p.read_text())
        text, metrics = self.context()
        self.assertEqual(text.count('#if A'), 1)
        self.assertIn('#endif', text)

    def test_reject_mixed_tu_missing_ambiguous_duplicate_and_oversize(self):
        with self.assertRaises(ValueError):
            self.context(max_chars=50)
        with self.assertRaises(ValueError):
            self.context([self.rows[0], dict(self.rows[1], target='other/b')])
        with self.assertRaises(ValueError):
            self.context([self.rows[0], self.rows[0]])
        Path(self.rows[0]['best_draft']).write_text('void a(void);\n')
        with self.assertRaises(ValueError):
            self.context()
        Path(self.rows[0]['best_draft']).unlink()
        with self.assertRaises(OSError):
            self.context()

    def test_supervisor_opt_in_carries_assignment_boundaries_and_metrics(self):
        sup = s.Supervisor.__new__(s.Supervisor)
        sup.active = ['custom']
        sup.logdir = self.root / 'logs'
        sup.deadline = None
        sup.a = SimpleNamespace(attempts=3, family_prompts=True, worker_timeout=60)
        sup.log = Mock()
        sup.command = Mock(return_value=['fake-worker'])
        proc = Mock(pid=123)
        with patch.object(s.subprocess, 'Popen', return_value=proc), \
                patch.object(f, 'compact_asm', return_value='asm'):
            worker = sup.spawn(0, self.rows[0], 1, self.rows)
        worker['log'].close()
        prompt = sup.command.call_args.args[1]
        self.assertIn('Shared C prefix', prompt)
        for row in self.rows:
            self.assertIn(row['scratch'], prompt)
            self.assertIn('"remaining_attempts": 2', prompt)
        self.assertEqual(worker['prompt_metrics']['prompt_mode'], 'family')
        metrics_path = sup.logdir / 'r1-w0/prompt-metrics.json'
        self.assertEqual(json.loads(metrics_path.read_text()), worker['prompt_metrics'])
        sup.a.family_prompts = False
        with patch.object(s.subprocess, 'Popen', return_value=proc), patch.object(f, 'context') as context:
            worker = sup.spawn(1, self.rows[0], 1, self.rows)
            context.assert_not_called()
        worker['log'].close()
        self.assertEqual(worker['prompt_metrics']['prompt_mode'], 'assignments')

    def test_supervisor_missing_context_falls_back_without_scoring(self):
        sup = s.Supervisor.__new__(s.Supervisor)
        sup.active, sup.logdir, sup.deadline = ['custom'], self.root / 'logs', None
        sup.a = SimpleNamespace(attempts=3, family_prompts=True, worker_timeout=60)
        sup.log, sup.command = Mock(), Mock(return_value=['fake-worker'])
        with patch.object(s.subprocess, 'Popen', return_value=Mock(pid=1)), \
                patch.object(f, 'context', side_effect=ValueError('missing evidence')):
            worker = sup.spawn(0, self.rows[0], 1, self.rows)
        worker['log'].close()
        self.assertEqual(worker['prompt_metrics']['prompt_mode'], 'assignments')
        self.assertEqual(worker['prompt_metrics']['context_unavailable'], 'missing evidence')

    def summary(self, processes, accepted=('tu/a',)):
        path = self.root / f'summary-{len(list(self.root.glob("summary-*")))}.json'
        path.write_text(json.dumps(dict(accepted=accepted, processes=processes)))
        return path

    def process(self, mode='family', model='codex', **extra):
        return dict(targets=['tu/a', 'tu/b'], model=model, worker_model='test-model',
                    prompt_metrics={'prompt_mode': mode}, **extra)

    def test_comparison_keeps_modes_models_providers_and_unknown_costs_separate(self):
        paths = [self.summary([self.process(codex_reported_tokens=100)]),
                 self.summary([self.process(mode='single', codex_reported_tokens=200)]),
                 self.summary([self.process(model='claude', claude_cost_usd=.1,
                    claude_usage=dict(input_tokens=10, cache_creation_input_tokens=20,
                                      cache_read_input_tokens=30, output_tokens=5))])]
        result = f.compare(paths + paths[:1])
        self.assertEqual(len(result['groups']), 3)
        family, single, claude = result['groups']
        self.assertEqual(family['counters_per_accepted_match'], {'reported_tokens': 100})
        self.assertIsNone(family['cost_usd'])
        self.assertEqual(single['counters_per_accepted_match'], {'reported_tokens': 200})
        self.assertEqual(claude['counters_per_accepted_match']['cache_read_input_tokens'], 30)
        self.assertEqual(claude['cost_usd'], .1)

    def test_missing_usage_zero_matches_unlabelled_and_preflight_matches(self):
        path = self.summary([self.process(codex_reported_tokens=100), self.process(mode='assignments')],
                            accepted=['preflight/only'])
        result = f.compare([path])
        self.assertIsNone(result['groups'][0]['counters_per_accepted_match'])
        self.assertEqual(result['groups'][0]['accepted_matches'], 0)
        self.assertEqual(result['skipped_unlabelled_processes'], 1)
        paths = [self.summary([self.process(codex_reported_tokens=100)]),
                 self.summary([self.process()])]
        self.assertFalse(f.compare(paths)['groups'][0]['usage_complete'])
        self.assertIsNone(f.compare(paths)['groups'][0]['counters_per_accepted_match'])
        with self.assertRaises(ValueError):
            f.compare([self.summary([self.process(codex_reported_tokens=1)] * 2)])


if __name__ == '__main__':
    unittest.main()
