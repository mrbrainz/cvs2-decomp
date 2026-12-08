//! R164 PCSX2 runtime view (`POST /api/runtime`): a client for the patched PCSX2's DebugServer
//! (tools/pcsx2-debugserver/, 127.0.0.1:21512) and, for save states only, PINE.
//!
//! Registers and memory are read only inside `Dbg::reading`: the emulator must be paused, its CPU thread must have
//! come to rest, and it must not have moved by the end, or the values are thrown away (PCSX2/pcsx2#14589).
//! The emulator's memory and registers are never written, and other clients' breakpoints are never cleared in bulk.
use regex::Regex;
use serde_json::{json, Value};
use std::io::{BufRead, BufReader, Read, Write};
use std::net::{Ipv4Addr, TcpStream};
use std::path::Path;
use std::sync::Mutex;
use std::time::{Duration, Instant};

type Fail = (u16, String);
type Res<T> = Result<T, Fail>;

/// In `flFlip`: runs once per frame (docs/mechanics.md).
const FRAME: u32 = 0x1359D4;
/// Instructions of the boot ELF, up to its first data symbol (config/symbol_addrs.txt). RAM equals the ELF here in clean
/// save states; everything after it is data the game changes.
const CODE: std::ops::Range<u32> = 0x100000..0x37C780;
const RAM: std::ops::Range<u32> = 0x100000..0x2000000;
const PLAYERS: [u32; 2] = [0x481780, 0x481D50];
const PLW_SIZE: u32 = 0x5D0;
/// PCSX2's own "Full Frame Mode" patch for this game (address, word it writes).
const FULL_FRAME: [(u32, u32); 3] = [(0x134DB4, 0x24020002), (0x134DB8, 0xAC22EDD0), (0x134DC8, 0xAC20EDEC)];
const SERIAL: &str = "SLUS-20246";
const MOVED: &str = "The game moved while it was being read; the values were thrown away.";
const CHUNK: u32 = 0x8000;

fn no<T>(code: u16, msg: impl Into<String>) -> Res<T> {
    Err((code, msg.into()))
}

fn hex(v: &Value) -> u32 {
    v.as_str().and_then(|s| u32::from_str_radix(s.trim_start_matches("0x"), 16).ok()).unwrap_or(0)
}

fn port() -> u16 {
    std::env::var("CVS2_DEBUGSERVER_PORT").ok().and_then(|p| p.parse().ok()).unwrap_or(21512)
}

// ------------------------------------------------------------ DebugServer

struct Dbg(BufReader<TcpStream>);

#[derive(Clone, Copy, PartialEq)]
struct At {
    alive: bool,
    paused: bool,
    pc: u32,
    cycles: i64,
}

impl Dbg {
    fn connect() -> Res<Dbg> {
        let port = port();
        let s = TcpStream::connect_timeout(&(Ipv4Addr::LOCALHOST, port).into(), Duration::from_secs(1)).or_else(|_| no(503, format!("PCSX2 is not answering on 127.0.0.1:{port}. Start the patched PCSX2 (tools/pcsx2-debugserver/README.md).")))?;
        let _ = s.set_read_timeout(Some(Duration::from_secs(10)));
        let _ = s.set_write_timeout(Some(Duration::from_secs(2)));
        let _ = s.set_nodelay(true);
        Ok(Dbg(BufReader::new(s)))
    }

    fn call(&mut self, cmd: &str, mut args: Value) -> Res<Value> {
        args["cmd"] = json!(cmd);
        let mut line = vec![];
        let sent = self.0.get_mut().write_all(format!("{args}\n").as_bytes());
        let got = sent.and_then(|_| (&mut self.0).take(4_000_000).read_until(b'\n', &mut line));
        if got.is_err() || line.last() != Some(&b'\n') {
            // The server does not guard its send() against SIGPIPE: keep a late answer's socket open so it cannot kill PCSX2.
            if let Ok(mut s) = self.0.get_ref().try_clone() {
                std::thread::spawn(move || {
                    let _ = s.set_read_timeout(Some(Duration::from_secs(60)));
                    let _ = s.read(&mut [0u8; 4096]).map(|n| if n > 0 { std::thread::sleep(Duration::from_secs(1)) });
                });
            }
            return no(503, format!("PCSX2 stopped answering ({cmd})."));
        }
        let v: Value = serde_json::from_slice(String::from_utf8_lossy(&line).as_bytes()).or_else(|_| no(502, format!("PCSX2 sent an unreadable answer ({cmd}).")))?;
        if v["ok"] != true {
            return no(409, format!("PCSX2: {}", v["error"].as_str().unwrap_or("refused").chars().take(200).collect::<String>()));
        }
        Ok(v)
    }

