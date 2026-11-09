"""R87 read-only evidence and dispatch-budget regressions; no compiler or model."""
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import match_bundle as b
import match_daemon as d


class EvidenceTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        for folder in ('src', 'include'):
            (self.root / folder).mkdir()
        self.patch = patch.object(b, 'ROOT', self.root)
        self.patch.start()
        self.addCleanup(self.patch.stop)
        self.draft = self.root / 'draft.c'
        self.draft.write_text('void f(PLW *wk) { ef_gr_set(wk, 0); narrow(0, 0); }')
        (self.root / 'src/tu.c').write_text('void ef_gr_set(PLW *wk, s32 a, s32 b);\nvoid narrow(s8 a, u8 b);\n')
        (self.root / 'include/types.h').write_text('typedef struct PLW { s8 x; u8 y; } PLW;\n')

    def evidence(self):
        return b.rich_evidence('tu/f', self.draft.read_text(), 'glabel f\n  jal ef_gr_set\n  jal narrow')

    def test_three_arguments_narrow_types_and_provenance(self):
        rows = self.evidence()
        ef = next(r for r in rows if r['symbol'] == 'ef_gr_set')
        self.assertFalse(ef['conflict'])
        self.assertIn('s32 a, s32 b', ef['text'])
        self.assertIn('src/tu.c:1:', ef['text'])
        self.assertIn('s8 a, u8 b', next(r['text'] for r in rows if r['symbol'] == 'narrow'))
        self.assertIn('typedef struct PLW', next(r['text'] for r in rows if r['symbol'] == 'PLW'))

    def test_conflicts_not_first_wins_and_foreign_static_excluded(self):
        (self.root / 'src/other.c').write_text('void ef_gr_set(PLW *p, s32 a);\nstatic void narrow(s32 a);\n')
        ef = next(r for r in self.evidence() if r['symbol'] == 'ef_gr_set')
        self.assertTrue(ef['conflict'])
        self.assertIn('CONFLICT', ef['text'])
        self.assertIn('src/other.c:1:', ef['text'])
        narrow = next(r for r in self.evidence() if r['symbol'] == 'narrow')
        self.assertFalse(narrow['conflict'])

    def test_names_do_not_create_false_conflict_but_widths_do(self):
        (self.root / 'include/api.h').write_text('void narrow(s8 left, u8 right);\n')
        self.assertFalse(next(r for r in self.evidence() if r['symbol'] == 'narrow')['conflict'])
        (self.root / 'include/api.h').write_text('void narrow(u8 left, u8 right);\n')
        self.assertTrue(next(r for r in self.evidence() if r['symbol'] == 'narrow')['conflict'])

    def test_comments_locals_complex_signatures_and_unknown(self):
        (self.root / 'src/other.c').write_text('/* void missing(int x); */\nvoid outer(void) {\nvoid missing(int x);\n}\nvoid missing(void (*cb)(int));\n')
        rows = b.rich_evidence('tu/f', 'void f(void) { missing(); }', '')
        self.assertIn('UNKNOWN', rows[0]['text'])

    def render(self, **kwargs):
        with patch.object(b, 'compact_asm', return_value='glabel f\n  jal ef_gr_set'), patch.object(b, 'twin_c', return_value=None):
            return b.bundle('tu/f', self.draft, score_draft=False, **kwargs)

    def test_opt_in_and_missing_example(self):
        self.assertNotIn('source signature evidence', self.render())
        report = {}
        text = self.render(context='rich', evidence=report)
        self.assertIn('source signature evidence', text)
        self.assertIn('no matched twin/look-alike', json.dumps(report))
        self.assertEqual(report['chars'], len(text))

    def test_required_evidence_never_sliced(self):
        for mode in ('baseline', 'rich'):
            report = {}
            with self.assertRaises(b.BundleTooLarge):
                self.render(context=mode, max_chars=100, evidence=report)
            self.assertIn('ineligible', report)

    def test_optional_large_type_is_omitted_whole(self):
        (self.root / 'include/types.h').write_text('typedef struct PLW {\n' + 's32 field;\n' * 1000 + '} PLW;')
        report = {}
        text = self.render(context='rich', max_chars=1500, evidence=report)
        self.assertNotIn('typedef struct PLW', text)
        self.assertTrue(any(r['symbol'] == 'PLW' and 'budget' in r['reason'] for r in report['omitted']))
        self.assertLessEqual(len(text), 1500)

    def test_twin_complete_with_braces_in_literals_and_comments(self):
        import match_twins
        (self.root / 'src/other.c').write_text('void g(void) {\n/* } */\nconst char *s = "}";\n' + ' x++;\n' * 400 + '}\n')
        rows = [('tu/f', 4, 'same', 'shape'), ('other/g', 4, 'same', 'shape')]
        with patch.object(match_twins, 'scan', return_value=rows), patch.object(match_twins, 'unmatched', return_value={'tu/f'}):
            omissions = []
            self.assertIsNone(b.twin_c('tu/f', omissions=omissions))
            self.assertTrue(omissions)
            twin = b.twin_c('tu/f', max_chars=None)
            self.assertTrue(twin[2].endswith('}'))
            self.assertEqual(twin[2].count('x++;'), 400)

    def test_unprototyped_declaration_is_not_a_conflicting_zero_arg_signature(self):
        (self.root / 'src/other.c').write_text('void ef_gr_set();\n')
        ef = next(r for r in self.evidence() if r['symbol'] == 'ef_gr_set')
        self.assertFalse(ef['conflict'])
        self.assertIn('unprototyped/unspecified', ef['text'])

    def test_oversized_example_is_omitted_not_sliced(self):
        report = {}
        with patch.object(b, 'compact_asm', return_value='glabel f'), patch.object(b, 'twin_c', return_value=('exact twin', 'other/g', 'void g(void) {' + 'x++;' * 1000 + '}')):
            text = b.bundle('tu/f', self.draft, score_draft=False, max_chars=1000, evidence=report)
        self.assertNotIn('void g', text)
        self.assertEqual(report['omitted'][0]['symbol'], 'other/g')

    def test_conditional_conflict_is_visible(self):
        (self.root / 'include/api.h').write_text('#ifdef OTHER\nvoid narrow(u16 x, u8 y);\n#endif\n')
        entry = next(r for r in self.evidence() if r['symbol'] == 'narrow')
        self.assertTrue(entry['conflict'])
        self.assertIn('may be conditional', entry['text'])

    def test_no_dispatch_on_oversized_required_evidence(self):
        token = b.PROMPT_CONTEXT.set('rich')
        self.addCleanup(b.PROMPT_CONTEXT.reset, token)
        self.draft.write_text('void f(void) {\n' + 'x++;\n' * 3000 + '}')
        with patch.object(b, 'compact_asm', return_value='glabel f'), patch.object(b, 'diff', return_value=('f: 2 diff lines', [], False)):
            calls = []
            with self.assertRaises(b.BundleTooLarge):
                d.attempt_loop('tu/f', lambda *a: calls.append(a), scratch=self.root / 'attempt', draft=self.draft)
            self.assertEqual(calls, [])

    def test_large_scored_reply_is_retained_without_partial_redispatch(self):
        token = b.PROMPT_CONTEXT.set('rich')
        self.addCleanup(b.PROMPT_CONTEXT.reset, token)
        for score in (0, 1):
            with self.subTest(score=score), patch.object(b, 'compact_asm', return_value='glabel f'), patch.object(b, 'twin_c', return_value=None), patch.object(b, 'diff', side_effect=[('f: 2 diff lines', [], False), ('f: MATCH' if score == 0 else 'f: 1 diff lines', [], False)]):
                logs = []
                reply = '```c\nvoid f(void) {\n' + 'x++;\n' * 2000 + '}\n```'
                result = d.attempt_loop('tu/f', lambda *a: (reply, {}), attempts=1, scratch=self.root / str(score), draft=self.draft, log=logs.append)
                self.assertEqual(result[0], score)
                self.assertEqual(logs[0]['score'], score)
                self.assertTrue(result[1].is_file())

    def test_retry_reserves_space_for_complete_feedback(self):
        token = b.PROMPT_CONTEXT.set('rich')
        self.addCleanup(b.PROMPT_CONTEXT.reset, token)
        prompts, reports = [], []
        real_bundle = b.bundle
        def build(*args, **kwargs):
            reports.append(kwargs.get('max_chars'))
            return real_bundle(*args, **kwargs)
        def backend(prompt, system):
            prompts.append(prompt)
            return 'not C', {}
        with patch.object(d, 'bundle', side_effect=build), patch.object(b, 'compact_asm', return_value='glabel f'), patch.object(b, 'twin_c', return_value=None), patch.object(b, 'diff', return_value=('f: 2 diff lines', [], False)):
            d.attempt_loop('tu/f', backend, attempts=2, scratch=self.root / 'attempt', draft=self.draft)
        self.assertEqual(len(prompts), 2)
        self.assertIn('Previous attempt', prompts[1])
        self.assertLessEqual(max(map(len, prompts)), 8000)
        self.assertLess(reports[1], 8000)

    def test_daemon_records_selected_context_and_provenance(self):
        token = b.PROMPT_CONTEXT.set('rich')
        self.addCleanup(b.PROMPT_CONTEXT.reset, token)
        logs = []
        with patch.object(b, 'compact_asm', return_value='glabel f\n  jal ef_gr_set'), patch.object(b, 'twin_c', return_value=None), patch.object(b, 'diff', return_value=('f: 2 diff lines', [], False)):
            d.attempt_loop('tu/f', lambda *a: ('no C', {}), attempts=1, scratch=self.root / 'attempt', draft=self.draft, log=logs.append)
        self.assertEqual(logs[0]['prompt_evidence']['mode'], 'rich')
        self.assertIn('ef_gr_set', json.dumps(logs[0]['prompt_evidence']['included']))



