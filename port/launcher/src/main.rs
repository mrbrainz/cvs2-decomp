//! P105/P146: the launcher window (the front of CvS2.app; with the game in one folder on Windows and Linux). It picks the disc, installs, removes, enables and disables plugins
//! (file operations in lib.rs), and starts the native game (`cvs2-game` next to this executable, or
//! `CVS2_GAME_BIN`) as the player: `--play`, the PORT_* environment cleared (PORT_SAVE_DIR kept for tests),
//! working directory the game.ini folder, dialogs off (the launcher shows the outcome). The game's output goes to
//! `<save dir>/last-run.log`. The launcher hides while the game runs and comes back when it exits.
//! CVS2_LAUNCHER_PLAY=1 presses Play two seconds after the start (tests of the start itself, such as keyboard focus).
#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

use cvs2_launcher as core;
use serde::Serialize;
use std::io::{BufRead, BufReader, Write};
use std::path::{Path, PathBuf};
use std::process::{Child, Command};
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::Mutex;
use tauri::{AppHandle, DragDropEvent, Emitter, Manager, WindowEvent};
use tauri_plugin_dialog::{DialogExt, MessageDialogButtons, MessageDialogKind};

static RUNNING: AtomicBool = AtomicBool::new(false);
static IMPORTING: AtomicBool = AtomicBool::new(false);

/// `import-progress`: the import of `name` is `percent` done (None: not known yet).
#[derive(Serialize, Clone)]
struct Progress {
    name: String,
    percent: Option<u64>,
}

/// Stages one plugin at a time, telling the window how far it is.
fn import(app: &AppHandle, src: &Path) -> Result<core::Staged, String> {
    if IMPORTING.swap(true, Ordering::SeqCst) {
        return Err("Another plugin is still being imported.".into());
    }
    struct Done;
    impl Drop for Done {
        fn drop(&mut self) {
            IMPORTING.store(false, Ordering::SeqCst);
        }
    }
    let _done = Done;
    let name: String = src.file_name().unwrap_or(src.as_os_str()).to_string_lossy().into();
    let tell = |percent| {
        let _ = app.emit("import-progress", Progress { name: name.clone(), percent });
    };
    tell(None);
    let mut last = None;
    core::stage_with(&dirs().1, src, &mut |done, total| {
        let percent = done.saturating_mul(100).checked_div(total).map(|p| p.min(100));
        if percent != last {
            last = percent;
            tell(percent);
        }
    })
}

#[derive(Serialize)]
struct State {
    ini_dir: String,
    save_dir: String,
    disc: Option<String>,
    disc_error: String,
    plugins: Vec<core::Plugin>,
    plugins_error: String,
    game: Option<String>,
    running: bool,
    keys: Vec<core::Binding>,
    pads: Vec<core::Binding>,
    input: String,
    rumble: [u32; 2],
}

fn game_bin() -> Option<PathBuf> {
    if let Ok(b) = std::env::var("CVS2_GAME_BIN") {
        return Some(PathBuf::from(b)).filter(|p| p.is_file());
    }
    let exe = std::env::current_exe().ok()?;
    Some(exe.parent()?.join(core::game_name())).filter(|p| p.is_file())
}

fn dirs() -> (PathBuf, PathBuf) {
    let ini = core::ini_dir();
    let save = core::save_dir(&ini);
    (ini, save)
}

#[tauri::command]
fn state() -> State {
    let (ini, save) = dirs();
    let disc = core::get_disc(&ini);
    let disc_error = match &disc {
        None => "No disc chosen yet.".into(),
        Some(d) => core::check_disc(Path::new(d)).err().unwrap_or_default(),
    };
    let (plugins, plugins_error) = match core::list(&save) {
        Ok(p) => (p, String::new()),
        Err(e) => (vec![], e),
    };
    let settings = core::Ini::load(&ini);
    State {
        keys: core::get_bindings(&settings, core::Device::Key),
        pads: core::get_bindings(&settings, core::Device::Pad),
        input: settings.get("input").unwrap_or_default(),
        rumble: core::get_rumble(&settings),
        ini_dir: ini.to_string_lossy().into(),
        save_dir: save.to_string_lossy().into(),
        disc,
        disc_error,
        plugins,
        plugins_error,
        game: game_bin().map(|p| p.to_string_lossy().into()),
        running: RUNNING.load(Ordering::SeqCst),
    }
}

/// Opens a file picker for the disc image (`folder`: a picker for an extracted disc folder) and saves it.
#[tauri::command]
async fn pick_disc(app: AppHandle, folder: bool) -> Result<bool, String> {
    let d = app.dialog().file().set_title("Choose your Capcom vs. SNK 2 disc (SLUS-20246)");
    let picked = if folder { d.blocking_pick_folder() } else { d.add_filter("Disc image", &["iso", "ISO"]).blocking_pick_file() };
    let Some(p) = picked else { return Ok(false) };
    let p = p.into_path().map_err(|e| e.to_string())?;
    core::set_disc(&core::ini_dir(), &p)?;
    Ok(true)
}

