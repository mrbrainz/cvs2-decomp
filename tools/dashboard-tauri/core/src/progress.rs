//! tools/match_progress.py: ELF STT_FUNC inventory, config/cvs2.yaml per-TU counts, INCLUDE_ASM scan,
//! function map, git INCLUDE_ASM pace history, session and headline statistics. Read-only.
use crate::telemetry::{aggregate, ACTIVE};
use crate::util::*;
use chrono::{DateTime, Duration, TimeZone, Utc};
use chrono_tz::Europe::London;
use regex::Regex;
use serde_json::{json, Value};
use std::collections::{BTreeMap, BTreeSet};
use std::path::{Path, PathBuf};
use std::process::{Command, Stdio};

pub const ELF: &str = "build/SLUS_202.46.elf";
pub const YAML: &str = "config/cvs2.yaml";
pub const TEXT: (u32, u32) = (0x100000, 0x36B080);

fn rd32(d: &[u8], o: usize) -> Option<u32> {
    d.get(o..o + 4).map(|b| u32::from_le_bytes(b.try_into().unwrap()))
}
fn rd16(d: &[u8], o: usize) -> Option<u16> {
    d.get(o..o + 2).map(|b| u16::from_le_bytes(b.try_into().unwrap()))
}

/// Function symbols (address, name) inside the code segment, sorted by address.
pub fn function_symbols(path: &Path) -> anyhow::Result<Vec<(u32, Option<String>)>> {
    let d = std::fs::read(path)?;
    if d.get(..6) != Some(b"\x7fELF\x01\x01") {
        anyhow::bail!("expected ELF32 little endian");
    }
    let shoff = rd32(&d, 0x20).ok_or_else(|| anyhow::anyhow!("short"))? as usize;
    let size = rd16(&d, 0x2e).unwrap_or(0) as usize;
    let count = rd16(&d, 0x30).unwrap_or(0) as usize;
    let sec = |i: usize| -> Option<[u32; 10]> {
        let mut a = [0u32; 10];
        for (k, slot) in a.iter_mut().enumerate() {
            *slot = rd32(&d, shoff + i * size + k * 4)?;
        }
        Some(a)
    };
    for i in 0..count {
        let sh = sec(i).ok_or_else(|| anyhow::anyhow!("short"))?;
        if sh[1] != 2 {
            continue;
        }
        let strings = sec(sh[6] as usize).ok_or_else(|| anyhow::anyhow!("short"))?;
        let names = d.get(strings[4] as usize..(strings[4] + strings[5]) as usize).ok_or_else(|| anyhow::anyhow!("short"))?;
        let mut out = vec![];
        for j in 0..(sh[5] / 16) as usize {
            let o = sh[4] as usize + j * 16;
            let name = rd32(&d, o).ok_or_else(|| anyhow::anyhow!("short"))? as usize;
            let address = rd32(&d, o + 4).unwrap();
            let info = *d.get(o + 12).ok_or_else(|| anyhow::anyhow!("short"))?;
            if info & 15 == 2 && TEXT.0 <= address && address < TEXT.1 {
                let label = if name != 0 {
                    let s = &names[name.min(names.len())..];
                    String::from_utf8_lossy(&s[..s.iter().position(|&b| b == 0).unwrap_or(s.len())]).into_owned()
                } else {
                    String::new()
                };
                out.push((address, if label.is_empty() { None } else { Some(label) }));
            }
        }
        out.sort_by_key(|f| f.0);
        return Ok(out);
    }
    anyhow::bail!("no symtab")
}

fn mtime_iso(p: &Path) -> Option<String> {
    let m = std::fs::metadata(p).ok()?.modified().ok()?;
    let d = m.duration_since(std::time::UNIX_EPOCH).ok()?;
    // Same arithmetic as Python's datetime.fromtimestamp(st.st_mtime): st_mtime is the double sec + 1e-9 * nsec
    // (about 0.24 us resolution today), then modf and round-half-even to microseconds. Rounding the exact
    // nanoseconds instead can land 1 us away (fixture_checkout_parity flake).
    let t = d.as_secs() as f64 + 1e-9 * d.subsec_nanos() as f64;
    let (mut secs, mut us) = (t.trunc(), (t.fract() * 1e6).round_ties_even());
    if us >= 1e6 {
        us -= 1e6;
        secs += 1.0;
    }
    let dt = Utc.timestamp_opt(secs as i64, us as u32 * 1000).single()?;
    Some(iso(dt))
}

