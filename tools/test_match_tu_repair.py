#!/usr/bin/env python3
"""R197: TU-context draft repair rules (redeclared/retype, call arity, implicit conversions) and the DB store path."""
import sqlite3
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_tu_repair as R


def mw(line, code, *msg):
    return ('### mwccps2.exe Compiler:\n#    File: x.c\n# ----\n'
            f'#   {line:>5}: {code}\n#   Error:   ^\n' + ''.join(f'#   {m}\n' for m in msg))


TU = ('#include "common.h"\n'
      'extern struct SYS *Sys;\n'
      'extern struct PALW PalWork[];\n'
      'extern s32 rnd_tbl;\n'
      's32 flMemcpy(s32, s32, s32, s32);\n'
      'void disp(s8 *p, s32 n);\n'
      'INCLUDE_ASM("asm/nonmatchings/t", f);\n'
      'extern u8 later_tbl[];\n')


class ParseTests(unittest.TestCase):
    def test_parse_errors(self):
        out = mw(77, 'work = PalWork;', "illegal implicit conversion from 'unsigned char[]' to", "'struct  *'")
        out += mw(80, 'x = 1;', "identifier 'Sys' redeclared")
        errs = R.parse_errors(out + '\nErrors caused tool to abort.\ncompile')
        self.assertEqual([e['line'] for e in errs], [77, 80])
        self.assertEqual(errs[0]['code'], 'work = PalWork;')
        self.assertIn("from 'unsigned char[]' to 'struct  *'", errs[0]['msg'])

    def test_c_type(self):
        self.assertEqual(R.c_type('unsigned char *'), 'u8 *')
        self.assertEqual(R.c_type('struct PLW *'), 'PLW *')
        self.assertEqual(R.c_type('int'), 's32')
        self.assertEqual(R.c_type('struct SYS *'), 'struct SYS *')
        self.assertIsNone(R.c_type('struct  *'))       # anonymous struct: no spelling
        self.assertIsNone(R.c_type('unsigned char[]'))

    def test_draft_decls(self):
        d = R.draft_decls('extern u8 PalWork[];\nextern u8 *Sys;\nextern s16 rnd_tbl;\ns32 g(s32);\nvoid f() {\n}\n', 'f')
        self.assertEqual({k: v[:2] for k, v in d.items()},
                         {'PalWork': ('u8', 'array'), 'Sys': ('u8 *', 'pointer'), 'rnd_tbl': ('s16', 'scalar')})


class RetypeTests(unittest.TestCase):
    def test_array(self):
        t = 'extern u8 PalWork[];\nvoid f(s32 i) {\n    p = &PalWork + i;\n    q = PalWork[i];\n    r = &PalWork[2];\n}\n'
        got = R.retype(t, 'f', 'PalWork', 'u8', 'array')
        self.assertNotIn('extern u8 PalWork', got)
        self.assertIn('p = ((u8 *)&PalWork) + i;', got)
        self.assertIn('q = ((u8 *)&PalWork)[i];', got)
        self.assertIn('r = &((u8 *)&PalWork)[2];', got)
        self.assertIsNone(R.retype(got, 'f', 'PalWork', 'u8', 'array'))  # never twice

    def test_multidimensional_array(self):
        t = 'extern f32 tbl[17][4];\nvoid f(s32 i) {\n    x = tbl[i][1];\n    p = &tbl[0][2] + i;\n}\n'
        self.assertEqual(R.draft_decls(t, 'f')['tbl'][:2], ('f32 (*)[4]', 'array'))
        got = R.retype(t, 'f', 'tbl', 'f32 (*)[4]', 'array')
        self.assertIn('x = ((f32 (*)[4])&tbl)[i][1];', got)
        self.assertIn('p = &((f32 (*)[4])&tbl)[0][2] + i;', got)

    def test_pointer_lvalue_and_binary_and(self):
        t = 'extern u8 *Sys;\nvoid f(s32 m) {\n    Sys = Sys + 4;\n    m = m & Sys[1];\n}\n'
        got = R.retype(t, 'f', 'Sys', 'u8 *', 'pointer')
        self.assertIn('(*((u8 * *)&Sys)) = (*((u8 * *)&Sys)) + 4;', got)
        self.assertIn('m = m & (*((u8 * *)&Sys))[1];', got)

    def test_tu_decl_and_types(self):
        slot = TU.index('INCLUDE_ASM')
        self.assertEqual(R.tu_decl(TU, 'Sys', slot)[2:], ('struct SYS *', 'pointer'))
        later = R.tu_decl(TU, 'later_tbl', slot)
        self.assertGreater(later[0], slot)
        self.assertEqual(later[1], 'extern u8 later_tbl[];')
        self.assertTrue(R.same_type('u8', 'array', later))
        self.assertFalse(R.same_type('u8 *', 'pointer', R.tu_decl(TU, 'Sys', slot)))
        hidden = 'INCLUDE_ASM("a", f);\ntypedef struct { s32 a; } Ent;\nextern Ent tbl[];\n'
        self.assertIsNone(R.tu_decl(hidden, 'tbl', 0)[1])  # its type is defined after the slot: splice hoist


