"""Synthetic checks of determinism.py: first-divergence reporting (P27) and the native recorder (P210)."""
import csv
import json
import os
from pathlib import Path
import sys
import tempfile
import unittest
from unittest import mock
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


FAKE = """#!{python}
import os
e = os.environ
assert e["PORT_HEADLESS"] == "1" and os.path.isdir("save/mc0") and "PORT_GPU" not in e
n = int(e["PORT_BOOT_FRAMES"])
with open(e["PORT_BOOT_STATE_HASH"], "w") as f:
    f.write("{fields}\\n")
    for i in range(1, n + 1):
        f.write("%d,0049d370,02020102,%d,%016x,%016x,%016x,-\\n" % (i, 51 if i > 2 else 0, i, i, {value}))
print("[boot] stopped at frame %d (frame limit); {holes} holes reached:" % n)
raise SystemExit(1)
"""


class RecordTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        for d in ("disc/PS2", "cards/mc0", "cards/mc1"):
            (self.root / d).mkdir(parents=True)
        (self.root / "disc/SLUS_202.46").write_bytes(b"\x7fELF")
        (self.root / "cards/mc0/save").write_bytes(b"card")
        (self.root / "x.pad").write_text("150:4000:4,700:8:6\n")

    def record(self, name, value="i", holes=0):
        exe = self.root / "boot_slice"
        exe.write_text(FAKE.format(python=sys.executable, fields=",".join(determinism.FIELDS), value=value, holes=holes))
        exe.chmod(0o755)
        with mock.patch.dict(os.environ, PORT_GPU="1"):
            return determinism.main(["record", "--native", "--bin", str(exe), "--disc", str(self.root / "disc"),
                                     "--pad", str(self.root / "x.pad"), "--cards", str(self.root / "cards"),
                                     "--out", str(self.root / name), "--stop-flip", "4"])

    def test_record_and_compare(self):
        a, b, c = (str(self.root / n) for n in "abc")
        self.assertEqual((self.record("a"), self.record("b"), self.record("c", value="i + (i == 3)")), (0, 0, 0))
        self.assertEqual(json.loads((self.root / "a/manifest.json").read_text())["fight_flip"], 3)
        self.assertEqual(determinism.main(["compare", a, b]), 0)
        self.assertEqual(determinism.main(["compare", a, c]), 1)
        self.assertEqual(self.record("a"), 1)                      # not over an earlier recording
        self.assertEqual(self.record("d", holes=1), 1)

    def test_native_command(self):
        args = SimpleNamespace(bin="b/boot_slice", disc=self.root / "disc", pad=self.root / "x.pad", stop_flip=2600,
                               env=["PORT_BOOT_UNLOCK_STAGES=3"])
        argv, env = determinism.native_command(args, {"PATH": "p", "PORT_BOOT_ONE_HP": "p2", "CVS2_X": "1"})
        self.assertEqual(argv, [str(Path("b/boot_slice").resolve())])
        self.assertEqual(env, dict(
            PATH="p", PORT_HEADLESS="1", PORT_SAVE_DIR="save", PORT_BOOT_PAD="150:4000:4,700:8:6",
            PORT_BOOT_PAST_TITLE="1", PORT_BOOT_FRAMES="2600", PORT_BOOT_STRICT="1", PORT_BOOT_STATE_HASH="trace.csv",
            PORT_FIXED_CLOCK="1", PORT_BOOT_UNLOCK_STAGES="3",
            PORT_DISC_DIR=str((self.root / "disc/PS2").resolve())))
        args.disc = self.root / "disc/SLUS_202.46"                # a file: the disc image
        env = determinism.native_command(args, {})[1]
        self.assertEqual(env["PORT_DISC_IMAGE"], str(args.disc.resolve()))
        self.assertNotIn("PORT_DISC_DIR", env)

    def test_no_recomp_default(self):
        self.assertNotIn("port/recomp", Path(determinism.__file__).read_text())


if __name__ == "__main__":
    unittest.main()
