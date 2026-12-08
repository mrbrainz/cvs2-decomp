"""P113: catalogue keys are stable, match the export paths, and classes follow the loader tables (synthetic, no disc)."""
import json
import os
import struct
import tempfile
import unittest
from unittest import mock

import hd_catalogue as hc
import hd_scroll as hs
import tex
from test_assets import opaque_palette, synthetic_set, tim2


def container(*parts):
    """Offset-table container (tex.offset_table): u32 offsets, then the parts."""
    head = 4 * len(parts); offs = []; body = b""
    for p in parts:
        offs.append(head + len(body)); body += p
    return struct.pack(f"<{len(parts)}I", *offs) + body


PIC_A = tim2(3, 2, 1, bytes((1, 2, 3, 0x80, 4, 5, 6, 0x80)))
PIC_B = tim2(4, 2, 1, bytes((0x10,)), struct.pack("<16H", *([0, 0x801F] + [0] * 14)), clut_t=1, clut_n=16)
STAGE, LOAD_IDS = {491}, {297: 0x02, 251: 0x0B, 242: 0x07}


class TextureKeys(unittest.TestCase):
    def test_keys_equal_export_names_and_are_stable(self):
        d = container(PIC_A, PIC_B)
        a = hc.texture_items(242, d, STAGE, LOAD_IDS)
        self.assertEqual([t["key"] for t in a], ["tex/afs02_242_0_0", "tex/afs02_242_1_0"])
        self.assertEqual(a, hc.texture_items(242, bytes(d), STAGE, LOAD_IDS))
        with tempfile.TemporaryDirectory() as out:
            for name, img in tex.walk(d, "afs02_242"):
                tex.export(name, img, out)
            self.assertEqual(sorted("tex/" + f[:-4] for f in os.listdir(out)), sorted(t["key"] for t in a))
        self.assertEqual((a[0]["format"], a[0]["alpha"], a[1]["format"], a[1]["clut"]), ("rgba32", "opaque", "psmt4", 16))

    def test_hash_follows_pixels_not_position(self):
        moved = hc.texture_items(242, container(bytes(16), PIC_A), STAGE, LOAD_IDS)
        base = hc.texture_items(242, container(PIC_A), STAGE, LOAD_IDS)
        self.assertEqual(moved[-1]["sha256"], base[0]["sha256"])
        changed = hc.texture_items(242, container(PIC_A.replace(bytes((1, 2, 3)), bytes((9, 2, 3)))), STAGE, LOAD_IDS)
        self.assertNotEqual(changed[0]["sha256"], base[0]["sha256"])

    def test_font_key(self):
        (t,) = hc.texture_items(None, PIC_A, STAGE, LOAD_IDS, "FONT8_8")
        self.assertEqual((t["key"], t["class"]), ("tex/FONT8_8_0", "other"))
        self.assertTrue(t["unused"])


