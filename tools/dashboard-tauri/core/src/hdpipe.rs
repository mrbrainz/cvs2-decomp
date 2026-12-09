//! HD pipeline processes for the gallery panel: status, start and stop of the coordinator and both workers through
//! tools/hd_pipeline.sh. The app starts them with `--background`: no Terminal window, each process logging to
//! <run dir>/<name>.log (served by `log`). macOS Local Network privacy lets a process reach the LAN only through an
//! app allowed to; processes the app starts count as the app's (its SSH to the Mini works), and they keep running
//! after the app quits. Stop is Ctrl-C (SIGTERM after 10 s). Start and stop need run control. Status is cached and
//! refreshed off the request path (it asks the Mini over SSH); one start or stop runs at a time, its output kept. The
//! coordinator's last contact with each worker (GET /api/status) is reported beside the script's view.
use serde_json::{json, Value};
use std::path::Path;
use std::sync::Mutex;
use std::time::{Duration, Instant};

const SCRIPT: &str = "tools/hd_pipeline.sh";
const FRESH: Duration = Duration::from_secs(8);

#[derive(Default)]
struct St {
    status: Value,
    checked: Option<Instant>,
    refreshing: bool,
    action: Value,
}

static ST: Mutex<Option<St>> = Mutex::new(None);

fn with<R>(f: impl FnOnce(&mut St) -> R) -> R {
    let mut g = ST.lock().unwrap_or_else(|e| e.into_inner());
    f(g.get_or_insert_with(St::default))
}

fn tail(s: &str, n: usize) -> String {
    let lines: Vec<&str> = s.lines().collect();
    lines[lines.len().saturating_sub(n)..].join("\n")
}

/// Start a background `hd_pipeline.sh status --json` unless one is running.
pub fn refresh(root: &Path) {
    if with(|s| std::mem::replace(&mut s.refreshing, true)) {
        return;
    }
    let root = root.to_path_buf();
    std::thread::spawn(move || {
        let r = crate::control::run_capture(&root, &["bash", SCRIPT, "status", "--json"], &[], Duration::from_secs(30));
        let v = match r {
            Some((0, out)) => match out.lines().rev().find(|l| l.starts_with('{')).map(serde_json::from_str::<Value>) {
                Some(Ok(v)) => v,
                _ => json!({"error": format!("unreadable status: {}", tail(&out, 3))}),
            },
            Some((c, out)) => json!({"error": format!("status exited {c}: {}", tail(&out, 3))}),
            None => json!({"error": "status timed out after 30 s"}),
        };
        with(|s| {
            s.status = v;
            s.checked = Some(Instant::now());
            s.refreshing = false;
        });
    });
}

/// GET /api/gallery/processes: the last status (refreshed in the background when older than 8 s), its age, the
/// running or last start/stop, and whether run control is on.
pub fn status(root: &Path) -> Value {
    let enabled = crate::control::controller(root).enabled;
    let (stale, mut v) = with(|s| {
        (s.checked.map_or(true, |t| t.elapsed() > FRESH),
         json!({"processes": s.status, "age_s": s.checked.map(|t| t.elapsed().as_secs()), "refreshing": s.refreshing,
                "action": s.action}))
    });
    if stale {
        refresh(root);
        v["refreshing"] = json!(true);
    }
    // The coordinator's own view of the workers: last contact per worker name (seconds ago).
    v["workers"] = match crate::gallery::coord_addr().and_then(|a| crate::gallery::coord_call(a, "GET", "/api/status", None)) {
        Ok((200, st)) => {
            let now = chrono::Utc::now().timestamp() as f64;
            let mut m = serde_json::Map::new();
            for w in st["workers"].as_array().map(Vec::as_slice).unwrap_or(&[]) {
                if let (Some(n), Some(t)) = (w["name"].as_str(), w["last_seen"].as_f64()) {
                    m.insert(n.to_string(), json!((now - t).max(0.0).round()));
                }
            }
            Value::Object(m)
        }
        _ => Value::Null,
    };
    v["enabled"] = json!(enabled);
    v
}

