#!/usr/bin/env python3
"""R102 ladder tests with fake tier functions: no compiler, no model calls."""
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_ladder as L


class Fakes:
    """Scripted tier results: plan[tier] = list of scores returned on successive calls."""
    def __init__(self, tmp, plan):
        self.tmp, self.plan, self.calls = Path(tmp), {k: list(v) for k, v in plan.items()}, []

    def fn(self, name):
        def tier(target, score, draft, cfg):
            self.calls.append((name, target, score))
            seq = self.plan.get(name) or [None]
            s = seq.pop(0) if len(seq) > 1 else seq[0]
            if s is None:
                return None, None, {'skipped': 'fake'} if name == 't3' else {}
            p = self.tmp / f'{target.replace("/", "_")}_{name}_{len(self.calls)}.c'
            p.write_text(f'/* {name} {s} */\n')
            return s, p, {}
        return tier

    def fns(self):
        return {t: self.fn(t) for t in ('t0', 't1', 't2', 't3', 't4')}


class LadderTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.dir = Path(self.tmp.name)

    def tearDown(self):
        self.tmp.cleanup()

    def cfg(self, **kw):
        c = dict(tiers=L.parse_tiers('0-5'), codex=False, codex_attempts=2, max_diff=8, perm_time=10,
                 repair_seconds=5, state=self.dir / 'state.json', out=self.dir, budget=None)
        c.update(kw)
        return c

    def test_stops_at_first_match(self):
        f = Fakes(self.dir, {'t0': [6], 't1': [0]})
        st = L.run(['a/f'], self.cfg(), f.fns())
        self.assertEqual(st['a/f']['best_score'], 0)
        self.assertEqual([c[0] for c in f.calls], ['t0', 't1'])
        self.assertTrue(st['a/f']['done'])

    def test_no_codex_without_opt_in(self):
        f = Fakes(self.dir, {'t0': [4], 't1': [None], 't2': [3], 't3': [None], 't4': [0]})
        st = L.run(['a/f'], self.cfg(), f.fns())
        self.assertNotIn('t4', [c[0] for c in f.calls])
        self.assertEqual(st['a/f']['gate'], 'codex not enabled')
        self.assertEqual(st['a/f']['best_score'], 3)

    def test_gate_blocks_large_diff(self):
        f = Fakes(self.dir, {'t0': [40], 't4': [0]})
        st = L.run(['a/f'], self.cfg(codex=True), f.fns())
        self.assertNotIn('t4', [c[0] for c in f.calls])
        self.assertTrue(st['a/f']['gate'].startswith('diff 40'))

    def test_gate_blocks_parked(self):
        f = Fakes(self.dir, {'t0': [4], 't4': [0]})
        st = L.run(['a/f'], self.cfg(codex=True), f.fns(), parked={'a/f': {}})
        self.assertEqual(st['a/f']['gate'], 'parked')

    def test_codex_then_t5_repair(self):
        f = Fakes(self.dir, {'t0': [5], 't1': [None], 't2': [5, 0], 't3': [None], 't4': [2]})
        st = L.run(['a/f'], self.cfg(codex=True), f.fns())
        names = [c[0] for c in f.calls]
        self.assertEqual(names, ['t0', 't1', 't2', 't3', 't4', 't2'])
        self.assertEqual(st['a/f']['best_score'], 0)
        self.assertIn('t5', st['a/f']['tiers'])

    def test_resume_skips_finished_tiers(self):
        cfg = self.cfg(tiers=L.parse_tiers('0-1'))
        L.run(['a/f'], cfg, Fakes(self.dir, {'t0': [6], 't1': [None]}).fns())
        f = Fakes(self.dir, {'t2': [3], 't3': [None]})
        st = L.run(['a/f'], self.cfg(tiers=L.parse_tiers('0-3')), f.fns())
        self.assertEqual([c[0] for c in f.calls], ['t2', 't3'])
        self.assertEqual(st['a/f']['best_score'], 3)

    def test_unchanged_c_not_resent(self):
        f = Fakes(self.dir, {'t0': [4], 't1': [None], 't2': [None], 't3': [None], 't4': [None]})
        st = L.run(['a/f'], self.cfg(codex=True), f.fns())
        self.assertEqual([c[0] for c in f.calls].count('t4'), 1)
        rec = st['a/f']
        rec['tiers'].pop('t4'); rec['done'] = False
        L.save_state(self.dir / 'state.json', st)
        f2 = Fakes(self.dir, {'t4': [0]})
        st = L.run(['a/f'], self.cfg(codex=True), f2.fns())
        self.assertEqual(st['a/f']['gate'], 'unchanged-since-codex')
        self.assertEqual(f2.calls, [])

    def test_budget_stop_ends_run(self):
        class B: reason = 'max-openai-usd'
        f = Fakes(self.dir, {'t0': [4], 't4': [None]})
        st = L.run(['a/f', 'a/g'], self.cfg(codex=True, budget=B()), f.fns())
        self.assertNotIn('a/g', [c[1] for c in f.calls])
        self.assertFalse(st['a/g']['done'])

    def test_manifest_grid_and_report(self):
        rows = []
        f = Fakes(self.dir, {'t0': [6], 't1': [0]})
        st = L.run(['a/f'], self.cfg(), f.fns(), manifest=rows.append)
        last = rows[-1][0]
        self.assertEqual(last['cells']['t0'], 6)
        self.assertEqual(last['cells']['t1'], 0)
        self.assertIsNone(last['cells']['t4'])
        rep = L.report(st)
        self.assertEqual(rep['matched'], 1)
        self.assertEqual(rep['tiers']['t1']['match'], 1)
        self.assertEqual(rep['codex_calls'], 0)


