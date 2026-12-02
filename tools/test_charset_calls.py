"""TD-055: charset_calls.resolve_at on synthetic instruction sequences (no disc bytes)."""
import os
import unittest
from pathlib import Path

import charset_calls as cc


def seq(*rows):
    return [("LABEL", r[1:]) if r.startswith(":") else tuple(r.split(" ", 1)) if " " in r else (r, "") for r in rows]


def at_jal(s, n=1):
    return [k for k, (op, _) in enumerate(s) if op == "jal"][n - 1]


class ResolveAt(unittest.TestCase):
    def test_straight_line_constant(self):
        s = seq("addiu $a2, $zero, 0x5", "jal pl_char_set", "nop")
        self.assertEqual(cc.resolve_at(s, at_jal(s), "a2", ()), frozenset({(5, 0)}))

    def test_delay_slot_counts(self):
        s = seq("addiu $a2, $zero, 0x5", "jal pl_char_set", "addiu $a2, $zero, 0x7")
        self.assertEqual(cc.resolve_at(s, at_jal(s), "a2", ()), frozenset({(7, 0)}))

    def test_branch_join_gives_both_paths(self):
        # taken: delay slot sets 1; fall-through: delay slot then 2
        s = seq("beq $v0, $zero, .L1", "addiu $a2, $zero, 0x1", "addiu $a2, $zero, 0x2",
                ":.L1", "jal pl_char_set", "nop")
        self.assertEqual(cc.resolve_at(s, at_jal(s), "a2", ()), frozenset({(1, 0), (2, 0)}))

    def test_dead_code_after_unconditional_branch(self):
        # D61, Ken pl01_spb0: `b; delay; addiu $a2 (unreachable); .L1: jal` -- the dead copy is no path
        # into .L1, so $a1 set before the branch chain stays known
        s = seq("addiu $a1, $zero, 0x2", "beqz $v1, .L1", "addiu $a2, $zero, 0x2F", "b .L2", "nop",
                "addiu $a2, $zero, 0x2F", ":.L1", "jal pl_char_set", "nop", ":.L2", "jr $ra", "nop")
        self.assertEqual(cc.resolve_at(s, at_jal(s), "a1", ()), frozenset({(2, 0)}))
        self.assertEqual(cc.resolve_at(s, at_jal(s), "a2", ()), frozenset({(0x2F, 0)}))

    def test_strength_byte_plus_offset(self):
        s = seq("lbu $v0, 0x142($s0)", "addiu $a2, $v0, 0x3", "jal pl_char_set", "nop")
        v = cc.resolve_at(s, at_jal(s), "a2", ())
        self.assertEqual(v, frozenset({(3, 1)}))
        self.assertEqual(cc.fmt(v), "str+3")
        self.assertEqual(cc.values(v), [(3, "L"), (4, "M"), (5, "H")])

    def test_unknown_load_and_clobbering_call(self):
        s = seq("lw $a2, 0x10($sp)", "jal pl_char_set", "nop")
        self.assertIs(cc.resolve_at(s, at_jal(s), "a2", ()), cc.UNK)
        s = seq("addiu $a2, $zero, 0x5", "jal other", "nop", "jal pl_char_set", "nop")
        self.assertIs(cc.resolve_at(s, at_jal(s, 2), "a2", ()), cc.UNK)  # $a2 does not survive a call

    def test_callee_saved_survives_call_and_copy_is_followed(self):
        s = seq("addiu $s1, $zero, 0x9", "jal other", "nop", "addu $a2, $s1, $zero", "jal pl_char_set", "nop")
        self.assertEqual(cc.resolve_at(s, at_jal(s, 2), "a2", ()), frozenset({(9, 0)}))

    def test_branch_likely_delay_slot_only_on_taken_path(self):
        s = seq("addiu $a2, $zero, 0x4", "beql $v0, $zero, .L1", "addiu $a2, $zero, 0x6",
                ":.L1", "jal pl_char_set", "nop")
        self.assertEqual(cc.resolve_at(s, at_jal(s), "a2", ()), frozenset({(4, 0), (6, 0)}))