class RoundTests(unittest.TestCase):
    def round(self, draft, out):
        return R.repair_round(draft, 't', 'f', out, TU, set())

    def test_redeclared_variable_is_retyped(self):
        draft = 'extern u8 *Sys;\nvoid f() {\n    Sys[3] = 0;\n}\n'
        new, rules, _ = self.round(draft, mw(9, 'extern u8 *Sys;', "identifier 'Sys' redeclared",
                                             "was declared as: 'struct SYS *'", "now declared as: 'unsigned char *'"))
        self.assertEqual(rules, ['retype'])
        self.assertIn('(*((u8 * *)&Sys))[3] = 0;', new)

    def test_redeclared_after_slot_copies_tu_decl(self):
        draft = 'extern s8 later_tbl[];\nvoid f() {\n    later_tbl[1] = 0;\n}\n'
        new, rules, _ = self.round(draft, mw(9, 'x', "identifier 'later_tbl' redeclared"))
        self.assertEqual(rules, ['retype'])
        self.assertIn('extern u8 later_tbl[];\nvoid f()', new)
        self.assertIn('((s8 *)&later_tbl)[1] = 0;', new)

    def test_redeclared_prototype_dropped(self):
        draft = 'void disp(void *, s32);\nvoid f() {\n    disp(0, 1);\n}\n'
        new, rules, _ = self.round(draft, mw(9, 'x', "identifier 'disp' redeclared"))
        self.assertEqual(rules, ['drop-proto'])
        self.assertNotIn('void disp(void *', new)

    def test_illegal_type_retypes_named_symbol(self):
        draft = 'extern u8 PalWork[];\nvoid f(s32 n) {\n    p = &PalWork + n * 8;\n}\n'
        new, rules, _ = self.round(draft, mw(70, 'p = &PalWork + n * 8;', 'illegal type'))
        self.assertEqual(rules, ['retype'])
        self.assertIn('p = ((u8 *)&PalWork) + n * 8;', new)

    def test_same_type_is_not_retyped(self):
        draft = 'extern u8 later_tbl[];\nvoid f() {\n    disp(later_tbl + 1, 2);\n}\n'
        out = mw(9, 'disp(later_tbl + 1, 2);', "illegal implicit conversion from 'unsigned char *' to", "'signed char *'")
        new, rules, _ = self.round(draft, out)
        self.assertEqual(rules, ['convert'])  # cast to the TU parameter type instead
        self.assertIn('disp((s8 *)(later_tbl + 1), 2);', new)

    def test_conversion_with_missing_argument(self):
        draft = 'void f(PLW *arg0) {\n    disp(M2C_FIELD(arg0, s32 *, 0xA0));\n}\n'
        out = mw(9, 'disp(M2C_FIELD(arg0, s32 *, 0xA0));', "illegal implicit conversion from 'int' to", "'signed char *'")
        new, rules, _ = self.round(draft, out)
        self.assertEqual(rules, ['convert'])
        self.assertIn('disp((s8 *)(M2C_FIELD(arg0, s32 *, 0xA0)), 0);', new)

    def test_anonymous_union_symbol_is_retyped(self):
        tu = 'extern union { s8 b[0x20]; struct { s8 u[0x1c]; s16 v; } f; } cew;\n' + TU
        draft = 'extern u8 cew[];\nvoid f() {\n    p = (s8 *)(cew) + 0xC;\n}\n'
        out = mw(9, 'p = (s8 *)(cew) + 0xC;', "illegal explicit conversion from 'union ' to", "'signed char *'")
        new, rules, _ = R.repair_round(draft, 't', 'f', out, tu, set())
        self.assertEqual(rules, ['retype'])
        self.assertIn('p = (s8 *)(((u8 *)&cew)) + 0xC;', new)

    def test_callee_arity(self):
        draft = 'void f() {\n    flMemcpy(1, 2, 3);\n}\n'
        out = mw(9, 'x', "function call 'flMemcpy(int, int, int)' does not match", "'flMemcpy(int, int, int, int)'")
        new, rules, _ = self.round(draft, out)
        self.assertEqual(rules, ['arity'])
        self.assertIn('flMemcpy(1, 2, 3, 0);', new)

    def test_own_signature_noted_and_marked_unprototyped(self):
        draft = 'void f(void *a, s32 *b) {\n}\n'
        out = mw(9, 'f(p);', "function call 'f(void *)' does not match", "'f(void *, int *)'")
        new, rules, notes = self.round(draft, out)
        self.assertEqual(rules, ['unproto'])  # R201: no src edit; the splice keeps the TU declaration unprototyped
        self.assertIn('src callers', notes[0])

    def test_tu_caller_clash_adds_unprototyped_marker(self):
        draft = 's32 f(PLW *wk) {\n    return 0;\n}\n'
        out = mw(9, 'f();', "function call 'f()' does not match", "'f(struct PLW *)'")
        new, rules, _ = self.round(draft, out)
        self.assertEqual(rules, ['unproto'])
        self.assertTrue(new.startswith('/* splice: unprototyped */\n'))
        narrow = 's32 f(s8 n) {\n    return n;\n}\n'
        out = mw(9, 'f();', "function call 'f()' does not match", "'f(signed char)'")
        new, rules, notes = self.round(narrow, out)
        self.assertEqual((new, rules), (narrow, []))
        self.assertTrue(any('narrow' in n for n in notes))

    def test_type_defined_after_slot_adds_hoist_marker(self):
        tu = TU + 'typedef struct { f32 x; } Fad;\nextern Fad fad_tbl[];\n'
        draft = 'extern u8 fad_tbl[];\nvoid f() {\n    fad_tbl[1] = 0;\n}\n'
        new, rules, _ = R.repair_round(draft, 't', 'f', mw(9, 'x', "identifier 'fad_tbl' redeclared"), tu, set())
        self.assertEqual(rules, ['retype'])
        self.assertTrue(new.startswith('/* splice: hoist fad_tbl */\n'))
        self.assertIn('((u8 *)&fad_tbl)[1] = 0;', new)

    def test_tu_signature_from_tu_prototype(self):
        src = 'M2C_UNK load_sub(s8, s32);\ns32 at_sub(PLW *, ATKBOX *);\nvoid mv03(s32, s32);\n'
        got = R.tu_signature('/* splice: unprototyped */\nvoid load_sub(s32 arg0) {\n    x(arg0);\n}\n', 'load_sub', src,
                             need_ret=False)
        self.assertEqual(got, 'void load_sub(s8 arg0, s32 unused_a1) {\n    x(arg0);\n}\n')  # marker dropped
        got = R.tu_signature('void at_sub(PLW *wk) {\n}\n', 'at_sub', src)
        self.assertTrue(got.startswith('s32 at_sub(PLW *wk, ATKBOX *unused_a1) {'))  # callers use the value
        self.assertIsNone(R.tu_signature('void mv03(void *a, s8 b, s8 c) {\n    c;\n}\n', 'mv03', src))  # c is used
        self.assertIsNone(R.tu_signature('void none(s32 a) {\n}\n', 'none', src))

    def test_error_outside_draft_marks_unprototyped(self):
        draft = 'void f(PLW *wk) {\n}\n'
        out = mw(300, 'judge_mark_add(atk, f(atk));', "cannot pass 'void' or 'function' parameter")
        new, rules, notes = self.round(draft, out)
        self.assertEqual(rules, ['unproto'])
        self.assertTrue(any('outside the draft' in n for n in notes))

    def test_assignment_and_return_conversion(self):
        draft = 'u8 *f(s32 np) {\n    u8 *base;\n    base = np;\n    return np;\n}\n'
        out = mw(9, 'base = np;', "illegal implicit conversion from 'int' to", "'unsigned char *'")
        new, rules, _ = self.round(draft, out)
        self.assertEqual(rules, ['convert'])
        self.assertIn('base = (u8 *) np;', new)
        out = mw(9, 'return np;', "illegal implicit conversion from 'int' to", "'unsigned char *'")
        new, _, _ = self.round(new, out)
        self.assertIn('return (u8 *) np;', new)


