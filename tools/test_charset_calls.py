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