pub struct Sources {
    pub names: Vec<String>,
    pub asm_counts: BTreeMap<String, i64>,
    pub asm_names: BTreeMap<String, BTreeSet<String>>,
}

pub fn scan_sources(root: &Path) -> Sources {
    let mut files: Vec<PathBuf> = std::fs::read_dir(root.join("src"))
        .map(|rd| rd.filter_map(Result::ok).map(|e| e.path()).filter(|p| p.extension().map_or(false, |e| e == "c")).collect())
        .unwrap_or_default();
    files.sort();
    let count = Regex::new(r"(?m)^INCLUDE_ASM\(").unwrap();
    let names = Regex::new(r"(?m)^INCLUDE_ASM\([^\n]*,\s*(\w+)\s*\);").unwrap();
    let mut s = Sources { names: vec![], asm_counts: BTreeMap::new(), asm_names: BTreeMap::new() };
    for p in files {
        let stem = p.file_stem().unwrap().to_string_lossy().into_owned();
        let text = String::from_utf8_lossy(&std::fs::read(&p).unwrap_or_default()).into_owned();
        s.asm_counts.insert(stem.clone(), count.find_iter(&text).count() as i64);
        s.asm_names.insert(stem.clone(), names.captures_iter(&text).map(|c| c[1].to_string()).collect());
        s.names.push(stem);
    }
    s
}

pub fn yaml_counts(root: &Path) -> BTreeMap<String, i64> {
    let re = Regex::new(r", c, (\w+)\]\s+# (\d+) funcs").unwrap();
    std::fs::read_to_string(root.join(YAML))
        .map(|t| re.captures_iter(&t).map(|m| (m[1].to_string(), m[2].parse().unwrap())).collect())
        .unwrap_or_default()
}

fn rounded_percent(num: i64, den: i64) -> Value {
    json_f(round_to(100.0 * num as f64 / den as f64, 2))
}

fn scope(per_tu: &BTreeMap<String, i64>, asm: &BTreeMap<String, i64>) -> Value {
    let functions: i64 = per_tu.values().sum();
    let remaining: i64 = per_tu.keys().map(|t| asm.get(t).copied().unwrap_or(0)).sum();
    json!({"tus": per_tu.len(), "functions": functions, "include_asm": remaining, "matched": functions - remaining,
           "percent": if functions > 0 { rounded_percent(functions - remaining, functions) } else { Value::Null }})
}

pub fn head(root: &Path) -> Option<String> {
    let git = root.join(".git");
    let r = std::fs::read_to_string(git.join("HEAD")).ok()?;
    let r = r.trim();
    if let Some(rf) = r.strip_prefix("ref: ") {
        if let Ok(s) = std::fs::read_to_string(git.join(rf)) {
            return Some(s.trim().chars().take(7).collect());
        }
        let packed = std::fs::read_to_string(git.join("packed-refs")).ok()?;
        return packed.lines().find(|l| l.ends_with(&format!(" {rf}"))).map(|l| l.split_whitespace().next().unwrap().chars().take(7).collect());
    }
    Some(r.chars().take(7).collect())
}

/// Splat TU start addresses from config/cvs2.yaml ("[0xOFF, c, tu]"; file offset + 0xFFF80), in ROM order.
fn tu_ranges(yaml: &str) -> Vec<(i64, String)> {
    let re = Regex::new(r"\[0x([0-9A-Fa-f]+), c, (\w+)\]").unwrap();
    re.captures_iter(yaml).map(|m| (i64::from_str_radix(&m[1], 16).unwrap() + 0x100000 - 0x80, m[2].to_string())).collect()
}

/// The TU whose range holds <address> (the last start at or below it).
fn tu_at(ranges: &[(i64, String)], address: u32) -> Option<&str> {
    let idx = ranges.partition_point(|(s, _)| *s <= address as i64);
    (idx > 0).then(|| ranges[idx - 1].1.as_str())
}

