//! /api/status snapshot, /api/target detail, hand-match report (match_dashboard_cvs2.py,
//! hand_matches.py). Read only.
use crate::db::{self, Store};
use crate::progress;
use crate::telemetry::{self, ACTIVE};
use crate::util::*;
use chrono::{DateTime, Utc};
use regex::Regex;
use serde_json::{json, Value};
use std::collections::{BTreeMap, BTreeSet};
use std::path::Path;

const ATTEMPT_KEYS: [&str; 15] = [
    "time", "target", "owner", "tier", "model", "tokens_in", "tokens_out", "cost_usd", "wall_s", "diff_before", "diff_after",
    "outcome", "limitations", "run_id", "attempt_id",
];
const HISTORY_LIMIT: usize = 50;

pub struct Ctx<'a> {
    pub root: &'a Path,
    pub store: Store,
    pub now: DateTime<Utc>,
}

impl<'a> Ctx<'a> {
    pub fn new(root: &'a Path) -> Ctx<'a> {
        Ctx { root, store: Store::new(root), now: Utc::now() }
    }
}

fn clean_task(target: &str, task: &Value, now: DateTime<Utc>) -> Option<Value> {
    let o = task.as_object()?;
    let history: Vec<&Value> = o.get("history").and_then(Value::as_array).map(|a| a.iter().filter(|h| h.is_object()).collect()).unwrap_or_default();
    let total = history.len();
    let hist: Vec<Value> = history[total.saturating_sub(HISTORY_LIMIT)..]
        .iter()
        .map(|h| {
            let mut m = obj();
            for k in ["event", "time", "owner", "reason", "commit"] {
                if let Some(v) = h.get(k) {
                    m.insert(k.into(), redact(&plain(v)));
                }
            }
            Value::Object(m)
        })
        .collect();
    let st = o.get("status").and_then(Value::as_str).filter(|s| !s.is_empty()).unwrap_or("unknown");
    let t = |k: &str| o.get(k).and_then(Value::as_str).map(|s| json!(s)).unwrap_or(Value::Null);
    Some(json!({
        "target": target, "status": st, "owner": t("owner"), "result": o.get("result").map(plain).unwrap_or(Value::Null),
        "heartbeat": t("heartbeat"), "commit": t("commit"), "phase": telemetry::clean_phase(o.get("phase")),
        "heartbeat_age": age(o.get("heartbeat"), now).map(json_f).unwrap_or(Value::Null),
        "history_total": total, "history": hist,
    }))
}

fn score_v(v: Option<&Value>) -> Value {
    score(v).map(|s| json!(s)).unwrap_or(Value::Null)
}

fn target_index(rows: &[&Value]) -> BTreeMap<String, Value> {
    struct T {
        best: Option<i64>,
        latest: Option<i64>,
        tiers: BTreeSet<String>,
        attempts: i64,
    }
    let mut out: BTreeMap<String, T> = BTreeMap::new();
    for row in rows {
        let k = kind(row);
        let value = score(row.get("diff_after"));
        let tgt = row.get("target").and_then(Value::as_str).filter(|s| !s.is_empty());
        if !matches!(k, Some("call") | Some("cpu") | Some("summary")) || tgt.is_none() {
            continue;
        }
        let t = out.entry(tgt.unwrap().to_string()).or_insert(T { best: None, latest: None, tiers: BTreeSet::new(), attempts: 0 });
        t.attempts += (k != Some("summary")) as i64;
        if row.get("tier").map_or(false, telemetry::truthy) {
            t.tiers.insert(py_str(&row["tier"]));
        }
        if let Some(v) = value {
            t.latest = Some(v);
            t.best = Some(t.best.map_or(v, |b| b.min(v)));
        }
    }
    out.into_iter()
        .map(|(k, t)| (k, json!({"best": t.best, "latest": t.latest, "tiers": t.tiers, "attempts": t.attempts})))
        .collect()
}

/// Window of attempts exactly as LogCache keeps it: the last ATTEMPT_WINDOW rows.
pub fn windowed_attempts(store: &Store) -> (Vec<Value>, bool) {
    let mut rows = db::attempts(store).unwrap_or_default();
    let truncated = rows.len() > db::ATTEMPT_WINDOW;
    if truncated {
        rows.drain(..rows.len() - db::ATTEMPT_WINDOW);
    }
    (rows, truncated)
}

fn ladder_matches(store: &Store) -> Vec<Value> {
    let mut out = vec![];
    for (target, rec) in db::ladder_load(store, None).unwrap_or_default() {
        let Some(done) = rec.get("integrated").filter(|v| v.is_object()) else { continue };
        let Some(commit) = done.get("commit").and_then(Value::as_str) else { continue };
        let tiers = rec.get("tiers").filter(|v| v.is_object()).cloned().unwrap_or(json!({}));
        let tier = tiers.as_object().and_then(|m| m.iter().find(|(_, t)| t.is_object() && t.get("score").and_then(Value::as_f64) == Some(0.0)).map(|(k, _)| k.clone()));
        let model = tier.as_ref().and_then(|t| tiers[t].get("model")).and_then(Value::as_str).map(str::to_string);
        out.push(json!({"target": target, "commit": commit, "time": done.get("time").and_then(Value::as_str), "tier": tier, "model": model}));
    }
    out
}

fn score_eq0(r: &Value) -> bool {
    score(r.get("diff_after")) == Some(0)
}

fn recent_matches(tasks: &[Value], rows: &[&Value], series: &[Value], ladder: &[Value]) -> Vec<Value> {
    let mut out: Vec<Value> = vec![];
    let mut seen: BTreeSet<(String, Option<String>)> = BTreeSet::new();
    let find_git = |commit: Option<&str>| -> Option<&Value> {
        series.iter().find(|c| {
            let k = c["commit"].as_str().unwrap_or("");
            commit.map_or(false, |cm| !cm.is_empty() && (cm.starts_with(k) || k.starts_with(cm)))
        })
    };
    for task in tasks {
        let target = task["target"].as_str().unwrap();
        let mut integrations: Vec<Value> = task["history"]
            .as_array()
            .into_iter()
            .flatten()
            .filter(|h| matches!(str_of(h, "event"), Some("integrated") | Some("hand-integrated")) && h.get("commit").map_or(false, telemetry::truthy))
            .cloned()
            .collect();
        if integrations.is_empty() && str_of(task, "status") == Some("integrated") && task.get("commit").map_or(false, |c| c.is_string() && telemetry::truthy(c)) {
            integrations = vec![json!({"commit": task["commit"], "time": null})];
        }
        if integrations.is_empty() && task.get("result").and_then(Value::as_str) == Some("MATCH") && matches!(str_of(task, "status"), Some("submitted") | Some("verified") | Some("integrating")) {
            integrations = vec![json!({"time": null})];
        }
        for event in integrations {
            let commit = event.get("commit").and_then(Value::as_str).map(str::to_string);
            let key = (target.to_string(), commit.clone());
            if !seen.insert(key) {
                continue;
            }
            let git = find_git(commit.as_deref());
            let mut timestamp: Option<String> = event.get("time").and_then(Value::as_str).filter(|s| !s.is_empty()).map(str::to_string);
            if timestamp.is_none() {
                timestamp = git.and_then(|g| g["time"].as_str()).map(str::to_string);
            }
            let evidence: Vec<&&Value> = rows
                .iter()
                .filter(|r| {
                    str_of(r, "target") == Some(target)
                        && counted(kind(r))
                        && score_eq0(r)
                        && (timestamp.is_none() || !r.get("time").map_or(false, telemetry::truthy) || str_of(r, "time").unwrap_or("") <= timestamp.as_deref().unwrap())
                })
                .collect();
            let attempt = evidence.last().map(|r| (**r).clone()).unwrap_or(json!({}));
            let mut cost = attempt.get("cost_usd").cloned().unwrap_or(Value::Null);
            if attempt.get("run_id").map_or(false, telemetry::truthy) {
                let costs: Vec<Option<&Value>> = rows
                    .iter()
                    .filter(|r| r.get("run_id") == attempt.get("run_id") && str_of(r, "target") == Some(target) && counted(kind(r)))
                    .map(|r| r.get("cost_usd"))
                    .collect();
                cost = if costs.iter().all(|c| known(*c)) { json_f(costs.iter().map(|c| num(*c).unwrap()).sum()) } else { Value::Null };
                if costs.iter().all(|c| known(*c)) && costs.iter().all(|c| c.unwrap().is_i64()) {
                    cost = json!(costs.iter().map(|c| c.unwrap().as_i64().unwrap()).sum::<i64>());
                }
            }
            out.push(json!({
                "target": target, "state": if commit.is_some() { "committed" } else { "candidate MATCH" },
                "commit": commit, "time": timestamp.map(Value::String).or_else(|| attempt.get("time").cloned()).unwrap_or(Value::Null),
                "tier": attempt.get("tier").cloned().unwrap_or(Value::Null), "model": attempt.get("model").cloned().unwrap_or(Value::Null),
                "cost_usd": cost, "git_recorded": git.is_some(),
            }));
        }
    }
    for m in ladder {
        let commit = m["commit"].as_str().unwrap();
        let key = (m["target"].as_str().unwrap().to_string(), Some(commit.to_string()));
        if seen.contains(&key) {
            continue;
        }
        seen.insert(key);
        let git = series.iter().find(|c| {
            let k = c["commit"].as_str().unwrap_or("");
            commit.starts_with(k) || k.starts_with(commit)
        });
        out.push(json!({
            "target": m["target"], "state": "committed", "commit": commit,
            "time": git.and_then(|g| g["time"].as_str().filter(|s| !s.is_empty())).map(|s| json!(s)).unwrap_or(m["time"].clone()),
            "tier": if m["tier"].is_null() { json!("ladder") } else { m["tier"].clone() }, "model": m["model"],
            "cost_usd": null, "git_recorded": git.is_some(),
        }));
    }
    out.sort_by(|a, b| str_of(b, "time").unwrap_or("").cmp(str_of(a, "time").unwrap_or("")));
    out.truncate(20);
    out
}

fn usage(records: &[&&Value]) -> (Value, i64, i64) {
    let known_costs: Vec<f64> = records.iter().filter(|r| known(r.get("cost_usd"))).map(|r| num(r.get("cost_usd")).unwrap()).collect();
    let n = known_costs.len() as i64;
    (json_f(known_costs.iter().sum()), n, records.len() as i64 - n)
}

fn now_panel(tasks: &[Value], rows: &[&Value], activity: &Value) -> Value {
    let mut cards = vec![];
    for w in activity["workers"].as_array().into_iter().flatten() {
        let task = tasks.iter().find(|t| t["target"] == w["target"]).unwrap();
        let claimed = task["history"].as_array().unwrap().iter().rev().find(|h| str_of(h, "event") == Some("claimed")).and_then(|h| h.get("time")).and_then(Value::as_str).map(str::to_string);
        let records: Vec<&&Value> = rows
            .iter()
            .filter(|r| {
                str_of(r, "target") == w["target"].as_str()
                    && claimed.as_ref().map_or(true, |c| str_of(r, "time").unwrap_or("") >= c.as_str())
                    && counted(kind(r))
            })
            .collect();
        let diffs: Vec<i64> = records.iter().filter_map(|r| score(r.get("diff_after"))).collect();
        let (cost, known_cost, unknown_cost) = usage(&records);
        let mut card = w.as_object().unwrap().clone();
        card.insert("scores".into(), json!(&diffs[diffs.len().saturating_sub(40)..]));
        card.insert("cost_usd".into(), cost);
        card.insert("known_cost".into(), json!(known_cost));
        card.insert("unknown_cost".into(), json!(unknown_cost));
        cards.push(Value::Object(card));
    }
    let runs = activity["daemon_runs"].as_array().cloned().unwrap_or_default();
    let last = runs.first().map(|latest| {
        let ids: BTreeSet<String> = match latest["run_ids"].as_array().filter(|a| !a.is_empty()) {
            Some(a) => a.iter().filter_map(|v| v.as_str().map(str::to_string)).collect(),
            None => [latest["run"].as_str().unwrap().to_string()].into(),
        };
        let records: Vec<&&Value> = rows.iter().filter(|r| str_of(r, "run_id").map_or(false, |id| ids.contains(id)) && counted(kind(r))).collect();
        let targets: BTreeSet<&str> = latest["targets"].as_array().unwrap().iter().filter_map(Value::as_str).collect();
        let first = latest["first"].as_str().unwrap_or("");
        let committed = tasks
            .iter()
            .filter(|t| targets.contains(t["target"].as_str().unwrap()) && t["history"].as_array().unwrap().iter().any(|h| matches!(str_of(h, "event"), Some("integrated") | Some("hand-integrated")) && str_of(h, "time").unwrap_or("") >= first))
            .count();
        let cand: BTreeSet<&str> = records.iter().filter(|r| score_eq0(r)).filter_map(|r| str_of(r, "target")).collect();
        let (cost, kc, uc) = usage(&records);
        json!({"time": latest["last"], "targets": latest["targets"], "candidate_matches": cand.len(), "committed_matches": committed,
               "cost_usd": cost, "known_cost": kc, "unknown_cost": uc})
    });
    let skipped: BTreeSet<&str> = rows.iter().filter(|r| r.get("limitations").map(|l| py_str(l)).unwrap_or_default().contains("target-only paddub")).filter_map(|r| str_of(r, "target")).collect();
    let mut candidates: Vec<(i64, String)> = tasks
        .iter()
        .filter(|t| {
            let st = str_of(t, "status").unwrap_or("");
            !skipped.contains(t["target"].as_str().unwrap()) && !ACTIVE.contains(&st) && st != "integrated" && st != "excluded"
        })
        .filter_map(|t| {
            let d = t.get("latest").and_then(Value::as_i64).filter(|d| *d != 0).or_else(|| score(t.get("result"))).unwrap_or(0);
            if d > 0 { Some((d, t["target"].as_str().unwrap().to_string())) } else { None }
        })
        .collect();
    candidates.sort();
    json!({"workers": cards, "last_run": last, "candidates": candidates.iter().take(5).map(|(d, t)| json!({"target": t, "diff": d})).collect::<Vec<_>>()})
}

fn hand_matches(root: &Path) -> Option<Value> {
    let text = std::fs::read_to_string(root.join("docs/hand-matches.json")).ok()?;
    let data: Value = serde_json::from_str(&text).ok()?;
    let records = data.get("records")?.as_array()?;
    let fields = ["id", "function", "address", "status", "scope", "tu", "note", "evidence", "date", "commit", "usage", "verification", "provenance"];
    let store = Store::new(root);
    let tasks = db::load_tasks(&store).unwrap_or_default();
    let mut by_fn: BTreeMap<String, Vec<Value>> = BTreeMap::new();
    for (target, task) in &tasks {
        by_fn.entry(target.rsplit('/').next().unwrap().to_string()).or_default().push(json!({"target": target, "status": task.get("status")}));
    }
    let sym_re = Regex::new(r"(?m)^(\w+) = (0x[0-9A-Fa-f]+);").unwrap();
    let mut symbols: BTreeMap<String, u64> = BTreeMap::new();
    if let Ok(t) = std::fs::read_to_string(root.join("config/symbol_addrs.txt")) {
        for m in sym_re.captures_iter(&t) {
            symbols.insert(m[1].to_string(), u64::from_str_radix(&m[2][2..], 16).unwrap_or(0));
        }
    }
    let mut summary = json!({"records": records.len(), "by_status": {}, "by_scope": {}, "src": {}, "scratch": [], "src_conflicts": [],
                             "symbol_conflicts": [], "queue_overlap": [], "unknown_dates": 0, "unverified": 0});
    let mut out_records = vec![];
    for r in records {
        let ev = src_evidence(r, root);
        let bump = |s: &mut Value, group: &str, key: &str| {
            let n = s[group][key].as_i64().unwrap_or(0) + 1;
            s[group][key] = json!(n);
        };
        bump(&mut summary, "by_status", r["status"].as_str().unwrap_or("None"));
        bump(&mut summary, "by_scope", r["scope"].as_str().unwrap_or("None"));
        bump(&mut summary, "src", ev.unwrap_or("None"));
        if r["scope"] == "scratch" {
            summary["scratch"].as_array_mut().unwrap().push(r["id"].clone());
        }
        if r["scope"] == "integrated" && r["status"] == "matched" && ev != Some("defined") {
            summary["src_conflicts"].as_array_mut().unwrap().push(json!({"id": r["id"], "tu": r["tu"], "src": ev}));
        }
        let func = r["function"].as_str().unwrap_or("");
        let addr = r["address"].as_str().and_then(|a| u64::from_str_radix(a.trim_start_matches("0x").trim_start_matches("0X"), 16).ok());
        if let (Some(s), Some(a)) = (symbols.get(func), addr) {
            if *s != a {
                summary["symbol_conflicts"].as_array_mut().unwrap().push(json!({"id": r["id"], "symbol_addrs": format!("{:#x}", s)}));
            }
        }
        if let Some(q) = by_fn.get(func) {
            summary["queue_overlap"].as_array_mut().unwrap().push(json!({"id": r["id"], "queue": q}));
        }
        if r["date"].is_null() {
            summary["unknown_dates"] = json!(summary["unknown_dates"].as_i64().unwrap() + 1);
        }
        if r["verification"] == "legacy-unverified" {
            summary["unverified"] = json!(summary["unverified"].as_i64().unwrap() + 1);
        }
        let mut rec = obj();
        for f in fields {
            rec.insert(f.into(), r.get(f).cloned()?);
        }
        rec.insert("src".into(), ev.map(|e| json!(e)).unwrap_or(Value::Null));
        out_records.push(Value::Object(rec));
    }
    Some(json!({"summary": summary, "records": out_records}))
}

fn src_evidence(r: &Value, root: &Path) -> Option<&'static str> {
    let tu = r["tu"].as_str().filter(|s| !s.is_empty())?;
    let Ok(bytes) = std::fs::read(root.join(tu)) else { return Some("missing") };
    let text = String::from_utf8_lossy(&bytes);
    let f = regex::escape(r["function"].as_str().unwrap_or(""));
    if Regex::new(&format!(r"INCLUDE_ASM\([^)]*\b{f}\b")).map_or(false, |re| re.is_match(&text)) {
        return Some("include_asm");
    }
    if Regex::new(&format!(r"\b{f}\s*\(")).map_or(false, |re| re.is_match(&text)) { Some("defined") } else { Some("missing") }
}

