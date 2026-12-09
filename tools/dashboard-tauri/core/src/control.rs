//! Native run control (R149): pipeline plan / start / stop / integrate, in Rust.
//!
//! Rust owns everything that makes a run safe: the per-process token, the spend confirmation, the
//! Matching-row ownership check, the OS file lock that outlives this process, child process groups,
//! and the run records in matching.db. *Which* functions a run takes is matching-domain logic that lives
//! in tools/ (see helpers/control_helper.py); the spawned work (match_ladder.py, match_daemon.py,
//! matching.py) is the same Python as before. Behaviour and JSON follow `Cvs2Adapter` in
//! tools/match_dashboard_cvs2.py.
use crate::{db, pipeline, util};
use serde_json::{json, Value};
use std::collections::HashSet;
use std::fs::File;
use std::io::{Read, Write};
use std::path::{Path, PathBuf};
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::{Arc, Mutex, OnceLock};
use std::time::{Duration, Instant, SystemTime, UNIX_EPOCH};

pub const NEEDS_TOKEN: &str = "Local-run token required.";
const PROVIDERS: [&str; 3] = ["codex", "claude", "gemini"];

type Reply = (u16, Value);

fn err(code: u16, msg: impl Into<String>) -> Reply {
    (code, json!({ "error": msg.into() }))
}

fn now_iso() -> String {
    chrono::Utc::now().to_rfc3339_opts(chrono::SecondsFormat::Micros, false)
}

fn epoch() -> f64 {
    SystemTime::now().duration_since(UNIX_EPOCH).map(|d| d.as_secs_f64()).unwrap_or(0.0)
}

fn is_int(v: &Value) -> bool {
    v.is_i64() || v.is_u64()
}

fn int_in(v: Option<&Value>, default: i64, lo: i64, hi: i64) -> Option<i64> {
    let v = v.cloned().unwrap_or(json!(default));
    if is_int(&v) { v.as_i64().filter(|n| (lo..=hi).contains(n)) } else { None }
}

fn tail(s: &str, n: usize) -> String {
    let c: Vec<char> = s.chars().collect();
    c[c.len().saturating_sub(n)..].iter().collect()
}

fn redact(s: &str) -> String {
    util::redact_str(s)
}

fn provider_name(p: &str) -> &'static str {
    match p {
        "claude" => "Claude",
        "gemini" => "Gemini",
        _ => "Codex",
    }
}

// ---------------------------------------------------------------- processes

/// A child we started (or re-adopted after a restart). `done` flips when it has exited.
#[derive(Clone)]
pub struct Proc {
    pub pid: u32,
    done: Arc<AtomicBool>,
    code: Arc<Mutex<Option<i32>>>,
}

impl Proc {
    pub fn running(&self) -> bool {
        !self.done.load(Ordering::SeqCst)
    }
    pub fn exit_code(&self) -> Option<i32> {
        *self.code.lock().unwrap()
    }
    pub fn wait(&self) -> Option<i32> {
        while self.running() {
            std::thread::sleep(Duration::from_millis(20));
        }
        self.exit_code()
    }
    /// Ask the whole process group to stop (SIGINT on POSIX; `taskkill /T` on Windows, UNVERIFIED there).
    pub fn interrupt_group(&self) {
        terminate_group(self.pid);
    }
}

#[cfg(unix)]
pub fn terminate_group(pid: u32) {
    unsafe { libc::killpg(pid as i32, libc::SIGINT) };
}
#[cfg(windows)]
pub fn terminate_group(pid: u32) {
    let _ = std::process::Command::new("taskkill").args(["/PID", &pid.to_string(), "/T", "/F"]).output();
}

/// True while any process of the group still exists.
#[cfg(unix)]
pub fn group_alive(pid: u32) -> bool {
    unsafe { libc::killpg(pid as i32, 0) == 0 || std::io::Error::last_os_error().raw_os_error() == Some(libc::EPERM) }
}
#[cfg(windows)]
pub fn group_alive(_pid: u32) -> bool {
    false
}

#[cfg(unix)]
fn pid_alive(pid: u32) -> bool {
    unsafe { libc::kill(pid as i32, 0) == 0 || std::io::Error::last_os_error().raw_os_error() == Some(libc::EPERM) }
}
#[cfg(windows)]
fn pid_alive(_pid: u32) -> bool {
    false
}

/// Start `args` in a new process group, output to `log`. `keep` is inherited by the child (the run's file lock).
pub fn spawn_proc(
    args: &[String],
    cwd: &Path,
    log: &Path,
    env: &[(&str, String)],
    keep: Option<&File>,
    on_exit: Box<dyn FnOnce(Option<i32>) + Send>,
) -> std::io::Result<Proc> {
    let out = File::create(log)?;
    let mut cmd = std::process::Command::new(&args[0]);
    cmd.args(&args[1..]).current_dir(cwd).stdin(std::process::Stdio::null()).stdout(out.try_clone()?).stderr(out);
    for (k, v) in env {
        cmd.env(k, v);
    }
    #[cfg(unix)]
    {
        use std::os::unix::io::AsRawFd;
        use std::os::unix::process::CommandExt;
        cmd.process_group(0);
        if let Some(f) = keep {
            let fd = f.as_raw_fd();
            // std opens files close-on-exec; the run's lock must outlive this process, so the child keeps it.
            unsafe {
                cmd.pre_exec(move || {
                    libc::fcntl(fd, libc::F_SETFD, 0);
                    Ok(())
                });
            }
        }
    }
    #[cfg(windows)]
    {
        use std::os::windows::process::CommandExt;
        let _ = keep;
        cmd.creation_flags(0x0000_0200); // CREATE_NEW_PROCESS_GROUP
    }
    let mut child = cmd.spawn()?;
    let p = Proc { pid: child.id(), done: Arc::new(AtomicBool::new(false)), code: Arc::new(Mutex::new(None)) };
    let q = p.clone();
    std::thread::spawn(move || {
        let status = child.wait().ok();
        let code = status.and_then(|s| {
            #[cfg(unix)]
            {
                use std::os::unix::process::ExitStatusExt;
                s.code().or_else(|| s.signal().map(|n| -n))
            }
            #[cfg(not(unix))]
            {
                s.code()
            }
        });
        *q.code.lock().unwrap() = code;
        q.done.store(true, Ordering::SeqCst);
        on_exit(code);
    });
    Ok(p)
}

/// A daemon from an earlier dashboard process: only signal a PID whose command still names this manifest.
fn restored_identity(pid: u32, manifest: &Path) -> &'static str {
    match std::process::Command::new("ps").args(["-p", &pid.to_string(), "-o", "command="]).stdin(std::process::Stdio::null()).output() {
        Ok(o) if o.status.success() => {
            let s = String::from_utf8_lossy(&o.stdout);
            if s.contains("match_daemon.py") && s.contains(&manifest.to_string_lossy().to_string()) { "matched" } else { "different" }
        }
        Ok(_) => "dead",
        Err(_) => "unknown",
    }
}

fn adopt(pid: u32, manifest: PathBuf, on_exit: Box<dyn FnOnce(Option<i32>) + Send>) -> Proc {
    let p = Proc { pid, done: Arc::new(AtomicBool::new(false)), code: Arc::new(Mutex::new(None)) };
    let q = p.clone();
    std::thread::spawn(move || {
        while matches!(restored_identity(pid, &manifest), "matched" | "unknown") {
            std::thread::sleep(Duration::from_millis(250));
        }
        *q.code.lock().unwrap() = Some(0);
        q.done.store(true, Ordering::SeqCst);
        on_exit(Some(0));
    });
    p
}

/// Run to completion with a deadline (stdout + stderr, stripped). None = could not run / timed out.
pub(crate) fn run_capture(cwd: &Path, args: &[&str], env: &[(&str, String)], timeout: Duration) -> Option<(i32, String)> {
    let mut cmd = std::process::Command::new(args[0]);
    cmd.args(&args[1..]).current_dir(cwd).stdin(std::process::Stdio::null()).stdout(std::process::Stdio::piped()).stderr(std::process::Stdio::piped());
    for (k, v) in env {
        cmd.env(k, v);
    }
    let mut child = cmd.spawn().ok()?;
    let (mut so, mut se) = (child.stdout.take()?, child.stderr.take()?);
    let a = std::thread::spawn(move || {
        let mut s = String::new();
        let _ = so.read_to_string(&mut s);
        s
    });
    let b = std::thread::spawn(move || {
        let mut s = String::new();
        let _ = se.read_to_string(&mut s);
        s
    });
    let start = Instant::now();
    let status = loop {
        if let Ok(Some(s)) = child.try_wait() {
            break s;
        }
        if start.elapsed() > timeout {
            let _ = child.kill();
            let _ = child.wait();
            return None;
        }
        std::thread::sleep(Duration::from_millis(20));
    };
    let text = format!("{}{}", a.join().unwrap_or_default(), b.join().unwrap_or_default());
    Some((status.code().unwrap_or(-1), text.trim().to_string()))
}

