//! D60: hitbox viewer routes on a synthetic checkout (no disc bytes): page, viewer data, sprite PNGs via /gallery/orig/.
use cvs2_dashboard_core::server::{handle, Mode, HITBOX_DATA};
use std::path::PathBuf;

fn checkout(name: &str, with_data: bool) -> PathBuf {
    let d = std::env::temp_dir().join(format!("cvs2-d60-{}-{name}", std::process::id()));
    let _ = std::fs::remove_dir_all(&d);
    std::fs::create_dir_all(d.join("docs")).unwrap();
    std::fs::write(d.join("docs/hitbox-viewer.html"), "<!doctype html>hitbox").unwrap();
    std::fs::create_dir_all(d.join("assets/ss/349/frames")).unwrap();
    std::fs::write(d.join("assets/ss/349/frames/0128.png"), b"\x89PNG\r\n\x1a\n").unwrap();
    if with_data {
        std::fs::create_dir_all(d.join("assets/fd")).unwrap();
        std::fs::write(d.join(HITBOX_DATA), r#"{"meta":{},"characters":[]}"#).unwrap();
    }
    d
}

#[test]
fn page_data_and_sprites() {
    let d = checkout("routes", true);
    let m = Mode::Cvs2(d.clone());
    let page = handle(&m, "GET", "/hitbox/");
    assert_eq!((page.status, page.content_type), (200, "text/html; charset=utf-8"));
    assert_eq!(page.body, b"<!doctype html>hitbox");
    assert_eq!(handle(&m, "GET", "/hitbox").location, Some("/hitbox/"));
    let data = handle(&m, "GET", "/hitbox/data.json");
    assert_eq!((data.status, data.content_type), (200, "application/json; charset=utf-8"));
    let v: serde_json::Value = serde_json::from_slice(&data.body).unwrap();
    assert_eq!(v["characters"], serde_json::json!([]));
    let spr = handle(&m, "GET", "/gallery/orig/ss/349/frames/0128.png");
    assert_eq!((spr.status, spr.content_type), (200, "image/png"));
    assert_eq!(handle(&m, "GET", "/hitbox/../assets/fd/viewer.json").status, 404);
    let _ = std::fs::remove_dir_all(&d);
}

#[test]
fn missing_data_is_404() {
    let d = checkout("nodata", false);
    let m = Mode::Cvs2(d.clone());
    assert_eq!(handle(&m, "GET", "/hitbox/").status, 200);
    assert_eq!(handle(&m, "GET", "/hitbox/data.json").status, 404);
    let _ = std::fs::remove_dir_all(&d);
}
