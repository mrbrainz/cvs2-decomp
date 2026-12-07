#!/usr/bin/env python3
"""Unit tests for port/psp/tools/check_release_eboot.py."""
import os
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_release_eboot


def _make_pbp(sections: list[bytes]) -> bytes:
    """Build a minimal 8-section PBP buffer."""
    assert len(sections) == 8
    offs = []
    cur = 40
    for s in sections:
        offs.append(cur)
        cur += len(s)
    return b"\x00PBP" + struct.pack("<I", 0x00010000) + struct.pack("<8I", *offs) + b"".join(sections)


class CheckReleaseEbootTest(unittest.TestCase):
    def test_clean_release_eboot_passes(self):
        pbp = _make_pbp([b"SFO", b"", b"", b"", b"", b"", b"ELF", b""])
        with tempfile.TemporaryDirectory() as td:
            p = os.path.join(td, "EBOOT.PBP")
            with open(p, "wb") as f:
                f.write(pbp)
            self.assertEqual(check_release_eboot.check_eboot(p), [])
            self.assertEqual(check_release_eboot.main([p]), 0)

    def test_rejects_non_empty_art_or_psar(self):
        for idx, name in [(1, "ICON0.PNG"), (2, "ICON1.PMF"), (3, "PIC0.PNG"),
                          (4, "PIC1.PNG"), (5, "SND0.AT3"), (7, "DATA.PSAR")]:
            secs = [b"SFO", b"", b"", b"", b"", b"", b"ELF", b""]
            secs[idx] = b"X"
            pbp = _make_pbp(secs)
            with tempfile.TemporaryDirectory() as td:
                p = os.path.join(td, "EBOOT.PBP")
                with open(p, "wb") as f:
                    f.write(pbp)
                self.assertEqual(check_release_eboot.check_eboot(p), [name])
                self.assertEqual(check_release_eboot.main([p]), 1)

    def test_rejects_non_pbp(self):
        with tempfile.TemporaryDirectory() as td:
            p = os.path.join(td, "bad.pbp")
            with open(p, "wb") as f:
                f.write(b"NOT_A_PBP" * 10)
            with self.assertRaises(ValueError):
                check_release_eboot.check_eboot(p)
            self.assertEqual(check_release_eboot.main([p]), 1)


if __name__ == "__main__":
    unittest.main()
