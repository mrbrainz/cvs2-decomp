#!/usr/bin/env python3
"""HD art pipeline worker (P132): claim leased jobs from the coordinator, run them locally, return candidates.

Run with a python that has numpy and Pillow (the ComfyUI venv). SeedVR2 jobs go to this machine's own ComfyUI,
which must listen on loopback only; the worker refuses any other ComfyUI address. Protocol: docs/hd-pipeline.md.

Usage: hd_worker.py run --coordinator http://HOST:8765 --token-file FILE [--name N] [--comfy http://127.0.0.1:8188]
                        [--methods nearest-index,lanczos,seedvr2] [--once] [--max-jobs N] [--spool DIR]
       hd_worker.py import KEY FILE --coordinator URL --token-file FILE      a redraw/manual file as a candidate

Interruption: every job lives in <spool>/job<id>_gen<g>/ until its result is accepted. On start the worker
re-sends finished results it still holds (accepted only if its lease is still current) and drops the rest."""
import argparse, base64, hashlib, ipaddress, json, os, platform, shutil, socket, sys, threading, time
import urllib.error, urllib.parse, urllib.request, uuid
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hd_post

HERE = os.path.dirname(os.path.abspath(__file__))


class Transient(Exception):
    """Worth retrying elsewhere or later: ComfyUI down, timeout, network."""


class Api:
    def __init__(self, url, token):
        self.url, self.token = url.rstrip("/"), token

    def post(self, path, body, timeout=120):
        req = urllib.request.Request(self.url + path, json.dumps(body).encode(), method="POST",
                                     headers={"Authorization": "Bearer " + self.token, "Content-Type": "application/json"})
        try:
            with urllib.request.urlopen(req, timeout=timeout) as r:
                data = r.read()
                return r.status, (json.loads(data) if data else None)
        except urllib.error.HTTPError as e:
            data = e.read()
            return e.code, (json.loads(data) if data else None)
        except (urllib.error.URLError, socket.timeout, ConnectionError) as e:
            raise Transient(f"coordinator {self.url}: {e}") from e


# ------------------------------------------------------------------ ComfyUI (loopback only)
class Comfy:
    def __init__(self, url, models_root):
        u = urllib.parse.urlparse(url)
        host = u.hostname or ""
        if not (host == "localhost" or ipaddress.ip_address(socket.gethostbyname(host)).is_loopback):
            raise SystemExit(f"refusing ComfyUI at {url}: workers only talk to their own loopback ComfyUI")
        self.url, self.models_root = url.rstrip("/"), models_root
        self._shas = {}

    def get(self, path, timeout=30):
        try:
            with urllib.request.urlopen(self.url + path, timeout=timeout) as r:
                return r.read()
        except (urllib.error.URLError, socket.timeout, ConnectionError) as e:
            raise Transient(f"ComfyUI {self.url}{path}: {e}") from e

    def alive(self):
        try:
            return json.loads(self.get("/system_stats", 5))
        except (Transient, ValueError):
            return None

    def upload(self, png, name):
        boundary = uuid.uuid4().hex
        body = (f"--{boundary}\r\nContent-Disposition: form-data; name=\"image\"; filename=\"{name}\"\r\n"
                f"Content-Type: image/png\r\n\r\n").encode() + png + \
               (f"\r\n--{boundary}\r\nContent-Disposition: form-data; name=\"subfolder\"\r\n\r\ncvs2_hd"
                f"\r\n--{boundary}\r\nContent-Disposition: form-data; name=\"overwrite\"\r\n\r\ntrue\r\n--{boundary}--\r\n").encode()
        req = urllib.request.Request(self.url + "/upload/image", body, method="POST",
                                     headers={"Content-Type": f"multipart/form-data; boundary={boundary}"})
        try:
            with urllib.request.urlopen(req, timeout=60) as r:
                d = json.loads(r.read())
        except (urllib.error.URLError, socket.timeout, ConnectionError) as e:
            raise Transient(f"ComfyUI upload: {e}") from e
        return f"{d['subfolder']}/{d['name']}" if d.get("subfolder") else d["name"]

    def model_info(self, name, kind):
        path = os.path.join(self.models_root, kind, name)
        if not os.path.exists(path):
            return {"name": name, "sha256": None, "note": f"not found under {kind}/"}
        st = os.stat(path); k = (path, st.st_size, st.st_mtime)
        if k not in self._shas:
            h = hashlib.sha256()
            with open(path, "rb") as f:
                for b in iter(lambda: f.read(1 << 24), b""):
                    h.update(b)
            self._shas[k] = h.hexdigest()
        return {"name": name, "size": st.st_size, "sha256": self._shas[k]}

    def upscale(self, rgb, recipe, tag, timeout=900):
        p = recipe["params"]
        name = self.upload(hd_post.encode_rgba(rgb, alpha=False), f"{tag}.png")
        with open(os.path.join(HERE, "hd_recipes", p["workflow"])) as f:
            wf = json.load(f)
        subst = {"$INPUT": name, "$SCALE": float(recipe["scale"]), "$UNET": p["unet"], "$VAE": p["vae"],
                 "$SEED": int(p["seed"]), "$COLOR": p["color"], "$PREFIX": f"cvs2_hd/{tag}"}
        for node in wf.values():
            for k, v in node["inputs"].items():
                if isinstance(v, str) and v in subst:
                    node["inputs"][k] = subst[v]
        req = urllib.request.Request(self.url + "/prompt", json.dumps({"prompt": wf, "client_id": tag}).encode(),
                                     method="POST", headers={"Content-Type": "application/json"})
        try:
            with urllib.request.urlopen(req, timeout=60) as r:
                pid = json.loads(r.read())["prompt_id"]
        except urllib.error.HTTPError as e:
            raise ValueError(f"ComfyUI rejected the workflow: {e.read()[:500]!r}") from e
        except (urllib.error.URLError, socket.timeout, ConnectionError) as e:
            raise Transient(f"ComfyUI prompt: {e}") from e
        t0 = time.monotonic()
        while True:
            h = json.loads(self.get(f"/history/{pid}"))
            if pid in h:
                st = h[pid].get("status", {})
                if st.get("status_str") == "error":
                    raise Transient(f"ComfyUI execution error: {json.dumps(st)[:500]}")
                if st.get("completed") or h[pid].get("outputs"):
                    break
            if time.monotonic() - t0 > timeout:
                raise Transient(f"ComfyUI prompt {pid} timed out after {timeout} s")
            time.sleep(0.5)
        img = next(i for out in h[pid]["outputs"].values() for i in out.get("images", ()))
        q = urllib.parse.urlencode({"filename": img["filename"], "subfolder": img["subfolder"], "type": img["type"]})
        return hd_post.decode_rgba(self.get(f"/view?{q}", 120))[..., :3].copy()


