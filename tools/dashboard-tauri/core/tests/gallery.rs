//! P127: HD art gallery index, checks, path limits and routes on synthetic PNGs (no disc bytes).
use cvs2_dashboard_core::gallery;
use cvs2_dashboard_core::server::{handle, Mode};
use std::path::{Path, PathBuf};

fn png(path: &Path, w: u32, h: u32, ctype: u8, depth: u8) {
    std::fs::create_dir_all(path.parent().unwrap()).unwrap();
    let mut b = b"\x89PNG\r\n\x1a\n\0\0\0\x0dIHDR".to_vec();
    b.extend(w.to_be_bytes());
    b.extend(h.to_be_bytes());
    b.extend([depth, ctype, 0, 0, 0, 0, 0, 0, 0]);
    std::fs::write(path, b).unwrap();
}

fn checkout(name: &str) -> PathBuf {
    let d = std::env::temp_dir().join(format!("cvs2-p127-{}-{name}", std::process::id()));
    let _ = std::fs::remove_dir_all(&d);
    let a = d.join("assets");
    png(&a.join("tex/afs02_010_m20_0.png"), 64, 32, 6, 8);
    png(&a.join("tex/afs02_010_m20_1.png"), 16, 16, 6, 8);
    png(&a.join("ss/433/chars/0000_16x8.png"), 16, 8, 6, 8);
    png(&a.join("ss/433/chars/0001_8x8.png"), 8, 8, 6, 8);
    std::fs::create_dir_all(d.join("docs")).unwrap();
    std::fs::write(d.join("docs/hd-gallery.html"), "<!doctype html>gallery").unwrap();
    d
}

fn hd(d: &Path) -> PathBuf {
    d.join(gallery::HD_DIR)
}

#[test]
fn index_groups_progress_and_checks() {
    let d = checkout("index");
    png(&hd(&d).join("tex/afs02_010_m20_0.png"), 128, 64, 6, 8); // 2x, expected 4x
    png(&hd(&d).join("tex/afs02_010_m20_1.png"), 64, 48, 6, 8); // not uniform
    png(&hd(&d).join("ss/433/chars/0000_16x8.png"), 64, 32, 6, 8); // RGBA sprite char
    png(&hd(&d).join("ss/433/chars/0001_8x8.png"), 32, 32, 3, 4); // good
    png(&hd(&d).join("tex/typo.png"), 4, 4, 6, 8);
    let ix = gallery::build_index(&d.join("assets"), &hd(&d), 4);
    assert_eq!((ix["total"].as_u64(), ix["done"].as_u64(), ix["issues"].as_u64()), (Some(4), Some(4), Some(3)));
    assert_eq!(ix["orphans"], serde_json::json!(["tex/typo.png"]));
    let issue = |k: &str| ix["items"].as_array().unwrap().iter().find(|i| i["key"] == k).unwrap()["issues"].clone();
    assert!(issue("tex/afs02_010_m20_0.png")[0].as_str().unwrap().contains("expected 4x"));
    assert!(issue("tex/afs02_010_m20_1.png")[0].as_str().unwrap().contains("not an integer multiple"));
    assert!(issue("ss/433/chars/0000_16x8.png")[0].as_str().unwrap().contains("must be indexed"));
    assert_eq!(issue("ss/433/chars/0001_8x8.png"), serde_json::json!([]));
    let groups: Vec<(String, u64)> =
        ix["groups"].as_array().unwrap().iter().map(|g| (g["group"].as_str().unwrap().into(), g["total"].as_u64().unwrap())).collect();
    assert_eq!(groups, vec![("ss/433".into(), 2), ("tex/afs02_010".into(), 2)]);
    assert_eq!(gallery::build_index(&d.join("assets"), &hd(&d), 0)["items"][0]["issues"], serde_json::json!([]));
    let items = ix["items"].as_array().unwrap();
    assert_eq!(gallery::filter(items, "ss/433", "issues").len(), 1);
    assert_eq!(gallery::filter(items, "", "missing").len(), 0);
}

