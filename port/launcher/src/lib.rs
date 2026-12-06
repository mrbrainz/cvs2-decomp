//! P105/P146: the launcher's file operations, kept apart from the window so `cargo test` covers them.
//! The game stays the only reader of its settings: this writes game.ini `disc=` (keeping every other line, as the
//! player's ini_set does) and `<save dir>/plugins.json`, and copies plugins into `<save dir>/plugins/<id>/`.
//! The folders are the ones the native player uses (port/tools/wasm_host_player.c find_ini_dir, docs/plugins.md):
//! game.ini in `PORT_SAVE_DIR` or the per-user folder; the save dir is game.ini `save=` or that same folder.
//! Manifest checks follow port/shims/host_gameplay.c apply_manifest (format 1, game, id = folder, name, version,
//! min_engine <= 2); the kinds the native game does not apply yet (render, texture-pack) install but say so.

use serde::Serialize;
use serde_json::Value;
use std::fs;
use std::io::{Read, Write};
use std::path::{Component, Path, PathBuf};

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

// ---- disc ---------------------------------------------------------------------------------------------------

/// Checks a disc path the way the player takes it (an image file, or a folder holding PS2/) and, for an image,
/// that it is an ISO 9660 image of SLUS-20246 (the boot file name in its root directory).
pub fn check_disc(path: &Path) -> Result<(), String> {
    if path.is_relative() {
        // the old recomp player wrote disc= relative to the folder it ran in; the app has no such folder
        return Err(format!("game.ini names the disc as '{}', relative to another player's folder: choose your disc image", path.display()));
    }
    if path.is_dir() {
        return if path.join("PS2").is_dir() {
            Ok(())
        } else {
            Err(format!("{} has no PS2 folder: pick the disc image (.iso) or the folder the disc was copied to", path.display()))
        };
    }
    let mut f = fs::File::open(path).map_err(|e| format!("cannot open {}: {e}", path.display()))?;
    let mut head = vec![0u8; 1 << 20];
    let mut n = 0;
    while n < head.len() {
        match f.read(&mut head[n..]) {
            Ok(0) => break,
            Ok(k) => n += k,
            Err(e) => return Err(format!("cannot read {}: {e}", path.display())),
        }
    }
    head.truncate(n);
    if head.len() < 0x8006 || &head[0x8001..0x8006] != b"CD001" {
        return Err(format!("{} is not a disc image (.iso)", path.display()));
    }
    if !head.windows(11).any(|w| w == b"SLUS_202.46") {
        return Err(format!("{} is not Capcom vs. SNK 2 (SLUS-20246)", path.display()));
    }
    Ok(())
}

pub fn get_disc(ini_dir: &Path) -> Option<String> {
    Ini::load(ini_dir).get("disc").filter(|d| !d.is_empty())
}

pub fn set_disc(ini_dir: &Path, disc: &Path) -> Result<(), String> {
    check_disc(disc)?;
    let disc = disc.canonicalize().map_err(|e| format!("{}: {e}", disc.display()))?;
    let mut ini = Ini::load(ini_dir);
    ini.set("disc", &disc.to_string_lossy());
    ini.save()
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
    /// a note for this setup: not applied by the native game, or not used because another one wins
    pub note: String,
}

fn valid_id(s: &str) -> bool {
    !s.is_empty() && s.len() <= ID_MAX && s.bytes().all(|c| c.is_ascii_lowercase() || c.is_ascii_digit() || b"-_.".contains(&c))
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
        "render" if !m.get("render").is_some_and(Value::is_object) => Err("render plugin without a render object".into()),
        "gameplay" | "render" | "texture-pack" => Ok(()),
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
            note: if refused.is_empty() && kind != "gameplay" { "not applied by the native game yet".into() } else { String::new() },
            kind,
            refused,
            folder,
        });
    }
    out.sort_by(|a, b| a.folder.cmp(&b.folder));
    // the game applies the first accepted, enabled gameplay plugin by id; manifest conflicts are flagged both ways
    let mut winner: Option<String> = None;
    for p in out.iter_mut().filter(|p| p.enabled && p.refused.is_empty() && p.kind == "gameplay") {
        match &winner {
            None => winner = Some(p.id.clone()),
            Some(w) => p.note = format!("not used: only one gameplay plugin applies ({w} is first)"),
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
    let root = plugins_dir(save);
    fs::create_dir_all(&root).map_err(|e| format!("cannot make {}: {e}", root.display()))?;
    let staging = (0..1000).map(|n| root.join(format!(".staging-{n}"))).find(|p| !p.exists()).ok_or("too many staging folders")?;
    let r = (|| {
        if src.is_dir() {
            copy_tree(src, &staging)?;
        } else {
            unzip(src, &staging)?;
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

fn copy_tree(from: &Path, to: &Path) -> Result<(), String> {
    fs::create_dir_all(to).map_err(|e| e.to_string())?;
    for e in fs::read_dir(from).map_err(|e| format!("cannot read {}: {e}", from.display()))?.flatten() {
        let t = e.file_type().map_err(|e| e.to_string())?;
        let dest = to.join(e.file_name());
        if t.is_dir() {
            copy_tree(&e.path(), &dest)?;
        } else if t.is_file() {
            fs::copy(e.path(), &dest).map_err(|err| format!("cannot copy {}: {err}", e.path().display()))?;
        } // links are skipped: a plugin is plain files
    }
    Ok(())
}

fn unzip(zip_path: &Path, to: &Path) -> Result<(), String> {
    let f = fs::File::open(zip_path).map_err(|e| format!("cannot open {}: {e}", zip_path.display()))?;
    let mut z = zip::ZipArchive::new(f).map_err(|_| format!("{} is not a plugin folder or zip", zip_path.display()))?;
    fs::create_dir_all(to).map_err(|e| e.to_string())?;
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
            let mut out = fs::File::create(&dest).map_err(|e| e.to_string())?;
            std::io::copy(&mut e, &mut out).map_err(|err| format!("cannot unpack {}: {err}", rel.display()))?;
        }
    }
    Ok(())
}

// ---- reports ------------------------------------------------------------------------------------------------

/// The newest crash or freeze report folder under `<save>/reports/` (port/tools/wasm_host_player.c).
pub fn latest_report(save: &Path) -> Option<PathBuf> {
    let mut v: Vec<PathBuf> = fs::read_dir(save.join("reports")).ok()?.flatten().map(|e| e.path()).filter(|p| p.is_dir()).collect();
    v.sort();
    v.pop()
}
