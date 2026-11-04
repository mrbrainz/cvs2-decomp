//! Portable dashboard Contract 1.0: semantic validator (tools/match_dashboard_contract.py) and the
//! strict --project-json reader (tools/match_dashboard_json.py). Error texts follow the Python
//! validator so `errors` maps stay comparable.
use crate::util::{obj, py_str, Obj};
use chrono::DateTime;
use serde_json::{json, Value};
use std::path::{Path, PathBuf};

pub const VERSION: &str = "1.0";
pub const STATES: [&str; 4] = ["available", "unsupported", "unavailable", "unknown"];
pub const MAX_BYTES: u64 = 16 * 1024 * 1024;

pub type R = Result<(), String>;
pub type Chk = Box<dyn Fn(&Value) -> R>;

fn need(ok: bool, m: &str) -> R {
    if ok { Ok(()) } else { Err(m.to_string()) }
}

fn is_int(x: &Value) -> bool {
    matches!(x, Value::Number(n) if n.is_i64() || n.is_u64())
}
fn is_numeric(x: &Value) -> bool {
    matches!(x, Value::Number(_))
}

fn string(x: &Value) -> R {
    need(x.as_str().map_or(false, |s| !s.is_empty() && s.chars().count() <= 1000), "expected nonempty public text <=1000 characters")
}
fn number(x: &Value) -> R {
    need(is_numeric(x) && x.as_f64().map_or(false, |f| f.is_finite() && f >= 0.0), "expected finite nonnegative number")
}
fn integer(x: &Value) -> R {
    number(x)?;
    need(is_int(x), "expected integer")
}
fn stamp(x: &Value) -> R {
    string(x)?;
    let s = x.as_str().unwrap().replace('Z', "+00:00");
    let ok = DateTime::parse_from_rfc3339(&s).is_ok()
        || ["%Y-%m-%dT%H:%M:%S%.f%:z", "%Y-%m-%d %H:%M:%S%.f%:z", "%Y-%m-%dT%H:%M:%S%:z"].iter().any(|f| DateTime::parse_from_str(&s, f).is_ok());
    need(ok, "invalid timestamp")
}
fn zone(x: &Value) -> R {
    string(x)?;
    need(x.as_str().unwrap().parse::<chrono_tz::Tz>().is_ok(), "invalid IANA timezone")
}
fn url(x: &Value) -> R {
    string(x)?;
    let s = x.as_str().unwrap();
    let lower = s.to_ascii_lowercase();
    let rest = lower.strip_prefix("http://").or_else(|| lower.strip_prefix("https://"));
    let ok = rest.map_or(false, |r| {
        let auth = r.split(['/', '?', '#']).next().unwrap_or("");
        let host = auth.rsplit('@').next().unwrap_or("");
        let host = host.rsplit_once(':').filter(|(_, p)| p.chars().all(|c| c.is_ascii_digit())).map_or(host, |(h, _)| h);
        !auth.contains('@') && !host.is_empty()
    });
    need(ok, "invalid URL") // Python: need() inside try/except ValueError re-raises as "invalid URL"
}
fn boolean(x: &Value) -> R {
    need(x.is_boolean(), "expected boolean")
}
fn anyobj(x: &Value) -> R {
    need(x.is_object(), "expected object")
}

