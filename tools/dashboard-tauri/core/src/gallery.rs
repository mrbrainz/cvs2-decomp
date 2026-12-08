//! HD art gallery (P126/P127): originals in scope for upscaling next to their upscaled versions.
//! Page docs/hd-gallery.html at /gallery/; how to populate it: docs/hd-art-gallery.md.
//!
//! In scope (exports from tools/tex.py and tools/ss.py, all gitignored and disc-derived):
//!   assets/tex/*.png             TIM2 textures     key tex/<name>.png
//!   assets/ss/<set>/chars/*.png  sprite-set chars  key ss/<set>/chars/<name>.png
//! The upscale of a key is assets/hd/pack/<key>. Files are only ever read below those two roots.
//! With the P113 catalogue (assets/hd/catalogue.json, tools/hd_catalogue.py) the item list, sizes,
//! groups, usage class and source format come from it instead of the export folders; exports it
//! does not list are reported as uncatalogued, catalogue keys without an export as unexported.
use serde_json::{json, Value};
use std::collections::{BTreeMap, HashSet};
use std::path::{Path, PathBuf};
use std::sync::Mutex;

pub const ORIG_DIR: &str = "assets";
pub const HD_DIR: &str = "assets/hd/pack";
pub const SCALE: u32 = 4;
/// Relative to ORIG_DIR.
pub const CATALOGUE: &str = "hd/catalogue.json";

const PNG_SIG: &[u8] = b"\x89PNG\r\n\x1a\n";

#[derive(Clone, Copy, Debug, PartialEq)]
pub struct PngInfo {
    pub w: u32,
    pub h: u32,
    pub depth: u8,
    pub ctype: u8,
}

pub fn color_name(t: u8) -> &'static str {
    match t {
        0 => "grey",
        2 => "RGB",
        3 => "indexed",
        4 => "grey+alpha",
        6 => "RGBA",
        _ => "unknown",
    }
}

/// Width, height, bit depth and colour type from the IHDR, or None if `path` is not a PNG.
pub fn png_info(path: &Path) -> Option<PngInfo> {
    use std::io::Read;
    let mut head = [0u8; 26];
    std::fs::File::open(path).ok()?.read_exact(&mut head).ok()?;
    if &head[..8] != PNG_SIG || &head[12..16] != b"IHDR" {
        return None;
    }
    let be = |i: usize| u32::from_be_bytes([head[i], head[i + 1], head[i + 2], head[i + 3]]);
    Some(PngInfo { w: be(16), h: be(20), depth: head[24], ctype: head[25] })
}

/// ss.py names chars NNNN_WxH.png, so their size is known without opening 177k files.
fn size_from_name(name: &str) -> Option<(u32, u32)> {
    let stem = name.strip_suffix(".png")?;
    let (w, h) = stem.rsplit_once('_')?.1.split_once('x')?;
    Some((w.parse().ok()?, h.parse().ok()?))
}

/// Problems with an upscale `h` of original `o` (empty = passes).
pub fn check(kind: &str, o: Option<(u32, u32)>, h: Option<PngInfo>, scale: u32) -> Vec<String> {
    check_source(kind, "", o, h, scale)
}

/// `check` plus the catalogue's source alpha ("opaque", "binary", "partial"; "" = unknown): an upscale
/// of a transparent original must keep an alpha channel (RGBA, grey+alpha, or indexed with tRNS).
pub fn check_source(kind: &str, alpha: &str, o: Option<(u32, u32)>, h: Option<PngInfo>, scale: u32) -> Vec<String> {
    let mut issues = check_size_format(kind, o, h, scale);
    if let Some(h) = h {
        if (alpha == "binary" || alpha == "partial") && matches!(h.ctype, 0 | 2) {
            issues.push(format!("{} has no alpha, the original has {alpha} transparency", color_name(h.ctype)));
        }
    }
    issues
}

fn check_size_format(kind: &str, o: Option<(u32, u32)>, h: Option<PngInfo>, scale: u32) -> Vec<String> {
    let Some(h) = h else { return vec!["not a readable PNG".into()] };
    let Some((ow, oh)) = o else { return vec!["original unreadable".into()] };
    let mut issues = vec![];
    if ow == 0 || oh == 0 || h.w % ow != 0 || h.h % oh != 0 || h.w / ow != h.h / oh {
        issues.push(format!("size {}x{} is not an integer multiple of {ow}x{oh}", h.w, h.h));
    } else if scale != 0 && h.w / ow != scale {
        issues.push(format!("scale {}x, expected {scale}x", h.w / ow));
    }
    if kind == "sprite char" {
        if h.ctype != 3 {
            issues.push(format!("{}, sprite chars must be indexed (P115)", color_name(h.ctype)));
        } else if h.depth > 4 {
            issues.push(format!("{}-bit indexed, sprite chars use 16 colours (4-bit)", h.depth));
        }
    }
    issues
}