class Classes(unittest.TestCase):
    def test_texture_class(self):
        cls = lambda e: hc.texture_class(e, STAGE, LOAD_IDS)[0]
        self.assertEqual([cls(e) for e in (16, 17, 124, 125, 491, 297, 251, 242, 0)],
                         ["other", "portrait", "portrait", "other", "stage", "effect", "hud_font", "menu", "hud_font"])

    def test_unused_and_wrap(self):
        (dead,) = hc.texture_items(494, PIC_A, STAGE, LOAD_IDS)
        self.assertEqual((dead["class"], dead["unused"], dead["evidence"]), ("other", True, "unused: no loader (alternate of 513)"))
        self.assertNotIn("wrap", dead)
        (live,) = hc.texture_items(491, PIC_A, STAGE, LOAD_IDS)
        self.assertEqual(live["wrap"], "repeat")
        self.assertNotIn("unused", live)

    def test_face_chr(self):
        self.assertEqual(hc.face_chr(0x00), (0, "left"))
        self.assertEqual(hc.face_chr(0x5F), (0x2F, "right"))
        self.assertEqual(hc.face_chr(0x60), (0x08, "variant 0"))
        self.assertEqual(hc.face_chr(0x6B), (0x2F, "variant 1"))

    def test_tables_from_elf_words(self):
        words = {hc.PL_PAK_TBL + 2 * i: 349 + 3 * i for i in range(48)}
        words.update({hc.STG_BIN_ENG + 2 * i: 491 + i for i in range(22)})
        words.update({hc.LOAD_FILE_ENG + 4 * 2: 297, hc.LOAD_FILE_ENG + 4 * 2 + 2: 298})
        pak, stage, ids = hc.tables(lambda a: words.get(a, 0))
        self.assertEqual((pak[0], pak[28], len(pak)), (349, 433, 48))
        self.assertIn(512, stage)
        self.assertEqual((ids[297], ids[298], ids[0xE5], ids[0xFD]), (2, 2, 4, 0x22))

    def test_load_ids_without_a_case_and_fixed_model(self):
        words = {hc.LOAD_FILE_ENG + 4: 239, hc.LOAD_FILE_ENG + 6: 240, hc.LOAD_FILE_ENG + 4 * 0x2E: 194,
                 hc.LOAD_FILE_ENG + 4 * 0x2E + 2: 193, hc.LOAD_FILE_ENG + 4 * 0x35: 194, hc.LOAD_FILE_ENG + 4 * 0x35 + 2: 195}
        u16 = lambda a: words.get(a, 0)
        ids = hc.tables(u16)[2]
        self.assertIn(193, ids)
        self.assertNotIn(195, ids)
        self.assertEqual([p for p in hc.model_pairs(u16) if p[1]], [(194, 193), (238, 240)])


def chunk(kind, count, data):
    return struct.pack("<3I", kind, count, 12 + len(data)) + data


def model_file(st, tex_idx, tex_ids):
    """Model file: one 4-vertex strip with ST `st`, one material naming AMO texture `tex_idx`."""
    mesh = (chunk(0x100, 1, struct.pack("<5I", 4, 0, 1, 2, 3)) + chunk(0x200, 1, struct.pack("<I", 0)) +
            chunk(0x400, 1, struct.pack("<I", 0)) + chunk(0x4000, 4, b"".join(struct.pack("<2f", *p) for p in st)))
    mat = bytearray(0x104)
    struct.pack_into("<I", mat, 0x34, 1); struct.pack_into("<I", mat, 0x100, tex_idx)
    body = (chunk(1, 1, chunk(2, 4, mesh)) + chunk(2, 1, chunk(0, 1, bytes(mat))) +
            chunk(4, len(tex_ids), b"".join(chunk(0, 1, struct.pack("<3I", t, 64, 64)) for t in tex_ids)))
    return struct.pack("<4I", 16, 0, 0, 0) + struct.pack("<3I", 7, 3, 12 + len(body)) + body


class Tiles(unittest.TestCase):
    RECORDS = [(64, 64, 0x40), (64, 64, 0x80)]

    def tiles(self, u, v):
        return hc.model_tiles(model_file([(u[0], v[0]), (u[1], v[0]), (u[0], v[1]), (u[1], v[1])], 1, [0, 1]), self.RECORDS)

    def test_st_across_a_texture_edge(self):
        self.assertEqual(self.tiles((0, 1), (0, 1)), {1: set()})          # material -> AMO texture 1 -> record 1
        self.assertEqual(self.tiles((0, 2), (0, 1)), {1: {"u"}})
        self.assertEqual(self.tiles((-0.5, 0.5), (0, 3)), {1: {"u", "v"}})
        self.assertEqual(self.tiles((1, 2), (-0.005, 1.005)), {1: set()})  # another whole copy; under a texel over

    def test_add_tiles_names_the_record_picture(self):
        arc = struct.pack("<hhIII", 64, 64, 0x10001, 0x20, 0) + struct.pack("<hhIII", -1, -1, 0, 0, 0)
        model = model_file([(0, 0), (2, 0), (0, 1), (2, 1)], 0, [0])
        read = {497: model, 498: arc}.get
        hit, other = {"key": "tex/afs02_498_20_0"}, {"key": "tex/afs02_498_99_0"}
        hc.add_tiles([hit, other], [(497, 498)], read)
        self.assertEqual((hit.get("tile"), other.get("tile")), ("u", None))
        hit = {"key": "tex/afs02_498_m20_0"}
        with mock.patch.object(hc.tex, "try_melt", return_value=arc):
            hc.add_tiles([hit], [(497, 498)], read)
        self.assertEqual(hit["tile"], "u")