// ------------------------------------------------------------------ store

fn rw(dir: &Path) -> Result<rusqlite::Connection, String> {
    let path = dir.join("matching.db");
    if !path.is_file() {
        return Err("matching.db does not exist yet".into());
    }
    let con = rusqlite::Connection::open(path).map_err(|e| e.to_string())?;
    con.busy_timeout(Duration::from_secs(30)).map_err(|e| e.to_string())?;
    Ok(con)
}

/// `match_db.runs_upsert`: create / update a `runs` row. Settings and summary are stored as sorted JSON like Python.
pub fn runs_upsert(dir: &Path, run_id: &str, cols: &[(&str, Value)]) -> Result<(), String> {
    let con = rw(dir)?;
    con.execute("INSERT OR IGNORE INTO runs(run_id,started_at) VALUES(?,?)", rusqlite::params![run_id, now_iso()]).map_err(|e| e.to_string())?;
    for (key, value) in cols {
        let (col, v) = match *key {
            "settings" | "summary" => (format!("{key}_json"), if value.is_null() { None } else { Some(sorted(value).to_string()) }),
            "purpose" | "owner" | "pid" | "status" | "started_at" | "finished_at" | "stop_reason" => (key.to_string(), None),
            other => return Err(format!("unknown runs column: {other}")),
        };
        let sql = format!("UPDATE runs SET {col}=? WHERE run_id=?");
        match (v, value) {
            (Some(s), _) => con.execute(&sql, rusqlite::params![s, run_id]),
            (None, Value::Null) => con.execute(&sql, rusqlite::params![rusqlite::types::Null, run_id]),
            (None, Value::Number(n)) => con.execute(&sql, rusqlite::params![n.as_i64().unwrap_or(0), run_id]),
            (None, other) => con.execute(&sql, rusqlite::params![other.as_str().unwrap_or(""), run_id]),
        }
        .map_err(|e| e.to_string())?;
    }
    Ok(())
}

fn sorted(v: &Value) -> Value {
    match v {
        Value::Object(m) => {
            let mut keys: Vec<&String> = m.keys().collect();
            keys.sort();
            Value::Object(keys.into_iter().map(|k| (k.clone(), sorted(&m[k]))).collect())
        }
        Value::Array(a) => Value::Array(a.iter().map(sorted).collect()),
        other => other.clone(),
    }
}

pub fn meta_set(dir: &Path, key: &str, value: &str) {
    if let Ok(con) = rw(dir) {
        let _ = con.execute("INSERT OR REPLACE INTO meta VALUES(?,?)", rusqlite::params![key, value]);
    }
}

// ------------------------------------------------------------ the helper

fn helper(root: &Path, op: &str, req: &Value) -> Result<Value, String> {
    let script = root.join("tools/dashboard-tauri/helpers/control_helper.py");
    json_tool(root, &[script.as_os_str(), root.as_os_str(), op.as_ref()], req)
}

/// Run a Python tool that reads one JSON object on stdin and prints one; `{"error"}` is an `Err`.
fn json_tool(root: &Path, args: &[&std::ffi::OsStr], req: &Value) -> Result<Value, String> {
    let mut child = std::process::Command::new("python3")
        .args(args)
        .current_dir(root)
        .env("PYTHONDONTWRITEBYTECODE", "1")
        .stdin(std::process::Stdio::piped())
        .stdout(std::process::Stdio::piped())
        .stderr(std::process::Stdio::piped())
        .spawn()
        .map_err(|e| format!("cannot run python3: {e}"))?;
    child.stdin.take().unwrap().write_all(req.to_string().as_bytes()).map_err(|e| e.to_string())?;
    let out = child.wait_with_output().map_err(|e| e.to_string())?;
    if !out.status.success() {
        return Err(format!("planner failed: {}", tail(String::from_utf8_lossy(&out.stderr).trim(), 300)));
    }
    let v: Value = serde_json::from_slice(&out.stdout).map_err(|_| "planner returned no JSON".to_string())?;
    match v.get("error").and_then(Value::as_str) {
        Some(e) => Err(e.to_string()),
        None => Ok(v),
    }
}

fn token_eq(a: &str, b: &str) -> bool {
    let (a, b) = (a.as_bytes(), b.as_bytes());
    let mut d = (a.len() != b.len()) as u8;
    for i in 0..a.len().max(b.len()) {
        d |= a.get(i).copied().unwrap_or(0) ^ b.get(i).copied().unwrap_or(0);
    }
    d == 0
}

fn new_token() -> String {
    let mut b = [0u8; 32];
    getrandom::fill(&mut b).expect("OS randomness");
    b.iter().map(|x| format!("{x:02x}")).collect()
}

fn pipeline_folder(root: &Path, _store: &Path) -> std::io::Result<PathBuf> {
    let _ = root;
    let base = if Path::new("/private/tmp").is_dir() { PathBuf::from("/private/tmp") } else { std::env::temp_dir() };
    let mut b = [0u8; 8];
    getrandom::fill(&mut b).map_err(|e| std::io::Error::new(std::io::ErrorKind::Other, e.to_string()))?;
    let f = base.join(format!("cvs2-work-pipeline-{}", b.iter().map(|x| format!("{x:02x}")).collect::<String>()));
    std::fs::create_dir(&f)?;
    Ok(f)
}

// ------------------------------------------------------------- controller

#[derive(Default)]
struct State {
    ladder: Option<Proc>,
    ladder_folder: Option<PathBuf>,
    ladder_targets: Option<HashSet<String>>,
    ladder_settings: Value,
    integ: Option<Proc>,
    integ_result: Option<PathBuf>,
    integ_log: Option<PathBuf>,
    qwen: Option<Proc>,
    qwen_cleaning: bool,
    qwen_stopping: bool,
    qwen_manifest: Option<PathBuf>,
    qwen_run_id: Option<String>,
    gatefix: Option<Value>,
    permute: Option<Proc>,
    permute_folder: Option<PathBuf>,
    loop_info: Option<Value>,
    loop_stop: Option<Arc<AtomicBool>>,
}

pub struct Controller {
    pub root: PathBuf,
    store: PathBuf,
    pub enabled: bool,
    row_authority: Option<String>,
    token: String,
    st: Mutex<State>,
    summary_cache: Mutex<Option<(Instant, Value, Value)>>,
    /// R158: `fingerprint::manifest` recorded when the app was built (unset for the CLI server and tests).
    built_sources: OnceLock<&'static str>,
}

static REGISTRY: OnceLock<Mutex<Vec<(PathBuf, Arc<Controller>)>>> = OnceLock::new();

/// What the app's own rebuild on launch is doing (the app shell sets it), shown after "Rebuild needed: ...".
pub static REBUILD_NOTE: Mutex<Option<String>> = Mutex::new(None);

/// Configure (or replace) the controller for a checkout. `enabled` = `--allow-local-run`.
pub fn configure(root: &Path, enabled: bool, row_authority: Option<String>) -> Arc<Controller> {
    let c = Arc::new(Controller::new(root, enabled, row_authority));
    let reg = REGISTRY.get_or_init(|| Mutex::new(vec![]));
    let mut g = reg.lock().unwrap();
    g.retain(|(p, _)| p != root);
    g.push((root.to_path_buf(), c.clone()));
    c
}

/// The controller for a checkout; first use reads `CVS2_ALLOW_LOCAL_RUN=1` and `CVS2_LOCAL_ROW_OWNER`.
pub fn controller(root: &Path) -> Arc<Controller> {
    let reg = REGISTRY.get_or_init(|| Mutex::new(vec![]));
    if let Some((_, c)) = reg.lock().unwrap().iter().find(|(p, _)| p == root) {
        return c.clone();
    }
    configure(root, std::env::var("CVS2_ALLOW_LOCAL_RUN").map_or(false, |v| v == "1"), std::env::var("CVS2_LOCAL_ROW_OWNER").ok().filter(|s| !s.is_empty()))
}

