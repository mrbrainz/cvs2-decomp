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
