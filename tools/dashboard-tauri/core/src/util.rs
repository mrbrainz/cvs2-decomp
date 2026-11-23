//! Shared helpers mirroring tools/match_telemetry.py, match_runs.py (redact/parse_time) and
//! match_dashboard_cvs2.py (plain/text/score). Data stays `serde_json::Value` so payload shapes
//! follow the Python dicts one to one.
use chrono::{DateTime, FixedOffset, Local, NaiveDateTime, TimeZone, Utc};
use serde_json::{Map, Value};

pub type Obj = Map<String, Value>;

pub fn str_of<'a>(v: &'a Value, k: &str) -> Option<&'a str> {
    v.get(k).and_then(Value::as_str)
}

/// Python `text()`: the value if it is a string.
pub fn text(v: Option<&Value>) -> Option<String> {
    v.and_then(Value::as_str).map(str::to_string)
}

pub fn num(v: Option<&Value>) -> Option<f64> {
    v.and_then(Value::as_f64)
}

/// Python `known()`: finite non-negative number (bool is not a number here).
pub fn known(v: Option<&Value>) -> bool {
    matches!(v, Some(Value::Number(n)) if n.as_f64().map_or(false, |f| f.is_finite() && f >= 0.0))
}

/// Python str() of a JSON value (repr style for containers), truncated by the caller.
pub fn py_str(v: &Value) -> String {
    match v {
        Value::Null => "None".into(),
        Value::Bool(true) => "True".into(),
        Value::Bool(false) => "False".into(),
        Value::Number(n) => {
            if let Some(f) = n.as_f64().filter(|_| n.is_f64()) {
                if f.fract() == 0.0 && f.abs() < 1e16 {
                    format!("{f:.1}")
                } else {
                    format!("{f}")
                }
            } else {
                n.to_string()
            }
        }
        Value::String(s) => s.clone(),
        Value::Array(a) => format!("[{}]", a.iter().map(py_repr).collect::<Vec<_>>().join(", ")),
        Value::Object(o) => format!(
            "{{{}}}",
            o.iter().map(|(k, v)| format!("{}: {}", py_repr(&Value::String(k.clone())), py_repr(v))).collect::<Vec<_>>().join(", ")
        ),
    }
}

fn py_repr(v: &Value) -> String {
    match v {
        Value::String(s) => {
            let q = if s.contains('\'') && !s.contains('"') { '"' } else { '\'' };
            let mut out = String::from(q);
            for c in s.chars() {
                match c {
                    '\\' => out.push_str("\\\\"),
                    '\n' => out.push_str("\\n"),
                    '\r' => out.push_str("\\r"),
                    '\t' => out.push_str("\\t"),
                    c if c == q => {
                        out.push('\\');
                        out.push(c)
                    }
                    c => out.push(c),
                }
            }
            out.push(q);
            out
        }
        other => py_str(other),
    }
}

/// match_dashboard_cvs2.plain(): scalars pass; containers become a short string.
pub fn plain(v: &Value) -> Value {
    match v {
        Value::Null | Value::Bool(_) | Value::String(_) | Value::Number(_) => v.clone(),
        other => Value::String(py_str(other).chars().take(200).collect()),
    }
}

pub fn json_f(f: f64) -> Value {
    serde_json::Number::from_f64(f).map(Value::Number).unwrap_or(Value::Null)
}

pub fn round_to(f: f64, digits: i32) -> f64 {
    let m = 10f64.powi(digits);
    (f * m).round() / m
}

/// A float that Python would print as an integer-valued float stays a float.
pub fn float_or_int(f: f64) -> Value {
    json_f(f)
}

// ---- telemetry kinds -------------------------------------------------------------------------

pub const KINDS: [&str; 6] = ["call", "cpu", "summary", "park", "result", "tucmp"];

pub fn kind(row: &Value) -> Option<&'static str> {
    if let Some(k) = str_of(row, "kind") {
        if let Some(found) = KINDS.iter().find(|x| **x == k) {
            return Some(found);
        }
    }
    let tier = str_of(row, "tier");
    let outcome = str_of(row, "outcome");
    match outcome {
        Some("model-match") | Some("model-fail") => return Some("call"),
        _ => {}
    }
    if tier == Some("tier0") && matches!(outcome, Some("match") | Some("fail")) {
        return Some("cpu");
    }
    if tier == Some("parking") || outcome == Some("parked") {
        return Some("park");
    }
    if matches!(outcome, Some("submitted") | Some("blocked") | Some("error")) {
        return Some("summary");
    }
    None
}

pub fn counted(k: Option<&str>) -> bool {
    matches!(k, Some("call") | Some("cpu"))
}

/// `row.get('diff_after') in (0, 'MATCH')`
pub fn matched(row: &Value) -> bool {
    is_zero_or_match(row.get("diff_after"))
}

pub fn is_zero_or_match(v: Option<&Value>) -> bool {
    match v {
        Some(Value::String(s)) => s == "MATCH",
        Some(Value::Number(n)) => n.as_f64() == Some(0.0),
        Some(Value::Bool(false)) => true,
        _ => false,
    }
}