struct Lock(File);

fn file_lock(store: &Path) -> Result<Lock, String> {
    std::fs::create_dir_all(store).map_err(|e| e.to_string())?;
    let f = std::fs::OpenOptions::new().create(true).append(true).open(store.join("pipeline.lock")).map_err(|e| e.to_string())?;
    f.try_lock().map_err(|_| "A local Qwen run from another dashboard is still active.".to_string())?;
    Ok(Lock(f))
}

impl Controller {
    pub fn new(root: &Path, enabled: bool, row_authority: Option<String>) -> Controller {
        let c = Controller { root: root.to_path_buf(), store: root.join("try/matching"), enabled, row_authority, token: new_token(), st: Mutex::new(State::default()), summary_cache: Mutex::new(None), built_sources: OnceLock::new() };
        c
    }

    /// R160: queue every game-code function as unworked in matching.db (free when nothing changed); best effort, off the UI path.
    fn index_catalog(&self) {
        let root = self.root.clone();
        std::thread::spawn(move || {
            let _ = run_capture(&root, &["python3", "tools/matching.py", "index-catalog"], &[], Duration::from_secs(120));
        });
    }

    /// R146: a live pipeline-qwen daemon from an earlier dashboard is re-adopted (its PID must still name its manifest).
    pub fn restore(self: &Arc<Self>) {
        self.index_catalog();
        let store = db::Store::new(&self.root);
        let Some(row) = db::runs_list(&store, Some("pipeline-qwen"), 1).ok().and_then(|r| r.into_iter().next()) else { return };
        let settings = row.get("settings").cloned().unwrap_or(json!({}));
        let manifest = settings.get("manifest").and_then(Value::as_str).map(PathBuf::from);
        let running = row["status"] == "running";
        match manifest.filter(|m| m.is_file()) {
            Some(m) => {
                let mut st = self.st.lock().unwrap();
                st.qwen_manifest = Some(m.clone());
                st.qwen_run_id = row["run_id"].as_str().map(str::to_string);
                if let (true, Some(pid)) = (running, row["pid"].as_u64()) {
                    let me = self.clone();
                    let (owner, run_id) = (settings["owner"].as_str().unwrap_or("").to_string(), row["run_id"].as_str().unwrap_or("").to_string());
                    st.qwen_cleaning = true;
                    let manifest = m.clone();
                    let me2 = me.clone();
                    st.qwen = Some(adopt(pid as u32, m, Box::new(move |_| me2.qwen_done(&owner, &manifest, &run_id, None))));
                }
            }
            None if running => {
                let _ = runs_upsert(&self.store, row["run_id"].as_str().unwrap_or(""), &[("status", json!("interrupted")), ("stop_reason", json!("work directory gone")), ("finished_at", json!(now_iso()))]);
            }
            None => {}
        }
    }

    fn row_owner(&self) -> Option<String> {
        let text = std::fs::read_to_string(self.root.join("CONTEXT.md")).ok()?;
        let line = text.lines().find(|l| l.contains("| Match | Matching / automatch |"))?;
        let cells: Vec<&str> = line.split('|').collect();
        let n = cells.len();
        (n >= 3 && cells[n - 2].trim() != "free").then(|| cells[n - 3].trim().to_string())
    }

    /// Someone else holds the Matching / automatch row.
    fn foreign_row(&self) -> Option<String> {
        self.row_owner().filter(|r| Some(r) != self.row_authority.as_ref())
    }

    fn qwen_active_locked(st: &State) -> bool {
        st.qwen.as_ref().map_or(false, Proc::running) || st.qwen_cleaning
    }

    fn ladder_running(&self, st: &State) -> bool {
        st.ladder.as_ref().map_or(false, Proc::running) || self.legacy_ladder_running()
    }

    /// Ladder readers started elsewhere record a live PID in `runs` (purpose `ladder`).
    /// UNVERIFIED: the older try/runs/*/run.json manifests that match_ladder_integrate.active_runs also scans.
    fn legacy_ladder_running(&self) -> bool {
        let store = db::Store::new(&self.root);
        db::runs_list(&store, Some("ladder"), 500).unwrap_or_default().iter().any(|r| r["status"] == "running" && r["pid"].as_u64().map_or(false, |p| p > 0 && pid_alive(p as u32)))
    }

    fn token_ok(&self, data: &Value) -> bool {
        self.enabled && token_eq(data.get("token").map(util::py_str).unwrap_or_default().as_str(), &self.token)
    }

    /// Ollama has qwen2.5-coder:14b (blocking, 1 s timeouts; only asked when run control is enabled).
    fn ollama_reason(&self) -> Option<String> {
        fn get(path: &str) -> Option<Value> {
            let mut s = std::net::TcpStream::connect_timeout(&"127.0.0.1:11434".parse().ok()?, Duration::from_secs(1)).ok()?;
            s.set_read_timeout(Some(Duration::from_secs(1))).ok()?;
            write!(s, "GET {path} HTTP/1.0\r\nHost: 127.0.0.1:11434\r\n\r\n").ok()?;
            let mut buf = String::new();
            s.read_to_string(&mut buf).ok()?;
            serde_json::from_str(buf.split_once("\r\n\r\n")?.1).ok()
        }
        if get("/api/version").is_none() {
            return Some("Ollama is unavailable on 127.0.0.1:11434.".into());
        }
        let Some(tags) = get("/api/tags") else { return Some("Ollama is unavailable on 127.0.0.1:11434.".into()) };
        let has = tags["models"].as_array().map_or(false, |m| m.iter().any(|x| x["name"] == "qwen2.5-coder:14b"));
        (!has).then(|| "Ollama is missing qwen2.5-coder:14b.".to_string())
    }

    /// `local_run_status` reason (None = free to start a Qwen run).
    fn qwen_reason(&self, st: &State) -> Option<String> {
        let mut reason = if !self.enabled { Some("Restart dashboard with --allow-local-run to enable local Qwen.".to_string()) } else { self.ollama_reason() };
        if self.enabled && !Self::qwen_active_locked(st) {
            match file_lock(&self.store) {
                Ok(l) => drop(l),
                Err(e) => reason = Some(e),
            }
        }
        if let Some(row) = self.foreign_row() {
            reason = Some(format!("Matching / automatch is claimed by {row}"));
        }
        reason
    }

    /// R158: the app binary records its sources at build time; runs stay blocked once they differ on disk.
    pub fn set_built_sources(&self, manifest: &'static str) {
        let _ = self.built_sources.set(manifest);
    }

    /// R158: "Rebuild needed" while a watched source differs from what this binary was built from.
    pub fn rebuild_reason(&self) -> Option<String> {
        let built = self.built_sources.get()?;
        let changed = crate::fingerprint::changed(built, &self.root);
        if changed.is_empty() {
            return None;
        }
        let shown: Vec<&str> = changed.iter().take(3).map(|p| p.rsplit('/').next().unwrap_or(p)).collect();
        let more = if changed.len() > 3 { format!(" and {} more", changed.len() - 3) } else { String::new() };
        Some(format!(
            "Rebuild needed: {}{more} changed since this app was built. {}",
            shown.join(", "),
            REBUILD_NOTE.lock().unwrap_or_else(|e| e.into_inner()).clone()
                .unwrap_or_else(|| "Quit it and open it again (it rebuilds itself when opened from its build folder).".into())
        ))
    }

    /// `ladder_status` reason.
    fn ladder_reason(&self, st: &State) -> Option<String> {
        if !self.enabled {
            return Some("Run control is off: open the dashboard app from its build folder, or start the Python dashboard with --allow-local-run.".into()); // same text as the Python dashboard (parity)
        }
        if let Some(r) = self.rebuild_reason() {
            return Some(r);
        }
        if st.integ.as_ref().map_or(false, Proc::running) {
            return Some("Integrating matches.".into());
        }
        if let Some(row) = self.foreign_row() {
            return Some(format!("Someone else is matching right now ({row})."));
        }
        Self::qwen_active_locked(st).then(|| "A local Qwen run is in progress.".to_string())
    }

