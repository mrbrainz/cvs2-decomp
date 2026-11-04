//! tools/match_dashboard_cvs2_contract.py: sanitized legacy snapshot/detail -> Contract 1.0 records.
use crate::contract::VERSION;
use crate::telemetry::truthy;
use crate::util::*;
use serde_json::{json, Value};
use sha2::{Digest, Sha256};

const PROJECT_ID: &str = "cvs2";
const QUEUE_SOURCE: &str = "try/matching queue and attempt log (read-only)";

fn workflow_state(s: Option<&str>) -> &'static str {
    match s {
        Some("pending") => "queued",
        Some("claimed") | Some("running") => "working",
        Some("submitted") => "submitted",
        Some("verified") => "verifying",
        Some("integrating") => "integrating",
        Some("integrated") => "integrated",
        Some("blocked") => "blocked",
        Some("excluded") => "excluded",
        Some("parked") => "parked",
        _ => "unknown",
    }
}

fn meta(source: &str, measured_at: Option<String>, revision: Option<String>, limitations: &[&str], stale_after_s: Option<&Value>) -> Value {
    let mut m = json!({"source": source, "measured_at": measured_at, "revision": revision, "freshness": "unknown", "limitations": limitations});
    if let Some(s) = stale_after_s.filter(|v| !v.is_null()) {
        m["stale_after_s"] = s.clone();
    }
    m
}
fn meta0(source: &str) -> Value {
    meta(source, None, None, &[], None)
}

fn count(v: Option<&Value>, reason: &str) -> Value {
    match v {
        Some(Value::Number(n)) if (n.is_i64() && n.as_i64().unwrap() >= 0) || n.is_u64() => json!({"state": "available", "value": v}),
        _ => json!({"state": "unknown", "value": null, "reason": reason}),
    }
}
fn amount(v: Option<&Value>, reason: &str) -> Value {
    match v {
        Some(Value::Number(n)) if n.as_f64().map_or(false, |f| f >= 0.0 && f.is_finite()) => json!({"state": "available", "value": v}),
        _ => json!({"state": "unknown", "value": null, "reason": reason}),
    }
}
fn text(v: Option<&Value>, limit: usize) -> Option<String> {
    v.and_then(Value::as_str).filter(|s| !s.is_empty()).map(|s| s.chars().take(limit).collect())
}
fn tid(t: &str) -> String {
    format!("{PROJECT_ID}:{t}")
}
fn opaque(parts: &[Option<&Value>]) -> String {
    let joined = parts.iter().map(|p| p.map(py_str).unwrap_or_else(|| "None".into())).collect::<Vec<_>>().join("\0");
    hex(&Sha256::digest(joined.as_bytes()))[..24].to_string()
}
fn opaque_s(parts: &[&str]) -> String {
    hex(&Sha256::digest(parts.join("\0").as_bytes()))[..24].to_string()
}
fn hex(b: &[u8]) -> String {
    b.iter().map(|x| format!("{x:02x}")).collect()
}

fn line_diff(value: Option<&Value>, provenance: &Value) -> Value {
    json!({"kind": "line_diff", "unit": "lines", "direction": "lower", "value": count(value, "No scored attempt"),
           "meaning": "Differing lines from the CVS2 function comparator; 0 is a candidate match, not integration",
           "tool": "tools/cmpfn.py line comparator", "provenance": provenance})
}

fn panel(items: Vec<Value>, provenance: Value, total: Option<i64>, truncated: Option<bool>) -> Value {
    let mut out = json!({"state": "available", "items": items, "provenance": provenance});
    if let Some(t) = total {
        out["total"] = count(Some(&json!(t)), "Not recorded");
    }
    if let Some(t) = truncated {
        out["truncated"] = json!(t);
    }
    out
}
fn missing(state: &str, reason: &str, provenance: Value) -> Value {
    json!({"state": state, "items": null, "reason": reason, "provenance": provenance})
}

fn project(progress: &Value) -> Value {
    let inv = progress.get("project").filter(|v| truthy(v)).cloned().unwrap_or(json!({}));
    json!({"id": PROJECT_ID, "name": "Capcom vs. SNK 2", "platform": "PlayStation 2", "revision": text(inv.get("revision"), 1000), "timezone": "Europe/London", "links": []})
}

