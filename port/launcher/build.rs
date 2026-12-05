//! A flat placeholder window icon is written when icons/ was not generated yet (`cargo tauri icon icon.svg`, run by
//! `make -C port app`), so `cargo test` works on a fresh checkout. icons/ is generated, not committed.
const ICON: [u8; 104] = [137, 80, 78, 71, 13, 10, 26, 10, 0, 0, 0, 13, 73, 72, 68, 82, 0, 0, 0, 32, 0, 0, 0, 32, 8, 6, 0, 0, 0, 115, 122, 122, 244, 0, 0, 0, 47, 73, 68, 65, 84, 120, 156, 237, 206, 33, 1, 0, 0, 8, 3, 48, 98, 32, 144, 244, 175, 8, 49, 110, 38, 230, 87, 61, 123, 73, 37, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 144, 14, 60, 222, 14, 92, 76, 108, 48, 221, 46, 0, 0, 0, 0, 73, 69, 78, 68, 174, 66, 96, 130];

fn main() {
    let path = std::path::Path::new("icons/icon.png");
    if !path.exists() {
        std::fs::create_dir_all("icons").unwrap();
        std::fs::write(path, ICON).unwrap();
    }
    tauri_build::build()
}