    fn at(&mut self) -> Res<At> {
        let d = self.call("status", json!({}))?["data"].take();
        Ok(At { alive: d["alive"] == true, paused: d["alive"] == true && d["paused"] == true, pc: hex(&d["pc"]), cycles: d["cycles"].as_i64().unwrap_or(-1) })
    }

    /// PCSX2 reports "paused" as soon as a pause is asked for, while its CPU thread runs on to the next event check.
    /// At rest = pc and cycle count unchanged over 80 ms.
    fn settle(&mut self) -> Res<At> {
        let end = Instant::now() + Duration::from_secs(3);
        let (mut last, mut same) = (self.at()?, 0);
        loop {
            if !last.alive {
                return no(409, "No game is running in PCSX2.");
            }
            if !last.paused {
                return no(409, "The game is running. Pause it first: PCSX2 memory is only read while paused.");
            }
            if same == 4 {
                return Ok(last);
            }
            if Instant::now() > end {
                return no(409, "PCSX2 says paused but its CPU is still moving; nothing was read.");
            }
            std::thread::sleep(Duration::from_millis(20));
            let now = self.at()?;
            same = if now == last { same + 1 } else { 0 };
            last = now;
        }
    }

    /// The only way to registers and memory.
    fn reading<T>(&mut self, f: impl FnOnce(&mut Paused) -> Res<T>) -> Res<T> {
        let at = self.settle()?;
        let v = f(&mut Paused { d: self, at })?;
        if self.at()? != at {
            return no(409, MOVED);
        }
        Ok(v)
    }

    fn wait_paused(&mut self, limit: Duration) -> Res<bool> {
        let end = Instant::now() + limit;
        loop {
            if self.at()?.paused {
                return Ok(true);
            }
            if Instant::now() > end {
                return Ok(false);
            }
            std::thread::sleep(Duration::from_millis(10));
        }
    }

    /// Run until one of `stops`. PCSX2 drops temporary breakpoints only while its debugger window is open, so ours are
    /// removed here. An existing plain breakpoint is used as it is. Returns a note when none was reached.
    fn run_to(&mut self, stops: &[u32], limit: Duration) -> Res<Option<String>> {
        let have = self.call("list_breakpoints", json!({}))?;
        let mut ours = vec![];
        for &a in stops {
            let mut here = have["breakpoints"].as_array().into_iter().flatten().filter(|b| hex(&b["address"]) == a).peekable();
            if here.peek().is_none() {
                ours.push(a);
            } else if here.any(|b| b["enabled"] != true || b["has_condition"] == true) {
                return no(409, format!("The breakpoint at 0x{a:08X} is disabled or conditional; remove it before stepping there."));
            }
        }
        let ran = (|| {
            for a in &ours {
                self.call("set_breakpoint", json!({ "address": a, "temporary": true }))?;
            }
            self.call("resume", json!({}))?;
            if self.wait_paused(limit)? {
                return Ok(None);
            }
            self.call("pause", json!({}))?;
            Ok(Some(format!("Not reached within {} s; paused where the game was.", limit.as_secs())))
        })();
        let mut left = None;
        for a in &ours {
            left = self.call("remove_breakpoint", json!({ "address": a })).err().or(left);
        }
        let note = ran?;
        left.map_or(Ok(note), Err)
    }

    fn points(&mut self, sy: &Symbols) -> Res<Value> {
        let mut b = self.call("list_breakpoints", json!({}))?["breakpoints"].take();
        for x in b.as_array_mut().into_iter().flatten() {
            x["function"] = json!(sy.place(hex(&x["address"])));
        }
        let w = self.call("list_memchecks", json!({}))?["memchecks"].take();
        Ok(json!({ "breakpoints": b, "watchpoints": w }))
    }
}

struct Paused<'a> {
    d: &'a mut Dbg,
    at: At,
}

