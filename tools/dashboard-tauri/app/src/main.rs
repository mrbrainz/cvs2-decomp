//! Tauri v2 shell (R148). The window loads the custom `cvs2://` origin, so the unmodified
//! docs/matching-dashboard.html and docs/backlogs.html (served as /backlog/) call /api/* on the
//! same origin; every request is answered in-process by cvs2_dashboard_core::server::handle
//! (no HTTP listener).
//! Flags: `--root DIR`, `--project-json FILE` (standalone Contract 1.0 project, no Python or checkout),
//! `--allow-local-run`, `--local-row-owner NAME`.
#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

use cvs2_dashboard_core::{contract::JsonAdapter, server};
use std::path::PathBuf;
use std::sync::Arc;
use tauri::{http, Manager, WebviewUrl, WebviewWindowBuilder};

/// `--flag VALUE` from the command line.
fn arg_value(flag: &str) -> Option<String> {
    std::env::args().skip_while(|a| a != flag).nth(1)
}

fn looks_like_checkout(dir: &std::path::Path) -> bool {
    dir.join("CONTEXT.md").is_file() && dir.join("docs/matching-dashboard.html").is_file()
}

/// `--root DIR`, `CVS2_ROOT`, then the checkout above the working directory, then the one above this
/// executable (a Finder-launched .app starts in `/`; the bundle lives under tools/dashboard-tauri/target).
fn find_root() -> PathBuf {
    if let Some(r) = arg_value("--root").or_else(|| std::env::var("CVS2_ROOT").ok()) {
        return PathBuf::from(r);
    }
    let starts = [std::env::current_dir().ok(), std::env::current_exe().ok().and_then(|e| e.parent().map(PathBuf::from))];
    for start in starts.into_iter().flatten() {
        let mut dir = start;
        loop {
            if looks_like_checkout(&dir) {
                return dir;
            }
            if !dir.pop() {
                break;
            }
        }
    }
    std::env::current_dir().unwrap_or_default()
}

fn focus_main(app: &tauri::AppHandle) {
    if let Some(w) = app.get_webview_window("main") {
        let _ = w.unminimize();
        let _ = w.show();
        let _ = w.set_focus();
    }
}

fn main() {
    let root = find_root();
    let project = arg_value("--project-json").map(PathBuf::from);
    if project.is_none() {
        let allow = std::env::args().any(|a| a == "--allow-local-run") || std::env::var("CVS2_ALLOW_LOCAL_RUN").map_or(false, |v| v == "1");
        let owner = arg_value("--local-row-owner").or_else(|| std::env::var("CVS2_LOCAL_ROW_OWNER").ok());
        let control = cvs2_dashboard_core::control::configure(&root, allow, owner);
        control.set_built_sources(include_str!(concat!(env!("OUT_DIR"), "/built_sources.txt")));  // R158
        control.restore();
    }
    let mode = Arc::new(match project {
        Some(p) => server::Mode::Json(JsonAdapter::new(&p), root),
        None => server::Mode::Cvs2(root),
    });
    // Windows and Android serve custom protocols as http://<scheme>.localhost.
    let origin = if cfg!(any(windows, target_os = "android")) { "http://cvs2.localhost/" } else { "cvs2://localhost/" };
    tauri::Builder::default()
        // A second launch focuses the running window instead of opening another (one dashboard per user session).
        .plugin(tauri_plugin_single_instance::init(|app, _argv, _cwd| focus_main(app)))
        .plugin(tauri_plugin_window_state::Builder::default().build())
        .register_asynchronous_uri_scheme_protocol("cvs2", move |_ctx, request, responder| {
            let mode = mode.clone();
            // Heavy routes (git, ELF scan) must not block the UI thread.
            std::thread::spawn(move || {
                let target = request.uri().path_and_query().map(|p| p.as_str().to_string()).unwrap_or_else(|| "/".into());
                if let Some(msg) = target.strip_prefix("/__selftest?").filter(|_| std::env::var("CVS2_SELFTEST").is_ok()) {
                    println!("SELFTEST {msg}");
                    responder.respond(http::Response::builder().status(204).body(Vec::new()).unwrap());
                    return;
                }
                let ctype = request.headers().get("content-type").and_then(|v| v.to_str().ok()).map(str::to_string);
                let r = server::handle_with_body(&mode, request.method().as_str(), &target, ctype.as_deref(), request.body());
                let mut b = http::Response::builder()
                    .status(r.status)
                    .header("Content-Type", r.content_type)
                    .header("Cache-Control", "no-store")
                    .header("X-Content-Type-Options", "nosniff")
                    .header("Content-Security-Policy", r.csp())
                    .header("Access-Control-Allow-Origin", "*");
                if let Some(l) = r.location {
                    b = b.header("Location", l);
                }
                responder.respond(b.body(r.body).unwrap());
            });
        })
        .setup(move |app| {
            let window = WebviewWindowBuilder::new(app, "main", WebviewUrl::External(origin.parse().unwrap()))
                .title("CVS2 Matching Dashboard")
                .inner_size(1360.0, 900.0)
                .build()?;
            if std::env::var("CVS2_SELFTEST").is_ok() {
                // Smoke test: the page's own fetch() must reach the native router through the cvs2 protocol.
                std::thread::spawn(move || {
                    std::thread::sleep(std::time::Duration::from_secs(8));
                    let script = if std::env::var("CVS2_SELFTEST").as_deref() == Ok("contract") {
                        // standalone --project-json window: the contract routes and the embedded page
                        "(async()=>{const s=await (await fetch('/api/v1/snapshot')).json();\
                         await fetch('/__selftest?'+encodeURIComponent('contract='+s.document.contract_version+' errors='+Object.keys(s.errors).length+' panels='+Object.keys(s.document.panels).length+' title='+document.title+' page='+location.href))})().catch(e=>fetch('/__selftest?FAIL '+e))"
                    } else {
                        "(async()=>{const r=await fetch('/api/pipeline/status');const j=await r.json();\
                         const b=await (await fetch('/api/backlog/status')).json();\
                         const t=await (await fetch('/backlog/')).text();\
                         await fetch('/__selftest?'+encodeURIComponent('status='+r.status+' rows='+j.rows.length+' tiers='+j.tiers.length+' backlog_keys='+Object.keys(b).join(',')+' board_html='+t.length+' page='+location.href))})().catch(e=>fetch('/__selftest?FAIL '+e))"
                    };
                    let _ = window.eval(script);
                    std::thread::sleep(std::time::Duration::from_secs(8));
                    std::process::exit(0);
                });
            }
            Ok(())
        })
        .run(tauri::generate_context!())
        .expect("error while running the dashboard");
}
