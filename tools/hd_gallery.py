"""P126: local HD art gallery -- originals in scope for upscaling next to their upscaled versions.

Usage (repo root):
  python3 tools/hd_gallery.py serve [--port 8765] [--scale 4] [--orig assets] [--hd assets/hd/pack]
  python3 tools/hd_gallery.py summary [--scale 4] [--orig assets] [--hd assets/hd/pack]

In scope (exports from tools/tex.py and tools/ss.py, docs/hd-art-gallery.md):
  <orig>/tex/*.png              TIM2 textures      key tex/<name>.png
  <orig>/ss/<set>/chars/*.png   sprite-set chars   key ss/<set>/chars/<name>.png
An upscale is the file at <hd>/<key> (same relative path). Everything here is disc-derived and
gitignored; the server binds 127.0.0.1 only. stdlib only.
"""
import argparse
import json
import os
import re
import struct
import sys
import urllib.parse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

PNG_SIG = b"\x89PNG\r\n\x1a\n"
CHAR_NAME = re.compile(r"_(\d+)x(\d+)\.png$")  # ss.py chars/NNNN_WxH.png: size without opening the file
COLOR_TYPES = {0: "grey", 2: "RGB", 3: "indexed", 4: "grey+alpha", 6: "RGBA"}


def png_info(path):
    """(width, height, bit depth, colour type) from the IHDR, or None if not a PNG."""
    try:
        with open(path, "rb") as f:
            head = f.read(29)
    except OSError:
        return None
    if len(head) < 29 or head[:8] != PNG_SIG or head[12:16] != b"IHDR":
        return None
    w, h, depth, ctype = struct.unpack(">IIBB", head[16:26])
    return w, h, depth, ctype


def scan_originals(orig):
    """Yield (key, group, kind) for every in-scope original."""
    tex_dir = os.path.join(orig, "tex")
    if os.path.isdir(tex_dir):
        for name in sorted(os.listdir(tex_dir)):
            if name.lower().endswith(".png"):
                stem = name[:-4]
                parts = stem.split("_")
                group = "tex/" + "_".join(parts[:2]) if len(parts) >= 2 else "tex/other"
                yield "tex/" + name, group, "texture"
    ss_dir = os.path.join(orig, "ss")
    if os.path.isdir(ss_dir):
        for sset in sorted(os.listdir(ss_dir)):
            chars = os.path.join(ss_dir, sset, "chars")
            if not os.path.isdir(chars):
                continue
            for name in sorted(os.listdir(chars)):
                if name.lower().endswith(".png"):
                    yield f"ss/{sset}/chars/{name}", "ss/" + sset, "sprite char"


def check(kind, o, h, scale):
    """Problems with an upscale (list of strings); o/h are png_info tuples."""
    if h is None:
        return ["not a readable PNG"]
    issues = []
    if o is None:
        return ["original unreadable"]
    rx, ry = h[0] / o[0], h[1] / o[1]
    if rx != ry or rx != int(rx):
        issues.append(f"size {h[0]}x{h[1]} is not an integer multiple of {o[0]}x{o[1]}")
    elif scale and int(rx) != scale:
        issues.append(f"scale {int(rx)}x, expected {scale}x")
    if kind == "sprite char" and h[3] != 3:
        issues.append(f"{COLOR_TYPES.get(h[3], h[3])}, sprite chars must be indexed (P115)")
    if kind == "sprite char" and h[3] == 3 and h[2] > 4:
        issues.append(f"{h[2]}-bit indexed, sprite chars use 16 colours (4-bit)")
    return issues


def build_index(orig, hd, scale):
    items, seen = [], set()
    for key, group, kind in scan_originals(orig):
        m = CHAR_NAME.search(key) if kind == "sprite char" else None
        o = (int(m.group(1)), int(m.group(2)), 8, 6) if m else png_info(os.path.join(orig, key))
        hd_path = os.path.join(hd, key)
        has = os.path.isfile(hd_path)
        h = png_info(hd_path) if has else None
        item = {"key": key, "group": group, "kind": kind,
                "orig": list(o[:2]) if o else None, "orig_type": COLOR_TYPES.get(o[3]) if o else None,
                "hd": list(h[:2]) if h else None, "hd_type": COLOR_TYPES.get(h[3]) if h else None,
                "done": has, "issues": check(kind, o, h, scale) if has else []}
        items.append(item)
        seen.add(key)
    orphans = []
    if os.path.isdir(hd):
        for root, _, files in os.walk(hd):
            for name in files:
                if name.lower().endswith(".png"):
                    key = os.path.relpath(os.path.join(root, name), hd).replace(os.sep, "/")
                    if key not in seen:
                        orphans.append(key)
    groups = {}
    for it in items:
        g = groups.setdefault(it["group"], {"group": it["group"], "kind": it["kind"], "total": 0, "done": 0, "issues": 0})
        g["total"] += 1
        g["done"] += it["done"]
        g["issues"] += bool(it["issues"])
    return {"items": items, "groups": sorted(groups.values(), key=lambda g: g["group"]), "orphans": sorted(orphans),
            "total": len(items), "done": sum(i["done"] for i in items),
            "issues": sum(bool(i["issues"]) for i in items), "scale": scale}