impl Paused<'_> {
    /// Each single read asks first: another client (the MCP server, PCSX2's own window) may have resumed the game.
    fn call(&mut self, cmd: &str, args: Value) -> Res<Value> {
        if self.d.at()? != self.at {
            return no(409, MOVED);
        }
        self.d.call(cmd, args)
    }

    fn gpr(&mut self) -> Res<Vec<(String, u64)>> {
        let v = self.call("read_registers", json!({ "category": 0 }))?;
        let regs: Vec<_> = v["data"]["GPR"]["regs"].as_array().into_iter().flatten().filter_map(|r| {
            let s = r["value"].as_str()?;
            Some((r["name"].as_str()?.to_string(), u64::from_str_radix(s.get(s.len().checked_sub(16)?..)?, 16).ok()?))
        }).collect();
        if regs.len() != 32 { no(502, "PCSX2 sent an incomplete register list.") } else { Ok(regs) }
    }

    fn mem(&mut self, addr: u32, len: u32) -> Res<Vec<u8>> {
        let mut out = Vec::with_capacity(len as usize);
        while (out.len() as u32) < len {
            let n = (len - out.len() as u32).min(CHUNK);
            let v = self.call("read_memory", json!({ "address": addr + out.len() as u32, "length": n }))?;
            let h = v["hex"].as_str().filter(|h| h.len() == 2 * n as usize && h.is_ascii()).ok_or((502, "PCSX2 sent too little memory.".to_string()))?;
            for i in (0..h.len()).step_by(2) {
                out.push(u8::from_str_radix(&h[i..i + 2], 16).or_else(|_| no(502, "PCSX2 sent unreadable memory."))?);
            }
        }
        Ok(out)
    }

    fn word(&mut self, addr: u32) -> Res<u32> {
        Ok(u32::from_le_bytes(self.mem(addr, 4)?.try_into().unwrap()))
    }
}

/// Where the instruction at `pc` can go next; a branch and its delay slot are one step, as in PCSX2's debugger.
/// (The server's own `step` only breaks at pc + 4, which a taken branch never reaches.)
fn next_pcs(pc: u32, op: u32, gpr: &[(String, u64)]) -> Vec<u32> {
    let (rs, rt) = ((op >> 21 & 31) as usize, op >> 16 & 31);
    let mut v = match op >> 26 {
        0 if matches!(op & 63, 8 | 9) => vec![gpr[rs].1 as u32],
        2 | 3 => vec![(pc.wrapping_add(4) & 0xF000_0000) | (op & 0x3FF_FFFF) << 2],
        1 if !matches!(rt, 0..=3 | 16..=19) => vec![pc.wrapping_add(4)],
        16..=18 if rs != 8 => vec![pc.wrapping_add(4)],
        1 | 4..=7 | 16..=18 | 20..=23 => vec![pc.wrapping_add(8), pc.wrapping_add(4).wrapping_add(((op as i16 as i32) << 2) as u32)],
        _ => vec![pc.wrapping_add(4)],
    };
    v.dedup();
    v
}

// ------------------------------------------------------------ project data

struct Symbols(Vec<(u32, u32, String)>);

impl Symbols {
    fn load(root: &Path) -> Symbols {
        let re = Regex::new(r"(?m)^(\w+) = 0x([0-9A-Fa-f]+); //.*\btype:func\b(?:.*\bsize:0x([0-9A-Fa-f]+))?").unwrap();
        let text = std::fs::read_to_string(root.join("config/symbol_addrs.txt")).unwrap_or_default();
        let n = |m: Option<regex::Match>| m.and_then(|m| u32::from_str_radix(m.as_str(), 16).ok()).unwrap_or(4);
        let mut v: Vec<_> = re.captures_iter(&text).map(|c| (n(c.get(2)), n(c.get(3)), c[1].to_string())).collect();
        v.sort();
        Symbols(v)
    }
    fn find(&self, pc: u32) -> Option<(&str, u32)> {
        let i = self.0.partition_point(|s| s.0 <= pc).checked_sub(1)?;
        let (a, size, name) = &self.0[i];
        (pc - a < *size).then(|| (name.as_str(), pc - a))
    }
    fn place(&self, pc: u32) -> Option<String> {
        self.find(pc).map(|(n, off)| if off == 0 { n.to_string() } else { format!("{n}+0x{off:X}") })
    }
}

struct Field {
    off: usize,
    inner: bool,
    typ: String,
    name: String,
    note: String,
}