/// POST /api/gallery/processes {action: start|stop, what: all|coord|main|mini, local?}: runs hd_pipeline.sh in the
/// background (start waits for the coordinator, and for ComfyUI on a worker's Mac); the panel polls `status`.
pub fn action(root: &Path, body: &[u8]) -> (u16, Value) {
    let bad = |m: &str| (400, json!({"error": m}));
    let Ok(Value::Object(v)) = serde_json::from_slice::<Value>(body) else { return bad("body must be a JSON object") };
    if let Some(k) = v.keys().find(|k| !matches!(k.as_str(), "action" | "what" | "local")) {
        return bad(&format!("unknown field {k}"));
    }
    let act = match v.get("action").and_then(Value::as_str) {
        Some(a @ ("start" | "stop")) => a.to_string(),
        _ => return bad("action is start or stop"),
    };
    let what = match v.get("what").and_then(Value::as_str) {
        Some(w @ ("all" | "coord" | "main" | "mini")) => w.to_string(),
        _ => return bad("what is all, coord, main or mini"),
    };
    let local = match v.get("local") {
        None | Some(Value::Null) => false,
        Some(Value::Bool(b)) => *b,
        _ => return bad("local must be true or false"),
    };
    if !crate::control::controller(root).enabled {
        return (403, json!({"error": "run control is off: open the dashboard app from its build folder, or start the Python dashboard with --allow-local-run"}));
    }
    let started = with(|s| {
        if s.action["state"] == "running" {
            return Err(format!("{} {} is still running", s.action["action"].as_str().unwrap_or(""), s.action["what"].as_str().unwrap_or("")));
        }
        s.action = json!({"action": act, "what": what, "local": local, "state": "running",
                          "started": chrono::Utc::now().to_rfc3339(), "t0": chrono::Utc::now().timestamp()});
        Ok(s.action.clone())
    });
    let started = match started {
        Ok(a) => a,
        Err(e) => return (409, json!({"error": e})),
    };
    let root = root.to_path_buf();
    std::thread::spawn(move || {
        let mut args = vec!["bash", SCRIPT, act.as_str(), what.as_str()];
        if act == "start" {
            args.push("--background");
            if local {
                args.push("--local");
            }
        }
        let r = crate::control::run_capture(&root, &args, &[], Duration::from_secs(420));
        with(|s| {
            let (state, code, out) = match r {
                Some((0, out)) => ("done", 0, out),
                Some((c, out)) => ("failed", c, out),
                None => ("failed", -1, "timed out after 420 s".to_string()),
            };
            let t0 = s.action["t0"].as_i64().unwrap_or(0);
            s.action["state"] = json!(state);
            s.action["code"] = json!(code);
            s.action["output"] = json!(tail(&out, 12));
            s.action["seconds"] = json!(chrono::Utc::now().timestamp() - t0);
            s.checked = None; // status is stale now
        });
        refresh(&root);
    });
    (200, json!({"ok": true, "action": started}))
}

/// GET /api/gallery/processes/log?name=coord|main|mini: the end of that process's log (<run dir>/<name>.log, the
/// run dir from the last status), at most `lines` lines (default 200) from its last 256 KB.
pub fn log(root: &Path, name: &str, lines: usize) -> (u16, Value) {
    if !matches!(name, "coord" | "main" | "mini") {
        return (400, json!({"error": "name is coord, main or mini"}));
    }
    let dir = with(|s| s.status["run_dir"].as_str().map(str::to_string));
    let Some(dir) = dir else { return (503, json!({"error": "no status yet (the run folder is not known)"})) };
    let path = root.join(&dir).join(format!("{name}.log")); // an absolute run dir replaces root
    let Ok(mut f) = std::fs::File::open(&path) else {
        return (200, json!({"name": name, "path": path, "text": "", "missing": true}));
    };
    use std::io::{Read, Seek, SeekFrom};
    let len = f.metadata().map(|m| m.len()).unwrap_or(0);
    let _ = f.seek(SeekFrom::Start(len.saturating_sub(256 * 1024)));
    let mut buf = Vec::new();
    let _ = f.read_to_end(&mut buf);
    let text = String::from_utf8_lossy(&buf);
    (200, json!({"name": name, "path": path, "bytes": len, "text": tail(&text, lines.clamp(1, 2000))}))
}
