"""TD-055: frame-data export snapshot. Needs the local disc ELF (skipped without it). The snapshot
(try/framedata_snapshot.json, gitignored: derived from disc data) is written on the first run;
later runs must reproduce its totals. Delete it to accept an intended change."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
SNAPSHOT = ROOT / "try/framedata_snapshot.json"


def summary(doc):
    moves = [m for c in doc["characters"] for m in c["moves"]]
    total = lambda f: sum(m[f] for m in moves if isinstance(m.get(f), int))
    return {"characters": len(doc["characters"]), "moves": len(moves),
            "labelled": sum(1 for m in moves if m.get("label")),
            "startup": total("startup"), "active": total("active"), "recovery": total("recovery"),
            "total": total("total"), "adv_hit": total("adv_hit"), "adv_block": total("adv_block"),
            "boxes": sum(len(m.get("boxes") or []) for m in moves),
            "damage_col16": sum(m["damage"]["col16"] for m in moves if m.get("damage"))}


@unittest.skipUnless((ROOT / "disc/SLUS_202.46").exists(), "local disc ELF not present")
class ExportSnapshot(unittest.TestCase):
    def export(self):
        with tempfile.TemporaryDirectory() as d:
            out = Path(d, "fd.json")
            subprocess.run([sys.executable, "tools/framedata.py", "export", "--json", str(out)], cwd=ROOT,
                           check=True, capture_output=True, stdin=subprocess.DEVNULL)
            return json.loads(out.read_text())

    def test_export_matches_snapshot_and_is_deterministic(self):
        first, second = self.export(), self.export()
        self.assertEqual(first, second)
        s = summary(first)
        self.assertEqual((s["characters"], s["moves"]), (48, 2804))
        # D58: the community (SuperCombo) convention counts the frames before the first active frame
        for m in (m for c in first["characters"] for m in c["moves"]):
            self.assertEqual(m["startup_community"], m["startup"] - 1, (m["kind"], m["no"]))
        if not SNAPSHOT.exists():
            SNAPSHOT.write_text(json.dumps(s, indent=1, sort_keys=True) + "\n")
            self.skipTest(f"wrote first snapshot {SNAPSHOT.relative_to(ROOT)}")
        self.assertEqual(s, json.loads(SNAPSHOT.read_text()))


@unittest.skipUnless((ROOT / "disc/SLUS_202.46").exists(), "local disc ELF not present")
class Inputs(unittest.TestCase):
    """D56: inputs decoded from the motion tables (docs/chardata.md "Command inputs")."""

    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, str(ROOT / "tools"))
        os.chdir(ROOT)
        import framedata
        cls.fd = framedata

    def test_tables(self):
        m = self.fd.motion_input
        self.assertEqual(m("cmd_623p_check"), ("623", "623", "P"))
        self.assertEqual(m("chg_46p_check"), ("[4]6", "[4]6", "P"))
        self.assertEqual(m("cmd_236236p_check"), ("236236", "23623", "P"))  # table stops a step early
        self.assertEqual(m("cmd_22k_check"), ("22", "22", "K"))  # neutral steps not written
        self.assertEqual(m("cmd_236s_check"), ("236", "236", "Start"))
        self.assertEqual(m("btn_aa6cd_check")[0], "LP LP 6 LK HP")
        self.assertEqual(m("cmd_6321463214p_check")[:2], ("6321463214", "632143214"))  # alias

    def test_every_named_helper_decodes_to_a_subsequence_of_its_name(self):
        from charset_calls import asm_glob
        import re
        for p in asm_glob("cmd/*_check.s"):
            h = p.split("/")[-1][:-2]
            if not re.match(r"(cmd|chg)_\d+[pks]_check$", h) or "632163214" in h or "6321463214" in h:
                continue  # 632163214 family: the table reads 632143214 (docs/chardata.md)
            got = self.fd.motion_input(h)
            self.assertIsNotNone(got, h)
            name, chk = (x.strip("[").replace("]", "") for x in got[:2])
            it = iter(name)
            self.assertTrue(all(c in it for c in chk), (h, got))

    def test_export_inputs(self):
        c = self.fd.all_labels()
        ryu, zan = c["input"][0], c["input"][4]
        self.assertEqual(ryu[(2, 0)], ("623P", "623P"))
        self.assertIn(("360K", "360K"), zan.values())
        self.assertEqual(self.fd.move_input(c, 0, 3, 12), ("2LP", "2LP"))


if __name__ == "__main__":
    unittest.main()
