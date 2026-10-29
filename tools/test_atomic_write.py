"""TD-011: write_atomic replaces whole files and never leaves a truncated one."""
import os
from pathlib import Path
import stat
import tempfile
import unittest
from unittest.mock import patch

from atomic_write import write_atomic


class WriteAtomic(unittest.TestCase):
    def test_replaces_content_and_keeps_mode(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d, "PLW.txt")
            p.write_text("old\n")
            os.chmod(p, 0o640)
            write_atomic(p, "new\n")
            self.assertEqual(p.read_text(), "new\n")
            self.assertEqual(stat.S_IMODE(os.stat(p).st_mode), 0o640)
            self.assertEqual(os.listdir(d), ["PLW.txt"])

    def test_failure_mid_write_leaves_old_file_and_no_temp(self):
        with tempfile.TemporaryDirectory() as d:
            p = Path(d, "x.c")
            p.write_text("old\n")
            with patch("atomic_write.os.replace", side_effect=KeyboardInterrupt):
                with self.assertRaises(KeyboardInterrupt):
                    write_atomic(p, "new\n")
            self.assertEqual(p.read_text(), "old\n")
            self.assertEqual(os.listdir(d), ["x.c"])

    def test_creates_new_file(self):
        with tempfile.TemporaryDirectory() as d:
            write_atomic(os.path.join(d, "n.c"), "x")
            self.assertEqual(Path(d, "n.c").read_text(), "x")


if __name__ == "__main__":
    unittest.main()
