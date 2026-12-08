//! P134: pipeline candidates in the HD gallery against a fake loopback coordinator (synthetic PNGs, no disc bytes).
//! Own test binary: it sets CVS2_HD_COORD for the whole process.
use cvs2_dashboard_core::gallery;
use cvs2_dashboard_core::server::{handle, handle_with_body, Mode};
use serde_json::{json, Value};
use std::io::{BufRead, BufReader, Read, Write};
use std::path::{Path, PathBuf};
use std::sync::{Arc, Mutex};

fn png(path: &Path, w: u32, h: u32, ctype: u8, depth: u8) {
    std::fs::create_dir_all(path.parent().unwrap()).unwrap();
    let mut b = b"\x89PNG\r\n\x1a\n\0\0\0\x0dIHDR".to_vec();
    b.extend(w.to_be_bytes());
    b.extend(h.to_be_bytes());
    b.extend([depth, ctype, 0, 0, 0, 0, 0, 0, 0]);
    std::fs::write(path, b).unwrap();
}

fn checkout() -> PathBuf {
    let d = std::env::temp_dir().join(format!("cvs2-p134-{}", std::process::id()));
    let _ = std::fs::remove_dir_all(&d);
    png(&d.join("assets/tex/afs02_010_m20_0.png"), 16, 8, 6, 8);
    png(&d.join("assets/tex/afs02_010_m20_1.png"), 8, 8, 6, 8);
    png(&d.join("assets/ss/433/chars/0001_8x8.png"), 8, 8, 6, 8);
    png(&d.join("assets/hd/candidates/tex/afs02_010_m20_0/7/post.png"), 64, 32, 6, 8);
    png(&d.join("assets/hd/candidates/tex/afs02_010_m20_0/7/raw.png"), 64, 32, 6, 8);
    std::fs::create_dir_all(d.join("docs")).unwrap();
    std::fs::write(d.join("docs/hd-gallery.html"), "<!doctype html>gallery").unwrap();
    d
}

/// Answers GET /api/candidates and POST /api/review like tools/hd_coord.py; records every request line and body.
fn fake_coordinator(root: PathBuf) -> (String, Arc<Mutex<Vec<(String, Value)>>>) {
    let l = std::net::TcpListener::bind("127.0.0.1:0").unwrap();
    let addr = l.local_addr().unwrap().to_string();
    let log = Arc::new(Mutex::new(vec![]));
    let seen = log.clone();
    std::thread::spawn(move || {
        let mut approved = false;
        for s in l.incoming() {
            let mut s = s.unwrap();
            let mut r = BufReader::new(s.try_clone().unwrap());
            let mut line = String::new();
            r.read_line(&mut line).unwrap();
            let mut len = 0;
            loop {
                let mut h = String::new();
                r.read_line(&mut h).unwrap();
                if h.trim().is_empty() {
                    break;
                }
                if let Some(v) = h.to_ascii_lowercase().strip_prefix("content-length:") {
                    len = v.trim().parse().unwrap();
                }
            }
            let mut body = vec![0; len];
            r.read_exact(&mut body).unwrap();
            let body: Value = serde_json::from_slice(&body).unwrap_or(Value::Null);
            let target = line.split_whitespace().nth(1).unwrap().to_string();
            seen.lock().unwrap().push((target.clone(), body.clone()));
            let cand = |id: u64, key: &str, state: &str| json!({"id": id, "key": key, "class": "menu", "recipe": "seedvr2-lab-bleed",
                "method": "seedvr2", "worker": "mini", "state": state, "reason": null, "note": null, "hard": [],
                "flags": ["halo: 14.0"], "seconds": 12.0, "size": [64, 32], "dir": format!("{key}/{id}")});
            let (code, reply) = if target.starts_with("/api/candidates") {
                // P137: 7 is in the calibration sample, 5 an automatic approval picked for audit
                let mut c5 = cand(5, "ss/433/chars/0001_8x8", "rejected"); // (audit field set only to test that filter)
                c5["audit"] = json!("pending");
                let mut c7 = cand(7, "tex/afs02_010_m20_0", "in_review");
                let c8 = cand(8, "tex/afs02_010_m20_0", "rejected"); // rejected; the key's newer candidate waits for review
                c7["calib"] = json!(true);
                (200, json!({"reasons": ["halo", "other"], "recipes": ["lanczos-alpha", "seedvr2-lab-bleed"], "candidates": [c5, c7, c8]}))
            } else if target == "/api/review" && body["decision"] == "approve" && !approved {
                approved = true;
                png(&root.join("assets/hd/pack/tex/afs02_010_m20_0.png"), 64, 32, 6, 8); // the coordinator writes the pack
                (200, json!({"ok": true, "candidate": 7, "state": "approved", "pack": ["tex/afs02_010_m20_0"], "next": null}))
            } else if target == "/api/automation" {
                (200, json!({"waiting": {"in_review": 3, "calibration": 1, "audit": 0}, "policies": [], "activity": {"state": "idle"}}))
            } else if matches!(target.as_str(), "/api/calibrate" | "/api/autoapprove" | "/api/policy" | "/api/unapprove" | "/api/reopen" | "/api/retry") {
                (200, json!({"ok": true, "echo": body}))
            } else if target == "/api/regenerate" {
                let key = body["keys"][0].as_str().or(body["prefix"].as_str()).unwrap_or("?").to_string();
                (200, json!({"ok": true, "queued": [{"key": key, "recipe": "lanczos-alpha", "job": null}], "skipped": [],
                             "selected": 1, "dry_run": body["dry_run"] == true}))
            } else if target == "/api/review" && body["reason"] == "halo" {
                (200, json!({"ok": true, "candidate": 7, "state": "rejected", "pack": [], "next": "lanczos-alpha", "item": "queued"}))
            } else {
                (409, json!({"error": "candidate 7 is not in review"}))
            };
            let b = reply.to_string();
            let _ = write!(s, "HTTP/1.0 {code} X\r\nContent-Type: application/json\r\nContent-Length: {}\r\n\r\n{b}", b.len());
        }
    });
    (addr, log)
}

