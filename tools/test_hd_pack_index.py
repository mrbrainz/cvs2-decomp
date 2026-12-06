#!/usr/bin/env python3
"""P144: hd_pack_index.py (tile hashes, TIM2 indices, char cells) and hd_test_pack.py (Scale2x, PNG) on synthetic
data; no disc needed."""
import importlib.util, os, struct, sys, unittest, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hd_pack_index as hpi


class PackIndexTest(unittest.TestCase):
    def test_fnv_matches_the_player(self):
        # the recomp's test_texpack.cpp checked TexturePack::tile_hash against the same value (P198 brings it native)
        self.assertEqual(hpi.fnv(3, 2, bytes([0, 1, 2, 3, 4, 5])), 0xF73221D75088EEAF)

    def test_blank_tiles_are_left_out(self):
        self.assertIsNone(hpi.tile(0, 0, 2, 2, bytes(4)))
        self.assertEqual(hpi.tile(8, 16, 2, 1, bytes([1, 2]))[:4], [8, 16, 2, 1])

    def test_tim2_indices_psmt4_low_nibble_first(self):
        w, h = 4, 1
        hdr = struct.pack("<IIIHHBBBBHH", 0x30 + 2 + 64, 64, 2, 0x30, 16, 0, 1, 3, 4, w, h).ljust(0x30, b"\0")
        img = b"TIM2" + struct.pack("<BBH", 4, 0, 1).ljust(12, b"\0") + hdr + bytes([0x21, 0x43]) + bytes(64)
        (k, ww, hh, fmt, idx), = list(hpi.tim2_indices(img))
        self.assertEqual((k, ww, hh, fmt, idx), (0, 4, 1, "psmt4", bytes([1, 2, 3, 4])))

    def test_char_cells(self):
        w, h = 32, 16
        img = bytes((x // 16) + 1 if y < 8 else (x % 3) for y in range(h) for x in range(w))
        cells = hpi.char_tiles(w, h, img)
        self.assertEqual([c[:4] for c in cells], [[0, 0, 16, 16], [16, 0, 16, 16]])
        cells8 = hpi.char_tiles(24, 8, bytes(x % 2 for x in range(24 * 8)))   # not a multiple of 16: 8 x 8 cells
        self.assertEqual([c[:4] for c in cells8], [[0, 0, 8, 8], [8, 0, 8, 8], [16, 0, 8, 8]])


@unittest.skipUnless(importlib.util.find_spec("numpy"), "numpy not installed (hd_test_pack.py needs it)")
class TestPackTest(unittest.TestCase):
    def test_scale2x_and_png(self):
        import numpy as np
        import hd_test_pack
        a = np.array([[0, 1], [1, 1]], np.uint8)
        b = hd_test_pack.scale2x(a)
        self.assertEqual(b.shape, (4, 4))
        self.assertEqual(set(np.unique(b)), {0, 1})                 # only existing indices
        self.assertEqual(int(b[1, 1]), 1)                           # the corner next to two 1s turns 1
        data = hd_test_pack.png_indexed(b)
        self.assertEqual(data[:8], b"\x89PNG\r\n\x1a\n")
        self.assertEqual(struct.unpack(">II", data[16:24]), (4, 4))


if __name__ == "__main__":
    unittest.main()
