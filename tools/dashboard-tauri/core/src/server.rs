//! One router for every endpoint: reads here, writes in backlog.rs and control.rs (R149).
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

fn legacy() -> Response {
    Response::json(501, &json!({"error": "not available in this build", "code": "unsupported", "detail": "The legacy /api/local-run/* and /api/ladder/* aliases are not ported; the page uses /api/pipeline/*."}))
}

pub fn handle(mode: &Mode, method: &str, target: &str) -> Response {
    handle_request(mode, method, target, None, &[], chrono::Utc::now())
}

/// Same as `handle` with a caller-chosen clock (parity tests freeze it).
pub fn handle_at(mode: &Mode, method: &str, target: &str, now: chrono::DateTime<chrono::Utc>) -> Response {
    handle_request(mode, method, target, None, &[], now)
}

/// Entry point for transports (Tauri protocol, loopback HTTP): current clock, optional body.
pub fn handle_with_body(mode: &Mode, method: &str, target: &str, content_type: Option<&str>, body: &[u8]) -> Response {
    handle_request(mode, method, target, content_type, body, chrono::Utc::now())
}

/// The one entry point: GET reads, POST writes (JSON body, same-origin is enforced by the transport).
pub fn handle_request(mode: &Mode, method: &str, target: &str, content_type: Option<&str>, body: &[u8], now: chrono::DateTime<chrono::Utc>) -> Response {
    let (path, query) = target.split_once('?').unwrap_or((target, ""));
    if method == "POST" {
        const LEGACY: [&str; 7] = ["/api/local-run/start", "/api/local-run/stop", "/api/local-run/seed", "/api/local-run/plan", "/api/ladder/start", "/api/ladder/stop", "/api/ladder/loop"];
        const KNOWN: [&str; 18] = ["/api/gallery/reopen", "/api/gallery/retry", "/api/gallery/unapprove", "/api/gallery/processes", "/api/gallery/review", "/api/gallery/regenerate", "/api/gallery/calibrate", "/api/gallery/policy", "/api/gallery/autoapprove", "/api/backlog", "/api/backlog/sync", "/api/backlog/publish", "/api/pipeline/plan", "/api/pipeline/start", "/api/pipeline/stop", "/api/pipeline/integrate", "/api/pipeline/gatefix", "/api/ladder/integrate"];
        let Mode::Cvs2(root) = mode else { return Response::empty(501) };
        if LEGACY.contains(&path) || path == "/api/ladder/integrate" {
            return legacy();
        }
        if !KNOWN.contains(&path) {
            return Response::empty(501);
        }
        // Writes need a JSON body of 1..=1,000,000 bytes (no simple cross-site form posts).
        if content_type.map_or(true, |c| c.split(';').next().unwrap_or("").trim() != "application/json") || body.is_empty() || body.len() > 1_000_000 {
            crate::errlog::record(root, &format!("POST {path}"), Some(400), "request needs Content-Type application/json and a body of 1 to 1,000,000 bytes");
            return Response::empty(400);
        }
        let reply = match path {
            "/api/gallery/review" => crate::gallery::review(root, crate::gallery::coord_addr(), body),
            "/api/gallery/regenerate" => crate::gallery::regenerate(crate::gallery::coord_addr(), body),
            "/api/gallery/processes" => crate::hdpipe::action(root, body),
            "/api/gallery/reopen" | "/api/gallery/retry" => crate::gallery::reopen_retry(crate::gallery::coord_addr(), &path[13..], body),
            "/api/gallery/unapprove" => crate::gallery::unapprove(root, crate::gallery::coord_addr(), body),
            "/api/gallery/calibrate" | "/api/gallery/policy" | "/api/gallery/autoapprove" => {
                crate::gallery::automation_post(crate::gallery::coord_addr(), &path[13..], body)
            }
            "/api/backlog" => crate::backlog::save(root, body),
            "/api/backlog/sync" => crate::backlog::sync(root),
            "/api/backlog/publish" => crate::backlog::publish(root),
            p => {
                let c = crate::control::controller(root);
                match p {
                    "/api/pipeline/plan" => c.pipeline_plan(body),
                    "/api/pipeline/start" => c.pipeline_start(body),
                    "/api/pipeline/stop" => c.pipeline_stop(body),
                    "/api/pipeline/gatefix" => c.pipeline_gatefix(body),
                    _ => c.pipeline_integrate(body),
                }
            }
        };
        if reply.0 >= 400 {
            let msg = reply.1["error"].as_str().or(reply.1["code"].as_str()).unwrap_or("request refused");
            crate::errlog::record(root, &format!("POST {path}"), Some(reply.0), msg);
        }
        return Response::json(reply.0, &reply.1);
    }
    let q = parse_query(query);
    match mode {
        Mode::Cvs2(root) => get_cvs2(root, path, &q, now),
        Mode::Json(adapter, page_root) => get_json(adapter, page_root, path, &q),
    }
}