# ------------------------------------------------------------------ worker loop
class Worker:
    def __init__(self, api, name, spool, comfy=None, methods=None):
        self.api, self.name, self.spool, self.comfy = api, name, spool, comfy
        self.methods = methods or (["nearest-index", "lanczos"] + (["seedvr2"] if comfy and comfy.alive() else []))
        os.makedirs(spool, exist_ok=True)

    def versions(self, recipe):
        import numpy, PIL
        v = {"python": platform.python_version(), "numpy": numpy.__version__, "pillow": PIL.__version__,
             "host": socket.gethostname(), "worker_code": self.code_sha()}
        if recipe["method"] == "seedvr2" and self.comfy:
            st = self.comfy.alive() or {}
            v["comfyui"] = st.get("system", {}).get("comfyui_version")
            v["models"] = [self.comfy.model_info(recipe["params"]["unet"], "diffusion_models"),
                           self.comfy.model_info(recipe["params"]["vae"], "vae")]
        return v

    @staticmethod
    def code_sha():
        h = hashlib.sha256()
        for f in ("hd_post.py", "hd_worker.py", "hd_ocr.swift", os.path.join("hd_recipes", "seedvr2_4x.json"),
                  os.path.join("hd_recipes", "seedvr2_4x_smooth.json")):
            with open(os.path.join(HERE, f), "rb") as fh:
                h.update(fh.read())
        return h.hexdigest()[:16]

    def recover(self):
        """Re-send finished results left by an interrupted run or an unreachable coordinator; drop unfinished jobs
        (only called between jobs, so an unfinished directory is from a killed run and its lease is gone or going)."""
        for d in sorted(os.listdir(self.spool)):
            path = os.path.join(self.spool, d)
            if not d.startswith("job") or not os.path.isdir(path):
                continue
            res = os.path.join(path, "result.json")
            if os.path.exists(res):
                with open(res) as f:
                    body = json.load(f)
                code, r = self.api.post("/api/result", body)
                print(f"recover {d}: {code} {r}", flush=True)
                if code in (200, 409, 400):
                    shutil.rmtree(path)
            else:
                print(f"recover {d}: unfinished, dropped (the coordinator reclaims its lease)", flush=True)
                shutil.rmtree(path)

    def heartbeat(self, job, stop, lost):
        while not stop.wait(job["lease_ttl"] / 4):
            try:
                code, _ = self.api.post("/api/heartbeat", {"job": job["id"], "gen": job["lease_gen"]}, timeout=20)
            except Transient:
                continue
            if code == 409:
                lost.set(); return

    def run_one(self):
        code, job = self.api.post("/api/claim", {"methods": self.methods})
        if code == 204:
            return False
        if code != 200:
            print(f"claim: {code} {job}", flush=True)
            return code == 409   # a bad source was quarantined; keep going
        d = os.path.join(self.spool, f"job{job['id']}_gen{job['lease_gen']}")
        os.makedirs(d, exist_ok=True)
        job["source_png"] = base64.b64decode(job["source_png"])
        if "indices" in job:
            job["indices"] = base64.b64decode(job["indices"])
        stop, lost = threading.Event(), threading.Event()
        hb = threading.Thread(target=self.heartbeat, args=(job, stop, lost), daemon=True); hb.start()
        t0 = time.monotonic()
        try:
            ups = {"seedvr2": lambda rgb, rc: self.comfy.upscale(rgb, rc, f"job{job['id']}_g{job['lease_gen']}")} if self.comfy else {}
            raw, post, meta = hd_post.process(job, ups)
            meta["seconds"]["total"] = round(time.monotonic() - t0, 3)
            meta["versions"] = self.versions(job["recipe"])
            meta["worker"] = self.name
            body = {"job": job["id"], "gen": job["lease_gen"], "raw": base64.b64encode(raw).decode(),
                    "post": base64.b64encode(post).decode(), "meta": meta}
            with open(os.path.join(d, "result.json.tmp"), "w") as f:
                json.dump(body, f)
            os.replace(os.path.join(d, "result.json.tmp"), os.path.join(d, "result.json"))
        except Exception as e:   # noqa: BLE001 - every failure is reported to the coordinator
            stop.set()
            transient = isinstance(e, Transient)
            print(f"job {job['id']} {job['key']}: {'transient' if transient else 'failed'}: {e}", flush=True)
            if not lost.is_set():
                self.api.post("/api/fail", {"job": job["id"], "gen": job["lease_gen"], "error": f"{type(e).__name__}: {e}",
                                            "transient": transient})
            shutil.rmtree(d, ignore_errors=True)
            return True
        stop.set()
        try:
            code, r = self.api.post("/api/result", body)
        except Transient as e:
            print(f"job {job['id']}: result kept in {d} ({e}); re-sent when the coordinator answers", flush=True)
            return True
        print(f"job {job['id']} {job['key']} [{job['recipe']['name']}]: {code} {r} "
              f"{meta['seconds']['total']} s flags={meta['checks']['flags']} hard={meta['checks']['hard']}", flush=True)
        if code in (200, 409, 400):
            shutil.rmtree(d, ignore_errors=True)
        return True

    def run(self, once=False, max_jobs=None, poll=5.0):
        self.recover()
        n = 0
        print(f"worker {self.name}: methods {self.methods}, spool {self.spool}", flush=True)
        while max_jobs is None or n < max_jobs:
            try:
                self.recover()
                did = self.run_one()
            except Transient as e:
                print(f"{e}; retrying in {poll} s", flush=True); time.sleep(poll); continue
            if did:
                n += 1
            elif once:
                break
            else:
                time.sleep(poll)
        return n


