"""Unit tests for port/psp/tools/make_icon0.py."""
from __future__ import annotations

import os
import re
import struct
import sys
import tempfile
import unittest
import zlib

sys.path.insert(0, os.path.dirname(__file__))
import make_icon0  # noqa: E402


class TestMakeIcon0(unittest.TestCase):
    def test_png_signature_and_ihdr(self) -> None:
        png = make_icon0.build_png()
        self.assertTrue(png.startswith(b"\x89PNG\r\n\x1a\n"))
        # First chunk after 8-byte signature must be IHDR
        length, tag = struct.unpack(">I4s", png[8:16])
        self.assertEqual(tag, b"IHDR")
        self.assertEqual(length, 13)
        w, h, bit_depth, color_type, comp, filt, interlace = struct.unpack(
            ">IIBBBBB", png[16:29]
        )
        self.assertEqual((w, h), (144, 80))
        self.assertEqual((bit_depth, color_type, comp, filt, interlace), (8, 2, 0, 0, 0))

    def test_png_chunks_crc_and_idat_decompress(self) -> None:
        png = make_icon0.build_png()
        pos = 8
        chunks = []
        idat_data = bytearray()
        while pos < len(png):
            (length,) = struct.unpack(">I", png[pos : pos + 4])
            tag = png[pos + 4 : pos + 8]
            data = png[pos + 8 : pos + 8 + length]
            (crc,) = struct.unpack(">I", png[pos + 8 + length : pos + 12 + length])
            self.assertEqual(crc, zlib.crc32(tag + data) & 0xFFFFFFFF)
            chunks.append(tag)
            if tag == b"IDAT":
                idat_data.extend(data)
            pos += 12 + length
        self.assertEqual(pos, len(png))
        self.assertEqual(chunks[0], b"IHDR")
        self.assertEqual(chunks[-1], b"IEND")
        raw = zlib.decompress(bytes(idat_data))
        # Each scanline: 1 filter byte + 144 * 3 RGB bytes
        self.assertEqual(len(raw), 80 * (1 + 144 * 3))

    def test_write_png_and_header_cli(self) -> None:
        with tempfile.TemporaryDirectory() as td:
            png_path = os.path.join(td, "icon0.png")
            hdr_path = os.path.join(td, "psp_icon0.h")
            self.assertEqual(make_icon0.main([png_path]), 0)
            self.assertEqual(make_icon0.main([hdr_path]), 0)

            with open(png_path, "rb") as f:
                png_bytes = f.read()
            with open(hdr_path, "r", encoding="utf-8") as f:
                hdr_text = f.read()

            m = re.search(r"psp_icon0\[(\d+)\]\s*=\s*\{([^}]+)\}", hdr_text)
            self.assertIsNotNone(m)
            count = int(m.group(1))
            vals = bytes(int(x) for x in m.group(2).split(","))
            self.assertEqual(count, len(png_bytes))
            self.assertEqual(vals, png_bytes)
            self.assertEqual(vals[:4], b"\x89PNG")


if __name__ == "__main__":
    unittest.main()
