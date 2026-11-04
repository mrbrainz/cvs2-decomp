//! tools/match_telemetry.py aggregate() and tools/match_runs.py activity(), ported to Value.
use crate::util::*;
use chrono::{DateTime, Utc};
use serde_json::{json, Value};
use std::collections::{BTreeMap, BTreeSet};

#[derive(Default)]
struct Sum {
    i: i64,
    f: f64,
    float: bool,
}
impl Sum {
    fn add(&mut self, v: &Value) {
        match v {
            Value::Number(n) if n.is_i64() => self.i += n.as_i64().unwrap(),
            Value::Number(n) => {
                self.float = true;
                self.f += n.as_f64().unwrap_or(0.0)
            }
            _ => {}
        }
    }
    fn value(&self) -> Value {
        if self.float {
            json_f(self.i as f64 + self.f)
        } else {
            json!(self.i)
        }
    }
}

/// match_telemetry.aggregate -> (tiers, coverage)
pub fn aggregate(rows: &[&Value]) -> (Value, Value) {
    let mut linked_runs: BTreeSet<Option<String>> = BTreeSet::new();
    let mut linked_targets: BTreeSet<(Option<String>, Option<String>)> = BTreeSet::new();
    let s = |r: &Value, k: &str| r.get(k).and_then(Value::as_str).map(str::to_string);
    for r in rows {
        if counted(kind(r)) {
            linked_runs.insert(s(r, "run_id"));
            linked_targets.insert((s(r, "tier"), s(r, "target")));
        }
    }
    struct Stat {
        attempts: i64,
        matches: i64,
        cost: f64,
        unknown_cost: i64,
        tin: Sum,
        tout: Sum,
        unknown_tokens: i64,
        targets: BTreeSet<Option<String>>,
        matched_targets: BTreeSet<Option<String>>,
        summaries: i64,
        summary_matches: i64,
        incomplete: i64,
    }
    let (mut records, mut legacy, mut incomplete, mut unlinked) = (rows.len() as i64, 0i64, 0i64, 0i64);
    let mut order: Vec<String> = vec![];
    let mut tiers: BTreeMap<String, Stat> = BTreeMap::new();
    for r in rows {
        let k = kind(r);
        if r.get("kind").is_none() {
            legacy += 1;
        }
        if k.is_none() {
            incomplete += 1;
        }
        if matches!(k, Some("park") | Some("result")) {
            continue;
        }
        let tier = match r.get("tier") {
            None | Some(Value::Null) => "unknown".to_string(),
            Some(Value::String(t)) if t.is_empty() => "unknown".to_string(),
            Some(Value::Number(n)) if n.as_f64() == Some(0.0) => "unknown".to_string(),
            Some(Value::Bool(false)) => "unknown".to_string(),
            Some(v) => py_str(v),
        };
        if !tiers.contains_key(&tier) {
            order.push(tier.clone());
        }
        let stat = tiers.entry(tier).or_insert_with(|| Stat {
            attempts: 0,
            matches: 0,
            cost: 0.0,
            unknown_cost: 0,
            tin: Sum::default(),
            tout: Sum::default(),
            unknown_tokens: 0,
            targets: BTreeSet::new(),
            matched_targets: BTreeSet::new(),
            summaries: 0,
            summary_matches: 0,
            incomplete: 0,
        });
        let Some(k) = k else {
            stat.incomplete += 1;
            continue;
        };
        if k == "summary" {
            stat.summaries += 1;
            stat.summary_matches += matched(r) as i64;
            let run = s(r, "run_id").filter(|x| !x.is_empty());
            let linked = match &run {
                Some(run) => linked_runs.contains(&Some(run.clone())),
                None => linked_targets.contains(&(s(r, "tier"), s(r, "target"))),
            };
            if !linked {
                unlinked += 1;
            }
            continue;
        }
        stat.attempts += 1;
        stat.matches += matched(r) as i64;
        stat.targets.insert(s(r, "target"));
        if matched(r) {
            stat.matched_targets.insert(s(r, "target"));
        }
        if known(r.get("cost_usd")) {
            stat.cost += num(r.get("cost_usd")).unwrap();
        } else {
            stat.unknown_cost += 1;
        }
        if known(r.get("tokens_in")) && known(r.get("tokens_out")) {
            stat.tin.add(&r["tokens_in"]);
            stat.tout.add(&r["tokens_out"]);
        } else {
            stat.unknown_tokens += 1;
        }
    }
    let mut out = crate::util::obj();
    for t in order {
        let st = &tiers[&t];
        let rate = |a: i64, b: usize| if b > 0 { json_f(a as f64 / b as f64) } else { Value::Null };
        out.insert(
            t,
            json!({
                "attempts": st.attempts, "matches": st.matches, "cost_usd": json_f(round_to(st.cost, 6)),
                "unknown_cost": st.unknown_cost, "tokens_in": st.tin.value(), "tokens_out": st.tout.value(),
                "unknown_tokens": st.unknown_tokens, "targets": st.targets.len(), "matched_targets": st.matched_targets.len(),
                "summaries": st.summaries, "summary_matches": st.summary_matches, "incomplete": st.incomplete,
                "match_rate": if st.attempts > 0 { json_f(st.matches as f64 / st.attempts as f64) } else { Value::Null },
                "target_match_rate": rate(st.matched_targets.len() as i64, st.targets.len()),
            }),
        );
    }
    let _ = &mut records;
    (
        Value::Object(out),
        json!({"records": records, "legacy": legacy, "incomplete": incomplete, "unlinked_summaries": unlinked}),
    )
}