fn progress_panel(progress: &Value) -> Value {
    let inv = progress.get("project").filter(|v| truthy(v));
    let Some(inv) = inv else {
        return missing("unavailable", "Source/ELF inventory unavailable (missing build or config)", meta0("ELF symbols and source INCLUDE_ASM scan"));
    };
    let prov = meta(
        "ELF STT_FUNC symbols and source INCLUDE_ASM scan",
        text(inv.get("scanned"), 1000),
        text(inv.get("revision"), 1000),
        &["Source state only: no INCLUDE_ASM is not a fresh byte-equality check", "Scope totals use config/cvs2.yaml per-TU counts; ELF symbol counts can differ"],
        None,
    );
    let mut scopes = vec![];
    for (scope, label, meaning) in [("game", "Game code", "Game translation units"), ("library", "Libraries", "SDK and middleware translation units")] {
        let data = inv.get(scope).filter(|v| truthy(v)).cloned().unwrap_or(json!({}));
        scopes.push(json!({"id": scope, "label": label, "meaning": meaning, "metrics": [{
            "id": "implemented-functions", "label": "Functions in C", "unit": "functions",
            "value": count(data.get("matched"), "Scope inventory not scanned"),
            "denominator": count(data.get("functions"), "Scope inventory not scanned"),
            "meaning": "Functions without INCLUDE_ASM in source (matching build is the project gate)", "provenance": prov}]}));
    }
    panel(scopes, prov, None, None)
}

fn target(task: &Value) -> Value {
    let name = task["target"].as_str().unwrap();
    let (unit, function) = match name.split_once('/') {
        Some((u, f)) => (u, f),
        None => (name, ""),
    };
    let provenance = meta(QUEUE_SOURCE, text(task.get("heartbeat"), 1000), None, &[], None);
    let mut evidence = vec![];
    let zero = |k: &str| task.get(k).and_then(Value::as_f64) == Some(0.0);
    if zero("best") || zero("score") {
        evidence.push(json!({"id": opaque_s(&[name, "candidate"]), "level": "candidate", "result": "passed", "target_id": tid(name),
                             "provenance": meta(QUEUE_SOURCE, None, None, &["Comparator result recorded by a worker"], None)}));
    }
    if str_of(task, "status") == Some("integrated") && task.get("commit").map_or(false, truthy) {
        let commit = py_str(&task["commit"]);
        evidence.push(json!({"id": opaque_s(&[name, "integration", &commit]), "level": "integration", "result": "passed", "target_id": tid(name), "commit": task["commit"],
                             "provenance": meta(QUEUE_SOURCE, None, None, &["Queue integration record; commit ancestry not rechecked"], None)}));
    }
    let mut wf = json!({"state": workflow_state(str_of(task, "status"))});
    if task.get("owner").map_or(false, truthy) {
        wf["owner"] = task["owner"].clone();
    }
    if let Some(stage) = task.get("phase").and_then(|p| p.get("stage")).filter(|s| truthy(s)) {
        wf["phase"] = stage.clone();
    }
    let latest = task.get("latest").filter(|v| !v.is_null()).or_else(|| task.get("score"));
    json!({"id": tid(name), "name": if function.is_empty() { name } else { function }, "source_unit": if unit.is_empty() { Value::Null } else { json!(unit) },
           "source": {"state": "unknown", "provenance": meta(QUEUE_SOURCE, None, None, &["Queue records workflow, not current source state"], None)},
           "workflow": wf, "evidence": evidence, "scores": [line_diff(latest, &provenance)]})
}

fn attempt(row: &Value) -> Option<Value> {
    let name = row.get("target")?.as_str()?;
    let k = str_of(row, "kind")?;
    if !["call", "cpu", "summary", "park"].contains(&k) {
        return None;
    }
    let lim: Vec<String> = text(row.get("limitations"), 1000).into_iter().collect();
    let lim_refs: Vec<&str> = lim.iter().map(String::as_str).collect();
    let provenance = meta(QUEUE_SOURCE, text(row.get("time"), 1000), None, &lim_refs, None);
    let diff = score(row.get("diff_after")).map(|s| json!(s));
    let mut out = json!({
        "id": opaque(&[row.get("attempt_id"), Some(&json!(name)), row.get("time"), Some(&json!(k)), row.get("tier"), row.get("model")]),
        "target_id": tid(name), "kind": if k == "park" { "other" } else { k }, "time": text(row.get("time"), 1000),
        "scores": [line_diff(diff.as_ref(), &provenance)], "provenance": provenance,
    });
    for key in ["run_id", "outcome", "model", "tier"] {
        if let Some(t) = text(row.get(key), 1000) {
            out[key] = json!(t);
        }
    }
    if text(row.get("owner"), 1000).is_some() {
        out["worker_id"] = row["owner"].clone();
    }
    out["cost"] = json!({"currency": "USD", "amount": amount(row.get("cost_usd"), "Cost not reported")});
    if row.get("wall_s").map_or(false, |v| !v.is_null()) {
        out["duration_s"] = amount(row.get("wall_s"), "Not recorded");
    }
    for key in ["tokens_in", "tokens_out"] {
        if row.get(key).map_or(false, |v| !v.is_null()) {
            out[key] = count(row.get(key), "Not recorded");
        }
    }
    Some(out)
}