fn get(m: &Mode, t: &str) -> Value {
    serde_json::from_slice(&handle(m, "GET", t).body).unwrap()
}

fn post(m: &Mode, body: Value) -> (u16, Value) {
    let r = handle_with_body(m, "POST", "/api/gallery/review", Some("application/json"), body.to_string().as_bytes());
    (r.status, serde_json::from_slice(&r.body).unwrap_or(Value::Null))
}

fn regen(m: &Mode, body: Value) -> (u16, Value) {
    let r = handle_with_body(m, "POST", "/api/gallery/regenerate", Some("application/json"), body.to_string().as_bytes());
    (r.status, serde_json::from_slice(&r.body).unwrap_or(Value::Null))
}

/// P138: the outlier queue: worst miss first, unmeasured last; only undecided candidates in HD scope; pages in order.
fn outlier_queue(d: &Path) {
    let l = std::net::TcpListener::bind("127.0.0.1:0").unwrap();
    let addr = l.local_addr().unwrap();
    let old = Arc::new(Mutex::new(false));
    let stale = old.clone();
    let c = |id: u64, n: u64, state: &str, out: Value| json!({"id": id, "key": format!("tex/afs02_020_m20_{n}"), "class": "menu", "state": state,
        "audit": null, "outlier": out, "dir": format!("tex/afs02_020_m20_{n}/{id}")});
    let miss = |m: Value| json!({"policy": "menu-seedvr2", "miss": m, "why": ["colour_drift 12 > 8"]});
    let mut sprite = c(16, 5, "in_review", miss(json!(9.0)));
    sprite["class"] = json!("char_sprite");
    let cands = vec![c(10, 0, "in_review", miss(Value::Null)), c(11, 1, "in_review", miss(json!(0.25))), c(12, 2, "in_review", miss(json!(0.1))),
        c(13, 2, "in_review", miss(json!(3.5))), c(14, 3, "in_review", Value::Null), c(15, 4, "rejected", miss(json!(8.0))), sprite];
    std::thread::spawn(move || {
        for s in l.incoming() {
            let mut s = s.unwrap();
            let mut r = BufReader::new(s.try_clone().unwrap());
            let mut h = String::new();
            while r.read_line(&mut h).unwrap() > 2 {
                h.clear();
            }
            let mut cs = cands.clone();
            if *stale.lock().unwrap() {
                cs.iter_mut().for_each(|c| drop(c.as_object_mut().unwrap().remove("outlier")));
            }
            let b = json!({"reasons": [], "recipes": [], "candidates": cs}).to_string();
            let _ = write!(s, "HTTP/1.0 200 X\r\nContent-Length: {}\r\n\r\n{b}", b.len());
        }
    });
    let q = |offset, limit| gallery::items_review(d, Ok(addr), "", "", "outliers", "", offset, limit);
    let keys = |v: &Value| v["items"].as_array().unwrap().iter().map(|i| i["key"].as_str().unwrap()[18..19].to_string()).collect::<String>();
    let all = q(0, 300);
    assert_eq!((all["count"].as_u64(), keys(&all).as_str(), all["coord"]["outliers_supported"].clone()), (Some(3), "210", json!(true)));
    assert_eq!(all["items"][0]["candidates"][1]["outlier"]["why"][0], "colour_drift 12 > 8", "the failing metric reaches the page");
    assert_eq!((keys(&q(0, 2)), keys(&q(2, 2))), ("21".into(), "0".into()));
    *old.lock().unwrap() = true;
    let v = q(0, 300);
    assert_eq!((v["count"].as_u64(), v["coord"]["outliers_supported"].clone()), (Some(0), json!(false)), "older coordinator is reported");
}