// ---- match_runs ------------------------------------------------------------------------------

pub const STALE: f64 = 120.0;
pub const ACTIVE: [&str; 4] = ["claimed", "running", "integrating", "verified"];
const GATES: [&str; 4] = ["claimed", "submitted", "verified", "integrated"];

pub fn clean_phase(v: Option<&Value>) -> Value {
    let Some(Value::Object(o)) = v else { return Value::Null };
    let Some(stage) = o.get("stage").and_then(Value::as_str) else { return Value::Null };
    if !["tier0", "model", "build-gates", "committing"].contains(&stage) {
        return Value::Null;
    }
    let mut out = crate::util::obj();
    out.insert("stage".into(), json!(stage));
    if stage == "model" {
        let ok = regex::Regex::new(r"^[a-zA-Z0-9_.-]{1,64}$").unwrap();
        for key in ["tier", "model"] {
            match o.get(key).and_then(Value::as_str) {
                Some(s) if ok.is_match(s) => out.insert(key.into(), json!(s)),
                _ => return Value::Null,
            };
        }
        for key in ["attempt", "total"] {
            match o.get(key) {
                Some(Value::Number(n)) if n.is_i64() && (1..=10000).contains(&n.as_i64().unwrap()) => out.insert(key.into(), o[key].clone()),
                _ => return Value::Null,
            };
        }
        if out["attempt"].as_i64() > out["total"].as_i64() {
            return Value::Null;
        }
    }
    Value::Object(out)
}

fn hist(t: &Value) -> Vec<&Value> {
    t.get("history").and_then(Value::as_array).map(|a| a.iter().collect()).unwrap_or_default()
}