fn sorted_names(dir: &Path) -> Vec<String> {
    let mut v: Vec<String> = std::fs::read_dir(dir)
        .map(|rd| rd.filter_map(|e| e.ok()).filter_map(|e| e.file_name().into_string().ok()).collect())
        .unwrap_or_default();
    v.sort();
    v
}

/// (key, group, kind) for every in-scope original under `orig`.
pub fn originals(orig: &Path) -> Vec<(String, String, &'static str)> {
    let mut out = vec![];
    for name in sorted_names(&orig.join("tex")) {
        if name.to_ascii_lowercase().ends_with(".png") {
            let parts: Vec<&str> = name[..name.len() - 4].split('_').collect();
            let group = if parts.len() >= 2 { format!("tex/{}_{}", parts[0], parts[1]) } else { "tex/other".into() };
            out.push((format!("tex/{name}"), group, "texture"));
        }
    }
    for set in sorted_names(&orig.join("ss")) {
        for name in sorted_names(&orig.join("ss").join(&set).join("chars")) {
            if name.to_ascii_lowercase().ends_with(".png") {
                out.push((format!("ss/{set}/chars/{name}"), format!("ss/{set}"), "sprite char"));
            }
        }
    }
    out
}

fn walk_pngs(root: &Path, dir: &Path, out: &mut Vec<String>) {
    let Ok(rd) = std::fs::read_dir(dir) else { return };
    for e in rd.filter_map(|e| e.ok()) {
        let p = e.path();
        if e.file_type().map(|t| t.is_dir()).unwrap_or(false) {
            walk_pngs(root, &p, out);
        } else if p.extension().map_or(false, |x| x.eq_ignore_ascii_case("png")) {
            if let Ok(rel) = p.strip_prefix(root) {
                out.push(rel.to_string_lossy().replace('\\', "/"));
            }
        }
    }
}

/// One original in scope: from the export folders, or from the catalogue with class and format.
#[derive(Clone, Debug, Default)]
pub struct Orig {
    pub key: String,
    pub group: String,
    pub label: String,
    pub kind: &'static str,
    pub class: String,
    pub format: String,
    pub alpha: String,
    pub size: Option<(u32, u32)>,
}

/// Originals listed by a P113 catalogue (tools/hd_catalogue.py), in catalogue order. Groups: one per
/// AFS02 entry (tex/afs02_EEE, labelled with class and portrait character) and one per sprite set.
pub fn catalogue_originals(cat: &Value) -> Vec<Orig> {
    let s = |v: &Value| v.as_str().unwrap_or("").to_string();
    let size = |v: &Value| Some((v["w"].as_u64()? as u32, v["h"].as_u64()? as u32));
    let mut out = vec![];
    for t in cat["textures"].as_array().map(Vec::as_slice).unwrap_or(&[]) {
        let key = s(&t["key"]);
        let group = match t["entry"].as_u64() {
            Some(e) => format!("tex/afs02_{e:03}"),
            None => format!("tex/{}", key.trim_start_matches("tex/").rsplit_once('_').map_or(key.as_str(), |p| p.0)),
        };
        let who = if t["code"].is_string() { format!(" {} {}", s(&t["code"]), s(&t["facing"])) } else { String::new() };
        out.push(Orig { label: format!("{} · {}{who}", s(&t["class"]), group.trim_start_matches("tex/")), key: key + ".png", group,
            kind: "texture", class: s(&t["class"]), format: s(&t["format"]), alpha: s(&t["alpha"]), size: size(t) });
    }
    for set in cat["sprite_sets"].as_array().map(Vec::as_slice).unwrap_or(&[]) {
        let group = format!("ss/{}", set["set"]);
        let label = format!("{} · {group} {}", s(&set["class"]), s(&set["name"]));
        for c in set["chars"].as_array().map(Vec::as_slice).unwrap_or(&[]) {
            out.push(Orig { key: s(&c["key"]) + ".png", group: group.clone(), label: label.clone(), kind: "sprite char",
                class: s(&set["class"]), format: s(&set["format"]), alpha: "binary".into(), size: size(c) });
        }
    }
    out
}

/// The catalogue under `orig` when it exists and parses.
pub fn read_catalogue(orig: &Path) -> Option<Value> {
    serde_json::from_slice(&std::fs::read(orig.join(CATALOGUE)).ok()?).ok()
}