/// match_progress.inventory
pub fn inventory(root: &Path) -> Value {
    let lib = crate::library::Library::load(root);
    let src = scan_sources(root);
    let remaining: i64 = src.asm_counts.values().sum();
    let per_tu = yaml_counts(root);
    let elf = root.join(ELF);
    let yaml = root.join(YAML);
    let (mut total, mut source, mut stamp_of): (Option<i64>, Value, Option<PathBuf>) = (None, Value::Null, None);
    if let Ok(f) = function_symbols(&elf) {
        total = Some(f.len() as i64);
        source = json!(format!("{ELF} STT_FUNC symbols in .text"));
        stamp_of = Some(elf);
    } else if !per_tu.is_empty() {
        total = Some(per_tu.values().sum());
        source = json!(format!("{YAML} per-TU \"# N funcs\" comments (find_files.py)"));
        stamp_of = Some(yaml);
    }
    let uncounted: Vec<&String> = src.asm_counts.keys().filter(|t| !per_tu.contains_key(*t)).collect();
    let mut out = json!({
        "include_asm": remaining, "tus": src.names.len(), "functions": total, "source": source,
        "revision": head(root), "scanned": null, "matched": null, "percent": null, "game": null, "library": null,
        "uncounted_tus": uncounted,
        "split_source": if per_tu.is_empty() { Value::Null } else { json!(format!("{YAML} per-TU counts; library = config/library_tus.txt")) },
    });
    if let Some(p) = stamp_of {
        out["scanned"] = mtime_iso(&p).map(Value::String).unwrap_or(Value::Null);
    }
    if let Some(t) = total.filter(|t| *t != 0) {
        out["matched"] = json!(t - remaining);
        out["percent"] = rounded_percent(t - remaining, t);
    }
    let by_function = lib.has_functions() && source.as_str() == Some(&format!("{ELF} STT_FUNC symbols in .text"));
    if !per_tu.is_empty() && by_function {
        // Mixed TUs (D37): the "fn" lines class single functions as library, so count per ELF symbol.
        let ranges = tu_ranges(&std::fs::read_to_string(root.join(YAML)).unwrap_or_default());
        let uncounted: BTreeSet<&str> = uncounted.iter().map(|t| t.as_str()).collect();
        let (mut g_tus, mut l_tus) = (BTreeSet::new(), BTreeSet::new());
        let (mut g_fn, mut g_asm, mut l_fn, mut l_asm, mut ug, mut ul) = (0i64, 0i64, 0i64, 0i64, 0i64, 0i64);
        for (address, name) in function_symbols(&root.join(ELF)).unwrap_or_default() {
            let tu = tu_at(&ranges, address);
            let name = name.as_deref();
            let is_lib = tu.map_or(false, |t| lib.tu(t)) || name.map_or(false, |n| lib.function(n));
            let is_asm = match (tu, name) {
                (Some(t), Some(n)) => src.asm_names.get(t).map_or(false, |s| s.contains(n)),
                _ => false,
            };
            if tu.map_or(false, |t| uncounted.contains(t)) {
                if is_asm {
                    if is_lib { ul += 1 } else { ug += 1 }
                }
                continue;
            }
            let (tus, f, a) = if is_lib { (&mut l_tus, &mut l_fn, &mut l_asm) } else { (&mut g_tus, &mut g_fn, &mut g_asm) };
            if let Some(t) = tu {
                tus.insert(t.to_string());
            }
            *f += 1;
            if is_asm {
                *a += 1;
            }
        }
        let part = |tus: usize, f: i64, a: i64| json!({"tus": tus, "functions": f, "include_asm": a, "matched": f - a,
            "percent": if f > 0 { rounded_percent(f - a, f) } else { Value::Null }});
        out["game"] = part(g_tus.len(), g_fn, g_asm);
        out["library"] = part(l_tus.len(), l_fn, l_asm);
        out["uncounted_asm"] = json!({"game": ug, "library": ul});
    } else if !per_tu.is_empty() {
        let (game, library): (BTreeMap<_, _>, BTreeMap<_, _>) = per_tu.iter().map(|(k, v)| (k.clone(), *v)).partition(|(k, _)| !lib.tu(k));
        out["game"] = scope(&game, &src.asm_counts);
        out["library"] = scope(&library, &src.asm_counts);
        let (mut g, mut l) = (0, 0);
        for (t, n) in src.asm_counts.iter().filter(|(t, _)| !per_tu.contains_key(*t)) {
            if lib.tu(t) {
                l += n
            } else {
                g += n
            }
        }
        out["uncounted_asm"] = json!({"game": g, "library": l});
    }
    out
}

