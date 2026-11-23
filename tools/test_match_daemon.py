#!/usr/bin/env python3
"""Offline tests for match_daemon / match_bundle helpers (no compiler, no model)."""
import os
import json
import threading
import tempfile
from types import SimpleNamespace
import time
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_bundle as b  # noqa: E402
import match_daemon as d  # noqa: E402
import matching as m  # noqa: E402


def setUpModule():
    # R29: recorders write via m.default_queue(); never let a test touch the real log.
    global _queue_dir, _queue_patch, _result_patch
    _queue_dir = tempfile.TemporaryDirectory()
    _queue_patch = patch.object(m, 'default_queue', return_value=Path(_queue_dir.name))
    _queue_patch.start()
    _result_patch = patch.object(d, 'record_result')
    _result_patch.start()


def tearDownModule():
    _result_patch.stop()
    _queue_patch.stop()
    _queue_dir.cleanup()


class Daemon(unittest.TestCase):
    def test_extract_c_rejects_non_c_and_inline_asm(self):
        self.assertEqual(d.extract_c('```c\nint f(void) { return 1; }\n```'), ('int f(void) { return 1; }\n', None))
        self.assertEqual(d.extract_c('sure, here it is')[1], 'no ```c block')
        for bad in ('asm("nop");', '__asm__ volatile ("nop");', 'INCLUDE_ASM("a", f);', 'asm { nop }'):
            self.assertEqual(d.extract_c('```c\n' + bad + '\n```')[1], 'inline asm', bad)
        self.assertIsNone(d.extract_c('```c\nint asmcount; void f(void) { asmcount = 1; }\n```')[1])

    def test_cause_guess(self):
        self.assertIn('register', b.cause(['-addu v0,a0,a1', '+addu v1,a0,a1']))
        self.assertEqual(b.cause(['-sw a0,0(sp)', '-lw v0,4(sp)', '+lw v0,4(sp)', '+sw a0,0(sp)']), 'instruction order')
        self.assertEqual(b.cause(['-paddub v0,a0,zero']), 'target-only paddub')

    def test_row_owner_bypasses_legacy_claim(self):
        row = '| Match | Matching / automatch | src/*.c | me 2026 | claimed |'
        with patch.object(m.Path, 'read_text', return_value=row):
            with patch.dict(os.environ, {'MATCH_ROW_OWNER': 'me 2026'}):
                self.assertFalse(m.legacy_claim())
            with patch.dict(os.environ, {'MATCH_ROW_OWNER': 'other'}):
                self.assertTrue(m.legacy_claim())


class IncludeTest(unittest.TestCase):
    def test_bare_reply_gets_tu_includes_plus_plw(self):
        with tempfile.TemporaryDirectory() as root:
            (Path(root) / 'src').mkdir()
            (Path(root) / 'src/tu.c').write_text('#include "common.h"\n#include "x.h"\nINCLUDE_ASM("a", f);\n')
            with patch.object(d, 'ROOT', Path(root)):
                out = d.with_includes('void f(void) {}\n', 'tu')
                self.assertTrue(out.startswith('#include "common.h"\n#include "x.h"\n#include "plw.h"\n'))
                self.assertTrue(out.endswith('void f(void) {}\n'))
                own = '#include "common.h"\nvoid f(void) {}\n'
                self.assertEqual(d.with_includes(own, 'tu'), own)  # reply's own includes win


class StopTest(unittest.TestCase):
    def test_stop_reason(self):
        self.assertIsNone(d.stop_reason(None, None, 5.0))
        self.assertEqual(d.stop_reason(100, None, 0, now=100), 'until')
        self.assertIsNone(d.stop_reason(100, 1.0, 0.5, now=99))
        self.assertEqual(d.stop_reason(None, 1.0, 1.0), 'max-usd')

    def test_until_rolls_to_tomorrow(self):
        now = time.mktime((2026, 10, 28, 12, 0, 0, 0, 0, -1))
        self.assertEqual(d.until_ts('13:00', now) - now, 3600)
        self.assertEqual(d.until_ts('11:00', now) - now, 23 * 3600)

    def test_flush_batch_commits_verified_once(self):
        calls = []
        def matching(*args, env=None):
            calls.append(args)
            if args[0] == 'integrate-batch':
                return ('{"verified": ["a/f", "b/g"], "builds": 1, "rejected": {"a/h": "ninja"}, "skipped": {}}'
                        '\nCommit the verified src/*.c together, then finish each target with that commit.')
            return ''
        a = type('A', (), dict(row_owner=None, owner='daemon', commit=True, backend='stub', coauthor='x'))()
        outs = [{'target': t} for t in ('a/f', 'a/h', 'b/g')]
        import automatch
        # R236: flush_batch checks each TU for switch tables first; the fake TUs have none
        with patch.object(d, 'matching', side_effect=matching), patch.object(d, 'include_asm_count', return_value=1), \
                patch.object(d.subprocess, 'run') as run, patch.object(automatch, '_fn_tables', return_value=[]), \
                patch.object(d.Path, 'read_text', return_value=''):
            run.return_value.stdout = 'rev\n'
            self.assertEqual(d.flush_batch(a, outs), 1)
        self.assertEqual([o['status'] for o in outs], ['integrated', 'rejected', 'integrated'])
        commit = run.call_args_list[0].args[0]
        self.assertEqual(commit[-2:], ['src/a.c', 'src/b.c'])
        self.assertEqual([c for c in calls if c[0] == 'finish'], [('finish', 'a/f', '--commit', 'rev'), ('finish', 'b/g', '--commit', 'rev')])