/// The whole index: items, per-group progress and HD files that match no original.
pub fn build_index(orig: &Path, hd: &Path, scale: u32) -> Value {
    let exported: Vec<(String, String, &'static str)> = originals(orig);
    let catalogue = read_catalogue(orig);
    let (list, unexported, uncatalogued) = match &catalogue {
        Some(cat) => {
            let list = catalogue_originals(cat);
            let keys: HashSet<&str> = list.iter().map(|o| o.key.as_str()).collect();
            let have: HashSet<&str> = exported.iter().map(|e| e.0.as_str()).collect();
            let unexported = list.iter().filter(|o| !have.contains(o.key.as_str())).count();
            let extra: Vec<String> = exported.iter().filter(|e| !keys.contains(e.0.as_str())).map(|e| e.0.clone()).collect();
            (list, unexported, extra)
        }
        None => {
            let list = exported
                .iter()
                .map(|(key, group, kind)| Orig { key: key.clone(), group: group.clone(), label: group.clone(), kind: *kind, ..Default::default() })
                .collect();
            (list, 0, vec![])
        }
    };
    let mut items = vec![];
    let mut seen = HashSet::new();
    let mut groups: BTreeMap<String, (String, String, String, u64, u64, u64)> = BTreeMap::new();
    let mut classes: BTreeMap<String, u64> = BTreeMap::new();
    let (mut done, mut bad) = (0u64, 0u64);
    for o in list {
        let size = o
            .size
            .or_else(|| if o.kind == "sprite char" { size_from_name(&o.key) } else { None })
            .or_else(|| png_info(&orig.join(&o.key)).map(|i| (i.w, i.h)));
        let hd_path = hd.join(&o.key);
        let has = hd_path.is_file();
        let h = if has { png_info(&hd_path) } else { None };
        let issues = if has { check_source(o.kind, &o.alpha, size, h, scale) } else { vec![] };
        let g = groups.entry(o.group.clone()).or_insert((o.kind.to_string(), o.label.clone(), o.class.clone(), 0, 0, 0));
        g.3 += 1;
        g.4 += has as u64;
        g.5 += !issues.is_empty() as u64;
        if !o.class.is_empty() {
            *classes.entry(o.class.clone()).or_default() += 1;
        }
        done += has as u64;
        bad += !issues.is_empty() as u64;
        items.push(json!({"key": o.key, "group": o.group, "kind": o.kind, "class": o.class, "format": o.format, "alpha": o.alpha,
            "orig": size.map(|(w, h)| json!([w, h])), "hd": h.map(|i| json!([i.w, i.h])),
            "hd_type": h.map(|i| color_name(i.ctype)), "done": has, "issues": issues}));
        seen.insert(o.key);
    }
    let mut all_hd = vec![];
    walk_pngs(hd, hd, &mut all_hd);
    let mut orphans: Vec<String> = all_hd.into_iter().filter(|k| !seen.contains(k)).collect();
    orphans.sort();
    let groups: Vec<Value> = groups
        .into_iter()
        .map(|(g, (kind, label, class, total, done, issues))| {
            json!({"group": g, "label": label, "class": class, "kind": kind, "total": total, "done": done, "issues": issues})
        })
        .collect();
    json!({"items": items, "groups": groups, "orphans": orphans, "total": items.len(), "done": done, "issues": bad, "scale": scale,
           "orig_dir": ORIG_DIR, "hd_dir": HD_DIR, "catalogue": catalogue.is_some(), "classes": classes,
           "unexported": unexported, "uncatalogued": uncatalogued})
}

/// Items filtered by group ("" = all) and state ("", done, missing, issues).
pub fn filter<'a>(items: &'a [Value], group: &str, state: &str) -> Vec<&'a Value> {
    filter_class(items, group, "", state)
}

/// `filter` plus the catalogue usage class ("" = all).
pub fn filter_class<'a>(items: &'a [Value], group: &str, class: &str, state: &str) -> Vec<&'a Value> {
    items
        .iter()
        .filter(|i| group.is_empty() || i["group"] == group)
        .filter(|i| class.is_empty() || i["class"] == class)
        .filter(|i| match state {
            "done" => i["done"] == true,
            "missing" => i["done"] == false,
            "issues" => i["issues"].as_array().map_or(false, |a| !a.is_empty()),
            _ => true,
        })
        .collect()
}

/// `root/key` for a PNG key that stays inside `root` (no absolute paths, `..`, or symlink escapes).
pub fn safe_path(root: &Path, key: &str) -> Option<PathBuf> {
    if key.is_empty() || key.starts_with('/') || key.contains('\\') || key.split('/').any(|c| c.is_empty() || c == "." || c == "..") {
        return None;
    }
    if !key.to_ascii_lowercase().ends_with(".png") {
        return None;
    }
    let base = root.canonicalize().ok()?;
    let p = root.join(key).canonicalize().ok()?;
    (p.starts_with(&base) && p.is_file()).then_some(p)
}

static CACHE: Mutex<Option<(PathBuf, Value)>> = Mutex::new(None);

/// Runs `f` on the cached index for this checkout (built on first use; `refresh` rescans).
fn with_index<R>(root: &Path, refresh: bool, f: impl FnOnce(&Value) -> R) -> R {
    let mut c = CACHE.lock().unwrap_or_else(|e| e.into_inner());
    if refresh || c.as_ref().map_or(true, |(r, _)| r != root) {
        *c = Some((root.to_path_buf(), build_index(&root.join(ORIG_DIR), &root.join(HD_DIR), SCALE)));
    }
    f(&c.as_ref().unwrap().1)
}

/// Everything but the items: totals, per-group progress, orphans.
pub fn groups(root: &Path, refresh: bool) -> Value {
    with_index(root, refresh, |ix| {
        let m = ix.as_object().unwrap().iter().filter(|(k, _)| *k != "items").map(|(k, v)| (k.clone(), v.clone()));
        Value::Object(m.collect())
    })
}