/// A picker for a plugin (.cvs2plugin / .zip, or a folder), then the staged result for the confirm step.
#[tauri::command]
async fn pick_plugin(app: AppHandle, folder: bool) -> Result<Option<core::Staged>, String> {
    let d = app.dialog().file().set_title("Choose a plugin");
    let picked = if folder { d.blocking_pick_folder() } else { d.add_filter("Plugin", &["cvs2plugin", "zip"]).blocking_pick_file() };
    let Some(p) = picked else { return Ok(None) };
    let p = p.into_path().map_err(|e| e.to_string())?;
    import(&app, &p).map(Some)
}

// (async): off the main thread, which draws the window; a texture pack is close to 1 GB.
#[tauri::command(async)]
fn stage_plugin(app: AppHandle, path: String) -> Result<core::Staged, String> {
    import(&app, Path::new(&path))
}

#[tauri::command(async)]
fn install_plugin(staging: String, enable: bool) -> Result<String, String> {
    let save = dirs().1;
    let id = core::commit_install(&save, Path::new(&staging))?;
    if enable {
        core::set_enabled(&save, &id, true)?;
    }
    Ok(id)
}

#[tauri::command(async)]
fn discard_plugin(staging: String) {
    core::discard(&dirs().1, Path::new(&staging));
}

#[tauri::command]
fn set_enabled(id: String, on: bool) -> Result<(), String> {
    core::set_enabled(&dirs().1, &id, on)
}

#[tauri::command]
async fn remove_plugin(app: AppHandle, id: String, name: String) -> Result<bool, String> {
    let yes = app
        .dialog()
        .message(format!("Remove {name}? Its folder is deleted; import it again to get it back."))
        .title("Remove plugin")
        .kind(MessageDialogKind::Warning)
        .buttons(MessageDialogButtons::OkCancelCustom("Remove".into(), "Cancel".into()))
        .blocking_show();
    if !yes {
        return Ok(false);
    }
    core::remove(&dirs().1, &id)?;
    Ok(true)
}

/// The game writes game.ini when it exits, from what it read at its start: no changes while it runs.
fn not_running() -> Result<(), String> {
    if RUNNING.load(Ordering::SeqCst) { Err("Close the game before changing its controls.".into()) } else { Ok(()) }
}

/// `player` 0 or 1; `input` an SDL key or gamepad input name, None for none.
#[tauri::command]
fn set_binding(device: core::Device, player: usize, action: String, input: Option<String>) -> Result<(), String> {
    not_running()?;
    core::set_binding(&core::ini_dir(), device, player, &action, input.as_deref())
}

#[tauri::command]
fn reset_bindings(device: core::Device) -> Result<(), String> {
    not_running()?;
    core::reset_bindings(&core::ini_dir(), device)
}

/// `player` 0 or 1; `percent` 0..100 (P230).
#[tauri::command]
fn set_rumble(player: usize, percent: u32) -> Result<(), String> {
    not_running()?;
    core::set_rumble(&core::ini_dir(), player, percent)
}

/// Shakes `player`'s (0, 1) gamepad for half a second at `percent` (the gamepad page's Test buttons), through the
/// running `cvs2-game --pads`, which seats the gamepads as the game does and answers with a `rumbled` pad event.
#[tauri::command]
fn test_rumble(player: usize, percent: u32) -> Result<(), String> {
    if player > 1 {
        return Err("no such player".into());
    }
    let mut pads = PADS.lock().unwrap();
    let stdin = pads.as_mut().and_then(|c| c.stdin.as_mut()).ok_or("The gamepads are not being read: open the Gamepad page")?;
    writeln!(stdin, "rumble {} {}", player + 1, percent.min(100)).and_then(|_| stdin.flush()).map_err(|e| format!("cannot reach the gamepads: {e}"))
}

/// The running `cvs2-game --pads`; it ends by itself if the launcher dies, as its stdin closes.
static PADS: Mutex<Option<Child>> = Mutex::new(None);

fn stop_pads() {
    if let Some(mut c) = PADS.lock().unwrap().take() {
        let _ = c.kill();
        let _ = c.wait();
    }
}

/// Reads the gamepads while the gamepad page shows: each line goes to the window as a `pad` event. The game reads them
/// rather than the page, so every input has the name the game gives it, on every system and for every gamepad.
#[tauri::command]
fn watch_pads(app: AppHandle, on: bool) -> Result<(), String> {
    stop_pads();
    if !on || RUNNING.load(Ordering::SeqCst) {
        return Ok(());
    }
    let bin = game_bin().ok_or("The game is missing: cvs2-game must be next to the launcher")?;
    let ini = core::ini_dir();
    std::fs::create_dir_all(&ini).map_err(|e| e.to_string())?;
    let mut child = core::pads_command(&bin, &ini).spawn().map_err(|e| format!("cannot read gamepads: {e}"))?;
    let out = child.stdout.take().unwrap();
    *PADS.lock().unwrap() = Some(child);
    std::thread::spawn(move || {
        for line in BufReader::new(out).lines().map_while(Result::ok) {
            let _ = app.emit("pad", line.split('\t').map(str::to_string).collect::<Vec<_>>());
        }
    });
    Ok(())
}

