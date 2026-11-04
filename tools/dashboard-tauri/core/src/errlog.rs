//! Dashboard message log (R154): every refused or failed action is appended to
//! `try/matching/dashboard-errors.jsonl` and served newest-first at `GET /api/pipeline/errors`,
//! so a refusal is visible in the page's Messages list and survives a restart.
use serde_json::{json, Value};
use std::io::Write;
use std::path::{Path, PathBuf};
use std::sync::Mutex;

pub const FILE: &str = "try/matching/dashboard-errors.jsonl";
const MAX_BYTES: u64 = 512 * 1024;
const KEEP_LINES: usize = 300;
static LOCK: Mutex<()> = Mutex::new(());

fn path(root: &Path) -> PathBuf {
    root.join(FILE)
}

/// Append one entry. Never fails the caller: a log that cannot be written is silently skipped.
pub fn record(root: &Path, source: &str, status: Option<u16>, message: &str) {
    let _g = LOCK.lock().unwrap_or_else(|e| e.into_inner());
    let p = path(root);
    let Some(dir) = p.parent() else { return };
    let _ = std::fs::create_dir_all(dir);
    if std::fs::metadata(&p).map_or(false, |m| m.len() > MAX_BYTES) {
        if let Ok(text) = std::fs::read_to_string(&p) {
            let lines: Vec<&str> = text.lines().collect();
            let keep = lines[lines.len().saturating_sub(KEEP_LINES)..].join("\n") + "\n";
            let _ = std::fs::write(&p, keep);
        }
    }
    // the page previews a plan on every form change: an identical repeat of the last entry is not logged again
    let last = std::fs::read_to_string(&p).ok().and_then(|t| t.lines().last().and_then(|l| serde_json::from_str::<Value>(l).ok()));
    let message: String = message.chars().take(1000).collect();
    if last.map_or(false, |l| l["source"] == source && l["status"] == json!(status) && l["message"] == message.as_str()) {
        return;
    }
    let entry = json!({
        "time": chrono::Utc::now().to_rfc3339_opts(chrono::SecondsFormat::Secs, true),
        "source": source, "status": status, "message": message,
    });
    if let Ok(mut f) = std::fs::OpenOptions::new().create(true).append(true).open(&p) {
        let _ = writeln!(f, "{entry}");
    }
}

/// Newest first, at most `n`.
pub fn recent(root: &Path, n: usize) -> Vec<Value> {
    let text = std::fs::read_to_string(path(root)).unwrap_or_default();
    text.lines().rev().filter_map(|l| serde_json::from_str::<Value>(l).ok()).take(n).collect()
}
