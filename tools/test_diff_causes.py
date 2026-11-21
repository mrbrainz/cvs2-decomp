#!/usr/bin/env python3
"""Unit tests for tools/diff_causes.py classification (no compiler)."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import diff_causes as dc  # noqa: E402

DIFF = '''pl1d/pl1d_sp22: 2 diff lines
--- target
+++ tu
@@ -48,5 +48,3 @@
 addiu a2,zero,22
-b
 addiu a2,zero,21
-addiu a2,zero,22
 addiu a1,zero,2
'''


class Classify(unittest.TestCase):
    def test_parse_skips_headers(self):
        minus, plus = dc.parse_diff(DIFF.split('\n', 1)[1])
        self.assertEqual(minus, ['b', 'addiu a2,zero,22'])
        self.assertEqual(plus, [])
        self.assertEqual(dc.classify(minus, plus)[0], 'control-flow')

    def test_regalloc_vs_reorder(self):
        self.assertEqual(dc.classify(['addu v0,a0,a1', 'lw v1,0(v0)'], ['addu v1,a0,a1', 'lw v0,0(v1)'])[0], 'regalloc')
        self.assertEqual(dc.classify(['lw v0,0(a0)', 'lw v1,4(a0)'], ['lw v1,4(a0)', 'lw v0,0(a0)'])[0], 'reorder')

    def test_type_width_stack_calls_fpu_moves(self):
        self.assertEqual(dc.classify(['lh v0,2(a0)'], ['lw v0,0(a0)'])[0], 'type-width')
        self.assertEqual(dc.classify(['lw v0,8(a0)'], ['lw v0,12(a0)'])[0], 'offsets')
        self.assertEqual(dc.classify(['andi v0,v0,0xff'], [])[0], 'type-width')
        self.assertEqual(dc.classify(['addiu sp,sp,-48'], ['addiu sp,sp,-32'])[0], 'stack-layout')
        self.assertEqual(dc.classify(['jal'], [])[0], 'calls')
        self.assertEqual(dc.classify(['mul.s f0,f12,f13', 'lwc1 f1,0(a0)'], ['mul.s f0,f13,f12'])[0], 'fpu')
        self.assertEqual(dc.classify(['addu s0,a0,zero'], [])[0], 'moves')
        self.assertEqual(dc.classify(['lw v0,8(a0)'], [])[0], 'memory-access')
        self.assertEqual(dc.classify([], []), ('match', []))

    def test_tags_keep_secondary_causes(self):
        primary, tags = dc.classify(['lh v0,2(a0)', 'b'], ['lw v0,0(a0)'])
        self.assertEqual(primary, 'type-width')
        self.assertIn('control-flow', tags)

    def test_large_mixed_diff_is_structural_and_context_lines_do_not_tag(self):
        minus = ['lb v0,0(a0)', 'b', 'jal', 'lwc1 f0,0(a0)', 'sw v0,0(a1)'] + ['addu v0,v0,v1'] * 40
        plus = ['addu v0,v0,v1'] * 41
        self.assertEqual(dc.classify(minus, plus)[0], 'structural')
        # a byte load present on both sides is context, not a type-width change
        self.assertEqual(dc.classify(['lb v0,0(a0)', 'jal'], ['lb v0,0(a0)'])[0], 'calls')

    def test_compile_kind(self):
        self.assertEqual(dc.compile_kind("#   undefined identifier 'x'\ncompile"), 'undefined-identifier')
        self.assertEqual(dc.compile_kind("function call 'f()' does not match"), 'call-signature')
        self.assertEqual(dc.compile_kind('compile timeout'), 'timeout')

    def test_rescore_compile_only_with_flag(self):
        import argparse
        on, off = argparse.Namespace(rescore_compile=True), argparse.Namespace(rescore_compile=False)
        self.assertTrue(dc.stale_compile({'primary': 'compile'}, on))
        self.assertFalse(dc.stale_compile({'primary': 'compile'}, off))
        self.assertFalse(dc.stale_compile({'primary': 'fpu'}, on))
        self.assertFalse(dc.stale_compile(None, on))

    def test_summary_counts_and_bands(self):
        cache = {'a/f': dict(primary='regalloc', tags=['regalloc'], diff=2, stored_diff=2),
                 'a/g': dict(primary='compile', tags=['redeclared'], diff=None, stored_diff=5),
                 'b/h': dict(primary='no-draft', tags=[], key=None),
                 'z/gone': dict(primary='fpu', tags=['fpu'], diff=9, stored_diff=9)}
        s = dc.summarize(cache, targets=['a/f', 'a/g', 'b/h'])
        self.assertEqual(s['classified'], 3)
        self.assertEqual(s['primary'], {'regalloc': 1, 'compile': 1, 'no-draft': 1})
        self.assertEqual(s['compile_kinds'], {'redeclared': 1})
        self.assertEqual(s['bands']['1-5'], {'regalloc': 1})
        self.assertEqual(s['tus']['a'], {'regalloc': 1, 'compile': 1})


if __name__ == '__main__':
    unittest.main()
