"""Synthetic trace checks for P27's first-divergence reporting."""
import csv
import json
from pathlib import Path
import tempfile
import unittest
from types import SimpleNamespace

import determinism


class CompareTest(unittest.TestCase):
    def record(self, root, host, *, change=None):
        directory = Path(root) / host
        directory.mkdir()
        rows = []
        for flip in range(1, 4):
            rows.append(dict(flip=flip, sys_ptr="00400000", sys_mode="00010000",
                             fight_nodes=51 if flip == 3 else 0,
                             sys_hash=f"{flip:016x}", plw0_hash=f"{flip + 1:016x}",
                             plw1_hash=f"{flip + 2:016x}", frame_hash=f"{flip + 3:016x}"))
        if change:
            rows[change[0] - 1][change[1]] = change[2]
        trace = directory / "trace.csv"
        with trace.open("w", newline="") as f:
            writer = csv.DictWriter(f, fieldnames=determinism.FIELDS)
            writer.writeheader()
            writer.writerows(rows)
        (directory / "manifest.json").write_text(json.dumps(dict(
            schema="cvs2-p27-v1", host=host, elf_sha256="a", pad_sha256="b", cards_sha256="c",
            stop_flip=3, trace_sha256=determinism.digest(trace))))
        return directory

    def test_state_and_frame_divergence(self):
        with tempfile.TemporaryDirectory() as root:
            base = self.record(root, "mac")
            other = self.record(root, "linux", change=(2, "plw0_hash", "000000000000abcd"))
            with self.assertRaisesRegex(ValueError, "flip 2 plw0_hash"):
                determinism.compare(SimpleNamespace(dirs=[base, other], frames=False))
            other = self.record(root, "linux2", change=(2, "frame_hash", "000000000000abcd"))
            determinism.compare(SimpleNamespace(dirs=[base, other], frames=False))
            with self.assertRaisesRegex(ValueError, "flip 2 frame_hash"):
                determinism.compare(SimpleNamespace(dirs=[base, other], frames=True))

    def test_incomplete_and_tampered_trace(self):
        with tempfile.TemporaryDirectory() as root:
            base = self.record(root, "mac")
            other = self.record(root, "linux", change=(2, "flip", 3))
            with self.assertRaisesRegex(ValueError, "missing or duplicate flip 2"):
                determinism.compare(SimpleNamespace(dirs=[base, other], frames=False))
            (other / "trace.csv").write_text("corrupt\n")
            with self.assertRaisesRegex(ValueError, "trace changed"):
                determinism.compare(SimpleNamespace(dirs=[base, other], frames=False))


if __name__ == "__main__":
    unittest.main()
