//! P105/P146: the launcher's file operations, kept apart from the window so `cargo test` covers them.
//! The game stays the only reader of its settings: this writes game.ini `disc=` (keeping every other line, as the
//! player's ini_set does) and `<save dir>/plugins.json`, and copies plugins into `<save dir>/plugins/<id>/`.
//! The folders are the ones the native player uses (port/tools/wasm_host_player.c find_ini_dir, docs/plugins.md):
//! game.ini in `PORT_SAVE_DIR` or the per-user folder; the save dir is game.ini `save=` or that same folder.
//! Manifest checks follow port/shims/host_gameplay.c apply_manifest (format 1, game, id = folder, name, version,
//! min_engine <= 2); one gameplay plugin and one texture pack apply; render plugins are refused (P199).

use serde::Serialize;
use serde_json::Value;
use std::fs;
use std::io::{Read, Write};
use std::path::{Component, Path, PathBuf};
use std::process::{Command, Stdio};

pub const GAME: &str = "SLUS-20246";
pub const FORMAT: i64 = 1; // plugin.json format the game reads (host_gameplay.c GP_FORMAT)
pub const ENGINE: i64 = 2; // plugin engine API (host_gameplay.c GP_ENGINE)
const ID_MAX: usize = 63; // host_gameplay.c gp.id is char[64]

// ---- folders ------------------------------------------------------------------------------------------------

/// Where game.ini lives: `PORT_SAVE_DIR`, else the per-user folder. (The player's ./save and ./portable.txt cases
/// depend on its working directory; the launcher starts the game in this folder, so they do not apply.)
pub fn ini_dir() -> PathBuf {
    if let Ok(d) = std::env::var("PORT_SAVE_DIR") {
        if !d.is_empty() {
            return PathBuf::from(d);
        }
    }
    user_dir()
}

pub fn user_dir() -> PathBuf {
    let home = std::env::var("HOME").unwrap_or_else(|_| ".".into());
    if cfg!(target_os = "macos") {
        return PathBuf::from(home).join("Library/Application Support/cvs2");
    }
    if cfg!(windows) {
        if let Ok(a) = std::env::var("APPDATA") {
            return PathBuf::from(a).join("cvs2");
        }
    }
    match std::env::var("XDG_DATA_HOME") {
        Ok(x) if !x.is_empty() => PathBuf::from(x).join("cvs2"),
        _ => PathBuf::from(home).join(".local/share/cvs2"),
    }
}

/// The save dir the game uses: game.ini `save=`, else the game.ini folder. Plugins live under it.
pub fn save_dir(ini_dir: &Path) -> PathBuf {
    match Ini::load(ini_dir).get("save") {
        Some(s) if !s.is_empty() => PathBuf::from(s),
        _ => ini_dir.to_path_buf(),
    }
}

// ---- game.ini -----------------------------------------------------------------------------------------------

/// game.ini as lines, edited like the player's ini_set: a key's line is replaced in place, a new key appended.
pub struct Ini {
    path: PathBuf,
    lines: Vec<String>,
}

fn key_of(line: &str) -> Option<&str> {
    let l = line.trim();
    if l.is_empty() || l.starts_with('#') {
        return None;
    }
    l.split_once('=').map(|(k, _)| k.trim())
}

impl Ini {
    pub fn load(dir: &Path) -> Ini {
        let path = dir.join("game.ini");
        let lines = fs::read_to_string(&path).map(|t| t.lines().map(str::to_string).collect()).unwrap_or_default();
        Ini { path, lines }
    }
    pub fn get(&self, key: &str) -> Option<String> {
        self.lines.iter().find(|l| key_of(l) == Some(key)).and_then(|l| l.split_once('=')).map(|(_, v)| v.trim().to_string())
    }
    pub fn set(&mut self, key: &str, value: &str) {
        let line = format!("{key}={value}");
        if let Some(l) = self.lines.iter_mut().find(|l| key_of(l) == Some(key)) {
            *l = line;
            return;
        }
        if self.lines.is_empty() {
            self.lines.push("# Capcom vs. SNK 2 game settings".into());
        }
        self.lines.push(line);
    }
    pub fn remove(&mut self, key: &str) {
        self.lines.retain(|l| key_of(l) != Some(key));
    }
    pub fn save(&self) -> Result<(), String> {
        let dir = self.path.parent().unwrap();
        fs::create_dir_all(dir).map_err(|e| format!("cannot make {}: {e}", dir.display()))?;
        let mut text = self.lines.join("\n");
        text.push('\n');
        write_atomic(&self.path, text.as_bytes())
    }
}

fn write_atomic(path: &Path, bytes: &[u8]) -> Result<(), String> {
    let tmp = path.with_extension("tmp");
    let r = fs::File::create(&tmp).and_then(|mut f| f.write_all(bytes).and_then(|_| f.sync_all())).and_then(|_| fs::rename(&tmp, path));
    r.map_err(|e| {
        let _ = fs::remove_file(&tmp);
        format!("cannot write {}: {e}", path.display())
    })
}

// ---- controls (P100) ------------------------------------------------------------------------------------------

