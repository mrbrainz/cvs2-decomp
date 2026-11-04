//! /api/pipeline/* read routes (Cvs2Adapter.pipeline_status / pipeline_targets, match_ladder grid_row/report).
//! Run control is not part of this build (R149): enabled=false, nothing is started or stopped.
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

pub fn pipeline_status(store: &Store) -> Value {
    let (targets, settings) = ladder_current(store);
    let state = if targets.is_empty() { vec![] } else { db::ladder_load(store, Some(&targets)).unwrap_or_default() };
    let mut rows: Vec<Value> = state.iter().filter(|(_, r)| r.get("tiers").is_some()).map(|(_, r)| grid_row(r)).collect();
    for r in rows.iter_mut() {
        r["current"] = Value::Null; // no run is active in this build
    }
    rows.truncate(200);
    let runs: Vec<Value> = db::runs_list(store, None, 10)
        .unwrap_or_default()
        .into_iter()
        .filter(|r| str_of(r, "purpose").unwrap_or("").starts_with("pipeline"))
        .map(|r| json!({"run_id": r["run_id"], "purpose": r["purpose"], "status": r["status"], "started_at": r["started_at"], "finished_at": r["finished_at"]}))
        .collect();
    json!({
        "enabled": false, "token": null, "store": "try/matching/matching.db", "active": false, "mode": null, "reason": NOT_AVAILABLE,
        "tiers": TIERS, "rows": rows, "report": if state.is_empty() { Value::Null } else { report(&state) },
        "settings": settings, "loop": null,
        // UNVERIFIED: integration candidates (pending / needs_fix) need match_ladder_integrate's git + fingerprint logic.
        "pending": 0, "pending_all": 0, "needs_fix": [], "integrating": false, "integration_result": null,
        "ladder_error": null, "stale_code": [],
        "qwen": {"active": false, "stopping": false, "result": null, "summary": null, "history": null,
                 "launch_error": db::meta_get(store, "pipeline_last_error").filter(|s| !s.is_empty()), "seed_reason": NOT_AVAILABLE},
        "runs": runs,
    })
}

/// None = HTTP 400.
pub fn pipeline_targets(store: &Store, query: &BTreeMap<String, String>, now: DateTime<Utc>) -> Option<Value> {
    let get = |k: &str, d: &str| query.get(k).cloned().unwrap_or_else(|| d.to_string());
    let (status, sort) = (get("status", "open"), get("sort", "active"));
    let (stage, tu) = (get("stage", ""), get("tu", ""));
    let q: String = get("q", "").chars().take(80).collect();
    if !db::PIPELINE_STATES.contains(&status.as_str())
        || !["active", "near", "name"].contains(&sort.as_str())
        || !(stage.is_empty() || TIERS.contains(&stage.as_str()))
        || (!tu.is_empty() && !tu.chars().all(|c| c.is_ascii_alphanumeric() || c == '_'))
    {
        return None;
    }
    let found = db::pipeline_rows(store, &q, &status, &tu, &sort, if stage.is_empty() { Some(GRID_LIMIT) } else { None }).ok()?;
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
        } else if r["integration_failed_json"].as_str().map_or(false, |s| !s.is_empty()) {
            "rejected"
        } else if best.as_f64() == Some(0.0) {
            "ready"
        } else {
            "waiting"
        };
        let hb = r["heartbeat_at"].as_f64().filter(|h| *h != 0.0).and_then(|h| Utc.timestamp_micros((h * 1e6) as i64).single());
        let commit: String = r["commit_sha"].as_str().unwrap_or("").chars().take(7).collect();
        rows.push(json!({
            "target": target, "status": st, "owner": r["owner"], "best": best, "cells": cells, "notes": notes, "gate": gate,
            "parked": r["parked_reason"], "commit": if commit.is_empty() { Value::Null } else { json!(commit) },
            "heartbeat_age": hb.map(|h| json_f(((now - h).num_microseconds().unwrap_or(0) as f64 / 1e6).max(0.0))).unwrap_or(Value::Null),
            "active": st == "claimed" || st == "running",
        }));
    }
    let shown: Vec<Value> = rows.iter().take(GRID_LIMIT as usize).cloned().collect();
    Some(json!({"total": if stage.is_empty() { found.total } else { rows.len() as i64 }, "shown": shown.len(), "counts": found.counts, "tiers": TIERS, "rows": shown}))
}
