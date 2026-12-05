#!/usr/bin/env python3
"""P200: frozen parity baselines for the native port (the recomp's reference data, kept after the recomp goes).

The native tests (make -C port paritytest, port/tools/mode_sweep.sh, the sound and frame comparisons) compare
against one gitignored folder, BASE (default try/parity_baseline), never against a live recomp run:

  BASE/manifest.json        per entry: what it holds, source (recomp or native), build hash, date, command, reason
  BASE/title/               cold boot to the title entry (pad 150:4000:4,700:0008:6, empty cards, 701 flips):
                            trace.csv, ram_<flip>.ram, frame_<flip>.png|ppm, sound.log, sound.pcm
  BASE/p68/                 port/recomp/p68_fight.pad from the recomp cards, 2,600 flips: same files
  BASE/modes/<mode>/        each port/tools/mode_sweep.sh mode: trace.csv, sound.log, sound.pcm, last.png|ppm

Frames, RAM and sound are derived from the disc: the folder is never committed. Differences accepted on purpose (the
native port may do better than the PS2) go to the tracked allow list port/tools/parity_allow.txt with a reason, or
the entry is re-recorded from the native build with `record-native ... --reason`.

  record-recomp [ENTRY ...]     run the recomp probe (port/build/recomp-O1/probe) for title, p68, modes/<mode>
  record-native ENTRY --from DIR --reason TEXT
                                copy a native run's outputs (paritytest's WASM_BOOT, mode_sweep's nat_<mode>, ...)
                                over the entry; the manifest keeps the previous source in its history
  show [ENTRY]                  the manifest (one entry)
  path ENTRY                    the entry's folder (Makefile)
  check [ENTRY ...]             every file the manifest names is present
"""
import argparse, datetime, hashlib, json, os, re, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BASE = Path(os.environ.get("PARITY_BASE", ROOT / "try/parity_baseline"))
PROBE = ROOT / "port/build/recomp-O1/probe"
ELF, DISC = ROOT / "disc/SLUS_202.46", ROOT / "disc"
CARDS = ROOT / "port/recomp"
TITLE_FLIPS = "60,156,300,457,458,600,700,701"       # port/Makefile PARITY_FLIPS
P68_FLIPS = "600,793,794,1554,1800,2200,2598"
P68_STOP = 2600
SWEEP = Path(__file__).with_name("mode_sweep.sh")


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def git_head():
    r = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "--short", "HEAD"], capture_output=True, text=True)
    return r.stdout.strip() or "?"


def load(base=None):
    p = Path(base or BASE) / "manifest.json"
    return json.loads(p.read_text()) if p.exists() else {"schema": "cvs2-p200-v1", "entries": {}}


def save(manifest, base=None):
    p = Path(base or BASE) / "manifest.json"
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(json.dumps(manifest, indent=2, sort_keys=True) + "\n")


def modes():
    return subprocess.run(["bash", str(SWEEP), "--list"], capture_output=True, text=True, check=True).stdout.split()


def mode_row(mode):
    """mode_sweep.sh's table row: stop one_hp full_hp cards_from."""
    text = SWEEP.read_text()
    m = re.search(r"\b%s\) echo \"([^\"]+)\"" % re.escape(mode), text)
    if not m:
        sys.exit("parity_baseline: %s not in %s" % (mode, SWEEP))
    stop, one, full, cards = m.group(1).split()
    return int(stop), "" if one == "-" else one, "" if full == "-" else full, None if cards == "-" else cards


def sound_lines(log):
    """The [snd] lines of a run log: sdRequestN (req) and the recomp's bgm/init notes."""
    return [l for l in Path(log).read_text(errors="replace").splitlines() if l.startswith("[snd] ")]


