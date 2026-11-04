//! Standalone loopback server / snapshot printer. `cvs2-dashboard --port 8766` serves the unmodified
//! docs/matching-dashboard.html and docs/backlogs.html (as /backlog/) from this checkout.
use cvs2_dashboard_core::{contract::JsonAdapter, http, server::Mode};
use std::path::PathBuf;
use std::sync::Arc;

fn main() {
    let mut args = std::env::args().skip(1);
    let (mut root, mut port, mut project, mut snapshot, mut contract) = (None, 8766u16, None, false, false);
    let (mut allow, mut row_owner) = (std::env::var("CVS2_ALLOW_LOCAL_RUN").map_or(false, |v| v == "1"), std::env::var("CVS2_LOCAL_ROW_OWNER").ok());
    while let Some(a) = args.next() {
        match a.as_str() {
            "--root" => root = args.next().map(PathBuf::from),
            "--port" => port = args.next().and_then(|p| p.parse().ok()).unwrap_or(port),
            "--project-json" => project = args.next().map(PathBuf::from),
            "--snapshot" => snapshot = true,
            "--contract" => contract = true,
            "--allow-local-run" => allow = true,
            "--local-row-owner" => row_owner = args.next(),
            _ => {
                eprintln!("usage: cvs2-dashboard [--root DIR] [--port N] [--project-json FILE] [--allow-local-run] [--local-row-owner NAME] [--snapshot [--contract]]");
                std::process::exit(2);
            }
        }
    }
    let root = root.unwrap_or_else(find_root);
    let mode = match &project {
        Some(p) => Mode::Json(JsonAdapter::new(p), root.clone()),
        None => Mode::Cvs2(root.clone()),
    };
    if snapshot {
        let path = if contract || project.is_some() { "/api/v1/snapshot" } else { "/api/status" };
        let r = cvs2_dashboard_core::server::handle(&mode, "GET", path);
        println!("{}", String::from_utf8_lossy(&r.body));
        std::process::exit(if r.status == 200 { 0 } else { 1 });
    }
    if project.is_none() {
        cvs2_dashboard_core::control::configure(&root, allow, row_owner).restore();
    }
    let (addr, handle) = http::serve(Arc::new(mode), port).expect("cannot bind 127.0.0.1");
    println!("Matching dashboard (native): http://{addr}/  (Ctrl-C to stop)");
    handle.join().ok();
}

fn find_root() -> PathBuf {
    let mut dir = std::env::current_dir().unwrap();
    loop {
        if dir.join("CONTEXT.md").is_file() && dir.join("docs/matching-dashboard.html").is_file() {
            return dir;
        }
        if !dir.pop() {
            return std::env::current_dir().unwrap();
        }
    }
}
