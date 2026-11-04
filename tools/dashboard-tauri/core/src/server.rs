//! One router for every read endpoint. Writes answer 501 "not available in this build" (R149).
use crate::contract::JsonAdapter;
use crate::snapshot::{self, Ctx};
use crate::{cvs2_contract, db, pipeline, progress};
use regex::Regex;
use serde_json::{json, Value};
use std::collections::BTreeMap;
use std::path::{Path, PathBuf};

pub const BACKLOG_FILES: [&str; 4] = ["matching-roadmap", "tech-debt", "port-backlog", "research-backlog"];

pub struct Response {
    pub status: u16,
    pub content_type: &'static str,
    pub body: Vec<u8>,
    /// Content-Security-Policy script-src value (page vs board scripts), as in match_dashboard.py
    pub script_src: &'static str,
    pub location: Option<&'static str>,
}

impl Response {
    fn json(status: u16, v: &Value) -> Response {
        Response { status, content_type: "application/json", body: serde_json::to_vec(v).unwrap(), script_src: "'unsafe-inline'", location: None }
    }
    fn empty(status: u16) -> Response {
        Response { status, content_type: "text/plain", body: vec![], script_src: "'unsafe-inline'", location: None }
    }
    pub fn csp(&self) -> String {
        format!("default-src 'self'; script-src {}; style-src 'unsafe-inline'; connect-src 'self'; frame-ancestors 'none'", self.script_src)
    }
}

pub enum Mode {
    /// This checkout: queue, attempts, ELF inventory, git history.
    Cvs2(PathBuf),
    /// A normalized project export (`--project-json`), contract routes only.
    Json(JsonAdapter, PathBuf),
}

pub fn parse_query(q: &str) -> BTreeMap<String, String> {
    let mut m = BTreeMap::new();
    for part in q.split('&').filter(|p| !p.is_empty()) {
        let (k, v) = part.split_once('=').unwrap_or((part, ""));
        m.entry(decode(k)).or_insert_with(|| decode(v)); // parse_qs()[key][0]: first value wins
    }
    m
}

fn decode(s: &str) -> String {
    let b = s.as_bytes();
    let mut out = Vec::with_capacity(b.len());
    let mut i = 0;
    while i < b.len() {
        match b[i] {
            b'+' => out.push(b' '),
            b'%' if i + 2 < b.len() + 0 && i + 2 <= b.len() - 1 + 0 => {
                if let Ok(v) = u8::from_str_radix(&s[i + 1..i + 3], 16) {
                    out.push(v);
                    i += 2;
                } else {
                    out.push(b'%')
                }
            }
            c => out.push(c),
        }
        i += 1;
    }
    String::from_utf8_lossy(&out).into_owned()
}

fn writes() -> Response {
    Response::json(501, &json!({"error": "not available in this build", "code": "read-only", "detail": "R148 native backend is read-only; run control and backlog writes arrive with R149."}))
}

pub fn handle(mode: &Mode, method: &str, target: &str) -> Response {
    handle_at(mode, method, target, chrono::Utc::now())
}

/// Same as `handle` with a caller-chosen clock (parity tests freeze it).
pub fn handle_at(mode: &Mode, method: &str, target: &str, now: chrono::DateTime<chrono::Utc>) -> Response {
    let (path, query) = target.split_once('?').unwrap_or((target, ""));
    if method == "POST" {
        const POSTS: [&str; 15] = [
            "/api/backlog", "/api/backlog/sync", "/api/backlog/publish", "/api/local-run/start", "/api/local-run/stop", "/api/local-run/seed",
            "/api/local-run/plan", "/api/ladder/start", "/api/ladder/stop", "/api/ladder/loop", "/api/ladder/integrate", "/api/pipeline/plan",
            "/api/pipeline/start", "/api/pipeline/stop", "/api/pipeline/integrate",
        ];
        return if POSTS.contains(&path) || path == "/api/pipeline/seed" { writes() } else { Response::empty(501) };
    }
    let q = parse_query(query);
    match mode {
        Mode::Cvs2(root) => get_cvs2(root, path, &q, now),
        Mode::Json(adapter, page_root) => get_json(adapter, page_root, path, &q),
    }
}