fn c(f: fn(&Value) -> R) -> Chk {
    Box::new(f)
}
fn en(values: &'static [&'static str]) -> Chk {
    Box::new(move |x| {
        let repr = format!("({})", values.iter().map(|v| format!("'{v}'")).collect::<Vec<_>>().join(", "));
        need(x.as_str().map_or(false, |s| values.contains(&s)), &format!("expected one of {repr}"))
    })
}
fn nullable(ch: Chk) -> Chk {
    Box::new(move |x| if x.is_null() { Ok(()) } else { ch(x) })
}
fn array(ch: Chk) -> Chk {
    Box::new(move |x| {
        let a = x.as_array().filter(|a| a.len() <= 20000).ok_or("expected bounded array")?;
        for (i, row) in a.iter().enumerate() {
            ch(row).map_err(|e| format!("[{i}]: {e}"))?;
        }
        Ok(())
    })
}
fn py_list(items: &[&str]) -> String {
    format!("[{}]", items.iter().map(|s| format!("'{s}'")).collect::<Vec<_>>().join(", "))
}
fn objc(required: Vec<(&'static str, Chk)>, optional: Vec<(&'static str, Chk)>) -> Chk {
    Box::new(move |x| {
        let o = x.as_object().ok_or("expected object")?;
        let mut missing: Vec<&str> = required.iter().map(|(k, _)| *k).filter(|k| !o.contains_key(*k)).collect();
        missing.sort();
        need(missing.is_empty(), &format!("missing required fields: {}", py_list(&missing)))?;
        need(o.keys().all(|k| required.iter().chain(optional.iter()).any(|(n, _)| n == k)), "unknown public field")?;
        for (k, v) in o {
            let ch = required.iter().chain(optional.iter()).find(|(n, _)| n == k).map(|(_, ch)| ch).unwrap();
            ch(v).map_err(|e| format!("{k}: {e}"))?;
        }
        Ok(())
    })
}
fn unique(rows: &[Value]) -> R {
    let mut ids: Vec<&Value> = rows.iter().map(|r| &r["id"]).collect();
    let n = ids.len();
    ids.sort_by_key(|v| v.to_string());
    ids.dedup();
    need(ids.len() == n, "duplicate id")
}