pub fn workers(tasks: &[Value], now: DateTime<Utc>) -> Vec<Value> {
    let mut out = vec![];
    for t in tasks {
        let status = str_of(t, "status").unwrap_or("");
        if !ACTIVE.contains(&status) {
            continue;
        }
        let h = hist(t);
        let claimed = h.iter().rev().find(|x| str_of(x, "event") == Some("claimed")).and_then(|x| x.get("time"));
        let started = parse_time(claimed);
        let beat = parse_time(t.get("heartbeat"));
        let age = beat.map(|b| (now - b).num_microseconds().unwrap_or(0) as f64 / 1e6);
        let state = if status == "integrating" || status == "verified" {
            "integrating"
        } else if age.is_none() {
            "unknown"
        } else if age.unwrap() > STALE {
            "stale"
        } else {
            "active"
        };
        let last = h.iter().rev().find(|x| str_of(x, "event") != Some("claimed"));
        out.push(json!({
            "target": t["target"], "owner": t.get("owner").cloned().unwrap_or(Value::Null), "status": status, "state": state,
            "elapsed_s": started.map(|s| json!(((now - s).num_microseconds().unwrap_or(0) as f64 / 1e6).round() as i64)).unwrap_or(Value::Null),
            "heartbeat_age_s": age.map(|a| json!(a.round() as i64)).unwrap_or(Value::Null),
            "last_event": last.and_then(|l| l.get("event")).cloned().unwrap_or(Value::Null),
            "result": t.get("result").cloned().unwrap_or(Value::Null),
            "phase": clean_phase(t.get("phase")),
        }));
    }
    out
}

fn invocation_keys(rows: &[&Value]) -> BTreeMap<String, String> {
    let mut keys = BTreeMap::new();
    let mut last: BTreeMap<Option<String>, (String, String)> = BTreeMap::new();
    let mut sorted: Vec<&&Value> = rows.iter().filter(|r| r.get("run_id").map_or(false, truthy)).collect();
    sorted.sort_by(|a, b| str_of(a, "time").unwrap_or("").cmp(str_of(b, "time").unwrap_or("")));
    for r in sorted {
        let rid = py_str(&r["run_id"]);
        let owner = str_of(r, "owner").map(str::to_string);
        let t = str_of(r, "time").unwrap_or("").to_string();
        if !keys.contains_key(&rid) {
            let prev = last.get(&owner);
            let gap = prev.and_then(|(_, pt)| {
                let a = parse_iso(&t, false)?;
                let b = parse_iso(pt, false)?;
                Some((a - b).num_microseconds().unwrap_or(0) as f64 / 1e6)
            });
            let session = r.get("session").filter(|v| truthy(v)).map(py_str);
            let key = session.unwrap_or_else(|| match (prev, gap) {
                (Some((pk, _)), Some(g)) if g <= 600.0 => pk.clone(),
                _ => rid.clone(),
            });
            keys.insert(rid.clone(), key);
        }
        if !r.get("session").map_or(false, truthy) {
            last.insert(owner, (keys[&rid].clone(), t));
        }
    }
    keys
}

pub fn truthy(v: &Value) -> bool {
    match v {
        Value::Null => false,
        Value::Bool(b) => *b,
        Value::Number(n) => n.as_f64() != Some(0.0),
        Value::String(s) => !s.is_empty(),
        Value::Array(a) => !a.is_empty(),
        Value::Object(o) => !o.is_empty(),
    }
}

