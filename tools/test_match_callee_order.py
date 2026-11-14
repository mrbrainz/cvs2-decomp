#!/usr/bin/env python3
"""Offline unit tests for tools/match_callee_order.py."""
import tempfile
import unittest
from pathlib import Path
import match_callee_order as m

ASM = """nonmatching caller, 0x18

glabel caller
    /* 15710 00115690 F0FFBD27 */  addiu      $sp, $sp, -0x10
    /* 15718 00115698 0A6A040C */  jal        raise
    /* 1571C 0011569C 06000424 */   addiu     $a0, $zero, 0x6
    /* 15720 001156A0 0A6A040C */  jal        raise
    /* 15724 001156A4 2E00040C */  jal        func_001000B8
endlabel caller
"""

READELF = """
   880: 0011a828    40 FUNC    LOCAL  DEFAULT    4 raise
   881: 001000b8    16 FUNC    GLOBAL DEFAULT    4 func_001000B8
   882: 00200000     8 OBJECT  LOCAL  DEFAULT    5 some_data
"""


class TestParse(unittest.TestCase):
    def test_readelf_local_func_only(self):
        self.assertEqual(m.parse_readelf(READELF), {'raise': (0x11A828, 40)})

    def test_readelf_duplicate_local_names_kept(self):
        text = READELF + "   883: 00166770   224 FUNC    LOCAL  DEFAULT    4 raise\n"
        self.assertEqual(m.parse_readelf(text), {'raise': (0x11A828, 40), 'raise_00166770': (0x166770, 224)})

    def test_parse_asm_decodes_jal_word(self):
        entry, calls = m.parse_asm(ASM)
        self.assertEqual(entry, 0x115690)
        self.assertEqual(calls, [0x11A828, 0x1000B8])  # deduped, label text ignored
        self.assertEqual(m.asm_size(ASM), 0x18)

    def test_unmatched(self):
        src = {'a': 'INCLUDE_ASM("asm/nonmatchings/a", f1);\nvoid g(void) {}\nINCLUDE_ASM("asm/nonmatchings/a", f2);'}
        self.assertEqual(m.parse_unmatched(src), {'f1': 'a', 'f2': 'a'})


class TestAnalyse(unittest.TestCase):
    def setUp(self):
        # leaf (LOCAL, asm) <- mid (LOCAL, asm) <- top (GLOBAL); lib fn ignored
        self.local = {'leaf': (0x100, 8), 'mid': (0x200, 16), 'tbl': (0x300, 4)}
        self.un = {'leaf': 't', 'mid': 't', 'top': 't', 'tbl': 't', 'libf': 'adx'}
        self.entry = {'leaf': 0x100, 'mid': 0x200, 'top': 0x400, 'tbl': 0x300, 'libf': 0x500}
        self.calls = {'leaf': [0x100], 'mid': [0x100], 'top': [0x200, 0x300, 0x999], 'tbl': []}
        self.sizes = {'leaf': 8, 'mid': 16, 'top': 32, 'tbl': 4}
        self.is_lib = lambda tu: tu == 'adx'

    def run_(self, **kw):
        return m.analyse(self.local, self.un, self.entry, self.calls, self.sizes, self.is_lib, **kw)

    def test_leaves_and_blocked(self):
        r = self.run_(data={'tbl'}, draft={'t/leaf': 3})
        self.assertEqual([l['fn'] for l in r['leaves']], ['tbl', 'leaf'])  # by size; self-call ignored
        self.assertEqual(r['game_unmatched'], 4)
        self.assertEqual(r['blocked_callers'], 2)
        self.assertEqual(r['blockers'], {'mid': ['leaf'], 'top': ['mid', 'tbl']})
        self.assertEqual(r['blocking_edges'], 3)
        self.assertEqual(r['blocking_edges_callee_first'], 3)
        self.assertEqual(r['blocked_by_data_ref_callee'], 1)
        leaf = next(l for l in r['leaves'] if l['fn'] == 'leaf')
        self.assertTrue(leaf['draft'])
        self.assertEqual(leaf['best_diff'], 3)
        self.assertEqual(leaf['callers_blocked'], 1)
        self.assertTrue(next(l for l in r['leaves'] if l['fn'] == 'tbl')['data_ref'])

    def test_matched_callee_does_not_block(self):
        del self.un['mid']
        r = self.run_()
        self.assertEqual(r['blockers'], {'top': ['tbl']})


