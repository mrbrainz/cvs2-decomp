"""TD-055: frame-data export snapshot. Needs the local disc ELF (skipped without it). The snapshot
(try/framedata_snapshot.json, gitignored: derived from disc data) is written on the first run;
later runs must reproduce its totals. Delete it to accept an intended change."""
import re
import contextlib
import io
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
        self.assertEqual((s["characters"], s["moves"]), (48, 4131))  # D85: +684 proj animations, +226 projectile throwers, +385 labelled specials whose boxed records loop (Psycho Crusher, Tatsumaki), +2 kind 0; D73: +12 Cammy/Dan jump normals; D72: +12 Dhalsim plain jump normals; D81: +3 God Rugal 2/14-16; D74: +3 Dhalsim slides
        # D58: the community (SuperCombo) convention counts the frames before the first active frame
        for m in (m for c in first["characters"] for m in c["moves"]):
            if m["startup"] is None:  # D85: projectile animations, and no-box throws no measured move links
                self.assertIsNone(m["startup_community"], (m["kind"], m["no"]))
                continue
            self.assertEqual(m["startup_community"], m["startup"] - 1, (m["kind"], m["no"]))
        # D74: pl05 picks the normal by back held, not by range (pl05_nml_p00/k00, pl05_sit_p00/k00)
        dhalsim = {m["no"]: m for m in next(c for c in first["characters"] if c["id"] == 5)["moves"] if m["kind"] == 3}
        for i, b in enumerate(("LP", "MP", "HP", "LK", "MK", "HK")):
            self.assertEqual([dhalsim[n]["input"] for n in (2 * i, 2 * i + 1, 12 + i, 30 + i)],
                             ["4" + b, "5" + b, "1" + b, "2" + b])
            self.assertTrue(dhalsim[2 * i + 1]["label"].startswith("stand " + b))
        self.assertEqual([[dhalsim[n][k] for k in ("startup", "active", "recovery", "total")] for n in (33, 34, 35)],
                         [[4, 9, 10, 22], [7, 10, 14, 30], [10, 12, 21, 42]])  # slides: fd_timing.MEASURED (D66)
        # D83: Blanka pl07_nml_p00 0x1D7440 plays 3/31; Kyosuke 3/10 is pl25_sit_k00's 3HK, 3/11 every standing HK
        normals = {(c["id"], m["no"]): m["input"] for c in first["characters"] for m in c["moves"] if m["kind"] == 3}
        self.assertEqual([normals[k] for k in ((7, 31), (37, 10), (37, 11))], ["6MP / 4MP", "3HK", "5HK"])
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
        self.assertEqual(m("cmd_632163214p_check")[:2], ("632143214", "632143214"))  # name misfits table

    def test_every_named_helper_decodes_to_a_subsequence_of_its_name(self):
        from charset_calls import asm_glob
        import re
        for p in asm_glob("cmd/*_check.s"):
            h = p.split("/")[-1][:-2]
            if not re.match(r"(cmd|chg)_\d+[pks]_check$", h):
                continue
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


class CommunityNames(unittest.TestCase):
    """D57: the tracked community table (no disc needed)."""

    def test_table(self):
        sys.path.insert(0, str(ROOT / "tools"))
        import framedata
        import re
        data = json.loads((ROOT / "tools/framedata_names.json").read_text())
        codes = {c for c, _ in framedata.NAMES}
        for code, moves in data["command_normals"].items():
            self.assertIn(code, codes)
            for inp, name in moves.items():
                self.assertRegex(inp, r"^(j\.)?[1-9][LMH][PK]$", (code, inp))
                self.assertTrue(name and not re.search(r"[<>]", name), (code, inp))


@unittest.skipUnless((ROOT / "disc/SLUS_202.46").exists(), "local disc ELF not present")
class GameNames(unittest.TestCase):
    """D57: names from the game's command list (cmdlistNN), matched to special ids by input."""

    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, str(ROOT / "tools"))
        os.chdir(ROOT)
        import framedata
        cls.fd, cls.c = framedata, framedata.all_labels()

    def test_cmdlist(self):
        ryu = self.fd.cmdlist(0)
        self.assertEqual(ryu[0], ("Hadouken", "236+P", False))
        self.assertTrue(ryu[-1][2])  # supers last, kind != 0xFF
        self.assertEqual(sum(len(self.fd.cmdlist(ch)) for ch in range(48)), 438)

    def test_names(self):
        n = self.c["name"]
        self.assertEqual(n[0][(2, 0)], ("game", "Shouryuken"))
        self.assertEqual(n[0][(3, 30)], ("community", "Sakatsu Wari"))
        akuma = {v for v in n[13].values() if v}
        # 236236P (checked 23623P) must not take the 23623P super's name
        self.assertIn(("game", "Tenma Gouzanku"), akuma)
        self.assertNotIn(("game", "Messatsu Goushouryu / Tenma Gouzanku"), akuma)


