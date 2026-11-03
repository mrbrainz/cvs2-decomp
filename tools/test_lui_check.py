import unittest
import lui_check

TGT = ["    /* 1 2 3 */  lui        $v0, (0x42B20000 >> 16)", "    /* 1 2 3 */  lui        $v1, %hi(sym)", "    /* 1 2 3 */  lui        $v1, (0x3F800000 >> 16)"]
OBJ = ["   0:\tlui\tv0,0x42b2", "   4:\tlui\tv1,0x0", "   8:\tlui\tv1,0x3f80"]


class LuiCheck(unittest.TestCase):
    def test_equal_ignores_symbol_halves_and_order(self):
        self.assertEqual(lui_check.mismatches(TGT, list(reversed(OBJ))), ([], []))

    def test_wrong_float_constant_reported(self):
        bad = ["   0:\tlui\tv0,0x42a4", "   4:\tlui\tv1,0x0", "   8:\tlui\tv1,0x3f80"]
        self.assertEqual(lui_check.mismatches(TGT, bad), ([0x42B2], [0x42A4]))

    def test_hi16_reloc_addend_ignored(self):
        obj = ["   0:\tlui\tv1,0x4", "\t\t\t0: R_MIPS_HI16\tsym", "   4:\tlui\tv0,0x42b2"]
        self.assertEqual(lui_check.compiled_lui(obj), [0x42B2])

    def test_decimal_immediate(self):
        self.assertEqual(lui_check.compiled_lui(["   0:\tlui\tv0,16306"]), [16306])


if __name__ == "__main__":
    unittest.main()