/// What can be bound: game.ini name, default gamepad input (both players), P1's and P2's default keys, in SDL's names.
/// The table of port/shims/host_pad_sdl.c without l3 and r3, which the game ignores; tests/core.rs compares the two.
/// Each is a PS2 button (lp is Square, named after its move in the game's default Button Config).
pub const ACTIONS: [(&str, &str, [&str; 2]); 17] = [
    ("up", "dpup", ["W", "Up"]),
    ("down", "dpdown", ["S", "Down"]),
    ("left", "dpleft", ["A", "Left"]),
    ("right", "dpright", ["D", "Right"]),
    ("lp", "x", ["U", "Keypad 4"]),
    ("mp", "y", ["I", "Keypad 5"]),
    ("hp", "rightshoulder", ["O", "Keypad 6"]),
    ("lk", "a", ["J", "Keypad 1"]),
    ("mk", "b", ["K", "Keypad 2"]),
    ("hk", "righttrigger", ["L", "Keypad 3"]),
    ("ppp", "leftshoulder", ["P", "Keypad +"]),
    ("kkk", "lefttrigger", [";", "Keypad Enter"]),
    ("lplk", "none", ["none", "none"]),
    ("mpmk", "none", ["none", "none"]),
    ("hphk", "none", ["none", "none"]),
    ("start", "start", ["Return", "Keypad 0"]),
    ("select", "back", ["Right Shift", "Keypad ."]),
];
const IGNORED: [&str; 2] = ["l3", "r3"];

#[derive(Clone, Copy, PartialEq, Debug, serde::Deserialize)]
#[serde(rename_all = "lowercase")]
pub enum Device {
    Key,
    Pad,
}

impl Device {
    fn ini_key(self, player: usize, action: &str) -> String {
        format!("p{}_{}_{action}", player + 1, if self == Device::Key { "key" } else { "pad" })
    }
    fn default(self, player: usize, row: usize) -> &'static str {
        if self == Device::Key { ACTIONS[row].2[player] } else { ACTIONS[row].1 }
    }
    /// Does an input of player `p` clash with the same one of player `q`? The players share the keyboard only.
    fn shared(self, p: usize, q: usize) -> bool {
        self == Device::Key || p == q
    }
}

/// One action's inputs in effect, P1 then P2 (none: empty).
#[derive(Serialize, Clone, Debug, PartialEq)]
pub struct Binding {
    pub action: &'static str,
    pub inputs: [Vec<String>; 2],
}

/// A game.ini input list ("U | Keypad 4", "none"); None when the game would ignore the line for its shape.
fn parse_inputs(value: &str) -> Option<Vec<String>> {
    if value.eq_ignore_ascii_case("none") {
        return Some(vec![]);
    }
    let v: Vec<String> = value.split('|').map(|k| k.trim().to_string()).collect();
    (v.len() <= 4 && v.iter().all(|k| !k.is_empty())).then_some(v)
}

fn has_input(inputs: &[String], input: &str) -> bool {
    inputs.iter().any(|k| k.eq_ignore_ascii_case(input))
}

/// The bindings as the game resolves them: a game.ini line, else the default unless a line gives it to another action.
pub fn get_bindings(ini: &Ini, dev: Device) -> Vec<Binding> {
    let chosen = |p: usize, a: &str| ini.get(&dev.ini_key(p, a)).and_then(|v| parse_inputs(&v));
    let taken = |p: usize, input: &str| {
        (0..2).filter(|q| dev.shared(p, *q)).any(|q| {
            ACTIONS.iter().map(|a| a.0).chain(IGNORED).any(|a| chosen(q, a).is_some_and(|v| has_input(&v, input)))
        })
    };
    let inputs = |p: usize, row: usize| {
        chosen(p, ACTIONS[row].0)
            .unwrap_or_else(|| parse_inputs(dev.default(p, row)).unwrap().into_iter().filter(|k| !taken(p, k)).collect())
    };
    (0..ACTIONS.len()).map(|i| Binding { action: ACTIONS[i].0, inputs: [inputs(0, i), inputs(1, i)] }).collect()
}

/// Gives `action` of `player` (0, 1) the one input `input`, or none. The input leaves that player's other actions and,
/// for a key, the other player's. game.ini then holds only the actions that differ from the defaults.
pub fn set_binding(ini_dir: &Path, dev: Device, player: usize, action: &str, input: Option<&str>) -> Result<(), String> {
    if player > 1 || !ACTIONS.iter().any(|a| a.0 == action) {
        return Err("no such control".into());
    }
    if input.is_some_and(|k| k.trim().is_empty() || k.contains(['|', '\n', '\r'])) {
        return Err("no such input".into());
    }
    let mut ini = Ini::load(ini_dir);
    let mut rows = get_bindings(&ini, dev);
    for p in 0..2 {
        for r in &mut rows {
            if p == player && r.action == action {
                r.inputs[p] = input.iter().map(|k| k.to_string()).collect();
            } else if let Some(k) = input.filter(|_| dev.shared(p, player)) {
                r.inputs[p].retain(|o| !o.eq_ignore_ascii_case(k));
            }
        }
        if let Some(k) = input.filter(|_| dev.shared(p, player)) {
            for name in IGNORED.map(|a| dev.ini_key(p, a)) {
                if ini.get(&name).and_then(|v| parse_inputs(&v)).is_some_and(|v| has_input(&v, k)) {
                    ini.remove(&name);
                }
            }
        }
    }
    for (i, r) in rows.iter().enumerate() {
        for p in 0..2 {
            // A default another action also holds (both written by hand) needs its line, or the game drops it.
            let elsewhere = |o: &Binding, q: usize| {
                dev.shared(p, q) && (o.action, q) != (r.action, p) && r.inputs[p].iter().any(|k| has_input(&o.inputs[q], k))
            };
            let twice = rows.iter().any(|o| (0..2).any(|q| elsewhere(o, q)));
            let value = if r.inputs[p].is_empty() { "none".to_string() } else { r.inputs[p].join(" | ") };
            if value.eq_ignore_ascii_case(dev.default(p, i)) && !twice {
                ini.remove(&dev.ini_key(p, r.action));
            } else {
                ini.set(&dev.ini_key(p, r.action), &value);
            }
        }
    }
    ini.save()
}