@unittest.skipUnless((ROOT / "disc/SLUS_202.46").exists(), "local disc ELF not present")
class StunMeterGuard(unittest.TestCase):
    """D59: stun, guard-bar damage and meter per hit (docs/chardata.md "Stun, meter and guard damage")."""

    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, str(ROOT / "tools"))
        os.chdir(ROOT)
        import framedata
        cls.fd = framedata
        with tempfile.TemporaryDirectory() as d:
            out = Path(d, "fd.json")
            subprocess.run([sys.executable, "tools/framedata.py", "export", "--json", str(out)], cwd=ROOT,
                           check=True, capture_output=True, stdin=subprocess.DEVNULL)
            cls.doc = json.loads(out.read_text())

    def move(self, ch, kind, no):
        return next(m for m in self.doc["characters"][ch]["moves"] if (m["kind"], m["no"]) == (kind, no))

    def test_live_ryu_far_mp(self):  # traced in PCSX2 2026-12-02 (try/scratch/d59 hit_mp.log, guard_mp.log)
        m = self.move(0, 3, 3)
        self.assertEqual((m["stun"], m["guard_damage"], m["damage"]["col16"]), (10, 5, 1000))
        self.assertEqual(m["meter"], {"hit_first": [4, 8, 12], "hit_combo": 4, "guard": 2})
        self.assertEqual(m["meter_start"], 0)
        self.assertEqual(self.doc["characters"][0]["stun_threshold"], 70)

    def test_sweep_is_a_trip_knockdown(self):  # D76: ATKBOX+0x0D 14 -> dm_ashi -> dm_down; native harness +42 vs Kyo
        m = self.move(0, 3, 17)
        self.assertEqual(m["knockdown"]["reaction"], "dm_ashi")
        self.assertEqual(m["knockdown"]["adv_hit_last"]["by_defender"]["KYO"], 42)

    def test_other_knockdown_reactions(self):  # D77: native harness values vs Kyo; MIPS check try/scratch/d77
        for (ch, kind, no), reaction, kyo in (((6, 3, 30), "dm_down0", 59),   # Honda f+HK: 0x0D 13 dm_set_down
                                              ((16, 3, 33), "dm_down0", 61),  # Kyo f+HP
                                              ((35, 2, 15), "dm_down0", 52),  # 0x0D 12, ATKBOX+0x13 1 -> dm_set_down
                                              ((20, 2, 4), "dm_dfire", 62),   # Mai Ryuuenbu L: 21 dm_set_fdown
                                              ((23, 2, 37), "dm_sleep", 40)):  # Yamazaki: 30 dm_set_sleep
            k = self.move(ch, kind, no)["knockdown"]
            self.assertEqual((k["reaction"], k["adv_hit_last"]["by_defender"]["KYO"]), (reaction, kyo))
        k = self.move(23, 2, 37)["knockdown"]  # dm_sleep skips pl_dm42/43: no quick rise, no +15
        self.assertEqual(k["safe_fall"]["min"], k["adv_hit_last"]["min"])
        self.assertEqual(k["tactical_recovery"]["min"], k["adv_hit_last"]["min"])
        k = self.move(25, 3, 10)["knockdown"]  # 0x0D 12, ATKBOX+0x13 0: dm_tobi lands on its feet (pl_dm30/31)
        self.assertEqual((k["reaction"], k["adv_hit_last"]["by_defender"]["KYO"]), ("dm_tobi", 5))

    def test_d65_harness_disagreements(self):  # D65: native harness values vs Kyo
        for key, adv in (((24, 3, 10), -9), ((24, 3, 11), -9), ((44, 3, 30), -4), ((47, 3, 30), -25)):
            self.assertEqual(self.move(*key)["adv_hit"], adv)      # hop: air_flag -> dm_set_h_back's 12 frames
        for key, kyo in (((1, 2, 1), 58), ((1, 2, 2), 46), ((9, 2, 2), 75), ((18, 2, 13), 83), ((38, 3, 30), 74),
                         ((46, 2, 16), 74)):                        # later hits keep the juggled defender's height
            self.assertEqual(self.move(*key)["knockdown"]["last_hit"]["adv_hit_last"]["by_defender"]["KYO"], kyo)
        self.assertEqual(self.move(40, 2, 28)["knockdown"]["adv_hit_last"]["by_defender"]["KYO"], 41)   # hitstop 0

    def test_schema_v1_documented(self):  # D51: version in meta, every move field in the schema table
        self.assertEqual(self.doc["meta"]["schema"]["name"], "cvs2-framedata")
        self.assertRegex(self.doc["meta"]["schema"]["version"], r"^1\.\d+\.\d+$")
        text = (ROOT / "docs/chardata.md").read_text()
        sec = text[text.index("## Frame data schema v1"):text.index("## Command inputs")]
        rows = re.findall(r"^\| ((?:`[\w\[\]]+`(?:, )?)+) \|", sec, re.M)
        documented = {n.rstrip("[]") for r in rows for n in re.findall(r"`([\w\[\]]+)`", r)}
        fields = {k for c in self.doc["characters"] for m in c["moves"] for k in m}
        fields |= {"timing_source", "disc", "harness", "adv_hit_harness", "adv_block_harness"}  # --harness only
        self.assertEqual(fields - documented, set())

    def test_special_start_meter(self):  # pl00_sp00: super_add(wk, 4); hadoken traced live
        self.assertEqual(self.move(0, 2, 0)["meter_start"], 4)
        self.assertEqual(self.move(0, 2, 25)["meter_start"], 0)  # Shinku Tatsumaki: super, no super_add

    def box(self, level=10, kind=0, stun=0, pt=0, grd=0):
        a = bytearray(32)
        a[8], a[0x13], a[0x0C], a[0x11], a[0x1A] = level, kind, stun & 0xFF, pt & 0xFF, grd & 0xFF
        return bytes(a)

    def test_atk_extras_rules(self):
        x = self.fd.atk_extras
        self.assertEqual(x(self.box(kind=2))["stun"], 0)  # default stun only for kind 0/1
        self.assertEqual(x(self.box(level=0x8A))["stun"], 0)  # level bit 0x80: no default stun
        self.assertEqual(x(self.box(stun=-1))["stun"], 0)
        self.assertEqual(x(self.box(stun=25))["stun_counter"], 30)
        self.assertIsNone(x(self.box(grd=-1))["guard_damage"])
        self.assertEqual(x(self.box(level=20, kind=2))["guard_damage"], 2)  # 20 - 10, / 4
        self.assertEqual(x(self.box(level=1))["guard_damage"], 1)  # min 1
        self.assertEqual(x(self.box(pt=-1))["meter"]["guard"], 0)
        self.assertEqual(x(self.box(pt=3))["meter"], {"hit_first": [6, 6, 6], "hit_combo": 6, "guard": 6})
        self.assertEqual(x(self.box(kind=1))["meter"]["hit_first"], [8, 8, 8])