class TestStaticSafe(unittest.TestCase):
    def test_cases(self):
        src = {'a': 'void f(void) {}\n', 'b': 'void g(void) {}\n'}
        self.assertEqual(m.static_safe('f', 'a', True, set(), src), (True, 'ok'))
        self.assertEqual(m.static_safe('g', 'b', False, set(), src)[1], 'not ELF-LOCAL')
        self.assertEqual(m.static_safe('f', 'a', True, {'f'}, src)[1], 'referenced from asm/data')
        src['b'] = 'extern void f(void);\n'
        self.assertEqual(m.static_safe('f', 'a', True, set(), src)[1], 'named in src/b.c')
        src = {'a': 'static void f(void) {}\n'}
        self.assertEqual(m.static_safe('f', 'a', True, set(), src)[1], 'already static')


class TestStaticCandidates(unittest.TestCase):
    def test_matched_local_non_static_only(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / 'asm/nonmatchings/a').mkdir(parents=True)
            for fn, vram in (('done', '00115690'), ('stat', '001156A0'), ('asm', '001156B0'), ('glob', '001156C0')):
                (root / f'asm/nonmatchings/a/{fn}.s').write_text(
                    f'glabel {fn}\n    /* 1 {vram} 0000BD27 */  addiu $sp, $sp, 0\n')
            src = {'a': 'void done(void) {}\nstatic void stat(void) {}\nINCLUDE_ASM("asm/nonmatchings/a", asm);\nvoid glob(void) {}\n'}
            local = {'done': (0x115690, 4), 'stat': (0x1156A0, 4), 'asm': (0x1156B0, 4)}
            un = m.parse_unmatched(src)
            self.assertEqual(m.static_candidates(local, set(), src, un, root), [('a', 'done', 0x115690)])


class TestReadiness(unittest.TestCase):
    def test_readiness_and_order(self):
        t = TestAnalyse('run_'); t.setUp()
        r = m.readiness(t.run_())
        self.assertEqual(r['t/leaf'], dict(ready=True, callers_blocked=1, blockers=[]))
        self.assertEqual(r['t/mid'], dict(ready=False, callers_blocked=1, blockers=['leaf']))
        self.assertFalse(r['t/top']['ready'])
        self.assertNotIn('adx/libf', r)
        order = m.order_callee_first(['x/unknown', 't/top', 't/tbl', 't/mid', 't/leaf'], r)
        self.assertEqual(order, ['t/tbl', 't/leaf', 't/mid', 't/top', 'x/unknown'])


class TestMakeStatic(unittest.TestCase):
    def test_prototype_and_definition_only(self):
        src = ('void f();\nvoid f(arg0)\ns32 arg0;\n{\n    f(1);\n}\n'
               's32 *f2(void);\nvoid g(void) { f(2); }\nstatic void h(void);\n'
               'INCLUDE_ASM("asm/nonmatchings/a", f);\nextern void f();\n')
        new, n = m.make_static(src, 'f')
        self.assertEqual(n, 2)
        self.assertIn('static void f();\nstatic void f(arg0)\n', new)
        self.assertIn('    f(1);', new)
        self.assertIn('s32 *f2(void);', new)
        self.assertIn('extern void f();', new)
        self.assertEqual(m.make_static('PLW *f(PLW *wk) {}\n', 'f'), ('static PLW *f(PLW *wk) {}\n', 1))
        self.assertEqual(m.make_static('static void f(void) {}\n', 'f')[1], 0)


class TestCallersInTu(unittest.TestCase):
    def test_jal_callers(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / 'asm/nonmatchings/a').mkdir(parents=True)
            (root / 'asm/nonmatchings/a/raise.s').write_text('glabel raise\n    /* 1 0011A828 0000BD27 */  addiu $sp, $sp, 0\n')
            (root / 'asm/nonmatchings/a/caller.s').write_text(ASM)
            (root / 'asm/nonmatchings/a/other.s').write_text('glabel other\n    /* 1 00120000 0000BD27 */  addiu $sp, $sp, 0\n')
            src = {'a': 'void raise(void) {}\nINCLUDE_ASM("asm/nonmatchings/a", caller);\nINCLUDE_ASM("asm/nonmatchings/a", other);\n'}
            self.assertEqual(m.callers_in_tu('raise', 'a', src, root), ['caller'])


if __name__ == '__main__':
    unittest.main()