fn plw_fields(root: &Path) -> Res<Vec<Field>> {
    let text = std::fs::read_to_string(root.join("include/fields/PLW.txt")).or_else(|_| no(400, "include/fields/PLW.txt is missing."))?;
    Ok(text.lines().filter_map(|l| {
        let (def, note) = l.split_once('#').unwrap_or((l, ""));
        let (off, rest) = def.trim().split_once(char::is_whitespace)?;
        let (typ, name) = rest.trim().rsplit_once(char::is_whitespace)?;
        let off_hex = off.strip_prefix("0x")?.trim_end_matches('+');
        Some(Field { off: usize::from_str_radix(off_hex, 16).ok()?, inner: off.ends_with('+'), typ: typ.trim().into(), name: name.into(), note: note.trim().into() })
    }).collect())
}

fn show(f: &Field, b: &[u8]) -> String {
    let count = f.name.split_once('[').map_or(Some(1), |(_, n)| {
        let n = n.trim_end_matches(']');
        n.strip_prefix("0x").map_or_else(|| n.parse().ok(), |h| usize::from_str_radix(h, 16).ok())
    }).unwrap_or(1);
    let size = match f.typ.as_str() {
        "s8" | "u8" => 1,
        "s16" | "u16" => 2,
        "s32" | "u32" | "f32" => 4,
        t if t.contains('*') => 4,
        _ => return "struct".into(),
    };
    let one = |i: usize| -> Option<String> {
        let w = b.get(f.off + i * size..f.off + (i + 1) * size)?;
        let u = w.iter().rev().fold(0u32, |a, x| a << 8 | *x as u32);
        Some(match f.typ.as_str() {
            "s8" => (u as i8).to_string(),
            "s16" => (u as i16).to_string(),
            "s32" => (u as i32).to_string(),
            "u8" | "u16" | "u32" => u.to_string(),
            "f32" => f32::from_bits(u).to_string(),
            _ => format!("0x{u:08X}"),
        })
    };
    let shown: Vec<_> = (0..count.min(8)).map_while(one).collect();
    shown.join(" ") + if count > 8 { " …" } else { "" }
}

/// The parameter types of a function from its C definition in src/ (None: no definition found).
fn params(root: &Path, name: &str) -> Option<Vec<String>> {
    let re = Regex::new(&format!(r"(?m)^[A-Za-z_][^\n;{{}}()=]*\b{}\(([^;{{}}]*)\)\s*\{{", regex::escape(name))).ok()?;
    let list = std::fs::read_dir(root.join("src")).ok()?.flatten().map(|e| e.path()).filter(|p| p.extension().map_or(false, |x| x == "c")).find_map(|p| {
        let text = String::from_utf8_lossy(&std::fs::read(p).ok()?).into_owned();
        if !text.contains(name) { return None }
        re.captures(&text).map(|c| c[1].to_string())
    })?;
    let (mut out, mut depth) = (vec![String::new()], 0);
    for c in list.chars() {
        depth += (c == '(') as i32 - (c == ')') as i32;
        if c == ',' && depth == 0 { out.push(String::new()) } else { out.last_mut().unwrap().push(c) }
    }
    let plain = |p: &str| p.split_whitespace().collect::<Vec<_>>().join(" ");
    Some(out.iter().map(|p| plain(p)).filter(|p| !p.is_empty() && p != "void").collect())
}

/// The boot ELF's bytes for `[CODE)`.
fn disc_code(root: &Path) -> Option<Vec<u8>> {
    let b = std::fs::read(root.join("disc/SLUS_202.46")).ok()?;
    let w = |o: usize| b.get(o..o + 4).map(|x| u32::from_le_bytes(x.try_into().unwrap()));
    let half = |o: usize| b.get(o..o + 2).map(|x| u16::from_le_bytes(x.try_into().unwrap()) as usize);
    let (ph, size, n) = (w(0x1C)? as usize, half(0x2A)?, half(0x2C)?);
    (b.starts_with(b"\x7fELF")).then_some(())?;
    (0..n).map(|i| ph + i * size).find_map(|h| {
        let (kind, off, va, len) = (w(h)?, w(h + 4)?, w(h + 8)?, w(h + 16)?);
        if kind != 1 || va > CODE.start || (va as u64 + len as u64) < CODE.end as u64 { return None }
        let s = off as usize + (CODE.start - va) as usize;
        b.get(s..s + CODE.len()).map(<[u8]>::to_vec)
    })
}