def with_tree(model, flags, nodes, roots):
    """model_file with render flags at +0x20 and an AHI: nodes = [(child, sibling, mesh)], roots = node per tree."""
    block = lambda kind, body: struct.pack("<3I", kind, 1, 12 + len(body)) + body
    ahi = block(0, struct.pack(f"<{len(roots)}I", *roots))
    ahi = bytearray(ahi); struct.pack_into("<I", ahi, 4, len(roots))
    for i, (child, sib, mesh) in enumerate(nodes):
        body = bytearray(0x48)
        struct.pack_into("<HHiii", body, 0, i, 0, -1, child, sib); struct.pack_into("<H", body, 0x40, mesh)
        ahi += block(0x40000002, bytes(body))
    amo = model[16:]
    head = struct.pack("<4I", 0x40, 0x40 + len(amo), 0x20, len(flags)) + bytes(16) + struct.pack(f"<{len(flags)}I", *flags)
    return head.ljust(0x40, b"\0") + amo + struct.pack("<3I", 0xC0000000, 1 + len(nodes), 0) + bytes(ahi)


class Scroll(unittest.TestCase):
    MODEL = model_file([(0, 0), (1, 0), (0, 1), (1, 1)], 0, [0])
    ARC = struct.pack("<hhIII", 64, 64, 0x10001, 0x20, 0) + struct.pack("<hhIII", -1, -1, 0, 0, 0)

    def scroll(self, flags, site_ids, key="tex/afs02_498_20_0"):
        d = with_tree(self.MODEL, [flags], [(-1, -1, 0)], [0])
        pair = {hc.STG_BIN_ENG + 4 * 3: 497, hc.STG_BIN_ENG + 4 * 3 + 2: 498}
        items = [{"key": key}, {"key": "tex/afs02_498_99_0"}]
        hc.add_scroll(items, [("fn", 0x123ABC, ("st3",), [site_ids])], pair.get, {497: d, 498: self.ARC}.get)
        return [t.get("scroll") for t in items]

    def test_marks_the_drawn_picture_with_the_store_address(self):
        self.assertEqual(self.scroll(2, {0}), [["fn 0x123ABC"], None])
        self.assertEqual(self.scroll(1, {0}), [None, None])   # render flag bit 1 clear: no ST shift

    def test_a_site_that_names_nothing_fails_the_build(self):
        with self.assertRaises(ValueError):
            self.scroll(2, {1})                               # no such tree
        with mock.patch.object(hc.tex, "try_melt", return_value=self.ARC), self.assertRaises(ValueError):
            self.scroll(2, {0}, "tex/afs02_498_77_0")         # record without a catalogue picture

    def test_tree_walk_takes_the_child_then_never_climbs_back(self):
        nodes = [(1, 3, 0xFFFF), (-1, 2, 5), (-1, -1, 6), (-1, -1, 7)]
        self.assertEqual(hs.tree_meshes(with_tree(self.MODEL, [2], nodes, [0, 3]), 0), [5, 6])
        self.assertEqual(hs.tree_meshes(with_tree(self.MODEL, [2], nodes, [0, 3]), 1), [7])

    def test_rows_filter_by_handler_and_follow_the_pointer(self):
        mem = struct.pack("<I", 0x1008) + bytes(4) + bytes((7, 1, 8, 2, 9, 1))
        read = lambda a, n: mem[a - 0x1000:a - 0x1000 + n]
        rows = hs.Rows(0x1000, 3, "2B", lambda r: r[1] == 1, deref=True)
        self.assertEqual(hs.site_models(("fn", 0, (), [rows, {3}]), read), {3, 7, 9})

    def test_every_site_has_its_own_address_and_a_place(self):
        stores = [s[1] for s in hs.SITES]
        self.assertEqual(len(stores), len(set(stores)))
        self.assertTrue(all(0x100000 <= a < 0x370000 and a % 4 == 0 for a in stores))
        self.assertTrue(all(s[2] and s[3] and not set(s[2]) & set(hc.LOAD_IDS_DEAD) for s in hs.SITES))