/// Both players back to the default keys, or gamepad buttons.
pub fn reset_bindings(ini_dir: &Path, dev: Device) -> Result<(), String> {
    let mut ini = Ini::load(ini_dir);
    for p in 0..2 {
        for a in ACTIONS.iter().map(|a| a.0).chain(IGNORED) {
            ini.remove(&dev.ini_key(p, a));
        }
    }
    ini.save()
}

// ---- rumble (P230) ------------------------------------------------------------------------------------------

/// A p<n>_rumble value as port/shims/host_pad_sdl.c reads it: 0..100 with an optional %, or off/on; None if the game
/// would ignore the line.
fn parse_percent(v: &str) -> Option<u32> {
    let v = v.trim();
    if v.eq_ignore_ascii_case("off") {
        return Some(0);
    }
    if v.eq_ignore_ascii_case("on") {
        return Some(100);
    }
    v.strip_suffix('%').unwrap_or(v).parse::<u32>().ok().filter(|n| *n <= 100)
}

/// Each player's rumble strength in percent, as the game uses it (100 without a valid line).
pub fn get_rumble(ini: &Ini) -> [u32; 2] {
    [0, 1].map(|p| ini.get(&format!("p{}_rumble", p + 1)).and_then(|v| parse_percent(&v)).unwrap_or(100))
}

/// Sets `player`'s (0, 1) rumble strength; 100, the default, leaves no line.
pub fn set_rumble(ini_dir: &Path, player: usize, percent: u32) -> Result<(), String> {
    if player > 1 || percent > 100 {
        return Err("rumble is a percent, 0 to 100".into());
    }
    let mut ini = Ini::load(ini_dir);
    let key = format!("p{}_rumble", player + 1);
    if percent == 100 { ini.remove(&key) } else { ini.set(&key, &percent.to_string()) }
    ini.save()
}

// ---- disc ---------------------------------------------------------------------------------------------------

/// SHA-256 of SLUS_202.46 on the retail SLUS-20246 disc (port/shims/host_disc_check.c, from the recomp's P97 check).
pub const RETAIL_ELF_SHA256: &str = "46ab088ecadb7b4542c397bdd63747931260dbc040f08fa2fca8593e3e1dad2d";
const AFS_FILES: [&str; 4] = ["PS2/AFS00.AFS", "PS2/AFS01.AFS", "PS2/AFS02.AFS", "PS2/AFS03.AFS"];
const SECTOR: u64 = 2048;

/// Checks a disc path with the player's rule (port/shims/host_disc_check.c port_disc_check, P206): an ISO 9660 image
/// or the folder the disc was copied to, holding SLUS_202.46 and PS2/AFS00..03.AFS, whose SLUS_202.46 is the retail
/// SLUS-20246 executable (SHA-256). The player also names the whole image in its log; the launcher does not.
pub fn check_disc(path: &Path) -> Result<(), String> {
    if path.is_relative() {
        // the old recomp player wrote disc= relative to the folder it ran in; the app has no such folder
        return Err(format!("game.ini names the disc as '{}', relative to another player's folder: choose your disc image", path.display()));
    }
    let p = path.display();
    let elf = if path.is_dir() {
        if !path.join("PS2").is_dir() {
            return Err(format!("{p} has no PS2 folder: pick the disc image (.iso) or the folder the disc was copied to"));
        }
        let slus = path.join("SLUS_202.46");
        if !slus.is_file() {
            return Err(format!("{p} has no SLUS_202.46: only Capcom vs. SNK 2 (SLUS-20246, NTSC-U) is supported"));
        }
        for afs in AFS_FILES {
            if !path.join(afs).is_file() {
                return Err(format!("{p} has no {afs}: incomplete copy of the disc"));
            }
        }
        fs::read(&slus).map_err(|e| format!("cannot read {}: {e}", slus.display()))?
    } else {
        let mut f = fs::File::open(path).map_err(|e| format!("cannot open {p}: {e}"))?;
        let not_iso = || format!("{p} is not a disc image (ISO 9660) or cannot be read");
        let (lsn, size) = match iso_find(&mut f, "SLUS_202.46").map_err(|_| not_iso())? {
            Some(x) => x,
            None => return Err(format!("{p} has no SLUS_202.46: only Capcom vs. SNK 2 (SLUS-20246, NTSC-U) is supported")),
        };
        for afs in AFS_FILES {
            if iso_find(&mut f, afs).map_err(|_| not_iso())?.is_none() {
                return Err(format!("{p} has no {afs}: incomplete image"));
            }
        }
        read_at(&mut f, lsn as u64 * SECTOR, size as usize).map_err(|e| format!("cannot read SLUS_202.46 in {p}: {e}"))?
    };
    let hash = sha256_hex(&elf);
    if hash != RETAIL_ELF_SHA256 {
        return Err(format!("{p}: its SLUS_202.46 is not the retail SLUS-20246 executable (SHA-256 {hash}). Patched or other-region discs are not supported"));
    }
    Ok(())
}