def safe_path(root, key):
    """root/key if it stays inside root, else None."""
    root = os.path.realpath(root)
    p = os.path.realpath(os.path.join(root, key))
    return p if p.startswith(root + os.sep) else None


def filter_items(items, group, state):
    out = [i for i in items if not group or i["group"] == group]
    if state == "done":
        out = [i for i in out if i["done"]]
    elif state == "missing":
        out = [i for i in out if not i["done"]]
    elif state == "issues":
        out = [i for i in out if i["issues"]]
    return out


PAGE = r"""<!doctype html><html><head><meta charset="utf-8"><title>HD art gallery</title><style>
:root{color-scheme:light dark;--bg:#16181c;--fg:#e8e8e8;--mute:#9aa0a6;--card:#22252b;--line:#33373e;--ok:#3fb950;--bad:#f0883e}
@media (prefers-color-scheme:light){:root{--bg:#f6f7f9;--fg:#1d1f23;--mute:#5f6368;--card:#fff;--line:#dadce0}}
body{margin:0;font:14px system-ui,sans-serif;background:var(--bg);color:var(--fg);display:flex;height:100vh}
#side{width:250px;overflow:auto;border-right:1px solid var(--line);padding:10px;flex:none}
#main{flex:1;overflow:auto;padding:12px}
.g{padding:5px 6px;border-radius:5px;cursor:pointer}.g:hover,.g.sel{background:var(--card)}
.bar{height:4px;background:var(--line);border-radius:2px;margin-top:3px}.bar i{display:block;height:4px;background:var(--ok);border-radius:2px}
.small{color:var(--mute);font-size:12px}
#tools{display:flex;gap:10px;align-items:center;flex-wrap:wrap;margin-bottom:10px}
#grid{display:flex;flex-wrap:wrap;gap:10px}
.c{background:var(--card);border:1px solid var(--line);border-radius:6px;padding:6px;cursor:pointer}
.c.bad{border-color:var(--bad)}.pair{display:flex;gap:6px}
.box{display:flex;align-items:center;justify-content:center;background:repeating-conic-gradient(#8884 0 25%,#0000 0 50%) 0 0/12px 12px}
.box img{max-width:100%;max-height:100%}.px{image-rendering:pixelated}
.none{color:var(--mute);font-size:12px}.iss{color:var(--bad);font-size:12px;max-width:260px}
#modal{position:fixed;inset:0;background:#000c;display:none;align-items:center;justify-content:center;flex-direction:column;gap:8px;color:#eee}
#modal .pair{gap:16px}#modal .box{width:44vw;height:76vh}
button,select,input{font:inherit}
</style></head><body><div id="side"><b>HD art gallery</b><div id="tot" class="small"></div><div id="groups"></div></div>
<div id="main"><div id="tools">
<select id="state"><option value="">all</option><option value="done">upscaled</option><option value="missing">missing</option><option value="issues">issues</option></select>
<label>size <input id="size" type="range" min="64" max="384" value="160"></label>
<button id="refresh">rescan</button><span id="info" class="small">scanning exports (first load can take ~15 s)...</span></div>
<div id="grid"></div><div id="more"></div></div>
<div id="modal"><div class="pair"><div><div>original</div><div class="box"><img id="mo" class="px"></div></div>
<div><div>upscaled</div><div class="box"><img id="mh"></div></div></div><div id="mk"></div><div class="small">click to close</div></div>
<script>
let group="",offset=0,data=null;const $=s=>document.querySelector(s);
const enc=k=>k.split("/").map(encodeURIComponent).join("/");
async function load(refresh){$("#info").textContent="scanning...";data=await (await fetch("/api/groups"+(refresh?"?refresh=1":""))).json();
 $("#tot").textContent=`${data.done} / ${data.total} upscaled, ${data.issues} with issues, ${data.orphans.length} unmatched HD files, expected ${data.scale||"any"}x`;
 const gs=$("#groups");gs.innerHTML="";
 const all={group:"",total:data.total,done:data.done,issues:data.issues};
 for(const g of [all,...data.groups]){const d=document.createElement("div");d.className="g"+(g.group===group?" sel":"");
  d.innerHTML=`<div>${g.group||"everything"}</div><div class="small">${g.done}/${g.total}${g.issues?` · ${g.issues} issues`:""}</div><div class="bar"><i style="width:${100*g.done/Math.max(1,g.total)}%"></i></div>`;
  d.onclick=()=>{group=g.group;load(false)};gs.appendChild(d)}
 if(data.orphans.length){const d=document.createElement("div");d.className="g";d.innerHTML=`<div>unmatched HD files</div><div class="small">${data.orphans.length}: wrong name or path</div>`;d.onclick=()=>alert(data.orphans.slice(0,200).join("\n"));gs.appendChild(d)}
 offset=0;$("#grid").innerHTML="";page()}
async function page(){const r=await (await fetch(`/api/items?group=${encodeURIComponent(group)}&state=${$("#state").value}&offset=${offset}&limit=300`)).json();
 const sz=+$("#size").value;$("#info").textContent=`${r.count} shown`;
 for(const it of r.items){const c=document.createElement("div");c.className="c"+(it.issues.length?" bad":"");
  const hd=it.done?`<img src="/hd/${enc(it.key)}?t=${Date.now()}">`:`<span class="none">not yet</span>`;
  c.innerHTML=`<div class="pair"><div class="box" style="width:${sz}px;height:${sz}px"><img class="px" style="width:100%;height:100%;object-fit:contain" src="/orig/${enc(it.key)}"></div><div class="box" style="width:${sz}px;height:${sz}px">${hd}</div></div>
  <div class="small">${it.key.split("/").pop()} · ${it.orig?it.orig.join("x"):"?"}${it.hd?" → "+it.hd.join("x")+" "+it.hd_type:""}</div>${it.issues.map(i=>`<div class="iss">${i}</div>`).join("")}`;
  c.onclick=()=>{$("#mo").src="/orig/"+enc(it.key);$("#mh").src=it.done?"/hd/"+enc(it.key):"";$("#mk").textContent=it.key+(it.issues.length?" — "+it.issues.join("; "):"");$("#modal").style.display="flex"};
  $("#grid").appendChild(c)}
 offset+=r.items.length;$("#more").innerHTML=offset<r.count?`<button>load more (${r.count-offset} left)</button>`:"";
 if(offset<r.count)$("#more button").onclick=page}
$("#modal").onclick=()=>$("#modal").style.display="none";
$("#state").onchange=()=>load(false);$("#size").onchange=()=>load(false);$("#refresh").onclick=()=>load(true);
load(false);
</script></body></html>"""