/// match_progress.function_map
pub fn function_map(tasks: &[Value], root: &Path, now: DateTime<Utc>) -> Value {
    let lib = crate::library::Library::load(root);
    let src = scan_sources(root);
    let mut functions: Vec<Value> = vec![];
    let mut error = Value::Null;
    let scan = || -> anyhow::Result<Vec<(u32, Option<String>)>> { function_symbols(&root.join(ELF)) };
    match scan().and_then(|symbols| {
        Ok((symbols, tu_ranges(&std::fs::read_to_string(root.join(YAML))?)))
    }) {
        Ok((symbols, ranges)) => {
            for (address, name) in symbols {
                let tu = tu_at(&ranges, address).map(str::to_string);
                let state = match (&tu, &name) {
                    (Some(t), Some(n)) if src.asm_names.contains_key(t) => {
                        if src.asm_names[t].contains(n) { "asm" } else { "matched" }
                    }
                    _ => "unknown",
                };
                functions.push(json!({
                    "address": address, "name": name, "tu": tu,
                    "target": match (&tu, &name) { (Some(t), Some(n)) => json!(format!("{t}/{n}")), _ => Value::Null },
                    "library": tu.as_ref().map_or(false, |t| lib.tu(t)) || name.as_deref().map_or(false, |n| lib.function(n)), "state": state,
                }));
            }
        }
        Err(_) => error = json!("Function mapping unavailable: local ELF symbols or TU ranges unreadable."),
    }
    let queue: BTreeMap<&str, &Value> = tasks.iter().filter_map(|t| str_of(t, "target").map(|k| (k, t))).collect();
    let today = now.with_timezone(&London).date_naive();
    for f in functions.iter_mut() {
        let task = f["target"].as_str().and_then(|t| queue.get(t));
        let mut state = f["state"].as_str().unwrap().to_string();
        if let Some(task) = task {
            if state == "asm" {
                let st = str_of(task, "status").unwrap_or("");
                state = if ACTIVE.contains(&st) {
                    "active".into()
                } else if st == "available" {
                    "queued".into()
                } else {
                    state
                };
            }
            if state == "matched" {
                let hit = task.get("history").and_then(Value::as_array).map_or(false, |h| {
                    h.iter().any(|h| {
                        matches!(str_of(h, "event"), Some("integrated") | Some("hand-integrated"))
                            && parse_time(h.get("time")).map_or(false, |t| t <= now && t.with_timezone(&London).date_naive() == today)
                    })
                });
                if hit {
                    state = "matched-today".into();
                }
            }
        }
        f["state"] = json!(state);
    }
    let inv = inventory(root);
    let uncounted: BTreeSet<String> = inv["uncounted_tus"].as_array().unwrap().iter().filter_map(|v| v.as_str().map(str::to_string)).collect();
    let mut rec = crate::util::obj();
    for (label, library) in [("game", Some(false)), ("library", Some(true)), ("whole", None)] {
        let selected: Vec<&Value> = functions
            .iter()
            .filter(|f| library.is_none() || (f["library"].as_bool() == library && !f["tu"].as_str().map_or(false, |t| uncounted.contains(t))))
            .collect();
        let expected = if label == "whole" { Some(&inv) } else { Some(&inv[label]).filter(|v| !v.is_null()) };
        rec.insert(
            label.into(),
            json!({"mapped": selected.len(), "expected": expected.map(|e| e["functions"].clone()).unwrap_or(Value::Null),
                   "asm": selected.iter().filter(|f| matches!(f["state"].as_str(), Some("asm") | Some("queued") | Some("active"))).count(),
                   "expected_asm": expected.map(|e| e["include_asm"].clone()).unwrap_or(Value::Null)}),
        );
    }
    json!({"functions": functions, "reconciliation": rec, "error": error,
           "note": "ELF symbols ordered by address; splat file offsets + 0xFFF80 define TU ranges. Source state is not a fresh build verification. Matched today uses timed queue integration evidence only; unlogged matches cannot be dated. Unknown mappings are labelled; no synthetic cells fill count gaps."})
}