fn read_at(f: &mut fs::File, off: u64, n: usize) -> std::io::Result<Vec<u8>> {
    use std::io::{Seek, SeekFrom};
    f.seek(SeekFrom::Start(off))?;
    let mut b = vec![0u8; n];
    f.read_exact(&mut b)?;
    Ok(b)
}

/// A file's (sector, size) in an ISO 9660 image, as port/shims/host_iso.c port_iso_find: names compared without case
/// and without the ";1" version. Err: not ISO 9660 or unreadable; Ok(None): no such file.
pub fn iso_find(f: &mut fs::File, path: &str) -> Result<Option<(u32, u32)>, String> {
    let pvd = read_at(f, 16 * SECTOR, SECTOR as usize).map_err(|e| e.to_string())?;
    if pvd[0] != 1 || &pvd[1..6] != b"CD001" {
        return Err("not ISO 9660".into());
    }
    let rd = |b: &[u8], o: usize| u32::from_le_bytes([b[o], b[o + 1], b[o + 2], b[o + 3]]);
    let (mut lba, mut size) = (rd(&pvd, 156 + 2), rd(&pvd, 156 + 10));
    let parts: Vec<&str> = path.split('/').filter(|c| !c.is_empty()).collect();
    for (i, part) in parts.iter().enumerate() {
        let last = i + 1 == parts.len();
        let mut found = None;
        let sectors = (size as u64).div_ceil(SECTOR);
        'dir: for s in 0..sectors {
            let sec = read_at(f, (lba as u64 + s) * SECTOR, SECTOR as usize).map_err(|e| e.to_string())?;
            let mut at = 0;
            while at < SECTOR as usize {
                let len = sec[at] as usize;
                if len == 0 || at + len > SECTOR as usize {
                    break; // records do not cross sectors
                }
                let r = &sec[at..at + len];
                let nlen = r[32] as usize;
                if 33 + nlen <= len {
                    let name = &r[33..33 + nlen];
                    let name = name.split(|&c| c == b';').next().unwrap_or(name);
                    let is_dir = r[25] & 2 != 0;
                    if name.eq_ignore_ascii_case(part.as_bytes()) && is_dir != last {
                        found = Some((rd(r, 2), rd(r, 10)));
                        break 'dir;
                    }
                }
                at += len;
            }
        }
        match found {
            Some((l, s)) => (lba, size) = (l, s),
            None => return Ok(None),
        }
    }
    Ok(Some((lba, size)))
}

/// SHA-256 (FIPS 180-4) as lowercase hex.
pub fn sha256_hex(data: &[u8]) -> String {
    const K: [u32; 64] = [
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01,
        0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
        0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147,
        0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08,
        0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
        0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
    ];
    let mut h: [u32; 8] = [0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19];
    let mut msg = data.to_vec();
    msg.push(0x80);
    while msg.len() % 64 != 56 {
        msg.push(0);
    }
    msg.extend_from_slice(&((data.len() as u64) * 8).to_be_bytes());
    for block in msg.chunks(64) {
        let mut w = [0u32; 64];
        for i in 0..16 {
            w[i] = u32::from_be_bytes([block[4 * i], block[4 * i + 1], block[4 * i + 2], block[4 * i + 3]]);
        }
        for i in 16..64 {
            let s0 = w[i - 15].rotate_right(7) ^ w[i - 15].rotate_right(18) ^ (w[i - 15] >> 3);
            let s1 = w[i - 2].rotate_right(17) ^ w[i - 2].rotate_right(19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16].wrapping_add(s0).wrapping_add(w[i - 7]).wrapping_add(s1);
        }
        let [mut a, mut b, mut c, mut d, mut e, mut f, mut g, mut hh] = h;
        for i in 0..64 {
            let t1 = hh
                .wrapping_add(e.rotate_right(6) ^ e.rotate_right(11) ^ e.rotate_right(25))
                .wrapping_add((e & f) ^ (!e & g))
                .wrapping_add(K[i])
                .wrapping_add(w[i]);
            let t2 = (a.rotate_right(2) ^ a.rotate_right(13) ^ a.rotate_right(22)).wrapping_add((a & b) ^ (a & c) ^ (b & c));
            hh = g;
            g = f;
            f = e;
            e = d.wrapping_add(t1);
            d = c;
            c = b;
            b = a;
            a = t1.wrapping_add(t2);
        }
        for (x, y) in h.iter_mut().zip([a, b, c, d, e, f, g, hh]) {
            *x = x.wrapping_add(y);
        }
    }
    h.iter().map(|x| format!("{x:08x}")).collect()
}