    /// Current ladder run's targets: memory, else the newest pipeline-ladder row, else recent ladder activity.
    fn ladder_current(&self, st: &State) -> HashSet<String> {
        match &st.ladder_targets {
            Some(t) => t.clone(),
            None => pipeline::ladder_current(&db::Store::new(&self.root)).0,
        }
    }

    /// Real values for the fields run control owns; the rest of the payload comes from `pipeline::pipeline_status`.
    pub fn status(&self) -> Value {
        let st = self.st.lock().unwrap();
        let qwen_active = st.qwen.as_ref().map_or(false, Proc::running) || st.qwen_cleaning;
        let ladder_active = self.ladder_running(&st);
        let store = db::Store::new(&self.root);
        let live = pipeline::Live { current: st.ladder_targets.clone().map(|t| (t, st.ladder_settings.clone())), active: ladder_active };
        let mut base = pipeline::pipeline_status(&self.root, &store, Some(live));
        let reason = self.ladder_reason(&st).or_else(|| if self.enabled { self.qwen_reason(&st) } else { None });
        let integrating = st.integ.as_ref().map_or(false, Proc::running);
        let mut integration_result = Value::Null;
        if let (Some(p), false, Some(res)) = (&st.integ, integrating, &st.integ_result) {
            integration_result = std::fs::read_to_string(res).ok().and_then(|t| serde_json::from_str::<Value>(&t).ok()).filter(crate::telemetry::truthy).unwrap_or_else(|| {
                let log = st.integ_log.as_ref().map(|l| l.strip_prefix(&self.root).unwrap_or(l).display().to_string()).unwrap_or_default();
                let _ = p;
                json!({ "error": format!("Integration stopped; see {log}") })
            });
        }
        let loop_v = st.loop_info.as_ref().map(|l| {
            let mut l = l.clone();
            l["remaining_s"] = json!(((l["until"].as_f64().unwrap_or(0.0) - epoch()).max(0.0)).round() as i64);
            l
        });
        base["enabled"] = json!(self.enabled);
        base["token"] = if self.enabled { json!(self.token) } else { Value::Null };
        base["active"] = json!(ladder_active || qwen_active);
        base["mode"] = if qwen_active { json!("qwen") } else if ladder_active { json!("ladder") } else { Value::Null };
        base["reason"] = reason.map_or(Value::Null, |r| json!(r));
        base["integrating"] = json!(integrating);
        if let Some(g) = &st.gatefix {
            base["gatefix"] = g.clone(); // only after a repair was started: keeps the idle status identical to the Python adapter
        }
        base["integration_result"] = integration_result;
        base["loop"] = loop_v.unwrap_or(Value::Null);
        // the last error line of the newest ladder log, once the run is over
        base["ladder_error"] = Value::Null;
        if store.exists() && !ladder_active {
            if let Some(log) = st.ladder_folder.as_ref().map(|f| f.join("ladder.log")).filter(|l| l.is_file()) {
                if let Ok(bytes) = std::fs::read(&log) {
                    let text = String::from_utf8_lossy(&bytes);
                    let hit = text.lines().rev().map(str::trim).find(|l| ["BackendError:", "Error:", "Traceback"].iter().any(|k| l.contains(k)));
                    base["ladder_error"] = hit.map_or(Value::Null, |l| json!(l));
                }
            }
        }
        let q = &mut base["qwen"];
        q["active"] = json!(qwen_active);
        q["stopping"] = json!(st.qwen.as_ref().map_or(false, Proc::running) && st.qwen_stopping);
        // the funnel of a known local run (manifest + attempts) is computed by match_local; asked at most every 5 s
        if let Some(m) = st.qwen_manifest.clone() {
            let run_id = st.qwen_run_id.clone().unwrap_or_default();
            drop(st);
            let fresh = self.summary_cache.lock().unwrap().as_ref().filter(|(at, ..)| at.elapsed() < Duration::from_secs(5)).cloned();
            let (_, summary, result) = fresh.unwrap_or_else(|| {
                let v = helper(&self.root, "qwen-summary", &json!({ "manifest": m, "run_id": run_id })).unwrap_or(json!({}));
                let entry = (Instant::now(), v.get("summary").cloned().unwrap_or(Value::Null), v.get("result").cloned().unwrap_or(Value::Null));
                *self.summary_cache.lock().unwrap() = Some(entry.clone());
                entry
            });
            base["qwen"]["summary"] = summary;
            base["qwen"]["result"] = if qwen_active { Value::Null } else { result };
        }
        base
    }

    /// R163: the end of each worker's live output (`GET /api/pipeline/log`), newest run per worker in this app session.
    pub fn logs(&self, lines: usize) -> Value {
        let st = self.st.lock().unwrap();
        let alive = |p: &Option<Proc>| p.as_ref().map_or(false, Proc::running);
        let all = [
            ("pipeline", st.ladder_folder.as_ref().map(|f| f.join("ladder.log")), alive(&st.ladder)),
            ("local Qwen", st.qwen_manifest.as_ref().and_then(|m| m.parent()).map(|f| f.join("daemon.log")), alive(&st.qwen)),
            ("integration", st.integ_log.clone(), alive(&st.integ)),
            ("permuter", st.permute_folder.as_ref().map(|f| f.join("permute.log")), alive(&st.permute)),
        ];
        drop(st);
        let logs: Vec<Value> = all.into_iter().filter_map(|(worker, path, running)| {
            let path = path.filter(|p| p.is_file())?;
            Some(json!({ "worker": worker, "running": running, "path": path.display().to_string(), "text": log_tail(&path, lines) }))
        }).collect();
        json!({ "logs": logs })
    }

    // ------------------------------------------------------------ routes

    fn object(body: &[u8]) -> Result<Value, String> {
        let v: Value = serde_json::from_slice(body).map_err(|e| e.to_string())?;
        if v.is_object() { Ok(v) } else { Err("Expected a JSON object.".into()) }
    }

    pub fn pipeline_plan(&self, body: &[u8]) -> Reply {
        let data = match Self::object(body) {
            Ok(d) => d,
            Err(e) => return err(400, redact(&e)),
        };
        if !self.token_ok(&data) {
            return err(403, NEEDS_TOKEN);
        }
        let mode = match pipeline_mode(&data) {
            Ok(m) => m,
            Err(e) => return err(400, e),
        };
        if mode == "qwen" {
            return match helper(&self.root, "qwen-plan", &json!({ "data": data })) {
                Ok(v) => (200, json!({ "plan": v["plan"] })),
                Err(e) => err(400, redact(&e).chars().take(500).collect::<String>()),
            };
        }
        let Some(max_diff) = int_in(data.get("max_diff"), 8, 1, 40) else { return err(400, "Gate diff 1-40.") };
        match helper(&self.root, "ladder-targets", &json!({ "data": data, "max_diff": max_diff, "llm": mode == "llm" })) {
            Ok(v) => (200, json!({ "plan": { "mode": mode, "targets": v["targets"], "tiers": v["tiers"] } })),
            Err(e) => err(400, redact(&e).chars().take(500).collect::<String>()),
        }
    }

    pub fn pipeline_start(self: &Arc<Self>, body: &[u8]) -> Reply {
        let mut data = match Self::object(body) {
            Ok(d) => d,
            Err(e) => return err(400, redact(&e)),
        };
        let mode = match pipeline_mode(&data) {
            Ok(m) => m,
            Err(e) => return err(400, e),
        };
        if self.token_ok(&data) {
            let st = self.st.lock().unwrap();
            if Self::qwen_active_locked(&st) || st.ladder.as_ref().map_or(false, Proc::running) {
                return err(409, "A pipeline run is already active.");
            }
        }
        if mode == "qwen" {
            return self.qwen_start(&data);
        }
        data["llm"] = json!(mode == "llm");
        if mode == "llm" && !data.get("minutes").map_or(true, Value::is_null) {
            return self.loop_start(&data);
        }
        self.ladder_start(&data)
    }

