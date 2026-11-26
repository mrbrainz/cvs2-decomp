//! HD pipeline process control from the gallery panel: status and start/stop through tools/hd_pipeline.sh, here a
//! fake script in a temporary checkout that records its arguments. Own test binary (process-wide state).
use cvs2_dashboard_core::server::{handle, handle_with_body, Mode};
use serde_json::{json, Value};
use std::path::PathBuf;
use std::time::{Duration, Instant};

fn checkout() -> PathBuf {
    let d = std::env::temp_dir().join(format!("cvs2-hdproc-{}", std::process::id()));
    let _ = std::fs::remove_dir_all(&d);
    std::fs::create_dir_all(d.join("tools")).unwrap();
    std::fs::write(d.join("tools/hd_pipeline.sh"), r#"#!/bin/bash
echo "$*" >> "$(dirname "$0")/calls.log"
case "$1" in
status) echo "{\"coord\":{\"state\":\"stopped\",\"pid\":null},\"main\":{\"state\":\"stopped\",\"pid\":null},\"comfy_local\":true,\"mini\":{\"configured\":false,\"state\":null,\"pid\":null,\"comfy\":null},\"port\":8765,\"lan_host\":\"10.0.0.2\",\"run_dir\":\"$(dirname "$0")/run\"}" ;;
start) sleep 0.3; echo "started $2"; if [ "$2" = mini ]; then echo "hd_pipeline: set HD_MINI_SSH" >&2; exit 1; fi ;;
stop) echo "$2: stopped" ;;
esac
"#).unwrap();
    d
}

fn get(m: &Mode) -> Value {
    serde_json::from_slice(&handle(m, "GET", "/api/gallery/processes").body).unwrap()
}

fn post(m: &Mode, body: Value) -> (u16, Value) {
    let r = handle_with_body(m, "POST", "/api/gallery/processes", Some("application/json"), body.to_string().as_bytes());
    (r.status, serde_json::from_slice(&r.body).unwrap_or(Value::Null))
}

fn until(m: &Mode, f: impl Fn(&Value) -> bool) -> Value {
    let t = Instant::now();
    loop {
        let v = get(m);
        if f(&v) {
            return v;
        }
        assert!(t.elapsed() < Duration::from_secs(10), "timed out: {v}");
        std::thread::sleep(Duration::from_millis(50));
    }
}

#[test]
fn status_start_and_stop_through_the_script() {
    let d = checkout();
    let m = Mode::Cvs2(d.clone());
    cvs2_dashboard_core::control::configure(&d, false, None);
    std::env::set_var("CVS2_HD_COORD", "off");
    let v = until(&m, |v| v["processes"]["coord"]["state"] == "stopped");
    assert_eq!(v["workers"], Value::Null, "no coordinator: no worker contacts");
    assert_eq!((v["enabled"].clone(), v["processes"]["port"].clone()), (json!(false), json!(8765)));
    assert_eq!(post(&m, json!({"action": "start", "what": "coord"})).0, 403, "start needs --allow-local-run");

    cvs2_dashboard_core::control::configure(&d, true, None);
    for bad in [json!({"action": "restart", "what": "coord"}), json!({"action": "start", "what": "mac"}),
                json!({"action": "start", "what": "coord", "local": "yes"}), json!({"action": "start", "what": "coord", "x": 1})] {
        assert_eq!(post(&m, bad.clone()).0, 400, "{bad}");
    }
    let (st, r) = post(&m, json!({"action": "start", "what": "coord", "local": true}));
    assert_eq!((st, r["action"]["state"].as_str()), (200, Some("running")));
    assert_eq!(post(&m, json!({"action": "stop", "what": "all"})).0, 409, "one start or stop at a time");
    let v = until(&m, |v| v["action"]["state"] != "running");
    assert_eq!((v["action"]["state"].as_str(), v["action"]["output"].as_str()), (Some("done"), Some("started coord")));
    post(&m, json!({"action": "start", "what": "mini"}));
    let v = until(&m, |v| v["action"]["state"] != "running" && v["action"]["what"] == "mini");
    assert_eq!((v["action"]["state"].as_str(), v["action"]["code"].as_i64()), (Some("failed"), Some(1)));
    assert!(v["action"]["output"].as_str().unwrap().contains("HD_MINI_SSH"));
    post(&m, json!({"action": "stop", "what": "all"}));
    until(&m, |v| v["action"]["state"] == "done" && v["action"]["what"] == "all");
    let calls = std::fs::read_to_string(d.join("tools/calls.log")).unwrap();
    let acts: Vec<&str> = calls.lines().filter(|l| !l.starts_with("status")).collect();
    assert_eq!(acts, ["start coord --background --local", "start mini --background", "stop all"], "started in the background, no Terminal");
    assert!(calls.lines().any(|l| l == "status --json"));
    // logs: the run dir from the status, only the three names, the end of the file
    std::fs::create_dir_all(d.join("tools/run")).unwrap();
    std::fs::write(d.join("tools/run/coord.log"), (1..=300).map(|i| format!("line {i}\n")).collect::<String>()).unwrap();
    let log = |q: &str| { let r = handle(&m, "GET", &format!("/api/gallery/processes/log?{q}")); (r.status, serde_json::from_slice::<Value>(&r.body).unwrap()) };
    let (st, v) = log("name=coord&lines=3");
    assert_eq!((st, v["text"].as_str()), (200, Some("line 298\nline 299\nline 300")));
    assert_eq!(log("name=../etc").0, 400);
    assert_eq!(log("name=main").1["missing"], json!(true));
    let _ = std::fs::remove_dir_all(&d);
}