#[test]
fn unreadable_upscale_is_flagged() {
    assert_eq!(gallery::check("texture", Some((8, 8)), None, 4), vec!["not a readable PNG".to_string()]);
    assert!(gallery::check("sprite char", Some((8, 8)), Some(gallery::PngInfo { w: 32, h: 32, depth: 8, ctype: 3 }), 4)[0].contains("4-bit"));
}

#[test]
fn paths_stay_inside_their_root() {
    let d = checkout("paths");
    let a = d.join("assets");
    assert!(gallery::safe_path(&a, "tex/afs02_010_m20_0.png").is_some());
    for bad in ["../docs/hd-gallery.html", "tex/../../docs/hd-gallery.html", "/etc/hosts", "tex//afs02_010_m20_0.png", "tex/missing.png", "tex", ""] {
        assert!(gallery::safe_path(&a, bad).is_none(), "{bad}");
    }
}

#[test]
fn routes_serve_page_index_and_images() {
    let d = checkout("routes");
    png(&hd(&d).join("ss/433/chars/0001_8x8.png"), 32, 32, 3, 4);
    let m = Mode::Cvs2(d.clone());
    let page = handle(&m, "GET", "/gallery/");
    assert_eq!((page.status, page.content_type), (200, "text/html; charset=utf-8"));
    assert_eq!(handle(&m, "GET", "/gallery").location, Some("/gallery/"));
    let g: serde_json::Value = serde_json::from_slice(&handle(&m, "GET", "/api/gallery/groups?refresh=1").body).unwrap();
    assert_eq!((g["total"].as_u64(), g["done"].as_u64()), (Some(4), Some(1)));
    assert!(g.get("items").is_none());
    let it: serde_json::Value = serde_json::from_slice(&handle(&m, "GET", "/api/gallery/items?group=ss%2F433&state=done").body).unwrap();
    assert_eq!(it["count"], 1);
    let img = handle(&m, "GET", "/gallery/hd/ss/433/chars/0001_8x8.png?t=1");
    assert_eq!((img.status, img.content_type), (200, "image/png"));
    assert_eq!(handle(&m, "GET", "/gallery/orig/tex/afs02_010_m20_0.png").status, 200);
    assert_eq!(handle(&m, "GET", "/gallery/orig/..%2Fdocs%2Fhd-gallery.html").status, 404);
    assert_eq!(handle(&m, "GET", "/gallery/hd/../../docs/hd-gallery.html").status, 404);
}

#[test]
fn pilot_drafts_are_separate_from_pack_progress_and_path_limited() {
    let d = checkout("pilots");
    let pilot = d.join(gallery::PILOT_DIR);
    png(&pilot.join("source_sheets/sheet.png"), 256, 256, 6, 8);
    png(&pilot.join("generated/draft.png"), 1024, 1024, 6, 8);
    std::fs::write(pilot.join("gallery.json"), r#"[
        {"label":"test draft","source":"source_sheets/sheet.png","result":"generated/draft.png","note":"preview only"},
        {"label":"escape","source":"../tex/afs02_010_m20_0.png","result":"generated/draft.png"}
    ]"#).unwrap();
    let m = Mode::Cvs2(d.clone());
    let list: serde_json::Value = serde_json::from_slice(&handle(&m, "GET", "/api/gallery/pilots").body).unwrap();
    assert_eq!(list["count"], 1);
    assert_eq!(list["items"][0]["label"], "test draft");
    assert_eq!(list["items"][0]["hd"], serde_json::json!([1024, 1024]));
    let groups: serde_json::Value = serde_json::from_slice(&handle(&m, "GET", "/api/gallery/groups?refresh=1").body).unwrap();
    assert_eq!(groups["done"], 0);
    assert_eq!(handle(&m, "GET", "/gallery/pilot/generated/draft.png").status, 200);
    assert_eq!(handle(&m, "GET", "/gallery/pilot/..%2Ftex%2Fafs02_010_m20_0.png").status, 404);
}