pub fn items(root: &Path, group: &str, state: &str, offset: usize, limit: usize) -> Value {
    items_class(root, group, "", state, offset, limit)
}

pub fn items_class(root: &Path, group: &str, class: &str, state: &str, offset: usize, limit: usize) -> Value {
    with_index(root, false, |ix| {
        let all = ix["items"].as_array().map(Vec::as_slice).unwrap_or(&[]);
        let hits = filter_class(all, group, class, state);
        let page: Vec<Value> = hits.iter().skip(offset).take(limit.min(2000)).map(|v| (*v).clone()).collect();
        json!({"count": hits.len(), "items": page})
    })
}

// ------------------------------------------------------------------ pipeline candidates (P134)
// The coordinator (tools/hd_coord.py, docs/hd-pipeline.md) owns coord.db; the gallery only reads its loopback
// GET /api/candidates and forwards decisions to its loopback POST /api/review. Candidate files are read from
// assets/hd/candidates/<key>/<id>/{raw,post}.png. Catalogue keys there have no ".png"; gallery keys do.

/// Candidate files, relative to the checkout.
pub const CAND_DIR: &str = "assets/hd/candidates";
/// `hd_coord.py serve` default; override with CVS2_HD_COORD=host:port (loopback only) or `off`.
pub const COORD_DEFAULT: &str = "127.0.0.1:8765";

/// The coordinator address: CVS2_HD_COORD or the default; refused unless it is a loopback address.
pub fn coord_addr() -> Result<std::net::SocketAddr, String> {
    let v = std::env::var("CVS2_HD_COORD").unwrap_or_else(|_| COORD_DEFAULT.into());
    parse_coord(&v)
}

pub fn parse_coord(v: &str) -> Result<std::net::SocketAddr, String> {
    let v = v.trim().trim_start_matches("http://").trim_end_matches('/');
    if v.is_empty() || v == "off" {
        return Err("coordinator disabled (CVS2_HD_COORD=off)".into());
    }
    let v = if v.starts_with("localhost:") { v.replacen("localhost", "127.0.0.1", 1) } else { v.to_string() };
    let a: std::net::SocketAddr = v.parse().map_err(|_| format!("CVS2_HD_COORD {v:?} is not host:port"))?;
    if !a.ip().is_loopback() {
        return Err(format!("CVS2_HD_COORD {a} is not loopback (review is loopback-only)"));
    }
    Ok(a)
}

/// One HTTP/1.0 exchange with the coordinator: (status, JSON body or null).
pub fn coord_call(addr: std::net::SocketAddr, method: &str, path: &str, body: Option<&[u8]>) -> Result<(u16, Value), String> {
    use std::io::{Read, Write};
    use std::time::Duration;
    let err = |e: std::io::Error| format!("coordinator {addr}: {e}");
    let mut s = std::net::TcpStream::connect_timeout(&addr, Duration::from_millis(800)).map_err(err)?;
    s.set_read_timeout(Some(Duration::from_secs(20))).map_err(err)?;
    s.set_write_timeout(Some(Duration::from_secs(5))).map_err(err)?;
    let b = body.unwrap_or(b"");
    let mut req = format!("{method} {path} HTTP/1.0\r\nHost: {addr}\r\nConnection: close\r\n").into_bytes();
    if body.is_some() {
        req.extend(format!("Content-Type: application/json\r\nContent-Length: {}\r\n", b.len()).bytes());
    }
    req.extend(b"\r\n");
    req.extend(b);
    s.write_all(&req).map_err(err)?;
    let mut buf = vec![];
    s.take(64 << 20).read_to_end(&mut buf).map_err(err)?;
    let split = buf.windows(4).position(|w| w == b"\r\n\r\n").ok_or_else(|| format!("coordinator {addr}: bad reply"))?;
    let head = String::from_utf8_lossy(&buf[..split]);
    let status = head.split_whitespace().nth(1).and_then(|c| c.parse().ok()).ok_or_else(|| format!("coordinator {addr}: bad status line"))?;
    let rest = &buf[split + 4..];
    Ok((status, if rest.is_empty() { Value::Null } else { serde_json::from_slice(rest).unwrap_or(Value::Null) }))
}

/// A coordinator answer passed on to the page. The gallery calls only loopback routes, which never ask for a worker
/// token: 401 (the worker-token fallback) or 404 means the running hd_coord.py predates the route, so say to restart it.
pub fn coord_reply(st: u16, r: Value) -> (u16, Value) {
    if st == 401 || st == 404 {
        return (502, json!({"error": "the coordinator runs older code without this action: restart it (gallery Processes row: stop, then start)",
                            "restart": true}));
    }
    (st, if r.is_null() { json!({"error": format!("coordinator answered {st}")}) } else { r })
}

fn enc_query(s: &str) -> String {
    s.bytes()
        .map(|b| if b.is_ascii_alphanumeric() || b"-_.~".contains(&b) { (b as char).to_string() } else { format!("%{b:02X}") })
        .collect()
}

