"""Offline fixtures for frozen matching baselines (R86): no model calls, no compiler."""
import json
import os
from pathlib import Path
import tempfile
import unittest

import match_baseline as b

S = 'sess1'


def row(target, kind, t, **kw):
    return dict(dict(session=S, target=target, kind=kind, time=f'2026-10-30T00:{t:02d}:00+00:00', model='q',
                     tier='q', outcome='fail', diff_before=None, diff_after=None, limitations=None,
                     tokens_in=0, tokens_out=0, wall_s=1.0), **kw)


class BaselineTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.seeds = self.root / 'am'
        self.seeds.mkdir()
        for fn in ('f', 'g'):
            (self.seeds / f'{fn}.c').write_text('seed\n')
            os.utime(self.seeds / f'{fn}.c', (0, 0))
        rows = [row('tu/f', 'cpu', 1, model='cpu', wall_s=2.0),
                row('tu/f', 'call', 2, outcome='model-fail', diff_before=5, diff_after=5, tokens_in=10),
                row('tu/f', 'call', 3, outcome='model-match', diff_before=5, diff_after=0),
                row('tu/f', 'result', 4, outcome='integrated'),
                row('tu/g', 'call', 5, outcome='model-fail', diff_before=8, diff_after=None, limitations='inline asm'),
                row('tu/g', 'call', 6, outcome='model-fail', diff_before=8, diff_after=8),
                row('tu/h', 'cpu', 7, model='cpu'),
                dict(row('tu/f', 'call', 8), session='other')]
        self.attempts = self.root / 'attempts.jsonl'
        self.attempts.write_text(''.join(json.dumps(r) + '\n' for r in rows))
        for tgt, t, drafts in (('tu/f', 1, ['seed\n', 'x\n']), ('tu/g', 4, ['reply', 'seed\n'])):
            run = self.root / 'runs' / f'r_model-attempts_{tgt[-1]}'
            fn = tgt[-1]
            for i, text in enumerate(drafts):
                p = run / 'targets' / tgt / 'attempts' / str(i) / f'{fn}.c'
                p.parent.mkdir(parents=True)
                p.write_text(text)
            (run / 'run.json').write_text(json.dumps(dict(created=f'2026-10-30T00:{t:02d}:30+00:00', targets=[tgt],
                                                          source_revision='abc', inputs_sha256='def')))

    def freeze(self, name='out'):
        return b.freeze(S, self.root / name, self.attempts, self.root / 'runs', self.seeds)

    def test_totals_and_categories(self):
        rep = b.report(self.freeze())
        self.assertEqual(rep['totals'], dict(targets=3, calls=4, integrated=1, exact_model=1, exact_cpu=0, improved_targets=1, model_improved_targets=1, cpu_improved_targets=0, both_improved_targets=0))
        self.assertEqual(rep['targets_by_progress'], {'exact': 1, 'unchanged/worse': 1, 'skipped': 1})
        self.assertEqual(rep['calls_by_kind'], {'same score, identical C': 2, 'exact': 1, 'rejected': 1})
        self.assertEqual(rep['tokens']['in'], 10)
        self.assertEqual(rep['wall_s']['compiler (cpu tier)'], 3.0)

    def test_same_score_different_c_is_not_duplicate(self):
        m = self.freeze()
        (self.seeds / 'g.c').write_text('changed\n')
        m['targets']['tu/g']['calls'][1]['draft_sha256'] = 'other'
        self.assertEqual(b.report(m)['calls_by_kind']['same score, different C'], 1)

    def test_seed_modified_after_session_is_missing_not_substituted(self):
        os.utime(self.seeds / 'f.c', None)
        m = self.freeze()
        self.assertTrue(m['targets']['tu/f']['seed']['status'].startswith('missing'))
        self.assertFalse((self.root / 'out/targets/tu/f/seed.c').exists())

    def test_never_overwrites_and_compare_requires_identical_inputs(self):
        a = b.report(self.freeze('a'))
        with self.assertRaises(SystemExit):
            self.freeze('a')
        self.assertEqual(b.compare(a, a)['totals']['b']['calls'], 4)
        with self.assertRaises(SystemExit):
            b.compare(a, dict(a, frozen_inputs_sha256='x'))

    def entry(self, initial, scores, cpu=None):
        best = initial
        calls = []
        for index, value in enumerate(scores):
            calls.append(dict(row('tu/f', 'call', index+1, outcome='model-match' if value == 0 else 'model-fail',
                                  diff_before=best, diff_after=value), draft_sha256=None))
            best = b.best_score([best,value])
        other = [] if cpu is None else [row('tu/f','cpu',20,tier='cpu-repair',diff_before=best,diff_after=cpu)]
        return dict(seed=dict(status='verified',sha256='seed'),calls=calls,other=other,initial_score=initial)

    def test_model_cpu_and_combined_nonzero_progress_are_counted_once(self):
        manifest=self.freeze()
        manifest['targets']={'tu/model':self.entry(10,[7],7), 'tu/cpu':self.entry(10,[10],7),
                             'tu/combined':self.entry(10,[8],6)}
        report=b.report(manifest)
        self.assertEqual(report['totals']['improved_targets'],3)
        self.assertEqual(report['totals']['model_improved_targets'],2)
        self.assertEqual(report['totals']['cpu_improved_targets'],2)
        self.assertEqual(report['totals']['both_improved_targets'],1)
        self.assertEqual(report['targets_by_progress_source'],{'model':1,'cpu':1,'model+cpu':1})
        self.assertEqual([t['best'] for t in report['per_target']],[7,7,6])
        self.assertEqual(report['targets_by_progress'],{'strict improvement':3})

    def test_cpu_only_without_calls_and_worse_candidates_preserve_seed(self):
        cpu=self.entry(10,[],5)
        result=b.classify('tu/cpu',cpu)
        self.assertEqual((result['initial'],result['model_best'],result['cpu_best'],result['best']),(10,10,5,5))
        self.assertEqual(result['progress_source'],'cpu')
        self.assertFalse(result['model_improved'])
        result=b.classify('tu/worse',self.entry(4,[9,None],8))
        self.assertEqual(result['best'],4)
        self.assertEqual(result['progress'],'unchanged/worse')
        self.assertFalse(result['improved'])

    def test_cpu_exact_and_legacy_unknown_scores(self):
        exact=b.classify('tu/exact',self.entry(5,[3],0))
        self.assertEqual((exact['best'],exact['attribution'],exact['progress_source']),(0,'cpu','model+cpu'))
        unknown=self.entry(None,[5])
        result=b.classify('tu/unknown',unknown)
        self.assertEqual(result['progress'],'scored (initial unknown)')
        self.assertIsNone(result['model_improved'])
        self.assertIsNone(result['improved'])
        result=b.classify('tu/invalid',self.entry(None,[True,-1]))
        self.assertIsNone(result['best'])
        self.assertNotEqual(result['progress'],'exact')

    def test_cpu_unknown_start_does_not_invent_an_improvement(self):
        entry=self.entry(None,[],5)
        result=b.classify('tu/unknown-cpu',entry)
        self.assertEqual(result['best'],5)
        self.assertIsNone(result['improved'])
        self.assertIsNone(result['cpu_improved'])
        self.assertEqual(result['progress'],'scored (initial unknown)')

    def test_legacy_paired_defaults_are_unknown_not_effective_limits(self):
        manifest=self.freeze()
        manifest.update(session='paired-baseline',options=dict(max_calls=10,until='23:59'))
        report=b.report(manifest)
        self.assertIsNone(report['dispatch']['global_call_cap'])
        self.assertIsNone(report['dispatch']['arm_call_cap'])
        self.assertIsNone(report['dispatch']['deadline_utc'])
        self.assertIn('UNVERIFIED',report['dispatch']['status'])
        self.assertIsNone(report['options']['max_calls'])
        self.assertNotIn('until',report['options'])
        self.assertEqual(manifest['options'],dict(max_calls=10,until='23:59'))


if __name__ == '__main__':
    unittest.main()