pub fn get_disc(ini_dir: &Path) -> Option<String> {
    Ini::load(ini_dir).get("disc").filter(|d| !d.is_empty())
}

pub fn set_disc(ini_dir: &Path, disc: &Path) -> Result<(), String> {
    check_disc(disc)?;
    let disc = disc.canonicalize().map_err(|e| format!("{}: {e}", disc.display()))?;
    let mut ini = Ini::load(ini_dir);
    ini.set("disc", &plain_path(&disc.to_string_lossy()));
    ini.save()
}

/// Windows' canonicalize gives `\\?\C:\x` (or `\\?\UNC\server\share`), which takes no '/': the game adds "/PS2/..." to a
/// disc folder, so game.ini gets the ordinary form. Other paths are unchanged.
pub fn plain_path(p: &str) -> String {
    if let Some(unc) = p.strip_prefix(r"\\?\UNC\") {
        return format!(r"\\{unc}");
    }
    match p.strip_prefix(r"\\?\") {
        Some(r) if r.as_bytes().get(1) == Some(&b':') => r.into(),
        _ => p.into(),
    }
}

// ---- plugins ------------------------------------------------------------------------------------------------

#[derive(Serialize, Debug, Clone)]
pub struct Plugin {
    pub folder: String,
    pub id: String,
    pub name: String,
    pub version: String,
    pub kind: String,
    pub author: String,
    pub description: String,
    pub url: String,
    pub enabled: bool,
    /// why the game refuses it (empty when it is accepted)
    pub refused: String,
    /// a note for this setup: not used because another one wins, or a conflict
    pub note: String,
}

/// An id is a folder name on every system: no dot at either end ("..", hidden, dropped by Windows), no Windows device.
fn valid_id(s: &str) -> bool {
    let stem = s.split('.').next().unwrap_or("");
    let device = matches!(stem, "con" | "prn" | "aux" | "nul")
        || (stem.len() == 4 && (stem.starts_with("com") || stem.starts_with("lpt")) && stem.as_bytes()[3].is_ascii_digit());
    !s.is_empty() && !s.starts_with('.') && !s.ends_with('.') && !device && s.len() <= ID_MAX && s.bytes().all(|c| c.is_ascii_lowercase() || c.is_ascii_digit() || b"-_.".contains(&c))
}

fn str_of<'a>(m: &'a Value, k: &str) -> &'a str {
    m.get(k).and_then(Value::as_str).unwrap_or("")
}

/// The game's checks on a manifest (host_gameplay.c apply_manifest, the fields every kind shares), with the kind's
/// required object. `folder` is None when checking before install (the folder will be the id).
pub fn check_manifest(m: &Value, folder: Option<&str>) -> Result<(), String> {
    if !m.is_object() {
        return Err("plugin.json is not an object".into());
    }
    let format = m.get("format").and_then(Value::as_i64).unwrap_or(0);
    if format < 1 {
        return Err("missing format".into());
    }
    if format > FORMAT {
        return Err("format is newer than this game: update the game".into());
    }
    if str_of(m, "game") != GAME {
        return Err(format!("not a plugin for {GAME}"));
    }
    let id = str_of(m, "id");
    if !valid_id(id) {
        return Err("bad id (lower-case letters, digits, - _ . only)".into());
    }
    if folder.is_some_and(|f| f != id) {
        return Err("id does not match its folder".into());
    }
    if str_of(m, "name").is_empty() || str_of(m, "version").is_empty() {
        return Err("missing name or version".into());
    }
    if m.get("min_engine").and_then(Value::as_i64).unwrap_or(0) > ENGINE {
        return Err("needs a newer engine: update the game".into());
    }
    match str_of(m, "kind") {
        "gameplay" if !m.get("gameplay").is_some_and(Value::is_object) => Err("gameplay plugin without a gameplay object".into()),
        "render" => Err("render plugins are retired: set VIDEO in the game's Options".into()),
        "texture-pack" => match m.get("texture_pack").and_then(|t| t.get("scale")).and_then(Value::as_f64) {
            Some(s) if (2.0..=8.0).contains(&s) && s.fract() == 0.0 => Ok(()),
            _ => Err("texture pack without a texture_pack object with scale 2-8".into()),
        },
        "gameplay" => Ok(()),
        k => Err(format!("unknown kind '{k}'")),
    }
}

fn read_manifest(dir: &Path) -> Result<Value, String> {
    let text = fs::read_to_string(dir.join("plugin.json")).map_err(|_| "no plugin.json".to_string())?;
    serde_json::from_str(&text).map_err(|_| "plugin.json is not valid JSON".to_string())
}

pub fn plugins_dir(save: &Path) -> PathBuf {
    save.join("plugins")
}

