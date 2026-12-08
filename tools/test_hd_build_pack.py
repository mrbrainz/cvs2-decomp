#!/usr/bin/env python3
"""P125 recipe packs: parsing (hd_recipes.load_pack), the post-processing rules (hd_post) and the builder
(hd_build_pack). Synthetic data only, no disc. The last two classes need numpy and Pillow."""
import argparse, contextlib, copy, importlib.util, io, json, os, pathlib, struct, sys, tempfile, unittest
from unittest import mock
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hd_recipes

SAMPLE = os.path.join(hd_recipes.HERE, "hd_recipes", "sample-pack.toml")
HAVE = all(importlib.util.find_spec(m) for m in ("numpy", "PIL"))
if HAVE:
    import numpy as np
    from PIL import Image
    import hd_build_pack as hbp
    import hd_post


class ParseTest(unittest.TestCase):
    def setUp(self):
        self.r = hd_recipes.load_pack(SAMPLE)

    def refused(self, change, text):
        r = copy.deepcopy(self.r)
        change(r)
        with self.assertRaisesRegex(hd_recipes.RecipeError, text):
            hd_recipes.validate(r)
            hd_recipes.validate_pack(r)

    def test_sample(self):
        self.assertEqual((self.r["pack"]["id"], self.r["scale"]), ("sample-recipe-pack", 4))
        self.assertNotIn("char_sprite", self.r["pack"]["classes"])

    def test_pack_table(self):
        self.refused(lambda r: r.pop("pack"), r"no \[pack\]")
        self.refused(lambda r: r["pack"].update(id="../evil"), "pack.id")
        self.refused(lambda r: r["pack"].update(id=".."), "pack.id")
        self.refused(lambda r: r["pack"].update(pixels="x"), "pack.pixels")
        self.refused(lambda r: r["pack"].update(classes=["char_sprite"]), "character sprites")
        self.refused(lambda r: r["pack"].update(keys=["ss/349/chars/"]), "not a tex/ key")
        self.refused(lambda r: r["pack"].update(classes=["portrait"]), "no ladder for class portrait")
        self.refused(lambda r: r.update(scale=9), "scale")
        self.refused(lambda r: r.update(blob={}), "unknown tables")

    def test_recipes(self):
        rc = lambda r: r["recipe"]["resample-indexed"]
        self.refused(lambda r: rc(r).update(method="manual"), "cannot be in a recipe pack")
        self.refused(lambda r: rc(r).update(data=1), "unknown fields")
        self.refused(lambda r: rc(r)["params"].update(command="rm -rf"), "list of strings")
        self.refused(lambda r: rc(r)["params"].update(command=["up", "{in}"]), "{in} and {out}")
        self.refused(lambda r: rc(r)["params"].pop("version"), "params.version")
        self.refused(lambda r: rc(r)["post"].pop(1), "exact_scale")
        self.refused(lambda r: rc(r)["post"].pop(0), "go together")
        self.refused(lambda r: rc(r)["post"].pop(), "must end with one")
        self.refused(lambda r: rc(r)["post"].pop(2), "needs alpha_from_source")
        self.refused(lambda r: rc(r)["pre"][0].pop("axes"), "axes")
        self.refused(lambda r: rc(r)["post"][3].update(index0="maybe"), "index0")

    def test_no_data(self):
        with open(SAMPLE, "rb") as f:
            good = f.read()
        hd_recipes.check_no_data(good)
        for extra, text in ((b"\n# " + b"4f" * 33, "encoded data"), (b"\n# \xff\xfe", "UTF-8"), (b"\0", "control"),
                            (b"\n#" + b" x" * 40000, "limit")):
            with self.assertRaisesRegex(hd_recipes.RecipeError, text):
                hd_recipes.check_no_data(good + extra)
        self.refused(lambda r: r["recipe"]["resample-indexed"]["params"].update(table=list(range(16))), "list too long")
        self.refused(lambda r: r["pack"].update(description="a b " * 200), "string of 800")


