"""P132: HD pipeline coordinator protocol, recovery, review, recipes and automatic approval (P137) (stdlib), post-processing and checks (numpy +
Pillow; skipped without them: run with the ComfyUI venv python). Synthetic data only, no disc bytes."""
import base64, hashlib, http.server, json, os, struct, tempfile, threading, unittest, urllib.error, urllib.request, zlib

import hd_coord
from hd_coord import read_bytes, write_bytes
import hd_recipes

try:
    import numpy as np
    import hd_post
except ImportError:   # plain python3: coordinator tests only
    np = None


def png_bytes(w, h, rgba):
    raw = b"".join(b"\0" + rgba[y * w * 4:(y + 1) * w * 4] for y in range(h))
    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))


CATALOGUE = {
    "textures": [
        {"key": "tex/afs02_017_0_0", "w": 72, "h": 72, "format": "psmt8", "alpha": "binary", "class": "portrait", "sha256": "p1"},
        {"key": "tex/afs02_017_0_1", "w": 72, "h": 72, "format": "psmt8", "alpha": "opaque", "class": "portrait", "sha256": "p2"},
        {"key": "tex/afs02_517_m120_0", "w": 4, "h": 4, "format": "psmt8", "alpha": "opaque", "class": "stage", "sha256": "s1"},
        {"key": "tex/afs02_105_2_0", "w": 4, "h": 4, "format": "psmt8", "alpha": "opaque", "class": "portrait", "sha256": "p3"},
        {"key": "tex/afs02_515_m14b20_0", "w": 4, "h": 4, "format": "psmt8", "alpha": "opaque", "class": "stage", "sha256": "s2"}],
    "sprite_sets": [{"set": 433, "class": "char_sprite", "format": "psmt4", "palette_sha256": "pal", "chars": [
        {"key": "ss/433/chars/0000_8x8", "w": 8, "h": 8, "sha256": "c0"},
        {"key": "ss/433/chars/0001_8x8", "w": 8, "h": 8, "sha256": "c0"},     # duplicate pixels: follows 0000
        {"key": "ss/433/chars/0002_8x8", "w": 8, "h": 8, "sha256": "c2"}]}]}

PALETTE = [[0, 0, 0, 0]] + [[k * 16, 255 - k * 16, 40, 255] for k in range(1, 16)]


class Clock:
    def __init__(self):
        self.t = 1000.0

    def __call__(self):
        return self.t


def fake_source(item):
    w, h = item["w"], item["h"]
    png = png_bytes(w, h, bytes([200, 100, 50, 255]) * (w * h))
    if item["class"] == "char_sprite":
        idx = bytes(((x + y) % 3) for y in range(h) for x in range(w))
        return png, {"indices": idx, "palette": PALETTE}
    return png, {}


def candidate_png(w, h):
    return png_bytes(w, h, bytes([1, 2, 3, 255]) * (w * h))


def meta_for(raw, post, hard=(), flags=()):
    return {"raw_sha256": hashlib.sha256(raw).hexdigest(), "post_sha256": hashlib.sha256(post).hexdigest(),
            "checks": {"hard": list(hard), "soft": {}, "flags": list(flags)}, "seconds": {"method": 1.5}}


