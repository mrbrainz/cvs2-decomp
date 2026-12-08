//! R164: `/api/runtime` against a mock DebugServer whose replies follow tools/pcsx2-debugserver/pcsx2-v2.8.2-debugserver.patch.
//! The mock keeps that server's traps: "paused" is reported before the CPU stops, temporary breakpoints stay until they are
//! removed, and a condition that does not parse is dropped while the breakpoint stays. No test talks to a real PCSX2.
use cvs2_dashboard_core::control;
use cvs2_dashboard_core::server::{handle_with_body, Mode};
use serde_json::{json, Value};
use std::collections::{BTreeMap, HashMap};
use std::io::{BufRead, BufReader, Read, Write};
use std::net::TcpListener;
use std::path::{Path, PathBuf};
use std::sync::{Arc, Mutex, MutexGuard};
use std::time::Duration;

const FRAME: u32 = 0x1359D4;
const P1: u32 = 0x481780;
const P2: u32 = 0x481D50;
const LOOP: u32 = 0x101000;

struct Cpu {
    alive: bool,
    paused: bool,
    /// Instructions still run after a pause request.
    lag: u32,
    drift: u32,
    never_rests: bool,
    /// Another client resumes the game during the next memory read.
    resume_on_read: bool,
    pc: u32,
    cycles: u32,
    skip: Option<u32>,
    gpr: [u64; 32],
    mem: HashMap<u32, u8>,
    /// addr -> (temporary, enabled, condition)
    bps: BTreeMap<u32, (bool, bool, Option<String>)>,
    watch: Vec<(u32, u32, String)>,
    log: Vec<String>,
    unsafe_reads: u32,
}

