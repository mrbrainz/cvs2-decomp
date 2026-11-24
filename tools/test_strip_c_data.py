"""Regression tests for padding after a migrated C data symbol."""
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

SCRIPT = Path(__file__).with_name('strip_c_data.py')


class StripDataTest(unittest.TestCase):
    def test_preserves_alignment_relative_to_original_address(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'config').mkdir()
            (root / 'asm').mkdir()
            (root / 'config/symbol_addrs.txt').write_text('table = 0x1000; // size:0x4\n')
            (root / 'names').write_text('table\n')
            asm = root / 'asm/test.rodata.s'
            asm.write_text('nonmatching table\ndlabel table\n.word 1\nenddlabel table\n.align 4\n.byte 7\n')
            subprocess.run([sys.executable, str(SCRIPT), 'names', 'asm'], cwd=root, check=True)
            text = asm.read_text()
            self.assertIn('.Lafter_table:', text)
            self.assertIn('.space (-((. - .Lafter_table) + 4100)) & 15', text)
            self.assertNotIn('.align', text)
            before = text
            subprocess.run([sys.executable, str(SCRIPT), 'names', 'asm'], cwd=root, check=True)
            self.assertEqual(asm.read_text(), before)

    def test_unaligned_cut_keeps_following_data_unaligned_directives(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'config').mkdir()
            (root / 'asm').mkdir()
            (root / 'config/symbol_addrs.txt').write_text('tbl = 0x1008; // size:0x3\n')
            (root / 'names').write_text('tbl\n')
            asm = root / 'asm/test.sdata.s'
            asm.write_text('nonmatching tbl\ndlabel tbl\n.byte 2\n.byte 2\n.byte 4\nenddlabel tbl\n'
                           '.byte 0\n/* 1 */ .short 0\n.short 0\n.word 5\n')
            subprocess.run([sys.executable, str(SCRIPT), 'names', 'asm'], cwd=root, check=True)
            text = asm.read_text()
            self.assertIn('.section .sdata.after_tbl', text)
            self.assertNotRegex(text, r'(?m)^\s*(/\*.*?\*/\s*)?\.(short|word)\b')
            self.assertEqual(text.count('.2byte'), 2)
            self.assertEqual(text.count('.4byte'), 1)


if __name__ == '__main__':
    unittest.main()