@unittest.skipUnless((ROOT / "disc/SLUS_202.46").exists(), "local disc ELF not present")
class MoreNames(unittest.TestCase):
    """D61: strength and air splits, traced follow-ups (tools/framedata_names.json "cmdlist"), code names."""

    @classmethod
    def setUpClass(cls):
        sys.path.insert(0, str(ROOT / "tools"))
        os.chdir(ROOT)
        import framedata
        cls.fd = framedata
        cls.n = framedata.all_labels()["name"]

    def name(self, ch, kind, no):
        return (self.n[ch].get((kind, no)) or (None, None))[1]

    def test_strength_split(self):
        self.assertEqual([self.name(1, 2, x) for x in (47, 50, 53)],  # Ken: strength chain in pl01_spb0
                         ["Nataotoshi Kick", "Kamabarai Kick", "Oosotomawashi Kick"])
        self.assertEqual((self.name(16, 2, 14), self.name(16, 2, 15)), ("Wicked Chew", "Poison Gnawfest"))
        self.assertEqual(self.fd.strength_chain(self.fd.asm_glob("pl01*/pl01_spb0.s")[0]), {47: "L", 50: "M", 53: "H"})

    def test_air_split(self):  # Rugal 236P: ground Wind Slice, air (cmd_jdsmash_ck tests +0x157) Dark Smash
        self.assertEqual(self.name(25, 2, 30), "Dark Smash")

    def test_traced(self):
        self.assertEqual(self.name(1, 2, 56), "Inazuma Kakato Kick")
        self.assertEqual(self.name(13, 2, 63), "Hyakki Goushou")
        self.assertEqual(self.name(16, 2, 19), "Rusting Eight Combos")
        self.assertEqual(self.name(30, 2, 28), "Mamahaha Slash")
        self.assertEqual(self.name(32, 2, 14), "Dash Uppercut")

    def test_code_names(self):
        self.assertEqual(self.n[11][(2, 0)], ("code", "Counter Attack"))  # Sakura gc0b (cmd_gc_check)
        with open(ROOT / "tools/framedata_names.json") as f:
            text = f.read()
        for ch in range(48):  # names are never stored: only indices, ids, animations, evidence
            for name, _, _ in self.fd.cmdlist(ch):
                if len(name) > 6:
                    self.assertNotIn(name, text)


