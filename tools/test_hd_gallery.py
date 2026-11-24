"""P126: hd_gallery indexing and upscale checks on synthetic PNGs (no disc bytes)."""
import os
import struct
import tempfile
import unittest
import zlib

import hd_gallery


def png(path, w, h, ctype=6, depth=8):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    data = chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, depth, ctype, 0, 0, 0)) + chunk(b"IDAT", zlib.compress(b"")) + chunk(b"IEND", b"")
    with open(path, "wb") as f:
        f.write(hd_gallery.PNG_SIG + data)


class Gallery(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.orig = os.path.join(self.tmp.name, "assets")
        self.hd = os.path.join(self.tmp.name, "hd")
        png(os.path.join(self.orig, "tex", "afs02_010_m20_0.png"), 64, 32)
        png(os.path.join(self.orig, "tex", "afs02_010_m20_1.png"), 16, 16)
        png(os.path.join(self.orig, "ss", "433", "chars", "0000_16x8.png"), 16, 8)
        png(os.path.join(self.orig, "ss", "433", "chars", "0001_8x8.png"), 8, 8)

    def tearDown(self):
        self.tmp.cleanup()

    def test_index_groups_and_progress(self):
        png(os.path.join(self.hd, "tex", "afs02_010_m20_0.png"), 256, 128)
        ix = hd_gallery.build_index(self.orig, self.hd, 4)
        self.assertEqual((ix["total"], ix["done"], ix["issues"]), (4, 1, 0))
        groups = {g["group"]: (g["total"], g["done"]) for g in ix["groups"]}
        self.assertEqual(groups, {"tex/afs02_010": (2, 1), "ss/433": (2, 0)})

    def test_checks(self):
        png(os.path.join(self.hd, "tex", "afs02_010_m20_0.png"), 128, 64)          # 2x, expected 4x
        png(os.path.join(self.hd, "tex", "afs02_010_m20_1.png"), 64, 48)           # not uniform
        png(os.path.join(self.hd, "ss", "433", "chars", "0000_16x8.png"), 64, 32)  # RGBA sprite char
        png(os.path.join(self.hd, "ss", "433", "chars", "0001_8x8.png"), 32, 32, ctype=3, depth=4)
        by = {i["key"]: i["issues"] for i in hd_gallery.build_index(self.orig, self.hd, 4)["items"]}
        self.assertIn("expected 4x", by["tex/afs02_010_m20_0.png"][0])
        self.assertIn("not an integer multiple", by["tex/afs02_010_m20_1.png"][0])
        self.assertIn("must be indexed", by["ss/433/chars/0000_16x8.png"][0])
        self.assertEqual(by["ss/433/chars/0001_8x8.png"], [])
        self.assertEqual(hd_gallery.build_index(self.orig, self.hd, 0)["items"][0]["issues"], [])

    def test_orphans_and_bad_png(self):
        png(os.path.join(self.hd, "tex", "typo.png"), 4, 4)
        os.makedirs(os.path.join(self.hd, "ss", "433", "chars"), exist_ok=True)
        open(os.path.join(self.hd, "ss", "433", "chars", "0001_8x8.png"), "wb").write(b"junk")
        ix = hd_gallery.build_index(self.orig, self.hd, 4)
        self.assertEqual(ix["orphans"], ["tex/typo.png"])
        bad = [i for i in ix["items"] if i["key"] == "ss/433/chars/0001_8x8.png"][0]
        self.assertEqual(bad["issues"], ["not a readable PNG"])

    def test_filters_and_safe_path(self):
        png(os.path.join(self.hd, "tex", "afs02_010_m20_0.png"), 128, 64)
        items = hd_gallery.build_index(self.orig, self.hd, 4)["items"]
        self.assertEqual(len(hd_gallery.filter_items(items, "tex/afs02_010", "missing")), 1)
        self.assertEqual(len(hd_gallery.filter_items(items, "", "issues")), 1)
        self.assertIsNone(hd_gallery.safe_path(self.orig, "../hd/tex/afs02_010_m20_0.png"))
        self.assertTrue(hd_gallery.safe_path(self.orig, "tex/afs02_010_m20_0.png").endswith("afs02_010_m20_0.png"))


if __name__ == "__main__":
    unittest.main()
