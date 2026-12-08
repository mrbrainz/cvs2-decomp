#!/usr/bin/env python3
"""Tests for port/tools/parity_baseline.py and parity.py's allow list, sound and frame checks (P200).
No build or disc needed: synthetic runs."""
import contextlib, io, json, os, struct, subprocess, sys, tempfile, unittest, zlib
from pathlib import Path
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import parity, parity_baseline  # noqa: E402

HEAD = "flip,sys_ptr,sys_mode,fight_nodes,sys_hash,plw0_hash,plw1_hash,frame_hash\n"


def rows(modes):
    return HEAD + "".join("%d,0049d370,%08x,0,%016x,%016x,%016x,-\n" % (i + 1, m, 1, 2, 3) for i, m in enumerate(modes))


def run(fn, args):
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        rc = fn(args)
    return rc, out.getvalue()


def png(w, h, pixels):
    raw = b"".join(b"\x00" + bytes(pixels[y * w * 3:(y + 1) * w * 3]) for y in range(h))

    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))


def ppm(w, h, pixels):
    return b"P6\n# shot\n%d %d\n255\n" % (w, h) + bytes(pixels)


class AllowList(unittest.TestCase):
    def setUp(self):
        self.d = tempfile.TemporaryDirectory()
        self.path = Path(self.d.name) / "allow.txt"
        self.path.write_text("# comment\n"
                             "modes/* trace sys_mode@5-6 load latency (P183)\n"
                             "title ram tmp_* nwInit_WorkReset hole (P172)\n"
                             "title frame 300<=40 colour filter UNVERIFIED\n"
                             "p68 sound req@100- latency\n")

    def tearDown(self):
        self.d.cleanup()

    def test_rules_by_entry(self):
        a = parity.Allow(str(self.path), "modes/arcade")
        self.assertTrue(a.flips("trace", "sys_mode", 5))
        self.assertIsNone(a.flips("trace", "sys_mode", 7))
        self.assertIsNone(a.flips("trace", "plw0_hash", 5))
        t = parity.Allow(str(self.path), "title")
        self.assertTrue(t.symbol("tmp_age"))
        self.assertIsNone(t.symbol("cam_w"))
        self.assertTrue(t.frame("300", 40))
        self.assertIsNone(t.frame("300", 41))
        self.assertTrue(parity.Allow(str(self.path), "p68").flips("sound", "req", 10 ** 6))

    def test_reason_required(self):
        self.path.write_text("title ram tmp_age\n")
        with self.assertRaises(SystemExit):
            parity.Allow(str(self.path), "title")

    def test_trace_strict(self):
        d = Path(self.d.name)
        (d / "r.csv").write_text(rows([0] * 4 + [1] * 4))
        (d / "n.csv").write_text(rows([0] * 4 + [2, 2, 1, 1]))
        args = SimpleNamespace(native=str(d / "n.csv"), ref=str(d / "r.csv"), window=0, runs=8,
                               allow=str(self.path), entry="modes/vs", strict=True)
        rc, text = run(parity.trace, args)
        self.assertEqual(rc, 0, text)
        self.assertIn("allowed 2, not allowed 0", text)
        (d / "n.csv").write_text(rows([0] * 4 + [2, 2, 2, 1]))
        rc, text = run(parity.trace, args)
        self.assertEqual(rc, 1)
        self.assertIn("not allowed 1", text)


