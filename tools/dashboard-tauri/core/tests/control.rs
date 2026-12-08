//! R149: write routes (guards, refusals, bad bodies), run records, child process groups and the
//! native backlog writer against tools/backlog.mjs.
use cvs2_dashboard_core::server::{handle_with_body, Mode};
use cvs2_dashboard_core::{backlog, control, db};
use serde_json::{json, Value};
use std::path::{Path, PathBuf};
use std::process::Command;

fn repo() -> PathBuf {
    Path::new(env!("CARGO_MANIFEST_DIR")).join("../../..").canonicalize().unwrap()
}

fn scratch(name: &str) -> PathBuf {
    let d = std::env::temp_dir().join(format!("cvs2-r149-{}-{name}", std::process::id()));
    let _ = std::fs::remove_dir_all(&d);
    std::fs::create_dir_all(&d).unwrap();
    d
}

const JSON: Option<&str> = Some("application/json");

fn post(root: &Path, path: &str, body: &Value) -> (u16, Value) {
    let r = handle_with_body(&Mode::Cvs2(root.to_path_buf()), "POST", path, JSON, body.to_string().as_bytes());
    (r.status, serde_json::from_slice(&r.body).unwrap_or(Value::Null))
}

fn token(root: &Path) -> String {
    let r = handle_with_body(&Mode::Cvs2(root.to_path_buf()), "GET", "/api/pipeline/status", None, &[]);
    serde_json::from_slice::<Value>(&r.body).unwrap()["token"].as_str().unwrap().to_string()
}

fn context(root: &Path, matching_row: &str) {
    std::fs::write(
        root.join("CONTEXT.md"),
        format!("| Category | Area | Files | Owner | Status |\n|---|---|---|---|---|\n| Match | Matching / automatch | src/*.c | {matching_row} |\n| Backlog | Board | docs/x | – | free |\n"),
    )
    .unwrap();
}

// ----------------------------------------------------------------- transport rules

#[test]
fn post_needs_json_body_and_known_route() {
    let root = scratch("transport");
    control::configure(&root, true, None);
    let mode = Mode::Cvs2(root.clone());
    let go = |path: &str, ct: Option<&str>, body: &[u8]| handle_with_body(&mode, "POST", path, ct, body).status;
    assert_eq!(go("/api/pipeline/start", Some("text/plain"), b"{}"), 400);
    assert_eq!(go("/api/pipeline/start", None, b"{}"), 400);
    assert_eq!(go("/api/pipeline/start", JSON, b""), 400);
    assert_eq!(go("/api/pipeline/start", JSON, &vec![b' '; 1_000_001]), 400);
    assert_eq!(go("/api/nothing", JSON, b"{}"), 501);
    assert_eq!(go("/api/ladder/start", JSON, b"{}"), 501); // legacy alias, not ported
    assert_eq!(handle_with_body(&Mode::Cvs2(root.clone()), "GET", "/api/pipeline/start", None, &[]).status, 404);
    // charset parameter is fine
    assert_eq!(go("/api/pipeline/start", Some("application/json; charset=utf-8"), b"{}"), 403);
}

// ----------------------------------------------------------------- token / enable guards

#[test]
fn disabled_controller_refuses_everything() {
    let root = scratch("disabled");
    context(&root, "– | free");
    control::configure(&root, false, None);
    for p in ["plan", "start", "stop", "integrate", "gatefix"] {
        let (s, v) = post(&root, &format!("/api/pipeline/{p}"), &json!({"token": "x", "count": 1}));
        assert_eq!((s, v["error"].as_str()), (403, Some("Local-run token required.")), "{p}");
    }
    let r = handle_with_body(&Mode::Cvs2(root.clone()), "GET", "/api/pipeline/status", None, &[]);
    let v: Value = serde_json::from_slice(&r.body).unwrap();
    assert_eq!((v["enabled"].clone(), v["token"].clone(), v["active"].clone()), (json!(false), Value::Null, json!(false)));
    assert!(v["reason"].as_str().unwrap().contains("Matching Dashboard.command"));
}

#[test]
fn wrong_or_missing_token_is_403_and_bad_bodies_400() {
    let root = scratch("token");
    context(&root, "– | free");
    control::configure(&root, true, None);
    let t = token(&root);
    assert_eq!(t.len(), 64);
    for p in ["plan", "stop", "integrate", "gatefix"] {
        for body in [json!({}), json!({"token": "nope"}), json!({"token": 7})] {
            assert_eq!(post(&root, &format!("/api/pipeline/{p}"), &body).0, 403, "{p} {body}");
        }
    }
    // not JSON / not an object: start and plan answer 400 before any token talk
    let mode = Mode::Cvs2(root.clone());
    for body in [&b"not json"[..], b"[1]", b"\"s\""] {
        for p in ["start", "plan"] {
            let r = handle_with_body(&mode, "POST", &format!("/api/pipeline/{p}"), JSON, body);
            assert_eq!(r.status, 400, "{p} {:?}", String::from_utf8_lossy(body));
        }
    }
    assert_eq!(post(&root, "/api/pipeline/gatefix", &json!({"token": t, "action": "nope"})).1["error"], "action must be list or fix.");
    assert_eq!(post(&root, "/api/pipeline/gatefix", &json!({"token": t, "action": "fix"})).1["error"], "Give targets or a class.");
    assert_eq!(post(&root, "/api/pipeline/gatefix", &json!({"token": t, "action": "fix", "targets": ["../etc/passwd"]})).1["error"], "No valid blocked targets to repair.");
    assert_eq!(post(&root, "/api/pipeline/start", &json!({"token": t, "mode": "bogus"})).1["error"], "mode must be cpu, qwen or llm.");
    assert_eq!(post(&root, "/api/pipeline/plan", &json!({"token": t, "mode": "cpu", "max_diff": 41})).1["error"], "Gate diff 1-40.");
    // a restarted dashboard has a new token
    control::configure(&root, true, None);
    assert_ne!(token(&root), t);
    assert_eq!(post(&root, "/api/pipeline/stop", &json!({"token": t})).0, 403);
}

