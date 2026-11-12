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


if __name__ == '__main__':
    unittest.main()