impl Cpu {
    fn poke(&mut self, a: u32, bytes: &[u8]) {
        for (i, b) in bytes.iter().enumerate() {
            self.mem.insert(a + i as u32, *b);
        }
    }
    fn word(&self, a: u32) -> u32 {
        (0..4).rev().fold(0, |v, i| v << 8 | *self.mem.get(&(a + i)).unwrap_or(&0) as u32)
    }
    fn moving(&self) -> bool {
        !self.paused || self.drift > 0 || self.never_rests
    }
    /// One instruction (a branch with its delay slot), enough MIPS for the test program.
    fn tick(&mut self) {
        if !self.alive || !self.moving() {
            return;
        }
        if self.paused {
            self.drift = self.drift.saturating_sub(1);
        } else if self.bps.get(&self.pc).map_or(false, |b| b.1) && self.skip != Some(self.pc) {
            self.paused = true; // a breakpoint stops the CPU thread itself: no drift
            return;
        }
        self.skip = None;
        let (pc, op) = (self.pc, self.word(self.pc));
        let target = pc.wrapping_add(4).wrapping_add(((op as i16 as i32) << 2) as u32);
        let (rs, rt) = (self.gpr[(op >> 21 & 31) as usize], self.gpr[(op >> 16 & 31) as usize]);
        self.pc = match op >> 26 {
            0 if op & 63 == 8 => rs as u32,
            3 => (op & 0x3FF_FFFF) << 2,
            4 => if rs == rt { target } else { pc + 8 },
            5 => if rs != rt { target } else { pc + 8 },
            _ => pc + 4,
        };
        if op >> 26 == 3 {
            self.gpr[31] = pc as u64 + 8;
        }
        self.cycles = self.cycles.wrapping_add(3);
    }
    fn answer(&mut self, q: &Value) -> Value {
        let cmd = q["cmd"].as_str().unwrap().to_string();
        let num = |k: &str, d: u32| q[k].as_u64().map_or(d, |v| v as u32);
        let a = num("address", 0);
        self.log.push(cmd.clone());
        if !self.alive && ["set_breakpoint", "remove_breakpoint", "set_memcheck", "remove_memcheck", "clear_breakpoints", "pause", "resume", "step", "step_over"].contains(&cmd.as_str()) {
            return json!({"ok": false, "error": "no VM running"});
        }
        if ["read_registers", "read_memory", "get_backtrace", "disassemble", "evaluate", "read_string"].contains(&cmd.as_str()) && self.moving() {
            self.unsafe_reads += 1;
        }
        let h = |v: u32| format!("0x{v:08x}");
        match cmd.as_str() {
            "status" => json!({"ok": true, "data": {"alive": self.alive, "paused": self.paused, "pc": h(self.pc), "cycles": self.cycles}}),
            "read_registers" => {
                let names = "zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra";
                let regs: Vec<_> = names.split(' ').zip(self.gpr).map(|(n, v)| json!({"name": n, "value": format!("{:08x}{:08x}{v:016x}", 0xAAAAAAAAu32, 0xBBBBBBBBu32), "display": ""})).collect();
                json!({"ok": true, "data": {"GPR": {"size": 128, "count": 32, "regs": regs}, "pc": h(self.pc), "hi": "0", "lo": "0"}})
            }
            "read_memory" => {
                let len = num("length", 256).min(65536);
                let hex: String = (a..a + len).map(|i| format!("{:02x}", self.mem.get(&i).unwrap_or(&0))).collect();
                if std::mem::take(&mut self.resume_on_read) {
                    self.paused = false;
                }
                json!({"ok": true, "address": h(a), "length": len, "hex": hex})
            }
            "get_backtrace" => json!({"ok": true, "frame_count": 1, "frames": [{"entry": h(self.pc), "pc": h(self.pc), "sp": h(0x1fff000), "stack_size": 16, "disasm": "nop"}]}),
            "set_breakpoint" => {
                let cond = q["condition"].as_str().filter(|c| !c.contains("bogus")).map(String::from);
                let b = self.bps.entry(a).or_insert((q["temporary"] == true, true, None));
                b.1 = true;
                b.2 = cond.or(b.2.take());
                json!({"ok": true, "address": h(a)})
            }
            "remove_breakpoint" => {
                self.bps.remove(&a);
                json!({"ok": true})
            }
            "list_breakpoints" => json!({"ok": true, "breakpoints": self.bps.iter().map(|(a, b)| {
                let mut v = json!({"address": h(*a), "enabled": b.1, "temporary": b.0, "stepping": false, "has_condition": b.2.is_some()});
                if let Some(c) = &b.2 { v["condition"] = json!(c) }
                v
            }).collect::<Vec<_>>()}),
            "set_memcheck" => {
                self.watch.push((a, num("end", a + 4), q["type"].as_str().unwrap().into()));
                json!({"ok": true, "start": h(a), "end": h(num("end", a + 4))})
            }
            "remove_memcheck" => {
                let end = num("end", a + 4);
                self.watch.retain(|w| (w.0, w.1) != (a, end));
                json!({"ok": true})
            }
            "list_memchecks" => json!({"ok": true, "memchecks": self.watch.iter().map(|w| json!({"start": h(w.0), "end": h(w.1), "hits": 0, "last_pc": h(0), "last_addr": h(0)})).collect::<Vec<_>>()}),
            "pause" => {
                if !self.paused {
                    self.paused = true;
                    self.drift = self.lag;
                }
                json!({"ok": true, "pc": h(self.pc)})
            }
            "resume" => {
                self.skip = Some(self.pc);
                self.paused = false;
                json!({"ok": true})
            }
            _ => json!({"ok": false, "error": format!("Unknown command: {cmd}")}),
        }
    }
}

type Shared = Arc<Mutex<Cpu>>;