fn git(root: &Path, args: &[&str], timeout_s: u64) -> Option<String> {
    let mut child = Command::new("git").arg("-C").arg(root).args(args).stdin(Stdio::null()).stdout(Stdio::piped()).stderr(Stdio::null()).spawn().ok()?;
    let mut out = child.stdout.take()?;
    let reader = std::thread::spawn(move || {
        let mut buf = Vec::new();
        std::io::Read::read_to_end(&mut out, &mut buf).ok();
        buf
    });
    let start = std::time::Instant::now();
    loop {
        match child.try_wait().ok()? {
            Some(status) => {
                let buf = reader.join().ok()?;
                return if status.success() { Some(String::from_utf8_lossy(&buf).into_owned()) } else { None };
            }
            None if start.elapsed().as_secs() >= timeout_s => {
                let _ = child.kill();
                return None;
            }
            None => std::thread::sleep(std::time::Duration::from_millis(5)),
        }
    }
}

/// [(iso time, commit, INCLUDE_ASM)] newest first, from commit subjects.
pub fn commit_series(root: &Path) -> Vec<Value> {
    let re = Regex::new(r"\((?:[\d,]+ -> )?([\d,]+) game INCLUDE_ASM").unwrap();
    let Some(log) = git(root, &["log", "--format=%h%x09%cI%x09%s"], 10) else { return vec![] };
    log.lines()
        .filter_map(|line| {
            let mut p = line.splitn(3, '\t');
            let (commit, when, subject) = (p.next()?, p.next().unwrap_or(""), p.next().unwrap_or(""));
            let m = re.captures(subject)?;
            Some(json!({"time": when, "commit": commit, "include_asm": m[1].replace(',', "").parse::<i64>().ok()?}))
        })
        .collect()
}

/// Recent first-parent committed INCLUDE_ASM reductions; None when git is unavailable.
pub fn match_changes(root: &Path, now: DateTime<Utc>) -> Option<Vec<Value>> {
    let lib = crate::library::Library::load(root);
    let since = format!("--since={}", iso(now - Duration::days(3)));
    let out = git(
        root,
        &["log", "--first-parent", "--diff-merges=first-parent", &since, "--format=CHANGE:%H%x09%cI", "--no-ext-diff", "--no-renames", "--unified=0", "-G", "^INCLUDE_ASM\\(", "-p", "--", "src/*.c"],
        10,
    )?;
    let mut changes: Vec<Value> = vec![];
    let mut game = false;
    for line in out.lines() {
        if let Some(rest) = line.strip_prefix("CHANGE:") {
            let (commit, when) = rest.split_once('\t').unwrap_or((rest, ""));
            changes.push(json!({"commit": commit, "time": when, "game_delta": 0, "total_delta": 0}));
            game = false;
        } else if line.starts_with("diff --git ") {
            let path = line.rsplit(" b/").next().unwrap_or("");
            let stem = Path::new(path).file_stem().map(|s| s.to_string_lossy().into_owned()).unwrap_or_default();
            game = path.starts_with("src/") && !lib.tu(&stem);
        } else if let Some(cur) = changes.last_mut() {
            if line.starts_with("-INCLUDE_ASM(") || line.starts_with("+INCLUDE_ASM(") {
                let delta = if line.starts_with('-') { 1 } else { -1 };
                cur["total_delta"] = json!(cur["total_delta"].as_i64().unwrap() + delta);
                if game {
                    cur["game_delta"] = json!(cur["game_delta"].as_i64().unwrap() + delta);
                }
            }
        }
    }
    Some(changes)
}

pub const RANGES: [&str; 3] = ["1h", "24h", "7d"];

fn range_dur(r: &str) -> Option<Duration> {
    match r {
        "1h" => Some(Duration::hours(1)),
        "24h" => Some(Duration::days(1)),
        "7d" => Some(Duration::days(7)),
        _ => None,
    }
}

fn median(mut v: Vec<f64>) -> Value {
    v.sort_by(|a, b| a.partial_cmp(b).unwrap());
    let n = v.len();
    if n % 2 == 1 {
        json_f(v[n / 2])
    } else {
        json_f((v[n / 2 - 1] + v[n / 2]) / 2.0)
    }
}

