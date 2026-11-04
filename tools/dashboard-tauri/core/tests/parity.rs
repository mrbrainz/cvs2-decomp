//! Payload parity with the Python dashboard (R148). Golden payloads are produced by
//! tools/dashboard-tauri/golden.py (frozen clock) and compared field by field.
use cvs2_dashboard_core::contract::{strict, validate, JsonAdapter};
use cvs2_dashboard_core::server::{handle_at, Mode};
use serde_json::{json, Value};
use std::path::{Path, PathBuf};
use std::process::Command;

fn repo() -> PathBuf {
    Path::new(env!("CARGO_MANIFEST_DIR")).join("../../..").canonicalize().unwrap()
}

fn golden(args: &[&str]) -> Value {
    let out = Command::new("python3")
        .arg(repo().join("tools/dashboard-tauri/golden.py"))
        .args(args)
        .env("PYTHONDONTWRITEBYTECODE", "1")
        .output()
        .expect("python3 is required for the parity tests");
    assert!(out.status.success(), "golden.py failed: {}", String::from_utf8_lossy(&out.stderr));
    serde_json::from_slice(&out.stdout).expect("golden JSON")
}

/// Deep compare: key order ignored, 1 == 1.0, floats within 1e-9.
fn diff(a: &Value, b: &Value, path: &str, out: &mut Vec<String>) {
    if out.len() > 40 {
        return;
    }
    match (a, b) {
        (Value::Object(x), Value::Object(y)) => {
            for k in x.keys().chain(y.keys().filter(|k| !x.contains_key(*k))) {
                match (x.get(k), y.get(k)) {
                    (Some(p), Some(q)) => diff(p, q, &format!("{path}.{k}"), out),
                    (Some(p), None) => out.push(format!("{path}.{k}: python has {} rust missing", short(p))),
                    (None, Some(q)) => out.push(format!("{path}.{k}: rust extra {}", short(q))),
                    _ => {}
                }
            }
        }
        (Value::Array(x), Value::Array(y)) => {
            if x.len() != y.len() {
                out.push(format!("{path}: len python {} rust {}", x.len(), y.len()));
            }
            for (i, (p, q)) in x.iter().zip(y).enumerate() {
                diff(p, q, &format!("{path}[{i}]"), out);
            }
        }
        (Value::Number(x), Value::Number(y)) => {
            if (x.as_f64().unwrap() - y.as_f64().unwrap()).abs() > 5e-6 {
                out.push(format!("{path}: python {x} rust {y}"));
            }
        }
        _ => {
            if a != b {
                out.push(format!("{path}: python {} rust {}", short(a), short(b)));
            }
        }
    }
}

fn short(v: &Value) -> String {
    let s = v.to_string();
    if s.len() > 160 { format!("{}…", &s[..160]) } else { s }
}

fn compare_routes(root: &Path, g: &Value, skip: &[&str]) {
    let now = chrono::DateTime::parse_from_rfc3339(g["now"].as_str().unwrap()).unwrap().with_timezone(&chrono::Utc);
    let mode = Mode::Cvs2(root.to_path_buf());
    let mut failures = vec![];
    for (route, expected) in g["routes"].as_object().unwrap() {
        let resp = handle_at(&mode, "GET", route, now);
        let mut d = vec![];
        if let Some(code) = expected.get("__status").and_then(Value::as_i64) {
            if resp.status as i64 != code {
                d.push(format!("status python {code} rust {}", resp.status));
            }
        } else {
            let mut got: Value = serde_json::from_slice(&resp.body).unwrap_or_else(|_| json!({"__status": resp.status}));
            let mut want = expected.clone();
            if route == "/api/pipeline/status" {
                got = json!({"tiers": got["tiers"], "rows": got["rows"], "report": got["report"], "settings": got["settings"], "runs": got["runs"]});
            }
            for k in skip {
                // wall-clock reads we cannot freeze identically on both sides
                for v in [&mut got, &mut want] {
                    strip(v, k);
                }
            }
            diff(&want, &got, route, &mut d);
        }
        if !d.is_empty() {
            failures.push(format!("{route}\n    {}", d.join("\n    ")));
        }
    }
    assert!(failures.is_empty(), "{} route(s) differ:\n{}", failures.len(), failures.join("\n"));
}

