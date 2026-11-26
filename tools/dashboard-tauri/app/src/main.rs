//! Tauri v2 shell (R148). The window loads the custom `cvs2://` origin, so the unmodified
//! docs/matching-dashboard.html and docs/backlogs.html (served as /backlog/) call /api/* on the
//! same origin; every request is answered in-process by cvs2_dashboard_core::server::handle
//! (no HTTP listener).
//! Flags: `--root DIR`, `--project-json FILE` (standalone Contract 1.0 project, no Python or checkout),
//! `--allow-local-run`, `--no-local-run`, `--local-row-owner NAME`.
//! Opened directly (Finder, Dock, `open`), the app does what Matching Dashboard.command does: it finds the checkout
//! above its own bundle, takes the login shell's PATH (python3, node, cargo), turns run control on when it is that
//! checkout's own build, and rebuilds itself in the background when its sources changed, then reopens.
//! A copy of the .app outside the checkout's build folder does none of the last two (run control stays off).
#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

use cvs2_dashboard_core::{contract::JsonAdapter, server};
use std::path::{Path, PathBuf};
use std::process::Stdio;
use std::sync::Arc;
use std::time::Duration;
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

/// A Finder-launched app gets PATH=/usr/bin:/bin:/usr/sbin:/sbin, so python3, node and cargo (Homebrew, rustup) are
/// missing for run control and rebuilds. Put the login shell's PATH (5 s at most) and the usual tool folders first.
fn adopt_login_path() {
    if !cfg!(target_os = "macos") {
        return;
    }
    let shell = std::env::var("SHELL").unwrap_or_else(|_| "/bin/zsh".into());
    let (tx, rx) = std::sync::mpsc::channel();
    std::thread::spawn(move || {
        let out = std::process::Command::new(shell).args(["-l", "-c", "printf %s \"$PATH\""])
            .stdin(Stdio::null()).stderr(Stdio::null()).output();
        let _ = tx.send(out.ok().filter(|o| o.status.success()).map(|o| String::from_utf8_lossy(&o.stdout).trim().to_string()));
    });
    let login = rx.recv_timeout(Duration::from_secs(5)).ok().flatten().unwrap_or_default();
    let home = std::env::var("HOME").unwrap_or_default();
    let usual = ["/opt/homebrew/bin".to_string(), "/opt/homebrew/sbin".into(), "/usr/local/bin".into(), format!("{home}/.cargo/bin")];
    let current = std::env::var("PATH").unwrap_or_default();
    let mut parts: Vec<String> = vec![];
    for p in login.split(':').map(str::to_string).chain(usual).chain(current.split(':').map(str::to_string)) {
        if !p.is_empty() && !parts.contains(&p) {
            parts.push(p);
        }
    }
    std::env::set_var("PATH", parts.join(":"));
}

/// The .app bundle this executable runs from when it is the checkout's own build (under tools/dashboard-tauri/target).
fn own_bundle(root: &Path) -> Option<PathBuf> {
    let exe = std::env::current_exe().ok()?.canonicalize().ok()?;
    let bundle = exe.ancestors().nth(3)?.to_path_buf(); // X.app/Contents/MacOS/bin
    let target = root.join("tools/dashboard-tauri/target").canonicalize().ok()?;
    (bundle.extension().map_or(false, |e| e == "app") && bundle.starts_with(target)).then_some(bundle)
}

fn set_rebuild_note(note: &str) {
    *cvs2_dashboard_core::control::REBUILD_NOTE.lock().unwrap_or_else(|e| e.into_inner()) = Some(note.to_string());
}

/// Matching Dashboard.command rebuilds a stale app before opening it. Opened directly, the app does the same in the
/// background (`cargo tauri build --bundles app`, log in try/dashboard-build.log) and then quits and reopens itself;
/// a failed build keeps this one running. CVS2_DASHBOARD_NO_BUILD=1 turns it off.
fn rebuild_when_stale(app: tauri::AppHandle, root: PathBuf, bundle: PathBuf) {
    std::thread::spawn(move || {
        set_rebuild_note("Rebuilding it in the background (try/dashboard-build.log); it reopens when the build is done.");
        let log = std::fs::create_dir_all(root.join("try")).and_then(|_| std::fs::File::create(root.join("try/dashboard-build.log")));
        let mut cmd = std::process::Command::new("cargo");
        cmd.args(["tauri", "build", "--bundles", "app"]).current_dir(root.join("tools/dashboard-tauri")).stdin(Stdio::null());
        if let Ok(f) = log {
            if let Ok(f2) = f.try_clone() {
                cmd.stdout(f).stderr(f2);
            }
        }
        match cmd.status() {
            Ok(st) if st.success() => {
                let script = "while kill -0 \"$1\" 2>/dev/null; do sleep 0.2; done; exec open \"$2\"";
                let spawned = std::process::Command::new("/bin/sh")
                    .args(["-c", script, "sh", &std::process::id().to_string(), &bundle.to_string_lossy()])
                    .stdin(Stdio::null()).stdout(Stdio::null()).stderr(Stdio::null()).spawn();
                if spawned.is_ok() {
                    app.exit(0);
                } else {
                    set_rebuild_note("Rebuilt: quit the app and open it again.");
                }
            }
            _ => set_rebuild_note("The rebuild failed (see try/dashboard-build.log): fix it, or quit and use Matching Dashboard.command."),
        }
    });
}

fn focus_main(app: &tauri::AppHandle) {
    if let Some(w) = app.get_webview_window("main") {
        let _ = w.unminimize();
        let _ = w.show();
        let _ = w.set_focus();
    }
}

fn main() {
    adopt_login_path();
    let root = find_root();
    let project = arg_value("--project-json").map(PathBuf::from);
    let bundle = own_bundle(&root);
    let mut stale = false;
    if project.is_none() {
        // Run control: on for the checkout's own build (as Matching Dashboard.command passes --allow-local-run),
        // or with --allow-local-run / CVS2_ALLOW_LOCAL_RUN=1; --no-local-run or CVS2_ALLOW_LOCAL_RUN=0 turn it off.
        let env = std::env::var("CVS2_ALLOW_LOCAL_RUN").ok();
        let allow = !(std::env::args().any(|a| a == "--no-local-run") || env.as_deref() == Some("0"))
            && (std::env::args().any(|a| a == "--allow-local-run") || env.as_deref() == Some("1") || bundle.is_some());
        let owner = arg_value("--local-row-owner").or_else(|| std::env::var("CVS2_LOCAL_ROW_OWNER").ok());
        let control = cvs2_dashboard_core::control::configure(&root, allow, owner);
        control.set_built_sources(include_str!(concat!(env!("OUT_DIR"), "/built_sources.txt")));  // R158
        control.restore();
        stale = control.rebuild_reason().is_some();
    }
    let rebuild = (stale && std::env::var("CVS2_DASHBOARD_NO_BUILD").as_deref() != Ok("1") && std::env::var("CVS2_SELFTEST").is_err())
        .then(|| bundle.clone()).flatten();
    let rebuild_root = root.clone();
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
            if let Some(b) = rebuild.clone() {
                rebuild_when_stale(app.handle().clone(), rebuild_root.clone(), b);
            }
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