pub fn status_query(query: &BTreeMap<String, String>) -> Option<(String, Option<String>)> {
    let range = query.get("range").cloned().unwrap_or_else(|| "all".into());
    let run = query.get("run").cloned().filter(|s| !s.is_empty());
    let run_ok = |s: &str| s == "legacy" || (s.len() == 32 && s.bytes().all(|b| b.is_ascii_digit() || (b'a'..=b'f').contains(&b)));
    if !(range == "all" || progress::RANGES.contains(&range.as_str())) || run.as_deref().map_or(false, |r| !run_ok(r)) {
        return None;
    }
    Some((range, run))
}

pub fn snapshot(cx: &Ctx, range: &str, run: Option<&str>) -> Value {
    let now = cx.now;
    let mut warnings: Vec<String> = vec![];
    let mut tasks: Vec<Value> = vec![];
    match db::load_tasks(&cx.store) {
        Ok(raw) => {
            let mut bad = 0;
            for (t, task) in &raw {
                match clean_task(t, task, now) {
                    Some(c) => tasks.push(c),
                    None => bad += 1,
                }
            }
            if bad > 0 {
                warnings.push(format!("{bad} malformed queue tasks skipped."));
            }
        }
        Err(_) => warnings.push("Queue unavailable or unreadable; retrying on next refresh.".into()),
    }
    let (raw_rows, truncated) = windowed_attempts(&cx.store);
    if !cx.store.exists() {
        warnings.push("No attempt log available yet.".into());
    }
    let typed: Vec<Value> = raw_rows
        .into_iter()
        .filter(|r| {
            let ok = |k: &str| matches!(r.get(k), None | Some(Value::Null) | Some(Value::String(_)));
            ok("target") && ok("run_id") && ok("time")
        })
        .collect();
    let rows_v: Vec<Value> = typed.iter().map(|r| Value::Object(r.as_object().unwrap().iter().map(|(k, v)| (k.clone(), plain(v))).collect())).collect();
    let rows: Vec<&Value> = rows_v.iter().collect();
    let index = target_index(&rows);
    for t in tasks.iter_mut() {
        let e = index.get(t["target"].as_str().unwrap()).cloned().unwrap_or(json!({"best": null, "latest": null, "tiers": [], "attempts": 0}));
        for (k, v) in e.as_object().unwrap() {
            t[k.as_str()] = v.clone();
        }
        t["score"] = score_v(t.get("result"));
    }
    let (tiers, coverage) = aggregate_json(&rows);
    let attempts: Vec<Value> = rows[rows.len().saturating_sub(200)..]
        .iter()
        .map(|row| {
            let mut m = obj();
            for k in ATTEMPT_KEYS {
                m.insert(k.into(), plain(&redact(row.get(k).unwrap_or(&Value::Null))));
            }
            m.insert("kind".into(), json!(kind(row).unwrap_or("incomplete")));
            Value::Object(m)
        })
        .collect();
    let hand = hand_matches(cx.root);
    if hand.is_none() {
        warnings.push("No readable hand-match records (docs/hand-matches.json).".into());
    }
    let series = progress::commit_series(cx.root);
    let changes = progress::match_changes(cx.root, now);
    let activity = telemetry::activity(&cx.store, cx.root, &tasks, &rows, now);
    let progress_v = json!({
        "project": progress::inventory(cx.root),
        "function_map": progress::function_map(&tasks, cx.root, now),
        "session": progress::session(&rows, &tasks, &series, range, run, now),
        "runs": progress::runs(&rows),
        "headlines": progress::headlines(&rows, &tasks, changes.as_deref(), now),
    });
    let mut events: Vec<Value> = tasks
        .iter()
        .flat_map(|t| {
            t["history"].as_array().unwrap().iter().map(|h| {
                let mut m = obj();
                m.insert("target".into(), t["target"].clone());
                for (k, v) in h.as_object().unwrap() {
                    m.insert(k.clone(), v.clone());
                }
                Value::Object(m)
            })
        })
        .collect();
    events.sort_by(|a, b| str_of(b, "time").unwrap_or("").cmp(str_of(a, "time").unwrap_or("")));
    events.truncate(100);
    tasks.sort_by(|a, b| {
        let ka = (!ACTIVE.contains(&str_of(a, "status").unwrap_or("")), a["target"].as_str().unwrap());
        let kb = (!ACTIVE.contains(&str_of(b, "status").unwrap_or("")), b["target"].as_str().unwrap());
        ka.cmp(&kb)
    });
    let mut counts = obj();
    for t in &tasks {
        let k = t["status"].as_str().unwrap().to_string();
        let n = counts.get(&k).and_then(Value::as_i64).unwrap_or(0) + 1;
        counts.insert(k, json!(n));
    }
    let now_v = now_panel(&tasks, &rows, &activity);
    let recent = recent_matches(&tasks, &rows, &series, &ladder_matches(&cx.store));
    let mut attempts_rev = attempts;
    attempts_rev.reverse();
    json!({
        "time": iso(now), "tasks": tasks, "counts": counts, "tiers": tiers, "attempts": attempts_rev, "events": events,
        "now": now_v, "recent_matches": recent, "attempt_count": rows.len(), "coverage": coverage,
        "hand_matches": hand, "progress": progress_v, "activity": activity, "truncated": truncated, "warnings": warnings,
    })
}