class SpriteSets(unittest.TestCase):
    GOOD = bytes([0, 0, 1, 1]) + bytes([0x00]) + bytes(32)   # 8x8, literal zeros

    def test_char_keys_hashes_and_skips(self):
        d = synthetic_set([self.GOOD, bytes([0, 0, 2, 1]) + bytes([0x00]) + bytes(32), bytes([3, 0, 3, 0])],
                          [[(0, 0, 0, 0)]], opaque_palette(240))
        with mock.patch.object(hc.afs, "entry", return_value=d):
            s = hc.sprite_set((28, 433))
            again = hc.sprite_set((28, 433))
        self.assertEqual(s, again)
        self.assertEqual(s["wrap"], "region_clamp")
        self.assertEqual((s["code"], s["evidence"]), ("YUR", "pl_pak_tbl[28] at 0x3CC188 = 433"))
        self.assertEqual([c["key"] for c in s["chars"]], ["ss/433/chars/0000_8x8"])
        self.assertEqual(len(s["skipped"]), 2)   # 16x8 truncated data, 24x0 empty header

    def test_not_a_set(self):
        with mock.patch.object(hc.afs, "entry", return_value=bytes(0x40)):
            with self.assertRaises(ValueError):
                hc.sprite_set((0, 349))


class CatalogueFile(unittest.TestCase):
    def cat(self):
        textures = hc.texture_items(242, container(PIC_A, PIC_B), STAGE, LOAD_IDS)
        sets = [{"set": 433, "class": "char_sprite", "chars": [{"key": "ss/433/chars/0000_8x8", "w": 8, "h": 8, "sha256": "ab"}]}]
        c = {"version": 1, "textures": textures, "sprite_sets": sets}
        c["counts"] = hc.counts(c)
        return c

    def test_write_roundtrip_counts_and_diff(self):
        c = self.cat()
        with tempfile.TemporaryDirectory() as d:
            hc.write(c, f"{d}/cat.json")
            with open(f"{d}/cat.json") as f:
                back = json.load(f)
        self.assertEqual(back, c)
        self.assertEqual((c["counts"]["menu"]["images"], c["counts"]["char_sprite"]["unique"]), (2, 1))
        self.assertEqual(hc.diff(c, back), [])
        back["textures"][0]["sha256"] = "00"; del back["textures"][1]
        self.assertEqual(hc.diff(c, back), ["only in A: tex/afs02_242_1_0", "hash differs: tex/afs02_242_0_0"])

    def test_check_against_exports(self):
        c = self.cat()
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(f"{d}/tex"); os.makedirs(f"{d}/ss/433/chars"); os.makedirs(f"{d}/ss/433/frames")
            tex.write_png(f"{d}/tex/afs02_242_0_0.png", 2, 1, bytes(8))
            tex.write_png(f"{d}/tex/afs02_242_1_0.png", 1, 1, bytes(4))        # wrong size
            tex.write_png(f"{d}/tex/afs02_508_b24e_0.png", 1, 1, bytes(4))     # stale export, no key
            tex.write_png(f"{d}/ss/433/frames/0000.png", 1, 1, bytes(4))       # reference only, ignored
            missing, wrong, extra = hc.check(c, d)
        self.assertEqual(missing, ["ss/433/chars/0000_8x8"])
        self.assertEqual(wrong, ["tex/afs02_242_1_0: 1x1, catalogue 2x1"])
        self.assertEqual(extra, ["tex/afs02_508_b24e_0.png"])


if __name__ == "__main__":
    unittest.main()