class Sound(unittest.TestCase):
    def test_requests_and_bgm(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            base = "[snd] init 0 flip 0 se 0\n[snd] req code 0x1 id 0x2 pan 0 prio 3 flip 10 ra 0x1 up 0x2\n" \
                   "[snd] bgm start 25 flip 457 se 0\n"
            (d / "b.log").write_text(base)
            (d / "n.log").write_text("[boot] x\n[snd] req code 0x1 id 0x2 pan 0 prio 3 flip 10\n")
            args = SimpleNamespace(native=str(d / "n.log"), ref=str(d / "b.log"), pcm=None, allow=None,
                                   entry=None, strict=True, show=6)
            rc, text = run(parity.sound, args)
            self.assertEqual(rc, 0, text)
            self.assertIn("req  1 events, equal", text)
            self.assertIn("native log has no bgm lines", text)
            (d / "n.log").write_text("[snd] req code 0x1 id 0x3 pan 0 prio 3 flip 11\n[snd] bgm start 25 flip 457\n")
            rc, text = run(parity.sound, args)
            self.assertEqual(rc, 1)
            self.assertIn("2 differ (first at flip 10)", text)
            self.assertIn("native only: code 0x1 id 0x3", text)
            self.assertIn("bgm  1 events, equal", text)

    def test_alignment_and_allow(self):
        req = "[snd] req code 0x11 id 0x%x pan 8 prio 0 flip %d\n"
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            (d / "b.log").write_text(req % (0x90, 100) + req % (0x92, 200) + req % (0x90, 300))
            (d / "n.log").write_text(req % (0x90, 100) + req % (0x93, 150) + req % (0x92, 200) + req % (0x90, 290))
            (d / "a.txt").write_text("modes/x sound req@150-150 menu SE the recomp loses (test)\n")
            args = SimpleNamespace(native=str(d / "n.log"), ref=str(d / "b.log"), pcm=None, allow=str(d / "a.txt"),
                                   entry="modes/x", strict=True, show=6)
            rc, text = run(parity.sound, args)
        self.assertEqual(rc, 1)
        self.assertIn("2 differ (first at flip 150), 1 allowed", text)
        self.assertIn("at another flip: native code 0x11 id 0x90 pan 8 prio 0 flip 290", text)

    def test_rms_windows(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            per = int(round(2 * parity.FLIP_RATE)) * 2       # samples in a 2-flip window (stereo)
            loud = struct.pack("<%dh" % per, *([1000] * per))
            quiet = struct.pack("<%dh" % per, *([0] * per))
            (d / "b.pcm").write_bytes(loud + loud)
            (d / "n.pcm").write_bytes(loud + quiet)
            (d / "x.log").write_text("")
            args = SimpleNamespace(native=str(d / "x.log"), ref=str(d / "x.log"), pcm=[str(d / "n.pcm"),
                                   str(d / "b.pcm")], window=2, silence=16.0, rms_tol=0.25, allow=None,
                                   entry=None, strict=True, show=6)
            rc, text = run(parity.sound, args)
            self.assertEqual(rc, 1)
            self.assertIn("silent where the baseline is not: 1", text)


class Frame(unittest.TestCase):
    def test_png_against_ppm(self):
        w, h = 4, 3
        ref = [(x * 40) & 255 for x in range(w * h * 3)]
        nat = list(ref)
        nat[0] = (nat[0] + 9) & 255                          # one pixel off by 9
        nat[5] = (nat[5] + 8) & 255                          # one off by 8: within --tol 8
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            (d / "frame_300.png").write_bytes(png(w, h, ref))
            (d / "shot_0300.ppm").write_bytes(ppm(w, h, nat))
            args = SimpleNamespace(native=str(d / "shot_0300.ppm"), ref=str(d / "frame_300.png"), tol=8,
                                   name=None, allow=None, entry=None, strict=True)
            rc, text = run(parity.frame, args)
        self.assertEqual(rc, 1)
        self.assertIn("300: 1 of 12 pixels differ by more than 8", text)

    def test_woven_field(self):
        w, h = 4, 4                                          # PNG rows 1, 3 hold native lines 0, 2; rows 0, 2 are stale
        nat = [(i * 7) & 255 for i in range(w * h * 3)]
        row = lambda y: nat[y * w * 3:(y + 1) * w * 3]
        ref = [200] * (w * 3) + row(0) + [200] * (w * 3) + row(2)
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            (d / "frame_300.png").write_bytes(png(w, h, ref))
            (d / "shot_0297.ppm").write_bytes(ppm(w, h, nat))
            args = SimpleNamespace(native=str(d / "shot_0297.ppm"), ref=str(d / "frame_300.png"), tol=8, woven=True,
                                   name="300", allow=None, entry=None, strict=True)
            rc, text = run(parity.frame, args)
        self.assertEqual(rc, 0)
        self.assertIn("300: 0 of 8 field pixels differ by more than 8 (baseline rows 1, native lines 0)", text)

    def test_png_filters(self):
        w, h = 3, 2
        px = list(range(18))
        raw = bytearray()
        for y in range(h):                                   # filter 1 (sub) on every line
            line = px[y * 9:(y + 1) * 9]
            raw += bytes([1] + [(line[i] - (line[i - 3] if i >= 3 else 0)) & 255 for i in range(9)])
        def chunk(kind, body):
            return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))
        data = (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(bytes(raw))) + chunk(b"IEND", b""))
        self.assertEqual(parity.read_png(data)[3], bytes(px))