    /// R161 Gate Auto-Fixer: `action: "list"` classifies every ladder target stuck at the compile gate (static, fast);
    /// `action: "fix"` repairs `targets` (or up to `limit` of `class`) one by one on a background thread, progress in
    /// the status `gatefix` field. Refused while a ladder or Qwen run is active (both write the same ladder rows).
    pub fn pipeline_gatefix(self: &Arc<Self>, body: &[u8]) -> Reply {
        let data = match Self::object(body) {
            Ok(d) => d,
            Err(e) => return err(400, redact(&e)),
        };
        if !self.token_ok(&data) {
            return err(403, NEEDS_TOKEN);
        }
        match data.get("action").and_then(Value::as_str) {
            Some("list") => match helper(&self.root, "gatefix-list", &json!({ "limit": 300 })) {
                Ok(v) => (200, v),
                Err(e) => err(400, redact(&e)),
            },
            Some("fix") => {
                let mut st = self.st.lock().unwrap();
                if st.gatefix.as_ref().map_or(false, |g| g["running"] == json!(true)) {
                    return err(409, "A gate repair is already running.");
                }
                if self.ladder_running(&st) || Self::qwen_active_locked(&st) {
                    return err(409, "Wait for the active run to finish before repairing.");
                }
                let mut targets: Vec<String> = data.get("targets").and_then(Value::as_array).map(|a| a.iter().filter_map(|v| v.as_str().map(str::to_string)).collect()).unwrap_or_default();
                if targets.is_empty() {
                    let Some(class) = data.get("class").and_then(Value::as_str) else { return err(400, "Give targets or a class.") };
                    let limit = data.get("limit").filter(|v| is_int(v)).and_then(Value::as_i64).filter(|n| (1..=50).contains(n)).unwrap_or(10) as usize;
                    let all = match helper(&self.root, "gatefix-list", &json!({})) {
                        Ok(v) => v,
                        Err(e) => return err(400, redact(&e)),
                    };
                    targets = all["items"].as_array().into_iter().flatten().filter(|i| i["cls"] == class).filter_map(|i| i["target"].as_str().map(str::to_string)).take(limit).collect();
                }
                targets.truncate(50);
                if targets.is_empty() || !targets.iter().all(|t| t.split('/').count() == 2 && t.chars().all(|c| c.is_ascii_alphanumeric() || "_/.+-".contains(c))) {
                    return err(400, "No valid blocked targets to repair.");
                }
                st.gatefix = Some(json!({ "running": true, "total": targets.len(), "done": 0, "results": [] }));
                drop(st);
                let me = self.clone();
                std::thread::spawn(move || {
                    for t in targets {
                        let r = helper(&me.root, "gatefix-fix", &json!({ "target": t })).unwrap_or_else(|e| json!({ "target": t, "status": "error", "detail": redact(&e) }));
                        let mut st = me.st.lock().unwrap();
                        if let Some(g) = st.gatefix.as_mut() {
                            g["done"] = json!(g["done"].as_i64().unwrap_or(0) + 1);
                            g["results"].as_array_mut().map(|a| a.push(r));
                        }
                    }
                    if let Some(g) = me.st.lock().unwrap().gatefix.as_mut() {
                        g["running"] = json!(false);
                    }
                });
                (202, json!({ "started": true }))
            }
            _ => err(400, "action must be list or fix."),
        }
    }

    pub fn pipeline_stop(&self, body: &[u8]) -> Reply {
        let data = match Self::object(body) {
            Ok(d) => d,
            Err(e) => return err(400, e),
        };
        if !self.token_ok(&data) {
            return err(403, NEEDS_TOKEN);
        }
        let mut st = self.st.lock().unwrap();
        if let Some(stop) = &st.loop_stop {
            stop.store(true, Ordering::SeqCst);
        }
        if let Some(p) = st.ladder.as_ref().filter(|p| p.running()) {
            p.interrupt_group(); // match_ladder saves state after every tier
        }
        // local_run_stop: only a daemon whose identity is verified is signalled
        if let Some(p) = st.qwen.clone().filter(Proc::running) {
            if !st.qwen_stopping {
                #[cfg(unix)]
                unsafe {
                    libc::kill(p.pid as i32, libc::SIGINT);
                }
                #[cfg(windows)]
                terminate_group(p.pid);
                st.qwen_stopping = true;
            }
        }
        // dict(ladder_stop result, **local_run_stop result): the Qwen flag wins
        (200, json!({ "stopping": st.qwen_stopping }))
    }

    /// R162 Function Workbench (`tools/match_workbench.py`). The replies hold C and assembly, so even reading needs the
    /// page token. `load`, `compile` and `refs` answer directly; `permute` runs in the background (`permute-result`,
    /// `permute-stop`); `promote` is an integration like the Integrate button: same guards, same slot, same status.
    pub fn workbench(&self, body: &[u8]) -> Reply {
        let data = match Self::object(body) {
            Ok(d) if self.token_ok(&d) => d,
            _ => return err(403, NEEDS_TOKEN),
        };
        let action = data.get("action").and_then(Value::as_str).unwrap_or("");
        if action == "permute-result" || action == "permute-stop" {
            let st = self.st.lock().unwrap();
            let running = st.permute.as_ref().map_or(false, Proc::running);
            if action == "permute-stop" {
                if let Some(p) = st.permute.as_ref().filter(|p| p.running()) {
                    p.interrupt_group();
                }
            }
            let result = st.permute_folder.as_ref().filter(|_| !running).and_then(|f| std::fs::read_to_string(f.join("result.json")).ok()).and_then(|t| serde_json::from_str::<Value>(&t).ok());
            return (200, json!({ "running": running, "result": result }));
        }
        let target = data.get("target").and_then(Value::as_str).unwrap_or("");
        let plain = |s: &str| !s.is_empty() && s.chars().all(|c| c.is_ascii_alphanumeric() || c == '_');
        if !target.split_once('/').map_or(false, |(tu, f)| plain(tu) && plain(f)) {
            return err(400, "Give a function as TU/name.");
        }
        let text = data.get("text").and_then(Value::as_str).unwrap_or("");
        if action != "load" && action != "refs" && text.trim().is_empty() {
            return err(400, "The draft is empty.");
        }
        if matches!(action, "load" | "compile" | "refs") {
            return match json_tool(&self.root, &["tools/match_workbench.py".as_ref(), action.as_ref()], &json!({ "target": target, "text": text })) {
                Ok(v) => (200, v),
                Err(e) => err(400, redact(&e).chars().take(500).collect::<String>()),
            };
        }
        if action != "permute" && action != "promote" {
            return err(400, "Unknown workbench action.");
        }
        let mut st = self.st.lock().unwrap();
        if action == "promote" {
            let active = self.ladder_running(&st);
            if let Some(r) = self.ladder_reason(&st).or_else(|| active.then(|| "A ladder run is active.".to_string())) {
                return err(409, r);
            }
        } else if st.permute.as_ref().map_or(false, Proc::running) {
            return err(409, "The permuter is already running.");
        }
        let folder = match pipeline_folder(&self.root, &self.store) {
            Ok(f) => f,
            Err(e) => return err(400, redact(&e.to_string())),
        };
        let (draft, result) = (folder.join("draft.c"), folder.join("result.json"));
        if let Err(e) = std::fs::write(&draft, format!("{}\n", text.trim_end())) {
            return err(400, redact(&e.to_string()));
        }
        let show = |p: &Path| p.display().to_string();
        let mut args: Vec<String> = ["python3", "tools/match_workbench.py", action, target, "--draft"].iter().map(|s| s.to_string()).collect();
        args.extend([show(&draft), "--result".into(), show(&result)]);
        if action == "permute" {
            let Some(seconds) = int_in(data.get("seconds"), 120, 10, 900) else { return err(400, "Permuter seconds 10-900.") };
            args.extend(["--work".into(), show(&folder.join("work")), "--time".into(), seconds.to_string()]);
            return match spawn_proc(&args, &self.root, &folder.join("permute.log"), &[], None, Box::new(|_| {})) {
                Ok(p) => {
                    st.permute = Some(p);
                    st.permute_folder = Some(folder);
                    (202, json!({ "started": true, "seconds": seconds }))
                }
                Err(e) => err(400, redact(&e.to_string())),
            };
        }
        self.integration_start(&mut st, args, &folder, result)
    }

    /// Run `args` in the one integration slot, with this session's row authority.
    fn integration_start(&self, st: &mut State, mut args: Vec<String>, folder: &Path, result: PathBuf) -> Reply {
        if let Some(owner) = &self.row_authority {
            args.extend(["--row-owner".into(), owner.clone()]);
        }
        let log = folder.join("integration.log");
        match spawn_proc(&args, &self.root, &log, &[], None, self.integration_done(&result, &log)) {
            Ok(p) => {
                st.integ = Some(p);
                st.integ_log = Some(log);
                st.integ_result = Some(result);
                (202, json!({ "started": true }))
            }
            Err(e) => err(400, redact(&e.to_string())),
        }
    }