/// Shows a folder in Finder (Explorer, the file manager): "save" or "report" (the newest report).
#[tauri::command]
fn reveal(which: String) -> Result<(), String> {
    let save = dirs().1;
    let path = match which.as_str() {
        "report" => core::latest_report(&save).ok_or("no reports")?,
        "plugins" => core::plugins_dir(&save),
        _ => save,
    };
    std::fs::create_dir_all(&path).map_err(|e| e.to_string())?;
    let path: PathBuf = path.components().collect(); // Explorer needs its own separators
    let opener = if cfg!(target_os = "macos") { "open" } else if cfg!(windows) { "explorer" } else { "xdg-open" };
    Command::new(opener).arg(&path).spawn().map_err(|e| e.to_string())?;
    Ok(())
}

#[derive(Serialize, Clone)]
struct Exit {
    code: Option<i32>,
    message: String,
    report: Option<String>,
}

/// The last `[host]` lines of the run's log: the player's own error messages.
fn host_message(log: &Path) -> String {
    let text = std::fs::read_to_string(log).unwrap_or_default();
    let lines: Vec<&str> = text.lines().filter(|l| l.starts_with("[host]") && !l.starts_with("[host] player:")).collect();
    lines.iter().rev().take(3).rev().map(|l| l.trim_start_matches("[host] ")).collect::<Vec<_>>().join("\n")
}

#[tauri::command]
fn play(app: AppHandle) -> Result<(), String> {
    let bin = game_bin().ok_or("The game is missing: cvs2-game must be next to the launcher")?;
    let (ini, save) = dirs();
    let disc = core::get_disc(&ini).ok_or("Choose your disc first.")?;
    core::check_disc(Path::new(&disc))?;
    if RUNNING.swap(true, Ordering::SeqCst) {
        return Err("The game is already running.".into());
    }
    stop_pads();
    std::fs::create_dir_all(&save).map_err(|e| e.to_string())?;
    let log = save.join("last-run.log");
    let mut cmd = core::game_command(&bin, &ini, &log)?;
    let before = core::latest_report(&save);
    let mut child = cmd.spawn().map_err(|e| {
        RUNNING.store(false, Ordering::SeqCst);
        format!("cannot start the game: {e}")
    })?;
    if let Some(w) = app.get_webview_window("main") {
        let _ = w.hide();
    }
    std::thread::spawn(move || {
        let status = child.wait();
        RUNNING.store(false, Ordering::SeqCst);
        let code = status.as_ref().ok().and_then(|s| s.code());
        let report = core::latest_report(&save).filter(|r| Some(r) != before.as_ref());
        let message = match (code, &report) {
            (Some(0), None) => String::new(),
            (_, Some(r)) => {
                let kind = r.file_name().and_then(|n| n.to_str()).and_then(|n| n.rsplit('-').next()).unwrap_or("error").to_string();
                format!("The game stopped ({kind}). A report was written to {}.", r.display())
            }
            (Some(2), None) => host_message(&log),
            _ => format!("The game stopped unexpectedly (exit {}). Its output is in {}.", code.map_or("signal".into(), |c| c.to_string()), log.display()),
        };
        let _ = app.emit("game-exit", Exit { code, message, report: report.map(|r| r.to_string_lossy().into()) });
        if let Some(w) = app.get_webview_window("main") {
            let _ = w.show();
            let _ = w.set_focus();
        }
    });
    Ok(())
}

fn main() {
    tauri::Builder::default()
        .plugin(tauri_plugin_dialog::init())
        .setup(|app| {
            if std::env::var("CVS2_LAUNCHER_PLAY").is_ok() {
                // tests: press Play once the launcher is up
                let app = app.handle().clone();
                std::thread::spawn(move || {
                    std::thread::sleep(std::time::Duration::from_secs(2));
                    if let Err(e) = play(app) {
                        eprintln!("[launcher] {e}");
                    }
                });
            }
            Ok(())
        })
        .on_window_event(|w, e| {
            if let WindowEvent::DragDrop(DragDropEvent::Drop { paths, .. }) = e {
                let paths: Vec<String> = paths.iter().map(|p| p.to_string_lossy().into()).collect();
                let _ = w.emit("dropped", paths);
            }
        })
        .invoke_handler(tauri::generate_handler![
            state,
            pick_disc,
            pick_plugin,
            stage_plugin,
            install_plugin,
            discard_plugin,
            set_enabled,
            remove_plugin,
            set_binding,
            reset_bindings,
            set_rumble,
            test_rumble,
            watch_pads,
            reveal,
            play
        ])
        .run(tauri::generate_context!())
        .expect("launcher failed to start");
}