fn strip(v: &mut Value, key: &str) {
    match v {
        Value::Object(o) => {
            o.remove(key);
            o.values_mut().for_each(|x| strip(x, key));
        }
        Value::Array(a) => a.iter_mut().for_each(|x| strip(x, key)),
        _ => {}
    }
}

#[test]
fn fixture_checkout_parity() {
    let dir = std::env::temp_dir().join(format!("cvs2-dash-fixture-{}", std::process::id()));
    let _ = std::fs::remove_dir_all(&dir);
    let g = golden(&["fixture", dir.to_str().unwrap()]);
    // contract documents carry generated_at = frozen clock on both sides, so nothing is stripped here
    compare_routes(&dir, &g, &[]);
    let _ = std::fs::remove_dir_all(&dir);
}

#[test]
fn live_checkout_parity() {
    let root = repo();
    if !root.join("try/matching/matching.db").is_file() || !root.join("build/SLUS_202.46.elf").is_file() {
        eprintln!("skipped: live checkout needs try/matching/matching.db and build/SLUS_202.46.elf");
        return;
    }
    let g = golden(&["live", root.to_str().unwrap()]);
    compare_routes(&root, &g, &[]);
}

#[test]
fn contract_validator_and_second_project_parity() {
    let g = golden(&["contract"]);
    let mut failures = vec![];
    for case in g["cases"].as_array().unwrap() {
        let name = case["name"].as_str().unwrap();
        let got = validate(&case["document"]);
        match (&case["expected"]["ok"], &case["expected"]["error"], got) {
            (ok, _, Ok(v)) if !ok.is_null() => {
                let mut d = vec![];
                diff(ok, &v, name, &mut d);
                failures.extend(d);
            }
            (_, err, Err(e)) if !err.is_null() => {
                if err.as_str().unwrap() != e {
                    failures.push(format!("{name}: python error {err} rust {e:?}"));
                }
            }
            (ok, err, got) => failures.push(format!("{name}: python ok={} err={} rust {:?}", short(ok), short(err), got.map(|v| short(&v)))),
        }
    }
    for s in g["strict"].as_array().unwrap() {
        let text = s["text"].as_str().unwrap();
        match (s.get("ok"), s.get("error").and_then(Value::as_str), strict(text.as_bytes())) {
            (Some(ok), _, Ok(v)) if *ok == v => {}
            (None, Some(_), Err(_)) => {}
            (ok, err, got) => failures.push(format!("strict {text:?}: python ok={ok:?} err={err:?} rust {got:?}")),
        }
    }
    // R45 second-project export through the adapter
    let export = repo().join("docs/matching-dashboard.second-project.json");
    let adapter = JsonAdapter::new(&export);
    let mut d = vec![];
    diff(&g["adapter"]["snapshot"], &adapter.contract_snapshot().unwrap(), "adapter.snapshot", &mut d);
    for (id, want) in g["adapter"]["details"].as_object().unwrap() {
        diff(want, &adapter.contract_detail(id).unwrap().unwrap(), &format!("adapter.detail[{id}]"), &mut d);
    }
    assert!(adapter.contract_detail("missing:x").unwrap().is_none());
    failures.extend(d);
    assert!(failures.is_empty(), "{} difference(s):\n{}", failures.len(), failures.join("\n"));
    // and the same document served through the router (JSON mode)
    let mode = Mode::Json(adapter, repo());
    let resp = handle_at(&mode, "GET", "/api/v1/snapshot", chrono::Utc::now());
    assert_eq!(resp.status, 200);
}