pub fn daemon_runs(rows: &[&Value]) -> Vec<Value> {
    struct X {
        run: String,
        owner: Value,
        first: Option<String>,
        last: Option<String>,
        targets: BTreeSet<String>,
        tiers: BTreeSet<String>,
        models: BTreeSet<String>,
        run_ids: BTreeSet<String>,
        last_outcome: Value,
        parked: Value,
        cost: f64,
        known_cost: i64,
        unknown_cost: i64,
        matched: BTreeSet<Option<String>>,
    }
    let keys = invocation_keys(rows);
    let mut runs: Vec<X> = vec![];
    let mut index: BTreeMap<String, usize> = BTreeMap::new();
    for r in rows {
        let Some(rid) = r.get("run_id").filter(|v| truthy(v)).map(py_str) else { continue };
        if !matches!(kind(r), Some("call") | Some("cpu") | Some("summary") | Some("park")) || str_of(r, "tier") == Some("permuter") {
            continue;
        }
        let key = keys.get(&rid).cloned().unwrap_or_else(|| rid.clone());
        let time = str_of(r, "time").map(str::to_string);
        let i = *index.entry(key.clone()).or_insert_with(|| {
            runs.push(X {
                run: key.clone(),
                owner: r.get("owner").cloned().unwrap_or(Value::Null),
                first: time.clone(),
                last: time.clone(),
                targets: BTreeSet::new(),
                tiers: BTreeSet::new(),
                models: BTreeSet::new(),
                run_ids: BTreeSet::new(),
                last_outcome: Value::Null,
                parked: Value::Null,
                cost: 0.0,
                known_cost: 0,
                unknown_cost: 0,
                matched: BTreeSet::new(),
            });
            runs.len() - 1
        });
        let x = &mut runs[i];
        // min(x.first or t or '', t or x.first or '')
        let t = time.clone().unwrap_or_default();
        let f = x.first.clone().unwrap_or_default();
        let a = if f.is_empty() { t.clone() } else { f.clone() };
        let b = if t.is_empty() { f.clone() } else { t.clone() };
        x.first = Some(a.min(b));
        x.last = Some(x.last.clone().unwrap_or_default().max(t));
        x.run_ids.insert(rid);
        if let Some(tg) = str_of(r, "target") {
            x.targets.insert(tg.to_string());
        }
        if matches!(kind(r), Some("call") | Some("cpu")) {
            if known(r.get("cost_usd")) {
                x.cost += num(r.get("cost_usd")).unwrap();
                x.known_cost += 1;
            } else {
                x.unknown_cost += 1;
            }
            if matched(r) {
                x.matched.insert(str_of(r, "target").map(str::to_string));
            }
        }
        if r.get("tier").map_or(false, truthy) {
            x.tiers.insert(py_str(&r["tier"]));
        }
        if r.get("model").map_or(false, truthy) {
            x.models.insert(py_str(&r["model"]));
        }
        x.last_outcome = r.get("outcome").cloned().unwrap_or(Value::Null);
        if kind(r) == Some("park") {
            x.parked = r.get("limitations").map(redact).unwrap_or(Value::Null);
        }
    }
    runs.sort_by(|a, b| b.last.clone().unwrap_or_default().cmp(&a.last.clone().unwrap_or_default()));
    runs.truncate(20);
    runs.into_iter()
        .map(|x| {
            json!({
                "run": x.run, "kind": "daemon", "owner": x.owner, "first": x.first, "last": x.last,
                "targets": x.targets, "tiers": x.tiers, "models": x.models, "run_ids": x.run_ids,
                "last_outcome": x.last_outcome, "parked": x.parked, "state": "unknown", "stop": Value::Null,
                "cost_usd": json_f(round_to(x.cost, 6)), "known_cost": x.known_cost, "unknown_cost": x.unknown_cost,
                "candidate_matches": x.matched.len(),
            })
        })
        .collect()
}

pub fn parked(rows: &[&Value]) -> Vec<Value> {
    let mut out: Vec<(Option<String>, Value)> = vec![];
    for r in rows {
        let t = str_of(r, "target").map(str::to_string);
        if kind(r) == Some("park") {
            let v = json!({"target": t, "time": r.get("time").cloned().unwrap_or(Value::Null),
                           "reason": r.get("limitations").map(redact).unwrap_or(Value::Null)});
            if let Some(p) = out.iter_mut().find(|(k, _)| *k == t) {
                p.1 = v;
            } else {
                out.push((t, v));
            }
        } else if matched(r) {
            out.retain(|(k, _)| *k != t);
        }
    }
    let mut vals: Vec<Value> = out.into_iter().map(|(_, v)| v).collect();
    vals.sort_by(|a, b| str_of(b, "time").unwrap_or("").cmp(str_of(a, "time").unwrap_or("")));
    vals
}

pub fn gates(history: &[&Value]) -> Vec<Value> {
    let start = history.iter().rposition(|h| str_of(h, "event") == Some("claimed")).unwrap_or(0);
    let mut seen: BTreeMap<&str, Value> = BTreeMap::new();
    for h in &history[start..] {
        let e = match str_of(h, "event") {
            Some("hand-integrated") => "integrated",
            Some(e) => e,
            None => continue,
        };
        if GATES.contains(&e) && !seen.contains_key(e) {
            seen.insert(e, json!({"stage": e, "time": h.get("time").cloned().unwrap_or(Value::Null), "commit": h.get("commit").cloned().unwrap_or(Value::Null)}));
        }
    }
    GATES.iter().map(|g| seen.get(g).cloned().unwrap_or(json!({"stage": g, "time": null, "commit": null}))).collect()
}

