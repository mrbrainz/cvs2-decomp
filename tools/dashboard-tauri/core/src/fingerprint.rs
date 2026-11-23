//! R158: which app sources changed since this binary was built.
//! `app/build.rs` includes this file (`#[path]`) and writes `manifest(repo)` into OUT_DIR; the app hands that text
//! to `control::set_built_sources`, and the pipeline status compares it with the tree on disk on every poll.
//! Std only, so the build script needs no extra dependency. Watched set = what the launcher (R157) rebuilds for:
//! tools/dashboard-tauri sources (*.rs, Cargo.*, tauri.conf.json, helpers/) and docs/matching-dashboard.html.
use std::path::{Path, PathBuf};

const SKIP_DIRS: [&str; 4] = ["target", "gen", "icons", "tests"];

fn watched_file(name: &str, in_helpers: bool) -> bool {
    in_helpers || name.ends_with(".rs") || name.starts_with("Cargo.") || name == "tauri.conf.json"
}

fn walk(dir: &Path, in_helpers: bool, out: &mut Vec<PathBuf>) {
    let Ok(entries) = std::fs::read_dir(dir) else { return };
    for e in entries.flatten() {
        let path = e.path();
        let name = e.file_name().to_string_lossy().into_owned();
        if name.starts_with('.') || name == "__pycache__" {
            continue;
        }
        let Ok(kind) = e.file_type() else { continue };
        if kind.is_dir() {
            if !SKIP_DIRS.contains(&name.as_str()) {
                walk(&path, in_helpers || name == "helpers", out);
            }
        } else if kind.is_file() && watched_file(&name, in_helpers) {
            out.push(path);
        }
    }
}

/// Watched files as repo-relative paths with `/` separators, sorted.
pub fn watched(repo: &Path) -> Vec<String> {
    let mut files = vec![];
    walk(&repo.join("tools/dashboard-tauri"), false, &mut files);
    let page = repo.join("docs/matching-dashboard.html");
    if page.is_file() {
        files.push(page);
    }
    let mut rel: Vec<String> = files
        .iter()
        .filter_map(|p| p.strip_prefix(repo).ok())
        .map(|p| p.components().map(|c| c.as_os_str().to_string_lossy().into_owned()).collect::<Vec<_>>().join("/"))
        .collect();
    rel.sort();
    rel
}

/// FNV-1a 64 over the bytes: a change detector, not a security check.
pub fn hash(bytes: &[u8]) -> u64 {
    bytes.iter().fold(0xcbf2_9ce4_8422_2325u64, |h, b| (h ^ *b as u64).wrapping_mul(0x0100_0000_01b3))
}

/// One `<16 hex hash> <path>` line per watched file.
pub fn manifest(repo: &Path) -> String {
    watched(repo)
        .into_iter()
        .filter_map(|rel| std::fs::read(repo.join(&rel)).ok().map(|b| format!("{:016x} {rel}\n", hash(&b))))
        .collect()
}

/// Watched paths whose content differs from `built` (a `manifest` from build time), plus files added or removed.
pub fn changed(built: &str, repo: &Path) -> Vec<String> {
    let parse = |text: &str| -> std::collections::BTreeMap<String, String> {
        text.lines().filter_map(|l| l.split_once(' ')).map(|(h, p)| (p.to_string(), h.to_string())).collect()
    };
    let (old, now) = (parse(built), parse(&manifest(repo)));
    let mut out: Vec<String> = now.iter().filter(|(p, h)| old.get(*p) != Some(h)).map(|(p, _)| p.clone()).collect();
    out.extend(old.keys().filter(|p| !now.contains_key(*p)).cloned());
    out.sort();
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    fn tree() -> tempdir::Dir {
        let d = tempdir::Dir::new();
        for (rel, text) in [
            ("tools/dashboard-tauri/core/src/lib.rs", "pub mod x;"),
            ("tools/dashboard-tauri/app/tauri.conf.json", "{}"),
            ("tools/dashboard-tauri/Cargo.toml", "[workspace]"),
            ("tools/dashboard-tauri/helpers/control_helper.py", "print()"),
            ("tools/dashboard-tauri/target/debug/x.rs", "ignored"),
            ("tools/dashboard-tauri/core/tests/t.rs", "ignored"),
            ("tools/dashboard-tauri/README.md", "ignored"),
            ("docs/matching-dashboard.html", "<p>"),
        ] {
            let p = d.path().join(rel);
            std::fs::create_dir_all(p.parent().unwrap()).unwrap();
            std::fs::write(p, text).unwrap();
        }
        d
    }

    mod tempdir {
        pub struct Dir(std::path::PathBuf);
        impl Dir {
            pub fn new() -> Dir {
                let p = std::env::temp_dir().join(format!("r158-{}-{:?}", std::process::id(), std::thread::current().id()))
                    .join(format!("{}", std::time::SystemTime::now().duration_since(std::time::UNIX_EPOCH).unwrap().as_nanos()));
                std::fs::create_dir_all(&p).unwrap();
                Dir(p)
            }
            pub fn path(&self) -> &std::path::Path {
                &self.0
            }
        }
        impl Drop for Dir {
            fn drop(&mut self) {
                let _ = std::fs::remove_dir_all(&self.0);
            }
        }
    }

    #[test]
    fn watched_set_matches_the_launcher() {
        let d = tree();
        assert_eq!(
            watched(d.path()),
            [
                "docs/matching-dashboard.html",
                "tools/dashboard-tauri/Cargo.toml",
                "tools/dashboard-tauri/app/tauri.conf.json",
                "tools/dashboard-tauri/core/src/lib.rs",
                "tools/dashboard-tauri/helpers/control_helper.py",
            ]
        );
    }

    #[test]
    fn fresh_build_is_clean_and_edits_additions_removals_are_reported() {
        let d = tree();
        let built = manifest(d.path());
        assert!(changed(&built, d.path()).is_empty());
        std::fs::write(d.path().join("docs/matching-dashboard.html"), "<p>new").unwrap();
        std::fs::write(d.path().join("tools/dashboard-tauri/core/src/new.rs"), "").unwrap();
        std::fs::remove_file(d.path().join("tools/dashboard-tauri/helpers/control_helper.py")).unwrap();
        std::fs::write(d.path().join("tools/dashboard-tauri/README.md"), "not watched").unwrap();
        assert_eq!(
            changed(&built, d.path()),
            ["docs/matching-dashboard.html", "tools/dashboard-tauri/core/src/new.rs", "tools/dashboard-tauri/helpers/control_helper.py"]
        );
        // same content again (a checkout that only touches mtimes): clean
        std::fs::write(d.path().join("docs/matching-dashboard.html"), "<p>").unwrap();
        std::fs::remove_file(d.path().join("tools/dashboard-tauri/core/src/new.rs")).unwrap();
        std::fs::write(d.path().join("tools/dashboard-tauri/helpers/control_helper.py"), "print()").unwrap();
        assert!(changed(&built, d.path()).is_empty());
        // a rebuild records the new tree
        std::fs::write(d.path().join("tools/dashboard-tauri/core/src/lib.rs"), "pub mod y;").unwrap();
        assert!(!changed(&built, d.path()).is_empty());
        assert!(changed(&manifest(d.path()), d.path()).is_empty());
    }
}