pub fn session(rows: &[&Value], tasks: &[Value], series: &[Value], range: &str, run: Option<&str>, now: DateTime<Utc>) -> Value {
    let since = range_dur(range).map(|d| now - d);
    let keep = |r: &&Value| -> bool {
        if let Some(run) = run {
            let rid = r.get("run_id").filter(|v| crate::telemetry::truthy(v)).map(py_str).unwrap_or_else(|| "legacy".into());
            if rid != run {
                return false;
            }
        }
        let t = parse_time(r.get("time"));
        since.is_none() || t.map_or(false, |t| t >= since.unwrap())
    };
    let picked: Vec<&Value> = rows.iter().filter(|r| keep(r)).copied().collect();
    let counted_rows: Vec<&&Value> = picked.iter().filter(|r| counted(kind(r))).collect();
    let walls: Vec<f64> = counted_rows.iter().filter(|r| known(r.get("wall_s"))).map(|r| num(r.get("wall_s")).unwrap()).collect();
    let (tiers, coverage) = aggregate(&picked);
    let mut committed: BTreeMap<String, String> = BTreeMap::new();
    for t in tasks {
        for h in t["history"].as_array().into_iter().flatten() {
            let when = parse_time(h.get("time"));
            if matches!(str_of(h, "event"), Some("integrated") | Some("hand-integrated")) && (since.is_none() || when.map_or(false, |w| w >= since.unwrap())) {
                let k = t["target"].as_str().unwrap().to_string();
                let v = str_of(h, "time").unwrap_or("").to_string();
                let e = committed.entry(k).or_default();
                if v > *e {
                    *e = v;
                }
            }
        }
    }
    let in_range: Vec<&Value> = series.iter().filter(|s| since.is_none() || parse_time(s.get("time")).unwrap_or(now) >= since.unwrap()).collect();
    let before = match since {
        None => series.last(),
        Some(sn) => series.iter().find(|s| parse_time(s.get("time")).map_or(false, |t| t < sn)),
    };
    let delta = match (series.first(), before) {
        (Some(first), Some(b)) => json!(b["include_asm"].as_i64().unwrap() - first["include_asm"].as_i64().unwrap()),
        _ => Value::Null,
    };
    let tok: usize = counted_rows.iter().filter(|r| known(r.get("tokens_in")) && known(r.get("tokens_out"))).count();
    let cost: f64 = counted_rows.iter().filter(|r| known(r.get("cost_usd"))).map(|r| num(r.get("cost_usd")).unwrap()).sum();
    let targets: BTreeSet<Option<&str>> = counted_rows.iter().map(|r| str_of(r, "target")).collect();
    json!({
        "range": range, "run": run, "since": since.map(iso), "records": picked.len(),
        "untimed": rows.iter().filter(|r| parse_time(r.get("time")).is_none()).count(),
        "attempts": counted_rows.len(), "targets": targets.len(),
        "wall_s": json_f(round_to(walls.iter().sum(), 1)),
        "median_wall_s": if walls.is_empty() { Value::Null } else { median(walls.clone()) },
        "unknown_wall": counted_rows.len() - walls.len(),
        "known_cost": counted_rows.iter().filter(|r| known(r.get("cost_usd"))).count(),
        "cost_usd": json_f(round_to(cost, 6)),
        "known_tokens": tok, "coverage": coverage, "tiers": tiers,
        "queue_committed": committed.len(), "commits": in_range.len(), "include_asm_delta": delta,
        "series": in_range.iter().take(60).collect::<Vec<_>>(),
    })
}