/// Candidates by gallery key (with ".png") for keys under `prefix` (a gallery group or ""), plus the
/// coordinator's rejection reasons and recipe names. Each candidate gets `post`/`raw` file keys under CAND_DIR.
pub fn fetch_candidates(addr: std::net::SocketAddr, prefix: &str, key: &str) -> Result<(Value, Value, BTreeMap<String, Vec<Value>>), String> {
    let mut q = vec![];
    if !key.is_empty() {
        q.push(format!("key={}", enc_query(key.strip_suffix(".png").unwrap_or(key))));
    } else if !prefix.is_empty() {
        q.push(format!("prefix={}", enc_query(prefix)));
    }
    let (st, v) = coord_call(addr, "GET", &format!("/api/candidates?{}", q.join("&")), None)?;
    if st != 200 {
        return Err(format!("coordinator {addr}: GET /api/candidates answered {st}"));
    }
    let mut by: BTreeMap<String, Vec<Value>> = BTreeMap::new();
    for c in v["candidates"].as_array().map(Vec::as_slice).unwrap_or(&[]) {
        let (Some(k), Some(d)) = (c["key"].as_str(), c["dir"].as_str()) else { continue };
        let mut c = c.clone();
        c["post"] = json!(format!("{d}/post.png"));
        c["raw"] = json!(format!("{d}/raw.png"));
        by.entry(format!("{k}.png")).or_default().push(c);
    }
    Ok((v["reasons"].clone(), v["recipes"].clone(), by))
}

/// P138: how far candidate `c` misses its policy's thresholds: None = not an outlier; -1 = fails without a number
/// (a check that did not run), so it sorts after every measured miss. Sprite chars are outside the HD scope.
pub fn outlier_miss(c: &Value) -> Option<f64> {
    (c["state"] == "in_review" && c["class"] != "char_sprite" && c["outlier"].is_object()).then(|| c["outlier"]["miss"].as_f64().unwrap_or(-1.0))
}

fn worst_miss(cs: Option<&Vec<Value>>) -> Option<f64> {
    cs?.iter().filter_map(outlier_miss).max_by(f64::total_cmp)
}

/// `items_class` with each item's pipeline candidates attached, plus states "review" (a candidate waits for
/// review), "candidates" (any candidate), "calibration" (a P137 calibration-sample candidate waits for review) and
/// "audit" (an automatic approval waits for its audit), "rejected" (a rejected candidate and none approved),
/// "outliers" (P138: a candidate in review misses its policy's thresholds; worst first), and an exact `key`. `coord` reports reachability and reasons.
pub fn items_review(root: &Path, addr: Result<std::net::SocketAddr, String>, group: &str, class: &str, state: &str, key: &str,
                    offset: usize, limit: usize) -> Value {
    let fetched = addr.clone().and_then(|a| fetch_candidates(a, group, key));
    let (reasons, recipes, by, coord) = match fetched {
        Ok((r, rc, by)) => {
            let n: usize = by.values().map(Vec::len).sum();
            (r, rc, by, json!({"ok": true, "addr": addr.unwrap().to_string(), "candidates": n}))
        }
        Err(e) => (Value::Null, Value::Null, BTreeMap::new(), json!({"ok": false, "error": e})),
    };
    let base_state = if matches!(state, "review" | "candidates" | "calibration" | "audit" | "rejected" | "outliers") { "" } else { state };
    with_index(root, false, |ix| {
        let all = ix["items"].as_array().map(Vec::as_slice).unwrap_or(&[]);
        let mut hits: Vec<&Value> = filter_class(all, group, class, base_state)
            .into_iter()
            .filter(|i| key.is_empty() || i["key"] == key)
            .filter(|i| {
                let cs = i["key"].as_str().and_then(|k| by.get(k));
                match state {
                    "review" => cs.map_or(false, |v| v.iter().any(|c| c["state"] == "in_review")),
                    "outliers" => worst_miss(cs).is_some(),
                    "candidates" => cs.is_some(),
                    "calibration" => cs.map_or(false, |v| v.iter().any(|c| c["calib"] == true && c["state"] == "in_review")),
                    "audit" => cs.map_or(false, |v| v.iter().any(|c| c["audit"] == "pending")),
                    // rejected and not approved since (a newer candidate may be waiting for review)
                    "rejected" => cs.map_or(false, |v| v.iter().any(|c| c["state"] == "rejected")
                        && !v.iter().any(|c| c["state"] == "approved")),
                    _ => true,
                }
            })
            .collect();
        if state == "outliers" {
            // worst first; the sort is stable, so equal misses keep the index order and pages do not shuffle
            let miss = |i: &Value| i["key"].as_str().and_then(|k| worst_miss(by.get(k))).unwrap_or(-2.0);
            hits.sort_by(|a, b| miss(b).total_cmp(&miss(a)));
        }
        let page: Vec<Value> = hits
            .iter()
            .skip(offset)
            .take(limit.min(2000))
            .map(|v| {
                let mut v = (*v).clone();
                v["candidates"] = json!(v["key"].as_str().and_then(|k| by.get(k)).cloned().unwrap_or_default());
                v
            })
            .collect();
        let waiting = by.values().flatten().filter(|c| c["state"] == "in_review").count();
        let mut coord = coord.clone();
        coord["in_review"] = json!(waiting);
        // a coordinator started before P138 sends no `outlier` field: its outlier queue would look empty
        coord["outliers_supported"] = json!(by.values().flatten().all(|c| c.get("outlier").is_some()));
        coord["reasons"] = reasons.clone();
        coord["recipes"] = recipes.clone();
        json!({"count": hits.len(), "items": page, "coord": coord})
    })
}