#[test]
fn candidate_index_files_and_review_call() {
    assert!(gallery::parse_coord("192.0.2.10:8765").unwrap_err().contains("not loopback"));
    assert!(gallery::parse_coord("off").is_err());
    assert_eq!(gallery::parse_coord("http://localhost:8765/").unwrap().to_string(), "127.0.0.1:8765");

    let d = checkout();
    let (addr, log) = fake_coordinator(d.clone());
    std::env::set_var("CVS2_HD_COORD", &addr);
    let m = Mode::Cvs2(d.clone());
    let g = get(&m, "/api/gallery/groups?refresh=1");
    assert_eq!((g["total"].as_u64(), g["done"].as_u64()), (Some(3), Some(0)));

    // index: candidates attached per key, review filter, the group goes to the coordinator as a prefix
    let it = get(&m, "/api/gallery/items?group=tex%2Fafs02_010&state=review");
    assert_eq!((it["count"].as_u64(), it["coord"]["ok"].clone(), it["coord"]["in_review"].as_u64()), (Some(1), json!(true), Some(1)));
    assert_eq!(it["coord"]["reasons"], json!(["halo", "other"]));
    assert_eq!(it["coord"]["recipes"], json!(["lanczos-alpha", "seedvr2-lab-bleed"]));
    let c = &it["items"][0]["candidates"][0];
    assert_eq!((c["id"].as_u64(), c["post"].as_str(), c["worker"].as_str()), (Some(7), Some("tex/afs02_010_m20_0/7/post.png"), Some("mini")));
    assert_eq!(log.lock().unwrap().last().unwrap().0, "/api/candidates?prefix=tex%2Fafs02_010");
    let all = get(&m, "/api/gallery/items?state=candidates");
    assert_eq!(all["count"].as_u64(), Some(2));
    let cal = get(&m, "/api/gallery/items?state=calibration");
    assert_eq!((cal["count"].as_u64(), cal["items"][0]["key"].as_str()), (Some(1), Some("tex/afs02_010_m20_0.png")));
    let rej = get(&m, "/api/gallery/items?state=rejected");
    assert_eq!(rej["items"].as_array().unwrap().iter().map(|i| i["key"].as_str().unwrap()).collect::<Vec<_>>(),
               ["tex/afs02_010_m20_0.png", "ss/433/chars/0001_8x8.png"], "rejected, none approved (one waits for review)");
    let aud = get(&m, "/api/gallery/items?state=audit");
    assert_eq!((aud["count"].as_u64(), aud["items"][0]["key"].as_str()), (Some(1), Some("ss/433/chars/0001_8x8.png")));
    let one = get(&m, "/api/gallery/items?key=tex%2Fafs02_010_m20_1.png");
    assert_eq!((one["count"].as_u64(), one["items"][0]["candidates"].clone()), (Some(1), json!([])));
    assert_eq!(log.lock().unwrap().last().unwrap().0, "/api/candidates?key=tex%2Fafs02_010_m20_1");

    // candidate files are served read-only from assets/hd/candidates, and stay inside it
    let f = handle(&m, "GET", "/gallery/cand/tex/afs02_010_m20_0/7/post.png");
    assert_eq!((f.status, f.content_type), (200, "image/png"));
    assert_eq!(handle(&m, "GET", "/gallery/cand/../../docs/hd-gallery.html").status, 404);

    // review: validated here, forwarded to the coordinator; nothing written by the gallery
    let n = log.lock().unwrap().len();
    assert_eq!(post(&m, json!({"candidate": 7, "decision": "reject"})).0, 400);
    assert_eq!(post(&m, json!({"candidate": 7, "decision": "maybe"})).0, 400);
    assert_eq!(post(&m, json!({"candidate": 7, "decision": "approve", "seconds": -3})).0, 400);
    assert_eq!(post(&m, json!({"candidate": "7", "decision": "approve"})).0, 400);
    assert_eq!(log.lock().unwrap().len(), n, "invalid reviews never reach the coordinator");
    let (st, r) = post(&m, json!({"candidate": 7, "decision": "reject", "reason": "halo", "note": " rim ", "seconds": 31.5, "extra": 1}));
    assert_eq!((st, r["next"].as_str()), (200, Some("lanczos-alpha")));
    assert_eq!(log.lock().unwrap().last().unwrap().clone(),
        ("/api/review".to_string(), json!({"candidate": 7, "decision": "reject", "reason": "halo", "note": "rim", "seconds": 31.5})));
    let (st, r) = post(&m, json!({"candidate": 7, "decision": "approve", "seconds": 9}));
    assert_eq!((st, r["pack"].clone()), (200, json!(["tex/afs02_010_m20_0"])));
    // the approved pack file shows in the cached index without a rescan
    let g = get(&m, "/api/gallery/groups");
    assert_eq!(g["done"].as_u64(), Some(1));
    let it = get(&m, "/api/gallery/items?key=tex%2Fafs02_010_m20_0.png");
    assert_eq!((it["items"][0]["done"].clone(), it["items"][0]["hd"].clone()), (json!(true), json!([64, 32])));
    let (st, r) = post(&m, json!({"candidate": 7, "decision": "approve"}));
    assert_eq!((st, r["error"].as_str()), (409, Some("candidate 7 is not in review")));
    assert!(!d.join("assets/hd/pipeline").exists(), "the gallery never creates coordinator state");

    // regenerate (P139): validated here, forwarded as keys or prefix; the pack file is the coordinator's business
    let n = log.lock().unwrap().len();
    for b in [json!({"key": "tex/afs02_010_m20_0.png"}), json!({"key": "a", "group": "b", "reason": "halo"}),
              json!({"reason": "halo"}), json!({"group": "tex/", "reason": 3}), json!({"key": "a", "reason": "halo", "dry_run": "yes"}),
              json!({"key": "a", "reason": "halo", "note": "x".repeat(2001)})] {
        assert_eq!(regen(&m, b.clone()).0, 400, "{b}");
    }
    assert_eq!(log.lock().unwrap().len(), n, "invalid regenerations never reach the coordinator");
    let (st, r) = regen(&m, json!({"key": "tex/afs02_010_m20_0.png", "reason": "halo", "note": " rim in build ", "recipe": "lanczos-alpha"}));
    assert_eq!((st, r["queued"][0]["key"].as_str()), (200, Some("tex/afs02_010_m20_0")));
    assert_eq!(log.lock().unwrap().last().unwrap().clone(), ("/api/regenerate".to_string(),
        json!({"keys": ["tex/afs02_010_m20_0"], "reason": "halo", "note": "rim in build", "recipe": "lanczos-alpha"})));
    let (st, r) = regen(&m, json!({"group": "tex/afs02_010", "reason": "colour_drift", "dry_run": true}));
    assert_eq!((st, r["dry_run"].clone()), (200, json!(true)));
    assert_eq!(log.lock().unwrap().last().unwrap().1, json!({"prefix": "tex/afs02_010", "reason": "colour_drift", "dry_run": true}));
    assert!(!d.join("assets/hd/pipeline").exists(), "the gallery never creates coordinator state");

    // P137 panel: status passes through, actions forward only their own checked fields
    let a = get(&m, "/api/gallery/automation");
    assert_eq!((a["waiting"]["calibration"].as_u64(), a["activity"]["state"].as_str()), (Some(1), Some("idle")));
    let act = |path: &str, body: Value| {
        let r = handle_with_body(&m, "POST", path, Some("application/json"), body.to_string().as_bytes());
        (r.status, serde_json::from_slice::<Value>(&r.body).unwrap_or(Value::Null))
    };
    let n = log.lock().unwrap().len();
    for (path, body) in [("/api/gallery/calibrate", json!({"per": 0})), ("/api/gallery/calibrate", json!({"per": 40, "x": 1})),
                         ("/api/gallery/policy", json!({"id": "menu-seedvr2", "action": "delete"})),
                         ("/api/gallery/policy", json!({"action": "accept"})), ("/api/gallery/autoapprove", json!({"dry_run": "yes"})),
                         ("/api/gallery/autoapprove", json!([1]))] {
        assert_eq!(act(path, body.clone()).0, 400, "{path} {body}");
    }
    assert_eq!(log.lock().unwrap().len(), n, "invalid actions never reach the coordinator");
    assert_eq!(act("/api/gallery/calibrate", json!({"per": 40, "cls": "menu"})).1["echo"], json!({"per": 40, "cls": "menu"}));
    assert_eq!(log.lock().unwrap().last().unwrap().0, "/api/calibrate");
    assert_eq!(act("/api/gallery/policy", json!({"id": "menu-seedvr2", "action": "accept", "force": false})).1["echo"]["action"], json!("accept"));
    assert_eq!(act("/api/gallery/autoapprove", json!({"dry_run": true})).1["echo"], json!({"dry_run": true}));
    assert_eq!(log.lock().unwrap().last().unwrap().0, "/api/autoapprove");
    let n = log.lock().unwrap().len();
    for body in [json!({"candidate": 7}), json!({"candidate": "7", "reason": "halo"}), json!({"candidate": 7, "reason": "halo", "x": 1}),
                 json!({"candidate": 7, "reason": "halo", "requeue": "no"})] {
        assert_eq!(act("/api/gallery/unapprove", body.clone()).0, 400, "{body}");
    }
    assert_eq!(log.lock().unwrap().len(), n, "invalid unapprovals never reach the coordinator");
    let r = act("/api/gallery/unapprove", json!({"candidate": 7, "reason": "halo", "note": " rim ", "requeue": true}));
    assert_eq!(r.1["echo"], json!({"candidate": 7, "reason": "halo", "note": "rim", "requeue": true}));
    let n = log.lock().unwrap().len();
    for (path, body) in [("/api/gallery/reopen", json!({"candidate": "7"})), ("/api/gallery/reopen", json!({"candidate": 7, "key": "a"})),
                         ("/api/gallery/retry", json!({"recipe": "lanczos-alpha"})), ("/api/gallery/retry", json!({"key": "a", "recipe": 3}))] {
        assert_eq!(act(path, body.clone()).0, 400, "{path} {body}");
    }
    assert_eq!(log.lock().unwrap().len(), n, "invalid reopen/retry never reach the coordinator");
    assert_eq!(act("/api/gallery/reopen", json!({"candidate": 7})).1["echo"], json!({"candidate": 7}));
    assert_eq!(act("/api/gallery/retry", json!({"key": "tex/afs02_010_m20_0.png", "recipe": "", "note": " again "})).1["echo"],
               json!({"key": "tex/afs02_010_m20_0", "note": "again"}));
    assert_eq!(log.lock().unwrap().last().unwrap().0, "/api/retry");
    let (st, r) = gallery::coord_reply(401, Value::Null);                   // a coordinator from before the route
    assert_eq!((st, r["restart"].clone()), (502, json!(true)));
    assert!(r["error"].as_str().unwrap().contains("restart it"));
    assert_eq!(gallery::coord_reply(409, json!({"error": "x"})), (409, json!({"error": "x"})));

    for n in 0..6 {
        png(&d.join(format!("assets/tex/afs02_020_m20_{n}.png")), 8, 8, 6, 8);
    }
    get(&m, "/api/gallery/groups?refresh=1");
    outlier_queue(&d);
    assert!(!d.join("assets/hd/pipeline").exists(), "the gallery never creates coordinator state");
    for n in 0..6 {
        std::fs::remove_file(d.join(format!("assets/tex/afs02_020_m20_{n}.png"))).unwrap();
    }
    get(&m, "/api/gallery/groups?refresh=1");

    // coordinator down: the index still answers, review reports it
    std::env::set_var("CVS2_HD_COORD", "127.0.0.1:1");
    let it = get(&m, "/api/gallery/items");
    assert_eq!((it["count"].as_u64(), it["coord"]["ok"].clone()), (Some(3), json!(false)));
    assert_eq!(post(&m, json!({"candidate": 7, "decision": "approve"})).0, 502);
    std::env::set_var("CVS2_HD_COORD", "off");
    assert_eq!(post(&m, json!({"candidate": 7, "decision": "approve"})).0, 503);
    assert_eq!(regen(&m, json!({"key": "a", "reason": "halo"})).0, 503);
    assert_eq!(handle(&m, "GET", "/api/gallery/automation").status, 503);
}