class Layers(unittest.TestCase):
    """D55: framedata.py is an argparse CLI over fd_disc -> fd_labels / fd_timing -> fd_export (no disc needed)."""

    ORDER = ("fd_disc", "fd_labels", "fd_timing", "fd_export")
    ALLOWED = {"fd_disc": set(), "fd_labels": {"fd_disc"}, "fd_timing": {"fd_disc"},
               "fd_export": {"fd_disc", "fd_labels", "fd_timing"}}

    def test_layers_import_only_lower_layers(self):
        import ast
        for mod in self.ORDER:
            tree = ast.parse((ROOT / f"tools/{mod}.py").read_text())
            used = {n.module for n in ast.walk(tree) if isinstance(n, ast.ImportFrom)}
            used |= {a.name for n in ast.walk(tree) if isinstance(n, ast.Import) for a in n.names}
            self.assertEqual({u for u in used if u and u.startswith("fd_")}, self.ALLOWED[mod], mod)
            self.assertNotIn("framedata", used, mod)

    def test_cli(self):
        sys.path.insert(0, str(ROOT / "tools"))
        import framedata
        p = framedata.parse
        a = p(["ryu", "2"])
        self.assertEqual((a.cmd, a.char, a.only), ("dump", 0, "2"))
        self.assertEqual((p(["dump", "47"]).char, p(["Kyo"]).char), (47, 16))
        a = p(["EXPORT", "--json", "x.json"])
        self.assertEqual((a.cmd, a.json, a.out), ("export", True, "x.json"))
        self.assertEqual(p(["export", "--json"]).out, "try/framedata.json")
        self.assertEqual(p(["all"]).outdir, "assets/fd")
        self.assertIsNone(p(["unlabelled"]).export)  # D67
        a = p(["kyo-paths", "27", "-"])
        self.assertEqual((a.first, a.second), (27, None))
        with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
            p(["nobody"])

    def test_one_namespace(self):
        sys.path.insert(0, str(ROOT / "tools"))
        import framedata, fd_timing, fd_labels
        self.assertIs(framedata.CODE_DRIVEN, fd_timing.CODE_DRIVEN)  # shared dicts, not copies
        self.assertIs(framedata.INPUTS, fd_labels.INPUTS)
        self.assertIs(framedata._Anim, fd_timing._Anim)  # private names too (runpy scripts)


