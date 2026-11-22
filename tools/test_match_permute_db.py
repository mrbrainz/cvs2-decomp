#!/usr/bin/env python3
"""R212: match_permute_db target selection, output splice and best pick."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_permute_db as P


class PermuteDbTests(unittest.TestCase):
    def test_splice_replaces_only_the_target_function(self):
        draft = ('#include "common.h"\nstatic void helper(void) {\n}\n\nvoid f(s32 a) {\n    a = 1;\n}\n'
                 'void g(void) {\n}\n')
        output = 'typedef int s32;\nvoid f(s32 a) {\n    if (a) {\n        a = 2;\n    }\n}\n'
        out = P.splice(draft, output, 'f')
        self.assertIn('void f(s32 a) {\n    if (a) {\n        a = 2;\n    }\n}', out)
        self.assertIn('static void helper(void) {\n}', out)
        self.assertIn('void g(void) {\n}', out)
        self.assertNotIn('a = 1;', out)
        self.assertIsNone(P.splice(draft, 'void other(void) {\n}\n', 'f'))

    def test_select_live_near_misses_nearest_first(self):
        cache = {'a/f': {'diff': 12}, 'a/g': {'diff': 3}, 'b/h': {'diff': 0}, 'b/k': {'diff': 30},
                 'c/m': {'diff': None, 'primary': 'compile'}, 'gone/x': {'diff': 2}, 'c/n': {'diff': 5}}
        live = {'a/f', 'a/g', 'b/h', 'b/k', 'c/m', 'c/n'}
        self.assertEqual(P.select(cache, live, 20), ['a/g', 'c/n', 'a/f'])
        self.assertEqual(P.select(cache, live, 20, exclude={'c/n'}), ['a/g', 'a/f'])

    def test_pick_lowest_compiling(self):
        self.assertEqual(P.pick([(8, None), (None, 'x'), (3, 'y'), (5, 'z')]), (3, 'y'))
        self.assertEqual(P.pick([(None, None), (None, 'x')]), (None, None))
        self.assertEqual(P.pick([(4, None)]), (4, None))  # nothing better than the stored draft

    def test_tu_prelude_reduces_bodies_and_stops_at_fn(self):
        """R224: declarations for a TU-context draft; K&R definitions become plain prototypes."""
        src = ('#include "common.h"\ntypedef s32 M2C_UNK;\nextern s32 gv;\n'
               'static void helper(PLW *wk) {\n    wk->x = 1;\n}\n'
               's32 dm_down_init(arg0) PLW *arg0; {\n    return 0;\n}\n'
               'INCLUDE_ASM("asm/nonmatchings/t", other);\n'
               'INCLUDE_ASM("asm/nonmatchings/t", f);\n'
               'void after(void) {\n}\n')
        pre = P.tu_prelude(src, 'f')
        self.assertIn('#include "common.h"', pre)
        self.assertIn('typedef s32 M2C_UNK;', pre)
        self.assertIn('static void helper(PLW *wk);', pre)
        self.assertIn('s32 dm_down_init();', pre)
        self.assertNotIn('{', pre)
        self.assertNotIn('INCLUDE_ASM', pre)
        self.assertNotIn('after', pre)

    def test_permuter_error_reasons(self):
        self.assertEqual(P.permuter_error('base.c does not compile (x.c); check it'), 'draft does not compile on its own')
        self.assertEqual(P.permuter_error('Unable to compile ./base.c\nLoading...'),
                         'permuter could not compile its normalized base.c')
        self.assertIsNone(P.permuter_error('[f] base score = 100\nf: best = none (no improvement over base)'))


if __name__ == '__main__':
    unittest.main()