def texture(idx, palette, fmt="psmt8", alpha="opaque", tile="none", cls="stage", key="tex/afs02_900_0"):
    idx = np.array(idx, np.uint8)
    rgba = np.array(palette, np.uint8)[idx]
    return {"key": key, "class": cls, "w": idx.shape[1], "h": idx.shape[0], "format": fmt, "alpha": alpha, "tile": tile,
            "sha256": key, "source_png": hd_post.encode_rgba(rgba), "indices": idx.tobytes(), "palette": palette}


def snap(post, pre=(), method="fake", scale=4, override=None):
    return {"name": "t", "version": 1, "method": method, "params": {}, "pre": list(pre), "post": list(post), "scale": scale,
            "override": override or {}, "sha256": "s"}


INDEXED = [{"op": "wrap_crop"}, {"op": "exact_scale"}, {"op": "alpha_from_source", "mode": "smooth"}, {"op": "reindex"}, {"op": "png_indexed"}]
PAL = [(0, 0, 0, 255), (255, 0, 0, 255), (0, 255, 0, 255), (0, 0, 255, 255)] + [(9, 9, 9, 255)] * 12


@unittest.skipUnless(HAVE, "numpy and Pillow not installed")
class RulesTest(unittest.TestCase):
    def run_job(self, job, rc, up):
        _, png, meta = hd_post.process({**job, "recipe": rc}, {"fake": up}, full=False)
        return png, meta

    def test_palette_and_index0(self):
        idx = [[0, 1, 1, 2], [0, 1, 2, 2], [3, 3, 2, 0], [3, 0, 2, 2]]
        for fmt, depth, pal in (("psmt4", 4, PAL), ("psmt8", 8, PAL + [(1, 2, 3, 255)] * 240)):
            job = texture(idx, pal, fmt)
            png, meta = self.run_job(job, snap(INDEXED), lambda rgb, rc: hd_post.lanczos(rgb, 4))
            self.assertEqual(meta["checks"]["hard"], [])
            chunks = dict(hd_post.png_chunks(png))
            self.assertEqual(struct.unpack(">IIBB", chunks[b"IHDR"][:10]), (16, 16, depth, 3))
            self.assertEqual(chunks[b"PLTE"], b"".join(bytes(c[:3]) for c in pal))
            out, src = hd_post.decode_indexed(png), hd_post.nearest(np.array(idx), 4)
            self.assertTrue(np.array_equal(out == 0, src == 0))            # index 0 exactly where the source has it
            self.assertFalse(np.array_equal(out, src))                     # and the rest is not just 4 x 4 blocks
            self.assertLessEqual(set(np.unique(out)), {0, 1, 2, 3})
            bad = out.copy(); bad[0, 0] = 1
            rc = {**job, "recipe": snap(INDEXED)}
            self.assertIn("index 0 differs", hd_post.checks(hd_post.encode_palette(bad, pal, depth), rc, full=False)["hard"][0])
            swapped = [pal[1], pal[0], *pal[2:]]
            self.assertIn("original palette", hd_post.checks(hd_post.encode_palette(out, swapped, depth), rc, full=False)["hard"][0])

    def test_index0_free_and_ties(self):
        idx = np.array([[0, 1]], np.uint8)
        white = np.full((4, 8, 4), 255, np.uint8)
        pal = [(255, 255, 255, 255), (0, 0, 0, 255)]
        self.assertEqual(hd_post.reindex_texture(white, idx, pal, 4).tolist(), [[0] * 4 + [1] * 4] * 4)
        self.assertEqual(hd_post.reindex_texture(white, idx, pal, 4, clamp0=False).max(), 0)
        same = [(0, 0, 0, 255), (5, 5, 5, 255), (5, 5, 5, 255)]            # equal colours keep the pixel's own index
        out = hd_post.reindex_texture(np.full((4, 8, 4), 5, np.uint8), np.array([[1, 2]], np.uint8), same, 4)
        self.assertEqual(out.tolist(), [[1] * 4 + [2] * 4] * 4)

    def test_transparent_index_by_alpha(self):
        pal = [(0, 0, 0, 255), (0, 0, 0, 0), (0, 0, 0, 255)]               # same RGB, only the alpha tells them apart
        out = np.zeros((4, 8, 4), np.uint8); out[:, 3:, 3] = 255
        got = hd_post.reindex_texture(out, np.array([[1, 2]], np.uint8), pal, 4)
        self.assertEqual(got.tolist(), [[1] * 3 + [2] * 5] * 4)

    def test_exact_size(self):
        job = texture([[1, 2], [2, 1]], PAL, "psmt4")
        wrong = lambda rgb, rc: np.zeros((rgb.shape[0] * 4 + 3, rgb.shape[1] * 2, 3), np.uint8)
        for pre in ((), ({"op": "wrap_pad", "px": 2, "axes": "uv"},)):
            png, meta = self.run_job(job, snap(INDEXED, pre), wrong)
            self.assertEqual(hd_post.decode_indexed(png).shape, (8, 8))
            self.assertTrue(any("resized" in n for n in meta["notes"]))

    def test_wrap_seam(self):
        """A ramp that is continuous across its left and right edge stays so; a texture that does not tile is not padded."""
        ramp = [(v, v, v, 255) for v in (10, 60, 110, 160, 210, 160, 110, 60)]
        job = texture([list(range(8))] * 8, ramp + PAL[:8], "psmt4")
        post = [{"op": "wrap_crop"}, {"op": "exact_scale"}, {"op": "alpha_from_source"}, {"op": "png_rgba"}]
        pre = [{"op": "wrap_pad", "px": 4, "axes": "source"}]
        seen = []
        def up(rgb, rc):
            seen.append(rgb.shape[:2]); return hd_post.lanczos(rgb, 4)
        def seam(tile, override=None):
            png, _ = self.run_job({**job, "tile": tile}, snap(post, pre, override=override), up)
            a = hd_post.decode_rgba(png).astype(int)
            return abs(int(a[16, 0, 0]) - int(a[16, -1, 0]))
        plain, wrapped = seam("none"), seam("u")
        self.assertEqual(seen, [(8, 8), (16, 16)])
        self.assertLess(wrapped, plain / 2)
        self.assertEqual(seam("none", {"tiles": True}), wrapped)           # the recipe's per-key setting wins

    def test_pad_axes(self):
        a = np.array([[1, 2], [3, 4]])
        self.assertEqual(hd_post.pad_axes(a, 1, "u").tolist(), [[2, 1, 2, 1], [2, 1, 2, 1], [4, 3, 4, 3], [4, 3, 4, 3]])
        self.assertEqual(hd_post.pad_axes(a, 1, "v").tolist(), [[3, 3, 4, 4], [1, 1, 2, 2], [3, 3, 4, 4], [1, 1, 2, 2]])