class ResolveD62(unittest.TestCase):
    """D62: the call-site shapes that left 37 kind-2 pl_char_set sites unresolved."""

    def test_copy_of_sreg_set_in_a_jal_delay_slot(self):
        # pl12_sp80 / pl1d_sp20: s0 = str ? 3 : 2 via movn in super_add's delay slot, then a2 = s0
        s = seq("addiu $s0, $zero, 0x2", "addiu $v0, $zero, 0x3", "lbu $v1, 0x142($a0)", "jal super_add",
                "movn $s0, $v0, $v1", "addiu $a1, $zero, 0x2", "jal pl_char_set", "paddub $a2, $s0, $zero")
        d = [x for x in s if x[0] != "LABEL"]
        self.assertEqual(cc.resolve_at(s, at_jal(s, 2), "a2", d), frozenset({(2, 0), (3, 0)}))

    def test_sreg_defined_in_entry_block_used_after_labels(self):
        # pl0e_sp020: s0 = str + 6 at entry; the use sits after a branch diamond
        s = seq("lbu $v1, 0x142($a0)", "addiu $s0, $v1, 0x6", "bgez $v1, .L1", "nop", "addiu $v0, $v1, 0x7",
                ":.L1", "jal super_add", "nop", "jal pl_char_set", "paddub $a2, $s0, $zero")
        d = [x for x in s if x[0] != "LABEL"]
        self.assertEqual(cc.fmt(cc.resolve_at(s, at_jal(s, 2), "a2", d)), "str+6")

    def test_sreg_union_refused_when_redefined_after_use(self):
        s = seq("addiu $s0, $zero, 0x1", ":.L1", "jal pl_char_set", "paddub $a2, $s0, $zero",
                "lw $s0, 0x0($v0)", "bnez $s0, .L1", "nop")
        d = [x for x in s if x[0] != "LABEL"]
        self.assertIs(cc._sreg_union(s, at_jal(s), "s0", d), cc.UNK)  # a loop could bring the later def back

    def test_reg_plus_constant_from_predecessor_blocks(self):
        # pl16_sp10: every path into .L2 loads v0 = strength; a2 = v0 + 3 in the call's delay slot
        s = seq("beqz $v0, .L2", "lbu $v0, 0x142($s0)", "sb $zero, 0x142($s0)", "lbu $v0, 0x142($s0)",
                ":.L2", "addiu $a1, $zero, 0x2", "jal pl_char_set", "addiu $a2, $v0, 0x3")
        self.assertEqual(cc.fmt(cc.resolve_at(s, at_jal(s), "a2", ())), "str+3")

    def test_paths_that_meet_again_are_not_a_loop(self):
        # pl2f_sp82: if/else sets 4 or 3, then a beqz skips a block before the call
        s = seq("bgez $v0, .L1", "nop", "addiu $a2, $zero, 0x4", "b .L2", "nop", ":.L1", "addiu $a2, $zero, 0x3",
                ":.L2", "lb $v0, 0xA4($a0)", "beqz $v0, .L3", "addiu $a1, $zero, 0x2", "negu $v0, $v0",
                ":.L3", "jal pl_char_set", "nop")
        self.assertEqual(cc.resolve_at(s, at_jal(s), "a2", ()), frozenset({(3, 0), (4, 0)}))

    def test_byte_mask_in_place_after_a_branch(self):
        # pl1d_sp85: lbu v0 = str; beqz; andi v0, v0, 0xFF; a2 = v0 + 0x48
        s = seq("lbu $v0, 0x142($s1)", "beqz $v0, .L1", "addiu $a1, $zero, 0x2", "andi $v0, $v0, 0xFF",
                "addiu $a2, $v0, 0x48", "jal pl_char_set", "nop", ":.L1", "jr $ra", "nop")
        self.assertEqual(cc.fmt(cc.resolve_at(s, at_jal(s), "a2", ())), "str+72")

    def test_sign_extended_incoming_argument(self):
        # pl2f_sp3_exit(wk, n): a2 = (s8) a1 + 0x16, a1 then reused as the kind; n from the callers
        s = seq("dsll32 $v0, $a1, 24", "dsra32 $v0, $v0, 24", "addiu $a2, $v0, 0x16", "addiu $a1, $zero, 0x2",
                "jal pl_char_set", "nop")
        d = [x for x in s if x[0] != "LABEL"]
        old, old_av = cc._FIELD_FN, cc.arg_values
        cc._FIELD_FN = "callee"
        cc.arg_values = lambda fn, reg: frozenset({(0, 0), (1, 0)}) if (fn, reg) == ("callee", "a1") else cc.UNK
        try:
            self.assertEqual(cc.resolve_at(s, at_jal(s), "a2", d), frozenset({(0x16, 0), (0x17, 0)}))
        finally:
            cc._FIELD_FN, cc.arg_values = old, old_av
        self.assertIs(cc.resolve_at(s, at_jal(s), "a2", d), cc.UNK)  # outside calls(): no caller context

    def test_load_table_follows_the_address_register(self):
        # pl16_sp75: lbu a2, 0(v0) with v0 = gp_rel(dead_chr_t) + index, beside another table's %hi
        s = seq("lui $v1, %hi(dead_sw_t)", "lbu $v1, 0x3C1($s0)", "addiu $v0, $gp, %gp_rel(dead_chr_t)",
                "addu $v0, $v0, $v1", "lbu $a2, 0x0($v0)")
        self.assertEqual(cc._load_table(s, 4), "dead_chr_t")
        self.assertIsNone(cc._load_table([("lbu", "$a2, 0x0($v0)")], 0))



ROOT = Path(__file__).resolve().parents[1]


@unittest.skipUnless((ROOT / "disc/SLUS_202.46").exists(), "local disc ELF not present")
class FullAsm(unittest.TestCase):
    def test_matched_function_still_has_asm(self):
        # pl10_special is in C (src/pl10.c), so asm/nonmatchings has no .s for it; framedata's
        # special labels need it (D09: 806 labels lost when asm/nonmatchings was scanned).
        cwd = os.getcwd()
        os.chdir(ROOT)
        try:
            self.assertFalse((ROOT / "asm/nonmatchings/pl10/pl10_special.s").exists())
            self.assertEqual([p.split("/")[-1] for p in cc.asm_glob("pl10/pl10_special.s")], ["pl10_special.s"])
        finally:
            os.chdir(cwd)


if __name__ == "__main__":
    unittest.main()