fn mock() -> (u16, Shared) {
    let mut c = Cpu { alive: true, paused: false, lag: 15, drift: 0, never_rests: false, resume_on_read: false, pc: LOOP, cycles: 0, skip: None, gpr: [0; 32], mem: HashMap::new(), bps: BTreeMap::new(), watch: vec![], log: vec![], unsafe_reads: 0 };
    // LOOP: nop; jal hitter; nop; jal FRAME; nop; beq zero,zero,LOOP; nop   hitter/FRAME: jr ra; nop
    let jal = |t: u32| 3 << 26 | t >> 2;
    for (i, w) in [0, jal(0x102000), 0, jal(FRAME), 0, 0x1000_FFFAu32, 0].iter().enumerate() {
        c.poke(LOOP + 4 * i as u32, &w.to_le_bytes());
    }
    for f in [0x102000, FRAME] {
        c.poke(f, &0x03E0_0008u32.to_le_bytes());
    }
    c.gpr[4] = P2 as u64;
    c.gpr[5] = 0x600000;
    c.gpr[6] = 0xFFFF_FFFF_FFFF_FFFB;
    c.poke(P1 + 0x144, &14400i16.to_le_bytes());
    c.poke(P2 + 0x144, &(-7i16).to_le_bytes());
    c.poke(0x600000 + 0x144, &99i16.to_le_bytes());
    c.poke(P1 + 0x30, &1.5f32.to_le_bytes());
    let cpu = Arc::new(Mutex::new(c));
    let l = TcpListener::bind("127.0.0.1:0").unwrap();
    let port = l.local_addr().unwrap().port();
    let run = cpu.clone();
    std::thread::spawn(move || loop {
        std::thread::sleep(Duration::from_millis(1));
        run.lock().unwrap().tick();
    });
    let serve = cpu.clone();
    std::thread::spawn(move || {
        for s in l.incoming().flatten() {
            let cpu = serve.clone();
            std::thread::spawn(move || {
                let mut w = s.try_clone().unwrap();
                for line in BufReader::new(s).lines().map_while(Result::ok) {
                    let r = cpu.lock().unwrap().answer(&serde_json::from_str(&line).unwrap());
                    if w.write_all(format!("{r}\n").as_bytes()).is_err() { break }
                }
            });
        }
    });
    (port, cpu)
}

/// The port comes from the environment, so the tests take turns.
static TURN: Mutex<()> = Mutex::new(());

struct Bench {
    root: PathBuf,
    token: String,
    cpu: Shared,
    _turn: MutexGuard<'static, ()>,
}

fn bench(name: &str) -> Bench {
    let turn = TURN.lock().unwrap_or_else(|e| e.into_inner());
    let (port, cpu) = mock();
    std::env::set_var("CVS2_DEBUGSERVER_PORT", port.to_string());
    std::env::set_var("CVS2_PINE_SOCKET", "/nonexistent/pine.sock");
    let root = std::env::temp_dir().join(format!("cvs2-r164-{}-{name}", std::process::id()));
    let _ = std::fs::remove_dir_all(&root);
    for d in ["config", "include/fields", "src", "disc"] {
        std::fs::create_dir_all(root.join(d)).unwrap();
    }
    std::fs::write(root.join("config/symbol_addrs.txt"), "main_loop = 0x00101000; // type:func size:0x1C\nhitter = 0x00102000; // type:func size:0x8\nflFlip = 0x001358F0; // type:func size:0x30C\nplayer_work = 0x00481780; // size:0xBA0\n").unwrap();
    std::fs::write(root.join("include/fields/PLW.txt"), "# list\n0x010 void (*)(PLW *) move  # routine\n0x030 f32 pos3d_x # x\n0x144 s16 vital   # life\n0x144+ u8 raw[0x2] # bytes\n0x21C HITPOS hit_pos[3]\n").unwrap();
    std::fs::write(root.join("src/dm.c"), "void hitter(PLW *def, f32 rate,\n            struct PLW *shot, s32 n);\nvoid caller(void) { hitter(0, 0, 0, 0); }\nvoid hitter(PLW *def, f32 rate,\n            struct PLW *shot, s32 n) {\n}\n").unwrap();
    control::configure(&root, true, None);
    let r = handle_with_body(&Mode::Cvs2(root.clone()), "GET", "/api/pipeline/status", None, &[]);
    let token = serde_json::from_slice::<Value>(&r.body).unwrap()["token"].as_str().unwrap().to_string();
    Bench { root, token, cpu, _turn: turn }
}

fn post(root: &Path, body: &Value) -> (u16, Value) {
    let r = handle_with_body(&Mode::Cvs2(root.to_path_buf()), "POST", "/api/runtime", Some("application/json"), body.to_string().as_bytes());
    (r.status, serde_json::from_slice(&r.body).unwrap_or(Value::Null))
}