class CharSetSites(unittest.TestCase):
    """D62: computed pl_char_set call sites (resolver, table reads, hand-traced "char_set" entries)."""

    def test_traced_entries_have_evidence(self):
        data = json.loads((ROOT / "tools/framedata_names.json").read_text())
        for code, entries in data["char_set"].items():
            for e in entries:
                self.assertTrue(e["fn"].startswith("pl"), e)
                self.assertRegex(e["evidence"], r"0x[0-9A-F]{5,}", e)  # an address for every claim
                for m in e["moves"] + e.get("unreachable", []):
                    self.assertRegex(m, r"^[0-3]/\d+$", e)

    @unittest.skipUnless((ROOT / "disc/SLUS_202.46").exists(), "local disc ELF not present")
    def test_labels(self):
        sys.path.insert(0, str(ROOT / "tools"))
        os.chdir(ROOT)
        import framedata
        c = framedata.all_labels()
        lab = lambda ch, k, n: c["char"][ch].get((k, n), "")
        self.assertIn("pl16_sp75 via dead_chr_t", lab(22, 2, 32))      # Geese Deadly Rave, %gp_rel table
        self.assertIn("pl29_sp85 via rave_char_tbl", lab(41, 2, 76))   # Rock Neo Deadly Rave
        self.assertIn("pl0e_sp063", lab(14, 2, 36))                    # Morrigan +0x3CC scratch byte
        self.assertIn("pl2f_sp3_exit", lab(47, 2, 0x18))               # Rolento: incoming argument
        self.assertIn("sp_trap", lab(29, 2, 15))                       # King: checked id beats special 2
        self.assertIn("via dancing_tbl", lab(29, 2, 72))               # str site excluded (unreachable)
        self.assertEqual(c["name"][42][(2, 10)], ("game", "Distance Slash"))  # Hibiki str + 0xA


class CpuSpecials(unittest.TestCase):
    """D67: special ids the CPU scripts set, emNN_special_ck rewrites, unlabelled reasons."""

    def setUp(self):
        sys.path.insert(0, str(ROOT / "tools"))

    def test_rewrite_compare_chain(self):  # em0e_special_ck shape: case 7 -> em_super_ck -> id 12
        import fd_labels
        asm = """glabel em99_special_ck
    lhu        $v1, 0x200($a0)
    addiu      $v0, $zero, 0x5
    beq        $v1, $v0, .L001F372C
     paddub    $s0, $a0, $zero
    addiu      $v0, $zero, 0x7
    beq        $v1, $v0, .L001F36CC
     nop
  .L001F36CC:
    jal        em_super_ck
     nop
    addiu      $v0, $zero, 0xC
    sh         $v0, 0x200($s0)
  .L001F372C:
    jr         $ra
"""
        with tempfile.TemporaryDirectory() as d:
            path = os.path.join(d, "em99_special_ck.s")
            Path(path).write_text(asm)
            self.assertEqual(fd_labels._sp_rewrites(path), {7: 12})

    def test_unlabelled_report(self):
        import fd_export
        rec = lambda spr: {"frame": 1, "t": 4, "flags": 0, "spr": spr, "hurt_set": 0, "hurt": [], "atk": None}
        mv = lambda no, label, recs: {"kind": 2, "no": no, "label": label, "alias_of": None,
                                      "geometry": {"records": recs, "end": "hold", "loop_to": None}}
        doc = {"characters": [{"name": "X", "moves": [
            mv(0, "special 0 [f]", [rec(1)]), mv(1, None, [rec(2), rec(3)]), mv(2, "special 1 [g]", [rec(4)]),
            mv(3, None, [rec(1)]), mv(4, None, [rec(5), rec(6), rec(7)]), mv(5, None, [rec(8), rec(9)])]}]}
        self.assertEqual(fd_export.unlabelled_report(doc), [
            ("X", 1, "between 2/0 and 2/2"), ("X", 3, "same records as 2/0"),
            ("X", 4, "after 2/2"), ("X", 5, "last entry, 2 records")])

    @unittest.skipUnless((ROOT / "disc/SLUS_202.46").exists(), "local disc ELF not present")
    def test_cpu_ids(self):
        os.chdir(ROOT)
        import framedata, fd_labels
        self.assertEqual(fd_labels.cpu_specials(15)["rewrites"], {3: 15})   # Evil Ryu em0f_special_ck 0x1F83A4
        self.assertEqual(fd_labels.cpu_specials(8)["rewrites"], {13: 7})    # Vega em08_special_ck 0x1DBA64
        rai = fd_labels.cpu_specials(24)                                     # Raiden: pl18_emsp_tbl
        self.assertIn("pl18_sp80", rai["steps"][8])                          # pl18_sp8_em -> sp70..73_em -> sp80
        self.assertNotIn("pl18_sp55", rai["steps"][4])                       # table stops at the next symbol
        self.assertNotIn("pl15_sp01", fd_labels.cpu_specials(21)["steps"][0])  # Kim pl15_sp0_em
        c = framedata.all_labels()
        self.assertIn("special 8 CPU [pl18_sp80]", c["char"][24][(2, 34)])
        self.assertIn("special 0 CPU [pl15_sp03_em]", c["char"][21][(2, 2)])  # CPU beats no checker
        self.assertNotIn("CPU", c["char"][0][(2, 0)])                        # an input checker still wins


