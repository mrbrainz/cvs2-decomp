//! /api/pipeline/* read routes (Cvs2Adapter.pipeline_status / pipeline_targets, match_ladder grid_row/report).
//! `pipeline_status` is the store-derived payload; `control::Controller::status` overlays the live-process fields.
use crate::db::{self, Store};
use crate::util::*;
use chrono::{DateTime, TimeZone, Utc};
use serde_json::{json, Value};
use std::collections::{BTreeMap, HashSet};

pub const TIERS: [&str; 6] = ["t0", "t1", "t2", "t3", "t4", "t5"];
pub const GRID_LIMIT: i64 = 300;
pub const NOT_AVAILABLE: &str = "Run control is not available in this build (read-only native backend, R148); use the Python dashboard to start runs.";

fn truthy_s(r: &Value, k: &str) -> String {
    r.get(k).filter(|v| crate::telemetry::truthy(v)).map(py_str).unwrap_or_default()
}

/// match_ladder.why
pub fn why(r: &Value) -> Option<String> {
    if r.is_null() {
        return None;
    }
    let scored = r.get("score").map_or(false, |s| !s.is_null());
    if scored && r.get("skipped").is_none() && r.get("blocked").is_none() {
        return None;
    }
    let skipped = truthy_s(r, "skipped");
    let blocked = truthy_s(r, "blocked");
    if !blocked.is_empty() {
        if blocked.starts_with("max-") && blocked.ends_with("-calls") {
            let provider = &blocked[4..blocked.len() - 6];
            let pn = match provider {
                "codex" => "Codex",
                "claude" => "Claude",
                "gemini" => "Gemini",
                _ => "LLM",
            };
            return Some(format!("{pn} call limit reached"));
        }
        return Some(blocked);
    }
    for (key, text) in [
        ("no twin", "No matched twin to copy"),
        ("perm-time 0", "Shuffle turned off"),
        ("target-only paddub", "Needs padding the compiler won't add"),
        ("no draft", "No draft to work on"),
        ("no compile", "Draft doesn't compile"),
        ("library", "Library code, kept as assembly"),
        ("diff", "Too far off to shuffle"),
        ("similarity", "Too far off to shuffle"),
    ] {
        if skipped.starts_with(key) {
            return Some(text.into());
        }
    }
    if r.get("needs_splice") == Some(&json!(false)) || r.get("similarity").is_some() {
        return Some("Shuffled, nothing better found".into());
    }
    Some(if skipped.is_empty() { "No better version found".into() } else { skipped })
}

/// match_ladder.grid_row -> (row, cells, notes)
pub fn grid_row(rec: &Value) -> Value {
    let (mut cells, mut notes) = (obj(), obj());
    for t in TIERS {
        let r = rec["tiers"].get(t).cloned().unwrap_or(Value::Null);
        let w = why(&r);
        cells.insert(t.into(), if r.is_null() { Value::Null } else if w.is_some() { json!("skip") } else { r.get("score").cloned().unwrap_or(Value::Null) });
        if let Some(w) = w {
            notes.insert(t.into(), json!(w));
        }
    }
    json!({"target": rec["target"], "best": rec["best_score"], "gate": rec.get("gate").cloned().unwrap_or(Value::Null),
           "current": rec.get("current").cloned().unwrap_or(Value::Null), "cells": cells, "notes": notes,
           "integrated": rec.get("integrated").cloned().unwrap_or(Value::Null)})
}

