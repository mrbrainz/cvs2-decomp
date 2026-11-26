#!/usr/bin/env python3
"""Tests for tools/recomp_sweep_pads.py (P87 sweep pad scripts)."""
import re
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import recomp_sweep_pads as m  # noqa: E402

EVENT = re.compile(r"^(\d+):([0-9a-f]+):(\d+)(?::([01]))?$")


def events(text):
    out = []
    for item in text.strip().split(","):
        g = EVENT.match(item)
        assert g, item
        out.append((int(g[1]), int(g[2], 16), int(g[3]), None if g[4] is None else int(g[4])))
    return out


class SweepPads(unittest.TestCase):
    def test_plan_covers_selectable_stages_and_grooves(self):
        plan = m.plan()
        self.assertEqual(sorted(s for s, _ in plan), [0, 1, 2, 3, 4, 5, 6, 7, 10])
        self.assertEqual(set(g for _, g in plan), set("CAPSNK"))
        self.assertTrue(set(m.LOCKED_STAGES).isdisjoint(s for s, _ in plan))

    def test_stage_presses_follow_the_selector_order(self):
        # esel_sel_stg: Up = -1 mod 12 from RANDOM (11), skipping locked 8 and 9
        order, s = [], 11
        while len(order) < 9:
            s = (s - 1) % 12
            if s not in m.LOCKED_STAGES:
                order.append(s)
        self.assertEqual({st: i + 1 for i, st in enumerate(order)}, m.STAGE_UPS)

    def test_script_format_and_ports(self):
        for stage, groove in m.plan():
            ev = events(m.script(stage, groove))
            ups = [e for e in ev if e[1] == m.UP]
            self.assertEqual(len(ups), m.STAGE_UPS[stage])
            self.assertTrue(all(e[3] == 0 and e[2] == 1 for e in ups), "stage steps are P1-only single flips")
            menu, start = m.menu(stage, groove)
            fight = [e for e in ev if e[0] >= start]
            self.assertTrue(fight and all(e[3] in (0, 1) for e in fight), "fight input is per port")
            self.assertLess(max(e[0] + e[2] for e in ev), m.STOP_FLIP)
            self.assertGreater(max(e[0] for e in fight) - start, 4800, "plays past the round 1 time-out")

    def test_groove_mechanics_present(self):
        p = events(m.script(2, "P"))
        k = events(m.script(5, "K"))
        s = events(m.script(3, "S"))
        self.assertTrue(any(e[1] == m.RIGHT and e[2] == 1 and e[3] == 0 for e in p), "parry tap")
        self.assertTrue(any(e[1] == m.LEFT and e[2] == 1 and e[3] == 0 for e in k), "just-defend tap")
        self.assertTrue(any(e[1] == m.HP | m.HK and e[2] >= 30 for e in s), "S charge hold")
        self.assertTrue(any(e[3] == 1 and e[1] == m.TR for e in p), "P2 attacks to parry")

    def test_super_both_facings(self):
        ev = events(m.script(0, "C"))
        self.assertTrue(any(e[1] == m.RIGHT | m.SQ for e in ev) and any(e[1] == m.LEFT | m.SQ for e in ev))

    def test_first_hits_and_markers(self):
        with tempfile.TemporaryDirectory() as d:
            cov = Path(d) / "x.cov"
            cov.write_text("10 pl_escape_vc_0x2be740\n2500 pl00_win_0x1c2930\n2600 pl00_win_0x1c2930\n"
                           "2700 override:flip_0x1358f0\n")
            hits = m.first_hits(cov, 2400)
            self.assertEqual(hits, {"pl00_win": 2500, "override:flip": 2700})
        self.assertEqual(set(m.MECHANICS), set(m.GROOVES))

    def test_main_writes_files(self):
        with tempfile.TemporaryDirectory() as d:
            sys.argv = ["x", "--out", d]
            m.main()
            names = sorted(p.name for p in Path(d).glob("*.pad"))
            self.assertEqual(len(names), 9)
            self.assertIn("st0a_P.pad", names)

    def test_match_script_swaps_roles_in_round_two(self):
        ev = events(m.match_script(5, "K", 8000, 13000))
        r1 = [e for e in ev if 3000 <= e[0] < 7800 and e[3] is not None]
        r2 = [e for e in ev if 8000 <= e[0] < 12800 and e[3] is not None]
        r3 = [e for e in ev if e[0] >= 13000 and e[3] is not None]
        self.assertTrue(r1 and r2 and r3)
        # P1 walks right in round 1, P2 walks left (its forward) in round 2 with the same timing.
        walk1 = [e for e in r1 if e[1] == m.RIGHT and e[2] == 30]
        walk2 = [e for e in r2 if e[1] == m.LEFT and e[2] == 30]
        self.assertTrue(walk1 and all(e[3] == 0 for e in walk1))
        self.assertTrue(walk2 and all(e[3] == 1 for e in walk2))
        self.assertFalse([e for e in ev if 8000 - 120 <= e[0] < 8000 and e[3] is not None])
        self.assertTrue([e for e in r3 if e[1] == m.RIGHT and e[2] == 30 and e[3] == 0])

    def test_main_writes_match_pad(self):
        with tempfile.TemporaryDirectory() as d:
            out = Path(d) / "match.pad"
            sys.argv = ["x", "--out", str(out), "--match", "05", "K", "8000", "13000"]
            m.main()
            self.assertTrue(events(out.read_text()))


if __name__ == "__main__":
    unittest.main()