fn link() -> Chk {
    objc(vec![("label", c(string)), ("url", c(url))], vec![])
}
fn meta() -> Chk {
    let m = objc(
        vec![("source", c(string)), ("measured_at", nullable(c(stamp))), ("revision", nullable(c(string))), ("freshness", en(&["fresh", "stale", "unknown"])), ("limitations", array(c(string)))],
        vec![("stale_after_s", c(number))],
    );
    Box::new(move |x| {
        m(x)?;
        need(!x["measured_at"].is_null() || x["freshness"] == "unknown", "undated freshness must be unknown")
    })
}
fn quantity(ch: Chk) -> Chk {
    let o = objc(vec![("state", en(&STATES)), ("value", nullable(ch))], vec![("reason", c(string))]);
    Box::new(move |x| {
        o(x)?;
        need((x["state"] == "available") == !x["value"].is_null(), "availability/value mismatch")?;
        need(x["state"] == "available" || crate::telemetry::truthy(&x["reason"]), "missing availability reason")
    })
}
fn count() -> Chk {
    quantity(c(integer))
}
fn amount() -> Chk {
    quantity(c(number))
}
fn metric() -> Chk {
    let o = objc(
        vec![("id", c(string)), ("label", c(string)), ("unit", en(&["functions", "bytes"])), ("value", count()), ("denominator", count()), ("meaning", c(string)), ("provenance", meta())],
        vec![],
    );
    Box::new(move |x| {
        o(x)?;
        let (a, b) = (&x["value"]["value"], &x["denominator"]["value"]);
        need(a.is_null() || b.is_null() || a.as_f64() <= b.as_f64(), "numerator exceeds denominator")
    })
}
fn score_chk() -> Chk {
    let o = objc(
        vec![("kind", en(&["line_diff", "byte_diff", "similarity", "custom"])), ("unit", c(string)), ("direction", en(&["lower", "higher", "none"])), ("value", amount()), ("meaning", c(string)), ("tool", c(string)), ("provenance", meta())],
        vec![],
    );
    Box::new(move |x| {
        o(x)?;
        let kind = x["kind"].as_str().unwrap();
        let (unit, dir, limit): (Option<&str>, Option<&str>, Option<f64>) = match kind {
            "line_diff" => (Some("lines"), Some("lower"), None),
            "byte_diff" => (Some("bytes"), Some("lower"), None),
            "similarity" => (Some("percent"), Some("higher"), Some(100.0)),
            _ => (None, None, None),
        };
        need(unit.is_none() || (x["unit"].as_str() == unit && x["direction"].as_str() == dir), "invalid score unit/direction")?;
        let v = &x["value"]["value"];
        need(v.is_null() || limit.is_none() || v.as_f64().unwrap() <= limit.unwrap(), "score outside range")?;
        need(v.is_null() || !matches!(kind, "line_diff" | "byte_diff") || is_int(v), "diff score must be integral")
    })
}
fn evidence() -> Chk {
    objc(
        vec![("id", c(string)), ("level", en(&["source", "candidate", "object", "full_build", "integration"])), ("result", en(&["passed", "failed", "unknown"])), ("provenance", meta())],
        vec![("target_id", c(string)), ("commit", c(string)), ("links", array(link()))],
    )
}
fn workflow() -> Chk {
    objc(
        vec![("state", en(&["idle", "queued", "working", "submitted", "verifying", "integrating", "integrated", "blocked", "parked", "excluded", "unknown"]))],
        vec![("phase", c(string)), ("owner", c(string)), ("since", nullable(c(stamp)))],
    )
}
fn target_chk() -> Chk {
    objc(
        vec![
            ("id", c(string)),
            ("name", c(string)),
            ("source_unit", nullable(c(string))),
            ("source", objc(vec![("state", en(&["assembly", "implemented", "unknown"])), ("provenance", meta())], vec![])),
            ("workflow", workflow()),
            ("evidence", array(evidence())),
        ],
        vec![("address", quantity(c(string))), ("size_bytes", count()), ("scores", array(score_chk())), ("links", array(link()))],
    )
}
fn scope_chk() -> Chk {
    objc(vec![("id", c(string)), ("label", c(string)), ("meaning", c(string)), ("metrics", array(metric()))], vec![])
}
fn attempt_chk() -> Chk {
    objc(
        vec![("id", c(string)), ("target_id", c(string)), ("kind", en(&["call", "cpu", "summary", "other"])), ("time", nullable(c(stamp))), ("scores", array(score_chk())), ("provenance", meta())],
        vec![
            ("run_id", c(string)),
            ("worker_id", c(string)),
            ("outcome", c(string)),
            ("model", c(string)),
            ("tier", c(string)),
            ("cost", objc(vec![("currency", c(string)), ("amount", amount())], vec![])),
            ("duration_s", amount()),
            ("tokens_in", count()),
            ("tokens_out", count()),
        ],
    )
}
fn worker_chk() -> Chk {
    objc(
        vec![("id", c(string)), ("state", en(&["active", "idle", "stale", "unknown"])), ("provenance", meta())],
        vec![("target_id", c(string)), ("run_id", c(string)), ("owner", c(string)), ("heartbeat_at", nullable(c(stamp))), ("workflow", workflow())],
    )
}
fn run_chk() -> Chk {
    objc(
        vec![("id", c(string)), ("kind", c(string)), ("state", en(&["active", "stopped", "unknown"])), ("provenance", meta())],
        vec![("started_at", nullable(c(stamp))), ("ended_at", nullable(c(stamp))), ("stop_reason", c(string)), ("target_ids", array(c(string)))],
    )
}
fn event_chk() -> Chk {
    objc(
        vec![("id", c(string)), ("kind", c(string)), ("time", nullable(c(stamp))), ("provenance", meta())],
        vec![("target_id", c(string)), ("run_id", c(string)), ("worker_id", c(string)), ("message", c(string)), ("commit", c(string)), ("evidence", array(evidence()))],
    )
}
fn project_chk() -> Chk {
    objc(
        vec![("id", c(string)), ("name", c(string)), ("platform", c(string)), ("revision", nullable(c(string))), ("timezone", c(zone)), ("links", array(link()))],
        vec![],
    )
}

fn panel_check(name: &str) -> Option<Chk> {
    Some(match name {
        "progress" => scope_chk(),
        "targets" => target_chk(),
        "attempts" => attempt_chk(),
        "workers" => worker_chk(),
        "runs" => run_chk(),
        "events" => event_chk(),
        "evidence" => evidence(),
        _ => return None,
    })
}

