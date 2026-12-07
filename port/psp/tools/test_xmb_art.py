#!/usr/bin/env python3
"""Unit tests for port/psp/tools/xmb_art.py."""
import os
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import xmb_art


def _make_tim2_rgba32(w: int, h: int, rgba: bytes) -> bytes:
    """Build a minimal format=0 RGBA32 TIM2 buffer."""
    assert len(rgba) == w * h * 4
    img_sz = len(rgba)
    hdr_sz = 0x30
    total = hdr_sz + img_sz
    file_hdr = struct.pack("<4sBBH", b"TIM2", 4, 0, 1) + b"\x00" * 8
    pic_hdr = struct.pack(
        "<IIIHHBBBBHH",
        total,
        0,
        img_sz,
        hdr_sz,
        0,
        0,
        1,
        0,
        3,  # RGBA32
        w,
        h,
    ) + b"\x00" * (hdr_sz - 24)
    return file_hdr + pic_hdr + rgba


class XmbArtTest(unittest.TestCase):
    def test_render_xmb_art_dimensions(self):
        buf = bytearray(0x20A40 + 0x40 + 256 * 256 * 4)
        px_l = bytes([10, 20, 30, 128] * (256 * 256))
        px_r = bytes([40, 50, 60, 128] * (256 * 256))
        px_g = bytes([70, 80, 90, 128] * (256 * 256))
        t_l = _make_tim2_rgba32(256, 256, px_l)
        t_r = _make_tim2_rgba32(256, 256, px_r)
        t_g = _make_tim2_rgba32(256, 256, px_g)
        buf[xmb_art.TIM2_OFF_LEFT : xmb_art.TIM2_OFF_LEFT + len(t_l)] = t_l
        buf[xmb_art.TIM2_OFF_RIGHT : xmb_art.TIM2_OFF_RIGHT + len(t_r)] = t_r
        buf[xmb_art.TIM2_OFF_LOGO : xmb_art.TIM2_OFF_LOGO + len(t_g)] = t_g

        icon, pic1 = xmb_art.render_xmb_art(bytes(buf))
        self.assertEqual((icon.w, icon.h), (144, 80))
        self.assertEqual((pic1.w, pic1.h), (480, 272))
        self.assertEqual(len(icon.rgba()), 144 * 80 * 4)
        self.assertEqual(len(pic1.rgba()), 480 * 272 * 4)

    def test_real_iso_if_present(self):
        iso = "/Users/mrbrainz/Sites/Capcom vs SNK 2/Capcom vs SNK 2 PS2.iso"
        if not os.path.isfile(iso):
            self.skipTest("local CvS2 ISO not present")
        with tempfile.TemporaryDirectory() as td:
            icon0, pic1 = xmb_art.extract_xmb_art(iso, td)
            for p, ew, eh in [(icon0, 144, 80), (pic1, 480, 272)]:
                with open(p, "rb") as f:
                    d = f.read()
                self.assertEqual(d[:8], b"\x89PNG\r\n\x1a\n")
                w, h = struct.unpack_from(">II", d, 16)
                self.assertEqual((w, h), (ew, eh))
            self.assertTrue(os.path.isfile(os.path.join(td, "psp_icon0.h")))


if __name__ == "__main__":
    unittest.main()