/// `whole`: every instruction; otherwise the places known to be patched plus the frame function.
fn code_state(p: &mut Paused, root: &Path, whole: bool) -> Res<Value> {
    let mut patched = true;
    for (a, v) in FULL_FRAME {
        patched &= p.word(a)? == v;
    }
    let disc = disc_code(root);
    let mut diffs = vec![];
    if let Some(disc) = &disc {
        let spans = if whole { vec![CODE] } else { vec![0x134DB0..0x134DD0, 0x1358F0..0x135BFC] };
        for s in spans {
            let live = p.mem(s.start, s.len() as u32)?;
            let base = (s.start - CODE.start) as usize;
            diffs.extend(live.chunks(4).zip(disc[base..].chunks(4)).enumerate().filter(|(_, (a, b))| a != b).map(|(i, _)| s.start + 4 * i as u32));
        }
    }
    let warning = if patched {
        Some("PCSX2's Full Frame Mode patch is on: turn it off in the game's Patches settings and restart the game. Values from a patched game are not evidence.".to_string())
    } else if let Some(a) = diffs.first() {
        Some(format!("The game's code in memory differs from the disc's SLUS_202.46 at {} places, first 0x{a:08X}: a patch, a cheat or another game is active. Values from it are not evidence.", diffs.len()))
    } else if disc.is_none() {
        Some("disc/SLUS_202.46 is missing, so the running code was not compared with the disc.".to_string())
    } else {
        None
    };
    Ok(json!({ "clean": warning.is_none(), "whole": whole, "warning": warning }))
}

// ------------------------------------------------------------ PINE (save states)

fn pine(op: u8, args: &[u8]) -> std::io::Result<Vec<u8>> {
    #[cfg(unix)]
    let mut s = {
        let dir = std::env::var("TMPDIR").ok().filter(|_| cfg!(target_os = "macos")).or_else(|| std::env::var("XDG_RUNTIME_DIR").ok()).unwrap_or_else(|| "/tmp".into());
        std::os::unix::net::UnixStream::connect(std::env::var("CVS2_PINE_SOCKET").map_or_else(|_| Path::new(&dir).join("pcsx2.sock"), Into::into))?
    };
    #[cfg(not(unix))]
    let mut s = TcpStream::connect_timeout(&(Ipv4Addr::LOCALHOST, 28011).into(), Duration::from_secs(1))?;
    s.set_read_timeout(Some(Duration::from_secs(3)))?;
    let mut req = (5 + args.len() as u32).to_le_bytes().to_vec();
    req.push(op);
    req.extend(args);
    s.write_all(&req)?;
    let mut head = [0u8; 5];
    s.read_exact(&mut head)?;
    let len = u32::from_le_bytes(head[..4].try_into().unwrap()) as usize;
    if head[4] != 0 || !(5..=0x10000).contains(&len) {
        return Err(std::io::Error::other("PINE refused"));
    }
    let mut data = vec![0u8; len - 5];
    s.read_exact(&mut data)?;
    Ok(data)
}

fn state(data: &Value, op: u8) -> Res<Value> {
    let Some(slot) = data["slot"].as_u64().filter(|s| (1..=10).contains(s)) else { return no(400, "Save state slot 1-10.") };
    if data["confirm"] != true {
        return no(400, "Confirm the save state action first.");
    }
    let gone = |e: std::io::Error| (503, format!("PCSX2's PINE socket did not answer ({e}). It needs PINE on, slot 28011, and serves one client at a time."));
    let id = pine(0xC, &[]).map_err(gone)?;
    let id = String::from_utf8_lossy(id.get(4..).unwrap_or(&[])).trim_end_matches('\0').to_string();
    if id != SERIAL {
        return no(409, format!("PCSX2 is running {}, not {SERIAL}.", id.chars().take(20).collect::<String>()));
    }
    pine(op, &[slot as u8]).map_err(gone)?;
    Ok(json!({ "note": format!("Asked PCSX2 to {} slot {slot}; PCSX2 shows the result on screen.", if op == 9 { "save to" } else { "load" }) }))
}

// ------------------------------------------------------------ actions

fn address(v: &Value, range: &std::ops::Range<u32>, align: u32) -> Res<u32> {
    let a = v.as_str().and_then(|s| s.strip_prefix("0x")).filter(|h| (1..=8).contains(&h.len()) && h.bytes().all(|c| c.is_ascii_hexdigit())).and_then(|h| u32::from_str_radix(h, 16).ok());
    a.filter(|a| range.contains(a) && a % align == 0).ok_or((400, format!("Give an address 0x{:08X}-0x{:08X}{}.", range.start, range.end - 1, if align > 1 { ", a multiple of 4" } else { "" })))
}

