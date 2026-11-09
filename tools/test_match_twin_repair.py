#!/usr/bin/env python3
"""Offline tests for tools/match_twin_repair.py on the two R100 shapes (no compiler)."""
import unittest
import match_twin_repair as tr

# 5-diff shape: pl2f/cmd_delta_air_ck Codex draft, twin pl10/cmd_kototuki_ck.
DUP_DRAFT = """s32 cmd_delta_air_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F8;
    if (cmd_214p_check((PLW *) arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, u8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            pl_sp_punch((PLW *) arg0, (s32 *) temp_s0);
            return 1;
        }
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
"""
DUP_FIXED = DUP_DRAFT.replace("u8 *, 0x1AF", "s8 *, 0x1AF").replace(
    "= M2C_FIELD(arg0, u8 *, 0x1B6)", "= (u8) M2C_FIELD(arg0, u8 *, 0x1B6)").replace(
    "        /* Duplicate return node #4. Try simplifying control flow for better match */\n        return 0;\n", "")

# 19-diff shape: m2c lost the call arguments; twin pl00/cmd_syoryu_ck.
TWIN_SRC = """s32 cmd_syoryu_ck(PLW *pl) {
    s32 temp_s0 = (s32) pl + 0x2C0;

    if (cmd_623p_check(pl, temp_s0) == 1) {
        if (pl_sp_ok_ck(pl) == 1) {
            pl_special_set(pl);
            M2C_FIELD(pl, s16 *, 0x200) = 0;
            M2C_FIELD(pl, u8 *, 0xA4) = (u8) M2C_FIELD(pl, u8 *, 0x1B6);
            M2C_FIELD(pl, s8 *, 0x1AF) = 1;
            pl_sp_punch(pl, temp_s0);
            return 1;
        }
    }
    return 0;
}
"""


class DupRet(unittest.TestCase):
    def test_drop_and_copy_types(self):
        dr = tr.drop_dup_ret(DUP_DRAFT)
        self.assertNotIn("Duplicate return", dr)
        self.assertEqual(tr.copy_access_types(dr, TWIN_SRC), DUP_FIXED)

    def test_ambiguous_offset_untouched(self):
        twin = "M2C_FIELD(pl, u8 *, 0x10) = 1; M2C_FIELD(pl, s8 *, 0x10) = 2;"
        self.assertEqual(tr.copy_access_types("M2C_FIELD(a, s16 *, 0x10) = 3;", twin),
                         "M2C_FIELD(a, s16 *, 0x10) = 3;")


class Transplant(unittest.TestCase):
    def test_lost_args_rebuilt_from_twin(self):
        maps = ({"cmd_623p_check": "cmd_236p_check", "pl_sp_punch": "pl_sp_kick"}, {0x2C0: 0x2C8, 0x200: 0x200})
        out = tr.transplant(TWIN_SRC, "cmd_syoryu_ck", "cmd_x_ck", maps, ("s32", "s32"),
                            {"pl_sp_kick": "PLW *, void *"})
        self.assertIn("s32 cmd_x_ck(s32 arg0) {", out)
        self.assertIn("(s32) (PLW *) arg0 + 0x2C8", out)
        self.assertIn("cmd_236p_check(((PLW *) arg0), temp_s0)", out)
        self.assertIn("pl_sp_kick((PLW *) arg0, (void *) temp_s0)", out)
        self.assertIn("return 0;", out)
        self.assertIn("0x1AF) = 1;", out)  # unmapped values keep
        self.assertNotIn("cmd_syoryu_ck", out)

    def test_same_type_param_renamed(self):
        out = tr.transplant(TWIN_SRC, "cmd_syoryu_ck", "f", ({}, {}), ("s32", "PLW *wk"))
        self.assertIn("pl_special_set(wk);", out)

    def test_param_count_mismatch(self):
        self.assertIsNone(tr.transplant(TWIN_SRC, "cmd_syoryu_ck", "f", ({}, {}), ("s32", "s32 a, s32 b")))

    def test_numbers_keep_format(self):
        self.assertEqual(tr.sub_numbers("x = 0x10 + 16 + 160;", {16: 32}), "x = 0x20 + 32 + 160;")

    def test_prototype(self):
        self.assertEqual(tr.prototype("s32 cmd_oniyaki_ck(s32);\n", "cmd_oniyaki_ck"), ("s32", "s32"))
        self.assertEqual(tr.prototype("extern void pl_sp_kick(PLW *s1, void *s0);\n", "pl_sp_kick"),
                         ("void", "PLW *s1, void *s0"))


    def test_callee_prototype_prefers_declaration_with_params(self):
        src = 'void pl_atck_nml();\nint x;\nvoid pl_atck_nml(s32, s32);\n'
        self.assertEqual(tr.callee_prototype(src, 'pl_atck_nml')[1], 's32, s32')

    def test_add_externs_copies_twin_declaration(self):
        code = tr.HDR + 'void f(PLW *wk) {\n    wk->timer = *(s16 *) tbl_b;\n}\n'
        out = tr.add_externs(code, {'tbl_a': 'tbl_b'}, 'extern u8 tbl_a[];\n', 'INCLUDE_ASM("x", f);\n')
        self.assertIn('extern u8 tbl_b[];\nvoid f', out)
        self.assertEqual(tr.add_externs(code, {'tbl_a': 'tbl_b'}, 'extern u8 tbl_a[];\n', 'extern u8 tbl_b[];\n'), code)


class NearTwins(unittest.TestCase):
    def test_edit_distance(self):
        import match_twins as mt
        self.assertEqual(mt.edit_distance(['lw', 'beqz', 'nop'], ['lw', 'beqz', 'nop']), 0)
        # branch polarity: beqz -> bnez
        self.assertEqual(mt.edit_distance(['lw', 'beqz', 'nop'], ['lw', 'bnez', 'nop']), 1)
        # load width: lb -> lbu
        self.assertEqual(mt.edit_distance(['lb', 'nop'], ['lbu', 'nop']), 1)
        # insertion / deletion
        self.assertEqual(mt.edit_distance(['lw', 'nop'], ['lw', 'addiu', 'nop']), 1)
        # edit distance > max_distance returns max_dist + 1
        self.assertGreater(mt.edit_distance(['lw'], ['sw', 'addiu', 'subu'], max_dist=2), 2)

    def test_align_operands(self):
        a = [('N', 1), ('S', 'foo'), ('N', 2)]
        b = [('N', 1), ('S', 'bar'), ('N', 10), ('N', 2)]  # extra N inserted
        pairs = tr.align_operands(a, b, max_skips=1)
        self.assertIsNotNone(pairs)
        self.assertEqual(len(pairs), 3)
        self.assertEqual(pairs[1], (('S', 'foo'), ('S', 'bar')))

    def test_align_operands_exceeds_max_skips(self):
        a = [('N', 1)]
        b = [('N', 1), ('N', 2), ('N', 3), ('N', 4)]
        self.assertIsNone(tr.align_operands(a, b, max_skips=1))


if __name__ == "__main__":
    unittest.main()