/// Re-check the pack files of `keys` (gallery keys) in the cached index and recount totals and groups.
pub fn refresh_keys(root: &Path, keys: &[String]) {
    let mut c = CACHE.lock().unwrap_or_else(|e| e.into_inner());
    let Some((r, ix)) = c.as_mut() else { return };
    if r != root {
        return;
    }
    let want: HashSet<&str> = keys.iter().map(String::as_str).collect();
    let hd = root.join(HD_DIR);
    let mut per: BTreeMap<String, (u64, u64)> = BTreeMap::new();
    let (mut done, mut bad) = (0u64, 0u64);
    for it in ix["items"].as_array_mut().into_iter().flatten() {
        let key = it["key"].as_str().unwrap_or("").to_string();
        if want.contains(key.as_str()) {
            let p = hd.join(&key);
            let has = p.is_file();
            let h = if has { png_info(&p) } else { None };
            let size = it["orig"].as_array().and_then(|a| Some((a.first()?.as_u64()? as u32, a.get(1)?.as_u64()? as u32)));
            let kind = if it["kind"] == "sprite char" { "sprite char" } else { "texture" };
            let issues = if has { check_source(kind, it["alpha"].as_str().unwrap_or(""), size, h, SCALE) } else { vec![] };
            it["done"] = json!(has);
            it["hd"] = json!(h.map(|i| json!([i.w, i.h])));
            it["hd_type"] = json!(h.map(|i| color_name(i.ctype)));
            it["issues"] = json!(issues);
        }
        let (d, b) = (it["done"] == true, it["issues"].as_array().map_or(false, |a| !a.is_empty()));
        let g = per.entry(it["group"].as_str().unwrap_or("").to_string()).or_default();
        g.0 += d as u64;
        g.1 += b as u64;
        done += d as u64;
        bad += b as u64;
    }
    for g in ix["groups"].as_array_mut().into_iter().flatten() {
        if let Some((d, b)) = g["group"].as_str().and_then(|k| per.get(k)) {
            g["done"] = json!(d);
            g["issues"] = json!(b);
        }
    }
    ix["done"] = json!(done);
    ix["issues"] = json!(bad);
}

/// POST /api/gallery/review: validate {candidate, decision, reason?, note?, seconds?}, forward it to the
/// coordinator's /api/review and pass its answer through; approved pack files are re-checked in the index.
pub fn review(root: &Path, addr: Result<std::net::SocketAddr, String>, body: &[u8]) -> (u16, Value) {
    let bad = |m: &str| (400, json!({"error": m}));
    let Ok(v) = serde_json::from_slice::<Value>(body) else { return bad("body is not JSON") };
    let Some(cid) = v["candidate"].as_u64() else { return bad("candidate must be a candidate id") };
    let decision = v["decision"].as_str().unwrap_or("");
    if decision != "approve" && decision != "reject" {
        return bad("decision is approve or reject");
    }
    let mut out = json!({"candidate": cid, "decision": decision});
    if decision == "reject" {
        match v["reason"].as_str() {
            Some(r) if !r.is_empty() && r.len() <= 64 => out["reason"] = json!(r),
            _ => return bad("reject needs a reason"),
        }
    }
    match &v["note"] {
        Value::Null => {}
        Value::String(n) if n.chars().count() <= 2000 => {
            if !n.trim().is_empty() {
                out["note"] = json!(n.trim())
            }
        }
        _ => return bad("note must be text of at most 2,000 characters"),
    }
    match &v["seconds"] {
        Value::Null => {}
        Value::Number(n) if n.as_f64().map_or(false, |s| (0.0..86400.0).contains(&s)) => out["seconds"] = json!(n),
        _ => return bad("seconds must be 0 to 86400"),
    }
    let addr = match addr {
        Ok(a) => a,
        Err(e) => return (503, json!({"error": e})),
    };
    match coord_call(addr, "POST", "/api/review", Some(out.to_string().as_bytes())) {
        Ok((200, r)) => {
            let keys: Vec<String> = r["pack"].as_array().into_iter().flatten().filter_map(|k| k.as_str()).map(|k| format!("{k}.png")).collect();
            if !keys.is_empty() {
                refresh_keys(root, &keys);
            }
            (200, r)
        }
        Ok((st, r)) => coord_reply(st, r),
        Err(e) => (502, json!({"error": e})),
    }
}