// ----------------------------------------------------------------- spend and row guards

#[test]
fn spend_confirmation_and_call_caps() {
    let root = scratch("spend");
    context(&root, "– | free");
    control::configure(&root, true, None);
    let t = token(&root);
    let start = |extra: Value| {
        let mut b = json!({"token": t, "mode": "llm", "set": "near", "count": 1});
        for (k, v) in extra.as_object().unwrap() {
            b[k] = v.clone();
        }
        post(&root, "/api/pipeline/start", &b)
    };
    assert_eq!(start(json!({})).1["error"], "Codex tier needs the spend confirmation.");
    assert_eq!(start(json!({"confirm": "yes"})).0, 400);
    assert_eq!(start(json!({"llm_provider": "claude"})).1["error"], "Claude tier needs the spend confirmation.");
    assert_eq!(start(json!({"llm_provider": "gemini"})).1["error"], "Gemini tier needs the spend confirmation.");
    assert_eq!(start(json!({"llm_provider": "grok", "confirm": "spend"})).1["error"], "Choose a valid LLM provider (codex, claude, gemini) and model.");
    assert_eq!(start(json!({"llm_model": "bad model!", "confirm": "spend"})).0, 400);
    assert_eq!(start(json!({"llm_calls": 0, "confirm": "spend"})).1["error"], "Codex call cap must be 1-100.");
    assert_eq!(start(json!({"llm_calls": 101, "confirm": "spend"})).0, 400);
    assert_eq!(start(json!({"perm_time": 901, "confirm": "spend"})).1["error"], "Permuter 0-900 s, gate diff 1-40.");
    assert_eq!(start(json!({"max_diff": 0, "confirm": "spend"})).0, 400);
    // retry with the free tiers is refused outright
    assert_eq!(post(&root, "/api/pipeline/start", &json!({"token": t, "mode": "cpu", "set": "retry"})).1["error"], "Retry sends functions the free pass already tried to Codex: choose CPU + Model.");
    // the timed loop needs the confirmation and sane bounds
    let lp = |extra: Value| {
        let mut b = json!({"token": t, "mode": "llm", "set": "near", "minutes": 10, "total_calls": 5});
        for (k, v) in extra.as_object().unwrap() {
            b[k] = v.clone();
        }
        post(&root, "/api/pipeline/start", &b)
    };
    assert_eq!(lp(json!({})).1["error"], "The Codex loop needs the spend confirmation.");
    assert_eq!(lp(json!({"confirm": "spend", "minutes": 721})).1["error"], "Loop 1-720 minutes, total Codex calls 1-1000.");
    assert_eq!(lp(json!({"confirm": "spend", "total_calls": 0})).0, 400);
}

#[test]
fn another_agents_matching_row_blocks_runs() {
    let root = scratch("row");
    context(&root, "other-agent 2026-11-04 | claimed");
    control::configure(&root, true, None);
    let t = token(&root);
    let (s, v) = post(&root, "/api/pipeline/start", &json!({"token": t, "mode": "cpu", "set": "near"}));
    assert_eq!((s, v["error"].as_str()), (409, Some("Someone else is matching right now (other-agent 2026-11-04).")));
    let (s, v) = post(&root, "/api/pipeline/integrate", &json!({"token": t}));
    assert_eq!(s, 409);
    assert!(v["error"].as_str().unwrap().contains("other-agent"));
    let r = handle_with_body(&Mode::Cvs2(root.clone()), "GET", "/api/pipeline/status", None, &[]);
    let st: Value = serde_json::from_slice(&r.body).unwrap();
    assert_eq!(st["reason"], "Someone else is matching right now (other-agent 2026-11-04).");
    assert!(st["qwen"].get("seed_reason").is_none());
    // the launcher acting for exactly that owner may proceed past the row check (then fails on spend)
    control::configure(&root, true, Some("other-agent 2026-11-04".into()));
    let t2 = token(&root);
    let (s, v) = post(&root, "/api/pipeline/start", &json!({"token": t2, "mode": "llm"}));
    assert_eq!((s, v["error"].as_str()), (400, Some("Codex tier needs the spend confirmation.")));
}

#[test]
fn edited_app_source_shows_rebuild_needed_and_blocks_runs_until_rebuilt() {
    // R158: the app records its sources at build time (fingerprint::manifest); one status poll notices an edit.
    let root = scratch("rebuild");
    context(&root, "– | free");
    let src = root.join("tools/dashboard-tauri/core/src");
    std::fs::create_dir_all(&src).unwrap();
    std::fs::write(src.join("pipeline.rs"), "// v1").unwrap();
    std::fs::write(root.join("docs/matching-dashboard.html").parent().map(|d| { std::fs::create_dir_all(d).unwrap(); d.join("matching-dashboard.html") }).unwrap(), "<p>").unwrap();
    let status = |root: &Path| -> Value {
        serde_json::from_slice(&handle_with_body(&Mode::Cvs2(root.to_path_buf()), "GET", "/api/pipeline/status", None, &[]).body).unwrap()
    };
    let rebuild = |st: &Value| st["reason"].as_str().map_or(false, |r| r.starts_with("Rebuild needed"));
    let built: &'static str = Box::leak(cvs2_dashboard_core::fingerprint::manifest(&root).into_boxed_str());
    control::configure(&root, true, None).set_built_sources(built);
    assert!(!rebuild(&status(&root)));
    std::fs::write(src.join("pipeline.rs"), "// v2").unwrap();
    let st = status(&root);
    let reason = st["reason"].as_str().unwrap();
    assert!(reason.starts_with("Rebuild needed: pipeline.rs changed since this app was built."), "{reason}");
    let (s, v) = post(&root, "/api/pipeline/start", &json!({"token": token(&root), "mode": "cpu", "set": "near"}));
    assert_eq!((s, v["error"].as_str()), (409, Some(reason)));
    // a fresh build records the new tree and clears it
    let rebuilt: &'static str = Box::leak(cvs2_dashboard_core::fingerprint::manifest(&root).into_boxed_str());
    control::configure(&root, true, None).set_built_sources(rebuilt);
    assert!(!rebuild(&status(&root)));
    // the CLI server (no build record) never reports it
    control::configure(&root, true, None);
    std::fs::write(src.join("pipeline.rs"), "// v3").unwrap();
    assert!(!rebuild(&status(&root)));
}