pub fn cycles(history: &[&Value]) -> usize {
    history.iter().filter(|h| str_of(h, "event") == Some("claimed")).count()
}

/// permute-batch runs from the runs table (match_runs.permuter_runs). Process liveness uses kill(pid, 0).
pub fn permuter_runs(store: &crate::db::Store, limit: i64) -> Vec<Value> {
    let rows = crate::db::runs_list(store, Some("permuter-batch"), limit).unwrap_or_default();
    rows.into_iter()
        .map(|row| {
            let m = row.get("summary").filter(|v| v.is_object()).cloned().unwrap_or(json!({}));
            let settings = row.get("settings").filter(|v| truthy(v)).cloned().or_else(|| m.get("settings").filter(|v| truthy(v)).cloned()).unwrap_or(json!({}));
            let status = row.get("status").filter(|v| truthy(v)).cloned().or_else(|| m.get("status").cloned()).unwrap_or(Value::Null);
            let alive: Option<bool> = row.get("pid").and_then(Value::as_i64).and_then(pid_alive);
            let st = status.as_str();
            let state = if st == Some("running") {
                match alive {
                    Some(true) => "active",
                    None => "unknown",
                    Some(false) => "stopped",
                }
            } else if matches!(st, Some("completed") | Some("failed") | Some("interrupted")) {
                "stopped"
            } else {
                "unknown"
            };
            let results: Option<Vec<Value>> = m.get("results").and_then(Value::as_array).map(|a| {
                a.iter()
                    .filter_map(Value::as_str)
                    .filter(|l| !l.trim().is_empty())
                    .map(|l| {
                        let w: Vec<&str> = l.split_whitespace().collect();
                        json!({"target": w[0], "result": w.get(1).copied().unwrap_or("unknown")})
                    })
                    .collect()
            });
            let n = results.as_ref().map(|r| json!(r.len())).unwrap_or(Value::Null);
            let matches = results.as_ref().map(|r| json!(r.iter().filter(|x| x["result"] == "MATCH").count())).unwrap_or(Value::Null);
            let tail: Vec<Value> = results.clone().unwrap_or_default();
            let tail = tail[tail.len().saturating_sub(12)..].to_vec();
            let last = m.get("updated").filter(|v| truthy(v)).cloned().or_else(|| row.get("finished_at").cloned()).unwrap_or(Value::Null);
            json!({"run": row["run_id"], "kind": "permuter", "state": state, "status": status, "first": row["started_at"],
                   "last": last, "total": settings.get("total").cloned().unwrap_or(Value::Null),
                   "started": n.clone(), "finished": n, "matches": matches,
                   "time_s": settings.get("time").cloned().unwrap_or(Value::Null), "results": tail})
        })
        .collect()
}

fn pid_alive(pid: i64) -> Option<bool> {
    // os.kill(pid, 0): alive / ProcessLookupError => dead / other OSError => unknown.
    let out = std::process::Command::new("kill").args(["-0", &pid.to_string()]).stderr(std::process::Stdio::piped()).output().ok()?;
    if out.status.success() {
        return Some(true);
    }
    let err = String::from_utf8_lossy(&out.stderr);
    if err.contains("No such process") {
        Some(false)
    } else {
        None
    }
}

fn supervisor_runs(root: &std::path::Path, limit: usize, now: DateTime<Utc>) -> Vec<Value> {
    let base = root.join("try/matching/supervisor");
    let re = regex::Regex::new(r"^\d{8}-\d{6}(?:-\d+)?$").unwrap();
    let Ok(rd) = std::fs::read_dir(&base) else { return vec![] };
    let mut dirs: Vec<_> = rd.filter_map(Result::ok).filter(|d| d.path().is_dir() && re.is_match(&d.file_name().to_string_lossy())).collect();
    dirs.sort_by_key(|d| std::cmp::Reverse(d.file_name()));
    dirs.truncate(limit);
    dirs.iter().map(|d| read_run(&d.path(), &d.file_name().to_string_lossy(), now)).collect()
}

