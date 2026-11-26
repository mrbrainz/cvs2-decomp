#!/usr/bin/env python3
"""HD art pipeline coordinator (P132): durable per-key queue, leases, candidate history, review and pack.

Standard library only; runs on the machine with disc/, the exports under assets/ and assets/hd/catalogue.json.
State: assets/hd/pipeline/coord.db (SQLite WAL), candidates under assets/hd/candidates/<key>/<id>/, approved
files copied to assets/hd/pack/<key>.png. Everything is disc-derived and gitignored. Protocol: docs/hd-pipeline.md.

Usage: hd_coord.py init
       hd_coord.py add-worker NAME                     print a new bearer token (stored hashed)
       hd_coord.py enqueue KEY.. | --class C [--limit N] [--dedup]
       hd_coord.py serve [--host 127.0.0.1] [--port 8765]   LAN: --host <this Mac's LAN address>
       hd_coord.py status | report [--json] | candidates [--state in_review] [--key KEY] [--prefix P]
       hd_coord.py review CANDIDATE approve | reject REASON [--note TEXT] [--seconds S]
       hd_coord.py requeue KEY                        quarantined/needs_manual -> next recipe again
       hd_coord.py try RECIPE KEY..                   one more candidate from a named recipe (comparisons; P136)
       hd_coord.py regenerate [KEY..] [--group P] [--set N] [--class C] [--made-by RECIPE [--version V]] [--stale]
                  [--approved-by WHO] [--from-file F] --reason R [--note T] [--recipe NAME] [--dry-run]
                                                      pack keys again (P139); the pack file stays until a replacement is approved
       hd_coord.py manifest [--check]                 rewrite assets/hd/pack/manifest.json from coord.db, or verify it
       hd_coord.py reclaim                            expire leases now (also runs every 15 s in serve)"""
import argparse, base64, hashlib, hmac, http.server, ipaddress, json, os, secrets, shutil, sqlite3, struct, sys
import threading, time, urllib.parse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hd_recipes

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "assets")
HD = os.path.join(ASSETS, "hd")
LEASE_TTL = 120.0          # seconds; workers heartbeat every LEASE_TTL / 4
MAX_FAILURES = 3           # transient failures + lease expiries before a job is quarantined
BACKOFF = 30.0             # seconds, doubled per failure
MAX_BODY = 256 << 20

SCHEMA = """
CREATE TABLE IF NOT EXISTS items(key TEXT PRIMARY KEY, class TEXT, w INT, h INT, format TEXT, alpha TEXT,
  src_sha TEXT, png_sha TEXT, palette_sha TEXT, rep_key TEXT, state TEXT, updated REAL);
CREATE TABLE IF NOT EXISTS jobs(id INTEGER PRIMARY KEY, key TEXT, recipe TEXT, recipe_json TEXT, method TEXT,
  state TEXT, failures INT DEFAULT 0, not_before REAL DEFAULT 0, owner TEXT, lease_gen INT DEFAULT 0,
  lease_expires REAL, created REAL, started REAL, finished REAL, last_error TEXT);
CREATE UNIQUE INDEX IF NOT EXISTS one_open_job ON jobs(key) WHERE state IN ('queued', 'leased');
CREATE TABLE IF NOT EXISTS candidates(id INTEGER PRIMARY KEY, job_id INT, key TEXT, recipe TEXT, method TEXT,
  worker TEXT, lease_gen INT, state TEXT, reason TEXT, note TEXT, raw_sha TEXT, post_sha TEXT, meta TEXT,
  created REAL, reviewed REAL, review_s REAL);
CREATE UNIQUE INDEX IF NOT EXISTS one_result_per_lease ON candidates(job_id, lease_gen);
CREATE TABLE IF NOT EXISTS events(id INTEGER PRIMARY KEY, t REAL, kind TEXT, key TEXT, job_id INT, worker TEXT, data TEXT);
CREATE TABLE IF NOT EXISTS workers(name TEXT PRIMARY KEY, token_sha TEXT, created REAL, last_seen REAL);
CREATE TABLE IF NOT EXISTS pack(key TEXT PRIMARY KEY, rep_key TEXT, candidate_id INT, recipe TEXT, recipe_version INT,
  recipe_sha TEXT, method TEXT, approved_by TEXT, approved REAL, post_sha TEXT, metrics TEXT, previous INT);
CREATE TABLE IF NOT EXISTS regens(id INTEGER PRIMARY KEY, t REAL, key TEXT, candidate_id INT, recipe TEXT,
  recipe_version INT, reason TEXT, note TEXT, job_id INT, queued_recipe TEXT);
"""
MANIFEST = "manifest.json"   # assets/hd/pack/manifest.json, rewritten from the pack table after every approve (P139)


class Conflict(Exception):
    """Stale lease or a state that does not allow the request (HTTP 409)."""