fn snapshot(d: &mut Dbg, root: &Path, sy: &Symbols) -> Res<Value> {
    let fields = plw_fields(root)?;
    let mut v = d.reading(|p| {
        let pc = p.at.pc;
        let gpr = p.gpr()?;
        let players = [p.mem(PLAYERS[0], PLW_SIZE)?, p.mem(PLAYERS[1], PLW_SIZE)?];
        let func = sy.find(pc);
        let entry = matches!(func, Some((_, 0)));
        let types = func.filter(|f| f.1 == 0).and_then(|f| params(root, f.0));
        // Floats travel in $f12 and up, so they take no integer register.
        let ints: Option<Vec<&String>> = types.as_ref().map(|t| t.iter().filter(|p| p.contains('*') || !p.split(' ').any(|w| matches!(w, "f32" | "float"))).collect());
        let mut args = vec![];
        for i in 0..4 {
            let (reg, val) = (&gpr[4 + i].0, gpr[4 + i].1 as u32);
            let typ = ints.as_ref().and_then(|t| t.get(i));
            let player = PLAYERS.iter().position(|a| *a == val);
            let is_plw = typ.map_or(false, |t| t.split(|c: char| !c.is_alphanumeric() && c != '_').any(|w| w == "PLW") && t.matches('*').count() == 1 && !t.contains('('));
            let used = ints.as_ref().map_or(true, |t| i < t.len());
            let values = if used && (is_plw || player.is_some()) && val % 4 == 0 && RAM.contains(&val) && val <= RAM.end - PLW_SIZE {
                let b = p.mem(val, PLW_SIZE)?;
                Some(fields.iter().map(|f| show(f, &b)).collect::<Vec<_>>())
            } else {
                None
            };
            args.push(json!({ "reg": reg, "value": format!("0x{val:08X}"), "type": typ, "used": used, "player": player.map(|n| n + 1), "values": values }));
        }
        let mut frames = p.call("get_backtrace", json!({ "max_frames": 12 }))?["frames"].take();
        for f in frames.as_array_mut().into_iter().flatten() {
            f["function"] = json!(sy.place(hex(&f["pc"])));
        }
        let code = code_state(p, root, false)?;
        Ok(json!({
            "pc": format!("0x{pc:08X}"), "function": sy.place(pc), "entry": entry, "args": args, "frames": frames, "code": code,
            "gpr": gpr.iter().map(|(n, v)| json!([n, format!("{v:016X}")])).collect::<Vec<_>>(),
            "players": PLAYERS.map(|a| format!("0x{a:08X}")),
            "fields": fields.iter().map(|f| json!({ "off": f.off, "inner": f.inner, "typ": f.typ, "name": f.name, "note": f.note, "p": [show(f, &players[0]), show(f, &players[1])] })).collect::<Vec<_>>(),
        }))
    })?;
    v["points"] = d.points(sy)?;
    Ok(v)
}