fn read_run(dir: &std::path::Path, name: &str, now: DateTime<Utc>) -> Value {
    let mut run = json!({"run": name, "kind": "supervisor", "state": "unknown", "stop": null, "seconds": null, "accepted": null,
                         "targets": [], "models": [], "tokens": null, "log_age_s": null, "record": "none"});
    let log = dir.join("supervisor.log");
    if let Ok(bytes) = std::fs::read(&log) {
        let tail = &bytes[bytes.len().saturating_sub(4096)..];
        let tail = String::from_utf8_lossy(tail);
        let done = tail.lines().rev().find(|l| l.contains(" done: "));
        if let Ok(m) = std::fs::metadata(&log).and_then(|m| m.modified()) {
            let age = now.timestamp_micros() as f64 / 1e6 - m.duration_since(std::time::UNIX_EPOCH).map(|d| d.as_secs_f64()).unwrap_or(0.0);
            run["log_age_s"] = json!(age.round() as i64);
        }
        if let Some(d) = done {
            let stop = d.rsplit("stop: ").next().unwrap_or("").split("; logs ").next().unwrap_or("");
            run["state"] = json!("stopped");
            run["record"] = json!("log");
            run["stop"] = json!(redact_str(stop));
        }
    }
    if let Ok(text) = std::fs::read_to_string(dir.join("summary.json")) {
        if let Ok(s) = serde_json::from_str::<Value>(&text) {
            if s.is_object() {
                run["state"] = json!("stopped");
                run["record"] = json!("summary");
                run["stop"] = match s.get("stop").filter(|v| truthy(v)) {
                    Some(v) => redact(v),
                    None => json!("rounds complete"),
                };
                run["seconds"] = s.get("seconds").cloned().unwrap_or(Value::Null);
                run["accepted"] = json!(s.get("accepted").and_then(Value::as_array).map_or(0, Vec::len));
                run["targets"] = Value::Array(
                    s.get("targets").and_then(Value::as_array).map(|a| {
                        a.iter().map(|t| json!({"target": t.get("target").cloned().unwrap_or(Value::Null), "result": t.get("result").cloned().unwrap_or(Value::Null),
                                               "model": t.get("model").cloned().unwrap_or(Value::Null),
                                               "summary": t.get("summary").map(redact).unwrap_or(Value::Null)})).collect()
                    }).unwrap_or_default(),
                );
                let models: BTreeSet<String> = s.get("processes").and_then(Value::as_array).map(|a| {
                    a.iter().map(|p| py_str(p.get("worker_model").filter(|v| truthy(v)).or_else(|| p.get("model")).unwrap_or(&Value::Null))).collect()
                }).unwrap_or_default();
                run["models"] = json!(models);
                run["tokens"] = if s.get("codex_usage_complete").map_or(false, truthy) { s.get("codex_reported_tokens").cloned().unwrap_or(Value::Null) } else { Value::Null };
            }
        }
    }
    if run["state"] == "unknown" && run["log_age_s"].as_i64().map_or(false, |a| (a as f64) <= STALE) {
        run["state"] = json!("active");
    }
    run
}

pub fn activity(store: &crate::db::Store, root: &std::path::Path, tasks: &[Value], rows: &[&Value], now: DateTime<Utc>) -> Value {
    let w = workers(tasks, now);
    json!({"state": if w.is_empty() { "idle" } else { "active" }, "workers": w, "supervisor_runs": supervisor_runs(root, 20, now),
           "daemon_runs": daemon_runs(rows), "permuter_runs": permuter_runs(store, 10), "parked": parked(rows), "stale_after_s": STALE})
}