fn attempts_panel(rows: &[Value], total: i64, windowed: bool) -> Value {
    let mut items: Vec<Value> = vec![];
    let mut seen = std::collections::BTreeSet::new();
    for row in rows {
        if let Some(mut rec) = attempt(row) {
            let base = rec["id"].as_str().unwrap().to_string();
            let mut n = 1;
            while seen.contains(rec["id"].as_str().unwrap()) {
                n += 1;
                rec["id"] = json!(format!("{base}-{n}"));
            }
            seen.insert(rec["id"].as_str().unwrap().to_string());
            items.push(rec);
        }
    }
    let mut lim = vec!["Newest 200 attempt records; summaries are not extra calls"];
    if windowed {
        lim.push("Attempt log read through a bounded window");
    }
    let tr = total > items.len() as i64;
    panel(items, meta(QUEUE_SOURCE, None, None, &lim, None), Some(total), Some(tr))
}

fn run_state(s: Option<&str>) -> &'static str {
    match s {
        Some("active") => "active",
        Some("stopped") => "stopped",
        _ => "unknown",
    }
}

fn runs_panel(activity: &Value) -> Value {
    if activity.is_null() {
        return missing("unavailable", "Run activity unreadable", meta0(QUEUE_SOURCE));
    }
    let mut items = vec![];
    for r in activity["daemon_runs"].as_array().into_iter().flatten() {
        items.push(json!({"id": r["run"], "kind": "daemon", "state": run_state(str_of(r, "state")), "started_at": r["first"], "ended_at": null,
                          "target_ids": r["targets"].as_array().unwrap().iter().map(|t| tid(t.as_str().unwrap())).collect::<Vec<_>>(),
                          "provenance": meta(QUEUE_SOURCE, r["last"].as_str().map(str::to_string), None, &["Daemon runs grouped by invocation (R55 session, else owner within 10 min) from attempts"], None)}));
    }
    for r in activity["permuter_runs"].as_array().into_iter().flatten() {
        let ids: Vec<String> = r["results"].as_array().into_iter().flatten().filter(|x| py_str(&x["target"]).contains('/')).map(|x| tid(&py_str(&x["target"]))).collect();
        items.push(json!({"id": py_str(&r["run"]), "kind": "permuter", "state": run_state(str_of(r, "state")), "started_at": r["first"], "ended_at": null, "target_ids": ids,
                          "provenance": meta("try/runs permuter-batch manifests (read-only)", r["last"].as_str().map(str::to_string), None, &["Results from the batch summary file; per-function rows also in attempts"], None)}));
    }
    for r in activity["supervisor_runs"].as_array().into_iter().flatten() {
        let ids: Vec<String> = r["targets"].as_array().into_iter().flatten().filter(|t| t.get("target").map_or(false, truthy)).map(|t| tid(&py_str(&t["target"]))).collect();
        let mut rec = json!({"id": py_str(&r["run"]), "kind": "supervisor", "state": run_state(str_of(r, "state")), "target_ids": ids,
                             "provenance": meta0("try/matching supervisor summaries (read-only)")});
        if let Some(s) = text(r.get("stop"), 1000) {
            rec["stop_reason"] = json!(s);
        }
        items.push(rec);
    }
    panel(items, meta(QUEUE_SOURCE, None, None, &["Latest daemon and supervisor runs only"], None), None, None)
}

fn workers_panel(activity: &Value) -> Value {
    if activity.is_null() {
        return missing("unavailable", "Run activity unreadable", meta0(QUEUE_SOURCE));
    }
    let items: Vec<Value> = activity["workers"]
        .as_array()
        .into_iter()
        .flatten()
        .map(|w| {
            let state = match str_of(w, "state") {
                Some("active") | Some("integrating") => "active",
                Some("stale") => "stale",
                _ => "unknown",
            };
            let mut rec = json!({"id": opaque_s(&["worker", &py_str(&w["target"]), &w.get("owner").map(py_str).unwrap_or("None".into())]), "state": state, "target_id": tid(w["target"].as_str().unwrap()),
                                 "workflow": {"state": workflow_state(str_of(w, "status"))},
                                 "provenance": meta(QUEUE_SOURCE, None, None, &["Heartbeat age does not prove a process stopped"], activity.get("stale_after_s"))});
            if text(w.get("owner"), 1000).is_some() {
                rec["owner"] = w["owner"].clone();
            }
            rec
        })
        .collect();
    panel(items, meta(QUEUE_SOURCE, None, None, &["One worker per claimed queue target"], None), None, None)
}