/// match_ladder.report
pub fn report(state: &[(String, Value)]) -> Value {
    let mut out: BTreeMap<&str, [i64; 3]> = TIERS.iter().map(|t| (*t, [0; 3])).collect();
    let (mut calls, mut usd) = (0i64, 0.0f64);
    let mut gated: Vec<(String, i64)> = vec![];
    for (_, rec) in state {
        let mut first: Option<&str> = None;
        for t in TIERS {
            let Some(r) = rec["tiers"].get(t).filter(|r| !r.is_null()) else { continue };
            if r.get("skipped").is_some() {
                continue;
            }
            let e = out.get_mut(t).unwrap();
            e[0] += 1;
            e[1] += r.get("improved").map_or(false, crate::telemetry::truthy) as i64;
            if r.get("score").and_then(Value::as_f64) == Some(0.0) && first.is_none() {
                first = Some(t);
            }
        }
        if let Some(f) = first {
            out.get_mut(f).unwrap()[2] += 1;
        }
        let t4 = rec["tiers"].get("t4").cloned().unwrap_or(json!({}));
        let truthy_t4 = crate::telemetry::truthy(&t4);
        let u = t4.get("usage").cloned().unwrap_or(json!({}));
        calls += match t4.get("calls") {
            Some(c) => c.as_i64().unwrap_or(0),
            None => (truthy_t4 && t4.get("blocked").is_none()) as i64,
        };
        usd += u.get("cost_usd").and_then(Value::as_f64).unwrap_or(0.0);
        if let Some(g) = rec.get("gate").filter(|g| crate::telemetry::truthy(g)) {
            let key = py_str(g).split(' ').next().unwrap_or("").to_string();
            match gated.iter_mut().find(|(k, _)| *k == key) {
                Some(e) => e.1 += 1,
                None => gated.push((key, 1)),
            }
        }
    }
    let tiers: Obj = TIERS.iter().map(|t| (t.to_string(), json!({"ran": out[t][0], "improved": out[t][1], "match": out[t][2]}))).collect();
    let gate: Obj = gated.into_iter().map(|(k, v)| (k, json!(v))).collect();
    json!({"tiers": tiers, "targets": state.len(), "matched": state.iter().filter(|(_, r)| r["best_score"].as_f64() == Some(0.0)).count(),
           "llm_calls": calls, "llm_usd": json_f(round_to(usd, 4)), "codex_calls": calls, "codex_usd": json_f(round_to(usd, 4)), "gate": gate})
}

pub fn ladder_current(store: &Store) -> (HashSet<String>, Value) {
    let rows = db::runs_list(store, Some("pipeline-ladder"), 1).unwrap_or_default();
    match rows.first() {
        None => (db::ladder_recent(store, 200).unwrap_or_default().into_iter().collect(), json!({})),
        Some(r) => {
            let settings = r.get("settings").filter(|s| crate::telemetry::truthy(s)).cloned().unwrap_or(json!({}));
            let targets = settings.get("targets").and_then(Value::as_array).map(|a| a.iter().filter_map(|v| v.as_str().map(str::to_string)).collect()).unwrap_or_default();
            (targets, settings)
        }
    }
}

// ---- match_ladder_integrate: which best_score-0 drafts still need integrating (read-only) ----

fn target_parts(target: &str) -> Option<(&str, &str)> {
    let (tu, fn_) = target.split_once('/')?;
    let word = |s: &str| !s.is_empty() && s.chars().all(|c| c.is_alphanumeric() || c == '_');
    (word(tu) && word(fn_)).then_some((tu, fn_))
}

