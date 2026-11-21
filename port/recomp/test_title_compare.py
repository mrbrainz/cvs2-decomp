import tempfile
import unittest
from pathlib import Path

from title_compare import compare, load


class TitleCompareTest(unittest.TestCase):
    def test_rgb_buckets_and_alpha_only(self):
        reference = bytes([0, 0, 0, 255] * 4)
        candidate = bytes([1, 0, 0, 255, 0, 10, 0, 255,
                           0, 0, 0, 128, 200, 0, 0, 255])
        result = compare(reference, candidate, 2, 2)
        self.assertEqual(result["rgb_different"], 3)
        self.assertEqual(result["alpha_only"], 1)
        self.assertEqual(result["rgb_zero_disagree"], 3)
        self.assertEqual(result["rgb_different_by_region"], {"upper": 2, "lower": 1})
        self.assertEqual(result["rgb_delta_buckets"], {
            "exact": 1, "delta_1_2": 1, "delta_3_8": 0,
            "delta_9_32": 1, "delta_33_127": 0, "delta_128_255": 1})

    def test_rejects_wrong_frame_size(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "frame.rgba"
            path.write_bytes(b"abc")
            with self.assertRaisesRegex(ValueError, "expected 16 RGBA bytes"):
                load(path, 2, 2)


if __name__ == "__main__":
    unittest.main()