class LoopAndStoreTests(unittest.TestCase):
    def test_repair_loop(self):
        outs = iter([(None, mw(9, 'x', "function call 'flMemcpy(int)' does not match", "'flMemcpy(int, int, int, int)'")),
                     (7, '')])
        r = R.repair('t/f', 'void f() {\n    flMemcpy(1);\n}\n', compile_fn=lambda t: next(outs), src=TU)
        self.assertEqual((r['status'], r['diff'], r['rules']), ('compiles', 7, ['arity']))
        self.assertIn('flMemcpy(1, 0, 0, 0);', r['text'])

    def test_store_replaces_only_failing_text(self):
        import match_db
        with tempfile.TemporaryDirectory() as d:
            db = Path(d) / 'm.db'
            con = match_db.connect(db)
            con.execute("INSERT INTO targets(target, tu, fn, status, best_diff, best_draft_text, best_draft_sha,"
                        " history_json, updated_at) VALUES ('t/f', 't', 'f', 'available', 5, 'old', ?, '[]', 'x')",
                        (match_db.sha('old'),))
            con.close()
            res = dict(diff=40, text='new', rules=['arity'])
            self.assertEqual(R.store('t/f', res, 'other text', db), 'kept')   # stored draft not the one verified
            self.assertEqual(R.store('t/f', res, 'old', db), 'replaced')
            self.assertEqual(R.store('t/f', dict(res, diff=3, text='newer'), 'x', db), 'offered')  # lower diff wins
            row = sqlite3.connect(db).execute('SELECT best_diff, best_draft_text FROM targets').fetchone()
            self.assertEqual(row, (3, 'newer'))