class R103Test(unittest.TestCase):
    cfg = dict(perm_time=60, perm_max_diff=6, perm_time_close=300)

    def test_small_function_permuted_by_diff(self):
        self.assertEqual(L.perm_plan(4, 0.9375, self.cfg), (60, None))   # pl16_sp34
        self.assertEqual(L.perm_plan(6, 0.8125, self.cfg), (60, None))   # jp_catch_check2

    def test_large_diff_needs_similarity(self):
        self.assertEqual(L.perm_plan(12, 0.97, self.cfg), (60, None))
        self.assertIsNone(L.perm_plan(12, 0.80, self.cfg)[0])
        self.assertIsNone(L.perm_plan(None, None, self.cfg)[0])
        self.assertIsNone(L.perm_plan(4, 0.9, dict(self.cfg, perm_time=0))[0])

    def test_close_misses_run_longer(self):
        self.assertEqual(L.perm_plan(3, 0.98, self.cfg), (300, None))
        self.assertEqual(L.perm_plan(2, 0.98, dict(self.cfg, perm_time=600)), (600, None))

    def test_no_twin_cell(self):
        rec = L.new_record('a/f')
        rec['tiers'] = {'t1': {'skipped': 'no twin', 'score': None}, 't3': {'skipped': 'diff 9', 'score': None}}
        row = L.grid_row(rec)
        self.assertEqual((row['cells']['t1'], row['cells']['t3']), ('skip', 'skip'))
        self.assertEqual(row['notes'], {'t1': 'No matched twin to copy', 't3': 'Too far off to shuffle'})

    def test_reasons(self):
        self.assertIsNone(L.why({'score': 3}))
        self.assertEqual(L.why({'blocked': 'max-codex-calls', 'score': None}), 'Codex call limit reached')
        self.assertEqual(L.why({'needs_splice': False, 'similarity': 0.98, 'score': None}), 'Shuffled, nothing better found')
        self.assertEqual(L.why({'name': None, 'twin': None, 'score': None}), 'No better version found')


class CallBudgetTest(unittest.TestCase):
    def test_counts_and_blocks(self):
        import match_daemon as d
        from unittest.mock import patch
        sent = []
        with patch.dict(d.BACKENDS, {'codex-terra-low': lambda p, s: sent.append(p) or ('x', {})}):
            b = L.CallBudget(2)
            call = b.wrap('codex-terra-low')
            call('a', ''); call('b', '')
            with self.assertRaises(d.OpenAICapBlocked):
                call('c', '')
        self.assertEqual((sent, b.used, b.reason), (['a', 'b'], 2, 'max-codex-calls'))


if __name__ == '__main__':
    unittest.main()