class CoordinatorCase(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.hd = os.path.join(self.tmp.name, "hd")
        os.makedirs(self.hd)
        with open(os.path.join(self.hd, "catalogue.json"), "w") as f:
            json.dump(CATALOGUE, f)
        self.clock = Clock()
        self.co = hd_coord.Coordinator(hd=self.hd, assets=self.tmp.name, now=self.clock, source=fake_source)

    def tearDown(self):
        self.co.db.close()
        self.tmp.cleanup()

    def submit(self, worker, job, hard=()):
        post = candidate_png(job["w"] * 4, job["h"] * 4)
        return self.co.result(worker, job["id"], job["lease_gen"], post, post, meta_for(post, post, hard))


class Protocol(CoordinatorCase):
    def test_disjoint_claims_and_one_open_job_per_key(self):
        self.assertEqual(self.co.enqueue([i["key"] for i in CATALOGUE["textures"][:3]]), (3, 3))
        a = self.co.claim("main", ["seedvr2"]); b = self.co.claim("mini", ["seedvr2"]); c = self.co.claim("main", ["seedvr2"])
        self.assertEqual(len({a["key"], b["key"], c["key"]}), 3)
        self.assertIsNone(self.co.claim("mini", ["seedvr2"]))
        with self.assertRaises(Exception):
            self.co.db.execute("INSERT INTO jobs(key, state) VALUES(?, 'queued')", (a["key"],))
        self.assertIsNone(self.co.claim("main", ["lanczos"]))            # methods filter

    def test_expired_lease_is_reclaimed_and_late_result_refused(self):
        self.co.enqueue(["tex/afs02_017_0_0"])
        a = self.co.claim("mini", ["seedvr2"])
        self.clock.t += 60
        self.co.heartbeat("mini", a["id"], a["lease_gen"])                # extends to +120 from here
        self.clock.t += hd_coord.LEASE_TTL + 1
        self.assertEqual(self.co.reclaim(), 1)
        with self.assertRaises(hd_coord.Conflict):
            self.co.heartbeat("mini", a["id"], a["lease_gen"])
        self.clock.t += hd_coord.BACKOFF + 1
        b = self.co.claim("main", ["seedvr2"])
        self.assertEqual((b["id"], b["lease_gen"]), (a["id"], a["lease_gen"] + 1))
        with self.assertRaises(hd_coord.Conflict):
            self.submit("mini", a)                                        # interrupted worker comes back late
        self.assertTrue(os.listdir(os.path.join(self.hd, "pipeline", "orphans")))
        self.assertEqual(self.co.db.execute("SELECT count(*) FROM events WHERE kind = 'stale_result'").fetchone()[0], 1)
        cid, state = self.submit("main", b)
        self.assertEqual(state, "in_review")
        n = self.co.db.execute("SELECT count(*) FROM candidates WHERE key = ?", (a["key"],)).fetchone()[0]
        self.assertEqual(n, 1)

    def test_transient_failures_back_off_then_quarantine_and_requeue(self):
        self.co.enqueue(["tex/afs02_017_0_0"])
        for k in range(hd_coord.MAX_FAILURES):
            j = self.co.claim("main", ["seedvr2"])
            self.assertIsNotNone(j, k)
            self.co.fail("main", j["id"], j["lease_gen"], "ComfyUI down", transient=True)
            self.assertIsNone(self.co.claim("main", ["seedvr2"]))         # backing off
            self.clock.t += hd_coord.BACKOFF * 2 ** k + 1
        st = self.co.status()
        self.assertEqual((st["items"], st["jobs"]), ({"quarantined": 1}, {"quarantined": 1}))
        self.co.requeue("tex/afs02_017_0_0")
        self.assertIsNotNone(self.co.claim("main", ["seedvr2"]))

    def test_permanent_failure_quarantines_at_once(self):
        self.co.enqueue(["tex/afs02_017_0_0"])
        j = self.co.claim("main", ["seedvr2"])
        self.co.fail("main", j["id"], j["lease_gen"], "bad workflow", transient=False)
        self.assertEqual(self.co.status()["items"], {"quarantined": 1})

    def test_bad_bytes_and_wrong_size(self):
        self.co.enqueue(["tex/afs02_017_0_0"])
        j = self.co.claim("main", ["seedvr2"])
        post = candidate_png(8, 8)
        with self.assertRaises(ValueError):
            self.co.result("main", j["id"], j["lease_gen"], post, post, dict(meta_for(post, post), post_sha256="0"))
        cid, state = self.co.result("main", j["id"], j["lease_gen"], post, post, meta_for(post, post))
        self.assertEqual(state, "invalid")                                # 8x8 is 2x, coordinator re-checks size
        nxt = self.co.claim("main", ["lanczos"])
        self.assertEqual(nxt["recipe"]["name"], "lanczos-alpha")          # invalid -> next ladder recipe


class Review(CoordinatorCase):
    def test_reject_reason_skips_weak_recipes_and_approve_writes_pack(self):
        self.co.enqueue(["tex/afs02_017_0_0"])
        j = self.co.claim("main", ["seedvr2"])
        cid, _ = self.submit("main", j)
        with self.assertRaises(ValueError):
            self.co.review(cid, "reject", "ugly")
        self.co.review(cid, "reject", "changed_detail", "mouth changed")
        j2 = self.co.claim("main", ["lanczos", "seedvr2"])
        self.assertEqual(j2["recipe"]["name"], "lanczos-alpha")
        pack = os.path.join(self.hd, "pack", "tex/afs02_017_0_0.png")
        os.makedirs(os.path.dirname(pack)); write_bytes(pack, b"hand placed")
        cid2, _ = self.submit("main", j2)
        self.co.review(cid2, "approve")
        self.assertEqual(read_bytes(pack), read_bytes(os.path.join(self.co.candidate_dir(j2["key"], cid2), "post.png")))
        self.assertEqual(read_bytes(os.path.join(self.hd, "pack_replaced", "tex/afs02_017_0_0.png")), b"hand placed")
        with self.assertRaises(hd_coord.Conflict):
            self.co.review(cid2, "approve")
        rows = [(r["recipe"], r["state"], r["reason"]) for r in self.co.db.execute("SELECT * FROM candidates ORDER BY id")]
        self.assertEqual(rows, [("seedvr2-lab-bleed", "rejected", "changed_detail"), ("lanczos-alpha", "approved", None)])

    def test_dedup_followers_get_the_approved_file(self):
        self.assertEqual(self.co.enqueue([c["key"] for c in CATALOGUE["sprite_sets"][0]["chars"]], dedup=True), (3, 2))
        jobs = [self.co.claim("main", ["nearest-index"]), self.co.claim("main", ["nearest-index"])]
        self.assertIsNone(self.co.claim("main", ["nearest-index"]))
        j = next(x for x in jobs if x["key"].endswith("0000_8x8"))
        self.assertEqual((len(j["indices"]), j["palette"][0]), (64, [0, 0, 0, 0]))
        cid, _ = self.submit("main", j)
        self.co.review(cid, "approve")
        for k in ("0000_8x8", "0001_8x8"):
            self.assertTrue(os.path.exists(os.path.join(self.hd, "pack", f"ss/433/chars/{k}.png")), k)
        self.assertEqual(self.co.status()["items"].get("approved"), 2)

    def test_ladder_exhausted_needs_manual_then_manual_candidate(self):
        self.co.enqueue(["tex/afs02_517_m120_0"])                          # override ladder: wrap recipes
        for name in ("seedvr2-lab-wrap", "lanczos-wrap"):
            j = self.co.claim("main", ["seedvr2", "lanczos"])
            self.assertEqual(j["recipe"]["name"], name)
            self.assertTrue(j["recipe"]["override"]["tiles"])
            cid, _ = self.submit("main", j)
            self.co.review(cid, "reject", "tile_seam")
        self.assertEqual(self.co.status()["items"], {"needs_manual": 1})
        post = candidate_png(16, 16)
        cid, state = self.co.manual("main", "tex/afs02_517_m120_0", post, {"post_sha256": hashlib.sha256(post).hexdigest(),
                                                                         "checks": {"hard": [], "flags": []}})
        self.assertEqual(state, "in_review")
        self.co.review(cid, "approve")
        self.assertEqual(self.co.status()["items"], {"approved": 1})

    def test_report_counts(self):
        self.co.enqueue(["tex/afs02_017_0_0", "tex/afs02_017_0_1"])
        for _ in range(2):
            self.submit("main", self.co.claim("main", ["seedvr2"]))
        r = self.co.report()
        row = r["by_class_method"]["portrait / seedvr2"]
        self.assertEqual((row["candidates"], row["median_s"], row["per_hour"], row["failures"]), (2, 1.5, 2400.0, 0))


    def test_review_timing_report_and_candidate_list(self):
        self.co.enqueue(["tex/afs02_017_0_0", "tex/afs02_017_0_1", "ss/433/chars/0002_8x8"])
        cids = [self.submit("main", self.co.claim("main", ["seedvr2", "nearest-index"]))[0] for _ in range(3)]
        ls = self.co.candidates(prefix="tex/afs02_017_")
        self.assertEqual([(c["key"], c["state"], c["class"], c["dir"]) for c in ls],
                         [("tex/afs02_017_0_0", "in_review", "portrait", f"tex/afs02_017_0_0/{cids[0]}"),
                          ("tex/afs02_017_0_1", "in_review", "portrait", f"tex/afs02_017_0_1/{cids[1]}")])
        self.assertEqual((ls[0]["seconds"], ls[0]["hard"], ls[0]["recipe"]), (1.5, [], "seedvr2-lab-bleed"))
        self.assertEqual([c["key"] for c in self.co.candidates(key="ss/433/chars/0002_8x8")], ["ss/433/chars/0002_8x8"])
        with self.assertRaises(ValueError):
            self.co.review(cids[0], "approve", seconds=-1)
        r = self.co.review(cids[0], "approve", seconds=20)
        self.assertEqual((r["state"], r["pack"]), ("approved", ["tex/afs02_017_0_0"]))
        self.clock.t += 30
        r = self.co.review(cids[1], "reject", "halo", "bright rim", seconds=40)
        self.assertEqual((r["state"], r["next"], r["pack"]), ("rejected", "lanczos-alpha", []))
        self.clock.t += 5
        self.co.review(cids[2], "approve")                                  # CLI: no timing, still counted
        self.assertEqual([c["state"] for c in self.co.candidates(state="in_review")], [])
        rep = self.co.report()
        self.assertEqual((rep["reviews"], rep["decisions"], rep["reasons"], rep["timed_reviews"]),
                         (3, {"approved": 2, "rejected": 1}, {"halo": 1}, 2))
        self.assertEqual((rep["median_review_s"], rep["mean_review_s"], rep["total_review_s"], rep["median_review_gap_s"]),
                         (40, 30.0, 60.0, 30.0))
        self.assertEqual(rep["reviews_by_class_method"]["portrait / seedvr2"],
                         {"reviews": 2, "approved": 1, "rejected": 1, "median_review_s": 40})
        self.assertEqual(rep["backlog_estimate_s"], 0.0)                    # nothing waiting
        rows = [(r["review_s"], r["note"]) for r in self.co.db.execute("SELECT * FROM candidates ORDER BY id")]
        self.assertEqual(rows, [(20, None), (40, "bright rim"), (None, None)])

    def test_ladder_rules_by_size_and_mark_and_try_recipe(self):
        self.co.enqueue(["tex/afs02_105_2_0", "tex/afs02_515_m14b20_0", "tex/afs02_017_0_1"])
        first = {}
        for _ in range(3):
            j = self.co.claim("main", ["seedvr2", "lanczos"]); first[j["key"]] = j["recipe"]["name"]; self.submit("main", j)
        self.assertEqual(first, {"tex/afs02_105_2_0": "seedvr2-smooth",        # 4x4 portrait: small-portrait rule
                                 "tex/afs02_515_m14b20_0": "lanczos-alpha",    # marked soft (glow)
                                 "tex/afs02_017_0_1": "seedvr2-lab-bleed"})    # 72x72 portrait: class ladder
        self.assertEqual(self.co.try_recipe("seedvr2-smooth", ["tex/afs02_017_0_1"]), 1)
        with self.assertRaises(hd_coord.Conflict):
            self.co.try_recipe("lanczos-alpha", ["tex/afs02_017_0_1"])          # a job is already open
        with self.assertRaises(ValueError):
            self.co.try_recipe("nearest-index", ["tex/afs02_105_2_0"])          # not a recipe for portraits
        with self.assertRaises(KeyError):
            self.co.try_recipe("no-such-recipe", ["tex/afs02_105_2_0"])
        j = self.co.claim("main", ["seedvr2"])
        self.assertEqual((j["key"], j["recipe"]["name"]), ("tex/afs02_017_0_1", "seedvr2-smooth"))
        self.submit("main", j)
        ls = self.co.candidates(key="tex/afs02_017_0_1")
        self.assertEqual([(c["recipe"], c["state"]) for c in ls], [("seedvr2-lab-bleed", "in_review"), ("seedvr2-smooth", "in_review")])

    def test_reopen_undoes_a_rejection_and_retry_queues_again(self):
        self.co.enqueue(["tex/afs02_017_0_0"])
        cid, _ = self.submit("main", self.co.claim("main", ["seedvr2"]))
        self.co.review(cid, "reject", "changed_detail")                          # queues lanczos-alpha
        with self.assertRaises(hd_coord.Conflict):
            self.co.reopen(cid + 99)
        r = self.co.reopen(cid)
        self.assertEqual((r["state"], len(r["cancelled"]), r["running"]), ("in_review", 1, None))
        self.assertEqual(self.co.status()["jobs"], {"done": 1, "cancelled": 1})
        self.assertIsNone(self.co.claim("main", ["lanczos"]))                     # the cancelled job is not claimed
        c = self.co.candidates(key="tex/afs02_017_0_0")[0]
        self.assertEqual((c["state"], c["reason"]), ("in_review", None))
        with self.assertRaises(hd_coord.Conflict):
            self.co.retry("tex/afs02_017_0_0")                                    # a candidate waits for review
        # reject again while the next job runs: reopening leaves the running job alone
        self.co.review(cid, "reject", "changed_detail")
        j = self.co.claim("main", ["lanczos"])
        self.assertEqual(self.co.reopen(cid)["running"], "lanczos-alpha")
        self.co.review(cid, "reject", "changed_detail")
        cid2, _ = self.submit("main", j)
        self.co.review(cid2, "reject", "blur_lacking_detail")                     # ladder exhausted
        self.assertEqual(self.co.status()["items"], {"needs_manual": 1})
        with self.assertRaisesRegex(hd_coord.Conflict, "no ladder recipe left"):
            self.co.retry("tex/afs02_017_0_0")
        with self.assertRaises(ValueError):
            self.co.retry("tex/afs02_017_0_0", "nearest-index")                  # not a portrait recipe
        r = self.co.retry("tex/afs02_017_0_0", "seedvr2-smooth", "try the smooth input")
        self.assertEqual((r["key"], r["recipe"]), ("tex/afs02_017_0_0", "seedvr2-smooth"))
        self.assertEqual(self.co.claim("main", ["seedvr2"])["recipe"]["name"], "seedvr2-smooth")
        with self.assertRaises(hd_coord.Conflict):
            self.co.retry("tex/afs02_017_0_0", "lanczos-alpha")                   # its job is open
        # reopen then approve: the earlier rejection no longer counts
        self.co.reopen(cid2)
        self.co.review(cid2, "approve")
        self.assertTrue(os.path.exists(os.path.join(self.hd, "pack", "tex/afs02_017_0_0.png")))

    def test_approval_closes_alternatives_and_rejects_on_approved_keys_queue_nothing(self):
        self.co.enqueue(["tex/afs02_017_0_1"])
        a, _ = self.submit("main", self.co.claim("main", ["seedvr2"]))
        self.co.try_recipe("seedvr2-smooth", ["tex/afs02_017_0_1"])           # an A/B alternative
        b, _ = self.submit("main", self.co.claim("main", ["seedvr2"]))
        self.co.try_recipe("lanczos-alpha", ["tex/afs02_017_0_1"])            # one more, still queued
        r = self.co.review(a, "approve")
        self.assertEqual((r["superseded"], len(r["cancelled"])), ([b], 1))
        st = {c["id"]: (c["state"], c["note"]) for c in self.co.candidates(key="tex/afs02_017_0_1")}
        self.assertEqual(st[b], ("superseded", f"superseded by #{a}"))
        self.assertIsNone(self.co.claim("main", ["lanczos"]))                 # the queued alternative was cancelled
        self.assertEqual(self.co.report()["in_review"], 0)
        # reopen the alternative and reject it: the key keeps its file and nothing more is queued
        self.assertEqual(self.co.reopen(b)["state"], "in_review")
        r = self.co.review(b, "reject", "changed_detail")
        self.assertEqual((r["next"], r["item"]), (None, "approved"))
        self.assertEqual(self.co.status()["jobs"].get("queued", 0), 0)
        # reopen and approve it instead: it replaces the pack file
        self.co.reopen(b); self.co.review(b, "approve")
        self.assertEqual(self.co.pack_rows()[0]["candidate_id"], b)

    def test_supersede_cleans_up_older_databases(self):
        self.co.enqueue(["tex/afs02_017_0_1"])
        a, _ = self.submit("main", self.co.claim("main", ["seedvr2"]))
        self.co.try_recipe("seedvr2-smooth", ["tex/afs02_017_0_1"])
        b, _ = self.submit("main", self.co.claim("main", ["seedvr2"]))
        self.co.review(a, "approve")
        self.co.db.execute("UPDATE candidates SET state = 'in_review' WHERE id = ?", (b,))   # as before this change
        self.assertEqual(self.co.supersede_open(), [{"key": "tex/afs02_017_0_1", "pack_candidate": a, "in_review": [b]}])
        self.assertEqual(self.co.candidates(key="tex/afs02_017_0_1")[1]["state"], "in_review")   # dry run changed nothing
        self.co.supersede_open(apply=True)
        self.assertEqual(self.co.candidates(key="tex/afs02_017_0_1")[1]["state"], "superseded")
        self.assertEqual(self.co.supersede_open(), [])

    def test_retry_a_follower_goes_to_its_representative(self):
        self.co.enqueue([c["key"] for c in CATALOGUE["sprite_sets"][0]["chars"]], dedup=True)
        while (j := self.co.claim("main", ["nearest-index"])) is not None:
            self.co.review(self.submit("main", j)[0], "reject", "palette_error")   # seedvr2-reindex is weak to it
        r = self.co.retry("ss/433/chars/0001_8x8", "nearest-index")
        self.assertEqual(r["key"], "ss/433/chars/0000_8x8")

    def test_old_database_gains_review_seconds(self):
        self.co.db.close()
        db = __import__("sqlite3").connect(os.path.join(self.hd, "pipeline", "coord.db"))
        db.execute("DROP TABLE candidates")
        db.execute("CREATE TABLE candidates(id INTEGER PRIMARY KEY, job_id INT, key TEXT, recipe TEXT, method TEXT, worker TEXT, "
                   "lease_gen INT, state TEXT, reason TEXT, note TEXT, raw_sha TEXT, post_sha TEXT, meta TEXT, created REAL, reviewed REAL)")
        db.commit(); db.close()
        self.co = hd_coord.Coordinator(hd=self.hd, assets=self.tmp.name, now=self.clock, source=fake_source)
        self.assertIn("review_s", [r[1] for r in self.co.db.execute("PRAGMA table_info(candidates)")])


class Regenerate(CoordinatorCase):
    """P139: pack manifest, regenerate by every selector, stale recipe versions. Synthetic approve/auto-approve run."""
    KEYS = ["tex/afs02_017_0_0", "tex/afs02_017_0_1", "tex/afs02_105_2_0", "tex/afs02_515_m14b20_0",
            "ss/433/chars/0000_8x8", "ss/433/chars/0001_8x8", "ss/433/chars/0002_8x8"]

    def approved_run(self):
        self.co.enqueue(self.KEYS, dedup=True)
        cids = {}
        while True:
            j = self.co.claim("main", ["seedvr2", "lanczos", "nearest-index"])
            if j is None:
                break
            cids[j["key"]] = self.submit("main", j)[0]
        for k, cid in cids.items():   # one auto-approval by a (P137) policy, the rest by the user
            self.co.review(cid, "approve", by="policy:p1" if k == "tex/afs02_017_0_1" else "user")
        self.assertManifest()
        return cids

    def pack(self, key):
        return read_bytes(os.path.join(self.hd, "pack", key + ".png"))

    def assertManifest(self):
        man = json.loads(read_bytes(os.path.join(self.hd, "pack", "manifest.json")))
        self.assertEqual(self.co.check_manifest(), {"missing": [], "changed": [], "untraced": [], "not_in_db": []})
        self.assertEqual(set(man["entries"]), self.co._pack_pngs())
        for k, e in man["entries"].items():
            self.assertEqual(hashlib.sha256(self.pack(k)).hexdigest(), e["post_sha256"], k)
        return man

    def keys(self, r):
        return sorted(q["key"] for q in r["queued"])

    def test_manifest_records_every_pack_file(self):
        cids = self.approved_run()
        man = self.assertManifest()
        self.assertEqual(man["count"], 7)
        with open(os.path.join(self.hd, "pack", "plugin.json")) as f:          # P114 pack-level fields
            plug = json.load(f)
        self.assertEqual((plug["game"], plug["kind"], plug["format"], plug["texture_pack"]["scale"], plug["texture_pack"]["content"]),
                         ("SLUS-20246", "texture-pack", 1, 4, "recipe-built"))
        plug["name"] = "renamed by hand"
        write_bytes(os.path.join(self.hd, "pack", "plugin.json"), json.dumps(plug).encode())
        self.co.write_manifest()
        with open(os.path.join(self.hd, "pack", "plugin.json")) as f:
            self.assertEqual(json.load(f)["name"], "renamed by hand")                   # hand edits kept
        e = man["entries"]["ss/433/chars/0001_8x8"]                       # follower: the representative's candidate
        self.assertEqual((e["candidate"], e["rep_key"], e["recipe"], e["recipe_version"], e["approved_by"], e["method"]),
                         (cids["ss/433/chars/0000_8x8"], "ss/433/chars/0000_8x8", "nearest-index", 1, "user", "nearest-index"))
        self.assertEqual(man["entries"]["tex/afs02_017_0_1"]["approved_by"], "policy:p1")
        self.assertEqual((e["approved"], e["metrics"]["worker"], e["metrics"]["seconds"], e["stale"]), ("1970-01-01T00:16:40Z", "main", 1.5, None))
        with self.assertRaises(ValueError):
            self.co.review(1, "approve", by="robot")
        write_bytes(os.path.join(self.hd, "pack", "tex/hand.png"), b"x")    # hand-placed: listed, not traced
        self.assertEqual(self.co.manifest()["untraced"], ["tex/hand"])
        write_bytes(os.path.join(self.hd, "pack", "tex/afs02_017_0_0.png"), b"edited")
        self.assertEqual(self.co.check_manifest()["changed"], ["tex/afs02_017_0_0"])

    def test_selectors_queue_exactly_the_intended_keys(self):
        self.approved_run()
        dry = lambda **kw: self.keys(self.co.regenerate("halo", dry_run=True, **kw))
        self.assertEqual(dry(keys=["tex/afs02_017_0_0"]), ["tex/afs02_017_0_0"])
        self.assertEqual(dry(prefix="ss/433/"), ["ss/433/chars/0000_8x8", "ss/433/chars/0002_8x8"])   # follower -> its rep, once
        self.assertEqual(dry(keys=["ss/433/chars/0001_8x8"]), ["ss/433/chars/0000_8x8"])
        self.assertEqual(dry(cls="portrait"), ["tex/afs02_017_0_0", "tex/afs02_017_0_1", "tex/afs02_105_2_0"])
        self.assertEqual(dry(made_by="seedvr2-lab-bleed"), ["tex/afs02_017_0_0", "tex/afs02_017_0_1"])
        self.assertEqual(dry(made_by="seedvr2-smooth", version=1), ["tex/afs02_105_2_0"])
        self.assertEqual(dry(made_by="seedvr2-smooth", version=2), [])
        self.assertEqual(dry(approved_by="policy:p1"), ["tex/afs02_017_0_1"])
        self.assertEqual(dry(approved_by="policy"), ["tex/afs02_017_0_1"])
        self.assertEqual(dry(cls="portrait", approved_by="user"), ["tex/afs02_017_0_0", "tex/afs02_105_2_0"])   # selectors AND
        lst = os.path.join(self.tmp.name, "build.txt")
        write_bytes(lst, b"# keys from a test build\nassets/hd/pack/tex/afs02_017_0_1.png  wrong colours\n\ntex/afs02_105_2_0\ntex/not_packed\n")
        keys = hd_coord.read_keys(lst)
        self.assertEqual(keys, ["tex/afs02_017_0_1", "tex/afs02_105_2_0", "tex/not_packed"])
        r = self.co.regenerate("halo", dry_run=True, keys=keys)
        self.assertEqual((self.keys(r), [s["key"] for s in r["skipped"]]), (["tex/afs02_017_0_1", "tex/afs02_105_2_0"], ["tex/not_packed"]))
        with self.assertRaises(ValueError):
            self.co.regenerate("halo")                                      # no selector: never everything by accident
        with self.assertRaises(ValueError):
            self.co.regenerate("ugly", keys=["tex/afs02_017_0_0"])
        with self.assertRaises(ValueError):
            self.co.regenerate("halo", version=1)
        self.assertEqual((self.co.status()["jobs"], self.co.db.execute("SELECT count(*) FROM regens").fetchone()[0]),
                         ({"done": 6}, 0))                                  # dry runs wrote nothing

    def test_recipe_follows_the_reason_and_the_pack_keeps_its_file(self):
        cids = self.approved_run()
        old = self.pack("tex/afs02_017_0_0")
        r = self.co.regenerate("halo", "rim in the test build", keys=["tex/afs02_017_0_0"])
        self.assertEqual([(q["key"], q["recipe"]) for q in r["queued"]], [("tex/afs02_017_0_0", "lanczos-alpha")])
        r = self.co.regenerate("halo", keys=["tex/afs02_017_0_0"])
        self.assertEqual(r["skipped"], [{"key": "tex/afs02_017_0_0", "why": "a job is already open"}])
        # sprite chars: halo is no weakness of seedvr2-reindex; palette_error is, and nothing is left
        r = self.co.regenerate("halo", dry_run=True, prefix="ss/433/chars/0002")
        self.assertEqual([q["recipe"] for q in r["queued"]], ["seedvr2-reindex"])
        r = self.co.regenerate("palette_error", prefix="ss/433/chars/0002")
        self.assertEqual((r["queued"], r["skipped"][0]["why"][:22]), ([], "no ladder recipe left "))
        self.assertEqual(self.co.regenerate("other", recipe="seedvr2-reindex", dry_run=True, keys=["ss/433/chars/0002_8x8"])["queued"][0]["recipe"],
                         "seedvr2-reindex")
        self.assertIn("not for class", self.co.regenerate("other", recipe="nearest-index", keys=["tex/afs02_105_2_0"])["skipped"][0]["why"])
        self.assertEqual(self.pack("tex/afs02_017_0_0"), old)               # queued: the old file stays
        self.assertManifest()
        j = self.co.claim("main", ["lanczos"])
        self.assertEqual((j["key"], j["recipe"]["name"]), ("tex/afs02_017_0_0", "lanczos-alpha"))
        post = png_bytes(288, 288, bytes([9, 9, 9, 255]) * (288 * 288))
        cid, _ = self.co.result("main", j["id"], j["lease_gen"], post, post, meta_for(post, post))
        self.assertEqual(self.pack("tex/afs02_017_0_0"), old)               # in review: still the old file
        self.assertEqual(self.co.regenerate("halo", keys=["tex/afs02_017_0_0"])["skipped"][0]["why"], "a candidate is already in review")
        self.assertManifest()
        self.co.review(cid, "approve")
        self.assertEqual(self.pack("tex/afs02_017_0_0"), post)
        e = self.assertManifest()["entries"]["tex/afs02_017_0_0"]
        self.assertEqual((e["candidate"], e["recipe"], e["previous"]), (cid, "lanczos-alpha", cids["tex/afs02_017_0_0"]))
        self.assertFalse(os.path.exists(os.path.join(self.hd, "pack_replaced", "tex/afs02_017_0_0.png")))   # our own file: replaced
        ls = {c["id"]: c["in_pack"] for c in self.co.candidates(key="tex/afs02_017_0_0")}
        self.assertEqual(ls, {cids["tex/afs02_017_0_0"]: False, cid: True})

    def test_rejected_replacement_never_brings_back_the_sent_back_recipe(self):
        self.approved_run()
        old = self.pack("tex/afs02_017_0_1")
        self.co.regenerate("halo", keys=["tex/afs02_017_0_1"])
        j = self.co.claim("main", ["lanczos", "seedvr2"])
        cid, _ = self.submit("main", j)
        r = self.co.review(cid, "reject", "blur_lacking_detail")
        self.assertEqual((r["next"], r["item"]), (None, "needs_manual"))   # not seedvr2-lab-bleed again
        self.assertEqual(self.pack("tex/afs02_017_0_1"), old)
        self.assertManifest()

    def test_version_bump_marks_stale_and_regenerate_takes_the_new_version(self):
        self.approved_run()
        self.assertEqual(self.co.stale(), [])
        import copy
        bumped = copy.deepcopy(self.co.recipes); bumped["recipe"]["lanczos-alpha"]["version"] += 1
        self.co.db.close()
        self.co = hd_coord.Coordinator(hd=self.hd, assets=self.tmp.name, now=self.clock, source=fake_source, recipes=bumped)
        st = self.co.stale()
        self.assertEqual([(s["key"], s["why"]) for s in st], [("tex/afs02_515_m14b20_0", "lanczos-alpha v2 -> v3")])
        self.assertEqual(self.co.report()["stale"], st)
        self.assertEqual(self.co.manifest()["entries"]["tex/afs02_515_m14b20_0"]["stale"], "lanczos-alpha v2 -> v3")
        r = self.co.regenerate("other", "lanczos-alpha v3", stale=True)
        self.assertEqual([(q["key"], q["recipe"]) for q in r["queued"]], [("tex/afs02_515_m14b20_0", "lanczos-alpha")])
        j = self.co.claim("main", ["lanczos"])
        self.assertEqual(j["recipe"]["version"], 3)
        self.co.review(self.submit("main", j)[0], "approve")
        self.assertEqual(self.co.stale(), [])
        self.assertManifest()

    def test_unapprove_takes_the_file_out_and_queues_the_next_recipe(self):
        hand = os.path.join(self.hd, "pack", "tex/afs02_017_0_0.png")
        os.makedirs(os.path.dirname(hand), exist_ok=True); write_bytes(hand, b"hand placed")
        cids = self.approved_run()                                       # the approval moved the hand file aside
        with self.assertRaises(ValueError):
            self.co.unapprove(cids["tex/afs02_017_0_0"], "ugly")
        r = self.co.unapprove(cids["tex/afs02_017_0_0"], "changed_detail", "eyes")
        self.assertEqual((r["removed"], r["restored"], r["next"], r["item"]),
                         (["tex/afs02_017_0_0"], ["tex/afs02_017_0_0"], "lanczos-alpha", "queued"))
        self.assertEqual(self.pack("tex/afs02_017_0_0"), b"hand placed")          # what was there before comes back
        self.assertTrue(os.path.exists(os.path.join(self.hd, "pack_removed", "tex/afs02_017_0_0.png")))
        c = self.co.candidates(key="tex/afs02_017_0_0")[0]
        self.assertEqual((c["state"], c["reason"], c["note"], c["in_pack"]), ("rejected", "changed_detail", "eyes", False))
        man = json.loads(read_bytes(os.path.join(self.hd, "pack", "manifest.json")))
        self.assertNotIn("tex/afs02_017_0_0", man["entries"])
        clean = {"missing": [], "changed": [], "untraced": ["tex/afs02_017_0_0"], "not_in_db": []}   # the hand file is back
        self.assertEqual(self.co.check_manifest(), clean)
        with self.assertRaises(hd_coord.Conflict):
            self.co.unapprove(cids["tex/afs02_017_0_0"], "halo")               # no longer approved
        # a representative with a follower: both files go, the follower keeps following; nothing left -> needs_manual
        rep = cids["ss/433/chars/0000_8x8"]
        r = self.co.unapprove(rep, "blur_lacking_detail", requeue=True)
        self.assertEqual(r["removed"], ["ss/433/chars/0000_8x8", "ss/433/chars/0001_8x8"])
        self.assertEqual(r["next"], "seedvr2-reindex")
        self.assertEqual(self.co.db.execute("SELECT state FROM items WHERE key = 'ss/433/chars/0001_8x8'").fetchone()[0], "follows")
        self.assertFalse(os.path.exists(os.path.join(self.hd, "pack", "ss/433/chars/0001_8x8.png")))
        r = self.co.unapprove(cids["ss/433/chars/0002_8x8"], "palette_error", requeue=False)
        self.assertEqual((r["next"], r["item"]), (None, "needs_manual"))
        # a key with a regeneration already queued keeps that job
        self.co.regenerate("halo", keys=["tex/afs02_017_0_1"])
        r = self.co.unapprove(cids["tex/afs02_017_0_1"], "halo")
        self.assertEqual((r["next"], r["item"]), (None, "queued"))
        self.assertEqual(self.co.db.execute("SELECT count(*) FROM jobs WHERE key = 'tex/afs02_017_0_1' AND state = 'queued'").fetchone()[0], 1)
        self.assertEqual(self.co.check_manifest(), clean)

    def test_old_database_backfills_the_pack_table(self):
        cids = self.approved_run()
        self.co.db.execute("DELETE FROM pack"); self.co.db.close()
        os.remove(os.path.join(self.hd, "pack", "manifest.json"))
        self.co = hd_coord.Coordinator(hd=self.hd, assets=self.tmp.name, now=self.clock, source=fake_source)
        man = self.assertManifest()
        self.assertEqual((man["count"], man["entries"]["tex/afs02_017_0_1"]["approved_by"]), (7, "user"))   # no policy before P139
        self.assertEqual(man["entries"]["tex/afs02_017_0_0"]["candidate"], cids["tex/afs02_017_0_0"])


class AutoApprove(CoordinatorCase):
    """P137: policies validated, calibration sample, acceptance from the sample, automatic approval, audit and
    suspension. Synthetic menu textures with chosen soft metrics."""
    MENU = [f"tex/menu_{k:02d}" for k in range(30)]
    POLICY = {"version": 1, "class": "menu", "recipe": "seedvr2-lab-bleed", "max_colour_drift": 8.0, "min_corr": 0.9,
              "audit_rate": 0.0, "min_audits": 2, "suspend_rate": 0.1}

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.hd = os.path.join(self.tmp.name, "hd")
        os.makedirs(self.hd)
        cat = {"textures": [{"key": k, "w": 4, "h": 4, "format": "psmt8", "alpha": "opaque", "class": "menu", "sha256": k}
                            for k in self.MENU] + CATALOGUE["textures"][:2], "sprite_sets": []}
        write_bytes(os.path.join(self.hd, "catalogue.json"), json.dumps(cat).encode())
        self.clock = Clock()
        self.recipes = hd_recipes.load()
        self.recipes["policy"] = {"menu-a": dict(self.POLICY)}
        hd_recipes.validate(self.recipes)
        self.co = hd_coord.Coordinator(hd=self.hd, assets=self.tmp.name, recipes=self.recipes, now=self.clock, source=fake_source)

    def metrics(self, key):
        n = int(key[-2:]) if key.startswith("tex/menu_") else 0
        drift = 15.0 if n % 10 == 9 else (10.0 if n % 10 == 8 else 3.0)     # 9: flagged; 8: unflagged but over 8
        return {"colour_drift": drift, "corr": 0.97, "shift_src_px": 0.0}, (["colour_drift: mean 15"] if drift > 12 else [])

    def run_all(self, keys):
        self.co.enqueue(keys)
        cids = {}
        while (j := self.co.claim("main", ["seedvr2", "lanczos"])) is not None:
            soft, flags = self.metrics(j["key"])
            post = candidate_png(16, 16)
            m = meta_for(post, post, flags=flags); m["checks"]["soft"] = soft
            cids[j["key"]] = self.co.result("main", j["id"], j["lease_gen"], post, post, m)
        return cids

    def calibrate_and_review(self):
        cids = self.run_all(self.MENU)
        self.assertEqual(self.co.calibrate(per=20, seed=1), {"menu / seedvr2-lab-bleed": {"added": 20, "sample": 20}})
        self.assertEqual(self.co.calibrate(per=20, seed=2)["menu / seedvr2-lab-bleed"], {"added": 0, "sample": 20})
        sample = [r["id"] for r in self.co.db.execute("SELECT id FROM candidates WHERE calib = 1")]
        by_id = {cid: k for k, (cid, _) in cids.items()}
        for cid in sample:     # the user rejects drift 10 and 15 (8, 9), approves the rest
            n = int(by_id[cid][-2:]) % 10
            self.co.review(cid, "reject", "colour_drift") if n in (8, 9) else self.co.review(cid, "approve", seconds=5)
        return cids, sample

    def test_policy_validation(self):
        bad = [({"class": "portrait"}, "generative portraits"), ({"recipe": "nearest-index"}, "does not serve"),
               ({"colour": 1}, "unknown field"), ({"audit_rate": 2.0}, "shares"), ({"min_corr": "x"}, "wrong type")]
        for change, msg in bad:
            r = hd_recipes.load(); r["policy"] = {"p": dict(self.POLICY, **change)}
            with self.assertRaisesRegex(hd_recipes.RecipeError, msg):
                hd_recipes.validate(r)
        r = hd_recipes.load(); r["policy"] = {"p": dict(self.POLICY, **{"class": "portrait", "recipe": "lanczos-alpha"})}
        hd_recipes.validate(r)   # programmatic portraits may have a policy

    def test_outliers_are_ranked_by_how_far_they_miss(self):
        """P138: policy_miss names the failing metrics worst first; None exactly when policy_check passes."""
        pol = hd_recipes.policy(self.recipes, "menu-a")
        good = {"colour_drift": 3.0, "corr": 0.97, "shift_src_px": 0.0}
        def miss(flags=(), **soft):
            c = {"hard": [], "flags": list(flags), "soft": dict(good, **soft)}
            m = hd_recipes.policy_miss(pol, c)
            self.assertEqual(m is None, not hd_recipes.policy_check(pol, c))
            return m and (m["miss"], m["why"])
        self.assertIsNone(miss())
        self.assertEqual(miss(colour_drift=12.0), (0.5, ["colour_drift 12.0 > 8.0"]))
        self.assertEqual(miss(colour_drift=10.0, corr=0.8), (1.0, ["corr 0.8 < 0.9", "colour_drift 10.0 > 8.0"]))
        self.assertEqual(miss(["text_damage: 2 of 9"], text={"words": 9, "changed": 2}), (2.0, ["text: 2 words changed"]))
        self.assertEqual(miss(["halo: edge ring 18"], halo_delta=18.0), (0.5, ["halo_delta 18.0 > 12"]))   # no policy limit
        self.assertEqual(miss(["shift_crop: 0.5"], shift_src_px=0.5), (0.0, ["flagged: shift_crop: 0.5"]))
        self.assertEqual(miss(text={"skipped": "no swiftc"}), (None, ["text check skipped"]))
        self.assertEqual(miss(corr=None), (None, ["corr not measured"]))
        self.assertEqual(miss(["new_flag: x"]), (None, ["flagged: new_flag: x"]))
        self.run_all(self.MENU[:10] + ["tex/afs02_017_0_0"])
        got = {c["key"]: c["outlier"] for c in self.co.candidates()}
        self.assertEqual({k: v["miss"] for k, v in got.items() if v}, {"tex/menu_08": 0.25, "tex/menu_09": 0.875})
        cid = next(c["id"] for c in self.co.candidates(key="tex/menu_09"))
        self.co.review(cid, "approve")
        self.assertIsNone(self.co.candidates(key="tex/menu_09")[0]["outlier"])      # decided: no longer in the queue

    def test_calibration_gates_acceptance(self):
        with self.assertRaisesRegex(hd_coord.Conflict, "calibration sample has 0"):
            self.co.accept_policy("menu-a")
        self.run_all(["tex/afs02_017_0_0"])
        self.assertEqual(self.co.calibrate(per=5), {})               # no policy covers portraits: no sample
        self.assertNotIn("portrait / seedvr2-lab-bleed", self.co.calibrate(per=5, all_groups=True))   # never sampled
        cids, sample = self.calibrate_and_review()
        cal = self.co.calibration()["menu / seedvr2-lab-bleed"]
        self.assertEqual((cal["sample"], cal["reviewed"], cal["rejection_reasons"]),
                         (20, 20, {"colour_drift": cal["rejected"]}))
        self.assertTrue(cal["policies"]["flags-only"]["missed"])     # drift 10 is not flagged: the default gate misses it
        self.assertEqual(cal["policies"]["menu-a"]["missed"], [])
        self.assertEqual(cal["policies"]["menu-a"]["held_back"], [])
        self.co.recipes["policy"]["loose"] = dict(self.POLICY, max_colour_drift=12.0)
        with self.assertRaisesRegex(hd_coord.Conflict, "would have approved rejected"):
            self.co.accept_policy("loose")
        self.assertEqual(self.co.accept_policy("loose", force=True)["state"], "on")
        self.co.set_policy_off("loose")
        self.assertEqual(self.co.accept_policy("menu-a"), {"policy": "menu-a", "state": "on", "forced": []})

    def test_auto_approval_audit_and_suspension(self):
        cids, sample = self.calibrate_and_review()
        self.co.accept_policy("menu-a")
        waiting = [c for c in self.co.candidates(state="in_review")]
        dry = self.co.auto_approve(dry_run=True)
        self.assertEqual(self.co.candidates(state="in_review"), waiting)
        r = self.co.auto_approve()
        self.assertEqual(r["approved"], dry["approved"])
        left = self.co.candidates(state="in_review")
        self.assertTrue(left and all(int(c["key"][-2:]) % 10 in (8, 9) for c in left))   # over threshold or flagged
        self.assertEqual(len(r["approved"]) + len(left), 10)
        man = json.loads(read_bytes(os.path.join(self.hd, "pack", "manifest.json")))
        auto = [e for e in man["entries"].values() if e["approved_by"] == "policy:menu-a@1"]
        self.assertEqual(len(auto), len(r["approved"]))
        rep = self.co.report()
        self.assertEqual(rep["reviews"], 20)                         # automatic approvals are not reviews
        self.assertEqual(rep["by_class_method"]["menu / seedvr2"]["approved_by"]["policy"], len(r["approved"]))
        self.assertEqual([(p["id"], p["state"], p["approved"]) for p in rep["policies"]], [("menu-a", "on", len(r["approved"]))])
        self.assertEqual(len(self.co.select_pack(approved_by="policy:menu-a")), len(auto))
        # new results: decided at once; every approval audited from here
        self.co.recipes["policy"]["menu-a"]["audit_rate"] = 1.0
        self.assertEqual(self.co.policies()[0]["state"], "changed")  # edited settings need accepting again
        self.assertEqual(self.co.auto_approve()["approved"], [])
        self.co.db.execute("UPDATE candidates SET calib = 1 WHERE state = 'in_review'")   # keep the old ones out
        self.co.calibrate(per=0)
        self.co.accept_policy("menu-a")
        keys = ["tex/menu_00", "tex/menu_01", "tex/menu_02"]
        for k in keys:
            self.co.regenerate("other", keys=[k], recipe="seedvr2-lab-bleed")
        new = self.run_all([])
        self.assertEqual([new[k][1] for k in keys], ["approved"] * 3)   # (sample rejections' lanczos jobs: no policy)
        pend = [c for c in self.co.candidates() if c["audit"] == "pending"]
        self.assertEqual(len(pend), 3)
        self.assertEqual(self.co.review(pend[0]["id"], "approve", seconds=4)["audit"], "passed")
        with self.assertRaises(hd_coord.Conflict):
            self.co.audit(pend[0]["id"], "pass")
        out = self.co.review(pend[1]["id"], "reject", "artifact", "speckles")
        self.assertEqual((out["audit"], out["next"], out["suspended"]), ("failed", "lanczos-alpha", True))
        self.assertTrue(os.path.exists(os.path.join(self.hd, "pack", pend[1]["key"] + ".png")))   # stays until replaced
        pol = self.co.policies()[0]
        self.assertEqual(pol["state"], "suspended")
        self.assertIn("1 of 2 audits failed", pol["why"])
        a = self.co.audits()["menu-a"]
        self.assertEqual((a["pending"], a["passed"], a["failed"]), (1, 1, 1))
        self.run_all([])                                             # the failed key's lanczos job
        self.co.regenerate("other", keys=["tex/menu_03"], recipe="seedvr2-lab-bleed")
        new = self.run_all([])                                       # suspended: back to manual review
        self.assertEqual(new["tex/menu_03"][1], "in_review")

    def pack(self, key):
        return read_bytes(os.path.join(self.hd, "pack", key + ".png"))

    def test_gallery_controls_over_http(self):
        """The panel's loopback routes: GET /api/automation, POST /api/calibrate and /api/autoapprove (background
        activity), POST /api/policy; refused from a worker token's LAN address is covered by client checks."""
        self.run_all(self.MENU)
        srv = http.server.ThreadingHTTPServer(("127.0.0.1", 0), hd_coord.make_handler(self.co))
        threading.Thread(target=srv.serve_forever, daemon=True).start()
        url = f"http://127.0.0.1:{srv.server_address[1]}"
        def call(path, body=None):
            req = urllib.request.Request(url + path, None if body is None else json.dumps(body).encode(),
                                         method="GET" if body is None else "POST")
            try:
                with urllib.request.urlopen(req) as r:
                    return r.status, json.loads(r.read())
            except urllib.error.HTTPError as e:
                with e:
                    return e.code, json.loads(e.read() or b"null")
        def wait():
            for _ in range(200):
                a = call("/api/automation")[1]["activity"]
                if a["state"] != "running":
                    return a
                __import__("time").sleep(0.02)
            self.fail("activity never finished")
        try:
            code, a = call("/api/automation")
            self.assertEqual((code, a["waiting"]["in_review"], a["activity"]["state"]), (200, 30, "idle"))
            pol = a["policies"][0]
            self.assertEqual((pol["id"], pol["state"], pol["calibration"]["need"], pol["calibration"]["reviewed"]),
                             ("menu-a", "off", 20, 0))
            self.assertEqual(pol["thresholds"], {"max_colour_drift": 8.0, "min_corr": 0.9, "max_text_changed": 0})
            self.assertEqual(call("/api/calibrate", {"per": 0})[0], 400)
            code, r = call("/api/calibrate", {"per": 20})
            self.assertEqual((code, r["activity"]["kind"]), (200, "calibrate"))
            done = wait()
            self.assertEqual((done["state"], done["result"]["groups"]["menu / seedvr2-lab-bleed"]["sample"]), ("done", 20))
            code, r = call("/api/policy", {"id": "menu-a", "action": "accept"})
            self.assertEqual(code, 409)
            self.assertIn("needs 20", r["error"])
            self.assertEqual(call("/api/policy", {"id": "nope", "action": "accept"})[0], 400)
            for c in self.co.candidates(state="in_review"):
                if c["calib"]:
                    n = int(c["key"][-2:]) % 10
                    self.co.review(c["id"], "reject", "colour_drift") if n in (8, 9) else self.co.review(c["id"], "approve")
            self.assertEqual(call("/api/policy", {"id": "menu-a", "action": "accept"})[1]["state"], "on")
            call("/api/autoapprove", {"dry_run": True})
            prev = wait()
            self.assertEqual((prev["kind"], prev["state"]), ("autoapprove preview", "done"))
            self.assertEqual(self.co.audits(), {})
            call("/api/autoapprove", {})
            real = wait()
            self.assertEqual(real["result"]["approved"], prev["result"]["approved"])
            a = call("/api/automation")[1]
            self.assertEqual(a["waiting"]["auto_approved"], len(real["result"]["approved"]))
            self.assertEqual([e["kind"] for e in a["events"][:3]], ["autoapprove", "policy_on", "calibrate"])
            cid = real["result"]["approved"][0]
            self.assertEqual(call("/api/unapprove", {"candidate": cid, "reason": "nope"})[0], 400)
            code, r = call("/api/unapprove", {"candidate": cid, "reason": "artifact", "note": "speckles"})
            self.assertEqual((code, r["state"], r["next"]), (200, "rejected", "lanczos-alpha"))
            self.assertEqual(call("/api/unapprove", {"candidate": cid, "reason": "artifact"})[0], 409)
            code, r = call("/api/reopen", {"candidate": cid})
            self.assertEqual((code, r["state"], len(r["cancelled"])), (200, "in_review", 1))
            reopened = next(c["key"] for c in self.co.candidates() if c["id"] == cid)
            self.assertEqual(call("/api/retry", {"key": reopened})[0], 409)          # it is back in review
            self.assertEqual(call("/api/retry", {"key": 5})[0], 400)
            self.assertEqual(call("/api/retry", {"key": "tex/nope"})[0], 400)
            self.assertEqual(call("/api/policy", {"id": "menu-a", "action": "off"})[1]["state"], "off")
            self.co._activity = {"kind": "calibrate", "state": "running", "t0": 0}
            self.assertEqual(call("/api/autoapprove", {})[0], 409)          # one activity at a time
        finally:
            srv.shutdown(); srv.server_close()

    def test_unapproving_an_audit_pick_fails_the_audit(self):
        self.calibrate_and_review()
        self.co.recipes["policy"]["menu-a"].update(audit_rate=1.0)
        self.co.accept_policy("menu-a")
        r = self.co.auto_approve()
        out = self.co.unapprove(r["approved"][0], "artifact")
        self.assertEqual(out["suspended"], True)                         # 1 failed > 0.1 x max(1, min_audits 2)
        a = self.co.audits()["menu-a"]
        self.assertEqual((a["failed"], a["pending"]), (1, len(r["approved"]) - 1))
        self.assertEqual(self.co.policies()[0]["state"], "suspended")

    def test_old_database_gains_policy_columns(self):
        self.co.db.close()
        db = __import__("sqlite3").connect(os.path.join(self.hd, "pipeline", "coord.db"))
        for col in ("approved_by", "audit", "audited", "calib"):
            db.execute(f"ALTER TABLE candidates DROP COLUMN {col}")
        db.execute("DROP TABLE policies"); db.commit(); db.close()
        self.co = hd_coord.Coordinator(hd=self.hd, assets=self.tmp.name, recipes=self.recipes, now=self.clock, source=fake_source)
        cols = [r[1] for r in self.co.db.execute("PRAGMA table_info(candidates)")]
        self.assertTrue({"approved_by", "audit", "audited", "calib"} <= set(cols))
        self.assertEqual(self.co.policies()[0]["state"], "off")


class Http(CoordinatorCase):
    def test_auth_claim_heartbeat_result_and_loopback_review(self):
        tok = self.co.add_worker("mini")
        self.co.enqueue(["tex/afs02_017_0_0"])
        srv = http.server.ThreadingHTTPServer(("127.0.0.1", 0), hd_coord.make_handler(self.co))
        threading.Thread(target=srv.serve_forever, daemon=True).start()
        url = f"http://127.0.0.1:{srv.server_address[1]}"
        def post(path, body, token=tok):
            req = urllib.request.Request(url + path, json.dumps(body).encode(), method="POST",
                                         headers={"Authorization": "Bearer " + token} if token else {})
            try:
                with urllib.request.urlopen(req) as r:
                    d = r.read(); return r.status, (json.loads(d) if d else None)
            except urllib.error.HTTPError as e:
                return e.code, None
        try:
            self.assertEqual(post("/api/claim", {"methods": ["seedvr2"]}, "wrong")[0], 401)
            code, job = post("/api/claim", {"methods": ["seedvr2"]})
            self.assertEqual((code, job["key"]), (200, "tex/afs02_017_0_0"))
            self.assertEqual(base64.b64decode(job["source_png"])[:4], b"\x89PNG")
            self.assertEqual(post("/api/heartbeat", {"job": job["id"], "gen": job["lease_gen"] + 1})[0], 409)
            self.assertEqual(post("/api/heartbeat", {"job": job["id"], "gen": job["lease_gen"]})[0], 200)
            p = candidate_png(288, 288)
            code, r = post("/api/result", {"job": job["id"], "gen": job["lease_gen"], "raw": base64.b64encode(p).decode(),
                                           "post": base64.b64encode(p).decode(), "meta": meta_for(p, p)})
            self.assertEqual((code, r["state"]), (200, "in_review"))
            self.assertEqual(post("/api/claim", {"methods": ["seedvr2"]})[0], 204)
            def get(path):
                try:
                    with urllib.request.urlopen(url + path) as g:
                        return g.status, json.loads(g.read())
                except urllib.error.HTTPError as e:
                    return e.code, None
            code, ls = get("/api/candidates?prefix=tex%2Fafs02_017_&state=in_review")
            self.assertEqual((code, [c["id"] for c in ls["candidates"]], ls["reasons"]), (200, [r["candidate"]], list(hd_recipes.REASONS)))
            self.assertEqual(get("/api/candidates?limit=x")[0], 400)
            self.assertEqual(post("/api/review", {"candidate": r["candidate"], "decision": "reject", "reason": "nope"}, None)[0], 400)
            code, rv = post("/api/review", {"candidate": r["candidate"], "decision": "approve", "seconds": 12.5}, None)
            self.assertEqual((code, rv["state"], rv["pack"]), (200, "approved", ["tex/afs02_017_0_0"]))
            self.assertEqual(post("/api/review", {"candidate": r["candidate"], "decision": "approve"}, None)[0], 409)
            code, rg = post("/api/regenerate", {"keys": ["tex/afs02_017_0_0"], "reason": "halo", "dry_run": True}, None)
            self.assertEqual((code, rg["queued"], rg["dry_run"]), (200, [{"key": "tex/afs02_017_0_0", "recipe": "lanczos-alpha", "job": None}], True))
            self.assertEqual(post("/api/regenerate", {"keys": ["tex/afs02_017_0_0"], "reason": "ugly"}, None)[0], 400)
            self.assertEqual(post("/api/regenerate", {"keys": "tex/afs02_017_0_0", "reason": "halo"}, None)[0], 400)
            self.assertEqual(post("/api/regenerate", {"reason": "halo"}, None)[0], 400)            # no selector
            code, rg = post("/api/regenerate", {"prefix": "tex/afs02_017_", "reason": "halo", "note": "rim"}, None)
            self.assertEqual((code, [q["key"] for q in rg["queued"]]), (200, ["tex/afs02_017_0_0"]))
            self.assertEqual(self.co.status()["jobs"], {"done": 1, "queued": 1})
            code, ls = get("/api/candidates?key=tex%2Fafs02_017_0_0")
            self.assertEqual((ls["candidates"][0]["in_pack"], "lanczos-alpha" in ls["recipes"]), (True, True))
            self.assertEqual(self.co.report()["median_review_s"], 12.5)
        finally:
            srv.shutdown(); srv.server_close()


class Script(unittest.TestCase):
    """tools/hd_pipeline.sh: dry runs with temporary settings, and a real run/stop of a loopback coordinator."""
    SH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "hd_pipeline.sh")

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.conf = os.path.join(self.tmp.name, "pipeline.env")
        write_bytes(self.conf, b"HD_LAN_HOST=10.9.8.7\nHD_MINI_SSH=u@10.9.8.6\n")
        self.env = dict(os.environ, HD_CONF=self.conf, HD_RUN_DIR=os.path.join(self.tmp.name, "run"),
                        HD_HD=os.path.join(self.tmp.name, "hd"), HD_PORT="18765")

    def tearDown(self):
        self.tmp.cleanup()

    def sh(self, *args, **env):
        import subprocess
        r = subprocess.run(["bash", self.SH, *args], env=dict(self.env, **env), capture_output=True, text=True, timeout=60)
        return r.returncode, r.stdout + r.stderr

    def test_syntax_help_and_unknown(self):
        import subprocess
        self.assertEqual(subprocess.run(["bash", "-n", self.SH]).returncode, 0)
        code, out = self.sh("help")
        self.assertEqual(code, 0); self.assertIn("start [all|coord|main|mini]", out)
        self.assertEqual(self.sh("bogus")[0], 2)

    def test_dry_start_and_stop(self):
        code, out = self.sh("start", HD_DRY="1")
        self.assertEqual(code, 0, out)
        wins = [l for l in out.splitlines() if l.startswith("would open Terminal window")]
        self.assertEqual([w.rsplit(" ", 2)[1:] for w in wins], [["'run'", "'coord'"], ["'run'", "'main'"], ["'run'", "'mini'"]])
        self.assertIn("'HD_LAN_HOST=10.9.8.7'", wins[0]); self.assertIn("'HD_PORT=18765'", wins[0])   # windows get the settings
        self.assertIn("u@10.9.8.6:~/cvs2-hd-worker/tools/", out)                                    # worker code synced first
        code, out = self.sh("start", "--local", HD_DRY="1")
        self.assertEqual((code, out.count("would open Terminal window")), (0, 2))                  # review: no Mini
        code, out = self.sh("terminal", "start", "mini", "--local", HD_DRY="1")             # the dashboard's route to the Mini
        self.assertEqual(code, 0, out)
        self.assertTrue(out.startswith("would open Terminal window") and out.rstrip().endswith("'start' 'mini' '--local'"), out)
        self.assertEqual(self.sh("terminal", "run", "coord", HD_DRY="1")[0], 1)
        code, out = self.sh("stop", HD_DRY="1")
        self.assertEqual(code, 0)
        self.assertIn("main: not running", out); self.assertIn("coord: not running", out)
        write_bytes(self.conf, b"HD_LAN_HOST=10.9.8.7\n")
        code, out = self.sh("start", HD_DRY="1")
        self.assertIn("worker mini: skipped", out)
        self.assertEqual(self.sh("start", "mini", HD_DRY="1")[0], 1)

    def test_dry_background_start(self):
        code, out = self.sh("start", "--background", HD_DRY="1")
        self.assertEqual(code, 0, out)
        bg = [l for l in out.splitlines() if l.startswith("would run in the background")]
        self.assertEqual([l.split(" (log ")[0].rsplit(" ", 2)[1:] for l in bg], [["run", "coord"], ["run", "main"], ["run", "mini"]])
        self.assertTrue(all(l.endswith(".log)") for l in bg))
        self.assertNotIn("Terminal", out)

    def test_background_coordinator_logs_and_stops(self):
        import socket, time as t
        with socket.socket() as so:
            so.bind(("127.0.0.1", 0)); port = str(so.getsockname()[1])
        code, out = self.sh("start", "coord", "--local", "--background", HD_PORT=port)
        try:
            self.assertEqual(code, 0, out)
            self.assertIn("started coord in the background", out)
            st = json.loads(self.sh("status", "--json", HD_PORT=port)[1])
            self.assertEqual(st["coord"]["state"], "running")
            log = os.path.join(st["run_dir"], "coord.log")
            for _ in range(50):
                if "hd_coord serving" in read_bytes(log).decode():
                    break
                t.sleep(0.1)
            self.assertIn("hd_coord serving on http://127.0.0.1:" + port, read_bytes(log).decode())
        finally:
            code, out = self.sh("stop", "coord", HD_PORT=port)
        self.assertEqual((code, "coord: stopped" in out), (0, True), out)

    def test_run_and_stop_a_loopback_coordinator(self):
        import socket, subprocess, time as t
        with socket.socket() as so:
            so.bind(("127.0.0.1", 0)); port = str(so.getsockname()[1])
        p = subprocess.Popen(["bash", self.SH, "run", "coord", "--local"], env=dict(self.env, HD_PORT=port),
                             stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        try:
            for _ in range(50):
                if "coordinator: running" in self.sh("status", HD_PORT=port)[1]:
                    break
                t.sleep(0.2)
            out = self.sh("status", HD_PORT=port)[1]
            self.assertIn("coordinator: running", out); self.assertIn("items: none", out)
            write_bytes(self.conf, b"HD_LAN_HOST=10.9.8.7\nHD_MINI_SSH=nobody@127.0.0.1\nHD_MINI_KEY=/nonexistent\n")
            st = json.loads(self.sh("status", "--json", HD_PORT=port)[1])          # the gallery's pipeline panel reads this
            self.assertEqual((st["coord"]["state"], type(st["coord"]["pid"]), st["main"], st["port"], st["lan_host"]),
                             ("running", int, {"state": "stopped", "pid": None}, int(port), "10.9.8.7"))
            self.assertEqual((st["mini"]["configured"], st["mini"]["state"]), (True, "unreachable"))
            write_bytes(self.conf, b"HD_LAN_HOST=10.9.8.7\n")
            self.assertEqual(json.loads(self.sh("status", "--json", HD_PORT=port)[1])["mini"],
                             {"configured": False, "state": None, "pid": None, "comfy": None})
            code, out = self.sh("stop", "coord", HD_PORT=port)
            self.assertEqual((code, "coord: stopped" in out), (0, True), out)
            self.assertEqual(p.wait(5), p.returncode)
            self.assertIn("coordinator: not running", self.sh("status", HD_PORT=port)[1])
        finally:
            if p.poll() is None:
                p.kill()


class Recipes(unittest.TestCase):
    def test_repo_recipes_validate_and_ladder(self):
        r = hd_recipes.load()
        self.assertEqual(hd_recipes.next_recipe(r, "tex/x", "portrait", []), "seedvr2-lab-bleed")
        self.assertEqual(hd_recipes.next_recipe(r, "tex/x", "portrait", [("seedvr2-lab-bleed", "changed_detail")]), "lanczos-alpha")
        self.assertIsNone(hd_recipes.next_recipe(r, "tex/x", "portrait", [("seedvr2-lab-bleed", None), ("lanczos-alpha", "blur_lacking_detail")]))
        # a halo rejection of the first sprite recipe still allows the second; palette_error skips it
        self.assertEqual(hd_recipes.next_recipe(r, "ss/1/chars/0000_8x8", "char_sprite", [("nearest-index", "halo")]), "seedvr2-reindex")
        self.assertIsNone(hd_recipes.next_recipe(r, "ss/1/chars/0000_8x8", "char_sprite", [("nearest-index", "palette_error")]))
        a, b = hd_recipes.snapshot(r, "lanczos-wrap", "tex/afs02_517_m120_0"), hd_recipes.snapshot(r, "lanczos-wrap", "tex/y")
        self.assertTrue(a["override"]["tiles"]); self.assertNotEqual(a["sha256"], b["sha256"])

    def test_rules_choose_by_class_size_and_mark(self):
        r = hd_recipes.load()
        self.assertEqual(hd_recipes.ladder(r, "tex/x", "portrait", (64, 64)), ["seedvr2-smooth", "lanczos-alpha"])
        self.assertEqual(hd_recipes.ladder(r, "tex/x", "portrait", (128, 64)), ["seedvr2-lab-bleed", "lanczos-alpha"])
        self.assertEqual(hd_recipes.ladder(r, "tex/x", "menu", (64, 64)), ["seedvr2-lab-bleed", "lanczos-alpha"])
        self.assertEqual(hd_recipes.ladder(r, "tex/afs02_252_m4540_0", "hud_font", (128, 128)), ["lanczos-alpha"])   # noise mark
        self.assertEqual(hd_recipes.ladder(r, "tex/afs02_517_m120_0", "stage", (4, 4)), ["seedvr2-lab-wrap", "lanczos-wrap"])  # override wins
        self.assertEqual(hd_recipes.next_recipe(r, "tex/x", "portrait", [("seedvr2-smooth", "changed_detail")], (64, 64)), "lanczos-alpha")
        self.assertEqual(hd_recipes.snapshot(r, "seedvr2-smooth")["params"]["workflow"], "seedvr2_4x_smooth.json")

    def test_validation_errors(self):
        bad = {"schema": 1, "recipe": {"x": {"version": 1, "method": "magic"}}}
        with self.assertRaisesRegex(hd_recipes.RecipeError, "method"):
            hd_recipes.validate(bad)
        bad = {"schema": 1, "recipe": {"x": {"version": 1, "method": "lanczos", "weak_to": ["meh"]}}}
        with self.assertRaisesRegex(hd_recipes.RecipeError, "weak_to"):
            hd_recipes.validate(bad)
        bad = {"schema": 1, "recipe": {}, "ladder": {"portrait": ["nope"]}}
        with self.assertRaisesRegex(hd_recipes.RecipeError, "unknown recipe"):
            hd_recipes.validate(bad)
        ok = {"version": 1, "method": "lanczos"}
        for rule, msg in (({"mark": "shiny", "ladder": ["x"]}, "mark"), ({"colour": "red", "ladder": ["x"]}, "unknown fields"),
                          ({"class": "portrait", "ladder": ["nope"]}, "known recipes"), ({"max_side": "64", "ladder": ["x"]}, "max_side")):
            with self.assertRaisesRegex(hd_recipes.RecipeError, msg):
                hd_recipes.validate({"schema": 1, "recipe": {"x": ok}, "rule": [rule]})
        with self.assertRaisesRegex(hd_recipes.RecipeError, "mark"):
            hd_recipes.validate({"schema": 1, "recipe": {"x": ok}, "override": {"tex/y": {"marks": ["shiny"]}}})


@unittest.skipIf(np is None, "numpy/Pillow not available (run with the ComfyUI venv python)")
class Post(unittest.TestCase):
    def setUp(self):
        self._ocr = os.environ.get("HD_OCR"); os.environ["HD_OCR"] = "0"     # synthetic pictures: no text check

    def tearDown(self):
        if self._ocr is None:
            os.environ.pop("HD_OCR", None)
        else:
            os.environ["HD_OCR"] = self._ocr

    def sprite_job(self, idx, recipe="nearest-index", post=()):
        h, w = idx.shape
        rgba = np.array(PALETTE, dtype=np.uint8)[idx]
        return {"key": "ss/1/chars/0000", "class": "char_sprite", "w": w, "h": h, "alpha": "binary", "format": "psmt4",
                "source_png": hd_post.encode_rgba(rgba), "indices": idx.tobytes(), "palette": PALETTE,
                "recipe": {"name": recipe, "method": recipe, "scale": 4, "pre": [], "post": list(post), "override": {}}}

    def texture_job(self, rgba, method="lanczos", alpha="binary", pre=(), post=(), override=None):
        return {"key": "tex/x", "class": "portrait", "w": rgba.shape[1], "h": rgba.shape[0], "alpha": alpha, "format": "psmt8",
                "source_png": hd_post.encode_rgba(rgba), "recipe": {"name": method, "method": method, "scale": 4,
                "pre": list(pre), "post": list(post), "override": override or {}}}

    def test_nearest_index_passes_every_gate(self):
        idx = np.zeros((8, 16), np.uint8); idx[2:6, 3:12] = 5; idx[3, 4] = 9
        raw, post, meta = hd_post.process(self.sprite_job(idx), {})
        self.assertEqual(meta["checks"]["hard"], [])
        self.assertEqual((meta["checks"]["soft"]["index_match"], meta["checks"]["soft"]["shift_src_px"]), (1.0, 0.0))
        ch = dict(hd_post.png_chunks(post))
        self.assertEqual(struct.unpack(">IIBB", ch[b"IHDR"][:10]), (64, 32, 4, 3))
        self.assertEqual(ch[b"tRNS"], bytes([0] + [255] * 15))

    def test_sprite_gates_catch_palette_index0_and_rgb(self):
        idx = np.zeros((8, 8), np.uint8); idx[2:6, 2:6] = 3
        job = self.sprite_job(idx)
        up = hd_post.nearest(idx, 4)
        wrong_pal = [list(c) for c in PALETTE]; wrong_pal[3] = [1, 2, 3, 255]
        self.assertIn("PLTE", hd_post.checks(hd_post.encode_indexed(up, wrong_pal), job)["hard"][0])
        holes = up.copy(); holes[10, 10] = 0
        self.assertIn("index 0 differs", hd_post.checks(hd_post.encode_indexed(holes, PALETTE), job)["hard"][0])
        rgb = hd_post.encode_rgba(np.array(PALETTE, np.uint8)[up])
        self.assertIn("4-bit indexed", hd_post.checks(rgb, job)["hard"][0])
        self.assertIn("size", hd_post.checks(hd_post.encode_indexed(up[:16], PALETTE), job)["hard"][0])

    def test_reindex_uses_only_neighbourhood_indices_and_exact_zero_blocks(self):
        idx = np.zeros((6, 6), np.uint8); idx[1:5, 1:5] = 2; idx[2:4, 2:4] = 7
        pal = PALETTE
        rgb = np.array(pal, np.uint8)[hd_post.nearest(idx, 4)][..., :3].astype(int)
        rgb = np.clip(rgb + 9, 0, 255).astype(np.uint8)                    # model drift
        rgb[0:4, 0:4] = (250, 250, 250)                                    # garbage in a transparent block
        out = hd_post.reindex(rgb, idx, pal, 4)
        self.assertTrue(np.array_equal(out == 0, hd_post.nearest(idx == 0, 4)))
        self.assertTrue(set(np.unique(out)) <= {0, 2, 7})
        self.assertEqual(hd_post.checks(hd_post.encode_indexed(out, pal), self.sprite_job(idx))["hard"], [])

    def test_texture_alpha_gates_and_forbidden_chunks(self):
        rgba = np.zeros((8, 8, 4), np.uint8); rgba[2:6, 2:6] = (200, 50, 50, 255)
        job = self.texture_job(rgba)
        rgb_only = hd_post.encode_rgba(hd_post.nearest(rgba, 4), alpha=False)
        self.assertIn("no alpha", hd_post.checks(rgb_only, job)["hard"][0])
        spill = hd_post.nearest(rgba, 4).copy(); spill[0, 0] = (9, 9, 9, 255)
        self.assertIn("outside the source silhouette", hd_post.checks(hd_post.encode_rgba(spill), job)["hard"][0])
        good = hd_post.encode_rgba(hd_post.nearest(rgba, 4))
        gama = good[:33] + struct.pack(">I", 4) + b"gAMA" + bytes(4) + struct.pack(">I", zlib.crc32(b"gAMA" + bytes(4))) + good[33:]
        self.assertIn("gAMA", hd_post.checks(gama, job)["hard"][0])
        self.assertEqual(hd_post.checks(good, job)["hard"], [])

    def test_lanczos_route_with_bleed_smooth_alpha_and_dematte(self):
        rgba = np.zeros((16, 16, 4), np.uint8); rgba[3:13, 3:13] = (40, 80, 160, 255)
        job = self.texture_job(rgba, pre=[{"op": "edge_bleed", "px": 8}],
                               post=[{"op": "exact_scale"}, {"op": "alpha_from_source", "mode": "smooth"},
                                     {"op": "dematte", "ring": 3}, {"op": "png_rgba"}])
        raw, post, meta = hd_post.process(job, {})
        self.assertEqual(meta["checks"]["hard"], [])
        out = hd_post.decode_rgba(post)
        self.assertTrue(set(np.unique(out[..., 3])) <= {0, 255})
        self.assertLess(abs(meta["checks"]["soft"]["halo_delta"]), 3)      # bleed: no light matte at the edge
        self.assertEqual(meta["checks"]["soft"]["shift_src_px"], 0.0)

    def test_dematte_removes_a_white_fringe(self):
        a = np.zeros((32, 32), bool); a[8:24, 8:24] = True
        rgba = np.zeros((32, 32, 4), np.uint8); rgba[a] = (60, 60, 60, 255)
        ring = a & ~hd_post.erode(a, 2); rgba[ring, :3] = 250
        out = hd_post.dematte(rgba, 3, [])
        self.assertLess(out[ring, :3].max(), 100)

    def test_wrap_seam_metric_and_shift_flag(self):
        tile = np.zeros((8, 8, 4), np.uint8); tile[..., 3] = 255; tile[..., 0] = np.arange(8)[None, :] * 30
        job = self.texture_job(tile, alpha="opaque", pre=[{"op": "wrap_pad", "px": 2}],
                               post=[{"op": "wrap_crop"}, {"op": "exact_scale"}, {"op": "png_rgba"}], override={"tiles": True})
        _, _, meta = hd_post.process(job, {})
        self.assertIn("tile_seam_ratio", meta["checks"]["soft"])
        shifted = np.roll(hd_post.nearest(tile, 4), 4, axis=1)
        self.assertGreaterEqual(hd_post.checks(hd_post.encode_rgba(shifted, alpha=False), job)["soft"]["shift_src_px"], 0.5)


    def test_text_check_flags_damaged_words_not_better_readings(self):
        if not os.path.exists(hd_post.DICT):
            self.skipTest("no system word list")
        self.assertEqual(hd_post.damaged(["SPECIAL", "MOVE", "FINISH"], ["SPEGIAL", "MOVE", "FINISH"]), ["SPECIAL>SPEGIAL"])
        self.assertEqual(hd_post.damaged(["MIKNONAIRE"], ["NOLLIONAIRE"]), ["MIKNONAIRE>NOLLIONAIRE"])   # misspelt result
        self.assertEqual(hd_post.damaged(["MILLENNIOM"], ["MILLENNIUM"]), [])        # the candidate reads better
        self.assertEqual(hd_post.damaged(["0123456789ABCDEF", "KDD"], ["01234567890BCDEF", "KDDI"]), [])   # codes: OCR noise
        self.assertEqual(hd_post.damaged(["HERE", "COMES"], ["COMES"]), ["HERE>-"])
        src = np.full((8, 8, 4), 200, np.uint8)
        job = self.texture_job(src, alpha="opaque")
        post = hd_post.encode_rgba(np.full((32, 32, 4), 200, np.uint8), alpha=False)
        fake = lambda imgs: [[("SUPER SPECIAL MOVE", 0.9)], [("SUPER SPEGIAL MOVE", 0.9)]]
        res = hd_post.checks(post, job, [], read_text=fake)
        self.assertEqual(res["soft"]["text"], {"words": 3, "changed": 1})
        self.assertIn("text_damage: 1 of 3 words read in the source damaged (SPECIAL>SPEGIAL)", res["flags"])
        none = lambda imgs: [[("~~", 0.9)], []]
        self.assertNotIn("text", hd_post.checks(post, job, [], read_text=none)["soft"])
        os.environ["HD_OCR"] = "0"
        self.assertEqual(hd_post.checks(post, job, [])["soft"]["text"], {"skipped": "text check off (HD_OCR=0)"})

    def test_ocr_helper_reads_rendered_text(self):
        import shutil
        if not shutil.which("swiftc") or not os.path.exists(hd_post.DICT):
            self.skipTest("needs swiftc (macOS Vision) and the system word list")
        os.environ.pop("HD_OCR", None)
        from PIL import Image, ImageDraw, ImageFont
        def render(text):
            im = Image.new("RGB", (520, 70), (20, 20, 20))
            ImageDraw.Draw(im).text((10, 10), text, fill=(250, 250, 250), font=ImageFont.load_default(size=40))
            return np.asarray(im, dtype=np.uint8)
        good, bad = render("SPECIAL MOVE FINISH"), render("SPEGIAL MOVE FINISH")
        lines = hd_post.ocr([good, bad])
        self.assertEqual(hd_post.words(lines[0]), ["SPECIAL", "MOVE", "FINISH"])
        self.assertEqual(hd_post.damaged(hd_post.words(lines[0]), hd_post.words(lines[1])), ["SPECIAL>SPEGIAL"])

if __name__ == "__main__":
    unittest.main()