fn events_panel(events: &[Value]) -> Value {
    let mut items = vec![];
    let mut seen = std::collections::BTreeSet::new();
    for e in events.iter().rev() {
        let id = opaque(&[e.get("target"), e.get("event"), e.get("time"), e.get("commit")]);
        let mut rec = json!({"id": id, "kind": text(e.get("event"), 1000).unwrap_or_else(|| "unknown".into()), "time": text(e.get("time"), 1000),
                             "target_id": tid(e["target"].as_str().unwrap()), "provenance": meta(QUEUE_SOURCE, text(e.get("time"), 1000), None, &[], None)});
        if text(e.get("commit"), 1000).is_some() {
            rec["commit"] = e["commit"].clone();
        }
        if let Some(r) = text(e.get("reason"), 1000) {
            rec["message"] = json!(r);
        }
        if seen.insert(id) {
            items.push(rec);
        }
    }
    panel(items, meta(QUEUE_SOURCE, None, None, &["Newest 100 queue events"], None), None, None)
}

fn evidence_panel() -> Value {
    missing("unsupported", "CVS2 attaches evidence to targets and events, not a separate list", meta0(QUEUE_SOURCE))
}

fn envelope(kind: &str, progress: &Value, panels: Vec<(&str, Value)>, target_id: Option<String>, now: chrono::DateTime<chrono::Utc>) -> Value {
    let caps: Obj = panels.iter().map(|(k, v)| (k.to_string(), v["state"].clone())).collect();
    let pan: Obj = panels.into_iter().map(|(k, v)| (k.to_string(), v)).collect();
    let mut doc = json!({"contract_version": VERSION, "kind": kind, "generated_at": iso(now), "project": project(progress), "capabilities": caps, "panels": pan});
    if let Some(t) = target_id {
        doc["target_id"] = json!(t);
    }
    doc
}

pub fn snapshot(legacy: &Value, now: chrono::DateTime<chrono::Utc>) -> Value {
    let progress = legacy.get("progress").cloned().unwrap_or(Value::Null);
    let tasks: Vec<Value> = legacy["tasks"].as_array().unwrap().iter().map(target).collect();
    let mut attempts: Vec<Value> = legacy["attempts"].as_array().unwrap().clone();
    attempts.reverse();
    let panels = vec![
        ("progress", progress_panel(&progress)),
        ("targets", panel(tasks, meta(QUEUE_SOURCE, None, None, &["Queued targets only, not the whole function inventory"], None), None, None)),
        ("attempts", attempts_panel(&attempts, legacy["attempt_count"].as_i64().unwrap(), legacy["truncated"].as_bool().unwrap_or(false))),
        ("workers", workers_panel(&legacy["activity"])),
        ("runs", runs_panel(&legacy["activity"])),
        ("events", events_panel(legacy["events"].as_array().unwrap())),
        ("evidence", evidence_panel()),
    ];
    envelope("snapshot", &progress, panels, None, now)
}

pub fn detail(legacy: &Value, task: Option<&Value>, progress: &Value, now: chrono::DateTime<chrono::Utc>) -> Value {
    let name = legacy["target"].as_str().unwrap();
    let mut base = task.cloned().unwrap_or_else(|| json!({"target": name, "status": legacy["status"]}));
    for k in ["best", "latest", "commit"] {
        base[k] = legacy[k].clone();
    }
    if base.get("target").is_none() {
        base["target"] = json!(name);
    }
    let rows: Vec<Value> = legacy["timeline"].as_array().unwrap().iter().map(|r| {
        let mut r = r.clone();
        r["target"] = json!(name);
        r
    }).collect();
    let mut history: Vec<Value> = legacy["commits"].as_array().into_iter().flatten().map(|c| json!({"target": name, "event": c["event"], "time": c["time"], "commit": c["commit"]})).collect();
    history.extend(legacy["reasons"].as_array().into_iter().flatten().map(|r| json!({"target": name, "event": r["event"], "time": r["time"], "reason": r["reason"]})));
    history.sort_by(|a, b| str_of(b, "time").unwrap_or("").cmp(str_of(a, "time").unwrap_or("")));
    let panels = vec![
        ("targets", panel(vec![target(&base)], meta0(QUEUE_SOURCE), None, None)),
        ("attempts", attempts_panel(&rows, rows.len() as i64, legacy["log_windowed"].as_bool().unwrap_or(false))),
        ("events", events_panel(&history)),
        ("evidence", evidence_panel()),
    ];
    envelope("target_detail", progress, panels, Some(tid(name)), now)
}