fn act(root: &Path, data: &Value) -> Res<Value> {
    let action = data["action"].as_str().unwrap_or("");
    // Arguments are checked before anything is sent to the emulator.
    match action {
        "status" | "pause" | "resume" | "step" | "frame" | "snapshot" | "check" | "break" | "unbreak" | "watch" | "unwatch" => {}
        "save" => return state(data, 9),
        "load" => return state(data, 0xA),
        _ => return no(400, "Unknown runtime action."),
    }
    let sy = Symbols::load(root);
    let mut at = 0;
    let mut len = 0;
    let cond = data["condition"].as_str().unwrap_or("").trim();
    match action {
        "break" if !data["target"].is_null() => {
            let t = data["target"].as_str().unwrap_or("");
            let name = t.rsplit('/').next().unwrap_or("");
            match sy.0.iter().find(|s| s.2 == name && CODE.contains(&s.0)) {
                Some(s) => at = s.0,
                None => return no(400, "No such function in config/symbol_addrs.txt."),
            }
        }
        "break" | "unbreak" => at = address(&data["address"], &CODE, 4)?,
        "watch" | "unwatch" => {
            at = address(&data["address"], &RAM, 1)?;
            len = data["length"].as_u64().filter(|n| (1..=256).contains(n)).ok_or((400, "Watch 1-256 bytes.".to_string()))? as u32;
            if action == "watch" && !matches!(data["type"].as_str(), Some("write" | "read" | "readwrite")) {
                return no(400, "Watch type must be write, read or readwrite.");
            }
        }
        _ => {}
    }
    if action == "break" && (cond.len() > 120 || !cond.bytes().all(|c| c.is_ascii_alphanumeric() || b" _=!<>&|^+-*/%~()[],.$".contains(&c))) {
        return no(400, "Use a PCSX2 expression of at most 120 plain characters, such as a0 == 0x481780.");
    }
    let mut d = match Dbg::connect() {
        Err(_) if action == "status" => return Ok(json!({ "connected": false, "port": port() })),
        d => d?,
    };
    let status = |d: &mut Dbg, note: Option<String>| -> Res<Value> {
        let a = d.at()?;
        // pc and cycles mean nothing while the game runs.
        let stop = a.paused.then(|| json!({ "pc": format!("0x{:08X}", a.pc), "function": sy.place(a.pc), "cycles": a.cycles }));
        Ok(json!({ "connected": true, "alive": a.alive, "paused": a.paused, "stop": stop, "note": note }))
    };
    match action {
        "pause" => {
            d.call("pause", json!({}))?;
            d.settle()?;
        }
        "resume" => {
            d.call("resume", json!({}))?;
        }
        "step" => {
            let next = d.reading(|p| {
                let gpr = p.gpr()?;
                Ok(next_pcs(p.at.pc, p.word(p.at.pc)?, &gpr))
            })?;
            let note = d.run_to(&next, Duration::from_secs(2))?;
            d.settle()?;
            return status(&mut d, note);
        }
        "frame" => {
            d.settle()?;
            let note = d.run_to(&[FRAME], Duration::from_secs(3))?;
            let a = d.settle()?;
            return status(&mut d, note.or_else(|| (a.pc != FRAME).then(|| "Another breakpoint stopped the game before the end of the frame.".into())));
        }
        "snapshot" => return snapshot(&mut d, root, &sy),
        "check" => return d.reading(|p| code_state(p, root, true)),
        "break" => {
            let before = d.call("list_breakpoints", json!({}))?;
            let had = before["breakpoints"].as_array().into_iter().flatten().any(|b| hex(&b["address"]) == at);
            if had && !cond.is_empty() {
                return no(409, "There is already a breakpoint there; remove it to set a condition.");
            }
            if !had {
                let mut req = json!({ "address": at, "description": "dashboard" });
                if !cond.is_empty() {
                    req["condition"] = json!(cond);
                }
                d.call("set_breakpoint", req)?;
            }
            let points = d.points(&sy)?;
            // The server drops a condition it cannot parse and keeps the breakpoint.
            let made = points["breakpoints"].as_array().into_iter().flatten().find(|b| hex(&b["address"]) == at);
            if !cond.is_empty() && made.map_or(true, |b| b["has_condition"] != true) {
                d.call("remove_breakpoint", json!({ "address": at }))?;
                return no(400, "PCSX2 did not accept that condition; no breakpoint was set.");
            }
            if data["resume"] == true && d.at()?.paused {
                d.call("resume", json!({}))?;
            }
            return Ok(json!({ "address": format!("0x{at:08X}"), "points": points }));
        }
        "unbreak" | "watch" | "unwatch" => {
            let req = json!({ "address": at, "end": at + len, "type": data["type"].as_str().unwrap_or("write"), "action": "break", "description": "dashboard" });
            match action {
                "unbreak" => d.call("remove_breakpoint", json!({ "address": at }))?,
                "watch" => d.call("set_memcheck", req)?,
                _ => d.call("remove_memcheck", json!({ "address": at, "end": at + len }))?,
            };
            return Ok(json!({ "points": d.points(&sy)? }));
        }
        _ => {}
    }
    status(&mut d, None)
}

/// One request at a time: two steps must not mix their temporary breakpoints.
pub fn handle(root: &Path, data: &Value) -> (u16, Value) {
    static ONE: Mutex<()> = Mutex::new(());
    let _one = ONE.lock().unwrap_or_else(|e| e.into_inner());
    act(root, data).map_or_else(|(code, msg)| (code, json!({ "error": msg })), |v| (200, v))
}
