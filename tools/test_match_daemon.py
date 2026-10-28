#!/usr/bin/env python3
"""Offline tests for match_daemon / match_bundle helpers (no compiler, no model)."""
import os
import tempfile
import time
import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_bundle as b  # noqa: E402
import match_daemon as d  # noqa: E402
import matching as m  # noqa: E402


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
        with patch.object(d, 'matching', side_effect=matching), patch.object(d, 'include_asm_count', return_value=1), \
                patch.object(d.subprocess, 'run') as run:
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

    def test_paddub_only_diff_skips_permuter(self):
        with patch.object(d, 'default_draft', return_value=Path('f.c')), \
                patch('match_bundle.diff', return_value=('f: 1 diff lines', ['-paddub v0,a0,zero'], None)), \
                patch.object(d, 'similarity', return_value=0.99), patch.object(d, 'cpu') as cpu:
            score, _, notes = d.tier0('tu/f')
        cpu.assert_not_called()
        self.assertEqual(score, 1)
        self.assertIn('permute skipped: target-only paddub', notes)

    def test_similarity(self):
        with patch('match_bundle.compact_asm', return_value='glabel f\n' + '  nop\n' * 100):
            self.assertAlmostEqual(d.similarity('tu/f', 10), 0.95)
            self.assertIsNone(d.similarity('tu/f', None))


if __name__ == '__main__':
    unittest.main()