impl Bench {
    fn go(&self, action: &str, mut more: Value) -> (u16, Value) {
        more["token"] = json!(self.token);
        more["action"] = json!(action);
        post(&self.root, &more)
    }
    fn ok(&self, action: &str, more: Value) -> Value {
        let (code, v) = self.go(action, more);
        assert_eq!(code, 200, "{action}: {v}");
        v
    }
    /// A minimal boot ELF whose code is what the mock holds in memory.
    fn write_elf(&self) {
        let cpu = self.cpu.lock().unwrap();
        let mut b = vec![0u8; 0x100];
        b[..4].copy_from_slice(b"\x7fELF");
        b[0x1C..0x20].copy_from_slice(&0x34u32.to_le_bytes());
        b[0x2A..0x2C].copy_from_slice(&32u16.to_le_bytes());
        b[0x2C..0x2E].copy_from_slice(&1u16.to_le_bytes());
        for (i, w) in [1u32, 0x100, 0x100000, 0x100000, 0x27C780, 0x27C780, 7, 16].iter().enumerate() {
            b[0x34 + 4 * i..0x38 + 4 * i].copy_from_slice(&w.to_le_bytes());
        }
        b.extend((0x100000..0x37C780).map(|a| *cpu.mem.get(&a).unwrap_or(&0)));
        std::fs::write(self.root.join("disc/SLUS_202.46"), b).unwrap();
    }
}

impl Drop for Bench {
    fn drop(&mut self) {
        let _ = std::fs::remove_dir_all(&self.root);
        if !std::thread::panicking() {
            let cpu = self.cpu.lock().unwrap();
            assert_eq!(cpu.unsafe_reads, 0, "memory or registers were read while the CPU moved");
            let allowed = ["status", "read_registers", "read_memory", "get_backtrace", "set_breakpoint", "remove_breakpoint", "list_breakpoints", "set_memcheck", "remove_memcheck", "list_memchecks", "pause", "resume"];
            assert!(cpu.log.iter().all(|c| allowed.contains(&c.as_str())), "{:?}", cpu.log);
        }
    }
}

#[test]
fn token_and_arguments_are_checked_before_the_emulator_hears_anything() {
    let b = bench("args");
    for t in [json!(null), json!("x"), json!(7)] {
        assert_eq!(post(&b.root, &json!({"token": t, "action": "pause"})).0, 403);
    }
    let bad = [
        ("", json!({})), ("write_memory", json!({})), ("clear_breakpoints", json!({})), ("raw", json!({})),
        ("break", json!({})), ("break", json!({"target": "dm/nothing"})), ("break", json!({"target": 5})), ("break", json!({"target": "dm/player_work"})),
        ("break", json!({"address": "0x102002"})), ("break", json!({"address": "0x37C780"})), ("break", json!({"address": "0xFFFFFFFFF"})), ("break", json!({"address": 1056768})),
        ("break", json!({"address": "0x+10000"})), ("break", json!({"target": "dm/hitter", "condition": "a0 == 1\"}"})), ("break", json!({"target": "dm/hitter", "condition": "1".repeat(121)})),
        ("unbreak", json!({"address": "x"})), ("watch", json!({"address": "0x481780", "length": 0, "type": "write"})), ("watch", json!({"address": "0x481780", "length": 257, "type": "write"})),
        ("watch", json!({"address": "0x481780", "length": 2, "type": "log"})), ("watch", json!({"address": "0x2000000", "length": 2, "type": "write"})),
        ("save", json!({"slot": 0, "confirm": true})), ("save", json!({"slot": 11, "confirm": true})), ("save", json!({"slot": 1})), ("load", json!({"slot": 1, "confirm": "yes"})),
    ];
    for (action, args) in bad {
        let (code, v) = b.go(action, args.clone());
        assert_eq!(code, 400, "{action} {args}: {v}");
    }
    assert!(b.cpu.lock().unwrap().log.is_empty());
    control::configure(&b.root, false, None);
    assert_eq!(b.go("status", json!({})).0, 403, "run control off");
    assert!(b.cpu.lock().unwrap().log.is_empty());
}

