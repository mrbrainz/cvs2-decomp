//! Tauri v2 shell (R148). The window loads the custom `cvs2://` origin, so the unmodified
//! docs/matching-dashboard.html and docs/backlogs.html (served as /backlog/) call /api/* on the
//! same origin; every request is answered in-process by cvs2_dashboard_core::server::handle
//! (no HTTP listener). Read-only: write routes answer 501 until R149.
#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

use cvs2_dashboard_core::{contract::JsonAdapter, server};
use std::path::PathBuf;
use std::sync::Arc;
use tauri::{http, WebviewUrl, WebviewWindowBuilder};

fn find_root() -> PathBuf {
    if let Ok(r) = std::env::var("CVS2_ROOT") {
        return PathBuf::from(r);
    }
    let mut dir = std::env::current_dir().unwrap_or_default();
    loop {
        if dir.join("CONTEXT.md").is_file() && dir.join("docs/matching-dashboard.html").is_file() {
            return dir;
        }
        if !dir.pop() {
            return std::env::current_dir().unwrap_or_default();
        }
    }
}

fn main() {
    let root = find_root();
    let project = std::env::args().skip_while(|a| a != "--project-json").nth(1).map(PathBuf::from);
    if project.is_none() {
        let allow = std::env::var("CVS2_ALLOW_LOCAL_RUN").map_or(false, |v| v == "1");
        cvs2_dashboard_core::control::configure(&root, allow, std::env::var("CVS2_LOCAL_ROW_OWNER").ok()).restore();
    }
    let mode = Arc::new(match project {
        Some(p) => server::Mode::Json(JsonAdapter::new(&p), root),
        None => server::Mode::Cvs2(root),
    });
    // Windows and Android serve custom protocols as http://<scheme>.localhost.
    let origin = if cfg!(any(windows, target_os = "android")) { "http://cvs2.localhost/" } else { "cvs2://localhost/" };
    tauri::Builder::default()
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
                    let _ = window.eval(
                        "(async()=>{const r=await fetch('/api/pipeline/status');const j=await r.json();\
                         const b=await (await fetch('/api/backlog/status')).json();\
                         const t=await (await fetch('/backlog/')).text();\
                         await fetch('/__selftest?'+encodeURIComponent('status='+r.status+' rows='+j.rows.length+' tiers='+j.tiers.length+' backlog_keys='+Object.keys(b).join(',')+' board_html='+t.length+' page='+location.href))})().catch(e=>fetch('/__selftest?FAIL '+e))",
                    );
                    std::thread::sleep(std::time::Duration::from_secs(8));
                    std::process::exit(0);
                });
            }
            Ok(())
        })
        .run(tauri::generate_context!())
        .expect("error while running the dashboard");
}
