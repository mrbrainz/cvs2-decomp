#!/usr/bin/env python3
"""R102 ladder tests with fake tier functions: no compiler, no model calls."""
import sys
import tempfile
import unittest
from unittest import mock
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

    def test_chosen_steps_run_in_order_and_report_progress(self):
        """R163: t0 -> t_fix -> t1..t3 whatever order they were named in; t_fix only for a draft that does not compile."""
        self.assertEqual(L.parse_tiers('t3,t_fix,t0'), ['t0', 't_fix', 't3'])
        self.assertEqual((L.parse_tiers('0-3'), L.parse_tiers('t2')), (['t0', 't1', 't2', 't3'], ['t2']))
        with self.assertRaises(SystemExit):
            L.parse_tiers('t0,t9')
        f, said = Fakes(self.dir, {'t0': [None, 6], 't_fix': [5], 't2': [3, 2]}), []
        fns = dict(f.fns(), t_fix=f.fn('t_fix'))
        cfg = self.cfg(tiers=L.parse_tiers('t2,t_fix,t0'), say=said.append)
        with mock.patch.object(L, 'keep', str):
            state = L.run(['a/f', 'a/g'], cfg, fns=fns)
            self.assertEqual([c[:2] for c in f.calls], [('t0', 'a/f'), ('t_fix', 'a/f'), ('t2', 'a/f'), ('t0', 'a/g'), ('t2', 'a/g')])
            self.assertEqual((state['a/f']['best_score'], state['a/g']['tiers']['t_fix']['skipped']), (3, 'draft compiles'))
            self.assertEqual([s for s in said if s.startswith('[')], ['[1/2] a/f', '[2/2] a/g'])
            self.assertTrue(any(s.startswith('a/f t_fix: diff 5 (') for s in said), said)
            # again: finished steps are skipped, unless --rerun asks for them
            n = len(f.calls)
            L.run(['a/f'], dict(cfg, tiers=['t0']), fns=fns)
            self.assertEqual(len(f.calls), n)
            L.run(['a/f'], dict(cfg, tiers=['t0'], rerun=True), fns=fns)
            self.assertEqual([c[0] for c in f.calls[n:]], ['t0'])

    def test_rerun_never_resends_an_unchanged_draft(self):
        d = self.dir / 'd.c'
        d.write_text('x')
        rec = dict(L.new_record('a/f'), best=str(d), best_score=4, sent=[L.fingerprint(d)], tiers={'t2': {}, 't4': {'score': 4}})
        L.reopen({'a/f': rec}, ['a/f'], ['t2', 't4'])
        self.assertEqual(list(rec['tiers']), ['t4'])

    def test_fingerprint_invalidation_reruns_downstream_tiers(self):
        # Initial run with draft 1
        d1 = self.dir / 'draft1.c'
        d1.write_text('void f(void) { int a = 1; }\n')
        rec = {
            'target': 'a/f',
            'best': str(d1),
            'best_score': 10,
            'tiers': {
                't0': {'score': 10, 'input_sha': None},
                't1': {'score': 10, 'input_sha': L.fingerprint(str(d1))},
                't2': {'score': 10, 'input_sha': L.fingerprint(str(d1))}
            },
            'sent': [],
            'gate': None,
            'done': False
        }
        # Change best draft to d2
        d2 = self.dir / 'draft2.c'
        d2.write_text('void f(void) { int a = 2; }\n')
        rec['best'] = str(d2)
        rec['best_score'] = 8

        f = Fakes(self.dir, {'t1': [4], 't2': [2], 't3': [None]})
        L.run_target(rec, self.cfg(), f.fns(), {}, lambda *a: None)
        # Verify t1 and t2 re-ran because input_sha did not match d2's fingerprint
        called_tiers = [c[0] for c in f.calls]
        self.assertIn('t1', called_tiers)
        self.assertIn('t2', called_tiers)
        self.assertEqual(rec['tiers']['t1']['input_sha'], L.fingerprint(str(d2)))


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
        self.assertEqual(L.why({'blocked': 'Neither agy nor gemini CLI found', 'score': None}), 'Neither agy nor gemini CLI found')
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
            # If reason is already set, call raises immediately
            b.reason = 'custom-error'
            with self.assertRaises(d.OpenAICapBlocked) as ctx:
                call('d', '')
            self.assertEqual(str(ctx.exception), 'custom-error')

    def test_luna_model_and_backend_aliases(self):
        import match_daemon as d
        from unittest.mock import patch
        backend = lambda p, s: ('ok', {'model': 'gpt-6-luna'})
        with patch.dict(d.BACKENDS, {'codex-luna-low': backend}):
            for alias in ('gpt-6-luna', 'codex-luna-low'):
                with self.subTest(alias=alias):
                    fn, tier, model = L.resolve_llm_backend('codex', alias, L.CallBudget(1))
                    self.assertEqual((tier, model), ('ladder-codex', 'gpt-6-luna'))
                    self.assertEqual(fn('p', 's'), ('ok', {'model': 'gpt-6-luna'}))

    def test_provider_and_model_resolution(self):
        import match_daemon as d
        from unittest.mock import patch
        seen = []
        b = L.CallBudget(6)
        with patch.dict(d.BACKENDS, {
            'codex-terra-low': lambda p, s: seen.append(('codex', p)) or ('c', {'model': 'gpt-6.1-terra'}),
            'claude-sonnet-5-5-low': lambda p, s: seen.append(('claude', p)) or ('c', {'model': 'claude-sonnet-5-5'}),
            'gemini-pro': lambda p, s: seen.append(('gemini', p)) or ('c', {'model': 'gemini-2.5-pro'}),
        }), patch.object(d, 'gemini_backend', side_effect=lambda m: lambda p, s: seen.append((f'gemini-{m}', p)) or ('c', {'model': m})):
            fn1, tier1, model1 = L.resolve_llm_backend('codex', None, b)
            fn2, tier2, model2 = L.resolve_llm_backend('claude', 'claude-sonnet-5-5', b)
            fn3, tier3, model3 = L.resolve_llm_backend('gemini', 'gemini-2.5-pro', b)
            fn_argon, tier_argon, model_argon = L.resolve_llm_backend('gemini', 'gemini-4-argon-low', b)
            fn_claude_agy, tier_claude_agy, model_claude_agy = L.resolve_llm_backend('gemini', 'claude-sonnet-5-5-low', b)
            fn_oss_agy, tier_oss_agy, model_oss_agy = L.resolve_llm_backend('gemini', 'gpt-oss-120b-medium', b)
            fn1('p1', 's'); fn2('p2', 's'); fn3('p3', 's'); fn_argon('p4', 's'); fn_claude_agy('p5', 's'); fn_oss_agy('p6', 's')
            with self.assertRaises(d.OpenAICapBlocked):
                fn3('p7', 's')
        self.assertEqual((tier1, model1), ('ladder-codex', 'gpt-6.1-terra'))
        self.assertEqual((tier2, model2), ('ladder-claude', 'claude-sonnet-5-5'))
        self.assertEqual((tier3, model3), ('ladder-gemini', 'gemini-2.5-pro'))
        self.assertEqual((tier_argon, model_argon), ('ladder-gemini', 'gemini-4-argon-low'))
        self.assertEqual((tier_claude_agy, model_claude_agy), ('ladder-gemini', 'claude-sonnet-5-5-low'))
        self.assertEqual((tier_oss_agy, model_oss_agy), ('ladder-gemini', 'gpt-oss-120b-medium'))
        self.assertEqual(seen, [('codex', 'p1'), ('claude', 'p2'), ('gemini', 'p3'),
                                ('gemini-gemini-4-argon-low', 'p4'),
                                ('gemini-claude-sonnet-5-5-low', 'p5'),
                                ('gemini-gpt-oss-120b-medium', 'p6')])
        with patch.object(d, 'gemini_backend', return_value=lambda p, s: ('custom-reply', {'model': 'gemini-exp'})) as gm:
            fn4, tier4, model4 = L.resolve_llm_backend('gemini', 'gemini-exp', L.CallBudget(1))
            self.assertEqual((tier4, model4), ('ladder-gemini', 'gemini-exp'))
            self.assertEqual(fn4('p', 's')[0], 'custom-reply')
            gm.assert_called_once_with('gemini-exp')
        with self.assertRaises(ValueError):
            L.resolve_llm_backend('unknown')

    def test_tier_t4_passes_provider_and_model(self):
        import match_daemon as d
        from unittest.mock import patch
        recorded = []
        def fake_loop(target, backend, attempts, draft=None, log=None):
            reply, usage = backend('prompt', 'sys')
            return 0, Path('/tmp/f.c'), usage
        with patch.object(d, 'attempt_loop', side_effect=fake_loop), \
             patch.object(d, 'call_recorder', side_effect=lambda t, o, tr, m: recorded.append((t, o, tr, m)) or (lambda r: None)), \
             patch.dict(d.BACKENDS, {'claude-opus-5-5-low': lambda p, s: ('ok', {'model': 'claude-opus-5-5'})}):
            cfg = dict(budget=L.CallBudget(2), codex_attempts=2, llm_provider='claude', llm_model='claude-opus-5-5')
            s, dr, info = L.tier_t4('tu/fn', 3, Path('/tmp/d.c'), cfg)
        self.assertEqual(s, 0)
        self.assertEqual((info['provider'], info['model'], info['calls']), ('claude', 'claude-opus-5-5', 1))
        self.assertEqual(recorded, [('tu/fn', 'match_ladder', 'ladder-claude', 'claude-opus-5-5')])

    def test_tier_t4_skips_oversized_prompt(self):
        import match_daemon as d
        from unittest.mock import patch
        def too_big(*a, **kw):
            raise d.BundleTooLarge('tu/fn: exceeds budget (10669 > 8000 chars)')
        with patch.object(d, 'attempt_loop', side_effect=too_big):
            s, dr, info = L.tier_t4('tu/fn', 3, Path('/tmp/d.c'), dict(budget=L.CallBudget(5), llm_provider='claude'))
        self.assertIsNone(s)
        self.assertIn('prompt too large', info['skipped'])
        self.assertNotIn('blocked', info)

    def test_tier_t4_handles_backend_error(self):
        import match_daemon as d
        from unittest.mock import patch
        budget = L.CallBudget(5)
        def fake_fail(*a, **kw):
            raise d.BackendError('gemini CLI not found on PATH')
        with patch.object(d, 'attempt_loop', side_effect=fake_fail):
            cfg = dict(budget=budget, codex_attempts=2, llm_provider='gemini', llm_model='gemini-4-argon-low')
            s, dr, info = L.tier_t4('tu/fn', 3, Path('/tmp/d.c'), cfg)
        self.assertIsNone(s)
        self.assertIsNone(dr)
        self.assertEqual(info['blocked'], 'gemini CLI not found on PATH')
        self.assertEqual(info['error'], 'gemini CLI not found on PATH')
        self.assertEqual(info['provider'], 'gemini')
        self.assertEqual(budget.reason, 'gemini CLI not found on PATH')