    /// R165 Structs & symbols (`tools/match_structs.py`): `map` and `symbols` read; `edit` (PLW.txt) and `rename` are
    /// transactions with the byte-identical build as gate, behind the integration guards and in its slot. The request
    /// travels as a JSON file, never on a command line.
    pub fn structs(&self, body: &[u8]) -> Reply {
        let data = match Self::object(body) {
            Ok(d) if self.token_ok(&d) => d,
            _ => return err(403, NEEDS_TOKEN),
        };
        let action = data.get("action").and_then(Value::as_str).unwrap_or("");
        let mut req = data.clone();
        req.as_object_mut().map(|o| o.remove("token"));
        match action {
            "map" | "symbols" => match json_tool(&self.root, &["tools/match_structs.py".as_ref(), action.as_ref()], &req) {
                Ok(v) => (200, v),
                Err(e) => err(400, redact(&e).chars().take(500).collect::<String>()),
            },
            "edit" | "rename" => {
                let mut st = self.st.lock().unwrap();
                let active = self.ladder_running(&st);
                if let Some(r) = self.ladder_reason(&st).or_else(|| active.then(|| "A ladder run is active.".to_string())) {
                    return err(409, r);
                }
                let folder = match pipeline_folder(&self.root, &self.store) {
                    Ok(f) => f,
                    Err(e) => return err(400, redact(&e.to_string())),
                };
                let (request, result) = (folder.join("request.json"), folder.join("result.json"));
                if let Err(e) = std::fs::write(&request, req.to_string()) {
                    return err(400, redact(&e.to_string()));
                }
                let args = ["python3", "tools/match_structs.py", action, "--request", &request.display().to_string(), "--result", &result.display().to_string()].iter().map(|s| s.to_string()).collect();
                self.integration_start(&mut st, args, &folder, result)
            }
            _ => err(400, "Unknown structs action."),
        }
    }

    /// R164 PCSX2 runtime view (`runtime.rs`). It drives the emulator and returns game memory, so every action needs the token.
    pub fn runtime(&self, body: &[u8]) -> Reply {
        match Self::object(body) {
            Ok(d) if self.token_ok(&d) => crate::runtime::handle(&self.root, &d),
            _ => err(403, NEEDS_TOKEN),
        }
    }

    /// Record what an integration refused in the message log once its process ends.
    fn integration_done(&self, result: &Path, log: &Path) -> Box<dyn FnOnce(Option<i32>) + Send> {
        let (root, result, log) = (self.root.clone(), result.to_path_buf(), log.to_path_buf());
        Box::new(move |code: Option<i32>| {
            let res: Value = std::fs::read_to_string(&result).ok().and_then(|t| serde_json::from_str(&t).ok()).unwrap_or(Value::Null);
            if let Some(e) = res["error"].as_str() {
                crate::errlog::record(&root, "integrate", None, e);
            } else if res.is_null() {
                crate::errlog::record(&root, "integrate", None, &format!("stopped without a result (exit {}); see {}", code.map_or("?".into(), |c| c.to_string()), log.display()));
            }
            for (t, why) in res["failed"].as_object().into_iter().flatten() {
                crate::errlog::record(&root, &format!("integrate {t}"), None, why.as_str().unwrap_or("refused"));
            }
        })
    }

    pub fn pipeline_integrate(&self, body: &[u8]) -> Reply {
        let data = match Self::object(body) {
            Ok(d) if self.token_ok(&d) => d,
            Ok(_) => return err(403, NEEDS_TOKEN),
            Err(_) => return err(403, NEEDS_TOKEN),
        };
        let mut st = self.st.lock().unwrap();
        let active = self.ladder_running(&st);
        if let Some(r) = self.ladder_reason(&st).or_else(|| active.then(|| "A ladder run is active.".to_string())) {
            return err(409, r);
        }
        let all = data.get("all") == Some(&json!(true));
        let current = self.ladder_current(&st);
        if !db::Store::new(&self.root).exists() {
            return err(400, "No matches to integrate.");
        }
        let counts = match helper(&self.root, "pending", &json!({ "only": current.iter().collect::<Vec<_>>() })) {
            Ok(v) => v,
            Err(e) => return err(400, redact(&e).chars().take(500).collect::<String>()),
        };
        let pending = counts[if all { "pending_all" } else { "pending" }].as_i64().unwrap_or(0);
        if pending == 0 {
            return err(400, "No matches to integrate.");
        }
        let folder = match pipeline_folder(&self.root, &self.store) {
            Ok(f) => f,
            Err(e) => return err(400, redact(&e.to_string())),
        };
        let (log, result) = (folder.join("integration.log"), folder.join("result.json"));
        // ladder matches first, then the queue's submitted MATCHes (R153): one button, both paths
        let mut args: Vec<String> = ["python3", "tools/match_queue_integrate.py", "integrate"].iter().map(|s| s.to_string()).collect();
        if all {
            args.push("--ladder-all".into());
        } else {
            let mut t: Vec<&String> = current.iter().collect();
            t.sort();
            let rid = format!("integrate-{}", folder.file_name().and_then(|n| n.to_str()).unwrap_or("x").rsplit('-').next().unwrap_or("x"));
            if let Err(e) = runs_upsert(&self.store, &rid, &[("purpose", json!("integrate-select")), ("owner", json!("dashboard")), ("status", json!("running")), ("settings", json!({ "targets": t, "folder": folder.display().to_string() }))]) {
                return err(400, redact(&e));
            }
            args.extend(["--ladder-run".into(), rid]);
        }
        args.extend(["--result".into(), result.display().to_string()]);
        if let Some(owner) = &self.row_authority {
            args.extend(["--row-owner".into(), owner.clone()]);
        }
        match spawn_proc(&args, &self.root, &log, &[], None, self.integration_done(&result, &log)) {
            Ok(p) => {
                st.integ = Some(p);
                st.integ_log = Some(log);
                st.integ_result = Some(result);
                (202, json!({ "started": true, "count": pending }))
            }
            Err(e) => err(400, redact(&e.to_string())),
        }
    }

    // --------------------------------------------------------- ladder