def import_manual(api, key, path, name):
    code, spec = api.post("/api/spec", {"key": key})
    if code != 200:
        raise SystemExit(f"spec {key}: {code} {spec}")
    spec["source_png"] = base64.b64decode(spec["source_png"])
    if "indices" in spec:
        spec["indices"] = base64.b64decode(spec["indices"])
    with open(path, "rb") as f:
        post = f.read()
    meta = {"checks": hd_post.checks(post, spec), "notes": [f"manual import of {os.path.basename(path)}"],
            "seconds": {}, "post_sha256": hashlib.sha256(post).hexdigest(), "worker": name}
    code, r = api.post("/api/manual", {"key": key, "post": base64.b64encode(post).decode(), "meta": meta})
    print(code, r, meta["checks"])
    return 0 if code == 200 else 1


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    for p in (sub.add_parser("run"), sub.add_parser("import")):
        p.add_argument("--coordinator", required=True); p.add_argument("--token-file", required=True)
        p.add_argument("--name", default=socket.gethostname().split(".")[0])
    r = sub.choices["run"]
    r.add_argument("--comfy", default="http://127.0.0.1:8188"); r.add_argument("--no-comfy", action="store_true")
    r.add_argument("--models-root", default=os.path.expanduser("~/ComfyUI-Shared/models"))
    r.add_argument("--methods"); r.add_argument("--once", action="store_true"); r.add_argument("--max-jobs", type=int)
    r.add_argument("--spool")
    i = sub.choices["import"]; i.add_argument("key"); i.add_argument("file")
    a = ap.parse_args(argv)
    with open(a.token_file) as f:
        api = Api(a.coordinator, f.read().strip())
    if a.cmd == "import":
        return import_manual(api, a.key, a.file, a.name)
    comfy = None if a.no_comfy else Comfy(a.comfy, a.models_root)
    spool = a.spool or os.path.expanduser(f"~/Library/Caches/cvs2-hd-worker/{a.name}")
    w = Worker(api, a.name, spool, comfy, a.methods.split(",") if a.methods else None)
    w.run(a.once, a.max_jobs)
    return 0


if __name__ == "__main__":
    sys.exit(main())