/// POST /api/gallery/regenerate (P139): validate {key | group, reason, note?, recipe?, dry_run?} and forward it to
/// the coordinator's loopback /api/regenerate as {keys: [key] | prefix: group, ...}. The coordinator queues the
/// key(s) again and keeps the pack file until a replacement is approved; the gallery writes nothing.
pub fn regenerate(addr: Result<std::net::SocketAddr, String>, body: &[u8]) -> (u16, Value) {
    let bad = |m: &str| (400, json!({"error": m}));
    let Ok(v) = serde_json::from_slice::<Value>(body) else { return bad("body is not JSON") };
    let text = |f: &str, max: usize| match &v[f] {
        Value::Null => Ok(None),
        Value::String(t) if t.chars().count() <= max => Ok(Some(t.trim().to_string()).filter(|t| !t.is_empty())),
        _ => Err(format!("{f} must be text of at most {max} characters")),
    };
    let (key, group) = match (text("key", 512), text("group", 512)) {
        (Ok(k), Ok(g)) => (k, g),
        (Err(e), _) | (_, Err(e)) => return bad(&e),
    };
    let mut out = match (key, group) {
        (Some(k), None) => json!({"keys": [k.strip_suffix(".png").unwrap_or(&k)]}),
        (None, Some(g)) => json!({"prefix": g}),
        _ => return bad("give exactly one of key or group"),
    };
    match text("reason", 64) {
        Ok(Some(r)) => out["reason"] = json!(r),
        Ok(None) => return bad("regenerate needs a reason"),
        Err(e) => return bad(&e),
    }
    for (f, max) in [("note", 2000), ("recipe", 64)] {
        match text(f, max) {
            Ok(Some(t)) => out[f] = json!(t),
            Ok(None) => {}
            Err(e) => return bad(&e),
        }
    }
    match &v["dry_run"] {
        Value::Null => {}
        Value::Bool(b) => out["dry_run"] = json!(b),
        _ => return bad("dry_run must be true or false"),
    }
    let addr = match addr {
        Ok(a) => a,
        Err(e) => return (503, json!({"error": e})),
    };
    match coord_call(addr, "POST", "/api/regenerate", Some(out.to_string().as_bytes())) {
        Ok((st, r)) => coord_reply(st, r),
        Err(e) => (502, json!({"error": e})),
    }
}

// ------------------------------------------------------------------ automatic approval controls (P137)
// The gallery's panel reads GET /api/automation and sends calibrate, policy and autoapprove to the coordinator's
// loopback routes; calibrate and autoapprove run there as a background activity the panel polls.

/// GET /api/gallery/automation: the coordinator's panel state, or 503 with the reason when it is off.
pub fn automation(addr: Result<std::net::SocketAddr, String>) -> (u16, Value) {
    let addr = match addr {
        Ok(a) => a,
        Err(e) => return (503, json!({"error": e})),
    };
    match coord_call(addr, "GET", "/api/automation", None) {
        Ok((200, v)) => (200, v),
        Ok((404, _)) => (502, json!({"error": "the coordinator runs code from before P137: restart it", "restart": true})),
        Ok((st, v)) => (502, json!({"error": format!("coordinator answered {st}"), "detail": v})),
        Err(e) => (503, json!({"error": e})),
    }
}

/// POST /api/gallery/{calibrate,policy,autoapprove}: only the fields each action takes, checked, then forwarded.
pub fn automation_post(addr: Result<std::net::SocketAddr, String>, action: &str, body: &[u8]) -> (u16, Value) {
    let bad = |m: &str| (400, json!({"error": m}));
    let Ok(Value::Object(v)) = serde_json::from_slice::<Value>(body) else { return bad("body must be a JSON object") };
    let fields: &[(&str, &str)] = match action {
        "calibrate" => &[("per", "int"), ("cls", "text"), ("recipe", "text"), ("all", "bool")],
        "policy" => &[("id", "text"), ("action", "text"), ("force", "bool")],
        "autoapprove" => &[("dry_run", "bool")],
        _ => return bad("unknown action"),
    };
    let mut out = serde_json::Map::new();
    for (k, val) in &v {
        let Some((_, kind)) = fields.iter().find(|(f, _)| f == k) else { return bad(&format!("unknown field {k}")) };
        let ok = match (*kind, val) {
            ("int", Value::Number(n)) => n.as_u64().map_or(false, |n| (1..=1000).contains(&n)),
            ("text", Value::String(t)) => t.chars().count() <= 64,
            ("bool", Value::Bool(_)) => true,
            (_, Value::Null) => true,
            _ => false,
        };
        if !ok {
            return bad(&format!("{k} has a wrong value"));
        }
        if !val.is_null() {
            out.insert(k.clone(), val.clone());
        }
    }
    if action == "policy" && !(out.get("id").map_or(false, |i| i.as_str().map_or(false, |s| !s.is_empty()))
        && matches!(out.get("action").and_then(Value::as_str), Some("accept" | "off")))
    {
        return bad("policy needs id and action accept or off");
    }
    let addr = match addr {
        Ok(a) => a,
        Err(e) => return (503, json!({"error": e})),
    };
    match coord_call(addr, "POST", &format!("/api/{action}"), Some(Value::Object(out).to_string().as_bytes())) {
        Ok((st, r)) => coord_reply(st, r),
        Err(e) => (502, json!({"error": e})),
    }
}