    fn ladder_start(&self, data: &Value) -> Reply {
        if !self.token_ok(data) {
            return err(403, NEEDS_TOKEN);
        }
        let mut st = self.st.lock().unwrap();
        let active = self.ladder_running(&st);
        if let Some(r) = self.ladder_reason(&st) {
            return err(409, r);
        }
        if active {
            return err(409, "A ladder run is already active.");
        }
        let llm = data.get("llm") == Some(&json!(true)) || data.get("codex") == Some(&json!(true));
        let calls_v = data.get("llm_calls").or_else(|| data.get("codex_calls")).cloned().unwrap_or(json!(20));
        let provider = match data.get("llm_provider") {
            None | Some(Value::Null) => "codex".to_string(),
            Some(Value::String(s)) => if s.is_empty() { "codex".into() } else { s.trim().to_lowercase() },
            Some(_) => String::new(),
        };
        let model: Option<String> = match data.get("llm_model") {
            None | Some(Value::Null) => None,
            Some(Value::String(s)) => Some(s.trim().to_string()).filter(|s| !s.is_empty()),
            Some(_) => Some(String::new()),
        };
        let model_ok = model.as_ref().map_or(true, |m| !m.is_empty() && m.len() <= 80 && m.chars().all(|c| c.is_ascii_alphanumeric() || "._:-".contains(c)));
        if !PROVIDERS.contains(&provider.as_str()) || !model_ok {
            return err(400, "Choose a valid LLM provider (codex, claude, gemini) and model.");
        }
        let pn = provider_name(&provider);
        if data.get("set") == Some(&json!("retry")) && !llm {
            return err(400, format!("Retry sends functions the free pass already tried to {pn}: choose CPU + Model."));
        }
        if llm && data.get("confirm") != Some(&json!("spend")) {
            return err(400, format!("{pn} tier needs the spend confirmation."));
        }
        let calls = calls_v.as_i64().filter(|n| is_int(&calls_v) && (1..=100).contains(n));
        if llm && calls.is_none() {
            return err(400, format!("{pn} call cap must be 1-100."));
        }
        let (perm_v, diff_v) = (data.get("perm_time").cloned().unwrap_or(json!(0)), data.get("max_diff").cloned().unwrap_or(json!(8)));
        let (Some(perm), Some(max_diff)) = (perm_v.as_i64().filter(|n| is_int(&perm_v) && (0..=900).contains(n)), diff_v.as_i64().filter(|n| is_int(&diff_v) && (1..=40).contains(n))) else {
            return err(400, "Permuter 0-900 s, gate diff 1-40.");
        };
        let prep = match helper(&self.root, "ladder-prepare", &json!({ "data": data, "max_diff": max_diff, "llm": llm })) {
            Ok(v) => v,
            Err(e) => return err(400, redact(&e).chars().take(500).collect::<String>()),
        };
        let targets: Vec<String> = prep["targets"].as_array().map(|a| a.iter().filter_map(|v| v.as_str().map(str::to_string)).collect()).unwrap_or_default();
        let folder = PathBuf::from(prep["folder"].as_str().unwrap_or(""));
        let run_id = prep["run_id"].as_str().unwrap_or("").to_string();
        let started = now_iso();
        let settings = json!({
            "set": data.get("set").cloned().unwrap_or(Value::Null),
            "tu": if data.get("set") == Some(&json!("tu")) { data.get("tu").cloned().unwrap_or(Value::Null) } else { Value::Null },
            "llm": llm, "llm_calls": if llm { json!(calls) } else { Value::Null }, "codex": llm, "codex_calls": if llm { json!(calls) } else { Value::Null },
            "perm_time": perm, "max_diff": max_diff,
            "llm_provider": if llm { json!(provider) } else { Value::Null }, "llm_model": if llm { json!(model) } else { Value::Null },
            "targets": targets.len(), "started": started,
        });
        st.ladder_targets = Some(targets.iter().cloned().collect());
        st.ladder_settings = settings.clone();
        let mut stored = settings.clone();
        stored["targets"] = json!(targets);
        stored["folder"] = json!(folder.display().to_string());
        stored["mode"] = json!(if llm { "llm" } else { "cpu" });
        let _ = runs_upsert(&self.store, &run_id, &[("purpose", json!("pipeline-ladder")), ("owner", json!("dashboard")), ("status", json!("running")), ("started_at", json!(started)), ("settings", stored)]);
        let mut args: Vec<String> = vec!["python3".into(), "tools/match_ladder.py".into(), "run".into(), "--run".into(), run_id.clone(), "--perm-time".into(), perm.to_string(), "--max-diff".into(), max_diff.to_string(), "--tiers".into(), prep["tiers"].as_str().unwrap_or("0-3").into()];
        if data.get("set") == Some(&json!("picked")) {
            args.push("--rerun".into()); // picked by hand: run the chosen steps even where they already ran
        }
        if llm {
            args.extend(["--llm".into(), "--llm-calls".into(), calls.unwrap().to_string(), "--llm-provider".into(), provider.clone()]);
            if let Some(m) = &model {
                args.extend(["--llm-model".into(), m.clone()]);
            }
        }
        let (store, rid, folder_for_log, root_for_log) = (self.store.clone(), run_id.clone(), folder.clone(), self.root.clone());
        let finish = Box::new(move |code: Option<i32>| {
            let status = match code {
                Some(0) => "completed",
                Some(-2) | Some(130) => "interrupted",
                _ => "failed",
            };
            let _ = runs_upsert(&store, &rid, &[("finished_at", json!(now_iso())), ("status", json!(status))]);
            if status == "failed" {
                let log = folder_for_log.join("ladder.log");
                let last = std::fs::read(&log).ok().and_then(|b| {
                    let text = String::from_utf8_lossy(&b).into_owned();
                    text.lines().rev().map(str::trim).find(|l| ["BackendError:", "Error:", "Traceback"].iter().any(|k| l.contains(k))).map(str::to_string)
                });
                crate::errlog::record(&root_for_log, &format!("ladder run {rid}"), None, &format!("exited with code {}{}; log {}", code.map_or("?".into(), |c| c.to_string()), last.map_or(String::new(), |l| format!(": {l}")), log.display()));
            }
        });
        match spawn_proc(&args, &self.root, &folder.join("ladder.log"), &[], None, finish) {
            Ok(p) => {
                st.ladder = Some(p);
                st.ladder_folder = Some(folder);
                (200, json!({ "started": true, "targets": targets, "llm": llm, "codex": llm, "llm_provider": if llm { json!(provider) } else { Value::Null }, "llm_model": if llm { json!(model) } else { Value::Null } }))
            }
            Err(e) => {
                let _ = runs_upsert(&self.store, &run_id, &[("status", json!("failed")), ("finished_at", json!(now_iso()))]);
                err(400, redact(&e.to_string()))
            }
        }
    }

    /// R160: every game function is already indexed in matching.db, so a round just starts (no seeding).
    fn round_start(&self, round: &Value, calls: i64) -> (u16, Value, i64) {
        let mut r = round.clone();
        let per = round.get("codex_calls").and_then(Value::as_i64).unwrap_or(20).min(calls);
        r["codex_calls"] = json!(per);
        let (code, res) = self.ladder_start(&r);
        (code, res, 0)
    }

    fn loop_start(self: &Arc<Self>, data: &Value) -> Reply {
        if !self.token_ok(data) {
            return err(403, NEEDS_TOKEN);
        }
        let provider = match data.get("llm_provider") {
            Some(Value::String(s)) if !s.is_empty() => s.trim().to_lowercase(),
            _ => "codex".into(),
        };
        let pn = provider_name(&provider);
        if data.get("confirm") != Some(&json!("spend")) {
            return err(400, format!("The {pn} loop needs the spend confirmation."));
        }
        let (Some(minutes), Some(total)) = (
            data.get("minutes").filter(|v| is_int(v)).and_then(Value::as_i64).filter(|n| (1..=720).contains(n)),
            data.get("total_calls").filter(|v| is_int(v)).and_then(Value::as_i64).filter(|n| (1..=1000).contains(n)),
        ) else {
            return err(400, "Loop 1-720 minutes, total Codex calls 1-1000.");
        };
        if self.st.lock().unwrap().loop_info.as_ref().map_or(false, |l| l["active"] == true) {
            return err(409, "A ladder loop is already running.");
        }
        let mut round = data.clone();
        round["codex"] = json!(true);
        round.as_object_mut().unwrap().remove("minutes");
        round.as_object_mut().unwrap().remove("total_calls");
        let (code, res, seeded) = self.round_start(&round, total);
        if code != 200 {
            return (code, res);
        }
        let stop = Arc::new(AtomicBool::new(false));
        let targets_n = res["targets"].as_array().map_or(0, Vec::len);
        {
            let mut st = self.st.lock().unwrap();
            st.loop_stop = Some(stop.clone());
            st.loop_info = Some(json!({ "active": true, "until": epoch() + minutes as f64 * 60.0, "total_calls": total, "used_calls": 0, "rounds": 1, "targets": targets_n, "seeded": seeded, "stopped": null }));
        }
        let me = self.clone();
        std::thread::spawn(move || me.loop_run(round, stop));
        (200, json!({ "started": true, "targets": res["targets"], "minutes": minutes, "total_calls": total }))
    }

    fn loop_update(&self, f: impl FnOnce(&mut Value)) {
        if let Some(l) = self.st.lock().unwrap().loop_info.as_mut() {
            f(l);
        }
    }

