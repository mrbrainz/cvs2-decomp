#!/usr/bin/env python3
"""Tests for port/tools/parity.py (P158). No build or disc needed: synthetic traces and images."""
import contextlib, io, struct, sys, tempfile, unittest
from pathlib import Path
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parent))
import parity  # noqa: E402

HEAD = "flip,sys_ptr,sys_mode,fight_nodes,sys_hash,plw0_hash,plw1_hash,frame_hash\n"


def row(n, mode, sys_hash="%016x" % 1):
    return "%d,0049d370,%08x,0,%s,%016x,%016x,-\n" % (n, mode, sys_hash, 2, 3)


def run(fn, args):
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        fn(args)
    return out.getvalue()


class Trace(unittest.TestCase):
    def write(self, d, name, rows):
        p = Path(d) / name
        p.write_text(HEAD + "".join(rows))
        return str(p)

    def test_finds_a_one_frame_lag(self):
        modes = [0] * 5 + [1] * 5 + [2] * 5
        with tempfile.TemporaryDirectory() as d:
            rec = self.write(d, "r.csv", [row(i + 1, m) for i, m in enumerate(modes)])
            nat = self.write(d, "n.csv", [row(i + 2, m) for i, m in enumerate(modes)])
            text = run(parity.trace, SimpleNamespace(native=nat, recomp=rec, window=3, runs=8))
        self.assertIn("offset native = recomp +1", text)
        self.assertIn("sys_mode    equal on every flip", text)

    def test_reports_runs_of_differences(self):
        with tempfile.TemporaryDirectory() as d:
            rec = self.write(d, "r.csv", [row(i, 0) for i in range(1, 11)])
            nat = self.write(d, "n.csv", [row(i, 1 if i in (3, 4, 8) else 0) for i in range(1, 11)])
            text = run(parity.trace, SimpleNamespace(native=nat, recomp=rec, window=0, runs=8))
        self.assertIn("sys_mode    differs on 3 flips, first 3", text)
        self.assertIn("runs: 3-4, 8", text)


class Adapters(unittest.TestCase):
    def kinds(self, line):
        return parity.adapter_kinds(line)[1]

    def test_kinds(self):
        self.assertEqual(self.kinds('int f__as__i32(void) { HIT("f__as__i32"); f(); return 0; }'), ["result-0"])
        self.assertEqual(self.kinds("int g__as__i32(void) { return g(0); }"), ["arg-0"])
        self.assertEqual(self.kinds("void h__as_i32_void(int a0) { h(); }"), ["args-dropped"])
        self.assertEqual(self.kinds("void p__as_f32i32_void(float a0, int a1) { p(a1, a0); }"), ["reordered"])
        self.assertEqual(self.kinds("long long q__as_i32_i64(int a0) { return q(a0); }"), ["widened"])
        self.assertEqual(self.kinds("void r__as_i32_void(int a0) { r(a0); }"), ["same"])


class Ram(unittest.TestCase):
    def test_classes(self):
        size = parity.HI - parity.LO
        nat, rec = bytearray(size), bytearray(0x2000000)
        sym = parity.LO + 0x100

        def put(buf, at, value, base):
            struct.pack_into("<I", buf, at - base, value)
        put(nat, sym, 7, parity.LO)                      # function table index 7 ...
        put(rec, sym, 0x123450, 0)                       # ... of the function at 0x123450: equal
        put(nat, sym + 4, 0xA00010, parity.LO)           # host copy of a moved symbol ...
        put(rec, sym + 4, parity.LO + 0x210, 0)          # ... the PS2 copy at +0x10 of it: equal
        put(nat, sym + 8, 0x600000, parity.LO)           # heap pointers: not compared
        put(rec, sym + 8, 0x1200000, 0)
        put(nat, sym + 12, 1, parity.LO)                 # a real difference
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            (d / "n.ram").write_bytes(nat)
            (d / "r.ram").write_bytes(rec)
            (d / "sym.txt").write_text("thing = 0x%08X; // size:0x40\nfn = 0x00123450; // type:func\n" % sym)
            (d / "sh.txt").write_text("%x 40 a00000\n" % (parity.LO + 0x200))
            orig = parity.table_map
            parity.table_map = lambda *a: {7: 0x123450}
            try:
                text = run(parity.ram, SimpleNamespace(native=str(d / "n.ram"), recomp=str(d / "r.ram"),
                                                       symbols=str(d / "sym.txt"), fixups=None, init=None,
                                                       wasm="x.wasm", wasm_objdump="-", shadows=str(d / "sh.txt"),
                                                       map=None, show=3, all=False))
            finally:
                parity.table_map = orig
        self.assertIn("words func/moved 2 (equal), heap 1 (not compared), data 1", text)
        self.assertIn("thing", text)
        self.assertIn("+0xC n=00000001 r=00000000", text)


if __name__ == "__main__":
    unittest.main()