fn page(root: &Path) -> Response {
    match std::fs::read(root.join("docs/matching-dashboard.html")) {
        Ok(body) => Response { status: 200, content_type: "text/html; charset=utf-8", body, script_src: "'unsafe-inline'", location: None },
        Err(_) => Response::empty(404),
    }
}

fn get_json(adapter: &JsonAdapter, root: &Path, path: &str, q: &BTreeMap<String, String>) -> Response {
    let err = |e: String| Response::json(503, &json!({"error": "ContractError", "message": e.chars().take(300).collect::<String>()}));
    match path {
        "/api/v1/snapshot" => adapter.contract_snapshot().map(|v| Response::json(200, &v)).unwrap_or_else(err),
        "/api/v1/targets" => {
            let id = q.get("id").map(String::as_str).unwrap_or("");
            if id.is_empty() || id.chars().count() > 1000 {
                return Response::empty(404);
            }
            match adapter.contract_detail(id) {
                Ok(Some(v)) => Response::json(200, &v),
                Ok(None) => Response::empty(404),
                Err(e) => err(e),
            }
        }
        "/" | "/index.html" => page(root),
        "/favicon.ico" => Response::empty(204),
        _ => Response::empty(404),
    }
}

fn get_cvs2(root: &Path, path: &str, q: &BTreeMap<String, String>, now: chrono::DateTime<chrono::Utc>) -> Response {
    let cx = Ctx { root, store: db::Store::new(root), now };
    match path {
        "/api/v1/snapshot" => {
            let legacy = snapshot::snapshot(&cx, "all", None);
            match crate::contract::validate(&cvs2_contract::snapshot(&legacy, cx.now)) {
                Ok(v) => Response::json(200, &v),
                Err(e) => Response::json(503, &json!({"error": "ContractError", "message": e.chars().take(300).collect::<String>()})),
            }
        }
        "/api/v1/targets" => {
            let id = q.get("id").map(String::as_str).unwrap_or("");
            if id.is_empty() || id.chars().count() > 1000 {
                return Response::empty(404);
            }
            let Some(target) = id.strip_prefix("cvs2:") else { return Response::empty(404) };
            let Some(legacy) = snapshot::target_detail(&cx, target) else { return Response::empty(404) };
            let task = db::load_tasks(&cx.store).ok().and_then(|t| t.into_iter().find(|(k, _)| k == target));
            let task = task.and_then(|(k, v)| snapshot::clean_task_pub(&k, &v, cx.now));
            let prog = json!({"project": progress::inventory(root)});
            match crate::contract::validate(&cvs2_contract::detail(&legacy, task.as_ref(), &prog, cx.now)) {
                Ok(v) => Response::json(200, &v),
                Err(e) => Response::json(503, &json!({"error": "ContractError", "message": e.chars().take(300).collect::<String>()})),
            }
        }
        "/api/status" => match snapshot::status_query(q) {
            Some((range, run)) => Response::json(200, &snapshot::snapshot(&cx, &range, run.as_deref())),
            None => Response::empty(400),
        },
        "/api/target" => match snapshot::target_detail(&cx, q.get("name").map(String::as_str).unwrap_or("")) {
            Some(v) => Response::json(200, &v),
            None => Response::empty(404),
        },
        "/api/pipeline/status" => Response::json(200, &pipeline::pipeline_status(&cx.store)),
        "/api/pipeline/targets" => match pipeline::pipeline_targets(&cx.store, q, cx.now) {
            Some(v) => Response::json(200, &v),
            None => Response::empty(400),
        },
        "/api/backlog/status" => Response::json(200, &backlog_status(root)),
        "/api/backlog" => Response::json(200, &backlog_hashes(root)),
        "/backlog" => Response { status: 308, content_type: "text/plain", body: vec![], script_src: "'unsafe-inline'", location: Some("/backlog/") },
        "/" | "/index.html" => page(root),
        "/favicon.ico" => Response::empty(204),
        p if p.starts_with("/backlog/") => {
            let name = if p.len() > 9 { &p[9..] } else { "backlogs.html" };
            let allowed = name == "backlogs.html"
                || BACKLOG_FILES.iter().any(|f| name == format!("{f}.js") || name == format!("archive/{f}-done.js"));
            match allowed.then(|| std::fs::read(root.join("docs").join(name)).ok()).flatten() {
                Some(body) => Response {
                    status: 200,
                    content_type: if name.ends_with(".html") { "text/html; charset=utf-8" } else { "text/javascript; charset=utf-8" },
                    body,
                    script_src: "'self' 'unsafe-inline'",
                    location: None,
                },
                None => Response::empty(404),
            }
        }
        _ => Response::empty(404),
    }
}