    fn loop_run(&self, round: Value, stop: Arc<AtomicBool>) {
        let (claim_wait, claim_poll) = (Duration::from_secs(600), Duration::from_secs(15));
        let reason = loop {
            let (proc, until) = {
                let st = self.st.lock().unwrap();
                (st.ladder.clone(), st.loop_info.as_ref().and_then(|l| l["until"].as_f64()).unwrap_or(0.0))
            };
            if let Some(p) = proc.clone() {
                while p.running() {
                    if stop.load(Ordering::SeqCst) || epoch() >= until {
                        p.interrupt_group(); // state is saved after every tier
                        p.wait();
                        break;
                    }
                    std::thread::sleep(Duration::from_millis(250));
                }
            }
            let targets: Vec<String> = self.st.lock().unwrap().ladder_targets.iter().flatten().cloned().collect();
            let stats = helper(&self.root, "round-stats", &json!({ "targets": targets })).unwrap_or(json!({ "calls": 0, "limit": null }));
            let round_calls = stats["calls"].as_i64().unwrap_or(0);
            let limit = stats["limit"].as_str().map(str::to_string);
            let (used, total) = {
                let mut st = self.st.lock().unwrap();
                let l = st.loop_info.as_mut().unwrap();
                l["used_calls"] = json!(l["used_calls"].as_i64().unwrap_or(0) + round_calls);
                (l["used_calls"].as_i64().unwrap_or(0), l["total_calls"].as_i64().unwrap_or(0))
            };
            let remaining = total - used;
            let code = proc.as_ref().and_then(Proc::exit_code);
            let r: Option<String> = if stop.load(Ordering::SeqCst) {
                Some("Stopped.".into())
            } else if epoch() >= until {
                Some("Time limit reached.".into())
            } else if let Some(l) = limit {
                Some(format!("Provider limit reached: {l}"))
            } else if remaining <= 0 {
                Some("Total Codex call budget used.".into())
            } else if code.map_or(false, |c| c != 0) {
                Some(format!("Round stopped with an error (code {}).", code.unwrap()))
            } else if round_calls == 0 {
                Some("Last round made no model calls; nothing left to try.".into())
            } else {
                None
            };
            if let Some(r) = r {
                break r;
            }
            // next round, retried while another agent holds the Matching row
            let deadline = Instant::now() + claim_wait;
            let (c, res, seeded) = loop {
                let (c, res, seeded) = self.round_start(&round, remaining);
                if c != 409 || !res["error"].as_str().unwrap_or("").contains("is claimed by") || Instant::now() >= deadline || stop.load(Ordering::SeqCst) {
                    break (c, res, seeded);
                }
                let wake = Instant::now() + claim_poll;
                while Instant::now() < wake && !stop.load(Ordering::SeqCst) {
                    std::thread::sleep(Duration::from_millis(250));
                }
                if stop.load(Ordering::SeqCst) {
                    break (c, res, seeded);
                }
            };
            self.loop_update(|l| l["seeded"] = json!(l["seeded"].as_i64().unwrap_or(0) + seeded));
            if c != 200 {
                break res["error"].as_str().unwrap_or("Could not start the next round.").to_string();
            }
            let n = res["targets"].as_array().map_or(0, Vec::len) as i64;
            self.loop_update(|l| {
                l["rounds"] = json!(l["rounds"].as_i64().unwrap_or(0) + 1);
                l["targets"] = json!(l["targets"].as_i64().unwrap_or(0) + n);
            });
        };
        self.loop_update(|l| {
            l["active"] = json!(false);
            l["stopped"] = json!(reason);
        });
    }

    // ----------------------------------------------------------- qwen

    fn qwen_start(self: &Arc<Self>, data: &Value) -> Reply {
        if !self.token_ok(data) {
            return err(403, NEEDS_TOKEN);
        }
        let mut st = self.st.lock().unwrap();
        let active = st.qwen.as_ref().map_or(false, Proc::running) || st.qwen_cleaning;
        let reason = self.qwen_reason(&st);
        if active || reason.is_some() {
            return err(409, reason.unwrap_or_else(|| "A local run is already active.".into()));
        }
        let fail = |this: &Self, msg: String, manifest: Option<&str>| -> Reply {
            meta_set(&this.store, "pipeline_last_error", &redact(&msg).chars().take(500).collect::<String>());
            if let Some(m) = manifest {
                let _ = helper(&this.root, "qwen-fail", &json!({ "manifest": m, "error": redact(&msg) }));
            }
            err(400, msg)
        };
        let lock = match file_lock(&self.store) {
            Ok(l) => l,
            Err(e) => return fail(self, e, None),
        };
        let prep = match helper(&self.root, "qwen-prepare", &json!({ "data": data, "row_authority": self.row_authority })) {
            Ok(v) => v,
            Err(e) => return fail(self, e, None),
        };
        let manifest = prep["manifest"].as_str().unwrap_or("").to_string();
        if let Some(row) = self.row_owner() {
            if Some(&row) != self.row_authority.as_ref() {
                return fail(self, "Matching row ownership changed.".into(), Some(&manifest));
            }
        }
        let folder = PathBuf::from(prep["folder"].as_str().unwrap_or(""));
        let owner = prep["owner"].as_str().unwrap_or("").to_string();
        let run_id = prep["run_id"].as_str().unwrap_or("").to_string();
        let session = prep["session"].as_str().unwrap_or("").to_string();
        let args: Vec<String> = prep["args"].as_array().map(|a| a.iter().filter_map(|v| v.as_str().map(str::to_string)).collect()).unwrap_or_default();
        let me = self.clone();
        let (o2, m2, r2) = (owner.clone(), PathBuf::from(&manifest), run_id.clone());
        let keep = lock.0.try_clone().ok().map(Lock);
        let exit = Box::new(move |_| me.qwen_done(&o2, &m2, &r2, keep));
        let child = match spawn_proc(&args, &self.root, &folder.join("daemon.log"), &[("MATCH_SESSION_ID", session)], Some(&lock.0), exit) {
            Ok(c) => c,
            Err(e) => return fail(self, e.to_string(), Some(&manifest)),
        };
        let options = &prep["options"];
        let mut settings = json!({ "owner": owner, "manifest": manifest, "folder": folder.display().to_string(), "targets": prep["targets"], "mode": "qwen" });
        for k in ["attempts", "until", "policy", "context", "commit"] {
            settings[k] = options[k].clone();
        }
        let _ = runs_upsert(&self.store, &run_id, &[("purpose", json!("pipeline-qwen")), ("owner", json!(owner)), ("pid", json!(child.pid)), ("status", json!("running")), ("started_at", prep["started"].clone()), ("settings", settings)]);
        meta_set(&self.store, "pipeline_last_error", "");
        st.qwen_manifest = Some(PathBuf::from(&manifest));
        st.qwen_run_id = Some(run_id);
        st.qwen_stopping = false;
        st.qwen_cleaning = true;
        st.qwen = Some(child);
        drop(lock);
        (200, json!({ "started": true, "plan": prep["plan"] }))
    }

    /// The daemon ended: recover claims it left behind, record the final state, release the lock.
    fn qwen_done(&self, owner: &str, manifest: &Path, run_id: &str, lock: Option<Lock>) {
        let state = helper(&self.root, "qwen-finish", &json!({ "owner": owner, "manifest": manifest, "run_id": run_id })).ok().and_then(|v| v["state"].as_str().map(str::to_string));
        {
            let mut st = self.st.lock().unwrap();
            st.qwen_cleaning = false;
        }
        drop(lock);
        let status = match state.as_deref() {
            Some(s @ ("completed" | "failed" | "interrupted")) => s,
            _ => "interrupted",
        };
        let _ = runs_upsert(&self.store, run_id, &[("finished_at", json!(now_iso())), ("status", json!(status))]);
        if status == "failed" {
            crate::errlog::record(&self.root, &format!("qwen run {run_id}"), None, &format!("run failed; manifest {}", manifest.display()));
        }
    }
}

/// The last `lines` lines of a log (at most its last 64 KB), with secrets and home paths redacted.
pub fn log_tail(path: &Path, lines: usize) -> String {
    use std::io::{Seek, SeekFrom};
    let mut buf = vec![];
    if let Ok(mut f) = File::open(path) {
        let len = f.metadata().map(|m| m.len()).unwrap_or(0);
        let _ = f.seek(SeekFrom::Start(len.saturating_sub(64 << 10)));
        let _ = f.read_to_end(&mut buf);
    }
    let text = String::from_utf8_lossy(&buf);
    let all: Vec<&str> = text.lines().collect();
    redact(&all[all.len().saturating_sub(lines)..].join("\n"))
}

fn pipeline_mode(data: &Value) -> Result<&'static str, String> {
    let truthy = |k: &str| data.get(k).map_or(false, crate::telemetry::truthy);
    let m = if truthy("mode") {
        util::py_str(&data["mode"])
    } else if data.get("llm") == Some(&json!(true)) || data.get("codex") == Some(&json!(true)) {
        "llm".into()
    } else {
        "cpu".into()
    };
    match m.as_str() {
        "cpu" => Ok("cpu"),
        "qwen" => Ok("qwen"),
        "llm" => Ok("llm"),
        _ => Err("mode must be cpu, qwen or llm.".into()),
    }
}