fn aggregate_json(rows: &[&Value]) -> (Value, Value) {
    telemetry::aggregate(rows)
}

pub fn target_detail(cx: &Ctx, target: &str) -> Option<Value> {
    let ok = Regex::new(r"^[\w.-]+/[\w.-]+$").unwrap();
    if !ok.is_match(target) {
        return None;
    }
    let (rows, windowed) = windowed_attempts(&cx.store);
    let mine: Vec<&Value> = rows.iter().filter(|r| str_of(r, "target") == Some(target)).collect();
    let task = db::load_tasks(&cx.store).ok().and_then(|t| t.into_iter().find(|(k, _)| k == target).map(|(_, v)| v));
    if task.is_none() && mine.is_empty() {
        return None;
    }
    let empty = vec![];
    let history: Vec<&Value> = task.as_ref().and_then(|t| t.get("history")).and_then(Value::as_array).unwrap_or(&empty).iter().collect();
    let timeline: Vec<Value> = mine
        .iter()
        .map(|r| {
            let mut m = obj();
            for k in ATTEMPT_KEYS.iter().filter(|k| **k != "target" && **k != "owner") {
                m.insert((*k).into(), redact(r.get(*k).unwrap_or(&Value::Null)));
            }
            m.insert("kind".into(), json!(kind(r).unwrap_or("incomplete")));
            m.insert("score".into(), score_v(r.get("diff_after")));
            m.insert("evidence_recorded".into(), json!(r.get("evidence").map_or(false, telemetry::truthy)));
            Value::Object(m)
        })
        .collect();
    let tk = |t: &Value| str_of(t, "kind").unwrap_or("").to_string();
    let scored: Vec<&Value> = timeline.iter().filter(|t| matches!(tk(t).as_str(), "call" | "cpu" | "summary") && !t["score"].is_null()).collect();
    let counted_t: Vec<&Value> = timeline.iter().filter(|t| matches!(tk(t).as_str(), "call" | "cpu")).collect();
    let mut reasons: Vec<Value> = history
        .iter()
        .filter(|h| matches!(str_of(h, "event"), Some("blocked") | Some("excluded") | Some("rejected") | Some("explicit recovery") | Some("rollback")))
        .map(|h| json!({"time": h.get("time").cloned().unwrap_or(Value::Null), "event": h.get("event").cloned().unwrap_or(Value::Null), "reason": h.get("reason").map(redact).unwrap_or(Value::Null)}))
        .collect();
    for r in mine.iter().filter(|r| kind(r) == Some("park")) {
        reasons.push(json!({"time": r.get("time").cloned().unwrap_or(Value::Null), "event": "parked", "reason": r.get("limitations").map(redact).unwrap_or(Value::Null)}));
    }
    let commits: Vec<Value> = history
        .iter()
        .filter(|h| h.get("commit").map_or(false, telemetry::truthy))
        .map(|h| json!({"time": h.get("time").cloned().unwrap_or(Value::Null), "event": h.get("event").cloned().unwrap_or(Value::Null), "commit": h["commit"]}))
        .collect();
    let manifest = task.as_ref().and_then(|t| t.get("manifest")).filter(|m| telemetry::truthy(m));
    let manifest_s = match manifest {
        Some(Value::String(p)) if Path::new(p).exists() => "recorded, file present",
        Some(_) => "recorded, file missing",
        None => "none recorded",
    };
    let evidence = json!({
        "manifest": manifest_s,
        "draft_hash": if task.as_ref().and_then(|t| t.get("draft_sha256")).map_or(false, telemetry::truthy) { "recorded" } else { "none recorded" },
        "worker_logs": history.iter().filter(|h| h.get("log").map_or(false, telemetry::truthy)).count(),
        "attempt_evidence": timeline.iter().filter(|t| t["evidence_recorded"] == true).count(),
        "note": "Availability only; manifests and logs are not served. Open IDE in the app shows drafts, source and assembly.",
    });
    let known_cost: Vec<f64> = counted_t.iter().filter(|t| known(t.get("cost_usd"))).map(|t| num(t.get("cost_usd")).unwrap()).collect();
    let tset = |key: &str| -> BTreeSet<String> { counted_t.iter().filter(|t| t.get(key).map_or(false, telemetry::truthy)).map(|t| py_str(&t[key])).collect() };
    let tfield = |k: &str| task.as_ref().and_then(|t| t.get(k)).cloned().unwrap_or(Value::Null);
    let tl = timeline.len();
    Some(json!({
        "target": target, "gates": telemetry::gates(&history), "claim_cycles": telemetry::cycles(&history),
        "status": tfield("status"), "result": tfield("result"), "commit": tfield("commit"), "in_queue": task.is_some(),
        "first": timeline.first().map(|t| t["time"].clone()).unwrap_or(Value::Null),
        "best": scored.iter().filter_map(|t| t["score"].as_i64()).min(),
        "latest": scored.last().map(|t| t["score"].clone()).unwrap_or(Value::Null),
        "tiers": tset("tier"), "models": tset("model"),
        "attempts": counted_t.len(), "known_cost": known_cost.len(), "cost_usd": json_f(round_to(known_cost.iter().sum(), 6)),
        "unknown_cost": counted_t.len() - known_cost.len(),
        "timeline": &timeline[tl.saturating_sub(300)..], "truncated": tl > 300, "log_windowed": windowed,
        "reasons": reasons, "commits": commits, "evidence": evidence,
    }))
}

pub fn clean_task_pub(target: &str, task: &Value, now: DateTime<Utc>) -> Option<Value> {
    clean_task(target, task, now)
}