/// `unmatched`: still INCLUDE_ASM in src/<tu>.c.
pub fn unmatched(root: &std::path::Path, target: &str) -> bool {
    let Some((tu, fn_)) = target_parts(target) else { return false };
    let Ok(text) = std::fs::read_to_string(root.join("src").join(format!("{tu}.c"))) else { return false };
    regex::Regex::new(&format!(r#"INCLUDE_ASM\("[^"\n]+",\s*{}\);"#, regex::escape(fn_))).unwrap().is_match(&text)
}

/// A rejected draft is retried only once it or its TU source changes: sha1(str(draft) NUL source bytes).
pub fn fingerprint(root: &std::path::Path, target: &str, draft: &Value) -> String {
    use sha1::{Digest, Sha1};
    let mut h = Sha1::new();
    h.update(py_str(draft).as_bytes());
    h.update([0u8]);
    let tu = target.split('/').next().unwrap_or("");
    if let Ok(bytes) = std::fs::read(root.join("src").join(format!("{tu}.c"))) {
        h.update(bytes);
    }
    h.finalize().iter().map(|b| format!("{b:02x}")).collect()
}

/// `candidates`: drafts integration could take (count), and rejected ones in `needs_fix` ({target: reason}).
pub fn candidates(root: &std::path::Path, state: &[(String, Value)], only: Option<&HashSet<String>>, mut needs_fix: Option<&mut BTreeMap<String, Value>>) -> usize {
    let lib = crate::library::Library::load(root);
    let mut found: HashSet<&str> = HashSet::new();
    for (target, rec) in state {
        if only.map_or(false, |o| !o.contains(target)) {
            continue;
        }
        if rec.get("best_score").and_then(Value::as_f64) != Some(0.0) || !unmatched(root, target) {
            continue;
        }
        let (tu, fn_) = target.split_once('/').unwrap();
        if lib.target(tu, fn_) {
            continue;
        }
        let failed = rec.get("integration_failed").filter(|f| f.is_object());
        if failed.map_or(false, |f| f.get("key").and_then(Value::as_str) == Some(fingerprint(root, target, rec.get("best").unwrap_or(&Value::Null)).as_str())) {
            if let (Some(nf), false) = (needs_fix.as_deref_mut(), found.contains(target.as_str())) {
                nf.entry(target.clone()).or_insert_with(|| failed.unwrap().get("reason").cloned().unwrap_or(Value::Null));
            }
            continue;
        }
        found.insert(target);
    }
    if let Some(nf) = needs_fix {
        nf.retain(|t, _| !found.contains(t.as_str()));
    }
    found.len()
}

/// match_queue_integrate.candidates (R153): queue tasks left `submitted` with result MATCH (daemon, supervisor),
/// still INCLUDE_ASM in game code. The Integrate button covers these as well as ladder matches.
pub fn queue_candidates(root: &std::path::Path, store: &Store) -> usize {
    if !store.exists() {
        return 0;
    }
    let Ok(con) = store.connect() else { return 0 };
    let Ok(mut st) = con.prepare(
        "SELECT target, json_extract(extra_json,'$.draft_sha256'), integration_failed_json FROM targets WHERE queued=1 AND status='submitted' AND parked_reason IS NULL \
         AND json_extract(extra_json,'$.result')='MATCH' ORDER BY target",
    ) else {
        return 0;
    };
    let found: Vec<(String, Option<String>, Option<String>)> =
        st.query_map([], |r| Ok((r.get(0)?, r.get(1)?, r.get(2)?))).map(|rows| rows.flatten().collect()).unwrap_or_default();
    let lib = crate::library::Library::load(root);
    found
        .iter()
        .filter(|(t, sha, failed)| {
            let Some((tu, fn_)) = target_parts(t) else { return false };
            // a draft integration already refused is retried only once it or its TU source changes
            let refused = failed.as_deref().and_then(|f| serde_json::from_str::<Value>(f).ok()).map_or(false, |f| {
                f.get("key").and_then(Value::as_str) == Some(fingerprint(root, t, &sha.as_ref().map_or(Value::Null, |s| json!(s))).as_str())
            });
            !refused && !lib.target(tu, fn_) && unmatched(root, t)
        })
        .count()
}

fn defined(text: &str, fn_: &str) -> bool {
    let e = regex::escape(fn_);
    regex::Regex::new(&format!(r"(?m)^[\w *]+\b{e}\s*\([^;{{)]*\)\s*\{{")).unwrap().is_match(text)
        && !regex::Regex::new(&format!(r#"INCLUDE_ASM\("[^"\n]+",\s*{e}\);"#)).unwrap().is_match(text)
}

/// `source_status`: how a best_score-0 record stands in tracked source (git show / log; never writes).
pub fn source_status(root: &std::path::Path, target: &str) -> Value {
    let Some((tu, fn_)) = target_parts(target) else { return Value::Null };
    let path = root.join("src").join(format!("{tu}.c"));
    if !std::fs::read_to_string(&path).map_or(false, |t| defined(&t, fn_)) {
        return Value::Null;
    }
    let git = |args: &[&str]| -> String {
        std::process::Command::new("git").args(args).current_dir(root).stdin(std::process::Stdio::null()).output().map(|o| String::from_utf8_lossy(&o.stdout).into_owned()).unwrap_or_default()
    };
    if !defined(&git(&["show", &format!("HEAD:src/{tu}.c")]), fn_) {
        return json!({"state": "uncommitted"});
    }
    let sha = git(&["log", "-1", "--format=%h", &format!("-S{fn_});"), "--", &format!("src/{tu}.c")]).trim().to_string();
    json!({"state": "committed", "commit": if sha.is_empty() { Value::Null } else { json!(sha) }})
}

/// What a controller knows beyond the store: the in-memory current run and whether a ladder is running.
pub struct Live {
    pub current: Option<(HashSet<String>, Value)>,
    pub active: bool,
}

pub fn pipeline_status(root: &std::path::Path, store: &Store, live: Option<Live>) -> Value {
    let live = live.unwrap_or(Live { current: None, active: false });
    let (targets, settings) = live.current.unwrap_or_else(|| ladder_current(store));
    let state = if targets.is_empty() { vec![] } else { db::ladder_load(store, Some(&targets)).unwrap_or_default() };
    let mut rows: Vec<Value> = state.iter().filter(|(_, r)| r.get("tiers").is_some()).map(|(_, r)| grid_row(r)).collect();
    for r in rows.iter_mut() {
        if !live.active {
            r["current"] = Value::Null;
        }
        // older/manual commits carry no integration marker: reconcile with tracked source
        if r["best"].as_f64() == Some(0.0) && !r.get("integrated").map_or(false, crate::telemetry::truthy) {
            r["source"] = source_status(root, r["target"].as_str().unwrap_or(""));
        }
    }
    rows.truncate(200);
    let all_state = db::ladder_load(store, None).unwrap_or_default();
    let mut needs_fix = BTreeMap::new();
    let queued = queue_candidates(root, store);
    let pending = candidates(root, &all_state, Some(&targets), None) + queued;
    let pending_all = candidates(root, &all_state, None, Some(&mut needs_fix)) + queued;
    let needs_fix: Vec<Value> = needs_fix.into_iter().map(|(t, r)| json!({"target": t, "reason": redact_str(&py_str(&if crate::telemetry::truthy(&r) { r } else { json!("") })).chars().take(300).collect::<String>()})).collect();
    let runs: Vec<Value> = db::runs_list(store, None, 10)
        .unwrap_or_default()
        .into_iter()
        .filter(|r| str_of(r, "purpose").unwrap_or("").starts_with("pipeline"))
        .map(|r| json!({"run_id": r["run_id"], "purpose": r["purpose"], "status": r["status"], "started_at": r["started_at"], "finished_at": r["finished_at"]}))
        .collect();
    let history: Vec<Value> = db::runs_list(store, Some("pipeline-qwen"), 10).unwrap_or_default().into_iter().filter_map(|r| r.get("summary").filter(|s| crate::telemetry::truthy(s)).cloned()).collect();
    json!({
        "enabled": false, "token": null, "store": "try/matching/matching.db", "active": false, "mode": null, "reason": NOT_AVAILABLE,
        "tiers": TIERS, "rows": rows, "report": if state.is_empty() { Value::Null } else { report(&state) },
        "settings": settings, "loop": null,
        "pending": pending, "pending_all": pending_all, "needs_fix": needs_fix, "integrating": false, "integration_result": null,
        "ladder_error": null, "stale_code": [],
        "qwen": {"active": false, "stopping": false, "result": null, "summary": null, "history": history,
                 "launch_error": db::meta_get(store, "pipeline_last_error").filter(|s| !s.is_empty())},
        "runs": runs,
    })
}

const GATE_BLOCKERS: [&str; 5] = ["compile", "diff", "parked", "unchanged", "rejected"];

/// `gate_blocker` (match_dashboard_cvs2.py): why an open target is stuck, as one GATE_BLOCKERS class.
fn gate_blocker(row: &Value, rec: Option<&Value>, t0: &Value, gate: &str) -> Option<&'static str> {
    if gate == "rejected" {
        return Some("rejected");
    }
    if gate != "waiting" {
        return None;
    }
    if crate::telemetry::truthy(&row["parked_reason"]) {
        return Some("parked");
    }
    let no_compile = match rec.filter(|r| crate::telemetry::truthy(&r["tiers"])) {
        Some(r) => r["best_score"].is_null(),
        None => t0 == "skip",
    };
    if row["best_diff"].is_null() && no_compile {
        return Some("compile");
    }
    let why = rec.and_then(|r| r["gate"].as_str()).unwrap_or("");
    if why.starts_with("diff ") { Some("diff") } else if why.starts_with("unchanged-since") { Some("unchanged") } else { None }
}

/// None = HTTP 400.
pub fn pipeline_targets(store: &Store, query: &BTreeMap<String, String>, now: DateTime<Utc>) -> Option<Value> {
    let get = |k: &str, d: &str| query.get(k).cloned().unwrap_or_else(|| d.to_string());
    let (status, sort) = (get("status", "open"), get("sort", "active"));
    let (stage, tu) = (get("stage", ""), get("tu", ""));
    let (max_diff, blocker) = (get("max_diff", ""), get("blocker", ""));
    let q: String = get("q", "").chars().take(80).collect();
    if !db::PIPELINE_STATES.contains(&status.as_str())
        || !["active", "near", "name"].contains(&sort.as_str())
        || !(stage.is_empty() || TIERS.contains(&stage.as_str()))
        || (!tu.is_empty() && !tu.chars().all(|c| c.is_ascii_alphanumeric() || c == '_'))
        || max_diff.len() > 4
        || !max_diff.chars().all(|c| c.is_ascii_digit())
        || !(blocker.is_empty() || GATE_BLOCKERS.contains(&blocker.as_str()))
    {
        return None;
    }
    let narrow = !(stage.is_empty() && max_diff.is_empty() && blocker.is_empty()); // filtered here, not in SQL
    let found = db::pipeline_rows(store, &q, &status, &tu, &sort, if narrow { None } else { Some(GRID_LIMIT) }).ok()?;
    let want: HashSet<String> = found.rows.iter().filter_map(|r| r["target"].as_str().map(str::to_string)).collect();
    let ladder: BTreeMap<String, Value> = db::ladder_load(store, Some(&want)).ok()?.into_iter().collect();
    let missing: Vec<String> = found.rows.iter().filter_map(|r| r["target"].as_str()).filter(|t| !ladder.contains_key(*t)).map(str::to_string).collect();
    let derived = db::attempt_stages(store, &missing).ok()?;
    let mut rows = vec![];
    for r in &found.rows {
        let target = r["target"].as_str().unwrap();
        let (mut cells, mut notes) = (obj(), obj());
        if let Some(rec) = ladder.get(target) {
            let g = grid_row(rec);
            cells = g["cells"].as_object().unwrap().clone();
            notes = g["notes"].as_object().unwrap().clone();
        } else {
            let got = derived.get(target);
            for t in TIERS {
                let v = got.and_then(|g| g.get(t));
                cells.insert(t.into(), v.and_then(|x| x.map(|n| json!(n))).unwrap_or(Value::Null));
                if let Some(None) = v {
                    cells.insert(t.into(), json!("skip"));
                    notes.insert(t.into(), json!("Tried; no compiling result"));
                }
            }
        }
        let extra: Value = r["extra_json"].as_str().and_then(|s| serde_json::from_str(s).ok()).unwrap_or(json!({}));
        let am = extra.get("_am").filter(|v| crate::telemetry::truthy(v)).cloned().unwrap_or(json!({}));
        if cells["t0"].is_null() && am.get("result").map_or(false, |v| !v.is_null()) {
            let v = score(am.get("result"));
            cells.insert("t0".into(), v.map(|x| json!(x)).unwrap_or(json!("skip")));
            if v.is_none() {
                notes.insert("t0".into(), json!(if am["result"] == "compile" { "No compile".to_string() } else { py_str(&am["result"]) }));
            }
        }
        if !stage.is_empty() && cells.get(&stage).map_or(true, Value::is_null) {
            continue;
        }
        let best = &r["best_diff"];
        let st = r["status"].as_str().unwrap_or("");
        let gate = if st == "integrated" {
            "integrated"
        } else if r["integration_failed_json"].as_str().map_or(false, |s| !s.is_empty())
            || ladder.get(target).map_or(false, |rec| rec.get("integration_failed").map_or(false, Value::is_object))
        {
            "rejected"
        } else if best.as_f64() == Some(0.0) {
            "ready"
        } else {
            "waiting"
        };
        if max_diff.parse::<f64>().map_or(false, |m| best.as_f64().map_or(true, |b| b > m))
            || (!blocker.is_empty() && gate_blocker(r, ladder.get(target), &cells["t0"], gate) != Some(blocker.as_str()))
        {
            continue;
        }
        let hb = r["heartbeat_at"].as_f64().filter(|h| *h != 0.0).and_then(|h| Utc.timestamp_micros((h * 1e6) as i64).single());
        let commit: String = r["commit_sha"].as_str().unwrap_or("").chars().take(7).collect();
        let current = ladder.get(target).and_then(|rec| rec.get("current")).filter(|c| c.is_string()).cloned().unwrap_or(Value::Null);
        rows.push(json!({
            "target": target, "status": st, "current": current, "owner": if matches!(st, "claimed" | "running" | "integrating") { r["owner"].clone() } else { Value::Null }, "best": best, "cells": cells, "notes": notes, "gate": gate,
            "parked": r["parked_reason"], "commit": if commit.is_empty() { Value::Null } else { json!(commit) },
            "heartbeat_age": hb.map(|h| json_f(((now - h).num_microseconds().unwrap_or(0) as f64 / 1e6).max(0.0))).unwrap_or(Value::Null),
            "active": st == "claimed" || st == "running" || current.is_string(),
        }));
    }
    let shown: Vec<Value> = rows.iter().take(GRID_LIMIT as usize).cloned().collect();
    Some(json!({"total": if narrow { rows.len() as i64 } else { found.total }, "shown": shown.len(), "counts": found.counts, "tiers": TIERS, "rows": shown}))
}