fn panel(x: &Value, name: &str) -> R {
    let check = panel_check(name).unwrap();
    objc(
        vec![("state", en(&STATES)), ("items", nullable(array(check))), ("provenance", meta())],
        vec![("reason", c(string)), ("truncated", c(boolean)), ("total", count())],
    )(x)?;
    need((x["state"] == "available") == !x["items"].is_null(), "panel availability/items mismatch")?;
    need(x["state"] == "available" || crate::telemetry::truthy(&x["reason"]), "missing panel reason")?;
    if let Some(items) = x["items"].as_array() {
        unique(items)?;
        if let Some(t) = x.get("total").and_then(|t| t["value"].as_f64()) {
            need(t >= items.len() as f64, "total below item count")?;
        }
        if name == "progress" {
            for s in items {
                unique(s["metrics"].as_array().unwrap())?;
            }
        }
    }
    Ok(())
}

pub fn validate(document: &Value) -> Result<Value, String> {
    objc(
        vec![
            ("contract_version", c(string)),
            ("kind", en(&["snapshot", "target_detail"])),
            ("project", project_chk()),
            ("generated_at", c(stamp)),
            ("capabilities", c(anyobj)),
            ("panels", c(anyobj)),
        ],
        vec![("target_id", c(string))],
    )(document)?;
    need(document["contract_version"] == VERSION, "unsupported contract_version")?;
    need((document["kind"] == "target_detail") == document.get("target_id").is_some(), "target_detail requires target_id only")?;
    let mut d = document.clone();
    let mut errors = obj();
    let mut names: Vec<String> = d["panels"].as_object().unwrap().keys().cloned().collect();
    for k in d["capabilities"].as_object().unwrap().keys() {
        if !names.contains(k) {
            names.push(k.clone());
        }
    }
    for name in names {
        let r: R = (|| {
            need(panel_check(&name).is_some(), "unknown capability/panel")?;
            en(&STATES)(d["capabilities"].get(&name).unwrap_or(&Value::Null))?;
            need(d["panels"].get(&name).is_some(), "capability requires panel")?;
            panel(&d["panels"][&name], &name)?;
            need(d["panels"][&name]["state"] == d["capabilities"][&name], "capability/panel disagreement")?;
            if name == "targets" && d["kind"] == "target_detail" {
                if let Some(items) = d["panels"][&name]["items"].as_array() {
                    let ids: Vec<&Value> = items.iter().map(|t| &t["id"]).collect();
                    need(ids == vec![&d["target_id"]], "detail target mismatch")?;
                }
            }
            Ok(())
        })();
        if let Err(e) = r {
            errors.insert(name.clone(), json!(e));
            d["panels"].as_object_mut().unwrap().remove(&name);
            d["capabilities"].as_object_mut().unwrap().remove(&name);
        }
    }
    Ok(json!({"document": d, "errors": errors}))
}

// ---- strict JSON (duplicate keys and NaN/Infinity rejected) -------------------------------------

struct P<'a> {
    s: &'a [u8],
    i: usize,
}

