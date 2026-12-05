//! P105/P146: the launcher's file operations on generated fixtures (no disc data): game.ini, disc checks, plugin
//! import from a folder and a zip, refusals, enable/disable, conflicts, replace and remove.
use cvs2_launcher::*;
use serde_json::json;
use std::fs;
use std::io::Write;
use std::path::{Path, PathBuf};

fn tmp(name: &str) -> PathBuf {
    let d = std::env::temp_dir().join(format!("cvs2-launcher-test-{}-{name}", std::process::id()));
    let _ = fs::remove_dir_all(&d);
    fs::create_dir_all(&d).unwrap();
    d
}

fn manifest(id: &str, kind: &str) -> serde_json::Value {
    let mut m = json!({"format": 1, "game": "SLUS-20246", "id": id, "name": format!("Plugin {id}"), "version": "1.0", "kind": kind, "min_engine": 1});
    match kind {
        "gameplay" => m["gameplay"] = json!({}),
        "render" => m["render"] = json!({"render_scale": 4}),
        _ => {}
    }
    m
}

fn plugin_folder(at: &Path, m: &serde_json::Value) -> PathBuf {
    fs::create_dir_all(at.join("data")).unwrap();
    fs::write(at.join("plugin.json"), m.to_string()).unwrap();
    fs::write(at.join("data/0.bin"), b"x").unwrap();
    at.to_path_buf()
}

fn plugin_zip(path: &Path, m: &serde_json::Value, top: Option<&str>, extra: Option<&str>) {
    let f = fs::File::create(path).unwrap();
    let mut z = zip::ZipWriter::new(f);
    let o = zip::write::SimpleFileOptions::default();
    let pre = top.map(|t| format!("{t}/")).unwrap_or_default();
    z.start_file(format!("{pre}plugin.json"), o).unwrap();
    z.write_all(m.to_string().as_bytes()).unwrap();
    z.start_file(format!("{pre}data/0.bin"), o).unwrap();
    z.write_all(b"x").unwrap();
    if let Some(e) = extra {
        z.start_file(e, o).unwrap();
        z.write_all(b"bad").unwrap();
    }
    z.finish().unwrap();
}

fn install(save: &Path, src: &Path) -> String {
    let s = stage(save, src).unwrap();
    commit_install(save, Path::new(&s.staging)).unwrap()
}

#[test]
fn ini_keeps_other_lines() {
    let d = tmp("ini");
    fs::write(d.join("game.ini"), "# mine\nrender_scale=3\n  disc = /old.iso\nsave=/s\n").unwrap();
    let mut ini = Ini::load(&d);
    assert_eq!(ini.get("disc").as_deref(), Some("/old.iso"));
    ini.set("disc", "/new.iso");
    ini.save().unwrap();
    assert_eq!(fs::read_to_string(d.join("game.ini")).unwrap(), "# mine\nrender_scale=3\ndisc=/new.iso\nsave=/s\n");
    assert_eq!(save_dir(&d), PathBuf::from("/s"));
    let e = tmp("ini-empty");
    assert_eq!(save_dir(&e), e);
    let mut ini = Ini::load(&e);
    ini.set("disc", "/a.iso");
    ini.save().unwrap();
    assert_eq!(fs::read_to_string(e.join("game.ini")).unwrap(), "# Capcom vs. SNK 2 game settings\ndisc=/a.iso\n");
}

