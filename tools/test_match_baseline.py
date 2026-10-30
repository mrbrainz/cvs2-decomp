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
        self.assertEqual(rep['totals'], dict(targets=3, calls=4, integrated=1, exact_model=1, exact_cpu=0))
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


if __name__ == '__main__':
    unittest.main()