// ----------------------------------------------------------------- run records and processes

#[test]
fn runs_upsert_round_trips_through_the_reader() {
    let root = scratch("runs");
    let dir = root.join("try/matching");
    std::fs::create_dir_all(&dir).unwrap();
    let con = rusqlite::Connection::open(dir.join("matching.db")).unwrap();
    con.execute_batch(
        "CREATE TABLE runs(run_id TEXT PRIMARY KEY, purpose TEXT, owner TEXT, pid INTEGER, status TEXT, settings_json TEXT, summary_json TEXT, started_at TEXT, finished_at TEXT, stop_reason TEXT);
         CREATE TABLE meta(key TEXT PRIMARY KEY, value TEXT);",
    )
    .unwrap();
    drop(con);
    control::runs_upsert(&dir, "r1", &[("purpose", json!("pipeline-ladder")), ("owner", json!("dashboard")), ("pid", json!(4242)), ("status", json!("running")), ("settings", json!({"b": 1, "a": [2]}))]).unwrap();
    control::runs_upsert(&dir, "r1", &[("status", json!("completed")), ("finished_at", json!("2026-11-04T00:00:00+00:00"))]).unwrap();
    assert!(control::runs_upsert(&dir, "r1", &[("bogus", json!(1))]).is_err());
    control::meta_set(&dir, "pipeline_last_error", "boom");
    let store = db::Store::new(&root);
    let rows = db::runs_list(&store, Some("pipeline-ladder"), 5).unwrap();
    assert_eq!(rows.len(), 1);
    assert_eq!((rows[0]["status"].clone(), rows[0]["pid"].clone(), rows[0]["settings"].clone()), (json!("completed"), json!(4242), json!({"a": [2], "b": 1})));
    assert_eq!(db::meta_get(&store, "pipeline_last_error").as_deref(), Some("boom"));
    // sorted-key JSON like Python's json.dumps(sort_keys=True)
    let raw: String = rusqlite::Connection::open(dir.join("matching.db")).unwrap().query_row("SELECT settings_json FROM runs", [], |r| r.get(0)).unwrap();
    assert_eq!(raw, r#"{"a":[2],"b":1}"#);
    // no database yet: refuse instead of inventing one
    assert!(control::runs_upsert(&root.join("nowhere"), "x", &[]).is_err());
}

#[cfg(unix)]
mod unix_processes {
    use super::*;
    use std::sync::mpsc;
    use std::time::{Duration, Instant};

    fn wait_for(what: &str, mut f: impl FnMut() -> bool) {
        let t = Instant::now();
        while !f() {
            assert!(t.elapsed() < Duration::from_secs(10), "timed out: {what}");
            std::thread::sleep(Duration::from_millis(20));
        }
    }

    #[test]
    fn stopping_a_run_ends_its_whole_process_group() {
        let dir = scratch("group");
        let (tx, rx) = mpsc::channel();
        // a grandchild must die with the group, not just the direct child (python: KeyboardInterrupt on SIGINT)
        let script = "import subprocess,time; subprocess.Popen(['sleep','30']); time.sleep(30)";
        let args: Vec<String> = ["python3", "-c", script].iter().map(|s| s.to_string()).collect();
        let p = control::spawn_proc(&args, &dir, &dir.join("log"), &[], None, Box::new(move |c| tx.send(c).unwrap())).unwrap();
        assert!(p.running());
        std::thread::sleep(Duration::from_millis(800));
        assert!(control::group_alive(p.pid));
        p.interrupt_group();
        let code = rx.recv_timeout(Duration::from_secs(10)).expect("exit callback");
        assert!(code.is_some() && code != Some(0), "interrupted, got {code:?}");
        assert!(!p.running());
        wait_for("group empty", || !control::group_alive(p.pid));
    }

    #[test]
    fn child_has_its_own_group_and_logs_output() {
        let dir = scratch("log");
        let args: Vec<String> = ["sh", "-c", "echo hello; echo oops >&2; exit 3"].iter().map(|s| s.to_string()).collect();
        let p = control::spawn_proc(&args, &dir, &dir.join("run.log"), &[("R149_X", "1".into())], None, Box::new(|_| {})).unwrap();
        assert_eq!(p.wait(), Some(3));
        let log = std::fs::read_to_string(dir.join("run.log")).unwrap();
        assert!(log.contains("hello") && log.contains("oops"));
        assert_ne!(p.pid as i32, std::process::id() as i32);
    }

    #[test]
    fn run_lock_outlives_the_parent_handle() {
        let dir = scratch("lock");
        let path = dir.join("pipeline.lock");
        let f = std::fs::OpenOptions::new().create(true).append(true).open(&path).unwrap();
        f.try_lock().unwrap();
        let args: Vec<String> = ["sh", "-c", "sleep 1.5"].iter().map(|s| s.to_string()).collect();
        let p = control::spawn_proc(&args, &dir, &dir.join("log"), &[], Some(&f), Box::new(|_| {})).unwrap();
        drop(f); // the dashboard goes away; the child still holds the inherited descriptor
        let other = std::fs::OpenOptions::new().append(true).open(&path).unwrap();
        assert!(other.try_lock().is_err(), "child must keep the lock");
        p.wait();
        wait_for("lock released", || other.try_lock().is_ok());
    }
}

// ----------------------------------------------------------------- picked functions, chosen steps, live output (R163)

fn until(what: &str, mut f: impl FnMut() -> bool) {
    let t = std::time::Instant::now();
    while !f() {
        assert!(t.elapsed() < std::time::Duration::from_secs(60), "timed out: {what}");
        std::thread::sleep(std::time::Duration::from_millis(50));
    }
}

/// A checkout with the real Python tools, its own matching.db and a tiny src/, so nothing touches the real queue.
fn tools_checkout(name: &str) -> PathBuf {
    let root = scratch(name).canonicalize().unwrap();
    for d in ["tools/dashboard-tauri/helpers", "src", "config", "try"] {
        std::fs::create_dir_all(root.join(d)).unwrap();
    }
    for e in std::fs::read_dir(repo().join("tools")).unwrap().flatten().filter(|e| e.path().extension().map_or(false, |x| x == "py")) {
        std::fs::copy(e.path(), root.join("tools").join(e.file_name())).unwrap();
    }
    for f in ["tools/dashboard-tauri/helpers/control_helper.py", "config/library_tus.txt"] {
        std::fs::copy(repo().join(f), root.join(f)).unwrap();
    }
    std::fs::write(root.join("src/alpha.c"), "INCLUDE_ASM(\"asm/nonmatchings/alpha\", one);\nINCLUDE_ASM(\"asm/nonmatchings/alpha\", two);\n").unwrap();
    context(&root, "– | free");
    // a repository of its own: matching.default_queue() follows git to the main checkout's queue otherwise
    assert!(Command::new("git").args(["init", "-q", "-b", "main"]).current_dir(&root).status().unwrap().success());
    let o = Command::new("python3").args(["-c", "import sys; sys.path.insert(0,'tools'); import match_db; match_db.ladder_save('try/matching', {}); match_db.runs_upsert('try/matching', 'init', status='completed')"]).current_dir(&root).output().unwrap();
    assert!(o.status.success() && root.join("try/matching/matching.db").is_file(), "{}", String::from_utf8_lossy(&o.stderr));
    root
}

#[test]
fn picked_functions_run_the_chosen_steps_in_order_with_live_output() {
    let root = tools_checkout("picked");
    // the real ladder with stand-in steps: no compiler, no game files
    let ladder = root.join("tools/match_ladder.py");
    let fakes = "def _fake(name, score):\n    def step(target, s, d, cfg):\n        time.sleep(0.4)\n        p = ROOT / f'try/{target[-3:]}_{name}.c'\n        p.write_text(name)\n        return (score, p, {}) if score is not None else (None, None, {'skipped': 'no compile'})\n    return step\nTIER_FNS = dict(t0=_fake('t0', None), t_fix=_fake('t_fix', 5), t1=_fake('t1', 4), t2=_fake('t2', 2), t3=_fake('t3', 1), t4=None)\n\n\nif __name__ == '__main__':";
    std::fs::write(&ladder, std::fs::read_to_string(&ladder).unwrap().replace("if __name__ == '__main__':", fakes)).unwrap();
    control::configure(&root, true, None);
    let t = token(&root);
    let req = |stages: Value| json!({"token": t, "mode": "cpu", "set": "picked", "targets": ["alpha/two", "alpha/gone", "alpha/one"], "stages": stages});
    let (s, v) = post(&root, "/api/pipeline/plan", &req(json!(["t2", "t_fix", "t0"])));
    assert_eq!((s, v["plan"]["targets"].clone(), v["plan"]["tiers"].as_str()), (200, json!(["alpha/two", "alpha/one"]), Some("t0,t_fix,t2")), "{v}");
    assert_eq!(post(&root, "/api/pipeline/start", &req(json!([]))).1["error"], "Choose at least one step.");
    assert_eq!(post(&root, "/api/pipeline/start", &req(json!(["t4"]))).0, 400, "a model step never starts from the free pass");
    let log = || -> Value {
        serde_json::from_slice::<Value>(&handle_with_body(&Mode::Cvs2(root.clone()), "GET", "/api/pipeline/log?lines=300", None, &[]).body).unwrap()["logs"].clone()
    };
    assert_eq!(log(), json!([]));
    let (s, v) = post(&root, "/api/pipeline/start", &req(json!(["t2", "t_fix", "t0"])));
    assert_eq!(s, 200, "{v}");
    let mut live = false;
    until("run", || {
        let l = log();
        let text = l[0]["text"].as_str().unwrap_or("").to_string();
        live |= l[0]["running"] == true && text.contains("alpha/two t0:") && !text.contains("[2/2]");
        l[0]["running"] == false
    });
    assert!(live, "progress must be readable while the run works on the first function: {}", log());
    let l = log();
    let text = l[0]["text"].as_str().unwrap();
    assert_eq!(l[0]["worker"], "pipeline");
    let mut at = 0;
    for want in ["[1/2] alpha/two", "alpha/two t0: Draft doesn't compile", "alpha/two t_fix: diff 5", "alpha/two t2: diff 2", "[2/2] alpha/one", "alpha/one t2: diff 2"] {
        at += text[at..].find(want).unwrap_or_else(|| panic!("{want:?} missing or out of order in:\n{text}"));
    }
    assert!(!text.contains(" t1:") && !text.contains(" t3:"), "steps not chosen do not run");
    let rec = db::ladder_load(&db::Store::new(&root), None).unwrap().into_iter().find(|(k, _)| k == "alpha/one").unwrap().1;
    assert_eq!(rec["best_score"], 2);
}

/// R162: the workbench routes with a stand-in tool: token, argument checks, guards, background runs.
#[test]
fn workbench_needs_the_token_and_promotes_only_behind_the_integration_guards() {
    let root = tools_checkout("workbench");
    std::fs::write(root.join("tools/match_workbench.py"), r#"
import json, sys, time
a = sys.argv[1:]
if a[0] in ('load', 'compile', 'refs'):
    r = json.load(sys.stdin)
    print(json.dumps(dict(error='no such function') if r['target'] == 'alpha/gone' else dict(op=a[0], got=r)))
else:
    print('working on', a[1], flush=True)
    time.sleep(0.6)
    f = dict(zip(a[2::2], a[3::2]))
    json.dump(dict(op=a[0], draft=open(f['--draft']).read(), integrated=[a[1]], commit='c', failed={}, seconds=f.get('--time'), owner=f.get('--row-owner')), open(f['--result'], 'w'))
"#).unwrap();
    control::configure(&root, true, None);
    let t = token(&root);
    let go = |action: &str, target: &str, text: &str| post(&root, "/api/workbench", &json!({"token": t, "action": action, "target": target, "text": text}));
    for action in ["load", "compile", "permute", "promote", "permute-result"] {
        assert_eq!(post(&root, "/api/workbench", &json!({"token": "x", "action": action, "target": "alpha/one", "text": "c"})).0, 403, "{action}");
    }
    for bad in ["", "alpha", "../a/b", "alpha/one;x", "--help/x", "a/b/c", "alpha/..", "alpha/$(id)", "alpha/one\n", "alpha/`id`", "alpha/one x", "/etc/passwd", "alpha/\u{e9}"] {
        for action in ["load", "refs", "compile", "permute", "promote"] {
            assert_eq!(go(action, bad, "int x;").0, 400, "{action} {bad}");
        }
    }
    assert_eq!(go("compile", "alpha/one", "int x;").1, json!({"op": "compile", "got": {"target": "alpha/one", "text": "int x;"}}));
    assert_eq!(go("load", "alpha/gone", ""), (400, json!({"error": "no such function"})));
    assert_eq!(go("compile", "alpha/one", " ").0, 400);
    assert_eq!(go("other", "alpha/one", "c").0, 400);

    assert_eq!(go("permute", "alpha/one", "near").0, 202);
    assert_eq!(go("permute", "alpha/one", "near").0, 409, "one permuter at a time");
    until("permuter", || go("permute-result", "", "").1["running"] == false);
    let r = go("permute-result", "", "").1["result"].clone();
    assert_eq!((r["draft"].as_str(), r["seconds"].as_str()), (Some("near\n"), Some("120")), "{r}");

    context(&root, "someone | claimed");
    assert_eq!(go("promote", "alpha/one", "good").0, 409, "another holder of the matching row blocks it");
    context(&root, "– | free");
    assert_eq!(go("promote", "alpha/one", "good").0, 202);
    assert_eq!(go("promote", "alpha/one", "good").0, 409, "one integration at a time");
    let status = || serde_json::from_slice::<Value>(&handle_with_body(&Mode::Cvs2(root.clone()), "GET", "/api/pipeline/status", None, &[]).body).unwrap();
    until("promotion", || status()["integrating"] == false);
    assert_eq!(status()["integration_result"]["draft"], "good\n");

    control::configure(&root, false, None);
    assert_eq!(go("load", "alpha/one", "").0, 403, "no run control, no source");
}

/// R162/R165 routes over a real socket: loopback only, and the same Host, Origin and JSON checks as the run controls.
#[test]
fn source_routes_refuse_foreign_requests_like_the_control_routes() {
    use std::io::{Read, Write};
    let root = tools_checkout("wire");
    for (tool, out) in [("match_workbench.py", "wb"), ("match_structs.py", "st")] {
        std::fs::write(root.join("tools").join(tool), format!("import sys\nsys.stdin.read()\nprint('{{\"ok\": \"{out}\"}}')\n")).unwrap();
    }
    control::configure(&root, true, None);
    let t = token(&root);
    let (addr, _h) = cvs2_dashboard_core::http::serve(std::sync::Arc::new(Mode::Cvs2(root.clone())), 0).unwrap();
    assert!(addr.ip().is_loopback());
    let me = format!("127.0.0.1:{}", addr.port());
    let own = format!("http://{me}");
    let send = |method: &str, path: &str, host: &str, origin: Option<&str>, ctype: &str, body: &str| -> (u16, String) {
        let mut s = std::net::TcpStream::connect(addr).unwrap();
        let origin = origin.map_or(String::new(), |o| format!("Origin: {o}\r\n"));
        write!(s, "{method} {path} HTTP/1.1\r\nHost: {host}\r\n{origin}Content-Type: {ctype}\r\nContent-Length: {}\r\n\r\n{body}", body.len()).unwrap();
        let mut r = String::new();
        s.read_to_string(&mut r).unwrap();
        (r[9..12].parse().unwrap(), r)
    };
    const JSON: &str = "application/json";
    for (path, body, ok) in [
        ("/api/workbench", json!({"token": t, "action": "load", "target": "alpha/one"}).to_string(), Some("wb")),
        ("/api/structs", json!({"token": t, "action": "map"}).to_string(), Some("st")),
        ("/api/pipeline/stop", json!({"token": t}).to_string(), None),
    ] {
        assert_eq!(send("POST", path, &me, None, JSON, &body).0, 403, "{path} without Origin");
        assert_eq!(send("POST", path, &me, Some("null"), JSON, &body).0, 403, "{path} opaque Origin");
        assert_eq!(send("POST", path, &me, Some("http://evil.example"), JSON, &body).0, 403, "{path} foreign Origin");
        assert_eq!(send("POST", path, "evil.example", Some(&own), JSON, &body).0, 403, "{path} foreign Host");
        assert_eq!(send("POST", path, &me, Some(&own), "text/plain", &body).0, 400, "{path} form post");
        assert_eq!(send("POST", path, &me, Some(&own), JSON, &body.replace(&t, "guess")).0, 403, "{path} wrong token");
        assert_eq!(send("GET", path, &me, Some(&own), JSON, "").0, 404, "{path} is never readable by GET");
        let (s, r) = send("POST", path, &me, Some(&own), JSON, &body);
        assert_eq!(s, 200, "{path}");
        assert!(ok.map_or(true, |o| r.contains(o)) && !r.contains("Access-Control-Allow-Origin"), "{path}");
    }
}

#[test]
fn struct_edits_run_behind_the_integration_guards_and_travel_in_a_file() {
    let root = tools_checkout("structs");
    std::fs::write(root.join("tools/match_structs.py"), "import json, sys, time\na = sys.argv[1:]\nf = dict(zip(a[1::2], a[2::2]))\ntime.sleep(0.5)\njson.dump(dict(argv=a, got=json.load(open(f['--request']))), open(f['--result'], 'w'))\n").unwrap();
    control::configure(&root, true, None);
    let t = token(&root);
    let evil = "x; touch pwned $(touch pwned)";
    let go = |action: &str| post(&root, "/api/structs", &json!({"token": t, "action": action, "old": evil, "new": evil}));
    assert_eq!(go("other").0, 400);
    context(&root, "someone | claimed");
    assert_eq!((go("edit").0, go("rename").0), (409, 409));
    context(&root, "– | free");
    assert_eq!(go("rename").0, 202);
    assert_eq!(go("edit").0, 409, "one change at a time");
    let status = || serde_json::from_slice::<Value>(&handle_with_body(&Mode::Cvs2(root.clone()), "GET", "/api/pipeline/status", None, &[]).body).unwrap();
    until("rename", || status()["integrating"] == false);
    let r = status()["integration_result"].clone();
    assert_eq!(r["got"], json!({"action": "rename", "old": evil, "new": evil}), "the token stays out of the file");
    assert!(!r["argv"].to_string().contains("touch") && !root.join("pwned").exists());
}

// ----------------------------------------------------------------- backlog writer vs backlog.mjs

fn node_ok() -> bool {
    Command::new("node").arg("--version").output().map_or(false, |o| o.status.success())
}

/// A checkout-shaped copy holding just the board files.
fn board_copy(name: &str) -> PathBuf {
    let dst = scratch(name);
    std::fs::create_dir_all(dst.join("docs/archive")).unwrap();
    for f in backlog::FILES {
        std::fs::copy(repo().join(format!("docs/{f}.js")), dst.join(format!("docs/{f}.js"))).unwrap();
        std::fs::copy(repo().join(format!("docs/archive/{f}-done.js")), dst.join(format!("docs/archive/{f}-done.js"))).unwrap();
    }
    dst
}

fn read_all(root: &Path) -> Vec<Vec<u8>> {
    backlog::FILES
        .iter()
        .flat_map(|f| [root.join(format!("docs/{f}.js")), root.join(format!("docs/archive/{f}-done.js"))])
        .map(|p| std::fs::read(p).unwrap())
        .collect()
}

fn node_save(root: &Path, edit: &Value) -> (i32, String, String) {
    use std::io::Write;
    let mut c = Command::new("node")
        .arg(repo().join("tools/backlog.mjs"))
        .arg("save")
        .env("BACKLOG_ROOT", root)
        .stdin(std::process::Stdio::piped())
        .stdout(std::process::Stdio::piped())
        .stderr(std::process::Stdio::piped())
        .spawn()
        .unwrap();
    c.stdin.take().unwrap().write_all(edit.to_string().as_bytes()).unwrap();
    let o = c.wait_with_output().unwrap();
    (o.status.code().unwrap(), String::from_utf8_lossy(&o.stdout).into(), String::from_utf8_lossy(&o.stderr).into())
}

fn base_of(root: &Path, key: &str) -> String {
    let r = handle_with_body(&Mode::Cvs2(root.to_path_buf()), "GET", "/api/backlog", None, &[]);
    serde_json::from_slice::<Value>(&r.body).unwrap()[key].as_str().unwrap().to_string()
}

#[test]
fn sync_is_lossless_and_matches_node() {
    if !node_ok() {
        eprintln!("skipped: node missing");
        return;
    }
    let (a, b) = (board_copy("sync-rust"), board_copy("sync-node"));
    let before = read_all(&a);
    let out = backlog::sync_files(&a).unwrap();
    let node = Command::new("node").arg(repo().join("tools/backlog.mjs")).arg("sync").env("BACKLOG_ROOT", &b).output().unwrap();
    assert!(node.status.success());
    assert_eq!(read_all(&a), read_all(&b), "Rust sync must write byte-identical files to backlog.mjs sync");
    assert_eq!(out.trim(), String::from_utf8_lossy(&node.stdout).trim());
    // the committed files were produced by that same writer, so a second pass changes nothing
    assert_eq!(read_all(&a), before, "sync must be lossless on the committed board");
}

#[test]
fn save_matches_node_for_upsert_reorder_and_refusals() {
    if !node_ok() {
        eprintln!("skipped: node missing");
        return;
    }
    let (a, b) = (board_copy("save-rust"), board_copy("save-node"));
    let key = "matching";
    let ids: Vec<String> = {
        let t = std::fs::read_to_string(a.join("docs/matching-roadmap.js")).unwrap();
        let v: Value = serde_json::from_str(t.split_once("] = ").unwrap().1.trim_end().trim_end_matches(';')).unwrap();
        assert_eq!(v["data"]["activities"].as_array().is_some(), true);
        v["data"]["activities"].as_array().unwrap().iter().map(|i| i["id"].as_str().unwrap().to_string()).collect()
    };
    assert!(ids.len() >= 3, "need a few active tickets");
    let edits = |root: &Path| -> Vec<Value> {
        let base = base_of(root, key);
        vec![
            json!({"backlog": key, "base": base, "op": "upsert", "item": {"id": ids[0], "note": "r149 test note", "size": "L"}}),
            json!({"backlog": key, "base": base, "op": "upsert", "item": {"id": "R9999", "title": "New ticket", "description": "d", "extra": 1}}),
            json!({"backlog": key, "base": base, "op": "reorder", "ids": [ids[2], ids[0]]}),
            json!({"backlog": key, "base": "0".repeat(64), "op": "upsert", "item": {"id": ids[0]}}),
            json!({"backlog": "nope", "base": base, "op": "upsert", "item": {"id": "x"}}),
            json!({"backlog": key, "base": base, "op": "upsert", "item": {"id": ""}}),
            json!({"backlog": key, "base": base, "op": "upsert", "item": {"id": ids[1], "status": "Bogus"}}),
            json!({"backlog": key, "base": base, "op": "upsert", "item": {"id": ids[1], "depends": ["R-missing"]}}),
            json!({"backlog": key, "base": base, "op": "reorder", "ids": ["R-nope"]}),
            json!({"backlog": key, "base": base, "op": "reorder", "ids": [ids[0], ids[0]]}),
            json!({"backlog": key, "base": base, "op": "wiggle"}),
        ]
    };
    // edits are applied one after the other, each against the file as the previous one left it
    for i in 0..11 {
        let (ea, eb) = (edits(&a)[i].clone(), edits(&b)[i].clone());
        let (status, payload) = backlog::save(&a, ea.to_string().as_bytes());
        let (code, out, errtxt) = node_save(&b, &eb);
        let (want_status, want) = match code {
            0 => (200, serde_json::from_str::<Value>(out.trim().lines().last().unwrap()).unwrap()),
            2 => (400, serde_json::from_str(errtxt.trim().lines().last().unwrap()).unwrap()),
            3 => (409, serde_json::from_str(errtxt.trim().lines().last().unwrap()).unwrap()),
            c => panic!("node exit {c}: {errtxt}"),
        };
        assert_eq!((status, &payload), (want_status, &want), "edit {i}: {ea}");
        assert_eq!(read_all(&a), read_all(&b), "files differ after edit {i}");
    }
    // not JSON at all
    assert_eq!(backlog::save(&a, b"nope").0, 400);
}

#[test]
fn backlog_routes_report_codes() {
    let root = board_copy("routes");
    let key = "matching";
    let base = base_of(&root, key);
    let (s, v) = post(&root, "/api/backlog", &json!({"backlog": key, "base": "bad", "op": "upsert", "item": {"id": "R1"}}));
    assert_eq!((s, v["code"].as_str()), (409, Some("stale")));
    let (s, v) = post(&root, "/api/backlog", &json!({"backlog": key, "base": base, "op": "zzz"}));
    assert_eq!((s, v["code"].as_str()), (400, Some("invalid")));
    let (s, v) = post(&root, "/api/backlog", &json!({"backlog": key, "base": base, "op": "upsert", "item": {"id": "R9998", "title": "Via route"}}));
    assert_eq!(s, 200);
    assert_eq!(v["hash"], json!(backlog::sha256_hex(&std::fs::read(root.join("docs/matching-roadmap.js")).unwrap())));
    assert_eq!(base_of(&root, key), v["hash"].as_str().unwrap());
    let (s, v) = post(&root, "/api/backlog/sync", &json!({}));
    assert_eq!((s, v["ok"].clone()), (200, json!(true)));
    assert!(v["output"].as_str().unwrap().contains("active"));
    // publish needs a git checkout with an upstream; this copy has none (no git state at all)
    let (s, _) = post(&root, "/api/backlog/publish", &json!({}));
    assert!(s == 400 || s == 409, "publish without upstream, got {s}");
}

#[test]
fn publish_commits_only_backlog_files_and_pushes() {
    let git = |dir: &Path, args: &[&str]| {
        let o = Command::new("git").args(args).current_dir(dir).env("GIT_AUTHOR_NAME", "t").env("GIT_AUTHOR_EMAIL", "t@t").env("GIT_COMMITTER_NAME", "t").env("GIT_COMMITTER_EMAIL", "t@t").output().unwrap();
        assert!(o.status.success(), "git {args:?}: {}", String::from_utf8_lossy(&o.stderr));
        String::from_utf8_lossy(&o.stdout).trim().to_string()
    };
    if Command::new("git").arg("--version").output().is_err() {
        return;
    }
    let bare = scratch("pub-remote");
    git(&bare, &["init", "-q", "--bare", "-b", "main"]);
    let root = board_copy("pub-work");
    context(&root, "– | free");
    std::fs::write(root.join("CONTEXT.md"), "| Category | Area | Files | Owner | Status |\n|---|---|---|---|---|\n| Backlog | Board | docs/x | – | free |\n").unwrap();
    git(&root, &["init", "-q", "-b", "main"]);
    git(&root, &["add", "."]);
    git(&root, &["commit", "-q", "-m", "init"]);
    git(&root, &["remote", "add", "origin", bare.to_str().unwrap()]);
    git(&root, &["push", "-q", "-u", "origin", "main"]);
    // nothing to do
    let (s, v) = post(&root, "/api/backlog/publish", &json!({}));
    assert_eq!((s, v["error"].as_str()), (400, Some("Nothing to commit or push.")));
    // an edit plus an unrelated dirty file: only the board file is committed
    let (s, _) = post(&root, "/api/backlog", &json!({"backlog": "matching", "base": base_of(&root, "matching"), "op": "upsert", "item": {"id": "R9997", "title": "Published"}}));
    assert_eq!(s, 200);
    std::fs::write(root.join("unrelated.txt"), "keep out").unwrap();
    git(&root, &["add", "unrelated.txt"]);
    let st: Value = serde_json::from_slice(&handle_with_body(&Mode::Cvs2(root.clone()), "GET", "/api/backlog/status", None, &[]).body).unwrap();
    assert_eq!(st["changed"], json!(["docs/matching-roadmap.js"]));
    assert_eq!(st["upstream"], "origin/main");
    let (s, v) = post(&root, "/api/backlog/publish", &json!({}));
    assert_eq!(s, 200, "{v}");
    assert_eq!((v["files"].clone(), v["pushed"].clone()), (json!(["docs/matching-roadmap.js"]), json!(1)));
    assert_eq!(git(&root, &["show", "--name-only", "--format=%s", "HEAD"]).lines().collect::<Vec<_>>()[0], "Docs: backlog board edits, +0 matched (INCLUDE_ASM unchanged)");
    assert!(git(&root, &["show", "--name-only", "--format=", "HEAD"]).lines().all(|l| l.starts_with("docs/")));
    assert_eq!(git(&root, &["rev-parse", "HEAD"]), git(&root, &["ls-remote", "origin", "main"]).split_whitespace().next().unwrap());
    // a claimed Backlog row blocks publishing
    std::fs::write(root.join("CONTEXT.md"), "| Category | Area | Files | Owner | Status |\n|---|---|---|---|---|\n| Backlog | Board | docs/x | agent-1 | claimed |\n").unwrap();
    let (s, v) = post(&root, "/api/backlog/publish", &json!({}));
    assert_eq!((s, v["code"].as_str()), (409, Some("claimed")));
}

// ----------------------------------------------------------------- message log (R154)

fn errors(root: &Path) -> Value {
    let r = handle_with_body(&Mode::Cvs2(root.to_path_buf()), "GET", "/api/pipeline/errors", None, &[]);
    assert_eq!(r.status, 200);
    serde_json::from_slice(&r.body).unwrap()
}

#[test]
fn refused_actions_are_logged_and_served_newest_first() {
    let root = scratch("errlog");
    context(&root, "– | free");
    control::configure(&root, true, None);
    assert_eq!(errors(&root)["errors"], json!([]));
    let t = token(&root);
    let (s, _) = post(&root, "/api/pipeline/start", &json!({"token": t, "mode": "llm", "set": "near"}));
    assert_eq!(s, 400);
    post(&root, "/api/pipeline/start", &json!({"token": t, "mode": "llm", "set": "near"})); // identical repeat: logged once
    assert_eq!(post(&root, "/api/pipeline/integrate", &json!({"token": "wrong"})).0, 403);
    handle_with_body(&Mode::Cvs2(root.clone()), "POST", "/api/pipeline/start", Some("text/plain"), b"{}");
    let e = errors(&root);
    assert_eq!(e["log"], "try/matching/dashboard-errors.jsonl");
    let list = e["errors"].as_array().unwrap();
    assert_eq!(list.len(), 3);
    assert_eq!((list[0]["source"].as_str(), list[0]["status"].as_i64()), (Some("POST /api/pipeline/start"), Some(400)));
    assert!(list[0]["message"].as_str().unwrap().contains("application/json"));
    assert_eq!((list[1]["source"].as_str(), list[1]["status"].as_i64(), list[1]["message"].as_str()), (Some("POST /api/pipeline/integrate"), Some(403), Some("Local-run token required.")));
    assert_eq!(list[2]["message"], "Codex tier needs the spend confirmation.");
    assert!(list[2]["time"].as_str().unwrap().ends_with('Z'));
    // successes are not logged; the file is plain JSON lines that survive a restart
    let text = std::fs::read_to_string(root.join("try/matching/dashboard-errors.jsonl")).unwrap();
    assert_eq!(text.lines().count(), 3);
    control::configure(&root, true, None);
    assert_eq!(errors(&root)["errors"].as_array().unwrap().len(), 3);
}

#[test]
fn message_log_is_bounded() {
    let root = scratch("errlog-cap");
    for i in 0..4000 {
        cvs2_dashboard_core::errlog::record(&root, "test", Some(400), &format!("message {i} {}", "x".repeat(200)));
    }
    let n = std::fs::read_to_string(root.join("try/matching/dashboard-errors.jsonl")).unwrap().lines().count();
    assert!(n < 3000, "log must be trimmed, has {n} lines");
    let newest = cvs2_dashboard_core::errlog::recent(&root, 1);
    assert!(newest[0]["message"].as_str().unwrap().starts_with("message 3999 "));
}

#[test]
fn page_has_a_messages_panel() {
    let html = std::fs::read_to_string(repo().join("docs/matching-dashboard.html")).unwrap();
    for needle in ["id=\"msglog\"", "/api/pipeline/errors", "loadMessages()"] {
        assert!(html.contains(needle), "{needle}");
    }
}