#[test]
fn transport_refuses_foreign_hosts_and_origins() {
    let b = bench("http");
    let (addr, _h) = cvs2_dashboard_core::http::serve(Arc::new(Mode::Cvs2(b.root.clone())), 0).unwrap();
    let own = format!("127.0.0.1:{}", addr.port());
    let send = |host: &str, origin: &str| {
        let body = json!({"token": b.token, "action": "status"}).to_string();
        let mut s = std::net::TcpStream::connect(addr).unwrap();
        write!(s, "POST /api/runtime HTTP/1.1\r\nHost: {host}\r\n{origin}Content-Type: application/json\r\nContent-Length: {}\r\n\r\n{body}", body.len()).unwrap();
        let mut r = String::new();
        s.read_to_string(&mut r).unwrap();
        r[9..12].to_string()
    };
    assert_eq!(send(&own, &format!("Origin: http://{own}\r\n")), "200");
    assert_eq!(send(&own, ""), "403");
    assert_eq!(send(&own, "Origin: http://evil.example\r\n"), "403");
    assert_eq!(send("evil.example", &format!("Origin: http://{own}\r\n")), "403");
}

#[test]
fn nothing_is_read_unless_the_cpu_is_at_rest() {
    let b = bench("guard");
    let s = b.ok("status", json!({}));
    assert_eq!((&s["connected"], &s["paused"], &s["stop"]), (&json!(true), &json!(false), &Value::Null));
    for action in ["snapshot", "check", "step", "frame"] {
        let (code, v) = b.go(action, json!({}));
        assert!(code == 409 && v["error"].as_str().unwrap().contains("Pause it first"), "{action} {v}");
    }
    // the CPU runs on after "paused" is reported; a read straight after the request waits for it
    b.cpu.lock().unwrap().answer(&json!({"cmd": "pause"}));
    b.ok("snapshot", json!({}));
    b.ok("resume", json!({}));
    assert_eq!(b.ok("pause", json!({}))["paused"], true);
    b.cpu.lock().unwrap().never_rests = true;
    let (code, v) = b.go("snapshot", json!({}));
    assert!(code == 409 && v["error"].as_str().unwrap().contains("still moving"), "{v}");
    b.cpu.lock().unwrap().never_rests = false;
    // another client resumes between two reads: the first answer was safe, nothing of it is handed out
    b.cpu.lock().unwrap().resume_on_read = true;
    let (code, v) = b.go("snapshot", json!({}));
    assert!(code == 409 && v.get("fields").is_none(), "{v}");
    b.cpu.lock().unwrap().alive = false;
    assert_eq!(b.ok("status", json!({}))["alive"], false);
    assert_eq!(b.go("snapshot", json!({})).1["error"], "No game is running in PCSX2.");
    assert_eq!(b.go("pause", json!({})).1["error"], "PCSX2: no VM running");
}

