#!/usr/bin/env python3
"""P200: frozen parity baselines for the native port: the recomp's reference data, recorded 2026-12-06 before the
recomp was removed (P202), then re-recorded from native runs where a change is intended.

The native tests (make -C port paritytest, port/tools/mode_sweep.sh, the sound and frame comparisons) compare
against one gitignored folder, BASE (default try/parity_baseline):

  BASE/manifest.json        per entry: what it holds, source (recomp or native), build hash, date, command, reason
  BASE/title/               cold boot to the title entry (pad 150:4000:4,700:0008:6, empty cards, 701 flips):
                            trace.csv, ram_<flip>.ram, frame_<flip>.png|ppm, sound.log, sound.pcm
  BASE/p68/                 port/tests/pads/p68_fight.pad from port/tests/cards, 2,600 flips: same files
  BASE/modes/<mode>/        each port/tools/mode_sweep.sh mode: trace.csv, sound.log, sound.pcm, and four
                            native pictures frame_<flip>.ppm (TD-115)

Frames, RAM and sound are derived from the disc: the folder is never committed. Differences accepted on purpose (the
native port may do better than the PS2) go to the tracked allow list port/tools/parity_allow.txt with a reason, or
the entry is re-recorded from the native build with `record-native ... --reason`.

  record-native ENTRY --from DIR --reason TEXT [--pictures]
                                copy a native run's outputs (paritytest's WASM_BOOT, mode_sweep's nat_<mode>, ...)
                                over the entry; the manifest keeps the previous source in its history;
                                --pictures replaces only the entry's pictures and keeps its trace, RAM and sound
  show [ENTRY]                  the manifest (one entry)
  path ENTRY                    the entry's folder (Makefile)
  check [ENTRY ...]             every file the manifest names is present
"""
import argparse, datetime, hashlib, json, os, re, shutil, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BASE = Path(os.environ.get("PARITY_BASE", ROOT / "try/parity_baseline"))
ELF, DISC = ROOT / "disc/SLUS_202.46", ROOT / "disc"
CARDS = ROOT / "port/tests/cards"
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
    """The [snd] lines of a run log: sdRequestN (req) and the bgm/init notes."""
    return [l for l in Path(log).read_text(errors="replace").splitlines() if l.startswith("[snd] ")]


def files_of(d):
    return sorted(str(p.relative_to(d)) for p in Path(d).rglob("*") if p.is_file() and p.name != "probe.log")


def entry_record(d, source, build, command, reason, what):
    return {"what": what, "source": source, "build_sha256": build, "git": git_head(),
            "date": datetime.date.today().isoformat(), "command": command, "reason": reason,
            "files": files_of(d), "elf_sha256": sha256(ELF) if ELF.exists() else None}


WHAT = {"title": "cold boot to the title entry (701 flips): state trace, RAM block dumps, frames, sound",
        "p68": "P68 fight script from the test cards (2,600 flips): state trace, RAM dumps, frames, sound"}


def what(entry):
    return WHAT.get(entry) or "mode sweep %s: state trace, sound requests and capture, pictures" % entry[6:]


# Native outputs under their baseline names: paritytest/boot_run (trace.csv, ram_<f>.ram, shot_<f>.ppm,
# sound.log from run.log) and mode_sweep nat_<mode> (trace.csv, run.log, shot_<f>.ppm, sound.pcm).
def copy_shots(src, d):
    shots = sorted(Path(src).glob("shot_*.ppm"))
    for p in shots:
        shutil.copy2(p, d / ("frame_%d.ppm" % int(p.stem.split("_")[1])))
    return shots


def record_pictures(args, base, src):
    """TD-115: the entry keeps its trace, RAM and sound; its pictures become the native run's."""
    manifest, d = load(base), base / args.entry
    rec = manifest["entries"].get(args.entry)
    if not rec or not d.exists():
        sys.exit("parity_baseline: %s is not recorded" % args.entry)
    if not any(src.glob("shot_*.ppm")):
        sys.exit("parity_baseline: %s has no shot_*.ppm" % src)
    for old in [p for g in ("last.*", "frame_*") for p in d.glob(g)]:
        old.unlink()
    shots = copy_shots(src, d)
    rec["files"], rec["what"] = files_of(d), what(args.entry)
    rec["pictures"] = {"source": "native", "git": git_head(), "date": datetime.date.today().isoformat(),
                       "build_sha256": sha256(args.bin) if args.bin and Path(args.bin).exists() else None,
                       "command": "record-native --pictures --from %s" % src, "reason": args.reason}
    save(manifest, base)
    print("%s: %d native pictures from %s" % (args.entry, len(shots), src))
    return 0


def record_native(args):
    base, src = Path(args.base), Path(getattr(args, "from"))
    if not (src / "trace.csv").exists():
        sys.exit("parity_baseline: %s has no trace.csv" % src)
    if getattr(args, "pictures", False):
        return record_pictures(args, base, src)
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
    copy_shots(src, d)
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
    n = sub.add_parser("record-native")
    n.add_argument("entry")
    n.add_argument("--from", required=True, help="the native run's directory")
    n.add_argument("--reason", required=True, help="why the native result is the new reference")
    n.add_argument("--bin", help="the native build, for its hash")
    n.add_argument("--pictures", action="store_true", help="replace only the entry's pictures")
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