class Baseline(unittest.TestCase):
    def test_record_native_and_check(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            base, run_dir = d / "base", d / "nat_vs"
            run_dir.mkdir()
            (run_dir / "trace.csv").write_text(rows([0, 1]))
            (run_dir / "shot_0598.ppm").write_bytes(ppm(1, 1, [1, 2, 3]))
            (run_dir / "run.log").write_text("[boot] x\n[snd] req code 0x1 id 0x2 pan 0 prio 3 flip 1\n")
            (run_dir / "sound.pcm").write_bytes(b"\0" * 8)
            parity_baseline.save({"schema": "cvs2-p200-v1", "entries": {"modes/vs": {
                "source": "recomp", "date": "2026-12-05", "reason": "recomp reference (P200)", "git": "x",
                "files": ["trace.csv"]}}}, base)
            (base / "modes/vs").mkdir(parents=True)
            (base / "modes/vs/trace.csv").write_text(rows([0, 0]))
            args = SimpleNamespace(base=str(base), entry="modes/vs", reason="native draws the HUD later on purpose",
                                   bin=None, **{"from": str(run_dir)})
            rc, text = run(parity_baseline.record_native, args)
            self.assertEqual(rc, 0)
            m = json.loads((base / "manifest.json").read_text())["entries"]["modes/vs"]
            self.assertEqual(m["source"], "native")
            self.assertEqual(m["reason"], "native draws the HUD later on purpose")
            self.assertEqual(m["history"][0]["source"], "recomp")
            self.assertEqual(sorted(m["files"]), ["frame_598.ppm", "sound.log", "sound.pcm", "trace.csv"])
            self.assertEqual((base / "modes/vs/sound.log").read_text().strip(),
                             "[snd] req code 0x1 id 0x2 pan 0 prio 3 flip 1")
            self.assertTrue((base / "modes/vs.previous/trace.csv").exists())
            rc, text = run(parity_baseline.check, SimpleNamespace(base=str(base), entries=[]))
            self.assertEqual(rc, 0, text)
            (base / "modes/vs/frame_598.ppm").unlink()
            rc, text = run(parity_baseline.check, SimpleNamespace(base=str(base), entries=[]))
            self.assertEqual(rc, 1)

    def test_record_pictures_only(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            base, run_dir = d / "base", d / "nat_vs"
            run_dir.mkdir()
            (run_dir / "trace.csv").write_text(rows([0, 1]))
            (run_dir / "shot_0598.ppm").write_bytes(ppm(1, 1, [1, 2, 3]))
            (base / "modes/vs").mkdir(parents=True)
            (base / "modes/vs/trace.csv").write_text(rows([0, 0]))
            (base / "modes/vs/last.png").write_bytes(b"x")
            parity_baseline.save({"schema": "cvs2-p200-v1", "entries": {"modes/vs": {
                "source": "recomp", "files": ["last.png", "trace.csv"]}}}, base)
            args = SimpleNamespace(base=str(base), entry="modes/vs", reason="r", bin=None, pictures=True,
                                   **{"from": str(run_dir)})
            rc, text = run(parity_baseline.record_native, args)
            self.assertEqual(rc, 0, text)
            m = json.loads((base / "manifest.json").read_text())["entries"]["modes/vs"]
            self.assertEqual((m["source"], m["pictures"]["source"]), ("recomp", "native"))
            self.assertEqual(m["files"], ["frame_598.ppm", "trace.csv"])
            self.assertEqual((base / "modes/vs/trace.csv").read_text(), rows([0, 0]))

    def test_sweep_fails_on_a_short_run_and_on_pictures(self):
        # TD-115: survival's allow rule (trace *@1103-) accepts the rows a trapped run lacks. A stand-in for the native slice.
        stop, flips = 54600, (13650, 27300, 40950, 54598)
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            ref = d / "base/modes/survival"
            ref.mkdir(parents=True)
            (ref / "trace.csv").write_text(rows([0] * 1200))
            (ref / "sound.log").write_text("[snd] req code 0x1 id 0x2 pan 0 prio 3 flip 10\n")
            for f in flips:
                (ref / ("frame_%d.ppm" % f)).write_bytes(ppm(1, 1, [1, 2, 3]))
            fake = d / "slice"

            def sweep(end, n=1200, pixel="\\001\\002\\003"):
                (d / "t.csv").write_text(rows([0] * n))
                fake.write_text("#!/bin/bash\ncp '%s' trace.csv\necho '[snd] req code 0x1 id 0x2 pan 0 prio 3 flip 10'\n"
                                "for f in ${PORT_BOOT_SHOTS//,/ }; do printf 'P6\\n1 1\\n255\\n%s' > shot_$f.ppm; done\n"
                                "echo '[boot] %s'\nexit 1\n" % (d / "t.csv", pixel, end))
                fake.chmod(0o755)
                env = {**os.environ, "OUT": str(d / "out"), "BIN": str(fake), "PARITY_BASE": str(d / "base"), "PARITY_STRICT": "1"}
                r = subprocess.run(["bash", str(parity_baseline.SWEEP), "survival"], capture_output=True, text=True, env=env)
                return r.returncode, r.stdout + r.stderr
            good = "stopped at frame %d (frame limit); 0 holes" % stop
            rc, text = sweep(good)
            self.assertEqual(rc, 0, text)
            rc, text = sweep("trap", n=1150)
            self.assertEqual(rc, 1, text)
            self.assertIn("did not reach flip 54600", text)
            self.assertEqual(sweep("stopped at frame %d (frame limit); 2 holes" % stop)[0], 1)
            self.assertEqual(sweep(good, pixel="\\001\\002\\144")[0], 1)
            (ref / "frame_27300.ppm").unlink()
            rc, text = sweep(good)
            self.assertEqual(rc, 1)
            self.assertIn("no reference picture", text)

    def test_mode_rows_follow_the_sweep(self):
        self.assertEqual(parity_baseline.mode_row("replay"), (3000, "", "", "vs_replay_save"))
        self.assertEqual(parity_baseline.mode_row("arcade"), (37000, "p2", "p1", None))
        self.assertIn("survival", parity_baseline.modes())

    def test_allow_list_parses(self):
        allow = HERE / "parity_allow.txt"
        for entry in ["title", "p68"] + ["modes/" + m for m in parity_baseline.modes()]:
            parity.Allow(str(allow), entry)                  # SystemExit on a line without a reason


if __name__ == "__main__":
    unittest.main()