class Tier0Test(unittest.TestCase):
    def run_one(self, t0_score):
        calls, logged = [], []
        def matching(*args, env=None):
            calls.append(args)
            return '{"target": "tu/f", "token": "t"}' if args[0] == 'claim' else ''
        a = type('A', (), dict(row_owner=None, owner='daemon', target=None, backend='stub', attempts=1,
                               commit=False, batch=5, tier0=True, perm_time=0))()
        with patch.object(d, 'matching', side_effect=matching), \
                patch.object(d, 'tier0', return_value=(t0_score, Path('try/am/f.c'), ['automatch'])), \
                patch.object(d, 'log_tier0', side_effect=lambda *x: logged.append(x)), \
                patch.object(d, 'attempt_loop', return_value=(3, Path('x.c'), {'tokens_in': 9, 'tokens_out': 1, 'cost_usd': 0.1})) as loop:
            out = d.run_one(a, log=None)
        run = next(c for c in calls if c[0] == 'run')
        return out, loop, logged, run

    def test_phase_lifecycle_cpu_gates_commit_and_error(self):
        events = []
        def matching(*args, env=None):
            if args[0] == 'claim':
                return '{"target":"tu/f","token":"t"}'
            if args[0] == 'phase':
                events.append(json.loads(args[-1]))
            return ''
        a = type('A', (), dict(row_owner=None, owner='daemon', target='tu/f', backend='stub',
                               attempts=0, commit=True, coauthor='fixture', batch=1, tier0=True))()
        with patch.object(d, 'matching', side_effect=matching), patch.object(d, 'Heartbeat'), \
                patch.object(d, 'tier0', return_value=(0, Path('x.c'), [])), \
                patch.object(d, 'log_tier0'), patch.object(d, 'include_asm_count', return_value=1), \
                patch.object(d.subprocess, 'run'):
            d.run_one(a, None)
        self.assertEqual([p['stage'] for p in events if p], ['tier0', 'build-gates', 'committing'])
        self.assertIsNone(events[-1])
        events.clear()
        with patch.object(d, 'matching', side_effect=matching), patch.object(d, 'Heartbeat'), \
                patch.object(d, 'tier0', side_effect=RuntimeError('cpu failed')):
            with self.assertRaises(RuntimeError):
                d.run_one(a, None)
        self.assertIsNone(events[-1])
        self.assertIsNone(d.PHASE.get())

    def test_numbered_model_phases(self):
        phases = []
        record = lambda row: None
        record.phase = dict(tier='cheap', model='claude-haiku')
        token = d.PHASE.set(phases.append)
        try:
            with tempfile.TemporaryDirectory() as tmp, \
                    patch.object(d, 'default_draft', return_value=Path('fixture.c')), \
                    patch.object(d, 'bundle', side_effect=[('prompt', 5), ('prompt', 3), ('prompt', 0)]), \
                    patch.object(d, 'with_includes', side_effect=lambda c, tu: c), \
                    patch.object(d, 'system_prompt', return_value='system'):
                d.attempt_loop('tu/f', lambda p, s: ('```c\nvoid f(void) {}\n```', {}),
                               attempts=3, scratch=tmp, log=record)
        finally:
            d.PHASE.reset(token)
        self.assertEqual(phases, [dict(stage='model', tier='cheap', model='claude-haiku',
                                      attempt=i, total=3) for i in (1, 2)])

    def test_heartbeat_thread_beats_until_stopped(self):
        calls = []
        def matching(*args, env=None):
            calls.append(args)
            if len(calls) == 2:
                raise RuntimeError('claim recovered')  # a failed beat must not stop the loop
            return ''
        with patch.object(d, 'matching', side_effect=matching):
            beat = d.Heartbeat('tu/f', 'daemon', 'tok', interval=0.02)
            time.sleep(0.2)
            beat.stop()
            stopped = len(calls)
            time.sleep(0.1)
        self.assertGreaterEqual(stopped, 3)
        self.assertEqual(len(calls), stopped)  # no beats after stop
        self.assertEqual(calls[0], ('heartbeat', 'tu/f', '--owner', 'daemon', '--token', 'tok'))
        self.assertEqual(beat.beats, stopped - 1)

    def test_run_one_beats_only_during_attempts(self):
        events = []
        class Beat:
            def __init__(self, *args, **kw):
                events.append(('start',) + args[:3])
            def stop(self):
                events.append(('stop',))
        def matching(*args, env=None):
            events.append(args[0])
            return '{"target": "tu/f", "token": "t"}' if args[0] == 'claim' else ''
        a = type('A', (), dict(row_owner=None, owner='daemon', target=None, backend='stub', attempts=1,
                               commit=False, batch=5, tier0=True, perm_time=0))()
        with patch.object(d, 'Heartbeat', Beat), patch.object(d, 'matching', side_effect=matching), \
                patch.object(d, 'tier0', return_value=(4, Path('try/am/f.c'), [])), patch.object(d, 'log_tier0'), \
                patch.object(d, 'attempt_loop', return_value=(3, Path('x.c'), {'tokens_in': 1, 'tokens_out': 1, 'cost_usd': 0.1})):
            d.run_one(a, log=None)
        self.assertEqual(events[:2], ['claim', ('start', 'tu/f', 'daemon', 't')])
        self.assertLess(events.index(('stop',)), events.index('run'))
        self.assertIn('phase', events)
        events.clear()
        with patch.object(d, 'Heartbeat', Beat), patch.object(d, 'matching', side_effect=matching), \
                patch.object(d, 'tier0', side_effect=RuntimeError('cpu failed')):
            with self.assertRaises(RuntimeError):
                d.run_one(a, log=None)
        self.assertEqual(events[-2:], [('stop',), 'phase'])  # stopped and cleared on error

    def test_cpu_only_summary_is_labelled_tier0(self):
        # --attempts 0: no model is asked, so the summary must not claim the default backend tier.
        calls = []
        def matching(*args, env=None):
            calls.append(args)
            return '{"target": "tu/f", "token": "t"}' if args[0] == 'claim' else ''
        for tier0, expected in ((True, ('tier0', 'cpu')), (False, ('none', 'none'))):
            calls.clear()
            a = type('A', (), dict(row_owner=None, owner='daemon', target=None, backend='stub', attempts=0,
                                   commit=False, batch=5, tier0=tier0, perm_time=0))()
            with patch.object(d, 'matching', side_effect=matching), \
                    patch.object(d, 'tier0', return_value=(4, Path('try/am/f.c'), [])), \
                    patch.object(d, 'log_tier0'), patch.object(d, 'default_draft', return_value=Path('try/am/f.c')), \
                    patch.object(d, 'attempt_loop', return_value=(4, Path('try/am/f.c'), {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0})):
                out = d.run_one(a, log=None)
            run = next(c for c in calls if c[0] == 'run')
            self.assertEqual((out['tier'], run[run.index('--tier') + 1], run[run.index('--model') + 1]),
                             (expected[0],) + expected)

    def test_tier0_match_skips_model(self):
        out, loop, logged, run = self.run_one(0)
        loop.assert_not_called()
        self.assertEqual((out['status'], out['tier'], out['cost_usd']), ('submitted MATCH', 'tier0', 0.0))
        self.assertEqual(logged[0][-1], 'match')
        self.assertEqual(run[run.index('--tier') + 1], 'tier0')

    def test_tier0_miss_reaches_model(self):
        out, loop, logged, run = self.run_one(7)
        loop.assert_called_once()
        self.assertEqual((logged[0][-1], out['tier'], out['score']), ('fail', 'stub', 3))

    def run_twin(self, twin, t0_score=7, loop_score=3, enabled=True):
        calls, twin_calls = [], []
        def matching(*args, env=None):
            calls.append(args)
            return '{"target": "tu/f", "token": "t"}' if args[0] == 'claim' else ''
        def repair(target, draft):
            twin_calls.append(draft)
            return twin.pop(0)
        a = type('A', (), dict(row_owner=None, owner='daemon', target=None, backend='stub', attempts=1,
                               commit=False, batch=5, tier0=True, perm_time=0, twin_repair=enabled))()
        with patch.object(d, 'matching', side_effect=matching), \
                patch.object(d, 'tier0', return_value=(t0_score, Path('try/am/f.c'), [])), \
                patch.object(d, 'log_tier0'), patch.object(d, 'log_twin_repair'), \
                patch.object(d, 'twin_repair', side_effect=repair), \
                patch.object(d, 'attempt_loop', return_value=(loop_score, Path('x.c'), {'tokens_in': 9, 'tokens_out': 1, 'cost_usd': 0.1})) as loop:
            out = d.run_one(a, log=None)
        return out, loop, twin_calls

    def test_twin_repair_match_skips_model(self):
        out, loop, tw = self.run_twin([(0, Path('try/r101/daemon/tu__f.c'), {})])
        loop.assert_not_called()
        self.assertEqual((out['status'], out['tier'], out['cost_usd']), ('submitted MATCH', 'tier0', 0.0))
        self.assertEqual(tw, [Path('try/am/f.c')])

    def test_twin_repair_repairs_retained_model_draft(self):
        out, loop, tw = self.run_twin([(None, None, {}), (0, Path('try/r101/daemon/tu__f.c'), {})])
        loop.assert_called_once()
        self.assertEqual(tw, [Path('try/am/f.c'), Path('x.c')])
        self.assertEqual((out['status'], out['tier']), ('submitted MATCH', 'tier0'))

    def test_twin_repair_worse_result_keeps_draft_and_default_off(self):
        out, loop, tw = self.run_twin([(9, Path('t.c'), {}), (5, Path('t.c'), {})])
        self.assertEqual((out['score'], len(tw)), (3, 2))
        out, loop, tw = self.run_twin([], enabled=False)
        self.assertEqual((tw, out['score']), ([], 3))

    def test_twin_repair_skips_library(self):
        import match_twin_repair as tr
        with patch.object(tr, 'is_game', return_value=False), patch.object(tr, 'repair') as rep:
            self.assertEqual(d.twin_repair('lib/f'), (None, None, {'skipped': 'library'}))
        rep.assert_not_called()

    def test_twin_repair_writes_draft(self):
        import match_twin_repair as tr
        with tempfile.TemporaryDirectory() as tmp, patch.object(tr, 'is_game', return_value=True), \
                patch.object(tr, 'repair', return_value={'score': 0, 'code': 'int f(){}', 'name': 'transplant', 'twin': 'tu/g', 'tried': 1}):
            score, path, info = d.twin_repair('tu/f', out=tmp)
            self.assertEqual((score, path.read_text(), info['twin']), (0, 'int f(){}', 'tu/g'))

    def test_paddub_only_diff_skips_permuter(self):
        with patch.object(d, 'default_draft', return_value=Path('f.c')), \
                patch('match_bundle.diff', return_value=('f: 1 diff lines', ['-paddub v0,a0,zero'], None)), \
                patch.object(d, 'similarity', return_value=0.99), patch.object(d, 'cpu') as cpu:
            score, _, notes = d.tier0('tu/f')
        cpu.assert_not_called()
        self.assertEqual(score, 1)
        self.assertIn('permute skipped: target-only paddub', notes)

    def permute_order(self, model_score, t1_score=0, seed=None, model_draft="x.c", repair_reasons=None, **kw):
        # R62: record the order of tier0 permuter budgets and model calls.
        events, commands = [], []
        def matching(*args, env=None):
            commands.append(args)
            return json.dumps(dict(target='tu/f', token='t', seed=seed)) if args[0] == 'claim' else ''
        def tier0(target, perm_time=300, scratch=None):
            events.append(('tier0', perm_time))
            return (7 if len(events) == 1 else t1_score), Path('try/am/f.c'), []
        def loop(*args, **kwargs):
            events.append('model')
            if seed:
                self.assertEqual(str(kwargs['draft']), seed['draft'])
            return model_score, Path(model_draft), {'tokens_in': 9, 'tokens_out': 1, 'cost_usd': 0.1}
        def repair(target, draft, score, **kwargs):
            events.append(('repair', str(draft), score))
            return t1_score, Path('repaired.c'), dict(before=score, after=t1_score, improved=t1_score < score, reasons=repair_reasons or [])
        values = dict(row_owner=None, owner='daemon', target=None, backend='stub', attempts=1,
                      commit=False, batch=5, tier0=True, perm_time=300)
        values.update(kw)
        with patch.object(d, 'matching', side_effect=matching), patch.object(d, 'tier0', side_effect=tier0), \
                patch.object(d, 'log_tier0'), patch.object(d, 'attempt_loop', side_effect=loop), \
                patch.object(d, 'repair_best', side_effect=repair), patch.object(d, 'log_repair'), patch.object(d, 'park_target'):
            out = d.run_one(type('A', (), values)(), log=None)
        out['_commands'] = commands
        return events, out

    def test_retained_queue_seed_reaches_deferred_repair(self):
        with tempfile.TemporaryDirectory() as tmp:
            draft = Path(tmp) / 'retained.c'
            draft.write_text('void f(void) {}')
            events, out = self.permute_order(model_score=2, t1_score=1, seed=dict(score=2, draft=str(draft)), model_draft=str(draft))
        self.assertEqual(events[-1], ('repair', str(draft), 2))
        self.assertEqual(out['score'], 1)

    def test_nonzero_repair_is_submitted(self):
        _, out = self.permute_order(model_score=3, t1_score=2)
        self.assertEqual((out['score'], out['draft'], out['status']), (2, 'repaired.c', 'submitted (not MATCH)'))
        submission = next(c for c in out['_commands'] if c[0] == 'run')
        self.assertEqual(submission[submission.index('--draft')+1], 'repaired.c')
        self.assertFalse(any(c[0] == 'integrate' for c in out['_commands']))

    def test_improved_abi_review_is_submitted_before_parking(self):
        _, out = self.permute_order(model_score=3, t1_score=2, repair_reasons=['abi-unverified helper'])
        self.assertEqual(out['status'], 'parked')
        self.assertEqual(out['score'], 2)
        commands = [c[0] for c in out['_commands']]
        self.assertIn('run', commands)
        self.assertNotIn('recover', commands)
        self.assertNotIn('integrate', commands)

    def test_permuter_waits_for_failed_model(self):
        events, out = self.permute_order(model_score=3)
        self.assertEqual(events, [('tier0', 0), 'model', ('repair', 'x.c', 3)])
        self.assertEqual((out['score'], out['tier'], out['tokens_in']), (0, 'tier0', 9))

    def test_model_match_skips_permuter(self):
        events, out = self.permute_order(model_score=0)
        self.assertEqual(events, [('tier0', 0), 'model'])
        self.assertEqual(out['tier'], 'stub')

    def test_permute_first_and_cpu_only_keep_old_order(self):
        events, _ = self.permute_order(model_score=3, permute_first=True)
        self.assertEqual(events, [('tier0', 300), 'model'])
        events, _ = self.permute_order(model_score=3, attempts=0)  # loop runs with no calls
        self.assertEqual([e for e in events if e != 'model'], [('tier0', 300)])

    def test_failed_deferred_permuter_keeps_model_result(self):
        events, out = self.permute_order(model_score=3, t1_score=5)
        self.assertEqual(events[-1], ('repair', 'x.c', 3))
        self.assertEqual((out['score'], out['tier'], str(out['draft'])), (3, 'stub', 'x.c'))

    def test_similarity(self):
        with patch('match_bundle.compact_asm', return_value='glabel f\n' + '  nop\n' * 100):
            self.assertAlmostEqual(d.similarity('tu/f', 10), 0.95)
            self.assertIsNone(d.similarity('tu/f', None))