/// The dashboard page shipped inside the binary: a standalone `--project-json` project has no checkout around it.
const EMBEDDED_PAGE: &[u8] = include_bytes!("../../../../docs/matching-dashboard.html");

fn page(root: &Path) -> Response {
    let body = std::fs::read(root.join("docs/matching-dashboard.html")).unwrap_or_else(|_| EMBEDDED_PAGE.to_vec());
    Response { status: 200, content_type: "text/html; charset=utf-8", body, script_src: "'unsafe-inline'", location: None }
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
        "/api/pipeline/status" => Response::json(200, &crate::control::controller(root).status()),
        "/api/pipeline/targets" => match pipeline::pipeline_targets(&cx.store, q, cx.now) {
            Some(v) => Response::json(200, &v),
            None => Response::empty(400),
        },
        "/api/pipeline/errors" => Response::json(200, &json!({"log": crate::errlog::FILE, "errors": crate::errlog::recent(root, 50)})),
        "/api/backlog/status" => Response::json(200, &crate::backlog::status(root)),
        "/api/backlog" => Response::json(200, &backlog_hashes(root)),
        "/api/gallery/processes" => Response::json(200, &crate::hdpipe::status(root)),
        "/api/gallery/processes/log" => {
            let (st, v) = crate::hdpipe::log(root, q.get("name").map(String::as_str).unwrap_or(""), q.get("lines").and_then(|v| v.parse().ok()).unwrap_or(200));
            Response::json(st, &v)
        }
        "/api/gallery/automation" => {
            let (st, v) = crate::gallery::automation(crate::gallery::coord_addr());
            Response::json(st, &v)
        }
        "/api/gallery/groups" => Response::json(200, &crate::gallery::groups(root, q.contains_key("refresh"))),
        "/api/gallery/items" => {
            let num = |k: &str, d: usize| q.get(k).and_then(|v| v.parse().ok()).unwrap_or(d);
            let arg = |k: &str| q.get(k).map(String::as_str).unwrap_or("");
            let addr = crate::gallery::coord_addr();
            Response::json(200, &crate::gallery::items_review(root, addr, arg("group"), arg("class"), arg("state"), arg("key"), num("offset", 0), num("limit", 300)))
        }
        "/gallery" => Response { status: 308, content_type: "text/plain", body: vec![], script_src: "'unsafe-inline'", location: Some("/gallery/") },
        "/gallery/" | "/gallery/index.html" => match std::fs::read(root.join("docs/hd-gallery.html")) {
            Ok(body) => Response { status: 200, content_type: "text/html; charset=utf-8", body, script_src: "'unsafe-inline'", location: None },
            Err(_) => Response::empty(404),
        },
        p if p.starts_with("/gallery/orig/") || p.starts_with("/gallery/hd/") || p.starts_with("/gallery/cand/") => {
            let (dir, key) = if let Some(k) = p.strip_prefix("/gallery/orig/") {
                (crate::gallery::ORIG_DIR, k)
            } else if let Some(k) = p.strip_prefix("/gallery/cand/") {
                (crate::gallery::CAND_DIR, k)
            } else {
                (crate::gallery::HD_DIR, &p[12..])
            };
            let key = decode(key);
            match crate::gallery::safe_path(&root.join(dir), &key).and_then(|f| std::fs::read(f).ok()) {
                Some(body) => Response { status: 200, content_type: "image/png", body, script_src: "'unsafe-inline'", location: None },
                None => Response::empty(404),
            }
        }
        // D60 hitbox viewer: the page, and its data from `python3 tools/framedata.py viewer` (disc-derived, gitignored);
        // sprites come through /gallery/orig/ss/<set>/frames/NNNN.png.
        "/hitbox" => Response { status: 308, content_type: "text/plain", body: vec![], script_src: "'unsafe-inline'", location: Some("/hitbox/") },
        "/hitbox/" | "/hitbox/index.html" => match std::fs::read(root.join("docs/hitbox-viewer.html")) {
            Ok(body) => Response { status: 200, content_type: "text/html; charset=utf-8", body, script_src: "'unsafe-inline'", location: None },
            Err(_) => Response::empty(404),
        },
        "/hitbox/data.json" => match std::fs::read(root.join(HITBOX_DATA)) {
            Ok(body) => Response { status: 200, content_type: "application/json; charset=utf-8", body, script_src: "'unsafe-inline'", location: None },
            Err(_) => Response::empty(404),
        },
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

/// D60: hitbox viewer data, written by `tools/framedata.py viewer` (relative to the checkout).
pub const HITBOX_DATA: &str = "assets/fd/viewer.json";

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