class RedraftTests(unittest.TestCase):
    def test_tu_types_keeps_type_blocks_in_order(self):
        src = ('#include "common.h"\n/* typedef struct { int no; } Commented; */\n'
               'typedef struct {\n    f32 x, y, z;\n    struct { s8 a; } in;\n} V3f;\n'
               'struct stage_v3 { f32 x, y, z; };\ntypedef V3f Vec;\n'
               'struct stage_v3 *get_v3(void) {\n    return 0;\n}\nenum { A, B };\nextern struct { s8 p[2]; } Rw;\n')
        got = R.tu_types(src)
        self.assertNotIn('Commented', got)
        self.assertNotIn('get_v3', got)
        self.assertNotIn('Rw', got)
        self.assertLess(got.index('} V3f;'), got.index('struct stage_v3 {'))
        self.assertLess(got.index('struct stage_v3 {'), got.index('typedef V3f Vec;'))
        self.assertIn('enum { A, B };', got)

    def test_r207_declare_undefined(self):
        text = ('void f(s32 arg0) {\n    f32 sp98;\n    s32 sp80;\n    s32 temp_v1;\n\n'
                '    sp98 = sp118;\n    temp_v1 = (arg0 * 4) + sp;\n    var_s0 = saved_reg_s0;\n}\n')
        out = R.declare_undefined(text, 'f', ['sp118', 'sp', 'saved_reg_s0', 'var_s0', 'flRoundOff'])
        self.assertIn('    f32 sp118;\n', out)                       # typed like sp98
        self.assertIn('temp_v1 = (arg0 * 4) + ((u8 *)&sp80 - 0x80);', out)
        self.assertIn('    s32 saved_reg_s0;\n', out)
        self.assertIn('    s32 var_s0;\n', out)
        self.assertNotIn('flRoundOff;', out)                         # not an m2c name: left for other rules
        self.assertIsNone(R.declare_undefined(out, 'f', ['sp118']))

    def test_r209_deref_scalar(self):
        self.assertEqual(R.unary_derefs('*uninit_t3 = *uninit_t2 * k;'), ['uninit_t3', 'uninit_t2'])
        self.assertEqual(R.unary_derefs('x = a * b + (c) * d;'), [])
        text = ('#include "common.h"\nextern s32 r_ptr0;\nextern s32 counted;\nvoid f(void) {\n    s32 uninit_t2;\n'
                '    s32 uninit_t3;\n\n    *uninit_t3 = *uninit_t2;\n    *w = *r_ptr0;\n}\n')
        src = 'extern s32 counted;\nINCLUDE_ASM("asm/nonmatchings/tu", f);\n'
        out = R.deref_scalar(text, 'f', ['*uninit_t3 = *uninit_t2;', '*w = *r_ptr0;', '*counted;'], src, 40)
        self.assertIn('    s32 *uninit_t2;\n    s32 *uninit_t3;\n', out)
        self.assertIn('extern s32 *r_ptr0;', out)
        self.assertIn('extern s32 counted;', out)  # the TU declares it: its type wins (retype rules)

    def test_r209_foreign_case_for_later_switch(self):
        text = ('void f(s32 a, s32 b) {\n    switch (a) {                  /* switch 1 */\n'
                '    case 0:                       /* switch 1 */\n'
                '    default:                      /* switch 2 */\n        g();\n        break;\n'
                '    case 1:                       /* switch 1 */\n'
                '        switch (b) {              /* switch 2 */\n        case 0:                   /* switch 2 */\n'
                '            break;\n        }\n    }\n}\n')
        out = R.foreign_cases(text)
        self.assertIn('\nsw2_case_default: ;\n        g();', out)
        self.assertIn('/* switch 2 */\n        default: goto sw2_case_default;\n', out)

    def test_r209_tu_struct_from_block_scope(self):
        src = ('INCLUDE_ASM("asm/nonmatchings/tu", f);\nvoid g(void) {\n    struct ge_vec4 { f32 x,y,z,w; };\n}\n')
        text = '#include "common.h"\nvoid f(struct ge_vec4 *v) {\n    v->y = 0;\n}\n'
        out = mw(3, '    v->y = 0;', "illegal use of incomplete struct/union/class 'struct ge_vec4'")
        new, rules, _ = R.repair_round(text, 'tu', 'f', out, src, set())
        self.assertIn('tu-struct', rules)
        self.assertIn('struct ge_vec4_f { f32 x,y,z,w; };\nvoid f(struct ge_vec4_f *v) {', new)

    def test_r209_default_labels_after_the_switches(self):
        text = ('void f(s32 a) {\n    switch (a) {                  /* switch 1 */\n'
                '    case 0:                       /* switch 1 */\n        return;\n    }\n'
                'default:                          /* switch 1 */\n    g();\n}\n')
        out = R.foreign_cases(text)
        self.assertIn('/* switch 1 */\n    default: goto sw1_case_default;\n', out)
        self.assertIn('\nsw1_case_default: ;\n    g();', out)

    def test_r208_forward_declares_later_tu_function(self):
        src = ('#include "common.h"\nINCLUDE_ASM("asm/nonmatchings/tu", f);\n'
               'static void cursor5_mv(PLW *wk) {\n}\n')
        text = '#include "common.h"\nvoid f(void) {\n    tk_eff_set(0, cursor5_mv);\n}\n'
        out = mw(3, '    tk_eff_set(0, cursor5_mv);', "undefined identifier 'cursor5_mv'")
        new, rules, _ = R.repair_round(text, 'tu', 'f', out, src, set())
        self.assertIn('forward-decl', rules)
        self.assertIn('static void cursor5_mv(PLW *wk);\nvoid f(void) {', new)

    def test_r207_foreign_case_label(self):
        text = ('void f(s32 a, s32 b) {\n    switch (a) {                  /* switch 1; irregular */\n'
                '    case 0:                       /* switch 1 */\n        b = 1;\n'
                '        switch (b) {              /* switch 2 */\n        case 3:                   /* switch 2 */\n'
                '            break;\n        case 0x3:                 /* switch 1 */\n            g();\n'
                '        }\n    }\n}\n')
        out = R.foreign_cases(text)
        self.assertIn('/* switch 1; irregular */\n    case 0x3: goto sw1_case_0x3;\n', out)
        self.assertIn('\nsw1_case_0x3: ;\n            g();', out)
        self.assertIn('case 3:                   /* switch 2 */', out)
        self.assertIsNone(R.foreign_cases(out))

    def test_redraft_replaces_only_verified_failing_drafts(self):
        self.assertTrue(R.verified_failing({'status': 'manual', 'error': 'x', 'kind': 'redeclared'}))
        self.assertFalse(R.verified_failing({'status': 'already-compiles'}))
        self.assertFalse(R.verified_failing({'status': 'manual', 'kind': 'no-draft'}))
        self.assertFalse(R.verified_failing(None))

    def test_redraft_targets(self):
        import argparse
        live, have = {'a/f', 'a/g', 'b/h', 'b/k'}, {'a/f': (5, 'x'), 'b/h': (9, 'y')}
        results = {'a/f': {'status': 'manual'}, 'b/h': {'status': 'compiles'}, 'gone/x': {'status': 'manual'}}
        ns = lambda **k: argparse.Namespace(**dict(dict(target=None, no_draft=False), **k))  # noqa: E731
        self.assertEqual(R.redraft_targets(ns(), results, live, have), ['a/f'])
        self.assertEqual(R.redraft_targets(ns(no_draft=True), results, live, have), ['a/g', 'b/k'])
        self.assertEqual(R.redraft_targets(ns(target=['b/k', 'gone/x']), results, live, have), ['b/k'])