fn backlog_hashes(root: &Path) -> Value {
    use sha2::{Digest, Sha256};
    let key = Regex::new(r#"\(window\.BACKLOGS \|\|= \{\}\)\["([^"]+)"\]"#).unwrap();
    let mut m = crate::util::obj();
    for f in BACKLOG_FILES {
        if let Ok(bytes) = std::fs::read(root.join("docs").join(format!("{f}.js"))) {
            if let Some(c) = key.captures(&String::from_utf8_lossy(&bytes)) {
                m.insert(c[1].to_string(), json!(Sha256::digest(&bytes).iter().map(|b| format!("{b:02x}")).collect::<String>()));
            }
        }
    }
    Value::Object(m)
}

/// match_dashboard_cvs2.run(): stdout + stderr, stripped.
fn run(root: &Path, args: &[&str]) -> (i32, String) {
    match std::process::Command::new(args[0]).args(&args[1..]).current_dir(root).stdin(std::process::Stdio::null()).output() {
        Ok(o) => (o.status.code().unwrap_or(-1), format!("{}{}", String::from_utf8_lossy(&o.stdout), String::from_utf8_lossy(&o.stderr)).trim().to_string()),
        Err(_) => (-1, String::new()),
    }
}

fn backlog_status(root: &Path) -> Value {
    let mut paths: Vec<String> = BACKLOG_FILES.iter().map(|f| format!("docs/{f}.js")).collect();
    paths.extend(BACKLOG_FILES.iter().map(|f| format!("docs/archive/{f}-done.js")));
    let mut args = vec!["git", "ls-files", "--modified", "--others", "--exclude-standard", "--"];
    args.extend(paths.iter().map(String::as_str));
    let (_, changed) = run(root, &args);
    let (code, upstream) = run(root, &["git", "rev-parse", "--abbrev-ref", "@{u}"]);
    let ahead = if code == 0 {
        let (_, n) = run(root, &["git", "rev-list", "--count", "@{u}..HEAD"]);
        n.parse::<i64>().ok()
    } else {
        None
    };
    let (_, branch) = run(root, &["git", "rev-parse", "--abbrev-ref", "HEAD"]);
    let row = Regex::new(r"(?m)^\| Backlog \| [^|]+\|[^|]+\| ([^|]+?) \| ([^|]+?) \|$").unwrap();
    let owner = std::fs::read_to_string(root.join("CONTEXT.md")).ok().and_then(|t| {
        row.captures(&t).filter(|c| &c[2] != "free").map(|c| c[1].to_string())
    });
    let mut files: Vec<&str> = changed.lines().collect();
    files.sort();
    files.dedup();
    json!({"changed": files, "branch": branch, "upstream": if code == 0 { json!(upstream) } else { Value::Null }, "ahead": ahead, "owner": owner})
}