class ResolveTargetsTests(unittest.TestCase):
    """R155: ladder targets come from matching.db (--run, --set); a file is only a legacy fallback."""

    def args(self, **kw):
        import argparse
        base = dict(targets=None, run_id=None, target_set=None, tu=None, count=5, max_diff=20, llm_provider='codex')
        return argparse.Namespace(**{**base, **kw})

    def test_needs_exactly_one_source(self):
        with self.assertRaises(SystemExit):
            L.resolve_targets(self.args())
        with self.assertRaises(SystemExit):
            L.resolve_targets(self.args(run_id='x', target_set='near'))

    def test_run_reads_targets_from_runs_row(self):
        import match_db
        with tempfile.TemporaryDirectory() as tmp, mock.patch.object(L, 'ROOT', Path(tmp)):
            store = Path(tmp) / 'try/matching'
            store.mkdir(parents=True)
            match_db.runs_upsert(store, 'r1', purpose='pipeline-ladder', settings=dict(targets=['a/b', 'c/d']))
            self.assertEqual(L.resolve_targets(self.args(run_id='r1')), ['a/b', 'c/d'])
            with self.assertRaises(SystemExit):
                L.resolve_targets(self.args(run_id='missing'))

    def test_file_fallback(self):
        with tempfile.TemporaryDirectory() as tmp:
            f = Path(tmp) / 't.txt'
            f.write_text('a/b extra\n\nc/d\n')
            self.assertEqual(L.resolve_targets(self.args(targets=str(f))), ['a/b', 'c/d'])


class DaemonRunTargetsTests(unittest.TestCase):
    """R156: match_daemon --run reads its targets from the runs row, like the ladder."""

    def test_run_targets_from_row(self):
        import match_db, match_daemon
        with tempfile.TemporaryDirectory() as tmp, mock.patch.object(match_daemon, 'ROOT', Path(tmp)):
            store = Path(tmp) / 'try/matching'
            store.mkdir(parents=True)
            match_db.runs_upsert(store, 'q1', purpose='pipeline-qwen', settings=dict(targets=['a/b', 'c/d x']))
            self.assertEqual(match_daemon.run_targets('q1'), ['a/b', 'c/d'])
            with self.assertRaises(SystemExit):
                match_daemon.run_targets('missing')


if __name__ == '__main__':
    unittest.main()
