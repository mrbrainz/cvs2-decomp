//! The placeholder window icon is generated here (a flat 32x32 PNG) so no binary is committed;
//! replace it with real artwork in R151 packaging.
#[path = "../core/src/fingerprint.rs"]
#[allow(dead_code)]
mod fingerprint;

const ICON: [u8; 104] = [137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82, 0, 0, 0, 32, 0, 0, 0, 32, 8, 6, 0, 0, 0, 115, 122, 122, 244, 0, 0, 0, 47, 73, 68, 65, 84, 120, 156, 237, 206, 33, 1, 0, 0, 8, 3, 48, 98, 32, 144, 244, 175, 8, 49, 110, 38, 230, 87, 61, 123, 73, 37, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 144, 14, 60, 222, 14, 92, 76, 108, 48, 221, 46, 0, 0, 0, 0, 73, 69, 78, 68, 174, 66, 96, 130];

fn main() {
    let dir = std::path::Path::new("icons");
    let path = dir.join("icon.png");
    if !path.exists() {
        std::fs::create_dir_all(dir).unwrap();
        std::fs::write(&path, ICON).unwrap();
    }
    // R158: record the sources this binary is built from; the running app compares them with the tree on disk.
    let manifest_dir = std::path::PathBuf::from(std::env::var("CARGO_MANIFEST_DIR").unwrap());
    let repo = manifest_dir.join("../../..").canonicalize().unwrap();
    let manifest = fingerprint::manifest(&repo);
    let out = std::path::PathBuf::from(std::env::var("OUT_DIR").unwrap());
    std::fs::write(out.join("built_sources.txt"), &manifest).unwrap();
    // Explicit rerun-if-changed replaces cargo's package scan, so list the app package too (it is in the manifest).
    for line in manifest.lines() {
        if let Some((_, rel)) = line.split_once(' ') {
            println!("cargo:rerun-if-changed={}", repo.join(rel).display());
        }
    }
    for dir in ["tools/dashboard-tauri/app/src", "tools/dashboard-tauri/core/src", "tools/dashboard-tauri/helpers"] {
        println!("cargo:rerun-if-changed={}", repo.join(dir).display());  // new files
    }
    tauri_build::build()
}
