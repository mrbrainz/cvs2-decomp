"""tools/libmatch: offline checks (no Docker, no compiler, no disc data)."""
import os
import subprocess
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
LIB = os.path.join(HERE, "libmatch")
sys.path.insert(0, LIB)
import gcccmp  # noqa: E402


class GccCmp(unittest.TestCase):
    def test_target_parses_splat_lines_and_strips_trailing_nops(self):
        s = ("glabel f\n"
             "    /* 000 00100000 0800E003 */  jr         $ra\n"
             "    /* 004 00100004 00000000 */   nop\n"
             "    /* 008 00100008 00000000 */  nop\n")
        with tempfile.NamedTemporaryFile("w", suffix=".s", delete=False) as f:
            f.write(s)
        try:
            self.assertEqual(gcccmp.target(f.name), ["jr ra"])
        finally:
            os.remove(f.name)

    def test_norm_matches_cmpfn_conventions(self):
        self.assertEqual(gcccmp.norm("sll", "$zero, $zero, 0"), "nop ")
        self.assertEqual(gcccmp.norm("bne", "$v0, $zero, .L1"), "bnez v0")
        self.assertEqual(gcccmp.norm("lui", "$v0, %hi(sym)"), "lui v0")

    def test_diff_count(self):
        self.assertEqual(gcccmp.diff_count(["a", "b"], ["a", "b"])[0], 0)
        self.assertEqual(gcccmp.diff_count(["a", "b"], ["a", "c"])[0], 2)

    def test_include_mount_is_optional(self):
        self.assertIn("os.path.isdir(inc)", open(gcccmp.__file__).read())


class GccScore(unittest.TestCase):
    def test_compare_masks_only_marked_fields_and_counts_length(self):
        import gccscore
        full = [0xFFFFFFFF] * 2
        self.assertEqual(gccscore.compare([1, 2], [1, 2], full), [])
        self.assertEqual(gccscore.compare([1, 2], [1, 3], full), [1])
        self.assertEqual(gccscore.compare([1, 0x3C020012], [1, 0x3C020000], [0xFFFFFFFF, 0xFFFF0000]), [])
        self.assertEqual(gccscore.compare([1, 2], [1], full[:1]), [1])

    def test_flags_come_from_the_first_line(self):
        import gccscore
        self.assertEqual(gccscore.flags_of("/* a/b ee-gcc2.9-991111 -O2 -Wa,-mips4 */\nint x;"),
                         ("ee-gcc2.9-991111", "-O2 -Wa,-mips4"))
        self.assertEqual(gccscore.flags_of("/* a/b ee-gcc2.9-991111+as2.96 -O2 -G0 */")[0], "ee-gcc2.9-991111+as2.96")
        self.assertEqual(gccscore.flags_of("int x;"), gccscore.DEFAULT)


class Layout(unittest.TestCase):
    def test_newlib_batch_root_reaches_repo_config(self):
        src = open(os.path.join(LIB, "libgcc", "newlib_batch.py")).read()
        self.assertIn('root = os.path.join(here, "../../..")', src)
        root = os.path.normpath(os.path.join(LIB, "libgcc", "../../.."))
        self.assertTrue(os.path.isfile(os.path.join(root, "config", "cvs2.yaml")))

    def test_no_upstream_or_disc_files_tracked(self):
        out = subprocess.run(["git", "ls-files", "tools/libmatch"], cwd=os.path.dirname(HERE),
                             capture_output=True, text=True, check=True).stdout.split()
        for p in out:
            self.assertFalse(p.endswith((".s", ".o")), p)
            self.assertNotIn(os.path.basename(p), {"fp-bit.c", "libgcc2.c", "longlong.h"}, p)
        shim = [p for p in out if "/libgcc/shim/" in p]
        self.assertTrue(all(p.endswith("/float.h") for p in shim), shim)


if __name__ == "__main__":
    unittest.main()