/// match_dashboard_cvs2.score(): MATCH/0 -> 0, ints -> themselves, 'diff=N' -> N.
pub fn score(v: Option<&Value>) -> Option<i64> {
    match v {
        None | Some(Value::Null) => None,
        Some(Value::String(s)) if s == "MATCH" => Some(0),
        Some(Value::Number(n)) if n.as_f64() == Some(0.0) => Some(0),
        Some(Value::Number(n)) if n.is_i64() => n.as_i64(),
        Some(Value::Number(n)) if n.is_u64() => n.as_u64().map(|u| u as i64),
        Some(Value::String(s)) => s
            .strip_prefix("diff=")
            .filter(|d| !d.is_empty() && d.chars().all(|c| c.is_ascii_digit()))
            .and_then(|d| d.parse().ok()),
        Some(other) => {
            // str(value) fullmatch: floats like "diff=3" cannot occur
            let _ = other;
            None
        }
    }
}

// ---- redaction (match_runs.PATH) -------------------------------------------------------------

const PATH_ROOTS: [&str; 8] = ["~/", "/Users/", "/private/", "/tmp/", "/var/", "/home/", "/Volumes/", "/opt/"];

pub fn redact_str(text: &str) -> String {
    let mut out = String::with_capacity(text.len());
    let mut i = 0;
    while i < text.len() {
        let rest = &text[i..];
        if let Some(root) = PATH_ROOTS.iter().find(|r| rest.starts_with(**r)) {
            let mut j = i + root.len();
            while j < text.len() {
                let t = &text[j..];
                if t.starts_with(';') || t.starts_with(", ") || t.starts_with(')') || t.starts_with('\n') {
                    break;
                }
                j += t.chars().next().map_or(1, char::len_utf8);
            }
            out.push_str("[path]");
            i = j;
        } else {
            let c = rest.chars().next().unwrap();
            out.push(c);
            i += c.len_utf8();
        }
    }
    out
}

pub fn redact(v: &Value) -> Value {
    match v {
        Value::String(s) => Value::String(redact_str(s)),
        other => other.clone(),
    }
}

// ---- time ------------------------------------------------------------------------------------

/// datetime.fromisoformat + naive-as-UTC (match_runs/match_progress.parse_time).
pub fn parse_time(v: Option<&Value>) -> Option<DateTime<Utc>> {
    let s = v?.as_str()?;
    parse_iso(s, false)
}

/// `naive_local`: naive stamps are local time (Python `.timestamp()` in `age`), else UTC.
pub fn parse_iso(s: &str, naive_local: bool) -> Option<DateTime<Utc>> {
    let t = s.trim();
    let norm = if t.len() > 10 && t.as_bytes()[10] == b' ' { format!("{}T{}", &t[..10], &t[11..]) } else { t.to_string() };
    let norm = norm.replace('z', "Z");
    if let Ok(d) = DateTime::<FixedOffset>::parse_from_rfc3339(&norm) {
        return Some(d.with_timezone(&Utc));
    }
    for fmt in ["%Y-%m-%dT%H:%M:%S%.f%:z", "%Y-%m-%dT%H:%M:%S%.f%z", "%Y-%m-%dT%H:%M%:z"] {
        if let Ok(d) = DateTime::parse_from_str(&norm, fmt) {
            return Some(d.with_timezone(&Utc));
        }
    }
    for fmt in ["%Y-%m-%dT%H:%M:%S%.f", "%Y-%m-%dT%H:%M:%S", "%Y-%m-%d"] {
        let parsed = NaiveDateTime::parse_from_str(&norm, fmt).ok().or_else(|| {
            chrono::NaiveDate::parse_from_str(&norm, fmt).ok().and_then(|d| d.and_hms_opt(0, 0, 0))
        });
        if let Some(n) = parsed {
            return if naive_local {
                Local.from_local_datetime(&n).single().map(|d| d.with_timezone(&Utc))
            } else {
                Some(Utc.from_utc_datetime(&n))
            };
        }
    }
    None
}

pub fn iso(d: DateTime<Utc>) -> String {
    // Python datetime.isoformat() for aware UTC: microseconds only when non-zero, "+00:00".
    let micros = d.timestamp_subsec_micros();
    if micros == 0 {
        d.format("%Y-%m-%dT%H:%M:%S+00:00").to_string()
    } else {
        d.format("%Y-%m-%dT%H:%M:%S%.6f+00:00").to_string()
    }
}

/// match_dashboard_cvs2.age(): seconds since the stamp, clamped at 0, naive = local time.
pub fn age(v: Option<&Value>, now: DateTime<Utc>) -> Option<f64> {
    let s = v?.as_str()?;
    let t = parse_iso(s, true)?;
    Some(((now - t).num_microseconds().unwrap_or(0) as f64 / 1e6).max(0.0))
}

pub fn obj() -> Obj {
    Map::new()
}