#[test]
fn break_on_entry_captures_arguments_and_plw_fields() {
    let b = bench("entry");
    b.ok("pause", json!({}));
    let r = b.ok("break", json!({"target": "dm/hitter", "resume": true}));
    assert_eq!((&r["address"], &r["points"]["breakpoints"][0]["function"]), (&json!("0x00102000"), &json!("hitter")));
    let mut s = Value::Null;
    for _ in 0..200 {
        s = b.ok("status", json!({}));
        if s["paused"] == true { break }
        std::thread::sleep(Duration::from_millis(10));
    }
    assert_eq!((&s["stop"]["pc"], &s["stop"]["function"]), (&json!("0x00102000"), &json!("hitter")));
    let v = b.ok("snapshot", json!({}));
    assert_eq!((&v["entry"], &v["gpr"][4], &v["gpr"][6][1]), (&json!(true), &json!(["a0", "0000000000481D50"]), &json!("FFFFFFFFFFFFFFFB")));
    // hitter(PLW *def, f32 rate, struct PLW *shot, s32 n): the float takes no integer register
    let a = &v["args"];
    assert_eq!((&a[0]["type"], &a[0]["player"], &a[0]["values"][2]), (&json!("PLW *def"), &json!(2), &json!("-7")));
    assert_eq!((&a[1]["type"], &a[1]["player"], &a[1]["values"][2]), (&json!("struct PLW *shot"), &Value::Null, &json!("99")));
    assert_eq!((&a[2]["type"], &a[2]["value"], &a[2]["values"]), (&json!("s32 n"), &json!("0xFFFFFFFB"), &Value::Null));
    assert_eq!(a[3]["used"], false);
    let f: Vec<_> = v["fields"].as_array().unwrap().iter().map(|f| (f["name"].as_str().unwrap(), f["p"][0].as_str().unwrap(), f["p"][1].as_str().unwrap())).collect();
    assert_eq!(f, [("move", "0x00000000", "0x00000000"), ("pos3d_x", "1.5", "0"), ("vital", "14400", "-7"), ("raw[0x2]", "64 56", "249 255"), ("hit_pos[3]", "struct", "struct")]);
    assert_eq!((&v["fields"][0]["typ"], &v["frames"][0]["function"]), (&json!("void (*)(PLW *)"), &json!("hitter")));
    assert_eq!(b.ok("unbreak", json!({"address": "0x102000"}))["points"]["breakpoints"], json!([]));
}

#[test]
fn steps_follow_branches_and_leave_no_breakpoints_behind() {
    let b = bench("step");
    b.ok("break", json!({"address": "0x101000"}));
    for _ in 0..100 {
        if b.ok("status", json!({}))["paused"] == true { break }
    }
    let pcs: Vec<_> = (0..8).map(|_| b.ok("step", json!({}))["stop"]["pc"].as_str().unwrap().to_string()).collect();
    assert_eq!(pcs, ["0x00101004", "0x00102000", "0x0010100C", "0x001359D4", "0x00101014", "0x00101000", "0x00101004", "0x00102000"]);
    assert_eq!(b.cpu.lock().unwrap().bps.keys().copied().collect::<Vec<_>>(), [LOOP], "the user's breakpoint stays, the step's are gone");
    b.ok("unbreak", json!({"address": "0x101000"}));
    for _ in 0..2 {
        let s = b.ok("frame", json!({}));
        assert_eq!((&s["stop"]["function"], &s["note"]), (&json!("flFlip+0xE4"), &Value::Null));
    }
    assert!(b.cpu.lock().unwrap().bps.is_empty());
    b.ok("break", json!({"target": "dm/hitter"}));
    assert!(b.ok("frame", json!({}))["note"].as_str().unwrap().contains("Another breakpoint"));
    // a conditional breakpoint in the way is never replaced or removed
    b.ok("unbreak", json!({"address": "0x102000"}));
    b.ok("break", json!({"address": "0x1359D4", "condition": "a0 == 0x481780"}));
    assert_eq!(b.go("frame", json!({})).0, 409);
    assert_eq!(b.cpu.lock().unwrap().bps[&FRAME].2.as_deref(), Some("a0 == 0x481780"));
    assert_eq!(b.go("break", json!({"target": "dm/hitter", "condition": "bogus"})).0, 400);
    assert!(!b.cpu.lock().unwrap().bps.contains_key(&0x102000), "a dropped condition must not leave a plain breakpoint");
    // a place that is never reached: paused again, nothing left
    b.ok("unbreak", json!({"address": "0x1359D4"}));
    b.cpu.lock().unwrap().poke(LOOP, &0x1000_FFFFu32.to_le_bytes()); // branch to itself
    b.cpu.lock().unwrap().pc = LOOP;
    let s = b.ok("frame", json!({}));
    assert!(s["paused"] == true && s["note"].as_str().unwrap().contains("Not reached within 3 s"), "{s}");
    assert!(b.cpu.lock().unwrap().bps.is_empty());
}