pub fn headlines(rows: &[&Value], tasks: &[Value], changes: Option<&[Value]>, now: DateTime<Utc>) -> Value {
    let since = now - Duration::hours(24);
    let local = now.with_timezone(&London);
    let today = London.from_local_datetime(&local.date_naive().and_hms_opt(0, 0, 0).unwrap()).earliest().unwrap();
    let today_utc = today.with_timezone(&Utc);
    let mut bins: Vec<(DateTime<Utc>, i64)> = (0..24).map(|i| (since + Duration::hours(i), 0)).collect();
    let (mut daily, mut pace) = (0i64, 0i64);
    for rec in changes.unwrap_or(&[]) {
        let Some(when) = parse_time(rec.get("time")) else { continue };
        if when > now {
            continue;
        }
        let gd = rec["game_delta"].as_i64().unwrap_or(0);
        if when >= today_utc {
            daily += gd;
        }
        if when >= since {
            let i = (((when - since).num_microseconds().unwrap_or(0) as f64 / 1e6 / 3600.0).floor() as usize).min(23);
            bins[i].1 += gd.max(0);
            pace += gd.max(0);
        }
    }
    let attempts: Vec<&&Value> = rows.iter().filter(|r| counted(kind(r)) && parse_time(r.get("time")).map_or(false, |t| today_utc <= t && t <= now)).collect();
    let costs: Vec<f64> = attempts.iter().filter(|r| known(r.get("cost_usd"))).map(|r| num(r.get("cost_usd")).unwrap()).collect();
    let active: Vec<&Value> = tasks.iter().filter(|t| ACTIVE.contains(&str_of(t, "status").unwrap_or(""))).collect();
    let owners: BTreeSet<String> = active.iter().map(|t| str_of(t, "owner").filter(|o| !o.is_empty()).unwrap_or("unknown owner").to_string()).collect();
    let have = changes.is_some();
    json!({
        "game_today": if have { json!(daily) } else { Value::Null },
        "pace": if have { json!(pace) } else { Value::Null },
        "hours": if have { Value::Array(bins.iter().map(|(t, m)| json!({"time": iso(*t), "matches": m})).collect()) } else { json!([]) },
        "active": active.len(), "owners": owners,
        "cost_usd": if costs.is_empty() { Value::Null } else { json_f(round_to(costs.iter().sum(), 6)) },
        "known_cost": costs.len(), "unknown_cost": attempts.len() - costs.len(), "attempts": attempts.len(),
        "untimed": rows.iter().filter(|r| counted(kind(r)) && parse_time(r.get("time")).is_none()).count(),
        "timezone": "Europe/London", "today": today.format("%Y-%m-%dT%H:%M:%S%:z").to_string(), "since": iso(since),
    })
}

pub fn runs(rows: &[&Value]) -> Vec<String> {
    let mut seen: Vec<(String, String)> = vec![];
    for r in rows {
        let k = r.get("run_id").filter(|v| crate::telemetry::truthy(v)).map(py_str).unwrap_or_else(|| "legacy".into());
        let t = str_of(r, "time").unwrap_or("").to_string();
        if let Some(e) = seen.iter_mut().find(|(x, _)| *x == k) {
            if t > e.1 {
                e.1 = t;
            }
        } else {
            seen.push((k, t));
        }
    }
    seen.sort_by(|a, b| b.1.cmp(&a.1));
    seen.into_iter().map(|(k, _)| k).take(50).collect()
}

#[cfg(test)]
mod tests {
    /// `scanned` must equal Python's datetime.fromtimestamp(st_mtime) to the microsecond for any nanosecond mtime.
    #[test]
    fn mtime_iso_rounds_like_python_fromtimestamp() {
        let dir = std::env::temp_dir().join(format!("cvs2-mtime-{}", std::process::id()));
        let _ = std::fs::remove_dir_all(&dir);
        std::fs::create_dir_all(&dir).unwrap();
        let mut seed = 0x9e37_79b9_7f4a_7c15u64;
        let mut paths = vec![];
        for i in 0..500 {
            seed ^= seed << 13;
            seed ^= seed >> 7;
            seed ^= seed << 17;
            let p = dir.join(format!("f{i}"));
            let f = std::fs::File::create(&p).unwrap();
            let t = std::time::UNIX_EPOCH + std::time::Duration::new(1_795_447_000 + (seed >> 40) % 100_000, (seed % 1_000_000_000) as u32);
            f.set_modified(t).unwrap();
            paths.push(p);
        }
        let script = "import sys, os, datetime\nfor p in sys.argv[1:]: print(datetime.datetime.fromtimestamp(os.stat(p).st_mtime, datetime.timezone.utc).isoformat())";
        let out = std::process::Command::new("python3").arg("-c").arg(script).args(&paths).output().expect("python3");
        let want: Vec<String> = String::from_utf8_lossy(&out.stdout).lines().map(str::to_string).collect();
        let got: Vec<String> = paths.iter().map(|p| super::mtime_iso(p).unwrap()).collect();
        let _ = std::fs::remove_dir_all(&dir);
        assert_eq!(want.len(), got.len());
        let bad: Vec<_> = want.iter().zip(&got).filter(|(w, g)| w != g).take(5).collect();
        assert!(bad.is_empty(), "python vs rust: {bad:?}");
    }
}