class CheapTierTest(unittest.TestCase):
    def test_eligibility_boundaries_and_parked(self):
        with patch('match_bundle.diff', return_value=('', ['-nop', '+addu v0,a0,a1'], None)):
            for score in (1, 8):
                self.assertTrue(d.cheap_eligible('tu/f', score, Path('f.c')))
            for score in (None, 0, 9, 13, 17):
                self.assertFalse(d.cheap_eligible('tu/f', score, Path('f.c')))
            self.assertFalse(d.cheap_eligible('tu/f', 1, None))
        with patch('match_bundle.diff', return_value=('', ['-paddub v0,a0,zero'], None)):
            self.assertFalse(d.cheap_eligible('tu/f', 1, Path('f.c')))

    def test_three_calls_retry_best_and_log_each_call(self):
        draft = Path('seed.c')
        # Equal/worse candidates retain the seed; fourth response must never be consumed.
        replies = [('```c\nvoid f(void) {}\n```', {'cost_usd': .01, 'tokens_in': 2, 'tokens_out': 3})] * 4
        with tempfile.TemporaryDirectory() as scratch, \
                patch.object(d, 'cheap_eligible', return_value=True), \
                patch.object(d, 'claude_backend') as factory, \
                patch.object(d, 'bundle', side_effect=lambda *a, **kw: ('prompt', 2) if kw else 'prompt'), \
                patch.object(d, 'retry_note', return_value='retry'), \
                patch.object(d, 'with_includes', side_effect=lambda c, tu: c), \
                patch.object(d.scratch_runs, 'child', side_effect=lambda *args: d.scratch_runs.create('test', parent=scratch)), \
                patch.object(m, 'log_attempt') as logged:
            factory.return_value.side_effect = replies
            score, best, usage, tier = d.model_tier('tu/f', 2, draft, 'owner', 99)
        self.assertEqual((score, best, tier), (2, draft, 'cheap'))
        self.assertEqual(factory.return_value.call_count, 3)
        factory.assert_called_once_with('haiku', max_usd=.10)
        self.assertAlmostEqual(usage['cost_usd'], .03)
        self.assertEqual(logged.call_count, 3)
        self.assertTrue(all(c.kwargs['outcome'] == 'model-fail' for c in logged.call_args_list))

    def test_early_match_stops_and_records_success(self):
        with tempfile.TemporaryDirectory() as scratch, \
                patch.object(d, 'cheap_eligible', return_value=True), \
                patch.object(d, 'claude_backend') as factory, \
                patch.object(d, 'bundle', side_effect=[('prompt', 2), ('prompt', 0)]), \
                patch.object(d, 'with_includes', side_effect=lambda c, tu: c), \
                patch.object(d.scratch_runs, 'child', side_effect=lambda *args: d.scratch_runs.create('test', parent=scratch)), \
                patch.object(m, 'log_attempt') as logged:
            factory.return_value.return_value = ('```c\nvoid f(void) {}\n```', {'cost_usd': .01})
            score, best, _, _ = d.model_tier('tu/f', 2, Path('seed.c'), 'owner', 3)
            self.assertTrue(best.is_file())
        self.assertEqual(score, 0)
        factory.return_value.assert_called_once()
        self.assertEqual(logged.call_args.kwargs['outcome'], 'model-match')

    def test_ineligible_never_constructs_backend(self):
        with patch.object(d, 'cheap_eligible', return_value=False), patch.object(d, 'claude_backend') as factory:
            result = d.model_tier('tu/f', 17, Path('seed.c'), 'owner', 3)
        factory.assert_not_called()
        self.assertEqual(result[3], 'cheap-skipped')
        self.assertEqual(result[2]['cost_usd'], 0)

    def test_run_routes_cheap_and_submits_with_tier_metadata(self):
        a = type('A', (), dict(row_owner=None, owner='owner', target='tu/f', backend='claude-opus',
                              attempts=99, commit=False, batch=5, tier0=True, cheap_tier=True))()
        def matching(*args, **kw):
            return '{"target":"tu/f", "token":"token"}' if args[0] == 'claim' else ''
        with patch.object(d, 'matching', side_effect=matching) as queue, \
                patch.object(d, 'tier0', return_value=(2, Path('seed.c'), [])), \
                patch.object(d, 'log_tier0'), \
                patch.object(d, 'model_tier', return_value=(0, Path('best.c'),
                    {'cost_usd': .02, 'tokens_in': 1, 'tokens_out': 2}, 'cheap')) as cheap, \
                patch.object(d, 'attempt_loop') as strong:
            out = d.run_one(a, None)
        strong.assert_not_called()
        cheap.assert_called_once_with('tu/f', 2, Path('seed.c'), 'owner', 99, None)
        self.assertEqual((out['tier'], out['status']), ('cheap', 'submitted MATCH'))
        args = queue.call_args.args
        self.assertEqual(args[args.index('--tier') + 1], 'cheap')

    def test_oversized_prompt_releases_claim_and_skips(self):
        a = type('A', (), dict(row_owner=None, owner='owner', target='tu/f', backend='codex-luna-low',
                              attempts=3, commit=False, batch=5, tier0=True, cheap_tier=False,
                              perm_time=0))()
        def matching(*args, **kw):
            return '{"target":"tu/f", "token":"token"}' if args[0] == 'claim' else ''
        with patch.object(d, 'matching', side_effect=matching) as queue, \
                patch.object(d, 'tier0', return_value=(None, None, [])), \
                patch.object(d, 'log_tier0'), \
                patch.object(d, 'attempt_loop', side_effect=d.BundleTooLarge('prompt exceeds budget')):
            out = d.run_one(a, None)
        self.assertEqual((out['status'], out['reason']), ('skipped', 'prompt exceeds budget'))
        self.assertEqual([call.args[0] for call in queue.call_args_list if call.args[0] != 'phase'],
                         ['claim', 'recover'])

    def test_uncompilable_cheap_skip_recovers_without_submission(self):
        a = type('A', (), dict(row_owner=None, owner='owner', target='tu/f', backend='stub',
                              attempts=3, commit=False, batch=5, tier0=True, cheap_tier=True,
                              perm_time=0))()
        def matching(*args, **kw):
            return '{"target":"tu/f", "token":"token"}' if args[0] == 'claim' else ''
        with patch.object(d, 'matching', side_effect=matching) as queue, \
                patch.object(d, 'tier0', return_value=(None, Path('broken.c'), [])), \
                patch.object(d, 'log_tier0'):
            out = d.run_one(a, None)
        self.assertEqual((out['tier'], out['status'], out['reason']),
                         ('cheap-skipped', 'draft does not compile', 'draft does not compile'))
        self.assertEqual([call.args[0] for call in queue.call_args_list if call.args[0] != 'phase'],
                         ['claim', 'recover'])

    def test_skip_reasons_named_per_target(self):
        # R53: over-limit and no-draft cheap skips, and an already-submitted claim, each say why.
        self.assertEqual(d.cheap_skip_reason('tu/f', 12, Path('d.c')), 'diff 12 > limit 8')
        self.assertEqual(d.cheap_skip_reason('tu/f', None, None), 'no draft')
        a = type('A', (), dict(row_owner=None, owner='owner', target='tu/f', backend='claude-opus',
                              attempts=3, commit=False, batch=5, tier0=True, cheap_tier=True))()
        claim = lambda *args, **kw: '{"target":"tu/f", "token":"t"}' if args[0] == 'claim' else ''
        with patch.object(d, 'matching', side_effect=claim), \
                patch.object(d, 'tier0', return_value=(12, Path('seed.c'), [])), patch.object(d, 'log_tier0'):
            out = d.run_one(a, None)
        self.assertEqual((out['tier'], out['reason']), ('cheap-skipped', 'diff 12 > limit 8'))
        err = RuntimeError('matching.py claim: STOP: target not available: tu/f: already submitted '
                           '(diff=3); use --retry-submitted')
        a.accounting = d.RunAccounting()
        with patch.object(d, 'matching', side_effect=err), patch.object(d, 'record_result') as rec:
            with self.assertRaises(RuntimeError):
                d.run_one(a, None)
        reason = 'tu/f: already submitted (diff=3); use --retry-submitted'
        self.assertEqual(rec.call_args.args[0]['reason'], reason)
        self.assertIn('skip reasons={"tu/f": "' + reason, a.accounting.handoff(a))
        with patch.object(d, 'run_one', side_effect=err), patch('builtins.print') as shown:
            a.until = a.max_usd = a.usage_cmd = None; a.workers = 1; a.backends = None
            d.execute_run(a, ['tu/f'])
        self.assertEqual(json.loads(shown.call_args_list[0].args[0])['reason'], reason)

    def test_retry_submitted_uses_better_seed(self):
        # R52: the claim's seed (best earlier draft) beats a worse fresh tier-0 result.
        calls = []
        def matching(*args, **kw):
            calls.append(args)
            return json.dumps({'target': 'tu/f', 'token': 't', 'seed': {'draft': __file__, 'score': 2}}) \
                if args[0] == 'claim' else ''
        a = type('A', (), dict(row_owner=None, owner='o', target='tu/f', backend='stub', attempts=0,
                              commit=False, batch=5, tier0=True, perm_time=0, retry_submitted=True))()
        with patch.object(d, 'matching', side_effect=matching), patch.object(d, 'log_tier0'), \
                patch.object(d, 'tier0', return_value=(9, Path('fresh.c'), [])), \
                patch.object(d, 'attempt_loop', side_effect=lambda t, b, n, draft=None, log=None: (2, draft, {'tokens_in': 0, 'tokens_out': 0, 'cost_usd': 0.0})):
            out = d.run_one(a, None)
        self.assertIn('--retry-submitted', calls[0])
        self.assertEqual((out['score'], out['draft']), (2, __file__))

    def test_backend_budget_argument(self):
        with patch.object(d.subprocess, 'run') as run:
            run.return_value.stdout = '{"result":"", "total_cost_usd":0.01}'
            run.return_value.returncode = 0
            d.claude_backend('haiku', max_usd=.10)('prompt', 'system')
        args = run.call_args.args[0]
        self.assertEqual(args[args.index('--max-budget-usd') + 1], '0.1')

    def test_report_counts_calls_not_submission_summaries(self):
        rows = [dict(tier='cheap', target='a/f', diff_after=v, cost_usd=.01, outcome=o)
                for v, o in ((3, 'model-fail'), (0, 'model-match'), ('MATCH', 'submitted'))]
        rows += [dict(tier='tier0', target='a/f', diff_after=3, cost_usd=0),
                 dict(tier='codex', target='b/g', diff_after='MATCH', cost_usd=None)]
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'attempts.jsonl'
            self.assertEqual(d.tier_report(path), {})
            path.write_text('\n'.join(json.dumps(r) for r in rows))
            report = d.tier_report(path)
            self.assertEqual(report['cheap']['attempts'], 2)
            self.assertEqual(report['cheap']['match_rate'], .5)
            self.assertEqual(report['cheap']['target_match_rate'], 1)
            self.assertEqual(report['cheap']['cost_usd'], .02)
            # R29: an outcome-less legacy row is incomplete, visible but not an attempt.
            self.assertEqual((report['codex']['attempts'], report['codex']['incomplete']), (0, 1))
            self.assertEqual(report['_coverage']['incomplete'], 2)
            path.write_text('bad json')
            with self.assertRaisesRegex(ValueError, ':1:'):
                d.tier_report(path)


