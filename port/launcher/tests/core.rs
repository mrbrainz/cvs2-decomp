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
        "texture-pack" => m["texture_pack"] = json!({"scale": 4}),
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

#[test]
fn import_reports_progress() {
    let d = tmp("progress");
    let m = manifest("p", "texture-pack");
    plugin_zip(&d.join("p.zip"), &m, None, None);
    for src in [d.join("p.zip"), plugin_folder(&d.join("p"), &m)] {
        let mut seen = vec![];
        stage_with(&d.join("save"), &src, &mut |done, total| seen.push((done, total))).unwrap();
        let all = m.to_string().len() as u64 + 1; // plugin.json and the one-byte data file
        assert!(seen.windows(2).all(|w| w[0].0 < w[1].0), "{seen:?}");
        assert_eq!(seen.last(), Some(&(all, all)));
    }
    let _ = fs::remove_dir_all(&d);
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

/// A small ISO 9660 image (as port/tests/test_host_iso.c builds one): root at sector 18 with PS2/ (sector 19) and,
/// when `slus`, SLUS_202.46 (sector 22, the bytes `elf`); PS2/ holds AFS00.AFS .. AFS0{n-1}.AFS.
fn iso(slus: bool, elf: &[u8], n_afs: usize) -> Vec<u8> {
    const SEC: usize = 2048;
    let mut img = vec![0u8; 32 * SEC];
    let rec = |img: &mut Vec<u8>, sec: usize, at: usize, name: &[u8], lba: u32, size: u32, dir: bool| -> usize {
        let len = 33 + name.len() + ((33 + name.len()) & 1);
        let r = &mut img[sec * SEC + at..sec * SEC + at + len];
        r[0] = len as u8;
        r[2..6].copy_from_slice(&lba.to_le_bytes());
        r[6..10].copy_from_slice(&lba.to_be_bytes());
        r[10..14].copy_from_slice(&size.to_le_bytes());
        r[14..18].copy_from_slice(&size.to_be_bytes());
        r[25] = if dir { 2 } else { 0 };
        r[32] = name.len() as u8;
        r[33..33 + name.len()].copy_from_slice(name);
        len
    };
    img[16 * SEC] = 1;
    img[16 * SEC + 1..16 * SEC + 6].copy_from_slice(b"CD001");
    rec(&mut img, 16, 156, b"\0", 18, SEC as u32, true);
    let mut at = rec(&mut img, 18, 0, b"\0", 18, SEC as u32, true);
    at += rec(&mut img, 18, at, b"\x01", 18, SEC as u32, true);
    at += rec(&mut img, 18, at, b"PS2", 19, SEC as u32, true);
    if slus {
        rec(&mut img, 18, at, b"SLUS_202.46;1", 22, elf.len() as u32, false);
        img[22 * SEC..22 * SEC + elf.len()].copy_from_slice(elf);
    }
    let mut at = rec(&mut img, 19, 0, b"\0", 19, SEC as u32, true);
    at += rec(&mut img, 19, at, b"\x01", 18, SEC as u32, true);
    for i in 0..n_afs {
        at += rec(&mut img, 19, at, format!("AFS0{i}.AFS;1").as_bytes(), 26, 16, false);
    }
    img
}

#[test]
fn sha256_vectors() {
    assert_eq!(sha256_hex(b"abc"), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    assert_eq!(sha256_hex(b""), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    assert_eq!(
        sha256_hex(b"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"),
        "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"
    );
}

#[test]
fn disc_checks() {
    // P206: the player's rule (port/shims/host_disc_check.c). The synthetic SLUS_202.46 is not the retail executable,
    // so every synthetic disc is refused; PORT_REAL_ISO (make -C port launchertest sets it when the disc is there)
    // checks acceptance.
    let d = tmp("disc");
    let elf = b"\x7fELF not the game";
    fs::write(d.join("zero.iso"), vec![0u8; 0x14000]).unwrap();
    fs::write(d.join("noslus.iso"), iso(false, elf, 4)).unwrap();
    fs::write(d.join("noafs.iso"), iso(true, elf, 2)).unwrap();
    fs::write(d.join("other.iso"), iso(true, elf, 4)).unwrap();
    fs::write(d.join("junk.iso"), b"hello").unwrap();
    let err = |p: &Path| check_disc(p).unwrap_err();
    assert!(err(&d.join("zero.iso")).contains("not a disc image"));
    assert!(err(&d.join("junk.iso")).contains("not a disc image"));
    assert!(err(&d.join("noslus.iso")).contains("has no SLUS_202.46"));
    assert!(err(&d.join("noafs.iso")).contains("has no PS2/AFS02.AFS"));
    assert!(err(&d.join("other.iso")).contains("is not the retail SLUS-20246 executable"));
    let mut f = fs::File::open(d.join("other.iso")).unwrap();
    assert_eq!(iso_find(&mut f, "ps2/afs03.afs").unwrap(), Some((26, 16)));
    assert_eq!(iso_find(&mut f, "PS2/AFS09.AFS").unwrap(), None);
    assert_eq!(iso_find(&mut f, "PS2").unwrap(), None); // a directory is not a file
    // folders
    let dir = d.join("folder");
    fs::create_dir_all(&dir).unwrap();
    assert!(err(&dir).contains("no PS2 folder"));
    fs::create_dir_all(dir.join("PS2")).unwrap();
    assert!(err(&dir).contains("has no SLUS_202.46"));
    fs::write(dir.join("SLUS_202.46"), elf).unwrap();
    assert!(err(&dir).contains("has no PS2/AFS00.AFS"));
    for i in 0..4 {
        fs::write(dir.join(format!("PS2/AFS0{i}.AFS")), b"AFS\0").unwrap();
    }
    assert!(err(&dir).contains("is not the retail SLUS-20246 executable"));
    assert!(check_disc(&d.join("missing.iso")).is_err());
    assert!(check_disc(Path::new("disc")).unwrap_err().contains("relative"));
    let ini = d.join("ini");
    assert!(set_disc(&ini, &d.join("other.iso")).is_err());
    assert_eq!(get_disc(&ini), None);
    if let Ok(real) = std::env::var("PORT_REAL_ISO") {
        let real = Path::new(&real);
        check_disc(real).unwrap();
        set_disc(&ini, real).unwrap();
        assert_eq!(get_disc(&ini).unwrap(), plain_path(&real.canonicalize().unwrap().to_string_lossy()));
    }
}

#[test]
fn import_toggle_remove() {
    let d = tmp("plugins");
    let save = d.join("save");
    // folder import, zip import (with a Finder-style top folder), zip with plugin.json at the top
    let a = install(&save, &plugin_folder(&d.join("src-a"), &manifest("pack-a", "gameplay")));
    plugin_zip(&d.join("b.cvs2plugin"), &manifest("pack-b", "gameplay"), Some("pack-b-1.0"), None);
    let b = install(&save, &d.join("b.cvs2plugin"));
    plugin_zip(&d.join("c.zip"), &manifest("up4k", "texture-pack"), None, None);
    let c = install(&save, &d.join("c.zip"));
    assert_eq!((a.as_str(), b.as_str(), c.as_str()), ("pack-a", "pack-b", "up4k"));
    assert!(plugins_dir(&save).join("pack-b/data/0.bin").is_file());
    assert!(!plugins_dir(&save).join("pack-b/pack-b-1.0").exists());
    let l = list(&save).unwrap();
    assert_eq!(l.iter().map(|p| p.folder.as_str()).collect::<Vec<_>>(), ["pack-a", "pack-b", "up4k"]);
    assert!(l.iter().all(|p| !p.enabled && p.refused.is_empty()));
    assert!(l[2].note.is_empty());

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
    install(&save, &plugin_folder(&d.join("u"), &manifest("up4k", "texture-pack")));
    set_enabled(&save, "c1", true).unwrap();
    set_enabled(&save, "up4k", true).unwrap();
    let l = list(&save).unwrap();
    assert!(l.iter().find(|p| p.id == "c1").unwrap().note.contains("conflicts with up4k"));
    assert!(l.iter().find(|p| p.id == "up4k").unwrap().note.contains("conflicts with c1"));
    // P198: one texture pack applies, the first by id; a pack needs its scale
    install(&save, &plugin_folder(&d.join("v"), &manifest("zz-pack", "texture-pack")));
    set_enabled(&save, "zz-pack", true).unwrap();
    let l = list(&save).unwrap();
    assert!(l.iter().find(|p| p.id == "zz-pack").unwrap().note.contains("only one texture pack applies (up4k is first)"));
    let mut m = manifest("no-scale", "texture-pack");
    m["texture_pack"] = json!({"scale": 1});
    assert!(check_manifest(&m, None).unwrap_err().contains("scale 2-8"));
    // P199: render plugins are retired: an installed one is listed as refused and can be removed
    plugin_folder(&plugins_dir(&save).join("old4k"), &manifest("old4k", "render"));
    let l = list(&save).unwrap();
    assert_eq!(l.iter().find(|p| p.id == "old4k").unwrap().refused, "render plugins are retired: set VIDEO in the game's Options");
    // a broken plugins.json is an error, not an empty list
    fs::write(save.join("plugins.json"), "{").unwrap();
    assert!(list(&save).is_err());
}

#[test]
fn windows_paths() {
    assert_eq!(plain_path(r"\\?\C:\Games\cvs2.iso"), r"C:\Games\cvs2.iso");
    assert_eq!(plain_path(r"\\?\UNC\nas\discs\cvs2.iso"), r"\\nas\discs\cvs2.iso");
    assert_eq!(plain_path(r"\\?\Volume{1}\cvs2.iso"), r"\\?\Volume{1}\cvs2.iso");
    assert_eq!(plain_path("/discs/cvs2.iso"), "/discs/cvs2.iso");
}

#[test]
fn ids_are_safe_folder_names() {
    let save = tmp("ids").join("save");
    fs::create_dir_all(save.join("plugins")).unwrap();
    for id in [".", "..", ".x", "x.", "nul", "con.1", "com1", "lpt9.a", "a/b", r"a\b", ""] {
        assert!(check_manifest(&manifest(id, "gameplay"), None).is_err(), "{id}");
        assert!(remove(&save, id).is_err(), "{id}");
    }
    for id in ["pack-a", "cvs2.hd_1", "common", "com10", "console"] {
        check_manifest(&manifest(id, "gameplay"), None).unwrap();
    }
    assert!(save.join("plugins").is_dir());
}

#[test]
fn game_in_its_folder_or_beside_the_launcher() {
    let d = tmp("find-game");
    let name = format!("cvs2-game{}", std::env::consts::EXE_SUFFIX);
    assert_eq!(find_game(&d), None);
    fs::write(d.join(&name), "").unwrap();
    assert_eq!(find_game(&d), Some(d.join(&name)));
    fs::create_dir(d.join("game")).unwrap();
    fs::write(d.join("game").join(&name), "").unwrap();
    assert_eq!(find_game(&d), Some(d.join("game").join(&name)));
}

/// The real game started the way Play does it (CVS2_GAME_BIN: a built game, set by tools/make_package.sh): with no
/// disc at the game.ini path it exits with 2 and says so in the log the launcher shows.
#[test]
fn starts_the_game() {
    let Ok(bin) = std::env::var("CVS2_GAME_BIN") else { return };
    let d = tmp("start");
    let mut ini = Ini::load(&d);
    ini.set("disc", &d.join("gone.iso").to_string_lossy());
    ini.save().unwrap();
    let log = d.join("last-run.log");
    let code = game_command(Path::new(&bin), &d, &log).unwrap().env("PORT_SAVE_DIR", &d).status().unwrap().code();
    let text = fs::read_to_string(&log).unwrap();
    assert_eq!(code, Some(2), "{text}");
    assert!(text.contains("No disc found") && text.contains("gone.iso"), "{text}");
}

/// ACTIONS is the game's own table (port/shims/host_pad_sdl.c).
#[test]
fn bindings_match_the_game() {
    let c = fs::read_to_string(Path::new(env!("CARGO_MANIFEST_DIR")).join("../shims/host_pad_sdl.c")).unwrap();
    let start = c.find("act[N_ACT] = {").unwrap();
    let table = &c[start..start + c[start..].find("};").unwrap()];
    let game: Vec<(&str, &str, [&str; 2])> = table
        .lines()
        .filter(|l| l.starts_with("    { "))
        .map(|l| l.split('"').skip(1).step_by(2).collect::<Vec<_>>())
        .map(|q| (q[0], q[1], [q[2], q[3]]))
        .filter(|a| !["l3", "r3"].contains(&a.0))
        .collect();
    assert_eq!(game, ACTIONS);
}

#[test]
fn keys_set_move_and_reset() {
    let d = tmp("keys");
    let text = || fs::read_to_string(d.join("game.ini")).unwrap();
    let keys = |p: usize, a: &str| get_bindings(&Ini::load(&d), Device::Key).into_iter().find(|r| r.action == a).unwrap().inputs[p].join("|");
    fs::write(d.join("game.ini"), "# mine\ndisc=/a.iso\n").unwrap();
    assert_eq!((keys(0, "lp"), keys(1, "lp"), keys(0, "lplk")), ("U".into(), "Keypad 4".into(), "".into()));
    // only what differs from the defaults is written; a key moves from the other player too
    set_binding(&d, Device::Key, 0, "lplk", Some("V")).unwrap();
    assert_eq!(text(), "# mine\ndisc=/a.iso\np1_key_lplk=V\n");
    set_binding(&d, Device::Key, 1, "up", Some("w")).unwrap();
    assert_eq!((keys(0, "up"), keys(1, "up")), ("".into(), "w".into()));
    set_binding(&d, Device::Key, 0, "up", Some("W")).unwrap();
    assert_eq!((keys(0, "up"), keys(1, "up")), ("W".into(), "".into()));
    set_binding(&d, Device::Key, 1, "up", Some("Up")).unwrap();
    set_binding(&d, Device::Key, 0, "lplk", None).unwrap();
    assert_eq!(text(), "# mine\ndisc=/a.iso\n");
    // a key whose name is the separator of game.ini lines
    set_binding(&d, Device::Key, 0, "lp", Some("=")).unwrap();
    assert_eq!(keys(0, "lp"), "=");
    // written by hand: a list, one key on two actions, a line the game ignores, a default that gave way
    fs::write(d.join("game.ini"), "p1_key_lp=U | Space\np1_key_lk=u\np1_key_mp=\np2_key_hk=O\np1_key_l3=B\n").unwrap();
    assert_eq!((keys(0, "lp"), keys(0, "lk"), keys(0, "mp"), keys(0, "hp")), ("U|Space".into(), "u".into(), "I".into(), "".into()));
    set_binding(&d, Device::Key, 0, "start", Some("B")).unwrap();
    assert_eq!((keys(0, "lp"), keys(0, "lk"), keys(0, "start")), ("U|Space".into(), "u".into(), "B".into()));
    assert!(!text().contains("_l3"));
    assert!(set_binding(&d, Device::Key, 2, "lp", None).is_err() && set_binding(&d, Device::Key, 0, "l3", None).is_err() && set_binding(&d, Device::Key, 0, "lp", Some("a|b")).is_err());
    fs::write(d.join("game.ini"), text() + "p1_pad_lp=y\n").unwrap();
    reset_bindings(&d, Device::Key).unwrap();
    assert_eq!(text(), "p1_pad_lp=y\n");
}

/// Each player has a gamepad, so an input moves only within its player.
#[test]
fn gamepad_bindings() {
    let d = tmp("pads");
    let text = || fs::read_to_string(d.join("game.ini")).unwrap();
    let pad = |p: usize, a: &str| get_bindings(&Ini::load(&d), Device::Pad).into_iter().find(|r| r.action == a).unwrap().inputs[p].join("|");
    fs::write(d.join("game.ini"), "p1_key_lp=Z\n").unwrap();
    assert_eq!((pad(0, "lp"), pad(1, "lp")), ("x".into(), "x".into()));
    set_binding(&d, Device::Pad, 1, "lp", Some("a")).unwrap();
    assert_eq!((pad(0, "lk"), pad(1, "lk"), pad(0, "lp"), pad(1, "lp")), ("a".into(), "".into(), "x".into(), "a".into()));
    assert_eq!(text(), "p1_key_lp=Z\np2_pad_lp=a\np2_pad_lk=none\n");
    set_binding(&d, Device::Pad, 0, "lp", Some("rightx+")).unwrap();
    set_binding(&d, Device::Pad, 0, "lplk", Some("x")).unwrap();
    assert_eq!((pad(0, "lp"), pad(0, "lplk"), pad(1, "lplk")), ("rightx+".into(), "x".into(), "".into()));
    reset_bindings(&d, Device::Pad).unwrap();
    assert_eq!(text(), "p1_key_lp=Z\n");
}

#[test]
fn rumble_strength() {
    // P230: p1_rumble / p2_rumble as port/shims/host_pad_sdl.c reads them; 100 leaves no line
    let d = tmp("rumble");
    let text = || fs::read_to_string(d.join("game.ini")).unwrap();
    fs::write(d.join("game.ini"), "# mine\np2_rumble=40%\n").unwrap();
    assert_eq!(get_rumble(&Ini::load(&d)), [100, 40]);
    set_rumble(&d, 0, 25).unwrap();
    set_rumble(&d, 1, 100).unwrap();
    assert_eq!(text(), "# mine\np1_rumble=25\n");
    assert_eq!(get_rumble(&Ini::load(&d)), [25, 100]);
    assert!(set_rumble(&d, 0, 101).is_err() && set_rumble(&d, 2, 50).is_err());
    for (v, want) in [("off", 0), ("ON", 100), ("0", 0), ("101", 100), ("x", 100), ("-5", 100)] {
        fs::write(d.join("game.ini"), format!("p1_rumble={v}\n")).unwrap();
        assert_eq!(get_rumble(&Ini::load(&d))[0], want, "{v}");
    }
}