VIEW_TU = ('#include "common.h"\n'
           'typedef struct PW {\n    /* 0x00 */ s8 unk_00;\n    /* 0x01 */ u8 unk_01;\n    /* 0x02 */ s16 unk_02;\n'
           '    /* 0x04 */ s32 unk_04;\n    /* 0x08 */ s16 unk_08[4];\n} PW;\n'
           'extern PW Pw;\n'
           'typedef struct { f32 x, y, z, w; } Fad;\n'
           'extern Fad fad_tbl[];\n'
           'extern void *ptr_tbl[];\n'
           'INCLUDE_ASM("asm/nonmatchings/t", f);\n')


class ViewTests(unittest.TestCase):
    """R240: constant offsets into struct-typed TU globals become field accesses (%lo(X+N), not a base register)."""

    def view(self, name):
        return R.view_of(VIEW_TU, name, R.tu_decl(VIEW_TU, name, VIEW_TU.index('INCLUDE_ASM')))

    def test_layout_offsets(self):
        v = self.view('Pw')
        self.assertEqual([(m[0], m[1], m[4]) for m in v['members']],
                         [(0, 'unk_00', None), (1, 'unk_01', None), (2, 'unk_02', None), (4, 'unk_04', None),
                          (8, 'unk_08', 4)])
        self.assertEqual(v['size'], 0x10)
        lay = R.parse_members('', 'struct', 's8 a; s32 b; s16 c[3];')  # natural alignment pads a to 4
        self.assertEqual([m[0] for m in lay['members']], [0, 4, 8])
        self.assertEqual(lay['size'], 16)
        self.assertIsNone(R.parse_members('', 'struct', 'u32 a : 3;'))  # bitfield: no layout

    def test_scalar_field(self):
        got = R.view_rewrite('{\n    a = Pw[0];\n    b = M2C_FIELD(Pw, s16 *, 2);\n    c = *(s32 *)(Pw + 4);\n}',
                             'Pw', 's8', 'array', self.view('Pw'))
        self.assertIn('a = Pw.unk_00;', got)
        self.assertIn('b = Pw.unk_02;', got)
        self.assertIn('c = Pw.unk_04;', got)

    def test_array_field_and_signedness(self):
        got = R.view_rewrite('{\n    a = *(s16 *)(Pw + 0xC);\n    b = Pw[1];\n    p = &Pw[1];\n}',
                             'Pw', 's8', 'array', self.view('Pw'))
        self.assertIn('a = Pw.unk_08[2];', got)
        self.assertIn('b = (*(s8 *)&Pw.unk_01);', got)  # u8 member read as the draft's s8: same width, own type
        self.assertIn('p = &(*(s8 *)&Pw.unk_01);', got)

    def test_variable_index_keeps_cast(self):
        got = R.view_rewrite('{\n    a = Pw[i];\n    q = Pw + i;\n}', 'Pw', 's8', 'array', self.view('Pw'))
        self.assertIn('a = ((s8 *)&Pw)[i];', got)
        self.assertIn('q = ((s8 *)&Pw) + i;', got)

    def test_struct_array_strides(self):
        v = self.view('fad_tbl')
        got = R.view_rewrite('{\n    a = M2C_FIELD((void *)fad_tbl, f32 *, 0x34);\n    b = *(f32 *)(fad_tbl + i * 0x10 + 8);\n'
                             '    c = ((f32 *)(fad_tbl + 4))[i * 4];\n    d = *(f32 *)(fad_tbl + i * 8);\n'
                             '    p = (u8 *)fad_tbl + 0x20;\n}', 'fad_tbl', 'u8', 'array', v)
        self.assertIn('a = fad_tbl[3].y;', got)
        self.assertIn('b = fad_tbl[i].z;', got)
        self.assertIn('c = fad_tbl[i].y;', got)
        self.assertIn('d = *(f32 *)(((u8 *)&fad_tbl) + i * 8);', got)  # stride 8 does not divide 0x10: byte view
        self.assertIn('p = ((u8 *)&fad_tbl[2]);', got)

    def test_pointer_array(self):
        got = R.view_rewrite('{\n    a = *(s32 *)(ptr_tbl + i * 4);\n}', 'ptr_tbl', 'u8', 'array', self.view('ptr_tbl'))
        self.assertIn('a = (*(s32 *)&ptr_tbl[i]);', got)

    def test_builtin_tu_types_have_no_view(self):
        self.assertIsNone(R.view_of(TU, 'later_tbl', R.tu_decl(TU, 'later_tbl', 0)))
        self.assertIsNone(R.view_of(TU, 'rnd_tbl', R.tu_decl(TU, 'rnd_tbl', len(TU))))

    def test_minimal_keeps_byte_views(self):
        body = '{\n    a = M2C_FIELD(fad_tbl, f32 *, 4);\n    p = (u8 *)fad_tbl + 0x20;\n    b = *(f32 *)(fad_tbl + 0x24);\n}'
        got = R.view_rewrite(body, 'fad_tbl', 'u8', 'array', self.view('fad_tbl'), minimal=True)
        self.assertIn('a = M2C_FIELD(fad_tbl, f32 *, 4);', got)
        self.assertIn('p = (u8 *)fad_tbl + 0x20;', got)
        self.assertIn('b = fad_tbl[2].y;', got)  # uncasted: would scale by sizeof(Fad) once the draft extern goes

    def test_retype_round_uses_fields(self):
        draft = 'extern s8 Pw[];\nvoid f(s32 i) {\n    Pw[0] = 1;\n    y = Pw[4];\n    x = Pw[i];\n}\n'
        new, rules, _ = R.repair_round(draft, 't', 'f', mw(9, 'x', "identifier 'Pw' redeclared"), VIEW_TU, set())
        self.assertEqual(rules, ['retype'])
        self.assertIn('Pw.unk_00 = 1;', new)
        self.assertIn('y = ((s8 *)&Pw)[4];', new)  # a byte of an s32 member: no field of that width
        self.assertIn('x = ((s8 *)&Pw)[i];', new)
        self.assertNotIn('extern s8 Pw', new)


if __name__ == '__main__':
    unittest.main()