class StrongTierTest(unittest.TestCase):
    def test_small_diff_escalates_with_best_cheap_draft_and_totals_usage(self):
        cheap = (3, Path('cheap.c'), {'cost_usd': .03, 'tokens_in': 3, 'tokens_out': 6}, 'cheap')
        strong = (0, Path('strong.c'), {'cost_usd': .1, 'tokens_in': 4, 'tokens_out': 8}, 'strong')
        with patch.object(d, 'cheap_eligible', return_value=True), \
                patch.object(d, 'model_tier', side_effect=[cheap, strong]) as tier:
            score, draft, usage, name, reason = d.strong_route('tu/f', 8, Path('seed.c'), 'me', 3)
        self.assertEqual((score, draft, name, reason), (0, Path('strong.c'), 'strong', None))
        self.assertAlmostEqual(usage['cost_usd'], .13)
        self.assertEqual(usage['tokens_in'], 7)
        second = tier.call_args_list[1]
        self.assertEqual(second.args[1:3], (3, Path('cheap.c')))
        self.assertEqual(second.kwargs['tier'], 'strong')

    def test_cheap_match_and_large_diff_never_escalate(self):
        for score, reason in ((0, None), (5, 'strong-diff-threshold')):
            with patch.object(d, 'cheap_eligible', return_value=True), \
                    patch.object(d, 'model_tier', return_value=(score, Path('cheap.c'),
                        {'cost_usd': .01}, 'cheap')) as tier:
                result = d.strong_route('tu/f', 8, Path('seed.c'), 'me', 3)
            tier.assert_called_once()
            self.assertEqual(result[-1], reason)

    def test_ineligible_is_parked_without_calls(self):
        with patch.object(d, 'cheap_eligible', return_value=False), patch.object(d, 'model_tier') as tier:
            self.assertEqual(d.strong_route('tu/f', None, None, 'me', 3)[-1], 'no-draft')
            self.assertEqual(d.strong_route('tu/f', 13, Path('seed.c'), 'me', 3)[-1], 'cheap-ineligible')
        tier.assert_not_called()

    def test_four_no_progress_calls_shared_across_tiers(self):
        with tempfile.TemporaryDirectory() as scratch, \
                patch.object(d, 'cheap_eligible', return_value=True), \
                patch.object(d, 'claude_backend') as factory, \
                patch.object(d, 'bundle', side_effect=lambda *a, **kw: ('prompt', 2) if kw else 'prompt'), \
                patch.object(d, 'retry_note', return_value='retry'), \
                patch.object(d, 'with_includes', side_effect=lambda c, tu: c), \
                patch.object(m, 'log_attempt') as logged:
            # Separate scratch directories for cheap and strong loops.
            with patch.object(d.scratch_runs, 'child', side_effect=lambda *args: d.scratch_runs.create('test', parent=scratch)):
                factory.return_value.return_value = ('```c\nvoid f(void) {}\n```', {'cost_usd': .01})
                result = d.strong_route('tu/f', 2, Path('seed.c'), 'me', 3)
        self.assertEqual(result[-1], 'no-progress')
        self.assertEqual(factory.return_value.call_count, 4)
        self.assertEqual([c.kwargs['tier'] for c in logged.call_args_list], ['cheap'] * 3 + ['strong'])

    def test_progress_resets_streak_and_rejections_count(self):
        progress = {'streak': 2, 'limit': 4}
        with tempfile.TemporaryDirectory() as scratch, \
                patch.object(d, 'bundle', side_effect=[('p', 4), ('p', 2)]), \
                patch.object(d, 'with_includes', side_effect=lambda c, tu: c):
            backend = lambda *a: ('```c\nvoid f(void) {}\n```', {})
            d.attempt_loop('tu/f', backend, 1, scratch, 'seed.c', progress=progress)
        self.assertEqual(progress['streak'], 0)
        progress['streak'] = 3
        with tempfile.TemporaryDirectory() as scratch, \
                patch.object(d, 'bundle', side_effect=lambda *a, **kw: ('p', 2) if kw else 'p'):
            calls = []
            def reject(*args):
                calls.append(args)
                return 'no C block', {}
            d.attempt_loop('tu/f', reject, 10, scratch, 'seed.c', progress=progress)
        self.assertEqual(len(calls), 1)
        self.assertEqual(progress['streak'], 4)

    def test_parked_list_latest_state_and_match_clears(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'attempts.jsonl'
            self.assertEqual(d.parked_targets(path), {})
            rows = [dict(target='a/f', outcome='parked', limitations='no-progress'),
                    dict(target='b/g', outcome='parked', limitations='cheap-ineligible'),
                    dict(target='a/f', outcome='submitted', diff_after='MATCH')]
            path.write_text('\n'.join(map(json.dumps, rows)))
            self.assertEqual(list(d.parked_targets(path)), ['b/g'])
            self.assertEqual(d.parked_targets(path)['b/g']['limitations'], 'cheap-ineligible')
            self.assertEqual(d.tier_report(path).get('parking'), None)

    def test_run_honors_park_without_model_and_releases_claim(self):
        a = type('A', (), dict(row_owner=None, owner='me', target='tu/f', backend='stub',
                              attempts=3, tier0=True, cheap_tier=True, strong_tier=True))()
        with patch.object(d, 'matching', return_value='{"target":"tu/f", "token":"t"}') as queue, \
                patch.object(d, 'tier0', return_value=(2, Path('seed.c'), [])), \
                patch.object(d, 'log_tier0'), patch.object(d, 'park_target') as park, \
                patch.object(d, 'parked_targets', return_value={'tu/f': {'limitations':'no-progress'}}), \
                patch.object(d, 'strong_route') as route:
            result = d.run_one(a, None)
        route.assert_not_called()
        self.assertEqual((result['status'], result['reason'], result['cost_usd']), ('parked', 'no-progress', 0))
        self.assertEqual(queue.call_args.args[0], 'recover')
        park.assert_called_once()


class LessonsTest(unittest.TestCase):
    def test_curated_lessons_fit_budget_and_are_in_stable_prefix(self):
        lessons = d.prompt_lessons(d.LESSONS.read_text())
        self.assertLessEqual(len(lessons.encode('utf-8')), d.LESSONS_MAX_BYTES)
        self.assertTrue(d.system_prompt().endswith(lessons))
        self.assertEqual(d.system_prompt(), d.system_prompt())
        for commit in ('4a76c1c', '97a6807', 'd5d5691', '910beb6', 'fd898fb', 'fb94d71'):
            self.assertIn(commit, lessons)

    def test_reference_lessons_after_marker_stay_out(self):
        """R236: lessons.md grew past the budget with reference lessons; only the head is sent."""
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'lessons.md'
            path.write_text('# L\n- short\n' + d.LESSONS_END + ' -->\n\n## Reference\n' + 'x' * 5000)
            with patch.object(d, 'LESSONS', path):
                self.assertEqual(d.system_prompt(), d.SYSTEM + '\n\n# L\n- short')

    def test_missing_empty_and_oversized_lessons(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'lessons.md'
            with patch.object(d, 'LESSONS', path):
                self.assertEqual(d.system_prompt(), d.SYSTEM)
                path.write_text('  ')
                self.assertEqual(d.system_prompt(), d.SYSTEM)
                path.write_text('a' * (d.LESSONS_MAX_BYTES + 1))
                with self.assertRaisesRegex(ValueError, 'curate before dispatch'):
                    d.system_prompt()
                # Budget counts UTF-8 bytes, not characters.
                path.write_text('é' * 501)
                with self.assertRaises(ValueError):
                    d.system_prompt()


class OpenAIBudgetTest(unittest.TestCase):
    def backend(self, calls, cost=.06):
        def call(prompt, system):
            calls.append(prompt)
            return 'invalid', dict(tokens_in=1, tokens_out=1, cost_usd=cost)
        call.reports_cost_usd = True
        return call

    def test_per_call_threshold_in_attempt_loop(self):
        calls, rows = [], []
        budget = d.OpenAIBudget(.10)
        with tempfile.TemporaryDirectory() as scratch, \
                patch.dict(d.BACKENDS, codex=self.backend(calls)), \
                patch.object(d, 'bundle', return_value=('prompt', 5)), \
                patch.object(d, 'system_prompt', return_value='system'):
            score, best, usage = d.attempt_loop('tu/f', budget.wrap('codex'), 5,
                                               scratch=scratch, log=rows.append)
        self.assertEqual(len(calls), 2)
        self.assertAlmostEqual(usage['cost_usd'], .12)
        self.assertEqual((score, best), (5, None))
        self.assertEqual(rows[-1], {'stopped': 'max-openai-usd'})

    def test_unknown_zero_and_invalid_reported_costs(self):
        calls = []
        with patch.dict(d.BACKENDS, codex=self.backend(calls)):
            with self.assertRaises(d.OpenAICapBlocked):
                d.OpenAIBudget(0).wrap('codex')('', '')
        self.assertEqual(calls, [])
        # Current plan-auth Codex cannot report dollars: block even the first call.
        with patch.dict(d.BACKENDS, codex=lambda *args: self.fail('unexpected dispatch')):
            with self.assertRaisesRegex(d.OpenAICapBlocked, 'unknown'):
                d.OpenAIBudget(1).wrap('codex')('', '')
        for cost in (None, -1, float('nan'), float('inf'), '0', True):
            with self.subTest(cost=cost), patch.dict(d.BACKENDS, codex=self.backend([], cost)):
                budget = d.OpenAIBudget(1)
                call = budget.wrap('codex')
                call('', '')
                self.assertIsNone(budget.spent)
                with self.assertRaisesRegex(d.OpenAICapBlocked, 'unknown'):
                    call('', '')

    def test_shared_pool_budget_and_vendor_separation(self):
        from concurrent.futures import ThreadPoolExecutor
        calls = []
        budget = d.OpenAIBudget(.10)
        with patch.dict(d.BACKENDS, codex=self.backend(calls),
                        **{'claude-haiku': self.backend([])}):
            def worker(i):
                try:
                    budget.wrap('codex')(str(i), '')
                    return True
                except d.OpenAICapBlocked:
                    return False
            with ThreadPoolExecutor(max_workers=4) as pool:
                results = list(pool.map(worker, range(4)))
            self.assertEqual(sum(results), 2)
            self.assertEqual(len(calls), 2)
            before = budget.spent
            budget.wrap('claude-haiku')('', '')
            self.assertEqual(budget.spent, before)

    def test_transport_exception_blocks_further_dispatch(self):
        def fail(*args):
            raise RuntimeError('transport')
        fail.reports_cost_usd = True
        with patch.dict(d.BACKENDS, codex=fail):
            budget = d.OpenAIBudget(1)
            with self.assertRaisesRegex(RuntimeError, 'transport'):
                budget.wrap('codex')('', '')
            with self.assertRaises(d.OpenAICapBlocked):
                budget.wrap('codex')('', '')

    def test_run_cli_shares_cap_across_targets(self):
        import io
        calls = []
        output = io.StringIO()
        def matching(*args, **kw):
            return json.dumps(dict(target='tu/f', token='token')) if args[0] == 'claim' else ''
        with patch.object(sys, 'argv', ['daemon', 'run', '--backend', 'codex',
                                      '--count', '3', '--attempts', '5', '--no-tier0',
                                      '--max-openai-usd', '.10']), \
                patch.dict(d.BACKENDS, codex=self.backend(calls)), \
                patch.object(d, 'matching', side_effect=matching), \
                patch.object(d, 'default_draft', return_value=None), \
                patch.object(d, 'bundle', return_value=('prompt', 5)), \
                patch.object(d, 'system_prompt', return_value='system'), \
                patch('sys.stdout', output), patch('sys.stderr'):
            d.main()
        rows = [json.loads(line) for line in output.getvalue().splitlines()]
        self.assertIn('handoff', rows.pop())
        self.assertEqual(len(calls), 2)
        self.assertEqual(rows[-1]['done'], 3)
        self.assertTrue(all(r['openai_stop'] == 'max-openai-usd' for r in rows[:-1]))
        self.assertTrue(all(abs(r['openai_cost_usd'] - .12) < 1e-9 for r in rows[:-1]))

    def test_cli_rejects_invalid_caps_before_queue(self):
        for value in ('-1', 'nan', 'inf'):
            with patch.object(sys, 'argv', ['daemon', 'run', '--max-openai-usd=' + value]), \
                    patch.object(d, 'run_one') as run, patch('sys.stderr'):
                with self.assertRaises(SystemExit):
                    d.main()
                run.assert_not_called()


class BackendPoolTest(unittest.TestCase):
    def args(self, **kw):
        values = dict(backends='claude-haiku,codex', backend='stub', workers=2, until=None,
                      max_usd=None, batch=1, target='original', owner='me', commit=False)
        values.update(kw)
        return d.argparse.Namespace(**values)

    def test_policy_caps_and_cost_order(self):
        self.assertEqual(set(d.BACKENDS), set(d.BACKEND_POLICY))
        self.assertEqual(d.backend_wave(['codex', 'claude-haiku'], 2), ['claude-haiku', 'codex'])
        self.assertEqual(d.backend_wave(['claude-haiku', 'codex', 'claude-haiku'], 9),
                         ['claude-haiku', 'codex', 'claude-haiku'])
        self.assertEqual(d.backend_wave(['stub'], 2), ['stub', 'stub'])
        with patch.dict(d.BACKEND_POLICY, {'stub': {'concurrency': 0, 'cost_weight': 0}}):
            with self.assertRaises(ValueError):
                d.backend_wave(['stub'], 2)

    def test_vendors_overlap_but_integrate_only_after_wave_drains(self):
        a = self.args()
        lock, barrier = threading.Lock(), threading.Barrier(2)
        active, peak, calls, batches = {}, {}, [], []
        def worker(args, log):
            self.assertGreaterEqual(args.batch, 2)
            with lock:
                active[args.backend] = active.get(args.backend, 0) + 1
                peak[args.backend] = max(peak.get(args.backend, 0), active[args.backend])
                calls.append((args.target, args.backend))
            barrier.wait(timeout=3)  # would time out with sequential dispatch
            with lock:
                active[args.backend] -= 1
            return dict(target=args.target, tier=args.backend, status='submitted MATCH', cost_usd=.01)
        def flush(args, outs):
            self.assertFalse(any(active.values()))
            batches.append([o['target'] for o in outs])
            for out in outs:
                out['status'] = 'verified'
        with patch.object(d, 'run_one', side_effect=worker), patch.object(d, 'flush_batch', side_effect=flush), \
                patch('builtins.print'):
            d.run_parallel(a, ['a/f', 'b/g', 'c/h', 'd/i'])
        self.assertEqual(a.target, 'original')
        self.assertEqual(peak, {'claude-haiku': 1, 'codex': 1})
        self.assertEqual(batches, [['a/f', 'b/g'], ['c/h', 'd/i']])
        self.assertEqual(len({t for t, _ in calls}), 4)

    def test_limits_stop_before_new_wave_and_pending_flushes(self):
        def worker(args, log):
            return dict(target=args.target, status='submitted MATCH', cost_usd=.1)
        with patch.object(d, 'run_one', side_effect=worker) as run, \
                patch.object(d, 'flush_batch') as flush, patch('builtins.print') as emit:
            d.run_parallel(self.args(max_usd=.1, batch=5), ['a/f', 'b/g', 'c/h'])
        self.assertEqual(run.call_count, 2)
        flush.assert_called_once()
        self.assertIn('max-usd', emit.call_args.args[0])
        with patch.object(d, 'run_one') as run, patch('builtins.print'):
            d.run_parallel(self.args(max_usd=0), ['a/f'])
        run.assert_not_called()

    def test_worker_error_drains_and_flushes_successful_sibling(self):
        failed = threading.Event()
        def worker(args, log):
            if args.target == 'bad':
                failed.set()
                raise ValueError('broken worker')
            failed.wait(timeout=3)
            time.sleep(0.05)  # the error is collected first: no new dispatch after it
            return dict(target=args.target, status='submitted MATCH', cost_usd=0)
        batches = []
        with patch.object(d, 'run_one', side_effect=worker) as run, \
                patch.object(d, 'flush_batch', side_effect=lambda args, outs: batches.append([o['target'] for o in outs])), \
                patch('builtins.print'):
            with self.assertRaisesRegex(RuntimeError, 'after draining pool'):
                d.run_parallel(self.args(batch=5), ['good', 'bad', 'never'])
        self.assertEqual(batches, [['good']])
        self.assertEqual(run.call_count, 2)

    def test_free_slot_takes_next_target_without_wave_barrier(self):
        # R62: a slow codex target must not idle the other slot (s95: ~630 s lost).
        slow_done, order = threading.Event(), []
        def worker(args, log):
            order.append(args.target)
            if args.target == 'slow':
                self.assertTrue(slow_done.wait(timeout=3))
            elif len(order) == 4:  # three fast targets ran while 'slow' held its slot
                slow_done.set()
            return dict(target=args.target, status='no draft', cost_usd=0)
        with patch.object(d, 'run_one', side_effect=worker), patch('builtins.print'):
            d.run_parallel(self.args(), ['slow', 'a', 'b', 'c'])
        self.assertEqual(order, ['slow', 'a', 'b', 'c'])

    def test_flush_waits_for_in_flight_worker_and_keeps_dispatch_order(self):
        active, batches = set(), []
        def worker(args, log):
            active.add(args.target)
            time.sleep(0.15 if args.target == 'a/f' else 0.01)
            active.discard(args.target)
            return dict(target=args.target, status='submitted MATCH', cost_usd=0)
        def flush(args, outs):
            self.assertFalse(active)
            batches.append([o['target'] for o in outs])
        with patch.object(d, 'run_one', side_effect=worker), patch.object(d, 'flush_batch', side_effect=flush), \
                patch('builtins.print'):
            d.run_parallel(self.args(batch=1), ['a/f', 'b/g'])
        self.assertEqual(batches, [['a/f', 'b/g']])

    def test_single_target_and_empty_list(self):
        with patch.object(d, 'run_one', return_value={'status': 'no draft'}) as run, patch('builtins.print'):
            d.run_parallel(self.args(), ['a/f'])
            self.assertEqual(run.call_args.args[0].target, 'a/f')
            run.reset_mock()
            d.run_parallel(self.args(), [])
            run.assert_not_called()

    def test_claude_usage_gate_low_threshold(self):
        # R17: soft drops Claude from the pool; hard and failed reads stop before dispatch.
        seen = []
        def worker(args, log):
            seen.append(args.backend)
            return dict(target=args.target, status='no draft', cost_usd=0)
        gate = dict(usage_cmd='echo 12.5%', claude_soft_stop=10, claude_hard_stop=50)
        with patch.object(d, 'run_one', side_effect=worker), patch('builtins.print') as emit:
            d.run_parallel(self.args(**gate), ['a/f', 'b/g', 'c/h'])
        self.assertEqual(set(seen), {'codex'})
        self.assertIn('exhausted', emit.call_args.args[0])
        for cmd, why in (('echo 60', 'claude-5h-hard'), ('false', 'usage-check-failed')):
            with patch.object(d, 'run_one') as run, patch('builtins.print') as emit:
                d.run_parallel(self.args(**dict(gate, usage_cmd=cmd, backends='codex')), ['a/f'])
            run.assert_not_called()
            self.assertIn(why, emit.call_args.args[0])
        with patch.object(d, 'run_one') as run, patch('builtins.print') as emit:
            d.run_parallel(self.args(**dict(gate, backends='claude-haiku')), ['a/f'])
        run.assert_not_called()
        self.assertIn('claude-5h-soft', emit.call_args.args[0])
        serial = dict(gate, backends=None, workers=1, accounting=d.argparse.Namespace(reason=None))
        with patch.object(d, 'run_one') as run, patch('builtins.print') as emit:
            d.execute_run(self.args(**dict(serial, backend='claude-haiku')), ['a/f'])
        run.assert_not_called()
        self.assertIn('claude-5h-soft', emit.call_args.args[0])
        with patch.object(d, 'run_one', return_value=dict(status='no draft', cost_usd=0)) as run, patch('builtins.print'):
            d.execute_run(self.args(**dict(serial, backend='codex')), ['a/f'])
        run.assert_called_once()

    def test_cli_rejects_invalid_pool_before_claiming(self):
        cases = (['--workers', '0'], ['--batch', '0'], ['--backends', 'stub,bogus'],
                 ['--workers', '2', '--cheap-tier'],
                 ['--backend', 'codex-luna-low', '--cheap-tier'])
        for flags in cases:
            with patch.object(sys, 'argv', ['match_daemon.py', 'run', *flags]), \
                    patch.object(d, 'run_one') as run, patch('sys.stderr'):
                with self.assertRaises(SystemExit) as exc:
                    d.main()
                self.assertEqual(exc.exception.code, 2)
                run.assert_not_called()


class CrossVendorTest(unittest.TestCase):
    def route(self, scores, attempts=2, retry_reply='```c\nvoid f(void) {}\n```', cost=None, budget=None):
        with tempfile.TemporaryDirectory() as scratch:
            seed = Path(scratch) / 'seed.c'
            seed.write_text('seed')
            rows, calls, prompts = [], [], []
            values = iter(scores)
            def bundle(target, draft, with_score=False):
                prompts.append(Path(draft))
                return ('best diff and draft', next(values)) if with_score else 'best diff and draft'
            def backend(name, reply):
                def call(prompt, system):
                    calls.append(name)
                    return reply, dict(tokens_in=2, tokens_out=1, cost_usd=cost)
                call.reports_cost_usd = True
                return call
            with patch.object(d, 'bundle', side_effect=bundle), \
                    patch.object(d, 'retry_note', return_value='try again'), \
                    patch.object(d, 'system_prompt', return_value='system'), \
                    patch.object(d, 'with_includes', side_effect=lambda code, tu: code), \
                    patch.dict(d.BACKENDS, {'codex': backend('primary', '```c\nvoid f(void) {}\n```'),
                                            'claude-sonnet': backend('retry', retry_reply)}), \
                    patch.object(m, 'log_attempt', side_effect=lambda *a, **kw: rows.append(kw)):
                result = d.cross_vendor_attempts('tu/f', 'codex', 'claude-sonnet', attempts,
                                                seed, 'owner', budget=budget)
            # Read while temp scratch/seed is still available.
            return result, calls, rows, prompts, seed

    def test_cross_vendor_cap_keeps_claude_retry_and_best(self):
        budget = d.OpenAIBudget(.1)
        result, calls, rows, _, _ = self.route([8, 4, 4, 0], cost=.1, budget=budget)
        self.assertEqual(calls, ['primary', 'retry'])
        self.assertEqual(result[0], 0)
        self.assertEqual(len(rows), 2)  # blocked dispatch is not an attempt record
        self.assertAlmostEqual(budget.spent, .1)
        self.assertAlmostEqual(result[2]['cost_usd'], .2)

    def test_success_once_and_unknown_cost(self):
        result, calls, rows, prompts, seed = self.route([8, 4, 6, 4, 0])
        self.assertEqual(calls, ['primary', 'primary', 'retry'])
        self.assertEqual(result[0], 0)
        self.assertIsNone(result[2]['cost_usd'])
        self.assertEqual(rows[-1]['tier'], 'cross-retry')
        self.assertEqual(rows[-1]['outcome'], 'model-match')
        self.assertEqual(prompts[-2], prompts[1])  # retry seeded from primary best
        self.assertTrue(prompts[-1] != prompts[1])  # independent retry scratch

    def test_worse_and_rejected_retain_best(self):
        for scores, reply in [([8, 4, 6, 4, None], '```c\nvoid f(void) {}\n```'),
                               ([8, 4, 6, 4, 9], '```c\nvoid f(void) {}\n```'),
                               ([8, 4, 6, 4], 'invalid')]:
            with self.subTest(reply=reply):
                result, calls, rows, prompts, seed = self.route(scores, retry_reply=reply, cost=.1)
                self.assertEqual(result[0], 4)
                self.assertEqual(result[1], prompts[1])
                self.assertEqual(calls.count('retry'), 1)
                self.assertAlmostEqual(result[2]['cost_usd'], .3)
                self.assertEqual(rows[-1]['outcome'], 'model-fail')

    def test_early_match_and_zero_attempts(self):
        for scores, attempts, expected in [([0], 2, []), ([8, 0], 2, ['primary']), ([8], 0, [])]:
            result, calls, rows, prompts, seed = self.route(scores, attempts)
            self.assertEqual(calls, expected)

    def test_report_excludes_submission_summaries(self):
        with tempfile.TemporaryDirectory() as scratch:
            path = Path(scratch) / 'attempts.jsonl'
            rows = [dict(target='tu/f', tier='cross-retry', outcome=outcome,
                         diff_after=0, cost_usd=None) for outcome in ('model-match', 'submitted')]
            path.write_text(''.join(json.dumps(row) + '\n' for row in rows))
            stat = d.tier_report(path)['cross-retry']
            self.assertEqual((stat['attempts'], stat['matches'], stat['unknown_cost']), (1, 1, 1))

    def test_run_one_opt_in_and_cpu_match(self):
        for enabled, cpu_score in [(False, 5), (True, 0), (True, 5)]:
            a = type('A', (), dict(row_owner=None, owner='owner', target='tu/f', backend='codex',
                                  attempts=2, batch=2, commit=False, tier0=True, perm_time=0,
                                  cross_vendor_retry='claude-sonnet' if enabled else None))()
            usage = dict(tokens_in=2, tokens_out=1, cost_usd=None)
            def matching(*args, **kw):
                return '{"target":"tu/f","token":"t"}' if args[0] == 'claim' else ''
            with patch.object(d, 'matching', side_effect=matching) as submit, \
                    patch.object(d, 'tier0', return_value=(cpu_score, Path('seed.c'), [])), \
                    patch.object(d, 'log_tier0'), \
                    patch.object(d, 'attempt_loop', return_value=(5, Path('best.c'), usage)) as normal, \
                    patch.object(d, 'cross_vendor_attempts', return_value=(0, Path('retry.c'), usage,
                                                                          'cross-retry', 'claude-sonnet')) as retry:
                out = d.run_one(a, None)
            self.assertEqual(retry.call_count, int(enabled and cpu_score != 0))
            self.assertEqual(normal.call_count, int(not enabled and cpu_score != 0))
            if enabled and cpu_score != 0:
                self.assertEqual(out['status'], 'submitted MATCH')
                run = next(c.args for c in submit.call_args_list if c.args[0] == 'run')
                self.assertEqual(run[run.index('--model') + 1], 'claude-sonnet')
                self.assertNotIn('--cost-usd', run)
                self.assertFalse(any(c.args[0] == 'integrate' for c in submit.call_args_list))

    def test_invalid_routes_before_claim(self):
        for flags in [ ['--backend', 'stub', '--cross-vendor-retry', 'codex'],
                       ['--backend', 'claude-haiku', '--cross-vendor-retry', 'claude-sonnet'],
                       ['--backend', 'codex', '--cross-vendor-retry', 'claude-sonnet', '--workers', '2'],
                       ['--backend', 'codex', '--cross-vendor-retry', 'claude-sonnet', '--cheap-tier'] ]:
            with patch.object(sys, 'argv', ['daemon', 'run', *flags]), \
                    patch.object(d, 'matching') as matching, patch('sys.stderr'):
                with self.assertRaises(SystemExit):
                    d.main()
                matching.assert_not_called()


class HandoffTest(unittest.TestCase):
    def session(self, worker, *, pool=False, flags=None, flush=None, owner='owner', error=None):
        import io
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            history = root / 'HISTORY.md'
            history.write_text('existing\n')
            (root / 'CONTEXT.md').write_text(
                '| Docs | Operating manual | docs | owner | claimed |\n')
            output = io.StringIO()
            argv = ['daemon', 'run', '--count', '3', '--history', str(history),
                    '--docs-owner', owner, *(flags or [])]
            if pool:
                argv += ['--workers', '2']
            with patch.object(sys, 'argv', argv), patch.object(d, 'ROOT', root), \
                    patch.object(d, 'include_asm_count', side_effect=[6547, 6546]), \
                    patch.object(d, '_run_one', side_effect=worker), \
                    patch.object(d, 'flush_batch', side_effect=flush), \
                    patch('sys.stdout', output):
                if error:
                    with self.assertRaises(error):
                        d.main()
                else:
                    d.main()
            rows = [json.loads(line) for line in output.getvalue().splitlines()]
            return history.read_text(), rows[-1]

    def test_serial_and_pool_completion_use_calls_not_submission_totals(self):
        def worker(a, log):
            accounting = d.RUN_ACCOUNTING.get()
            accounting.call(dict(tokens_in=2, tokens_out=3, cost_usd=.25))
            accounting.call(dict(tokens_in=4, tokens_out=5, cost_usd=.25))
            return dict(status='submitted MATCH', target='tu/f', cost_usd=1)
        def flush(a, outs):
            for out in outs:
                out.update(status='integrated', commit='abc123')
        for pool in (False, True):
            with self.subTest(pool=pool):
                history, row = self.session(worker, pool=pool, flush=flush)
                self.assertTrue(row['history_written'])
                for text in ('3 targets, 6 model calls', '6547 -> 6546 game INCLUDE_ASM',
                             'tokens in/out 18/24', 'cost USD 1.5', 'abc123',
                             '"integrated": 3', 'stopped=exhausted', 'Released: none'):
                    self.assertIn(text, history)
                self.assertEqual(history.count('automatic daemon handoff'), 1)

    def test_stop_and_empty_run_are_zero_not_unknown(self):
        for pool in (False, True):
            for flags in (['--max-usd', '0'], ['--max-targets', '0'], ['--until', '12:00']):
                with self.subTest(pool=pool, flags=flags), \
                        patch.object(d, 'until_ts', return_value=1):
                    history, _ = self.session(lambda *x: self.fail('dispatched'), pool=pool, flags=flags)
                    self.assertIn('0 targets, 0 model calls', history)
                    self.assertIn('tokens in/out 0/0; cost USD 0.0', history)

    def test_errors_preserve_usage_and_pool_drains_siblings(self):
        def worker(a, log):
            d.RUN_ACCOUNTING.get().call(dict(tokens_in=2, cost_usd=None))
            if a.target == 'bad':
                raise ValueError('worker failed')
            return dict(status='submitted MATCH', target=a.target)
        def flush(a, outs):
            for out in outs:
                out.update(status='verified')
        def named_worker(a, log):
            a.target = 'bad' if a.backend == 'codex' else 'good'
            return worker(a, log)
        history, _ = self.session(named_worker, pool=True,
                                 flags=['--backends', 'stub,codex'], flush=flush, error=RuntimeError)
        self.assertIn('2 targets, 2 model calls', history)
        self.assertIn('tokens in/out 4/unknown; cost USD unknown', history)
        self.assertIn('"verified": 1', history)
        self.assertIn('stopped=error', history)
        history, _ = self.session(lambda *args: (_ for _ in ()).throw(KeyboardInterrupt()),
                                 error=KeyboardInterrupt)
        self.assertIn('"error": 1', history)

    def test_foreign_missing_and_released_docs_claims_emit_only(self):
        for owner in ('foreign', ''):
            history, row = self.session(lambda *args: dict(status='no draft'), owner=owner)
            self.assertEqual(history, 'existing\n')
            self.assertFalse(row['history_written'])
        def worker(a, log):
            (d.ROOT / 'CONTEXT.md').write_text('| Docs | Operating manual | docs | – | free |\n')
            return dict(status='no draft')
        history, row = self.session(worker)
        self.assertFalse(row['history_written'])
        self.assertEqual(history, 'existing\n')

    def test_history_append_failure_emits_and_preserves_original_error(self):
        import io
        for original in (False, True):
            with tempfile.TemporaryDirectory() as tmp:
                history = Path(tmp) / 'history'
                history.mkdir()
                a = d.argparse.Namespace(owner='test', docs_owner='owner', history=history)
                output = io.StringIO()
                with patch.object(d, 'include_asm_count', return_value=6547), \
                        patch.object(d, 'docs_owned', return_value=True), \
                        patch.object(d, 'execute_run', side_effect=ValueError('original') if original else None), \
                        patch('sys.stdout', output):
                    with self.assertRaises(ValueError if original else OSError):
                        d.run_session(a, [])
                row = json.loads(output.getvalue())
                self.assertFalse(row['history_written'])
                self.assertTrue(row['history_error'])
                self.assertIn('handoff', row)

    def test_serial_skip_and_integration_failure_handoff(self):
        history, _ = self.session(lambda *args: (_ for _ in ()).throw(RuntimeError('claimed')))
        self.assertIn('"skipped": 3', history)
        for pool in (False, True):
            with self.subTest(pool=pool):
                history, _ = self.session(lambda a, log: dict(status='submitted MATCH', target='tu/f'),
                    pool=pool, flush=lambda *args: (_ for _ in ()).throw(ValueError('gate')), error=ValueError)
                self.assertIn('stopped=error', history)
                self.assertIn('submitted MATCH', history)

    def test_attempt_usage_survives_scoring_failure_and_transport_unknown(self):
        for transport in (False, True):
            accounting = d.RunAccounting()
            token = d.RUN_ACCOUNTING.set(accounting)
            try:
                with tempfile.TemporaryDirectory() as tmp, \
                        patch.object(d, 'bundle', side_effect=[('prompt', 5), ValueError('score')]), \
                        patch.object(d, 'with_includes', side_effect=lambda c, tu: c):
                    def backend(*args):
                        if transport:
                            raise ValueError('transport')
                        return '```c\nvoid f(void) {}\n```', dict(tokens_in=7, tokens_out=2, cost_usd=.1)
                    with self.assertRaises(ValueError):
                        d.attempt_loop('tu/f', backend, draft='draft', scratch=tmp)
                self.assertEqual(accounting.calls, 1)
                self.assertEqual(accounting.usage['tokens_in'], None if transport else 7)
                self.assertEqual(accounting.usage['cost_usd'], None if transport else .1)
            finally:
                d.RUN_ACCOUNTING.reset(token)


class TelemetryConsistencyTest(unittest.TestCase):
    """R29: every producer's records give the same totals in CLI report and dashboard."""
    def test_all_producers_agree_between_report_and_dashboard(self):
        import match_dashboard
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            queue = root / 'try/matching'
            queue.mkdir(parents=True)
            q = m.Queue(queue)
            # Pre-R29 history: serial summary without call records, and an outcome-less row.
            legacy = [dict(target='old/f', tier='claude-haiku', outcome='submitted', diff_after='MATCH', cost_usd=.08),
                      dict(target='old/g', tier='codex', diff_after='MATCH', cost_usd=None)]
            import match_db
            for r in legacy:
                match_db.append_attempt(queue, r)

            def run(run_id, fn):
                token = m.RUN_ID.set(run_id)
                try:
                    fn()
                finally:
                    m.RUN_ID.reset(token)

            def calls(target, tier, model, results, cost=.01):
                record = d.call_recorder(target, 'daemon', tier, model)
                for i, score in enumerate(results):
                    record(dict(wall_s=1, best=5, score=score, tokens_in=None if cost is None else 3,
                                tokens_out=1, cost_usd=cost))
                record(dict(stopped='max-openai-usd'))  # cap stop: progress log only

            def summary(target, tier, result):
                m.log_attempt(q, kind='summary', target=target, owner='daemon', tier=tier,
                              diff_after=result, outcome='submitted', cost_usd=.02)
            with patch.object(m, 'default_queue', return_value=queue):
                run('r1', lambda: (d.log_tier0('a/f', 'daemon', 0, [], 1, 'match'), summary('a/f', 'tier0', 'MATCH')))
                run('r2', lambda: (d.log_tier0('b/f', 'daemon', 4, [], 1, 'fail'),
                                   calls('b/f', 'cheap', 'claude-haiku', [3, 0]), summary('b/f', 'cheap', 'MATCH')))
                run('r3', lambda: (calls('b/f', 'cheap', 'claude-haiku', [0]), summary('b/f', 'cheap', 'MATCH')))
                run('r4', lambda: (calls('c/f', 'cheap', 'claude-haiku', [4]), calls('c/f', 'strong', 'claude-sonnet', [2]),
                                   d.park_target('c/f', 'daemon', 2, None, 'no-progress')))
                run('r5', lambda: (calls('d/f', 'cross-primary', 'codex', [6], cost=None),
                                   calls('d/f', 'cross-retry', 'claude-sonnet', [0]), summary('d/f', 'cross-retry', 'MATCH')))
                run('r6', lambda: (calls('e/f', 'codex', 'codex', [1], cost=None), summary('e/f', 'codex', 'diff=1')))
                run('r7', lambda: summary('f/f', 'cheap-skipped', 'diff=12'))
                # Manual and supervisor workers: matching.py run summary only (no tier, own run id).
                m.log_attempt(q, kind='summary', target='g/f', owner='claude-s90', diff_after='diff=3', outcome='blocked')
            report = d.tier_report(queue / 'attempts.jsonl')
            snap = match_dashboard.snapshot(root)
        coverage = report.pop('_coverage')
        self.assertIn('by_backend', report.pop('_efficiency'))
        self.assertEqual(report, snap['tiers'])
        self.assertEqual(coverage, snap['coverage'])
        self.assertEqual(coverage, dict(records=20, legacy=2, incomplete=1, unlinked_summaries=3))
        self.assertEqual((report['tier0']['attempts'], report['tier0']['matches'], report['tier0']['summaries']), (2, 1, 1))
        cheap = report['cheap']
        self.assertEqual((cheap['attempts'], cheap['matches'], cheap['matched_targets'], cheap['targets'],
                          cheap['summaries']), (4, 2, 1, 2, 2))
        self.assertEqual(cheap['cost_usd'], .04)  # summaries' .02 never added
        self.assertEqual(report['cross-primary']['unknown_cost'], 1)
        self.assertEqual(report['cross-primary']['unknown_tokens'], 1)
        self.assertEqual(report['cross-primary']['cost_usd'], 0)
        self.assertEqual((report['codex']['attempts'], report['codex']['incomplete']), (1, 1))
        self.assertEqual((report['claude-haiku']['attempts'], report['claude-haiku']['summaries']), (0, 1))
        self.assertNotIn('parking', report)
        self.assertEqual(report['unknown']['summaries'], 1)
        kinds = [a['kind'] for a in snap['attempts']]
        self.assertEqual(kinds.count('incomplete'), 1)
        self.assertEqual(kinds.count('park'), 1)


class OllamaBackendTest(unittest.TestCase):
    """R81: local Ollama backend against a fake loopback server; no real model."""

    def serve(self, status=200, body=None):
        from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
        seen = []

        class H(BaseHTTPRequestHandler):
            def do_POST(self):
                seen.append((self.path, json.loads(self.rfile.read(int(self.headers['Content-Length'])))))
                data = json.dumps(body if body is not None else {}).encode()
                self.send_response(status)
                self.send_header('Content-Length', str(len(data)))
                self.end_headers()
                self.wfile.write(data)

            def log_message(self, *a):
                pass
        srv = ThreadingHTTPServer(('127.0.0.1', 0), H)
        threading.Thread(target=srv.serve_forever, daemon=True).start()
        self.addCleanup(srv.shutdown)
        return f'127.0.0.1:{srv.server_address[1]}', seen

    def test_reply_usage_and_request(self):
        host, seen = self.serve(body=dict(model='qwen2.5-coder:14b', message=dict(content='```c\nint f(void) {}\n```'),
                                          prompt_eval_count=1427, eval_count=283))
        with patch.dict(os.environ, {'OLLAMA_HOST': host}):
            reply, u = d.ollama_backend('qwen2.5-coder:14b')('PROMPT', 'SYSTEM')
        self.assertIn('int f(void)', reply)
        self.assertEqual((u['tokens_in'], u['tokens_out'], u['cost_usd'], u['model']), (1427, 283, 0.0, 'qwen2.5-coder:14b'))
        path, req = seen[0]
        self.assertEqual(path, '/api/chat')
        self.assertEqual([m_['role'] for m_ in req['messages']], ['system', 'user'])
        self.assertFalse(req['stream'])

    def test_server_down_and_errors_raise(self):
        import socket
        sock = socket.socket()
        sock.bind(('127.0.0.1', 0))
        port = sock.getsockname()[1]
        sock.close()  # nothing listens here now
        with patch.dict(os.environ, {'OLLAMA_HOST': f'127.0.0.1:{port}'}):
            with self.assertRaisesRegex(d.LocalModelError, 'ollama serve'):
                d.ollama_backend('m', timeout=5)('p', 's')
        host, _ = self.serve(status=404, body=dict(error='model not found'))
        with patch.dict(os.environ, {'OLLAMA_HOST': host}):
            with self.assertRaisesRegex(d.LocalModelError, 'HTTP 404'):
                d.ollama_backend('m')('p', 's')
        host, _ = self.serve(body=dict(error='out of memory'))
        with patch.dict(os.environ, {'OLLAMA_HOST': host}):
            with self.assertRaisesRegex(d.LocalModelError, 'out of memory'):
                d.ollama_backend('m')('p', 's')

    def test_refuses_non_loopback_host(self):
        with patch.dict(os.environ, {'OLLAMA_HOST': 'http://10.0.0.5:11434'}):
            with self.assertRaisesRegex(d.LocalModelError, 'not loopback'):
                d.ollama_backend('m')('p', 's')

    def test_registered_as_free_local_vendor(self):
        for name in ('local-qwen14b', 'local-qwen32b'):
            self.assertEqual(d.BACKEND_VENDORS[name], 'local')
            self.assertEqual(d.BACKEND_POLICY[name], {'concurrency': 1, 'cost_weight': 0})



class BetweenTargetStopTest(unittest.TestCase):
    def test_sigint_drains_current_target(self):
        import signal
        from types import SimpleNamespace
        from unittest.mock import patch
        import match_daemon as daemon
        args = SimpleNamespace(workers=1, backends=None, until=None, max_usd=None,
                               backend='local-qwen14b', batch=1, accounting=SimpleNamespace(reason=None))
        handled = []
        def target(a, log):
            handled.append(a.target)
            signal.raise_signal(signal.SIGINT)
            return dict(status='miss', cost_usd=0)
        with patch.object(daemon, 'run_one', side_effect=target), \
             patch.object(daemon, 'usage_gate', return_value=(None, True)), patch('builtins.print'):
            daemon.execute_run(args, ['hr/first', 'hr/second'])
        self.assertEqual(handled, ['hr/first'])
        self.assertEqual(args.accounting.reason, 'user-stop')


class BackendErrorTest(unittest.TestCase):
    """R76: CLI/API failures stop the run with their text instead of looking like rejected drafts."""

    def cli(self, stdout, returncode=0, stderr=''):
        return patch.object(d.subprocess, 'run', return_value=SimpleNamespace(stdout=stdout, stderr=stderr, returncode=returncode))

    def test_claude_is_error_raises_with_text(self):
        out = '{"is_error": true, "terminal_reason": "api_error", "result": "model claude-opus-5-5 not found", "modelUsage": {}}'
        with self.cli(out, 1):
            with self.assertRaisesRegex(d.BackendError, 'api_error.*not found'):
                d.claude_backend('claude-opus-5-5')('p', 's')

    def test_claude_non_json_exit_raises(self):
        with self.cli('', 1, 'Not logged in'):
            with self.assertRaisesRegex(d.BackendError, 'exit 1: Not logged in'):
                d.claude_backend('opus')('p', 's')

    def test_luna_backend_configuration(self):
        with self.cli('') as run:
            _, usage = d.BACKENDS['codex-luna-low']('p', 's')
        args = run.call_args.args[0]
        self.assertEqual(args[args.index('-m') + 1], 'gpt-6-luna')
        self.assertIn('model_reasoning_effort=low', args)
        self.assertEqual(usage['model'], 'gpt-6-luna')
        self.assertEqual(d.BACKEND_VENDORS['codex-luna-low'], 'openai')
        self.assertEqual(d.BACKEND_POLICY['codex-luna-low'], {'concurrency': 1, 'cost_weight': 2})

    def test_codex_error_event_raises_and_success_passes(self):
        bad = '{"type":"error","message":"stream disconnected: 401 Unauthorized"}\n'
        with self.cli(bad, 1):
            with self.assertRaisesRegex(d.BackendError, '401 Unauthorized'):
                d.codex_backend()('p', 's')
        good = ('{"type":"item.completed","item":{"type":"agent_message","text":"```c\\nx\\n```"}}\n'
                '{"type":"turn.completed","usage":{"input_tokens":5,"output_tokens":1}}\n')
        with self.cli(good):
            text, usage = d.codex_backend()('p', 's')
        self.assertIn('```c', text)

    def test_gemini_json_text_and_errors(self):
        out = json.dumps({
            'response': '```c\nvoid f(void) {}\n```',
            'stats': {'models': {'gemini-2.5-pro': {'tokens': {'prompt': 120, 'candidates': 30}}}}
        })
        with self.cli(out):
            text, usage = d.gemini_backend('gemini-2.5-pro')('p', 's')
        self.assertIn('void f(void)', text)
        self.assertEqual((usage['tokens_in'], usage['tokens_out'], usage['model']),
                         (120, 30, 'gemini-2.5-pro'))
        with self.cli('```c\nvoid g(void) {}\n```'):
            text, usage = d.gemini_backend()('p', 's')
        self.assertIn('void g(void)', text)
        self.assertEqual(usage['model'], 'gemini-default')
        with self.cli('{"error": {"message": "API key invalid"}}', 1):
            with self.assertRaisesRegex(d.BackendError, 'API key invalid'):
                d.gemini_backend('gemini-2.5-flash')('p', 's')
        with patch.object(d.subprocess, 'run', side_effect=FileNotFoundError('gemini')):
            with self.assertRaisesRegex(d.BackendError, 'gemini CLI not found'):
                d.gemini_backend()('p', 's')
        for name in ('gemini', 'gemini-pro', 'gemini-flash'):
            self.assertEqual(d.BACKEND_VENDORS[name], 'google')
            self.assertIn(name, d.BACKENDS)

    def test_gemini_agy_model_alias(self):
        calls = []
        with patch.object(d.subprocess, 'run', side_effect=lambda args, **kw: calls.append(args) or d.subprocess.CompletedProcess(args, 0, json.dumps({'response': 'ok'}))):
            d.gemini_backend('gemini-2.5-pro')('p', 's')
        self.assertTrue(calls)
        args = calls[0]
        if 'agy' in args[0]:
            self.assertIn('--model', args)
            self.assertEqual(args[args.index('--model') + 1], 'gemini-4-argon-low')

    def test_attempt_loop_logs_backend_error_not_rejection(self):
        rows = []
        def backend(prompt, system):
            raise d.BackendError('claude CLI error (api_error): bad model')
        with tempfile.TemporaryDirectory() as tmp, \
                patch.object(d, 'bundle', side_effect=lambda *a, **kw: ('p', 5) if kw else 'p'), \
                patch.object(d, 'system_prompt', return_value='s'):
            seed = Path(tmp) / 'seed.c'
            seed.write_text('void f(void) { seed(); }\n')
            with self.assertRaises(d.BackendError):
                d.attempt_loop('tu/f', backend, 3, scratch=tmp, draft=seed, log=rows.append)
        self.assertEqual(len(rows), 1)
        self.assertIn('bad model', rows[0]['backend_error'])
        self.assertNotIn('rejected', rows[0])

    def test_backend_error_is_not_a_skip(self):
        self.assertFalse(issubclass(d.BackendError, RuntimeError))


class EditModeTest(unittest.TestCase):
    """R93: opt-in edit mode asks for small edits and discards rewrites before compiling."""

    def test_changed_lines_ignores_comments_includes_and_indent(self):
        old = '#include "a.h"\nvoid f(void) {\n    a();\n    b();\n}\n'
        self.assertEqual(d.changed_lines(old, 'void f(void) {\n a(); /* x */\n b();\n}\n'), 0)
        self.assertEqual(d.changed_lines(old, old.replace('b();', 'c();')), 1)
        self.assertEqual(d.changed_lines(old, 'int g(int x) {\n return x;\n}\n'), 3)

    def run_loop(self, replies, scores, edit_lines=1):
        t = ProgressRetryPolicyTest()
        token = d.EDIT_LINES.set(edit_lines)
        try:
            r = t.loop(replies, scores)
        finally:
            d.EDIT_LINES.reset(token)
        return r

    def test_rewrite_rejected_without_compile_small_edit_scored(self):
        big = '```c\nint f(void) {\n x();\n y();\n z();\n return 0;\n}\n```'
        small = '```c\nvoid f(void) { seed2(); }\n```'
        r = self.run_loop([big, small, small], [5, 3, 3])
        self.assertTrue(r['rows'][0]['rejected'].startswith('edit too large'))
        self.assertEqual(r['rows'][0]['reason'], 'repair-hypothesis: rejected (' + r['rows'][0]['rejected'] + ')')
        self.assertEqual((r['calls'], r['score'], r['stop']), (3, 3, 'repair-already-tried'))  # rewrite never compiled
        self.assertTrue(r['rows'][2]['rejected'].startswith('no change'))  # R94: repeat of best is a no-op
        self.assertEqual(r['rows'][1]['edit_lines'], 1)

    def test_no_op_edit_rejected_before_compile(self):
        r = self.run_loop(['```c\nvoid f(void) { seed(); } /* same */\n```', self.C('b'), self.C('c')], [5, 4, 4])
        self.assertTrue(r['rows'][0]['rejected'].startswith('no change'))
        self.assertEqual(r['rows'][0]['score'], None)
        self.assertEqual((r['calls'], r['score']), (3, 4))

    C = staticmethod(lambda body: f'```c\nvoid f(void) {{ {body}; }}\n```')

    def test_retry_temperature_only_after_first_call(self):
        temps = []
        def backend(prompt, system):
            temps.append(d.CALL_TEMPERATURE.get())
            return self.C(f'x{len(temps)}'), {}
        tok = d.RETRY_TEMPERATURE.set(0.8)
        try:
            with tempfile.TemporaryDirectory() as tmp, \
                    patch.object(d, 'bundle', side_effect=lambda *a, **kw: ('p', 5) if kw else 'p'), \
                    patch.object(d, 'retry_note', return_value='retry'), \
                    patch.object(d, 'with_includes', side_effect=lambda c, tu: c), \
                    patch.object(d, 'system_prompt', return_value='s'):
                seed = Path(tmp) / 'seed.c'
                seed.write_text('void f(void) { seed(); }\n')
                d.attempt_loop('tu/f', backend, 3, scratch=tmp, draft=seed)
        finally:
            d.RETRY_TEMPERATURE.reset(tok)
        self.assertEqual(temps, [None, 0.8, 0.8])
        self.assertIsNone(d.CALL_TEMPERATURE.get())

    def test_retry_note_focus_rotates_target_lines(self):
        body = ['- addiu a0,a0,1', '+ addiu a0,a0,2', '- jr ra']
        with patch('match_bundle.diff', return_value=('h', body, None)):
            first = d.retry_note('tu/f', Path('x.c'), 5, 4, None, focus=1)
            second = d.retry_note('tu/f', Path('x.c'), 5, 4, None, focus=2)
            plain = d.retry_note('tu/f', Path('x.c'), 5, 4, None)
        self.assertIn('`- addiu a0,a0,1`', first)
        self.assertIn('`- jr ra`', second)
        self.assertNotIn('Focus on', plain)

    def test_prompt_carries_edit_note_only_when_enabled(self):
        seen = []
        def backend(prompt, system):
            seen.append(prompt)
            return '```c\nvoid f(void) { seed(); }\n```', {}
        for n in (None, 2):
            seen.clear()
            token = d.EDIT_LINES.set(n)
            try:
                with tempfile.TemporaryDirectory() as tmp, \
                        patch.object(d, 'bundle', side_effect=lambda *a, **kw: ('p', 5) if kw else 'p'), \
                        patch.object(d, 'with_includes', side_effect=lambda c, tu: c), \
                        patch.object(d, 'system_prompt', return_value='s'):
                    seed = Path(tmp) / 'seed.c'
                    seed.write_text('void f(void) { seed(); }\n')
                    d.attempt_loop('tu/f', backend, 1, scratch=tmp, draft=seed)
            finally:
                d.EDIT_LINES.reset(token)
            self.assertEqual('## Edit mode' in seen[0], n is not None)


class ProgressRetryPolicyTest(unittest.TestCase):
    """R88: fake backends only; scores come from a scripted bundle."""

    def loop(self, replies, scores, attempts=5, budget=None, progress=None, policy='progress'):
        calls, rows = [], []
        def backend(prompt, system):
            calls.append(prompt)
            reply = replies[len(calls) - 1]
            if isinstance(reply, BaseException):
                raise reply
            return reply, {'tokens_in': 1, 'tokens_out': 1, 'cost_usd': 0.0}
        script = list(scores)
        with tempfile.TemporaryDirectory() as tmp:
            seed = Path(tmp) / 'seed.c'
            seed.write_text('void f(void) { seed(); }\n')
            pt, bt = d.RETRY_POLICY.set(policy), d.CALL_BUDGET.set(budget)
            try:
                with patch.object(d, 'bundle', side_effect=lambda *a, **kw: ('p', script.pop(0)) if kw else 'p'), \
                        patch.object(d, 'retry_note', return_value='retry'), \
                        patch.object(d, 'with_includes', side_effect=lambda c, tu: c), \
                        patch.object(d, 'system_prompt', return_value='s'):
                    progress = {} if progress is None else progress
                    score, best, _ = d.attempt_loop('tu/f', backend, attempts, scratch=tmp, draft=seed,
                                                    log=rows.append, progress=progress)
                    best_text = best.read_text() if best else None
            finally:
                d.RETRY_POLICY.reset(pt)
                d.CALL_BUDGET.reset(bt)
        return dict(score=score, best=best_text, calls=len(calls), rows=rows, stop=progress.get('stop'))

    C = staticmethod(lambda body: f'```c\nvoid f(void) {{ {body}; }}\n```')

    def test_oversized_retry_keeps_improved_candidate_and_usage(self):
        calls, rows = [], []
        def backend(prompt, system):
            calls.append(prompt)
            return self.C('better'), {'tokens_in': 7, 'tokens_out': 3, 'cost_usd': 0.1}
        with tempfile.TemporaryDirectory() as tmp:
            seed = Path(tmp) / 'seed.c'
            seed.write_text('void f(void) { seed(); }\n')
            with patch.object(d, 'bundle', side_effect=[('p', 9), d.BundleTooLarge('too large', score=5)]), \
                    patch.object(d, 'with_includes', side_effect=lambda c, tu: c), \
                    patch.object(d, 'system_prompt', return_value='s'):
                score, best, usage = d.attempt_loop('tu/f', backend, 3, scratch=tmp, draft=seed, log=rows.append)
                self.assertIn('better', best.read_text())
        self.assertEqual((score, usage['tokens_in'], len(calls)), (5, 7, 1))
        self.assertEqual(rows[-1]['stopped'], 'too large')

    def test_improved_retries_then_unchanged_stops(self):
        r = self.loop([self.C('a'), self.C('b'), self.C('c')], [9, 5, 5])
        self.assertEqual((r['calls'], r['score'], r['stop']), (2, 5, 'unchanged'))
        self.assertIn('a;', r['best'])  # best candidate retained
        self.assertEqual([x['reason'] for x in r['rows']], ['improved', 'unchanged'])

    def test_worse_stops_and_keeps_seed(self):
        r = self.loop([self.C('a'), self.C('b')], [5, 8])
        self.assertEqual((r['calls'], r['score'], r['stop']), (1, 5, 'worse'))
        self.assertIn('seed()', r['best'])

    def test_compile_failure_gets_one_repair_hypothesis(self):
        r = self.loop([self.C('a'), self.C('b'), self.C('c')], [5, None, None])
        self.assertEqual((r['calls'], r['stop']), (2, 'repair-already-tried'))
        self.assertEqual(r['rows'][0]['reason'], 'repair-hypothesis: compile error')
        r = self.loop(['no code', self.C('b'), self.C('c')], [5, 3, 3])
        self.assertTrue(r['rows'][0]['reason'].startswith('repair-hypothesis: rejected'))
        self.assertEqual((r['calls'], r['score'], r['stop']), (3, 3, 'unchanged'))

    def test_duplicate_detected_separately_from_unchanged_score(self):
        # Same C as the seed modulo whitespace/comments: duplicate, even though the score also equals.
        r = self.loop(['```c\n/* x */ void f(void) {\n  seed();\n}\n```', self.C('b')], [5, 5])
        self.assertEqual((r['calls'], r['stop']), (1, 'duplicate-candidate'))
        r = self.loop([self.C('a'), self.C('a'), self.C('z')], [5, None, 4])
        self.assertEqual(r['stop'], 'duplicate-candidate')  # repeat after a repair allowance

    def test_match_stops(self):
        r = self.loop([self.C('a'), self.C('b')], [5, 0])
        self.assertEqual((r['calls'], r['score'], r['stop']), (1, 0, 'match'))

    def test_global_cap_outranks_per_target_caps(self):
        budget = {'left': 1}
        r = self.loop([self.C('a'), self.C('b')], [9, 5, 3], attempts=3, budget=budget)
        self.assertEqual((r['calls'], r['stop'], budget['left']), (1, 'global-call-cap', 0))
        r = self.loop([self.C('a')], [9, 5], attempts=1, budget={'left': 5})
        self.assertEqual((r['calls'], r['stop']), (1, 'attempt-cap'))
        r = self.loop([self.C('a')], [9, 5], budget={'left': 0}, progress={'deadline': 0})
        self.assertEqual((r['calls'], r['stop']), (0, 'global-call-cap'))
        r = self.loop([self.C('a')], [9, 5], progress={'deadline': 0})
        self.assertEqual((r['calls'], r['stop']), (0, 'target-time-cap'))

    def test_interruption_propagates_without_further_calls(self):
        with self.assertRaises(KeyboardInterrupt):
            self.loop([self.C('a'), KeyboardInterrupt(), self.C('c')], [9, 5])

    def test_baseline_policy_unchanged(self):
        r = self.loop([self.C('a'), self.C('a'), self.C('a')], [5, 5, 5, 5], attempts=3, policy='baseline')
        self.assertEqual(r['calls'], 3)
        self.assertNotIn('decision', r['rows'][0])

    def test_policy_rows_logged_per_decision(self):
        with patch.object(m, 'log_attempt') as logged:
            record = d.call_recorder('tu/f', 'o', 'local-qwen14b', 'local-qwen14b')
            record(dict(attempt=0, score=5, best=9, wall_s=1, decision='retry', reason='improved', candidate='ab'))
        kinds = [c.kwargs['kind'] for c in logged.call_args_list]
        self.assertEqual(kinds, ['call', 'policy'])
        self.assertEqual(logged.call_args.kwargs['limitations'], 'improved')

    def test_parked_fingerprint_not_redispatched_until_explained(self):
        a = SimpleNamespace(owner='o', target='tu/f', row_owner=None, backend='local-qwen14b', attempts=3,
                            tier0=True, perm_time=0, commit=False, retry_reason=None)
        with tempfile.TemporaryDirectory() as tmp:
            log = Path(tmp) / 'attempts.jsonl'
            log.write_text(json.dumps(dict(target='tu/f', outcome='parked', diff_after=5,
                                           limitations='unchanged; fp=FP')) + '\n')
            def run(reason=None):
                a.retry_reason = reason
                t = d.RETRY_POLICY.set('progress')
                try:
                    with patch.object(d, 'matching', side_effect=lambda *x, **k: json.dumps(dict(target='tu/f', token='t'))
                                      if x[0] == 'claim' else ''), \
                            patch.object(d, 'Heartbeat'), patch.object(d, 'record_phase'), \
                            patch.object(m, 'default_queue', return_value=Path(tmp)), \
                            patch.object(d, 'target_fingerprint', return_value='FP'), \
                            patch.object(d, 'tier0', return_value=(5, Path('s.c'), [])) as cpu, \
                            patch.object(d, 'log_tier0'), patch.object(d, 'park_target') as park, \
                            patch.object(d, 'log_policy') as policy, \
                            patch.object(d, 'attempt_loop', return_value=(5, Path('s.c'), dict(tokens_in=0, tokens_out=0, cost_usd=0))) as loop:
                        return d._run_one_scoped(a, None), cpu, loop, park, policy
                finally:
                    d.RETRY_POLICY.reset(t)
            out, cpu, loop, park, policy = run()
            self.assertEqual((out['status'], out['reason']), ('parked', 'parked-unchanged; fp=FP'))
            cpu.assert_not_called()
            loop.assert_not_called()
            out, cpu, loop, park, policy = run('new lesson in prompt')
            loop.assert_called_once()
            policy.assert_called_once_with('tu/f', 'o', 'explicit-retry', 'new lesson in prompt', 'fp=FP')

if __name__ == '__main__':
    unittest.main()
