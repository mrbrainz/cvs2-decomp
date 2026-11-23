"""R186: draft_gate rules (no compiler, no disc data)."""
import tempfile
from pathlib import Path
import unittest

import draft_gate as g

TU = '''#include "common.h"
typedef struct { f32 x, y, z; } V3f;
struct Known { s32 a; };
INCLUDE_ASM("asm/nonmatchings/tu", f);
s32 helper_in_tu(s32 x) { return x; }
'''


class Rules(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        root = Path(self.tmp.name)
        (root / 'config').mkdir(); (root / 'include').mkdir(); (root / 'src').mkdir()
        (root / 'config/symbol_addrs.txt').write_text('known_sym = 0x00100000; // size:0x4\n')
        (root / 'include/common.h').write_text('typedef int s32;\ntypedef float f32;\nextern s32 hdr_sym;\n')
        (root / 'src/tu.c').write_text(TU)
        self.root = root
        g.known_symbols.cache_clear(); g.header_types.cache_clear()

    def check(self, draft, tu=TU):
        return g.check('tu/f', draft, tu, self.root)

    def kinds(self, draft, tu=TU):
        return sorted({r.split(':')[0] for r in self.check(draft, tu)})

    def test_clean_draft_passes(self):
        draft = ('extern s32 known_sym;\nextern s32 hdr_sym;\nextern s32 helper_in_tu(s32);\n'
                 'void f(void) {\n#pragma divbyzerocheck on\n    known_sym = helper_in_tu(hdr_sym) / 3;\n'
                 '    /* asm("nop") in a comment is fine */\n}\n')
        self.assertEqual(self.check(draft), [])

    def test_each_rule(self):
        self.assertEqual(self.kinds('void f(void) { asm("nop"); }'), ['asm'])
        self.assertEqual(self.kinds('void f(void) { __asm__ volatile ("sync"); }'), ['asm'])
        self.assertEqual(self.kinds('#pragma optimization_level 0\nvoid f(void) {}'), ['pragma'])
        self.assertEqual(self.kinds('extern s32 invented_name;\nvoid f(void) {}'), ['extern'])
        self.assertEqual(self.kinds('static void g2(void) {}\nvoid f(void) { g2(); }'), ['other-fn'])
        self.assertEqual(self.kinds('void g2(void) {}'), ['no-fn', 'other-fn'])
        self.assertEqual(self.kinds('s32 counter = 3;\nvoid f(void) {}'), ['data'])
        self.assertEqual(self.kinds('s32 table[4];\nvoid f(void) {}'), ['data'])
        self.assertEqual(self.kinds('typedef struct { f32 x, y; } V3f;\nvoid f(void) {}'), ['duplicate'])
        self.assertEqual(self.kinds('struct Known { s32 b; };\nvoid f(void) {}'), ['duplicate'])
        self.assertEqual(self.kinds('typedef int s32;\nvoid f(void) {}'), ['duplicate'])  # header typedef

    def test_new_local_type_and_prototypes_pass(self):
        draft = ('typedef struct { f32 a, b; } V2f_new;\nstruct Tag;\nvoid other(s32);\n'
                 'static s32 (*fp)(s32);\nvoid f(void) { V2f_new v; v.a = 0; }\n')
        self.assertEqual(self.kinds(draft), ['data'])  # fp is an object definition
        self.assertEqual(self.check(draft.replace('static s32 (*fp)(s32);\n', '')), [])

    def test_identical_tu_declarations_are_stripped(self):
        """R230 sort E32: a staged sibling landed the typedef first; the identical copy is dropped, not rejected."""
        tu = TU.replace('struct Known', 'typedef s32 E32[4];\nextern s32 known_sym;\nvoid helper2(s32 a);\nstruct Known')
        draft = ('typedef s32 E32[4];\ntypedef struct {  f32 x, y, z;  } V3f;\nextern s32 known_sym;\n'
                 'void helper2(s32 a);\nstruct Known { s32 a; };\nvoid f(void) { E32 e; helper2(e[0]); }\n')
        self.assertEqual(self.check(draft, tu), [])
        clean, stripped = g.strip_tu_duplicates(draft, tu)
        self.assertEqual(len(stripped), 5)
        self.assertEqual(clean, 'void f(void) { E32 e; helper2(e[0]); }\n')
        # different text still fails
        self.assertEqual(self.kinds(draft.replace('E32[4]', 'E32[8]'), tu), ['duplicate'])
        # a prototype the TU lacks stays in the draft
        self.assertIn('void helper3(s32 a);', g.strip_tu_duplicates('void helper3(s32 a);\n' + draft, tu)[0])

    def test_reloc_symbol_the_draft_never_names(self):
        """R229 tk_eff_mv5: the target reads ffcursor_pos__173, the draft ffcursor_pos (tucmp scored MATCH)."""
        (self.root / 'asm/nonmatchings/tu').mkdir(parents=True)
        with (self.root / 'config/symbol_addrs.txt').open('a') as f:
            f.write('ffcursor_pos__173 = 0x00500000;\nffcursor_pos = 0x00500050;\n')
        g.known_symbols.cache_clear()
        (self.root / 'asm/nonmatchings/tu/f.s').write_text(
            'glabel f\n'
            '    /* 0 */  lui        $v0, %hi(ffcursor_pos__173)\n'
            '    /* 4 */  lw         $v0, %lo(ffcursor_pos__173 + 0x4)($v0)\n'
            '    /* 8 */  lb         $v1, %gp_rel(known_sym)($gp)\n'
            '    /* c */  lui        $a0, %hi(anon_713_003E0340)\n'
            '    /* 10 */ lui        $a1, %hi(jtbl_0039B5E0)\n'
            '    /* 14 */ jal        helper_in_tu\n'
            '    /* 18 */ jal        fptodp\n'
            '    /* 1c */ beqz       $v0, .L00100000\n')
        good = ('extern s32 ffcursor_pos__173[];\nextern s32 known_sym;\n'
                'void f(void) { helper_in_tu(ffcursor_pos__173[1] + known_sym); }\n')
        self.assertEqual(self.check(good), [])
        bad = good.replace('ffcursor_pos__173', 'ffcursor_pos')
        self.assertEqual(self.check(bad), ['reloc: target relocates ffcursor_pos__173, the draft never names it'])
        self.assertEqual(self.kinds(good.replace('helper_in_tu(', '(')), ['reloc'])

    def test_duplicate_rule_needs_tu(self):
        self.assertEqual(g.check('tu/f', 'typedef struct { f32 x, y, z; } V3f;\nvoid f(void) {}', None, self.root), [])

    def test_asm_label_counts_as_known_extern(self):
        (self.root / 'asm/data').mkdir(parents=True)
        (self.root / 'asm/data/x.s').write_text('dlabel D_00552741\n.byte 0\n')
        g.known_symbols.cache_clear()
        self.assertEqual(self.check('extern u8 D_00552741[];\nvoid f(void) {}'), [])

    def test_cli_exit_codes(self):
        bad = self.root / 'bad.c'; bad.write_text('void f(void) { asm("nop"); }')
        good = self.root / 'good.c'; good.write_text('void f(void) {}')
        old = g.ROOT
        g.ROOT = self.root
        try:
            self.assertEqual(g.main(['tu/f', str(good)]), 0)
            self.assertEqual(g.main(['tu/f', str(bad), '--json']), 1)
        finally:
            g.ROOT = old


if __name__ == '__main__':
    unittest.main()