class Coordinator:
    def __init__(self, hd=HD, assets=ASSETS, recipes=None, now=time.time, source=None):
        self.hd, self.assets, self.now = hd, assets, now
        self.recipes = recipes or hd_recipes.load()
        os.makedirs(os.path.join(hd, "pipeline"), exist_ok=True)
        self.db_path = os.path.join(hd, "pipeline", "coord.db")
        self.lock = threading.RLock()
        self.db = sqlite3.connect(self.db_path, check_same_thread=False, isolation_level=None)
        self.db.row_factory = sqlite3.Row
        self.db.execute("PRAGMA journal_mode=WAL"); self.db.execute("PRAGMA synchronous=FULL")
        self.db.executescript(SCHEMA)
        if "review_s" not in [r[1] for r in self.db.execute("PRAGMA table_info(candidates)")]:
            self.db.execute("ALTER TABLE candidates ADD COLUMN review_s REAL")   # P134: databases made before review timing
        self._catalogue = None
        self.source = source or self._disc_source
        self._sets = {}
        self._backfill_pack()

    # ------------------------------------------------------------ helpers
    def tx(self):
        db = self.db
        class T:
            def __enter__(s):
                self.lock.acquire(); db.execute("BEGIN IMMEDIATE"); return db
            def __exit__(s, et, e, tb):
                try:
                    db.execute("COMMIT" if et is None else "ROLLBACK")
                finally:
                    self.lock.release()
        return T()

    def event(self, db, kind, key=None, job_id=None, worker=None, **data):
        db.execute("INSERT INTO events(t, kind, key, job_id, worker, data) VALUES(?,?,?,?,?,?)",
                   (self.now(), kind, key, job_id, worker, json.dumps(data, sort_keys=True)))

    def catalogue(self):
        if self._catalogue is None:
            with open(os.path.join(self.hd, "catalogue.json")) as f:
                cat = json.load(f)
            ix = {}
            for t in cat["textures"]:
                ix[t["key"]] = dict(t)
            for s in cat["sprite_sets"]:
                for c in s["chars"]:
                    ix[c["key"]] = dict(c, **{"class": s["class"], "format": s["format"], "alpha": "binary",
                                              "set": s["set"], "palette_sha256": s["palette_sha256"]})
            self._catalogue = ix
        return self._catalogue

    def _disc_source(self, item):
        """(export PNG bytes, extra job fields): sprite chars also get their 4bpp indices and palette 0 from the disc."""
        with open(os.path.join(self.assets, item["key"] + ".png"), "rb") as f:
            png = f.read()
        extra = {}
        if item["class"] == "char_sprite":
            import ss
            set_no, _, name = item["key"].split("/")[1:]
            d = self._sets.get(set_no)
            if d is None:
                d = self._sets[set_no] = ss.entry(set_no)
            _, _, w, h, idx = ss.char_index(d, int(name.split("_")[0]))
            extra = {"indices": idx, "palette": [list(c) for c in ss.palettes(d)[0]]}
        return png, extra

    # ------------------------------------------------------------ admin
    def add_worker(self, name):
        token = secrets.token_urlsafe(24)
        with self.tx() as db:
            db.execute("INSERT OR REPLACE INTO workers(name, token_sha, created) VALUES(?,?,?)",
                       (name, hashlib.sha256(token.encode()).hexdigest(), self.now()))
            self.event(db, "worker_added", worker=name)
        return token

    def auth(self, token):
        if not token:
            return None
        sha = hashlib.sha256(token.encode()).hexdigest()
        for row in self.db.execute("SELECT name, token_sha FROM workers"):
            if hmac.compare_digest(row["token_sha"], sha):
                return row["name"]
        return None

    def enqueue(self, keys, dedup=False):
        """Add catalogue keys and queue the first ladder recipe for each new source; returns (added, queued)."""
        cat = self.catalogue(); added = queued = 0
        with self.tx() as db:
            reps = {}
            if dedup:
                for row in db.execute("SELECT key, class, src_sha, palette_sha FROM items WHERE rep_key = key"):
                    reps[(row["class"], row["src_sha"], row["palette_sha"])] = row["key"]
            for key in keys:
                it = cat.get(key)
                if it is None:
                    raise KeyError(f"{key}: not in the catalogue")
                if db.execute("SELECT 1 FROM items WHERE key = ?", (key,)).fetchone():
                    continue
                png_path = os.path.join(self.assets, key + ".png")
                png_sha = hashlib.sha256(read_bytes(png_path)).hexdigest() if os.path.exists(png_path) else None
                group = (it["class"], it["sha256"], it.get("palette_sha256"))
                rep = reps.setdefault(group, key) if dedup else key
                state = "pending" if rep == key else "follows"
                db.execute("INSERT INTO items VALUES(?,?,?,?,?,?,?,?,?,?,?,?)",
                           (key, it["class"], it["w"], it["h"], it["format"], it["alpha"], it["sha256"], png_sha,
                            it.get("palette_sha256"), rep, state, self.now()))
                added += 1
                if rep == key:
                    queued += self._queue_next(db, key)
        return added, queued

    def _tag(self, name, version):
        """A history name for the ladder: the recipe name when `version` is its current version, else name@vN, so
        a recipe whose version was bumped since counts as not yet tried (its rejection reasons still apply)."""
        rc = self.recipes["recipe"].get(name)
        return name if rc is None or version is None or rc["version"] == version else f"{name}@v{version}"

    def _history(self, db, key):
        """[(recipe tag, reason)]: rejected and invalid candidates, quarantined jobs, and regenerations (P139:
        the recipe of the pack file that was sent back, with the reason it was sent back for)."""
        ver = lambda js: json.loads(js).get("version") if js else None
        hist = [(self._tag(r["recipe"], ver(r["recipe_json"])), r["reason"]) for r in db.execute(
            "SELECT c.recipe, c.reason, j.recipe_json FROM candidates c LEFT JOIN jobs j ON j.id = c.job_id "
            "WHERE c.key = ? AND c.state IN ('rejected', 'invalid') ORDER BY c.id", (key,))]
        hist += [(self._tag(r["recipe"], ver(r["recipe_json"])), None) for r in db.execute(
            "SELECT recipe, recipe_json FROM jobs WHERE key = ? AND state = 'quarantined'", (key,))]
        hist += [(self._tag(r["recipe"], r["recipe_version"]), r["reason"]) for r in db.execute(
            "SELECT recipe, recipe_version, reason FROM regens WHERE key = ? ORDER BY id", (key,))]
        return hist

    def _queue_next(self, db, key):
        it = db.execute("SELECT * FROM items WHERE key = ?", (key,)).fetchone()
        hist = self._history(db, key)
        name = hd_recipes.next_recipe(self.recipes, key, it["class"], hist, (it["w"], it["h"]))
        if name is None:
            db.execute("UPDATE items SET state = 'needs_manual', updated = ? WHERE key = ?", (self.now(), key))
            self.event(db, "needs_manual", key, history=hist)
            return 0
        self._queue_job(db, key, name, "queued")
        return 1

    def _queue_job(self, db, key, name, kind, **data):
        snap = hd_recipes.snapshot(self.recipes, name, key)
        cur = db.execute("INSERT INTO jobs(key, recipe, recipe_json, method, state, created) VALUES(?,?,?,?,?,?)",
                         (key, name, json.dumps(snap), snap["method"], "queued", self.now()))
        db.execute("UPDATE items SET state = 'queued', updated = ? WHERE key = ?", (self.now(), key))
        self.event(db, kind, key, cur.lastrowid, recipe=name, **data)
        return cur.lastrowid

    # ------------------------------------------------------------ worker protocol
    def claim(self, worker, methods):
        self.reclaim()
        with self.tx() as db:
            db.execute("UPDATE workers SET last_seen = ? WHERE name = ?", (self.now(), worker))
            qs = ",".join("?" * len(methods))
            row = db.execute(f"SELECT * FROM jobs WHERE state = 'queued' AND not_before <= ? AND method IN ({qs}) "
                             "ORDER BY id LIMIT 1", (self.now(), *methods)).fetchone()
            if row is None:
                return None
            gen = row["lease_gen"] + 1
            exp = self.now() + LEASE_TTL
            db.execute("UPDATE jobs SET state = 'leased', owner = ?, lease_gen = ?, lease_expires = ?, started = ? "
                       "WHERE id = ?", (worker, gen, exp, self.now(), row["id"]))
            db.execute("UPDATE items SET state = 'running', updated = ? WHERE key = ?", (self.now(), row["key"]))
            self.event(db, "leased", row["key"], row["id"], worker, gen=gen)
            it = dict(db.execute("SELECT * FROM items WHERE key = ?", (row["key"],)).fetchone())
        try:
            spec = self.spec(it, json.loads(row["recipe_json"]))
        except Conflict as e:
            self.fail(worker, row["id"], gen, str(e), transient=False)
            raise
        return {"id": row["id"], "lease_gen": gen, "lease_ttl": LEASE_TTL, **spec}

    def spec(self, it, recipe):
        """What a worker needs to process or check one item (no lease)."""
        png, extra = self.source(it)
        if it["png_sha"] and hashlib.sha256(png).hexdigest() != it["png_sha"]:
            raise Conflict(f"{it['key']}: source export changed since enqueue")
        return {"key": it["key"], "class": it["class"], "w": it["w"], "h": it["h"], "format": it["format"],
                "alpha": it["alpha"], "src_sha256": it["src_sha"], "recipe": recipe, "source_png": png, **extra}

    def manual_spec(self, key):
        it = self.db.execute("SELECT * FROM items WHERE key = ?", (key,)).fetchone()
        if it is None:
            raise KeyError(f"{key}: not enqueued")
        return self.spec(dict(it), self.manual_recipe(key))

    def manual_recipe(self, key):
        return {"name": "manual", "version": 1, "method": "manual", "params": {}, "pre": [], "post": [],
                "scale": self.recipes.get("scale", 4), "override": hd_recipes.override(self.recipes, key)}

    def _leased(self, db, worker, job_id, gen):
        row = db.execute("SELECT * FROM jobs WHERE id = ?", (job_id,)).fetchone()
        if row is None or row["state"] != "leased" or row["owner"] != worker or row["lease_gen"] != gen:
            raise Conflict(f"job {job_id} gen {gen}: lease not held by {worker}")
        return row

    def heartbeat(self, worker, job_id, gen):
        with self.tx() as db:
            self._leased(db, worker, job_id, gen)
            exp = self.now() + LEASE_TTL
            db.execute("UPDATE jobs SET lease_expires = ? WHERE id = ?", (exp, job_id))
            db.execute("UPDATE workers SET last_seen = ? WHERE name = ?", (self.now(), worker))
            return exp

    def result(self, worker, job_id, gen, raw, post, meta):
        """Store a candidate for a held lease. Stale -> Conflict (files kept under orphans/ as evidence)."""
        if hashlib.sha256(raw).hexdigest() != meta.get("raw_sha256") or hashlib.sha256(post).hexdigest() != meta.get("post_sha256"):
            raise ValueError("candidate bytes do not match their sha256")
        try:
            return self._result(worker, job_id, gen, raw, post, meta)
        except Conflict:
            d = os.path.join(self.hd, "pipeline", "orphans", f"job{job_id}_gen{gen}_{worker}")
            os.makedirs(d, exist_ok=True)
            write_bytes(os.path.join(d, "post.png"), post)
            with self.tx() as db:   # its own transaction: the refused one rolled back
                self.event(db, "stale_result", job_id=job_id, worker=worker, gen=gen)
            raise

    def _result(self, worker, job_id, gen, raw, post, meta):
        with self.tx() as db:
            job = self._leased(db, worker, job_id, gen)
            it = db.execute("SELECT * FROM items WHERE key = ?", (job["key"],)).fetchone()
            w, h = png_size(post)
            snap = json.loads(job["recipe_json"])
            hard = list(meta.get("checks", {}).get("hard", []))
            if (w, h) != (it["w"] * snap["scale"], it["h"] * snap["scale"]) and not hard:
                hard.append(f"coordinator: size {w}x{h}, expected {snap['scale']}x")
                meta.setdefault("checks", {})["hard"] = hard
            state = "invalid" if hard else "in_review"
            cur = db.execute("INSERT INTO candidates(job_id, key, recipe, method, worker, lease_gen, state, raw_sha, "
                             "post_sha, meta, created) VALUES(?,?,?,?,?,?,?,?,?,?,?)",
                             (job_id, job["key"], job["recipe"], job["method"], worker, gen, state,
                              meta["raw_sha256"], meta["post_sha256"], json.dumps(meta), self.now()))
            cid = cur.lastrowid
            d = self.candidate_dir(job["key"], cid)
            os.makedirs(d, exist_ok=True)
            for name, data in (("raw.png", raw), ("post.png", post)):
                with open(os.path.join(d, name), "wb") as f:
                    f.write(data)
            with open(os.path.join(d, "meta.json"), "w") as f:
                json.dump({"candidate": cid, "job": job_id, "key": job["key"], "worker": worker, "recipe": snap,
                           "src_sha256": it["src_sha"], **meta}, f, indent=1, sort_keys=True)
            db.execute("UPDATE jobs SET state = 'done', finished = ?, lease_expires = NULL WHERE id = ?", (self.now(), job_id))
            self.event(db, "candidate", job["key"], job_id, worker, candidate=cid, state=state,
                       seconds=meta.get("seconds", {}), flags=meta.get("checks", {}).get("flags", []))
            if state == "invalid":
                self._queue_next(db, job["key"])
            else:
                db.execute("UPDATE items SET state = 'in_review', updated = ? WHERE key = ?", (self.now(), job["key"]))
            return cid, state

    def fail(self, worker, job_id, gen, error, transient=True):
        with self.tx() as db:
            job = self._leased(db, worker, job_id, gen)
            self._failure(db, job, error, transient, worker)

    def _failure(self, db, job, error, transient, worker=None):
        n = job["failures"] + 1
        if transient and n < MAX_FAILURES:
            db.execute("UPDATE jobs SET state = 'queued', owner = NULL, lease_expires = NULL, failures = ?, "
                       "not_before = ?, last_error = ? WHERE id = ?", (n, self.now() + BACKOFF * 2 ** (n - 1), error, job["id"]))
            db.execute("UPDATE items SET state = 'queued', updated = ? WHERE key = ?", (self.now(), job["key"]))
            self.event(db, "retry", job["key"], job["id"], worker, error=error, failures=n)
        else:
            db.execute("UPDATE jobs SET state = 'quarantined', owner = NULL, lease_expires = NULL, failures = ?, "
                       "finished = ?, last_error = ? WHERE id = ?", (n, self.now(), error, job["id"]))
            db.execute("UPDATE items SET state = 'quarantined', updated = ? WHERE key = ?", (self.now(), job["key"]))
            self.event(db, "quarantined", job["key"], job["id"], worker, error=error, failures=n)

    def reclaim(self):
        """Expired leases go back to the queue (counted as a transient failure)."""
        n = 0
        with self.tx() as db:
            for job in db.execute("SELECT * FROM jobs WHERE state = 'leased' AND lease_expires < ?", (self.now(),)).fetchall():
                self._failure(db, job, f"lease expired (owner {job['owner']}, gen {job['lease_gen']})", True, job["owner"])
                n += 1
        return n

    # ------------------------------------------------------------ review and pack
    def candidate_dir(self, key, cid):
        return os.path.join(self.hd, "candidates", key, str(cid))

    def candidates(self, key=None, prefix=None, state=None, limit=None):
        """Candidate summaries (no pixels) for the review page, oldest first; files: candidates/<key>/<id>/."""
        sql, args = ("SELECT c.*, i.class, EXISTS(SELECT 1 FROM pack p WHERE p.candidate_id = c.id) in_pack "
                     "FROM candidates c LEFT JOIN items i ON i.key = c.key WHERE 1"), []
        for col, op, v in (("c.key", "=", key), ("c.state", "=", state)):
            if v:
                sql += f" AND {col} {op} ?"; args.append(v)
        if prefix:
            sql += " AND substr(c.key, 1, ?) = ?"; args += [len(prefix), prefix]
        sql += " ORDER BY c.key, c.id"
        if limit:
            sql += " LIMIT ?"; args.append(int(limit))
        out = []
        for c in self.db.execute(sql, args):
            m = json.loads(c["meta"] or "{}"); ck = m.get("checks", {}); sec = m.get("seconds", {})
            png = ck.get("soft", {}).get("png", {})
            out.append({"id": c["id"], "key": c["key"], "class": c["class"], "recipe": c["recipe"], "method": c["method"],
                        "worker": c["worker"], "state": c["state"], "reason": c["reason"], "note": c["note"],
                        "hard": ck.get("hard", []), "flags": ck.get("flags", []), "notes": m.get("notes", []),
                        "seconds": sec.get("total", round(sum(sec.values()), 3) if sec else None),
                        "size": [png["w"], png["h"]] if "w" in png else None,
                        "created": c["created"], "reviewed": c["reviewed"], "review_s": c["review_s"],
                        "in_pack": bool(c["in_pack"]),
                        "dir": f"{c['key']}/{c['id']}"})
        return out

    def review(self, cid, decision, reason=None, note=None, seconds=None, by="user"):
        """Approve (pack file for the key and its followers) or reject (next recipe queued). `seconds`: time the
        reviewer spent on this candidate (the gallery measures it), kept for `report`. `by`: who approved, "user" or
        "policy:ID" (P137), recorded in the pack manifest. Returns what changed."""
        if decision not in ("approve", "reject"):
            raise ValueError("decision is approve or reject")
        if not (by == "user" or (by.startswith("policy:") and len(by) > 7)):
            raise ValueError('approved_by is "user" or "policy:ID"')
        if decision == "reject" and reason not in hd_recipes.REASONS:
            raise ValueError(f"reason must be one of {hd_recipes.REASONS}")
        if seconds is not None:
            seconds = float(seconds)
            if not 0 <= seconds < 86400:
                raise ValueError("seconds must be 0 to 86400")
        with self.tx() as db:
            c = db.execute("SELECT * FROM candidates WHERE id = ?", (cid,)).fetchone()
            if c is None or c["state"] != "in_review":
                raise Conflict(f"candidate {cid} is not in review")
            if decision == "approve":
                db.execute("UPDATE candidates SET state = 'approved', reviewed = ?, note = ?, review_s = ? WHERE id = ?",
                           (self.now(), note, seconds, cid))
                keys = [r["key"] for r in db.execute("SELECT key FROM items WHERE rep_key = ?", (c["key"],))]
                src = os.path.join(self.candidate_dir(c["key"], cid), "post.png")
                for key in keys:
                    dst = os.path.join(self.hd, "pack", key + ".png")
                    os.makedirs(os.path.dirname(dst), exist_ok=True)
                    if os.path.exists(dst) and not self._from_pipeline(db, key, dst):
                        keep = os.path.join(self.hd, "pack_replaced", key + ".png")
                        os.makedirs(os.path.dirname(keep), exist_ok=True)
                        shutil.move(dst, keep)
                    shutil.copyfile(src, dst + ".tmp"); os.replace(dst + ".tmp", dst)
                    db.execute("UPDATE items SET state = 'approved', updated = ? WHERE key = ?", (self.now(), key))
                    self._pack_row(db, key, c, by, self.now())
                self.event(db, "approved", c["key"], c["job_id"], candidate=cid, keys=len(keys), seconds=seconds, by=by)
                self.write_manifest(db)
                return {"candidate": cid, "state": "approved", "pack": keys, "next": None}
            db.execute("UPDATE candidates SET state = 'rejected', reason = ?, note = ?, reviewed = ?, review_s = ? WHERE id = ?",
                       (reason, note, self.now(), seconds, cid))
            self.event(db, "rejected", c["key"], c["job_id"], candidate=cid, reason=reason, note=note, seconds=seconds)
            self._queue_next(db, c["key"])
            it = db.execute("SELECT state FROM items WHERE key = ?", (c["key"],)).fetchone()
            job = db.execute("SELECT recipe FROM jobs WHERE key = ? AND state = 'queued'", (c["key"],)).fetchone()
            return {"candidate": cid, "state": "rejected", "pack": [], "next": job["recipe"] if job else None,
                    "item": it["state"]}

    def _from_pipeline(self, db, key, path):
        sha = hashlib.sha256(read_bytes(path)).hexdigest()
        rep = db.execute("SELECT rep_key FROM items WHERE key = ?", (key,)).fetchone()["rep_key"]
        return db.execute("SELECT 1 FROM candidates WHERE key = ? AND post_sha = ?", (rep, sha)).fetchone() is not None

    # ------------------------------------------------------------ pack manifest (P139)
    def _pack_row(self, db, key, c, by, t):
        """Record candidate row `c` as the pack file of `key` (the key or a follower of c's key)."""
        job = db.execute("SELECT recipe_json FROM jobs WHERE id = ?", (c["job_id"],)).fetchone()
        snap = json.loads(job["recipe_json"]) if job and job["recipe_json"] else {}
        m = json.loads(c["meta"] or "{}"); ck = m.get("checks", {}); sec = m.get("seconds", {})
        metrics = {"soft": ck.get("soft", {}), "flags": ck.get("flags", []), "worker": c["worker"],
                   "seconds": sec.get("total", round(sum(sec.values()), 3) if sec else None)}
        old = db.execute("SELECT candidate_id FROM pack WHERE key = ?", (key,)).fetchone()
        prev = old["candidate_id"] if old and old["candidate_id"] != c["id"] else None
        db.execute("INSERT OR REPLACE INTO pack VALUES(?,?,?,?,?,?,?,?,?,?,?,?)",
                   (key, c["key"], c["id"], c["recipe"], snap.get("version"), snap.get("sha256"), c["method"], by, t,
                    c["post_sha"], json.dumps(metrics, sort_keys=True), prev))

    def _backfill_pack(self):
        """Databases from before P139: approved candidates whose post.png is still the pack file become pack rows
        (approved by the user: no policy existed). Runs once, while the pack table is empty."""
        if self.db.execute("SELECT 1 FROM pack LIMIT 1").fetchone() or \
                not self.db.execute("SELECT 1 FROM candidates WHERE state = 'approved' LIMIT 1").fetchone():
            return
        n = 0
        with self.tx() as db:
            for c in db.execute("SELECT * FROM candidates WHERE state = 'approved' ORDER BY reviewed, id").fetchall():
                for r in db.execute("SELECT key FROM items WHERE rep_key = ?", (c["key"],)).fetchall():
                    p = os.path.join(self.hd, "pack", r["key"] + ".png")
                    if os.path.exists(p) and hashlib.sha256(read_bytes(p)).hexdigest() == c["post_sha"]:
                        self._pack_row(db, r["key"], c, "user", c["reviewed"]); n += 1
            if n:
                self.event(db, "pack_backfilled", rows=n)
                self.write_manifest(db)

    def pack_rows(self, db=None):
        return [dict(r) for r in (db or self.db).execute(
            "SELECT p.*, i.class FROM pack p LEFT JOIN items i ON i.key = p.key ORDER BY p.key")]

    def _pack_pngs(self):
        root = os.path.join(self.hd, "pack"); out = set()
        for d, _, files in os.walk(root):
            for f in files:
                if f.endswith(".png"):
                    out.add(os.path.relpath(os.path.join(d, f), root)[:-4].replace(os.sep, "/"))
        return out

    def manifest(self, db=None):
        """The pack manifest: per key the candidate, recipe and version, who approved, metrics and date; `untraced`
        lists pack PNGs the pipeline has no record of (hand-placed or from before the pipeline)."""
        entries = {}
        for r in self.pack_rows(db):
            entries[r["key"]] = {"candidate": r["candidate_id"], "rep_key": r["rep_key"], "class": r["class"],
                                 "recipe": r["recipe"], "recipe_version": r["recipe_version"],
                                 "recipe_sha256": r["recipe_sha"], "method": r["method"], "approved_by": r["approved_by"],
                                 "approved": iso(r["approved"]), "approved_t": r["approved"],
                                 "post_sha256": r["post_sha"], "metrics": json.loads(r["metrics"] or "{}"),
                                 "previous": r["previous"], "stale": self.stale_why(r)}
        return {"schema": 1, "written": iso(self.now()), "count": len(entries), "entries": entries,
                "untraced": sorted(self._pack_pngs() - set(entries))}

    def write_manifest(self, db=None):
        path = os.path.join(self.hd, "pack", MANIFEST)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path + ".tmp", "w") as f:
            json.dump(self.manifest(db), f, indent=1, sort_keys=True)
        os.replace(path + ".tmp", path)
        return path

    def check_manifest(self):
        """Pack files against manifest.json: entries without a file, files whose bytes differ, PNGs not listed."""
        path = os.path.join(self.hd, "pack", MANIFEST)
        man = json.loads(read_bytes(path)) if os.path.exists(path) else {"entries": {}}
        pngs = self._pack_pngs(); out = {"missing": [], "changed": [], "untraced": [], "not_in_db": []}
        for k, e in sorted(man["entries"].items()):
            p = os.path.join(self.hd, "pack", k + ".png")
            if not os.path.exists(p):
                out["missing"].append(k)
            elif hashlib.sha256(read_bytes(p)).hexdigest() != e["post_sha256"]:
                out["changed"].append(k)
        out["untraced"] = sorted(pngs - set(man["entries"]))
        out["not_in_db"] = sorted(set(man["entries"]) ^ {r["key"] for r in self.pack_rows()})
        return out

    def stale_why(self, r):
        """Why a pack row is stale, or None: its recipe's version was bumped (or the recipe was removed)."""
        if r["method"] == "manual" or r["recipe"] == "manual":
            return None
        rc = self.recipes["recipe"].get(r["recipe"])
        if rc is None:
            return f"recipe {r['recipe']} no longer in recipes.toml"
        if r["recipe_version"] is not None and r["recipe_version"] < rc["version"]:
            return f"{r['recipe']} v{r['recipe_version']} -> v{rc['version']}"
        return None

    def stale(self):
        return [{"key": r["key"], "recipe": r["recipe"], "version": r["recipe_version"], "why": self.stale_why(r)}
                for r in self.pack_rows() if self.stale_why(r)]

    # ------------------------------------------------------------ regenerate (P139)
    def select_pack(self, keys=None, prefix=None, cls=None, made_by=None, version=None, stale=False, approved_by=None):
        """Pack rows matching every selector given (keys: exact keys, followers included as themselves)."""
        if version is not None and not made_by:
            raise ValueError("--version needs --made-by RECIPE")
        if not any([keys, prefix, cls, made_by, stale, approved_by]):
            raise ValueError("give at least one selector (keys, group, set, class, made-by, stale, approved-by, from-file)")
        want = set(keys) if keys else None
        out = []
        for r in self.pack_rows():
            if want is not None and r["key"] not in want:
                continue
            if prefix and not r["key"].startswith(prefix):
                continue
            if cls and r["class"] != cls:
                continue
            if made_by and r["recipe"] != made_by:
                continue
            if version is not None and r["recipe_version"] != version:
                continue
            if stale and not self.stale_why(r):
                continue
            if approved_by and not (r["approved_by"] == approved_by or
                                    (approved_by == "policy" and (r["approved_by"] or "").startswith("policy:"))):
                continue
            out.append(r)
        return out

    def regenerate(self, reason, note=None, recipe=None, dry_run=False, **sel):
        """Queue pack keys again: per representative, `recipe` or the next ladder recipe not weak to `reason` (the
        pack file's own recipe counts as tried at its version). The pack file and its manifest entry stay until a
        replacement is approved. Returns {queued: [{key, recipe, job}], skipped: [{key, why}], selected: N}."""
        if reason not in hd_recipes.REASONS:
            raise ValueError(f"reason must be one of {hd_recipes.REASONS}")
        if recipe is not None and recipe not in self.recipes["recipe"]:
            raise KeyError(f"unknown recipe {recipe!r}")
        if note is not None and len(note) > 2000:
            raise ValueError("note is at most 2,000 characters")
        rows = self.select_pack(**sel)
        listed = set(sel.get("keys") or ()) - {r["key"] for r in rows}
        skipped = [{"key": k, "why": "not in the pack (or not matching the other selectors)"} for k in sorted(listed)]
        queued, seen = [], set()
        with self.tx() as db:
            for r in rows:
                rep = r["rep_key"]
                if rep in seen:
                    continue
                seen.add(rep)
                it = db.execute("SELECT * FROM items WHERE key = ?", (rep,)).fetchone()
                if it is None:
                    skipped.append({"key": rep, "why": "not enqueued"}); continue
                if db.execute("SELECT 1 FROM jobs WHERE key = ? AND state IN ('queued', 'leased')", (rep,)).fetchone():
                    skipped.append({"key": rep, "why": "a job is already open"}); continue
                if db.execute("SELECT 1 FROM candidates WHERE key = ? AND state = 'in_review'", (rep,)).fetchone():
                    skipped.append({"key": rep, "why": "a candidate is already in review"}); continue
                pr = db.execute("SELECT * FROM pack WHERE key = ?", (rep,)).fetchone() or r
                if recipe:
                    classes = self.recipes["recipe"][recipe].get("classes", ())
                    if classes and it["class"] not in classes:
                        skipped.append({"key": rep, "why": f"recipe {recipe} is not for class {it['class']}"}); continue
                    name = recipe
                else:
                    hist = self._history(db, rep) + [(self._tag(pr["recipe"], pr["recipe_version"]), reason)]
                    name = hd_recipes.next_recipe(self.recipes, rep, it["class"], hist, (it["w"], it["h"]))
                    if name is None:
                        skipped.append({"key": rep, "why": "no ladder recipe left for this reason (use --recipe, or "
                                                           "hd_worker.py import)"}); continue
                if dry_run:
                    queued.append({"key": rep, "recipe": name, "job": None}); continue
                job = self._queue_job(db, rep, name, "regen_queued", reason=reason, note=note, pack_candidate=pr["candidate_id"])
                db.execute("INSERT INTO regens(t, key, candidate_id, recipe, recipe_version, reason, note, job_id, "
                           "queued_recipe) VALUES(?,?,?,?,?,?,?,?,?)", (self.now(), rep, pr["candidate_id"], pr["recipe"],
                                                                      pr["recipe_version"], reason, note, job, name))
                queued.append({"key": rep, "recipe": name, "job": job})
        return {"queued": queued, "skipped": skipped, "selected": len(rows), "dry_run": bool(dry_run)}

    def try_recipe(self, name, keys):
        """Queue one job with recipe `name` for keys that already exist and have no open job, whatever the ladder
        says (an A/B comparison). Earlier candidates stay as they are; the new one arrives in review beside them.
        Returns the number queued."""
        if name not in self.recipes["recipe"]:
            raise KeyError(f"unknown recipe {name!r}")
        classes = self.recipes["recipe"][name].get("classes", ())
        n = 0
        with self.tx() as db:
            for key in keys:
                it = db.execute("SELECT * FROM items WHERE key = ?", (key,)).fetchone()
                if it is None:
                    raise KeyError(f"{key}: not enqueued")
                if classes and it["class"] not in classes:
                    raise ValueError(f"{key}: recipe {name} is not for class {it['class']}")
                if it["rep_key"] != key:
                    raise ValueError(f"{key}: follows {it['rep_key']}; try the representative")
                if db.execute("SELECT 1 FROM jobs WHERE key = ? AND state IN ('queued', 'leased')", (key,)).fetchone():
                    raise Conflict(f"{key}: a job is already open")
                self._queue_job(db, key, name, "try_queued")
                n += 1
        return n

    def requeue(self, key):
        with self.tx() as db:
            it = db.execute("SELECT state FROM items WHERE key = ?", (key,)).fetchone()
            if it is None or it["state"] not in ("quarantined", "needs_manual"):
                raise Conflict(f"{key} is not quarantined or waiting for manual work")
            db.execute("UPDATE jobs SET state = 'queued', failures = 0, not_before = 0, owner = NULL WHERE key = ? "
                       "AND state = 'quarantined' AND id = (SELECT max(id) FROM jobs WHERE key = ?)", (key, key))
            if db.execute("SELECT 1 FROM jobs WHERE key = ? AND state = 'queued'", (key,)).fetchone():
                db.execute("UPDATE items SET state = 'queued' WHERE key = ?", (key,))
            else:
                self._queue_next(db, key)

    def manual(self, worker, key, post, meta):
        """A hand-made or imported file as a candidate (method manual): a job is created and leased to `worker`."""
        snap = self.manual_recipe(key)
        with self.tx() as db:
            db.execute("UPDATE jobs SET state = 'done', finished = ?, last_error = 'superseded by manual' "
                       "WHERE key = ? AND state = 'queued'", (self.now(), key))
            cur = db.execute("INSERT INTO jobs(key, recipe, recipe_json, method, state, owner, lease_gen, created, started) "
                             "VALUES(?,?,?,?,?,?,?,?,?)", (key, "manual", json.dumps(snap), "manual", "leased", worker, 1,
                                                          self.now(), self.now()))
            job_id = cur.lastrowid
        return self.result(worker, job_id, 1, post, post, dict(meta, raw_sha256=meta["post_sha256"]))

    # ------------------------------------------------------------ status and report
    def status(self):
        q = lambda sql: {r[0]: r[1] for r in self.db.execute(sql)}
        return {"items": q("SELECT state, count(*) FROM items GROUP BY state"),
                "jobs": q("SELECT state, count(*) FROM jobs GROUP BY state"),
                "candidates": q("SELECT state, count(*) FROM candidates GROUP BY state"),
                "leases": [dict(r) for r in self.db.execute(
                    "SELECT id, key, recipe, owner, lease_gen, lease_expires FROM jobs WHERE state = 'leased'")],
                "workers": [dict(r) for r in self.db.execute("SELECT name, last_seen FROM workers")]}

    def report(self):
        """Per class and method: jobs, failures, seconds per job, candidates by state; per worker: throughput."""
        rows = {}
        for c in self.db.execute("SELECT c.*, i.class FROM candidates c JOIN items i ON i.key = c.key"):
            k = f"{c['class']} / {c['method']}"
            r = rows.setdefault(k, {"candidates": 0, "states": {}, "seconds": [], "flags": 0, "reviewed": []})
            r["candidates"] += 1
            r["states"][c["state"]] = r["states"].get(c["state"], 0) + 1
            m = json.loads(c["meta"])
            sec = m.get("seconds", {})
            r["seconds"].append(sec["total"] if "total" in sec else sum(sec.values()))
            r["flags"] += bool(m.get("checks", {}).get("flags"))
            if c["reviewed"]:
                r["reviewed"].append(c["reviewed"])
        fails = {}
        for e in self.db.execute("SELECT e.kind, i.class, j.method FROM events e JOIN jobs j ON j.id = e.job_id "
                                 "JOIN items i ON i.key = j.key WHERE e.kind IN ('retry', 'quarantined')"):
            k = f"{e['class']} / {e['method']}"
            fails[k] = fails.get(k, 0) + 1
        out = {}
        for k, r in sorted(rows.items()):
            secs = sorted(r["seconds"])
            n = len(secs)
            out[k] = {"candidates": r["candidates"], "states": r["states"], "failures": fails.get(k, 0),
                      "failure_rate": round(fails.get(k, 0) / (n + fails.get(k, 0)), 3) if n else None,
                      "median_s": round(secs[n // 2], 2) if n else None, "total_s": round(sum(secs), 1),
                      "per_hour": round(3600 * n / sum(secs), 1) if sum(secs) else None,
                      "flagged": r["flags"], "review_share": round(r["flags"] / n, 3) if n else None}
        workers = {}
        for r in self.db.execute("SELECT worker, count(*) n, min(created) a, max(created) b FROM candidates GROUP BY worker"):
            workers[r["worker"]] = {"candidates": r["n"], "span_s": round(r["b"] - r["a"], 1)}
        pack = {}
        for r in self.pack_rows():
            pack[r["approved_by"]] = pack.get(r["approved_by"], 0) + 1
        regens = self.db.execute("SELECT count(*) FROM regens").fetchone()[0]
        return {"by_class_method": out, "workers": workers, **self.review_report(), "pack": pack, "stale": self.stale(),
                "regenerations": regens, "status": self.status()}

    def review_report(self):
        """Review workload: decisions, reasons, and time per review (gallery-measured `review_s`; reviews without it,
        e.g. from the CLI, only count and feed the gap between consecutive decisions)."""
        rows = self.db.execute("SELECT c.state, c.reason, c.reviewed, c.review_s, c.method, i.class FROM candidates c "
                               "LEFT JOIN items i ON i.key = c.key WHERE c.reviewed IS NOT NULL ORDER BY c.reviewed").fetchall()
        med = lambda v: round(sorted(v)[len(v) // 2], 1) if v else None
        timed = [r["review_s"] for r in rows if r["review_s"] is not None]
        reasons, per = {}, {}
        for r in rows:
            if r["reason"]:
                reasons[r["reason"]] = reasons.get(r["reason"], 0) + 1
            p = per.setdefault(f"{r['class']} / {r['method']}", {"reviews": 0, "approved": 0, "rejected": 0, "s": []})
            p["reviews"] += 1; p[r["state"]] = p.get(r["state"], 0) + 1
            if r["review_s"] is not None:
                p["s"].append(r["review_s"])
        times = [r["reviewed"] for r in rows]
        gaps = [b - a for a, b in zip(times, times[1:]) if b - a < 600]
        in_review = self.db.execute("SELECT count(*) FROM candidates WHERE state = 'in_review'").fetchone()[0]
        mean = round(sum(timed) / len(timed), 1) if timed else None
        return {"reviews": len(rows), "in_review": in_review,
                "decisions": {s: sum(r["state"] == s for r in rows) for s in ("approved", "rejected")},
                "reasons": dict(sorted(reasons.items())), "timed_reviews": len(timed),
                "median_review_s": med(timed), "mean_review_s": mean,
                "total_review_s": round(sum(timed), 1), "median_review_gap_s": med(gaps),
                "backlog_estimate_s": round(in_review * mean, 1) if mean is not None else None,
                "reviews_by_class_method": {k: {"reviews": v["reviews"], "approved": v["approved"], "rejected": v["rejected"],
                                                "median_review_s": med(v["s"])} for k, v in sorted(per.items())}}


def iso(t):
    return None if t is None else time.strftime("%Y-%m-%dT%H:%M:%SZ", time.gmtime(t))


def read_keys(path):
    """Keys from a test-build list: one per line, '#' comments, first token; assets/hd/pack/ or assets/ prefixes
    and a .png suffix are dropped."""
    out = []
    with open(path) as f:
        for line in f:
            line = line.split("#", 1)[0].strip()
            if not line:
                continue
            k = line.split()[0]
            for pre in ("assets/hd/pack/", "assets/"):
                if k.startswith(pre):
                    k = k[len(pre):]
            out.append(k[:-4] if k.endswith(".png") else k)
    return out


def read_bytes(path):
    with open(path, "rb") as f:
        return f.read()


def write_bytes(path, data):
    with open(path, "wb") as f:
        f.write(data)


def png_size(data):
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("not a PNG")
    return struct.unpack(">II", data[16:24])


# ------------------------------------------------------------------ HTTP
def b64(data):
    return base64.b64encode(data).decode()


def unb64(s):
    return base64.b64decode(s, validate=True)


def make_handler(co):
    class H(http.server.BaseHTTPRequestHandler):
        server_version = "cvs2-hd-coord/1"

        def log_message(self, fmt, *a):
            pass

        def reply(self, code, obj=None):
            body = json.dumps(obj).encode() if obj is not None else b""
            self.send_response(code)
            self.send_header("Content-Type", "application/json"); self.send_header("Content-Length", str(len(body)))
            self.end_headers(); self.wfile.write(body)

        def client_ok(self):
            ip = ipaddress.ip_address(self.client_address[0])
            return ip.is_loopback or ip.is_private

        def worker(self):
            tok = self.headers.get("Authorization", "")
            return co.auth(tok[7:] if tok.startswith("Bearer ") else "")

        def do_GET(self):
            if not self.client_ok():
                return self.reply(403)
            local = ipaddress.ip_address(self.client_address[0]).is_loopback
            path, _, query = self.path.partition("?")
            if path == "/api/status" and (local or self.worker()):
                return self.reply(200, co.status())
            if path == "/api/report" and local:
                return self.reply(200, co.report())
            if path == "/api/candidates" and local:
                q = {k: v[0] for k, v in urllib.parse.parse_qs(query).items()}
                try:
                    lim = int(q["limit"]) if q.get("limit") else None
                except ValueError:
                    return self.reply(400, {"error": "limit must be an integer"})
                return self.reply(200, {"reasons": list(hd_recipes.REASONS), "recipes": sorted(co.recipes["recipe"]),
                                        "candidates": co.candidates(q.get("key"), q.get("prefix"), q.get("state"), lim)})
            return self.reply(404 if local else 403)

        def do_POST(self):
            if not self.client_ok():
                return self.reply(403)
            n = int(self.headers.get("Content-Length", "0"))
            if n > MAX_BODY:
                return self.reply(413)
            try:
                body = json.loads(self.rfile.read(n) or b"{}")
            except ValueError:
                return self.reply(400, {"error": "bad json"})
            local = ipaddress.ip_address(self.client_address[0]).is_loopback
            try:
                if self.path == "/api/review":
                    if not local:
                        return self.reply(403)
                    r = co.review(int(body["candidate"]), body["decision"], body.get("reason"), body.get("note"), body.get("seconds"))
                    return self.reply(200, {"ok": True, **r})
                if self.path == "/api/regenerate":
                    if not local:
                        return self.reply(403)
                    sel = {k: body.get(k) for k in ("keys", "prefix", "cls", "made_by", "version", "approved_by")}
                    if sel["keys"] is not None and not (isinstance(sel["keys"], list) and all(isinstance(k, str) for k in sel["keys"])):
                        raise ValueError("keys must be a list of keys")
                    if sel["version"] is not None:
                        sel["version"] = int(sel["version"])
                    r = co.regenerate(body.get("reason"), body.get("note"), body.get("recipe"), bool(body.get("dry_run")),
                                      stale=bool(body.get("stale")), **sel)
                    return self.reply(200, {"ok": True, **r})
                w = self.worker()
                if w is None:
                    return self.reply(401)
                if self.path in ("/api/claim", "/api/spec"):
                    job = co.claim(w, body.get("methods", [])) if self.path == "/api/claim" else co.manual_spec(body["key"])
                    if job is None:
                        return self.reply(204)
                    job["source_png"] = b64(job["source_png"])
                    if "indices" in job:
                        job["indices"] = b64(job["indices"])
                    return self.reply(200, job)
                if self.path == "/api/heartbeat":
                    return self.reply(200, {"expires": co.heartbeat(w, int(body["job"]), int(body["gen"]))})
                if self.path == "/api/result":
                    cid, state = co.result(w, int(body["job"]), int(body["gen"]), unb64(body["raw"]), unb64(body["post"]), body["meta"])
                    return self.reply(200, {"candidate": cid, "state": state})
                if self.path == "/api/fail":
                    co.fail(w, int(body["job"]), int(body["gen"]), str(body.get("error"))[:2000], bool(body.get("transient", True)))
                    return self.reply(200, {"ok": True})
                if self.path == "/api/manual":
                    cid, state = co.manual(w, body["key"], unb64(body["post"]), body["meta"])
                    return self.reply(200, {"candidate": cid, "state": state})
            except Conflict as e:
                return self.reply(409, {"error": str(e)})
            except (KeyError, ValueError) as e:
                return self.reply(400, {"error": str(e)})
            return self.reply(404)
    return H


def serve(co, host, port):
    srv = http.server.ThreadingHTTPServer((host, port), make_handler(co))
    extra = None
    try:
        ip = ipaddress.ip_address(host)
    except ValueError:      # a host name: bound as given
        ip = None
    if ip is not None and not ip.is_loopback and not ip.is_unspecified:
        # A LAN bind also answers on 127.0.0.1, so the dashboard gallery (loopback-only review) reaches it (P134).
        extra = http.server.ThreadingHTTPServer(("127.0.0.1", port), make_handler(co))
        threading.Thread(target=extra.serve_forever, daemon=True).start()
    stop = threading.Event()
    def sweeper():
        while not stop.wait(15):
            n = co.reclaim()
            if n:
                print(f"reclaimed {n} expired lease(s)", flush=True)
    threading.Thread(target=sweeper, daemon=True).start()
    print(f"hd_coord serving on http://{host}:{port}" + (f" and http://127.0.0.1:{port}" if extra else "") + f" ({co.db_path})", flush=True)
    try:
        srv.serve_forever()
    finally:
        stop.set()
        if extra:
            extra.shutdown()


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--hd", default=HD, help="HD root holding catalogue.json, pipeline/, candidates/, pack/ (default assets/hd)")
    ap.add_argument("--recipes", default=hd_recipes.RECIPES, help="recipe file (default tools/hd_recipes/recipes.toml)")
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("init")
    p = sub.add_parser("add-worker"); p.add_argument("name")
    p = sub.add_parser("enqueue"); p.add_argument("keys", nargs="*"); p.add_argument("--class", dest="cls")
    p.add_argument("--limit", type=int); p.add_argument("--dedup", action="store_true")
    p = sub.add_parser("serve"); p.add_argument("--host", default="127.0.0.1"); p.add_argument("--port", type=int, default=8765)
    sub.add_parser("status"); p = sub.add_parser("report"); p.add_argument("--json", action="store_true")
    p = sub.add_parser("candidates"); p.add_argument("--state", default="in_review"); p.add_argument("--key"); p.add_argument("--prefix")
    p = sub.add_parser("review"); p.add_argument("candidate", type=int); p.add_argument("decision", choices=("approve", "reject"))
    p.add_argument("reason", nargs="?"); p.add_argument("--note"); p.add_argument("--seconds", type=float)
    p = sub.add_parser("requeue"); p.add_argument("key")
    p = sub.add_parser("try"); p.add_argument("recipe"); p.add_argument("keys", nargs="+")
    p = sub.add_parser("regenerate"); p.add_argument("keys", nargs="*"); p.add_argument("--group", help="key prefix, e.g. tex/afs02_017_")
    p.add_argument("--set", type=int, help="sprite set number (prefix ss/N/)"); p.add_argument("--class", dest="cls")
    p.add_argument("--made-by", help="recipe that made the pack file"); p.add_argument("--version", type=int, help="with --made-by")
    p.add_argument("--stale", action="store_true", help="pack files from an older recipe version")
    p.add_argument("--approved-by", help='"user", "policy" (any) or "policy:ID"')
    p.add_argument("--from-file", help="key list from a test build, one per line")
    p.add_argument("--reason", required=True, choices=hd_recipes.REASONS); p.add_argument("--note")
    p.add_argument("--recipe", help="queue this recipe instead of the next ladder recipe"); p.add_argument("--dry-run", action="store_true")
    p = sub.add_parser("manifest"); p.add_argument("--check", action="store_true")
    sub.add_parser("reclaim")
    a = ap.parse_args(argv)
    co = Coordinator(hd=a.hd, recipes=hd_recipes.load(a.recipes))
    if a.cmd == "init":
        print(co.db_path)
    elif a.cmd == "add-worker":
        tok = co.add_worker(a.name)
        path = os.path.join(co.hd, "pipeline", "tokens", a.name + ".token")
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(os.open(path, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600), "w") as f:
            f.write(tok + "\n")
        print(f"worker {a.name}: token written to {os.path.relpath(path, ROOT)} (copy it to the worker; not printed)")
    elif a.cmd == "enqueue":
        keys = list(a.keys)
        if a.cls:
            keys += [k for k, v in co.catalogue().items() if v["class"] == a.cls][:a.limit]
        print("added %d, queued %d" % co.enqueue(keys, a.dedup))
    elif a.cmd == "serve":
        serve(co, a.host, a.port)
    elif a.cmd == "status":
        print(json.dumps(co.status(), indent=1))
    elif a.cmd == "report":
        r = co.report()
        if a.json:
            print(json.dumps(r, indent=1))
        else:
            print("| class / method | candidates | states | failures | median s | per hour | flagged |")
            print("|---|---:|---|---:|---:|---:|---:|")
            for k, v in r["by_class_method"].items():
                print(f"| {k} | {v['candidates']} | {v['states']} | {v['failures']} | {v['median_s']} | {v['per_hour']} | {v['flagged']} |")
            print("workers:", r["workers"])
            print(f"reviews: {r['reviews']} ({r['decisions']['approved']} approved, {r['decisions']['rejected']} rejected), "
                  f"{r['in_review']} waiting; time per review: median {r['median_review_s']} s, mean {r['mean_review_s']} s "
                  f"over {r['timed_reviews']} timed, {r['total_review_s']} s in all; median gap {r['median_review_gap_s']} s; "
                  f"waiting work at the mean: {r['backlog_estimate_s']} s")
            if r["reasons"]:
                print("rejection reasons:", r["reasons"])
            print(f"pack: {sum(r['pack'].values())} keys by approver {r['pack']}; {r['regenerations']} regenerations; "
                  f"{len(r['stale'])} stale")
            for s_ in r["stale"]:
                print(f"  stale {s_['key']}: {s_['why']}")
            for k, v in r["reviews_by_class_method"].items():
                print(f"  {k}: {v['reviews']} reviews ({v['approved']} approved, {v['rejected']} rejected), median {v['median_review_s']} s")
    elif a.cmd == "candidates":
        for c in co.candidates(a.key, a.prefix, a.state):
            print(f"{c['id']}  {c['key']}  {c['recipe']}  {c['worker']}  {c['state']}  "
                  f"hard={c['hard']} flags={c['flags']}  -> {os.path.relpath(co.candidate_dir(c['key'], c['id']), ROOT)}")
    elif a.cmd == "review":
        print(json.dumps(co.review(a.candidate, a.decision, a.reason, a.note, a.seconds)))
    elif a.cmd == "requeue":
        co.requeue(a.key); print("ok")
    elif a.cmd == "try":
        print(co.try_recipe(a.recipe, a.keys), "queued")
    elif a.cmd == "regenerate":
        keys = list(a.keys) + (read_keys(a.from_file) if a.from_file else [])
        if a.group and a.set is not None:
            sys.exit("--group and --set are both key prefixes; give one")
        prefix = f"ss/{a.set}/" if a.set is not None else a.group
        r = co.regenerate(a.reason, a.note, a.recipe, a.dry_run, keys=keys or None, prefix=prefix, cls=a.cls,
                          made_by=a.made_by, version=a.version, stale=a.stale, approved_by=a.approved_by)
        for q in r["queued"]:
            print(f"{'would queue' if a.dry_run else 'queued'} {q['recipe']:<20} {q['key']}" + (f"  (job {q['job']})" if q["job"] else ""))
        for s_ in r["skipped"]:
            print(f"skipped {s_['key']}: {s_['why']}")
        print(f"{r['selected']} pack keys selected, {len(r['queued'])} {'would be ' if a.dry_run else ''}queued, {len(r['skipped'])} skipped")
    elif a.cmd == "manifest":
        if a.check:
            r = co.check_manifest()
            for k, v in r.items():
                print(f"{k}: {len(v)}" + (f"  {v[:20]}" if v else ""))
            return 1 if r["missing"] or r["changed"] or r["not_in_db"] else 0
        path = co.write_manifest()
        print(f"{os.path.relpath(path, ROOT)}: {len(co.pack_rows())} entries")
    elif a.cmd == "reclaim":
        print(co.reclaim(), "reclaimed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