@unittest.skipUnless((ROOT / "disc/SLUS_202.46").exists(), "local disc ELF not present")
class Geometry(unittest.TestCase):
    """D60: per-record box geometry (move["geometry"]) in the JSON export."""

    @classmethod
    def setUpClass(cls):
        cls.doc = ExportSnapshot.export(None)

    def moves(self):
        return [(c, m) for c in self.doc["characters"] for m in c["moves"]]

    def test_shape(self):
        for c, m in self.moves():
            g, key = m["geometry"], (c["code"], m["kind"], m["no"])
            self.assertTrue(g["records"], key)
            self.assertIn(g["end"], ("hold", "loop", "cut"), key)
            if g["loop_to"] is not None:
                self.assertEqual(g["end"], "loop", key)
                self.assertLess(g["loop_to"], len(g["records"]), key)
            frame = 1
            for r in g["records"]:
                self.assertEqual(r["frame"], frame, key)  # pl_char_move: s8 timer counted down to 0
                frame += r["t"] & 0xFF or 256
                self.assertLessEqual(set(r["hurt"]), {"head", "body", "foot"}, key)
                for b in list(r["hurt"].values()) + ([r["atk"]["box"]] if r["atk"] else []):
                    self.assertEqual(len(b), 4, key)  # half-sizes may be negative: hit_range_ck compares (u16)(w1 + w2)
            if g["end"] == "hold":
                self.assertTrue(g["records"][-1]["flags"] & 0x40, key)

    def test_boxes_agree_with_geometry(self):
        """Straight-played moves: every boxes[] entry starts on a record with that ATKBOX."""
        n = 0
        for c, m in self.moves():
            recs = m["geometry"]["records"]
            if m.get("code") or any(r["t"] <= 0 for r in recs):
                continue  # code-driven timelines re-time the records; the summary sums t <= 0 as signed
            for b in m["boxes"] or []:
                at = [r for r in recs if r["frame"] <= b["frame"] < r["frame"] + (r["t"] & 0xFF or 256)]
                self.assertEqual([r["atk"] and r["atk"]["index"] for r in at[:1]], [b["atk"]], (c["code"], m["kind"], m["no"], b))
                n += 1
        self.assertGreater(n, 2800)  # 2,822 boxes checked (2026-12-02)

    def test_ryu(self):
        ryu = {(m["kind"], m["no"]): m for m in self.doc["characters"][0]["moves"]}
        dp = ryu[(2, 2)]["geometry"]["records"]  # H Shoryuken: no hurtboxes for 8 frames, box on frame 5
        self.assertEqual([(r["frame"], r["hurt"], r["atk"] and r["atk"]["index"]) for r in dp[:3]],
                         [(1, {}, None), (3, {}, None), (5, {}, 36)])
        self.assertEqual(dp[2]["atk"]["box"], [-39, 47, 19, 24])
        self.assertEqual(dp[0]["spr"], 526)