#[test]
fn disc_checks() {
    let d = tmp("disc");
    // a fake ISO 9660 image naming the boot file, and one of another game
    let mut iso = vec![0u8; 0x9000];
    iso[0x8001..0x8006].copy_from_slice(b"CD001");
    let mut good = iso.clone();
    good[0x8800..0x880b].copy_from_slice(b"SLUS_202.46");
    fs::write(d.join("good.iso"), &good).unwrap();
    fs::write(d.join("other.iso"), &iso).unwrap();
    fs::write(d.join("junk.iso"), b"hello").unwrap();
    fs::create_dir_all(d.join("folder/PS2")).unwrap();
    fs::create_dir_all(d.join("empty")).unwrap();
    assert!(check_disc(&d.join("good.iso")).is_ok());
    assert!(check_disc(&d.join("folder")).is_ok());
    assert!(check_disc(&d.join("other.iso")).unwrap_err().contains("not Capcom"));
    assert!(check_disc(&d.join("junk.iso")).unwrap_err().contains("not a disc image"));
    assert!(check_disc(&d.join("empty")).unwrap_err().contains("no PS2 folder"));
    assert!(check_disc(&d.join("missing.iso")).is_err());
    assert!(check_disc(Path::new("disc")).unwrap_err().contains("relative"));
    let ini = d.join("ini");
    assert!(set_disc(&ini, &d.join("other.iso")).is_err());
    assert_eq!(get_disc(&ini), None);
    set_disc(&ini, &d.join("good.iso")).unwrap();
    assert_eq!(get_disc(&ini).unwrap(), d.join("good.iso").canonicalize().unwrap().to_string_lossy());
}

#[test]
fn import_toggle_remove() {
    let d = tmp("plugins");
    let save = d.join("save");
    // folder import, zip import (with a Finder-style top folder), zip with plugin.json at the top
    let a = install(&save, &plugin_folder(&d.join("src-a"), &manifest("pack-a", "gameplay")));
    plugin_zip(&d.join("b.cvs2plugin"), &manifest("pack-b", "gameplay"), Some("pack-b-1.0"), None);
    let b = install(&save, &d.join("b.cvs2plugin"));
    plugin_zip(&d.join("c.zip"), &manifest("up4k", "render"), None, None);
    let c = install(&save, &d.join("c.zip"));
    assert_eq!((a.as_str(), b.as_str(), c.as_str()), ("pack-a", "pack-b", "up4k"));
    assert!(plugins_dir(&save).join("pack-b/data/0.bin").is_file());
    assert!(!plugins_dir(&save).join("pack-b/pack-b-1.0").exists());
    let l = list(&save).unwrap();
    assert_eq!(l.iter().map(|p| p.folder.as_str()).collect::<Vec<_>>(), ["pack-a", "pack-b", "up4k"]);
    assert!(l.iter().all(|p| !p.enabled && p.refused.is_empty()));
    assert!(l[2].note.contains("not applied by the native game"));

    // enable both gameplay packs: the first by id wins, the other says so; plugins.json is sorted
    set_enabled(&save, "pack-b", true).unwrap();
    set_enabled(&save, "pack-a", true).unwrap();
    assert_eq!(enabled(&save).unwrap(), ["pack-a", "pack-b"]);
    let v: serde_json::Value = serde_json::from_str(&fs::read_to_string(save.join("plugins.json")).unwrap()).unwrap();
    assert_eq!(v, json!({"format": 1, "enabled": ["pack-a", "pack-b"]}));
    let l = list(&save).unwrap();
    assert!(l[0].note.is_empty());
    assert!(l[1].note.contains("pack-a is first"));
    set_enabled(&save, "pack-b", false).unwrap();
    assert_eq!(enabled(&save).unwrap(), ["pack-a"]);
    assert!(set_enabled(&save, "nope", true).is_err());

    // replace: the staged import names the installed version; the enabled state stays
    let mut m2 = manifest("pack-a", "gameplay");
    m2["version"] = json!("2.0");
    let s = stage(&save, &plugin_folder(&d.join("src-a2"), &m2)).unwrap();
    assert_eq!(s.replaces.as_deref(), Some("1.0"));
    commit_install(&save, Path::new(&s.staging)).unwrap();
    let l = list(&save).unwrap();
    assert_eq!((l[0].version.as_str(), l[0].enabled), ("2.0", true));

    // discard leaves nothing behind
    let s = stage(&save, &d.join("c.zip")).unwrap();
    discard(&save, Path::new(&s.staging));
    assert!(!Path::new(&s.staging).exists());

    // remove deletes the folder and takes it out of plugins.json
    remove(&save, "pack-a").unwrap();
    assert!(!plugins_dir(&save).join("pack-a").exists());
    assert_eq!(enabled(&save).unwrap(), Vec::<String>::new());
    assert!(remove(&save, "pack-a").is_err());
    assert!(remove(&save, "../x").is_err());
    // no staging folders left over
    assert!(fs::read_dir(plugins_dir(&save)).unwrap().flatten().all(|e| !e.file_name().to_string_lossy().starts_with('.')));
}