/// Enabled ids from plugins.json, in file order. A missing file is an empty list; a broken one is an error.
pub fn enabled(save: &Path) -> Result<Vec<String>, String> {
    let path = save.join("plugins.json");
    let Ok(text) = fs::read_to_string(&path) else { return Ok(vec![]) };
    let v: Value = serde_json::from_str(&text).map_err(|_| format!("{} is not valid JSON", path.display()))?;
    Ok(v.get("enabled").and_then(Value::as_array).map(|a| a.iter().filter_map(Value::as_str).map(str::to_string).collect()).unwrap_or_default())
}

fn write_enabled(save: &Path, ids: &[String]) -> Result<(), String> {
    fs::create_dir_all(save).map_err(|e| format!("cannot make {}: {e}", save.display()))?;
    let v = serde_json::json!({ "format": 1, "enabled": ids });
    let mut text = serde_json::to_string_pretty(&v).unwrap();
    text.push('\n');
    write_atomic(&save.join("plugins.json"), text.as_bytes())
}

/// Installed plugins sorted by folder name, with their state for the native game.
pub fn list(save: &Path) -> Result<Vec<Plugin>, String> {
    let on = enabled(save)?;
    let mut out = vec![];
    let Ok(rd) = fs::read_dir(plugins_dir(save)) else { return Ok(out) };
    for e in rd.flatten() {
        let folder = e.file_name().to_string_lossy().to_string();
        if !e.path().is_dir() || folder.starts_with('.') {
            continue;
        }
        let m = read_manifest(&e.path());
        let refused = match &m {
            Ok(m) => check_manifest(m, Some(&folder)).err().unwrap_or_default(),
            Err(e) => e.clone(),
        };
        let m = m.unwrap_or(Value::Null);
        let kind = str_of(&m, "kind").to_string();
        let name = str_of(&m, "name");
        out.push(Plugin {
            id: str_of(&m, "id").to_string(),
            name: if name.is_empty() { folder.clone() } else { name.to_string() },
            version: str_of(&m, "version").to_string(),
            author: str_of(&m, "author").to_string(),
            description: str_of(&m, "description").to_string(),
            url: str_of(&m, "url").to_string(),
            enabled: on.contains(&folder),
            note: String::new(),
            kind,
            refused,
            folder,
        });
    }
    out.sort_by(|a, b| a.folder.cmp(&b.folder));
    // the game applies the first accepted, enabled plugin of each kind by id; manifest conflicts are flagged both ways
    for (kind, what) in [("gameplay", "gameplay plugin"), ("texture-pack", "texture pack")] {
        let mut winner: Option<String> = None;
        for p in out.iter_mut().filter(|p| p.enabled && p.refused.is_empty() && p.kind == kind) {
            match &winner {
                None => winner = Some(p.id.clone()),
                Some(w) => p.note = format!("not used: only one {what} applies ({w} is first)"),
            }
        }
    }
    let active: Vec<(String, Vec<String>)> = out
        .iter()
        .filter(|p| p.enabled)
        .map(|p| {
            let m = read_manifest(&plugins_dir(save).join(&p.folder)).unwrap_or(Value::Null);
            let c = m.get("conflicts").and_then(Value::as_array).map(|a| a.iter().filter_map(Value::as_str).map(str::to_string).collect()).unwrap_or_default();
            (p.id.clone(), c)
        })
        .collect();
    for p in out.iter_mut().filter(|p| p.enabled) {
        let clash: Vec<&str> = active
            .iter()
            .filter(|(id, c)| *id != p.id && (c.contains(&p.id) || active.iter().any(|(me, mine)| *me == p.id && mine.contains(id))))
            .map(|(id, _)| id.as_str())
            .collect();
        if !clash.is_empty() {
            let w = format!("conflicts with {}", clash.join(", "));
            p.note = if p.note.is_empty() { w } else { format!("{}; {w}", p.note) };
        }
    }
    Ok(out)
}

/// Turns a plugin on or off in plugins.json. Ids that are not installed are dropped from the list on the way.
pub fn set_enabled(save: &Path, id: &str, on: bool) -> Result<(), String> {
    let installed: Vec<String> = list(save)?.into_iter().map(|p| p.folder).collect();
    if on && !installed.iter().any(|f| f == id) {
        return Err(format!("{id} is not installed"));
    }
    let mut ids: Vec<String> = enabled(save).unwrap_or_default().into_iter().filter(|i| i != id && installed.contains(i)).collect();
    if on {
        ids.push(id.to_string());
    }
    ids.sort();
    write_enabled(save, &ids)
}

/// Removes an installed plugin (its folder under plugins/) and takes it out of plugins.json.
pub fn remove(save: &Path, id: &str) -> Result<(), String> {
    if !valid_id(id) {
        return Err(format!("bad id {id}"));
    }
    let dir = plugins_dir(save).join(id);
    if !dir.is_dir() {
        return Err(format!("{id} is not installed"));
    }
    set_enabled(save, id, false)?;
    fs::remove_dir_all(&dir).map_err(|e| format!("cannot remove {}: {e}", dir.display()))
}

/// What an import would install, for the confirm step.
#[derive(Serialize, Debug)]
pub struct Staged {
    pub id: String,
    pub name: String,
    pub version: String,
    pub kind: String,
    /// version already installed, if any
    pub replaces: Option<String>,
    /// staging folder to pass to commit_install
    pub staging: String,
}