@unittest.skipUnless((ROOT / "disc/SLUS_202.46").exists(), "local disc ELF not present")
class Projectiles(unittest.TestCase):
    """D85: every proj animation, the moves that throw them, and the links both ways (tools/framedata_shells.json)."""

    @classmethod
    def setUpClass(cls):
        cls.doc = ExportSnapshot.export(None)
        cls.by = {c["id"]: {(m["kind"], m["no"]): m for m in c["moves"]} for c in cls.doc["characters"]}

    def test_every_projectile_exported(self):  # every proj list entry with records (Victor proj 3 ends the file)
        sys.path.insert(0, str(ROOT / "tools"))
        os.chdir(ROOT)
        import fd_export
        for c in self.doc["characters"]:
            anim = fd_export.entry(fd_export.elf_u16(fd_export.PL_TBL_TBL + c["id"] * 2))
            kinds, lists, bound = fd_export.anim_lists(anim)
            ks = dict((k, o) for k, o in lists if not isinstance(k, int))["proj"]
            want = [no for no in range(bound(ks)) if fd_export.u32(anim, ks + 4 * no) + 20 <= len(anim)]
            self.assertEqual(sorted(m["no"] for m in c["moves"] if m["kind"] == "proj"), want, c["code"])

    def test_done_when(self):
        hadouken, sonic, crusher = self.by[0][(2, 6)], self.by[3][(2, 8)], self.by[10][(2, 7)]
        self.assertEqual(hadouken["projectiles"][0]["proj"], 0)
        self.assertEqual((hadouken["startup"], hadouken["active"], hadouken["hits"]), (13, None, 0))  # frm_03 record
        self.assertEqual(sonic["projectiles"][0]["proj"], 0)
        self.assertEqual(sonic["startup"], 14)
        for cid, m in ((0, hadouken), (3, sonic)):
            p = self.by[cid][("proj", m["projectiles"][0]["proj"])]
            self.assertTrue(p["boxes"] and any(r["atk"] for r in p["geometry"]["records"]), cid)
            self.assertIn({"kind": 2, "no": m["no"], "frame": m["projectiles"][0]["frame"], "step": 0, "after": 0},
                          p["spawned_by"])
        # Psycho Crusher throws no shell (harness: nothing on Hitck chain 0): Bison's own boxes hit; its records loop
        self.assertNotIn("projectiles", crusher)
        self.assertEqual([b["frame"] for b in crusher["boxes"]], [12, 24])
        self.assertEqual((crusher["startup"], crusher["total"], crusher["adv_hit"]), (12, None, None))

    def test_proj_boxes_from_shell_tables(self):
        """D86: proj boxes come from the shell's pshl_tbl_set tables, measured from the shell's position (the sprite's
        origin too): Hadouken / Sonic Boom boxes sit around y 0, not at a standing character's height."""
        h, s = self.by[0][("proj", 0)], self.by[3][("proj", 0)]
        r = h["geometry"]["records"]
        self.assertEqual(h["shell_table"], {"source": "measured", "variants": 1})
        self.assertEqual((r[0]["hurt"], r[0]["atk"]["box"], r[2]["atk"]["box"]),
                         ({"head": [14, 0, 24, 16]}, [27, -5, 32, 5], [0, -5, 5, 5]))
        self.assertEqual(s["geometry"]["records"][0]["atk"]["box"], [1, -5, 24, 5])
        self.assertEqual(self.by[0][(2, 6)]["projectiles"][0]["pos"], [-87, 64])     # pshl00_00_int: 87 ahead, 64 up
        self.assertEqual(self.by[3][(2, 8)]["projectiles"][0]["pos"], [-64, 60])
        self.assertEqual(self.by[0][("proj", 6)]["shell_table"]["variants"], 3)   # Shinkuu Hadouken: one per level
        for c in self.doc["characters"]:
            for m in c["moves"]:
                if m["kind"] == "proj":
                    self.assertIn(m["shell_table"]["source"], ("measured", "type 0", "none"), (c["id"], m["no"]))
                    if m["shell_table"]["source"] == "none":
                        self.assertFalse(m["boxes"] or any(g["hurt"] for g in m["geometry"]["records"]))
                    for g in m["geometry"]["records"]:
                        self.assertLessEqual(set(g["hurt"]), {"head"})
                else:
                    self.assertNotIn("shell_table", m)
                for sp in m.get("projectiles", []):
                    self.assertEqual(len(sp["pos"]), 2)
                    self.assertIsInstance(sp["turned"], bool)

    def test_links_both_ways(self):
        n = 0
        for cid, moves in self.by.items():
            for key, m in moves.items():
                for sp in m.get("projectiles", []):
                    for step, (p, after) in enumerate(sp["chain"]):
                        e = {"kind": m["kind"], "no": m["no"], "frame": sp["frame"], "step": step, "after": after}
                        self.assertIn(e, moves[("proj", p)]["spawned_by"], (cid, key))
                        n += 1
                for e in m.get("spawned_by", []):
                    src = moves[(e["kind"], e["no"])]
                    self.assertTrue(any(sp["frame"] == e["frame"] and e["step"] < len(sp["chain"]) and sp["chain"][e["step"]][0] == key[1]
                                        for sp in src["projectiles"]), (cid, key, e))
        self.assertGreater(n, 20)


if __name__ == "__main__":
    unittest.main()
