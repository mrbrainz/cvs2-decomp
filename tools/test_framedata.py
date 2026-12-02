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


if __name__ == "__main__":
    unittest.main()