/// Copies a plugin (a folder holding plugin.json, a .cvs2plugin/.zip file with plugin.json at its top or inside one
/// top folder) into `plugins/.staging-<n>/` and checks its manifest. Nothing is installed until commit_install.
pub fn stage(save: &Path, src: &Path) -> Result<Staged, String> {
    stage_with(save, src, &mut |_, _| {})
}

/// `stage`, calling `progress(bytes written, bytes in all)` as the files are written.
pub fn stage_with(save: &Path, src: &Path, progress: &mut dyn FnMut(u64, u64)) -> Result<Staged, String> {
    let root = plugins_dir(save);
    fs::create_dir_all(&root).map_err(|e| format!("cannot make {}: {e}", root.display()))?;
    let staging = (0..1000).map(|n| root.join(format!(".staging-{n}"))).find(|p| !p.exists()).ok_or("too many staging folders")?;
    let r = (|| {
        if src.is_dir() {
            let total = tree_size(src);
            let mut done = 0;
            copy_tree(src, &staging, &mut |n| {
                done += n;
                progress(done, total);
            })?;
        } else {
            unzip(src, &staging, progress)?;
        }
        let top = plugin_top(&staging)?;
        let m = read_manifest(&top)?;
        check_manifest(&m, None)?;
        if top != staging {
            // lift the single top folder's contents to the staging root
            let lifted = staging.with_extension("lift");
            fs::rename(&top, &lifted).map_err(|e| e.to_string())?;
            fs::remove_dir_all(&staging).map_err(|e| e.to_string())?;
            fs::rename(&lifted, &staging).map_err(|e| e.to_string())?;
        }
        let id = str_of(&m, "id").to_string();
        let replaces = read_manifest(&root.join(&id)).ok().map(|o| str_of(&o, "version").to_string());
        Ok(Staged {
            name: str_of(&m, "name").into(),
            version: str_of(&m, "version").into(),
            kind: str_of(&m, "kind").into(),
            id,
            replaces,
            staging: staging.to_string_lossy().into(),
        })
    })();
    if r.is_err() {
        let _ = fs::remove_dir_all(&staging);
    }
    r
}

/// Moves a staged plugin into place (replacing an installed one with the same id) and leaves plugins.json alone.
pub fn commit_install(save: &Path, staging: &Path) -> Result<String, String> {
    let root = plugins_dir(save);
    let name = staging.file_name().and_then(|n| n.to_str()).unwrap_or("");
    if staging.parent() != Some(root.as_path()) || !name.starts_with(".staging-") {
        return Err("not a staging folder".into());
    }
    let m = read_manifest(staging)?;
    check_manifest(&m, None)?;
    let id = str_of(&m, "id").to_string();
    let dest = root.join(&id);
    if dest.exists() {
        let old = root.join(format!(".old-{id}"));
        let _ = fs::remove_dir_all(&old);
        fs::rename(&dest, &old).map_err(|e| format!("cannot replace {id}: {e}"))?;
        fs::rename(staging, &dest).map_err(|e| format!("cannot install {id}: {e}"))?;
        let _ = fs::remove_dir_all(&old);
    } else {
        fs::rename(staging, &dest).map_err(|e| format!("cannot install {id}: {e}"))?;
    }
    Ok(id)
}

pub fn discard(save: &Path, staging: &Path) {
    let name = staging.file_name().and_then(|n| n.to_str()).unwrap_or("");
    if staging.parent() == Some(plugins_dir(save).as_path()) && name.starts_with(".staging-") {
        let _ = fs::remove_dir_all(staging);
    }
}

/// The folder holding plugin.json: the staging root, or its one top folder (zips made by "Compress" in Finder).
fn plugin_top(staging: &Path) -> Result<PathBuf, String> {
    if staging.join("plugin.json").is_file() {
        return Ok(staging.to_path_buf());
    }
    let dirs: Vec<PathBuf> = fs::read_dir(staging)
        .map_err(|e| e.to_string())?
        .flatten()
        .map(|e| e.path())
        .filter(|p| p.is_dir() && p.file_name().is_some_and(|n| n != "__MACOSX"))
        .collect();
    match dirs.as_slice() {
        [d] if d.join("plugin.json").is_file() => Ok(d.clone()),
        _ => Err("no plugin.json at the top of the plugin".into()),
    }
}

/// Bytes copy_tree would copy (links skipped, unreadable entries count 0).
fn tree_size(dir: &Path) -> u64 {
    fs::read_dir(dir).map_or(0, |d| {
        d.flatten()
            .map(|e| match e.metadata() {
                Ok(m) if m.is_dir() => tree_size(&e.path()),
                Ok(m) if m.is_file() => m.len(),
                _ => 0,
            })
            .sum()
    })
}

fn copy_tree(from: &Path, to: &Path, wrote: &mut dyn FnMut(u64)) -> Result<(), String> {
    fs::create_dir_all(to).map_err(|e| e.to_string())?;
    for e in fs::read_dir(from).map_err(|e| format!("cannot read {}: {e}", from.display()))?.flatten() {
        let t = e.file_type().map_err(|e| e.to_string())?;
        let dest = to.join(e.file_name());
        if t.is_dir() {
            copy_tree(&e.path(), &dest, wrote)?;
        } else if t.is_file() {
            wrote(fs::copy(e.path(), &dest).map_err(|err| format!("cannot copy {}: {err}", e.path().display()))?);
        } // links are skipped: a plugin is plain files
    }
    Ok(())
}