/// POST /api/gallery/unapprove {candidate, reason, note?, requeue?}: take an approved candidate back out of the pack
/// (the coordinator's loopback /api/unapprove moves the file aside and queues the next recipe); checked, forwarded.
pub fn unapprove(root: &Path, addr: Result<std::net::SocketAddr, String>, body: &[u8]) -> (u16, Value) {
    let bad = |m: &str| (400, json!({"error": m}));
    let Ok(Value::Object(v)) = serde_json::from_slice::<Value>(body) else { return bad("body must be a JSON object") };
    if let Some(k) = v.keys().find(|k| !matches!(k.as_str(), "candidate" | "reason" | "note" | "requeue")) {
        return bad(&format!("unknown field {k}"));
    }
    let Some(cid) = v.get("candidate").and_then(Value::as_u64) else { return bad("candidate must be a candidate id") };
    let reason = match v.get("reason").and_then(Value::as_str) {
        Some(r) if !r.is_empty() && r.len() <= 64 => r,
        _ => return bad("unapprove needs a reason"),
    };
    let mut out = json!({"candidate": cid, "reason": reason});
    match v.get("note") {
        None | Some(Value::Null) => {}
        Some(Value::String(n)) if n.chars().count() <= 2000 => {
            if !n.trim().is_empty() {
                out["note"] = json!(n.trim())
            }
        }
        _ => return bad("note must be text of at most 2000 characters"),
    }
    match v.get("requeue") {
        None | Some(Value::Null) => {}
        Some(Value::Bool(b)) => out["requeue"] = json!(b),
        _ => return bad("requeue must be true or false"),
    }
    let addr = match addr {
        Ok(a) => a,
        Err(e) => return (503, json!({"error": e})),
    };
    match coord_call(addr, "POST", "/api/unapprove", Some(out.to_string().as_bytes())) {
        Ok((200, r)) => {
            // the cached index re-checks the pack files that went or came back
            let keys: Vec<String> = ["removed", "restored"].iter().flat_map(|f| r[*f].as_array().cloned().unwrap_or_default())
                .filter_map(|k| k.as_str().map(|k| format!("{k}.png"))).collect();
            if !keys.is_empty() {
                refresh_keys(root, &keys);
            }
            (200, r)
        }
        Ok((st, r)) => coord_reply(st, r),
        Err(e) => (502, json!({"error": e})),
    }
}

/// POST /api/gallery/reopen {candidate} and /api/gallery/retry {key, recipe?, note?}: undo a rejection, or queue a
/// key with nothing open again; checked, forwarded to the coordinator's loopback /api/reopen and /api/retry.
pub fn reopen_retry(addr: Result<std::net::SocketAddr, String>, action: &str, body: &[u8]) -> (u16, Value) {
    let bad = |m: &str| (400, json!({"error": m}));
    let Ok(Value::Object(v)) = serde_json::from_slice::<Value>(body) else { return bad("body must be a JSON object") };
    let allowed: &[&str] = if action == "reopen" { &["candidate"] } else { &["key", "recipe", "note"] };
    if let Some(k) = v.keys().find(|k| !allowed.contains(&k.as_str())) {
        return bad(&format!("unknown field {k}"));
    }
    let out = if action == "reopen" {
        let Some(cid) = v.get("candidate").and_then(Value::as_u64) else { return bad("candidate must be a candidate id") };
        json!({"candidate": cid})
    } else {
        let key = match v.get("key").and_then(Value::as_str) {
            Some(k) if !k.is_empty() && k.len() <= 512 => k.strip_suffix(".png").unwrap_or(k),
            _ => return bad("key must be a gallery key"),
        };
        let mut o = json!({"key": key});
        match v.get("recipe") {
            None | Some(Value::Null) => {}
            Some(Value::String(r)) if r.len() <= 64 => {
                if !r.is_empty() {
                    o["recipe"] = json!(r)
                }
            }
            _ => return bad("recipe must be a recipe name"),
        }
        match v.get("note") {
            None | Some(Value::Null) => {}
            Some(Value::String(n)) if n.chars().count() <= 2000 => {
                if !n.trim().is_empty() {
                    o["note"] = json!(n.trim())
                }
            }
            _ => return bad("note must be text of at most 2000 characters"),
        }
        o
    };
    let addr = match addr {
        Ok(a) => a,
        Err(e) => return (503, json!({"error": e})),
    };
    match coord_call(addr, "POST", &format!("/api/{action}"), Some(out.to_string().as_bytes())) {
        Ok((st, r)) => coord_reply(st, r),
        Err(e) => (502, json!({"error": e})),
    }
}
