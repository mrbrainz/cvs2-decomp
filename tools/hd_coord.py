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
"""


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

    def _queue_next(self, db, key):
        it = db.execute("SELECT * FROM items WHERE key = ?", (key,)).fetchone()
        hist = [(r["recipe"], r["reason"]) for r in db.execute(
            "SELECT recipe, reason FROM candidates WHERE key = ? AND state IN ('rejected', 'invalid') ORDER BY id", (key,))]
        hist += [(r["recipe"], None) for r in db.execute("SELECT recipe FROM jobs WHERE key = ? AND state = 'quarantined'", (key,))]
        name = hd_recipes.next_recipe(self.recipes, key, it["class"], hist, (it["w"], it["h"]))
        if name is None:
            db.execute("UPDATE items SET state = 'needs_manual', updated = ? WHERE key = ?", (self.now(), key))
            self.event(db, "needs_manual", key, history=hist)
            return 0
        snap = hd_recipes.snapshot(self.recipes, name, key)
        cur = db.execute("INSERT INTO jobs(key, recipe, recipe_json, method, state, created) VALUES(?,?,?,?,?,?)",
                         (key, name, json.dumps(snap), snap["method"], "queued", self.now()))
        db.execute("UPDATE items SET state = 'queued', updated = ? WHERE key = ?", (self.now(), key))
        self.event(db, "queued", key, cur.lastrowid, recipe=name)
        return 1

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
        sql, args = "SELECT c.*, i.class FROM candidates c LEFT JOIN items i ON i.key = c.key WHERE 1", []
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
                        "dir": f"{c['key']}/{c['id']}"})
        return out

    def review(self, cid, decision, reason=None, note=None, seconds=None):
        """Approve (pack file for the key and its followers) or reject (next recipe queued). `seconds`: time the
        reviewer spent on this candidate (the gallery measures it), kept for `report`. Returns what changed."""
        if decision not in ("approve", "reject"):
            raise ValueError("decision is approve or reject")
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
                self.event(db, "approved", c["key"], c["job_id"], candidate=cid, keys=len(keys), seconds=seconds)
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
                snap = hd_recipes.snapshot(self.recipes, name, key)
                cur = db.execute("INSERT INTO jobs(key, recipe, recipe_json, method, state, created) VALUES(?,?,?,?,?,?)",
                                 (key, name, json.dumps(snap), snap["method"], "queued", self.now()))
                db.execute("UPDATE items SET state = 'queued', updated = ? WHERE key = ?", (self.now(), key))
                self.event(db, "try_queued", key, cur.lastrowid, recipe=name)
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
        return {"by_class_method": out, "workers": workers, **self.review_report(), "status": self.status()}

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
                return self.reply(200, {"reasons": list(hd_recipes.REASONS),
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
    elif a.cmd == "reclaim":
        print(co.reclaim(), "reclaimed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