#[test]
fn watchpoints_and_patched_code() {
    let b = bench("watch");
    let w = b.ok("watch", json!({"address": "0x4818C4", "length": 2, "type": "write"}));
    assert_eq!((&w["points"]["watchpoints"][0]["start"], &w["points"]["watchpoints"][0]["end"]), (&json!("0x004818c4"), &json!("0x004818c6")));
    assert_eq!(b.cpu.lock().unwrap().watch[0].2, "write");
    assert_eq!(b.ok("unwatch", json!({"address": "0x4818C4", "length": 2}))["points"]["watchpoints"], json!([]));

    b.ok("pause", json!({}));
    let code = b.ok("snapshot", json!({}))["code"].clone();
    assert!(code["clean"] == false && code["warning"].as_str().unwrap().contains("not compared"), "{code}");
    b.write_elf();
    assert_eq!(b.ok("snapshot", json!({}))["code"], json!({"clean": true, "whole": false, "warning": null}));
    assert_eq!(b.ok("check", json!({})), json!({"clean": true, "whole": true, "warning": null}));
    b.cpu.lock().unwrap().poke(0x37C77C, &[1]); // the last instruction: only the full check sees it
    assert_eq!(b.ok("snapshot", json!({}))["code"]["clean"], true);
    let c = b.ok("check", json!({}));
    assert!(c["warning"].as_str().unwrap().contains("at 1 places, first 0x0037C77C"), "{c}");
    for (a, v) in [(0x134DB4u32, 0x24020002u32), (0x134DB8, 0xAC22EDD0), (0x134DC8, 0xAC20EDEC)] {
        b.cpu.lock().unwrap().poke(a, &v.to_le_bytes());
    }
    assert!(b.ok("snapshot", json!({}))["code"]["warning"].as_str().unwrap().contains("Full Frame Mode patch is on"));
}

#[test]
fn no_emulator_is_a_plain_status_and_a_clear_refusal() {
    let b = bench("off");
    let free = TcpListener::bind("127.0.0.1:0").unwrap().local_addr().unwrap().port();
    std::env::set_var("CVS2_DEBUGSERVER_PORT", free.to_string());
    assert_eq!(b.ok("status", json!({})), json!({"connected": false, "port": free}));
    let (code, v) = b.go("pause", json!({}));
    assert!(code == 503 && v["error"].as_str().unwrap().contains("not answering"), "{v}");
}

#[cfg(unix)]
#[test]
fn save_states_go_through_pine_for_this_game_only() {
    let b = bench("pine");
    let path = std::env::temp_dir().join(format!("r164-{}.sock", std::process::id()));
    let _ = std::fs::remove_file(&path);
    let l = std::os::unix::net::UnixListener::bind(&path).unwrap();
    assert_eq!(b.go("save", json!({"slot": 3, "confirm": true})).0, 503);
    std::env::set_var("CVS2_PINE_SOCKET", &path);
    let (serial, seen) = (Arc::new(Mutex::new("SLUS-20246")), Arc::new(Mutex::new(vec![])));
    let (id, log) = (serial.clone(), seen.clone());
    std::thread::spawn(move || {
        for mut s in l.incoming().flatten() {
            let mut n = [0u8; 4];
            s.read_exact(&mut n).unwrap();
            let mut req = vec![0u8; u32::from_le_bytes(n) as usize - 4];
            s.read_exact(&mut req).unwrap();
            let mut out = vec![0u8];
            if req == [0xC] {
                let id = format!("{}\0", id.lock().unwrap());
                out.extend((id.len() as u32).to_le_bytes());
                out.extend(id.as_bytes());
            }
            log.lock().unwrap().push(req);
            s.write_all(&(out.len() as u32 + 4).to_le_bytes()).unwrap();
            s.write_all(&out).unwrap();
        }
    });
    b.ok("save", json!({"slot": 3, "confirm": true}));
    b.ok("load", json!({"slot": 10, "confirm": true}));
    assert_eq!(*seen.lock().unwrap(), [vec![0xC], vec![9, 3], vec![0xC], vec![0xA, 10]]);
    *serial.lock().unwrap() = "SLUS-00000";
    assert_eq!(b.go("load", json!({"slot": 1, "confirm": true})).0, 409);
    assert_eq!(seen.lock().unwrap().len(), 5, "no load was sent to another game");
    let _ = std::fs::remove_file(&path);
}
