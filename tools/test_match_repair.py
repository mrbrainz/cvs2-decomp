"""R89 retained best, directed transforms, ABI evidence and hard CPU limits."""
from contextlib import nullcontext
import json
from pathlib import Path
import tempfile
import time
import unittest
from unittest.mock import patch

import match_bundle as b
import match_daemon as d
import match_repair as r


class RepairTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        (self.root / 'src').mkdir()
        (self.root / 'include').mkdir()
        for module in (r, b):
            p = patch.object(module, 'ROOT', self.root)
            p.start()
            self.addCleanup(p.stop)
        self.draft = self.root / 'best.c'
        self.draft.write_text('void f(int x) {\n    if (x >= 3) { x++; }\n}\n')
        self.asm = 'glabel f\n' + '  nop\n' * 50
        (self.root / 'run/logs').mkdir(parents=True)
        scope = patch.object(d.scratch_runs, 'scope', side_effect=lambda *a, **kw: nullcontext(self.root / 'run'))
        scope.start()
        self.addCleanup(scope.stop)

    def test_similarity_not_raw_diff_selects_near(self):
        self.assertEqual(r.classify(self.asm, 2, ['-bnez v0,foo'])[1], ['branch'])
        self.assertIn('not-near', r.classify('  nop\n', 2, ['-bnez v0,foo'])[2])
        self.assertIsNotNone(r.classify(self.asm, 2, [])[2])
        # R174: allows score <= 20 even if similarity < 0.95
        long_asm = 'glabel f\n' + '  nop\n' * 20
        # 20 insns, count=20, 2*count=40. If score=10, similarity = 1 - 10/40 = 0.75 (< 0.85 and < 0.95)
        sim, classes, err = r.classify(long_asm, 10, ['-bnez v0,foo'])
        self.assertEqual(err, None)
        self.assertEqual(classes, ['branch'])

    def test_only_applicable_existing_variants(self):
        candidates, reasons = r.directed_candidates('tu/f', self.draft.read_text(), self.asm, ['branch'])
        self.assertIn('ge_gt', [name for name, _ in candidates])
        self.assertEqual(reasons, [])
        self.assertEqual(r.directed_candidates('tu/f', 'void f(void) {}', self.asm, ['signedness'])[0], [])

    def run_repair(self, scores, **kw):
        seen = []
        def scorer(target, path):
            seen.append(path.read_text())
            return scores[len(seen)-1], ['-bnez v0,foo', '+beqz v0,foo']
        with patch.object(b, 'compact_asm', return_value=self.asm):
            report = r.repair('tu/f', self.draft, self.root / 'out', scorer=scorer, **kw)
        return report, seen

    def test_nonzero_improvement_is_retained_and_input_untouched(self):
        original = self.draft.read_text()
        report, seen = self.run_repair([4, 2], max_variants=1)
        self.assertEqual((report['before'], report['after']), (4, 2))
        self.assertIn('x > 2', Path(report['best']).read_text())
        self.assertEqual(self.draft.read_text(), original)
        self.assertEqual(json.loads((self.root / 'out/repair.json').read_text())['after'], 2)
        self.assertEqual(len(seen), 2)

    def test_worse_and_compile_failure_never_replace_best(self):
        for score in (6, None):
            with self.subTest(score=score):
                report, _ = self.run_repair([4, score], max_variants=1)
                self.assertEqual(report['after'], 4)
                self.assertEqual(Path(report['best']).read_text(), self.draft.read_text())

    def test_improving_candidate_feeds_the_next_round(self):
        self.draft.write_text('void f(int x) {\n    if (x >= 3) { x++; }\n}\n')
        calls = []
        def fake(target, code, asm, classes):
            calls.append(code)
            return ([('step1', code.replace('x >= 3', 'x > 2'))] if 'x >= 3' in code
                    else [('step2', code.replace('x++', 'x += 1'))] if 'x++' in code else []), []
        scores = iter([4, 2, 0])
        with patch.object(r, 'directed_candidates', fake), patch.object(b, 'compact_asm', return_value=self.asm):
            report = r.repair('tu/f', self.draft, self.root / 'out2', scorer=lambda *a: (next(scores), ['-bnez v0,foo']))
        self.assertEqual(report['stopped'], 'match')
        self.assertEqual([a['round'] for a in report['attempts']], [1, 2])
        self.assertIn('x > 2', calls[1])
        self.assertIn('x += 1', Path(report['best']).read_text())

    def test_variant_cap_and_match(self):
        report, seen = self.run_repair([4], max_variants=0)
        self.assertEqual(len(seen), 1)
        self.assertEqual(report['stopped'], 'variant-cap')
        report, seen = self.run_repair([4, 0], max_variants=1)
        self.assertEqual(report['after'], 0)
        self.assertEqual(report['stopped'], 'match')

    def test_argument_parser_preserves_nested_calls_and_string_commas(self):
        calls = list(r.call_sites('void f(void) { helper("a,b", nested(1, 2)); }', 'helper'))
        self.assertEqual(calls[0][2], ['"a,b"', 'nested(1, 2)'])

    def abi(self, asm=None):
        code = 'void helper(void *p, int a);\nvoid f(void *wk) { helper(wk, 0); }'
        return r.abi_candidates('tu/f', code, asm or '  paddub a2, zero, zero\n  jal helper\n  nop')

    def test_abi_requires_signature_and_caller_zero_evidence(self):
        self.assertIn('missing/ambiguous', self.abi()[1][0])
        (self.root / 'src/tu.c').write_text('void helper(void *wk, int a, int b);\n')
        candidates, reasons = self.abi()
        self.assertEqual(reasons, [])
        self.assertIn('helper(wk, 0, 0)', candidates[0][1])
        self.assertIn('int a, int b', candidates[0][1])
        self.assertIn('caller evidence', self.abi('  jal helper\n  nop')[1][0])

    def test_abi_conflict_or_clobbered_zero_is_not_guessed(self):
        (self.root / 'src/tu.c').write_text('void helper(void *p, int a, int b);\n')
        _, reasons = self.abi('  paddub a2, zero, zero\n  addiu a2, a0, 1\n  jal helper\n  nop')
        self.assertIn('caller evidence', reasons[0])
        (self.root / 'include/api.h').write_text('void helper(void *p, int a);\n')
        self.assertIn('ambiguous', self.abi()[1][0])

    def test_conditional_signature_does_not_authorize_abi_rewrite(self):
        (self.root / 'src/tu.c').write_text('#ifdef OPTION\nvoid helper(void *p, int a, int b);\n#endif\n')
        self.assertIn('conditional', self.abi()[1][0])

    def literal(self, code, asm, header='void helper(void *p, int a);\n', extra=None):
        (self.root / 'src/tu.c').write_text(header)
        if extra:
            (self.root / 'src/other.c').write_text(extra)
        return r.literal_arg_candidates('tu/f', code, asm)

    LIT_ASM = '  addiu a1, zero, 0x20\n  jal helper\n  nop\n  beqz a2, .L1\n  addiu a1, zero, 0x12\n  b .L2\n  nop\n  addiu a1, zero, 0x12\n.L1:\n  jal helper\n  nop'

    def test_literal_args_restore_wk_and_constants_in_order(self):
        code = 'void f(PLW *wk) {\n    helper();\n    helper();\n}\n'
        candidates, reasons = self.literal(code, self.LIT_ASM)
        self.assertEqual(reasons, [])
        self.assertIn('helper(wk, 0x20);\n    helper(wk, 0x12);', candidates[0][1])

    def test_literal_args_accept_tail_call_jump(self):
        code = 'void f(PLW *wk) {\n    helper();\n}\n'
        candidates, why = self.literal(code, '  lw v0, 4(a0)\n  j helper\n  addiu a1, zero, 7')
        self.assertEqual(why, [])
        self.assertIn('helper(wk, 7)', candidates[0][1])

    def test_literal_args_cast_integer_first_parameter(self):
        code = 'void f(PLW *wk) {\n    helper();\n    helper();\n}\n'
        candidates, _ = self.literal(code, self.LIT_ASM, header='void helper(s32 p, int a);\n')
        self.assertIn('helper((s32) wk, 0x20)', candidates[0][1])

    def test_literal_args_park_without_evidence_or_with_a0_rewritten(self):
        code = 'void f(PLW *wk) {\n    helper();\n}\n'
        self.assertIn('literal caller evidence', self.literal(code, '  lw a1, 4(s0)\n  jal helper\n  nop')[1][0])
        self.assertIn('a0 is rewritten', self.literal(code, '  move a0, s0\n  addiu a1, zero, 3\n  jal helper\n  nop')[1][0])
        self.assertIn('unsupported call-site', self.literal(code, self.LIT_ASM)[1][0])

    def test_literal_args_leave_calls_that_already_have_arguments(self):
        code = 'void f(PLW *wk) {\n    helper(wk, 1);\n}\n'
        self.assertEqual(self.literal(code, '  addiu a1, zero, 1\n  jal helper\n  nop'), ([], []))

    def test_literal_args_tolerate_differing_types_but_not_arity(self):
        code = 'void f(PLW *wk) {\n    helper();\n}\n'
        asm = '  addiu a1, zero, 9\n  jal helper\n  nop'
        self.assertEqual(self.literal(code, asm, extra='void helper(char *q, int b);\n')[1], [])
        self.assertIn('ambiguous', self.literal(code, asm, extra='void helper(char *q);\n')[1][0])

    def test_abi_review_is_reported_without_blind_variants(self):
        def scorer(*args):
            return 2, ['-paddub a2,zero,zero', '+nop']
        self.draft.write_text('void f(void *wk) { helper(wk, 0); }')
        with patch.object(b, 'compact_asm', return_value=self.asm + '  jal helper\n  nop'):
            report = r.repair('tu/f', self.draft, self.root / 'out', scorer=scorer)
        self.assertEqual(report['stopped'], 'abi-review')
        self.assertEqual(report['attempts'], [])
        self.assertIn('abi-unverified', report['reasons'][0])

    def test_repair_policy_change_invalidates_old_parked_fingerprint(self):
        with patch.object(d.scratch_runs, 'fingerprint', return_value=dict(inputs_sha256='inputs')):
            first = d.target_fingerprint('tu/f', [self.draft])
            with patch.object(d, 'REPAIR_VERSION', 'different-repair-policy'):
                second = d.target_fingerprint('tu/f', [self.draft])
        self.assertNotEqual(first, second)

    def test_exhausted_run_budget_or_stop_launches_no_process(self):
        with patch.object(d.subprocess, 'Popen') as launch:
            for budget, stop in ((d.RepairBudget(0), lambda: False), (d.RepairBudget(3), lambda: True)):
                score, draft, info = d.repair_best('tu/f', self.draft, 4, budget=budget, stop=stop)
                self.assertEqual((score, draft), (4, self.draft))
            launch.assert_not_called()

    def test_hard_timeout_kills_only_child_group_and_charges_run(self):
        class Process:
            pid = 999999
            returncode = None
            def poll(self): return None
            def wait(self, timeout=None):
                if timeout is not None:
                    time.sleep(min(timeout, .005))
                    raise d.subprocess.TimeoutExpired('fake', timeout)
                self.returncode = -9
        budget = d.RepairBudget(.02)
        with patch.object(d.subprocess, 'Popen', return_value=Process()), patch.object(d.os, 'killpg') as kill:
            score, draft, info = d.repair_best('tu/f', self.draft, 4, seconds=10, budget=budget)
        self.assertEqual((score, draft), (4, self.draft))
        self.assertEqual(info['stopped'], 'target-or-run-cpu-cap')
        self.assertEqual(budget.remaining, 0)
        kill.assert_called_once()
        self.assertEqual(kill.call_args.args[0], 999999)

    def test_timeout_retains_a_completed_nonzero_improvement(self):
        class Process:
            pid = 999999
            returncode = None
            def poll(self): return None
            def wait(self, timeout=None):
                if timeout is not None:
                    time.sleep(min(timeout, .005))
                    raise d.subprocess.TimeoutExpired('fake', timeout)
                self.returncode = -9
        def launch(cmd, **kwargs):
            out = Path(cmd[cmd.index('--out')+1])
            best = out / 'f.c'
            best.write_text('void f(void) {}')
            (out / 'repair.json').write_text(json.dumps(dict(target='tu/f', before=4, after=2, best=str(best.resolve()), attempts=[dict(variant='ge_gt', score=2)], reasons=[])))
            return Process()
        with patch.object(d.subprocess, 'Popen', side_effect=launch), patch.object(d.os, 'killpg'):
            score, draft, info = d.repair_best('tu/f', self.draft, 4, seconds=.02)
        self.assertEqual(score, 2)
        self.assertTrue(draft.is_file())
        self.assertTrue(info['improved'])
        self.assertEqual(info['stopped'], 'target-or-run-cpu-cap')

    def test_zero_evidence_after_branch_but_not_across_previous_call(self):
        (self.root / 'src/tu.c').write_text('void helper(void *p, int a, int b);\n')
        self.assertTrue(self.abi('  beqz v0, end\n  nop\n  paddub a2, zero, zero\n  jal helper\n  nop')[0])
        self.assertFalse(self.abi('  jal earlier\n  paddub a2, zero, zero\n  jal helper\n  nop')[0])

    def test_stop_interrupts_inflight_child(self):
        class Process:
            pid = 999999
            returncode = None
            def poll(self): return None
            def wait(self, timeout=None): self.returncode = -9
        decisions = iter([False, True, True])
        with patch.object(d.subprocess, 'Popen', return_value=Process()), patch.object(d.os, 'killpg') as kill:
            _, _, info = d.repair_best('tu/f', self.draft, 4, stop=lambda: next(decisions, True))
        self.assertEqual(info['stopped'], 'user-stop-or-until')
        kill.assert_called_once()


if __name__ == '__main__':
    unittest.main()