def make_handler(orig, hd, scale):
    state = {"index": None}

    def index(refresh=False):
        if refresh or state["index"] is None:
            state["index"] = build_index(orig, hd, scale)
        return state["index"]

    class Handler(BaseHTTPRequestHandler):
        def log_message(self, *a):
            pass

        def send(self, code, body, ctype):
            self.send_response(code)
            self.send_header("Content-Type", ctype)
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(body)

        def do_GET(self):
            url = urllib.parse.urlparse(self.path)
            q = urllib.parse.parse_qs(url.query)
            path = urllib.parse.unquote(url.path)
            if path == "/":
                return self.send(200, PAGE.encode(), "text/html; charset=utf-8")
            if path == "/api/groups":
                ix = index("refresh" in q)
                body = {k: ix[k] for k in ("groups", "orphans", "total", "done", "issues", "scale")}
                return self.send(200, json.dumps(body).encode(), "application/json")
            if path == "/api/items":
                ix = index()
                items = filter_items(ix["items"], q.get("group", [""])[0], q.get("state", [""])[0])
                off, lim = int(q.get("offset", ["0"])[0]), min(int(q.get("limit", ["300"])[0]), 2000)
                body = {"count": len(items), "items": items[off:off + lim]}
                return self.send(200, json.dumps(body).encode(), "application/json")
            for prefix, root in (("/orig/", orig), ("/hd/", hd)):
                if path.startswith(prefix):
                    p = safe_path(root, path[len(prefix):])
                    if p and p.lower().endswith(".png") and os.path.isfile(p):
                        with open(p, "rb") as f:
                            return self.send(200, f.read(), "image/png")
                    return self.send(404, b"not found", "text/plain")
            self.send(404, b"not found", "text/plain")

    return Handler


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=["serve", "summary"])
    ap.add_argument("--orig", default="assets", help="export root holding tex/ and ss/ (default assets)")
    ap.add_argument("--hd", default=os.path.join("assets", "hd", "pack"), help="upscaled art root (default assets/hd/pack)")
    ap.add_argument("--scale", type=int, default=4, help="expected scale factor, 0 = any integer (default 4)")
    ap.add_argument("--port", type=int, default=8765)
    a = ap.parse_args(argv)
    if a.cmd == "summary":
        ix = build_index(a.orig, a.hd, a.scale)
        print(f"{ix['done']}/{ix['total']} upscaled, {ix['issues']} with issues, {len(ix['orphans'])} unmatched HD files")
        for g in ix["groups"]:
            if g["done"] or g["issues"]:
                print(f"  {g['group']}: {g['done']}/{g['total']}" + (f", {g['issues']} issues" if g["issues"] else ""))
        for o in ix["orphans"][:20]:
            print("  unmatched:", o)
        return 0
    srv = ThreadingHTTPServer(("127.0.0.1", a.port), make_handler(a.orig, a.hd, a.scale))
    print(f"HD art gallery on http://127.0.0.1:{a.port}/ (originals {a.orig}, upscales {a.hd}); Ctrl+C stops")
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        pass
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