impl<'a> P<'a> {
    fn ws(&mut self) {
        while self.i < self.s.len() && matches!(self.s[self.i], b' ' | b'\t' | b'\n' | b'\r') {
            self.i += 1;
        }
    }
    fn value(&mut self, depth: usize) -> Result<Value, String> {
        if depth > 200 {
            return Err("invalid JSON: nesting too deep".into());
        }
        self.ws();
        match self.s.get(self.i) {
            Some(b'{') => {
                self.i += 1;
                let mut m = Obj::new();
                self.ws();
                if self.s.get(self.i) == Some(&b'}') {
                    self.i += 1;
                    return Ok(Value::Object(m));
                }
                loop {
                    self.ws();
                    let k = match self.value(depth + 1)? {
                        Value::String(k) => k,
                        _ => return Err("invalid JSON: expected property name".into()),
                    };
                    self.ws();
                    if self.s.get(self.i) != Some(&b':') {
                        return Err("invalid JSON: expected ':'".into());
                    }
                    self.i += 1;
                    let v = self.value(depth + 1)?;
                    if m.contains_key(&k) {
                        return Err("duplicate JSON key".into());
                    }
                    m.insert(k, v);
                    self.ws();
                    match self.s.get(self.i) {
                        Some(b',') => self.i += 1,
                        Some(b'}') => {
                            self.i += 1;
                            return Ok(Value::Object(m));
                        }
                        _ => return Err("invalid JSON: expected ',' or '}'".into()),
                    }
                }
            }
            Some(b'[') => {
                self.i += 1;
                let mut a = vec![];
                self.ws();
                if self.s.get(self.i) == Some(&b']') {
                    self.i += 1;
                    return Ok(Value::Array(a));
                }
                loop {
                    a.push(self.value(depth + 1)?);
                    self.ws();
                    match self.s.get(self.i) {
                        Some(b',') => self.i += 1,
                        Some(b']') => {
                            self.i += 1;
                            return Ok(Value::Array(a));
                        }
                        _ => return Err("invalid JSON: expected ',' or ']'".into()),
                    }
                }
            }
            Some(b'"') => {
                // delegate string decoding to serde_json on the exact token
                let start = self.i;
                self.i += 1;
                while self.i < self.s.len() && self.s[self.i] != b'"' {
                    self.i += if self.s[self.i] == b'\\' { 2 } else { 1 };
                }
                self.i += 1;
                serde_json::from_slice(self.s.get(start..self.i).ok_or("invalid JSON: unterminated string")?).map_err(|e| format!("invalid JSON: {e}"))
            }
            Some(_) => {
                let rest = &self.s[self.i..];
                for (word, v) in [("NaN", "NaN"), ("Infinity", "Infinity"), ("-Infinity", "-Infinity")] {
                    if rest.starts_with(word.as_bytes()) {
                        return Err(format!("nonstandard JSON constant: {v}"));
                    }
                }
                let start = self.i;
                while self.i < self.s.len() && !matches!(self.s[self.i], b',' | b']' | b'}' | b' ' | b'\t' | b'\n' | b'\r') {
                    self.i += 1;
                }
                serde_json::from_slice(&self.s[start..self.i]).map_err(|e| format!("invalid JSON: {e}"))
            }
            None => Err("invalid JSON: unexpected end".into()),
        }
    }
}

pub fn strict(payload: &[u8]) -> Result<Value, String> {
    let mut p = P { s: payload, i: 0 };
    let v = p.value(0)?;
    p.ws();
    if p.i != payload.len() {
        return Err("invalid JSON: extra data".into());
    }
    Ok(v)
}

/// Read-only adapter for a project-side export file (R45).
pub struct JsonAdapter {
    pub path: PathBuf,
}

impl JsonAdapter {
    pub fn new(path: &Path) -> JsonAdapter {
        JsonAdapter { path: std::fs::canonicalize(path).unwrap_or_else(|_| path.to_path_buf()) }
    }

    fn load(&self) -> Result<(Value, Obj), String> {
        let meta = std::fs::metadata(&self.path).map_err(|_| "project export unreadable".to_string())?;
        if meta.len() > MAX_BYTES {
            return Err(format!("project export exceeds {MAX_BYTES} bytes"));
        }
        let data = strict(&std::fs::read(&self.path).map_err(|_| "project export unreadable".to_string())?)?;
        let o = data.as_object().filter(|o| o.contains_key("snapshot") && o.keys().all(|k| k == "snapshot" || k == "details"));
        let o = o.ok_or("export needs a \"snapshot\" and optional \"details\" object only")?;
        let details = match o.get("details") {
            None => Obj::new(),
            Some(Value::Object(d)) => d.clone(),
            Some(_) => return Err("\"details\" must map target IDs to detail documents".into()),
        };
        Ok((o["snapshot"].clone(), details))
    }

    pub fn contract_snapshot(&self) -> Result<Value, String> {
        let result = validate(&self.load()?.0)?;
        need(result["document"]["kind"] == "snapshot", "\"snapshot\" is not a snapshot document")?;
        Ok(result)
    }

    pub fn contract_detail(&self, target_id: &str) -> Result<Option<Value>, String> {
        let (snapshot, details) = self.load()?;
        let Some(document) = details.get(target_id) else { return Ok(None) };
        let result = validate(document)?;
        let d = &result["document"];
        need(d["kind"] == "target_detail" && d.get("target_id").and_then(Value::as_str) == Some(target_id), "detail document does not describe the requested target")?;
        need(d["project"]["id"] == snapshot["project"]["id"], "detail project differs from snapshot project")?;
        Ok(Some(result))
    }
}

pub fn _unused(_: &Value) -> String {
    py_str(&Value::Null)
}