class TrimTypedefTests(unittest.TestCase):
    """R95: large typedefs become referenced-member excerpts; nothing is invented."""
    CODE = """typedef struct PLW {
    /* @fields PLW size=0x20 */
    /* 0x000 */ s8 unk_000;
    /* 0x001 */ s8 step;
    /* 0x002 */ s8 unk_002[0x6];
    /* 0x008 */ union {
        s32 pos_fx_x;
        struct {
            /* 0x008 */ s16 pos_x_frac;
            /* 0x00A */ s16 pos_x;
        };
    };
    /* 0x00C */ s16 timer;
    /* 0x00E */ s8 unk_00E[0x12];
} PLW;"""

    def test_offsets_from_draft_and_asm_skip_stack(self):
        asm = 'lh $v1, 0x4AA($s0)\nsq $ra, 0x10($sp)\n'
        self.assertEqual(b.referenced_offsets('M2C_FIELD(wk, s8 *, 0x495)', asm), {0x495, 0x4AA})

    def test_keeps_named_and_offset_covered_members(self):
        text, kept, total = b.trim_typedef(self.CODE, 'wk->step = 1;', {0x004, 0x00A})
        self.assertEqual((kept, total), (3, 6))
        self.assertIn('s8 step;', text)                 # by name
        self.assertIn('unk_002[0x6]', text)             # 0x004 inside [0x002, 0x008)
        self.assertIn('s16 pos_x;', text)               # whole union kept for 0x00A
        self.assertNotIn('timer', text)
        self.assertIn('2 unreferenced member(s) omitted', text)  # unk_00E and timer at the end
        self.assertTrue(text.rstrip().endswith('} PLW;'))

    def test_no_references_keeps_frame_only(self):
        text, kept, total = b.trim_typedef(self.CODE, '', set())
        self.assertEqual((kept, total), (0, 6))
        self.assertIn('6 unreferenced member(s) omitted', text)


class SiblingAndDeclsTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        (self.root / 'src').mkdir()
        (self.root / 'asm/nonmatchings/tu').mkdir(parents=True)
        self.patch = patch.object(b, 'ROOT', self.root)
        self.patch.start()
        self.addCleanup(self.patch.stop)

    def test_tu_top_decls_and_sibling_injection(self):
        src_tu = """#include "common.h"
#include "plw.h"
typedef struct LocalFoo { int a; } LocalFoo;
extern int foo_table[];
void helper1(void);

void sibling_fn(void) {
    helper1();
    foo_table[0] = 1;
}

void other_fn(void) {
    int x = 2;
}
"""
        (self.root / 'src/tu.c').write_text(src_tu)
        decls = b.tu_top_decls('tu', root=self.root)
        self.assertIn('typedef struct LocalFoo { int a; } LocalFoo;', decls)
        self.assertIn('extern int foo_table[];', decls)
        self.assertNotIn('#include "common.h"', decls)

        asm = 'glabel target_fn\n  jal helper1\n  lui v0, foo_table\n'
        sibs = b.tu_siblings('tu/target_fn', asm, max_siblings=2, root=self.root)
        self.assertTrue(len(sibs) >= 1)
        self.assertEqual(sibs[0][0], 'sibling_fn')
        self.assertIn('foo_table[0] = 1;', sibs[0][1])


if __name__ == '__main__':
    unittest.main()