/// Counts what passes through to a file being unpacked, so one big file still shows progress.
struct Counted<'a> {
    out: fs::File,
    done: &'a mut u64,
    total: u64,
    progress: &'a mut dyn FnMut(u64, u64),
}

impl Write for Counted<'_> {
    fn write(&mut self, b: &[u8]) -> std::io::Result<usize> {
        let n = self.out.write(b)?;
        *self.done += n as u64;
        (self.progress)(*self.done, self.total);
        Ok(n)
    }
    fn flush(&mut self) -> std::io::Result<()> {
        self.out.flush()
    }
}

fn unzip(zip_path: &Path, to: &Path, progress: &mut dyn FnMut(u64, u64)) -> Result<(), String> {
    let f = fs::File::open(zip_path).map_err(|e| format!("cannot open {}: {e}", zip_path.display()))?;
    let mut z = zip::ZipArchive::new(f).map_err(|_| format!("{} is not a plugin folder or zip", zip_path.display()))?;
    fs::create_dir_all(to).map_err(|e| e.to_string())?;
    let total = z.decompressed_size().and_then(|n| u64::try_from(n).ok()).unwrap_or(0); // 0: unknown
    let mut done = 0;
    for i in 0..z.len() {
        let mut e = z.by_index(i).map_err(|e| e.to_string())?;
        let Some(rel) = e.enclosed_name() else { return Err(format!("unsafe path in zip: {}", e.name().unwrap_or_default())) };
        if rel.components().any(|c| !matches!(c, Component::Normal(_))) {
            return Err(format!("unsafe path in zip: {}", e.name().unwrap_or_default()));
        }
        let dest = to.join(&rel);
        if e.is_dir() {
            fs::create_dir_all(&dest).map_err(|e| e.to_string())?;
        } else if e.is_file() {
            fs::create_dir_all(dest.parent().unwrap()).map_err(|e| e.to_string())?;
            let out = fs::File::create(&dest).map_err(|e| e.to_string())?;
            let mut out = Counted { out, done: &mut done, total, progress: &mut *progress };
            std::io::copy(&mut e, &mut out).map_err(|err| format!("cannot unpack {}: {err}", rel.display()))?;
        }
    }
    Ok(())
}

// ---- the game -----------------------------------------------------------------------------------------------

/// The game of a launcher in `dir`: `game/cvs2-game[.exe]` (the Windows and Linux packages, so the launcher is the one
/// program in sight), else `cvs2-game` beside the launcher (CvS2.app).
pub fn find_game(dir: &Path) -> Option<PathBuf> {
    let name = format!("cvs2-game{}", std::env::consts::EXE_SUFFIX);
    [dir.join("game").join(&name), dir.join(&name)].into_iter().find(|p| p.is_file())
}

/// The command that starts the game as the player: `--play` in the game.ini folder, the PORT_* environment cleared
/// (PORT_SAVE_DIR kept for tests), dialogs off, output to `log`, no console window on Windows.
pub fn game_command(bin: &Path, ini_dir: &Path, log: &Path) -> Result<Command, String> {
    let err = |e: std::io::Error| format!("cannot write {}: {e}", log.display());
    let out = fs::File::create(log).map_err(err)?;
    let mut cmd = host_command(bin, ini_dir, "--play");
    cmd.stdin(Stdio::null()).stdout(out.try_clone().map_err(err)?).stderr(out).env("PORT_NO_DIALOG", "1");
    Ok(cmd)
}

/// The command that prints gamepads and their presses (port_pad_sdl_watch_run) until its stdin closes.
pub fn pads_command(bin: &Path, ini_dir: &Path) -> Command {
    let mut cmd = host_command(bin, ini_dir, "--pads");
    cmd.stdin(Stdio::piped()).stdout(Stdio::piped()).stderr(Stdio::null());
    cmd
}

fn host_command(bin: &Path, ini_dir: &Path, mode: &str) -> Command {
    let mut cmd = Command::new(bin);
    cmd.arg(mode).current_dir(ini_dir);
    for (k, _) in std::env::vars_os() {
        if k.to_str().is_some_and(|k| k.starts_with("PORT_") && k != "PORT_SAVE_DIR") {
            cmd.env_remove(k);
        }
    }
    #[cfg(windows)]
    std::os::windows::process::CommandExt::creation_flags(&mut cmd, 0x0800_0000); // CREATE_NO_WINDOW
    cmd
}

// ---- reports ------------------------------------------------------------------------------------------------

/// The newest crash or freeze report folder under `<save>/reports/` (port/tools/wasm_host_player.c).
pub fn latest_report(save: &Path) -> Option<PathBuf> {
    let mut v: Vec<PathBuf> = fs::read_dir(save.join("reports")).ok()?.flatten().map(|e| e.path()).filter(|p| p.is_dir()).collect();
    v.sort();
    v.pop()
}