def recomp_job(entry, base):
    """(directory, env, cards source, files list) for one entry."""
    d = Path(base) / entry
    env = dict(PORT_HEADLESS="1", CVS2_PACE="0", CVS2_PROBE_STATE_HASH="trace.csv", CVS2_SOUND_LOG="1",
               CVS2_SND_CAPTURE="sound.pcm", PORT_SAVE_DIR=".")
    if entry == "title":
        env.update(CVS2_PROBE_SECONDS="110", CVS2_PROBE_PAD="150:4000:4,700:0008:6", CVS2_PROBE_TITLE_ENTRY="entry.txt",
                   CVS2_PROBE_PNG="frame.png", CVS2_PROBE_PNG_FLIP=TITLE_FLIPS, CVS2_PROBE_RAMDUMP="ram")
        return d, env, None, TITLE_FLIPS
    if entry == "p68":
        env.update(CVS2_PROBE_PAD="@" + str(CARDS / "p68_fight.pad"), CVS2_PROBE_STOP_FLIP=str(P68_STOP),
                   CVS2_PROBE_SECONDS=str(P68_STOP // 20 + 120), CVS2_PROBE_PNG="frame.png",
                   CVS2_PROBE_PNG_FLIP=P68_FLIPS, CVS2_PROBE_RAMDUMP="ram")
        return d, env, CARDS, P68_FLIPS
    if entry.startswith("modes/"):
        mode = entry.split("/", 1)[1]
        stop, one, full, cards = mode_row(mode)
        env.update(CVS2_PROBE_PAD="@" + str(CARDS / "modes" / (mode + ".pad")), CVS2_PROBE_STOP_FLIP=str(stop),
                   CVS2_PROBE_SECONDS=str(stop // 20 + 120), CVS2_PROBE_PNG="last.png",
                   CVS2_TEST_ONE_HP=one, CVS2_TEST_FULL_HP=full)
        return d, env, (Path(base) / "modes" / cards / "cards_after") if cards else CARDS, None
    sys.exit("parity_baseline: unknown entry %s (title, p68, modes/<mode>)" % entry)


def record_recomp_one(entry, base, probe):
    d, env, cards, flips = recomp_job(entry, base)
    if d.exists():
        shutil.rmtree(d)
    d.mkdir(parents=True)
    for card in ("mc0", "mc1"):
        if cards:
            shutil.copytree(cards / card, d / card)
        else:
            (d / card).mkdir()
    full = dict(os.environ, **env)
    cmd = [str(probe), str(ELF), str(DISC)]
    with open(d / "probe.log", "w") as f:
        rc = subprocess.run(cmd, cwd=d, env=full, stdin=subprocess.DEVNULL, stdout=f, stderr=subprocess.STDOUT).returncode
    (d / "sound.log").write_text("\n".join(sound_lines(d / "probe.log")) + "\n")
    if (d / "frame.png").exists():                          # the flip list is written as frame_<flip>.png
        (d / "frame.png").unlink()
    if entry.startswith("modes/"):                          # cards after the run, for a mode that starts from them
        (d / "cards_after").mkdir()
        for card in ("mc0", "mc1"):
            shutil.move(str(d / card), str(d / "cards_after" / card))
    else:
        for card in ("mc0", "mc1"):
            shutil.rmtree(d / card, ignore_errors=True)
    command = " ".join("%s=%s" % kv for kv in sorted(env.items())) + " " + " ".join(cmd)
    return entry, rc, command


def files_of(d):
    return sorted(str(p.relative_to(d)) for p in Path(d).rglob("*") if p.is_file() and p.name != "probe.log")


def entry_record(d, source, build, command, reason, what):
    return {"what": what, "source": source, "build_sha256": build, "git": git_head(),
            "date": datetime.date.today().isoformat(), "command": command, "reason": reason,
            "files": files_of(d), "elf_sha256": sha256(ELF) if ELF.exists() else None}


WHAT = {"title": "cold boot to the title entry (701 flips): state trace, RAM block dumps, frames, sound",
        "p68": "P68 fight script from the recomp cards (2,600 flips): state trace, RAM dumps, frames, sound"}


def what(entry):
    return WHAT.get(entry) or "mode sweep %s: state trace, sound requests and capture, last frame" % entry[6:]


def record_recomp(args):
    probe = Path(args.probe)
    if not probe.exists():
        sys.exit("parity_baseline: no recomp probe at %s (build it, or the recomp is gone: re-record from native)" % probe)
    entries = args.entries or ["title", "p68"] + ["modes/" + m for m in modes()]
    base = Path(args.base)
    build = sha256(probe)
    # replay starts from vs_replay_save's cards: run dependants after the rest
    first = [e for e in entries if not (e.startswith("modes/") and mode_row(e[6:])[3])]
    later = [e for e in entries if e not in first]
    results = []
    for batch in (first, later):
        with ThreadPoolExecutor(max_workers=min(args.jobs, 3)) as ex:
            for entry, rc, command in ex.map(lambda e: record_recomp_one(e, base, probe), batch):
                print("%s: probe rc=%d" % (entry, rc), flush=True)
                results.append((entry, rc, command))
    manifest = load(base)
    inputs = base / "inputs"                                # the start cards (port/recomp/mc0,1: local, untracked)
    if not inputs.exists():
        for card in ("mc0", "mc1"):
            shutil.copytree(CARDS / card, inputs / card)
        manifest["entries"]["inputs"] = entry_record(inputs, "recomp", None, "copy of port/recomp/mc0, mc1",
                                                     "start cards of p68 and the modes", "memory cards the runs start from")
    for entry, rc, command in results:
        old = manifest["entries"].get(entry)
        rec = entry_record(base / entry, "recomp", build, command, "recomp reference (P200)", what(entry))
        rec["probe_rc"] = rc
        rec["history"] = (old.get("history", []) + [{k: old[k] for k in ("source", "date", "reason", "git")}]) if old else []
        manifest["entries"][entry] = rec
    save(manifest, base)
    return 0 if all(rc == 0 for _, rc, _ in results) else 1


# Native outputs under their baseline names: paritytest/boot_run (trace.csv, ram_<f>.ram, shot_<f>.ppm,
# sound.log from run.log) and mode_sweep nat_<mode> (trace.csv, run.log, shot_<stop-2>.ppm, sound.pcm).
def record_native(args):
    base, src = Path(args.base), Path(getattr(args, "from"))
    if not (src / "trace.csv").exists():
        sys.exit("parity_baseline: %s has no trace.csv" % src)
    d = base / args.entry
    manifest = load(base)
    old = manifest["entries"].get(args.entry)
    keep = d.with_name(d.name + ".previous")
    if d.exists():
        if keep.exists():
            shutil.rmtree(keep)
        d.rename(keep)                                      # one step back, kept beside it
    d.mkdir(parents=True)
    shutil.copy2(src / "trace.csv", d / "trace.csv")
    for p in src.glob("ram_*.ram"):
        shutil.copy2(p, d / p.name)
    for p in src.glob("shot_*.ppm"):
        n = int(p.stem.split("_")[1])
        name = "last.ppm" if args.entry.startswith("modes/") else "frame_%d.ppm" % n
        shutil.copy2(p, d / name)
    for p in ("sound.pcm",):
        if (src / p).exists():
            shutil.copy2(src / p, d / p)
    log = src / "run.log"
    if log.exists():
        (d / "sound.log").write_text("\n".join(sound_lines(log)) + "\n")
    if keep.exists() and (keep / "cards_after").exists() and (src / "save").exists():
        shutil.copytree(src / "save", d / "cards_after")
    build = sha256(args.bin) if args.bin and Path(args.bin).exists() else None
    rec = entry_record(d, "native", build, "record-native --from %s" % src, args.reason, what(args.entry))
    rec["history"] = (old.get("history", []) + [{k: old.get(k) for k in ("source", "date", "reason", "git")}]) if old else []
    manifest["entries"][args.entry] = rec
    save(manifest, base)
    print("%s: native baseline from %s (%d files); previous in %s" % (args.entry, src, len(rec["files"]), keep))
    return 0


def show(args):
    m = load(args.base)
    print(json.dumps(m["entries"].get(args.entry) if args.entry else m, indent=2, sort_keys=True))
    return 0


def path(args):
    print(Path(args.base) / args.entry)
    return 0


def check(args):
    m, bad = load(args.base), 0
    for entry in args.entries or sorted(m["entries"]):
        e = m["entries"].get(entry)
        if not e:
            print("%s: not recorded" % entry)
            bad += 1
            continue
        missing = [f for f in e["files"] if not (Path(args.base) / entry / f).exists()]
        print("%s: %s %s, %d files%s" % (entry, e["source"], e["date"], len(e["files"]),
                                         ", missing %s" % missing[:3] if missing else ""))
        bad += bool(missing)
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base", default=str(BASE))
    sub = ap.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("record-recomp")
    r.add_argument("entries", nargs="*")
    r.add_argument("--probe", default=str(PROBE))
    r.add_argument("--jobs", type=int, default=3, help="probe runs at once (at most 3)")
    r.set_defaults(fn=record_recomp)
    n = sub.add_parser("record-native")
    n.add_argument("entry")
    n.add_argument("--from", required=True, help="the native run's directory")
    n.add_argument("--reason", required=True, help="why the native result is the new reference")
    n.add_argument("--bin", help="the native build, for its hash")
    n.set_defaults(fn=record_native)
    s = sub.add_parser("show")
    s.add_argument("entry", nargs="?")
    s.set_defaults(fn=show)
    p = sub.add_parser("path")
    p.add_argument("entry")
    p.set_defaults(fn=path)
    c = sub.add_parser("check")
    c.add_argument("entries", nargs="*")
    c.set_defaults(fn=check)
    args = ap.parse_args()
    sys.exit(args.fn(args))


if __name__ == "__main__":
    main()