#[test]
fn refusals() {
    let d = tmp("refuse");
    let save = d.join("save");
    let cases: Vec<(serde_json::Value, &str)> = vec![
        ({ let mut m = manifest("x", "gameplay"); m["game"] = json!("SLUS-20000"); m }, "not a plugin for SLUS-20246"),
        ({ let mut m = manifest("x", "gameplay"); m["format"] = json!(2); m }, "update the game"),
        ({ let mut m = manifest("x", "gameplay"); m["min_engine"] = json!(3); m }, "newer engine"),
        (manifest("Bad Id", "gameplay"), "bad id"),
        ({ let mut m = manifest("x", "gameplay"); m["version"] = json!(""); m }, "missing name or version"),
        ({ let mut m = manifest("x", "gameplay"); m.as_object_mut().unwrap().remove("gameplay"); m }, "without a gameplay object"),
        (manifest("x", "sound"), "unknown kind"),
    ];
    for (i, (m, why)) in cases.iter().enumerate() {
        let src = plugin_folder(&d.join(format!("src{i}")), m);
        let e = stage(&save, &src).unwrap_err();
        assert!(e.contains(why), "case {i}: {e}");
    }
    // a zip escaping its folder, a zip without plugin.json, a file that is not a zip
    plugin_zip(&d.join("evil.zip"), &manifest("evil", "gameplay"), None, Some("../escape.txt"));
    assert!(stage(&save, &d.join("evil.zip")).unwrap_err().contains("unsafe path"));
    assert!(!d.join("save/escape.txt").exists() && !d.join("escape.txt").exists());
    fs::create_dir_all(d.join("nomanifest")).unwrap();
    fs::write(d.join("nomanifest/readme.txt"), "x").unwrap();
    assert!(stage(&save, &d.join("nomanifest")).unwrap_err().contains("no plugin.json"));
    fs::write(d.join("not.zip"), "nope").unwrap();
    assert!(stage(&save, &d.join("not.zip")).unwrap_err().contains("not a plugin folder or zip"));
    // nothing was installed, nothing left staged
    assert!(list(&save).unwrap().is_empty());
    assert_eq!(fs::read_dir(plugins_dir(&save)).unwrap().count(), 0);

    // an installed folder whose id does not match is listed as refused and cannot be turned on in the game
    plugin_folder(&plugins_dir(&save).join("renamed"), &manifest("other", "gameplay"));
    let l = list(&save).unwrap();
    assert!(l[0].refused.contains("does not match its folder"));
    // manifest conflicts are flagged on both sides
    let mut m = manifest("c1", "gameplay");
    m["conflicts"] = json!(["up4k"]);
    install(&save, &plugin_folder(&d.join("c1"), &m));
    install(&save, &plugin_folder(&d.join("u"), &manifest("up4k", "render")));
    set_enabled(&save, "c1", true).unwrap();
    set_enabled(&save, "up4k", true).unwrap();
    let l = list(&save).unwrap();
    assert!(l.iter().find(|p| p.id == "c1").unwrap().note.contains("conflicts with up4k"));
    assert!(l.iter().find(|p| p.id == "up4k").unwrap().note.contains("conflicts with c1"));
    // a broken plugins.json is an error, not an empty list
    fs::write(save.join("plugins.json"), "{").unwrap();
    assert!(list(&save).is_err());
}