@unittest.skipUnless(HAVE, "numpy and Pillow not installed")
class BuilderTest(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory(); self.addCleanup(tmp.cleanup)
        self.tmp = pathlib.Path(tmp.name)
        self.r = hd_recipes.load_pack(SAMPLE)
        for rc in self.r["recipe"].values():
            rc["params"]["version"] = hbp.PIL.__version__

    def test_select(self):
        t = lambda key, cls, fmt="psmt8", **k: {"key": key, "class": cls, "format": fmt, **k}
        cat = {"textures": [t("tex/a_0", "stage"), t("tex/b_0", "menu"), t("tex/b_1", "menu", "rgba32"),
                            t("tex/c_0", "other", unused=True), t("tex/d_0", "portrait")], "sprite_sets": [{"chars": [{"key": "ss/1"}]}]}
        items, passed = hbp.select(cat, {"classes": ["stage", "other"], "keys": ["tex/b_"]})
        self.assertEqual(([i["key"] for i in items], passed), (["tex/a_0", "tex/b_0"], ["tex/b_1", "tex/c_0"]))

    def test_commands_and_two_equal_packs(self):
        """The sample's own commands run; two builds have one hash; the manifest is what the game reads."""
        items = [texture([[0, 1, 2, 3]] * 4, PAL, "psmt4", cls="hud_font", key="tex/afs02_900_0"),
                 texture([[3, 1], [2, 0]], PAL, "psmt4", tile="uv", key="tex/afs02_901_0")]
        src = {t["key"]: {k: t.pop(k) for k in ("source_png", "indices", "palette")} for t in items}
        snaps = hbp.assign(self.r, items)
        ups, versions = hbp.prepare_upscalers({s["name"]: s for s in snaps.values()}, argparse.Namespace(any_version=False))
        hashes = []
        for n in ("a", "b"):
            out = self.tmp / n
            out.mkdir()
            results, unique = hbp.render(items, snaps, src, ups, 2)
            with mock.patch.object(hbp.hd_pack_index, "main", return_value=0):
                entries, failed = hbp.write_pack(out, self.r, "f", items, snaps, results, versions)
            hashes.append(hbp.tree_hash(out))
        self.assertEqual((unique, sorted(entries), failed), (2, ["tex/afs02_900_0", "tex/afs02_901_0"], {}))
        self.assertEqual(hashes[0], hashes[1])
        plugin = json.loads((out / "plugin.json").read_text())
        self.assertEqual((plugin["kind"], plugin["texture_pack"]), ("texture-pack", {"scale": 4, "content": "recipe-built", "manifest": "manifest.json"}))
        for key, e in entries.items():
            self.assertEqual(hbp.hashlib.sha256((out / (key + ".png")).read_bytes()).hexdigest(), e["post_sha256"])
        self.assertTrue(hbp.made_here(out))

    def test_version_and_failure(self):
        p = self.r["recipe"]["resample-rgba"]["params"]
        self.assertIn(hbp.PIL.__version__, hbp.command_version("x", p))
        p["version"] = "0.0.1"
        with self.assertRaisesRegex(hbp.PackError, "needs upscaler version"):
            hbp.command_version("x", p)
        self.assertIn("Pillow", hbp.command_version("x", p, any_version=True))
        with self.assertRaisesRegex(hbp.PackError, "not found"):
            hbp.command_version("x", {**p, "version_command": ["no-such-upscaler-p125"]})
        rc = {"name": "x", "scale": 4, "params": {"command": ["{python}", "-c", "import sys; sys.exit('boom')", "{in}", "{out}"]}}
        with self.assertRaisesRegex(hbp.PackError, "no output: boom"):
            hbp.run_command(np.zeros((2, 2, 3), np.uint8), rc)

    def test_trust_and_foreign_folder(self):
        outside = self.tmp / "r.toml"
        outside.write_bytes(pathlib.Path(SAMPLE).read_bytes())
        def run(*argv):
            err = io.StringIO()
            with contextlib.redirect_stderr(err):
                return hbp.main([*argv, "--plugins", str(self.tmp / "plugins"), "--disc", str(self.tmp / "none")]), err.getvalue()
        code, err = run(str(outside))
        self.assertEqual(code, 1); self.assertIn("--trust", err)
        self.assertIn("pass --iso", run(str(outside), "--trust")[1])
        mine = self.tmp / "plugins/sample-recipe-pack"
        mine.mkdir(parents=True); (mine / "art.png").write_bytes(b"mine")
        self.assertIn("not made by this tool", run(SAMPLE)[1])
        self.assertEqual((mine / "art.png").read_bytes(), b"mine")

    def test_install_replaces_own_pack(self):
        dest = self.tmp / "p"
        for v in "12":
            new = self.tmp / ("new" + v)
            new.mkdir(); (new / "manifest.json").write_text(json.dumps({"build": {"tool": hbp.TOOL}, "v": v}))
            hbp.install(new, dest)
        self.assertEqual(json.loads((dest / "manifest.json").read_text())["v"], "2")
        self.assertEqual([p.name for p in self.tmp.iterdir()], ["p"])

    def test_plugins_dir(self):
        env = {"HOME": str(self.tmp)}
        self.assertEqual(hbp.plugins_dir(env, "darwin"), self.tmp / "Library/Application Support/cvs2/plugins")
        self.assertEqual(hbp.plugins_dir(env, "linux"), self.tmp / ".local/share/cvs2/plugins")
        (self.tmp / "game.ini").write_text("# x\nsave=/elsewhere\n")
        self.assertEqual(hbp.plugins_dir({"PORT_SAVE_DIR": str(self.tmp)}, "linux"), pathlib.Path("/elsewhere/plugins"))
        self.assertEqual(hbp.plugins_dir({"CVS2_PLUGIN_DIR": "/dev/packs"}, "linux"), pathlib.Path("/dev/packs"))


if __name__ == "__main__":
    unittest.main()
