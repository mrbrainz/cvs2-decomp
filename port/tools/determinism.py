#!/usr/bin/env python3
"""P27, P210: record per-flip guest state of the native game and compare recordings (runs or hosts).

  python3 port/tools/determinism.py record --native --out try/scratch/p210/a     # needs make -C port bootslice-native
  python3 port/tools/determinism.py compare try/scratch/p210/a try/scratch/p210/b [...]

record plays a pad script (default the P68 fight) headless with strict holes, from a fresh copy of --cards, on the fixed
clock (P194), with no other PORT_*/CVS2_* setting of the caller's than --env. Each directory then holds trace.csv (the state-hash columns),
manifest.json (schema cvs2-p27-v1: host, elf, pad and card hashes, stop flip, fight flip, trace hash), run.log and
save/. The native trace has no frame hashes ("-").
"""
import argparse
import csv
import hashlib
import json
import os
from pathlib import Path
import platform
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
PAD = ROOT / "port/tests/pads/p68_fight.pad"
CARDS = ROOT / "port/tests/cards"
BIN = ROOT / "try/scratch/p151/wasm2c/boot_slice"
FIELDS = ("flip", "sys_ptr", "sys_mode", "fight_nodes", "sys_hash", "plw0_hash", "plw1_hash", "frame_hash")
STATE = ("sys_ptr", "sys_mode", "fight_nodes", "sys_hash", "plw0_hash", "plw1_hash")


def digest(path):
    h = hashlib.sha256()
    with Path(path).open("rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def elf_digest(path):
    """SHA-256 of the game ELF; for a disc image (P97: --elf IMAGE --disc IMAGE) the image's SLUS_202.46, so runs
    from the image and from the extracted tree compare."""
    with Path(path).open("rb") as f:
        if f.read(4) == b"\x7fELF":
            return digest(path)
    r = subprocess.run(["bsdtar", "-xOf", str(path), "SLUS_202.46"], stdin=subprocess.DEVNULL, capture_output=True)
    if r.returncode or not r.stdout:
        raise RuntimeError(f"cannot read SLUS_202.46 from disc image {path}")
    return hashlib.sha256(r.stdout).hexdigest()


def card_digest(paths):
    h = hashlib.sha256()
    for root in paths:
        root = Path(root)
        for path in sorted(p for p in root.rglob("*") if p.is_file()):
            h.update(str(path.relative_to(root.parent)).encode())
            h.update(bytes.fromhex(digest(path)))
    return h.hexdigest()


def read_trace(path, stop_flip=None):
    with Path(path).open(newline="") as f:
        reader = csv.DictReader(f)
        if tuple(reader.fieldnames or ()) != FIELDS:
            raise ValueError(f"{path}: unexpected trace columns")
        rows = list(reader)
    if not rows:
        raise ValueError(f"{path}: empty trace")
    for expected, row in enumerate(rows, 1):
        if int(row["flip"]) != expected:
            raise ValueError(f"{path}: missing or duplicate flip {expected}")
        for field in ("sys_hash", "plw0_hash", "plw1_hash"):
            value = row[field]
            if len(value) != 16 or any(c not in "0123456789abcdef" for c in value):
                raise ValueError(f"{path}: invalid {field} at flip {expected}")
        frame = row["frame_hash"]
        if frame != "-" and (len(frame) != 16 or any(c not in "0123456789abcdef" for c in frame)):
            raise ValueError(f"{path}: invalid frame_hash at flip {expected}")
    if stop_flip is not None and len(rows) != stop_flip:
        raise ValueError(f"{path}: expected {stop_flip} flips, got {len(rows)}")
    return rows


def native_command(args, base_env):
    """argv and environment of a native recording (run in the output directory: trace.csv and save/ are relative to it)."""
    disc = Path(args.disc).resolve()
    env = {k: v for k, v in base_env.items() if not k.startswith(("PORT_", "CVS2_"))}
    env.update(PORT_HEADLESS="1", PORT_SAVE_DIR="save", PORT_BOOT_PAD=Path(args.pad).read_text().strip(),
               PORT_BOOT_PAST_TITLE="1", PORT_BOOT_FRAMES=str(args.stop_flip), PORT_BOOT_STRICT="1",
               PORT_BOOT_STATE_HASH="trace.csv", PORT_FIXED_CLOCK="1", **dict(e.split("=", 1) for e in args.env))
    if disc.is_dir():
        env["PORT_DISC_DIR"] = str(disc / "PS2")
    else:
        env["PORT_DISC_IMAGE"] = str(disc)
    return [str(Path(args.bin).resolve())], env


def record(args):
    disc, out = Path(args.disc).resolve(), Path(args.out).resolve()
    elf = disc / "SLUS_202.46" if disc.is_dir() else disc
    cards = [Path(args.cards).resolve() / name for name in ("mc0", "mc1")]
    for path in (Path(args.bin), elf, Path(args.pad), *cards):
        if not path.exists():
            raise FileNotFoundError(path)
    if (out / "save").exists():
        raise FileExistsError(f"{out / 'save'}: use a fresh output directory")
    initial_cards = card_digest(cards)
    for card in cards:
        shutil.copytree(card, out / "save" / card.name)
    argv, env = native_command(args, os.environ)
    log = out / "run.log"
    with log.open("w") as f:
        try:
            run = subprocess.run(argv, cwd=out, env=env, stdin=subprocess.DEVNULL, stdout=f,
                                 stderr=subprocess.STDOUT, timeout=args.seconds)
        except subprocess.TimeoutExpired as exc:
            raise RuntimeError(f"no end after {args.seconds} s; see {log}") from exc
    # the slice exits 1 at the frame limit (0 only at the title entry), so the log says whether the run is whole
    if f"stopped at frame {args.stop_flip} (frame limit); 0 holes" not in log.read_text(errors="replace"):
        raise RuntimeError(f"the run did not reach flip {args.stop_flip} (exit {run.returncode}); see {log}")
    trace = out / "trace.csv"
    rows = read_trace(trace, args.stop_flip)
    fight = next((int(r["flip"]) for r in rows if int(r["fight_nodes"]) >= args.min_fight_nodes), None)
    if fight is None:
        raise RuntimeError(f"fight scene not reached by flip {args.stop_flip}; see {log}")
    manifest = dict(schema="cvs2-p27-v1", host=platform.system() + "/" + platform.machine(),
                    elf_sha256=elf_digest(elf), pad_sha256=digest(args.pad), cards_sha256=initial_cards,
                    stop_flip=args.stop_flip, fight_flip=fight, trace_sha256=digest(trace), frames=len(rows),
                    env=sorted(args.env))
    (out / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
    print(f"{manifest['host']}: {len(rows)} flips, fight at {fight}; {out}")


def compare(args):
    records = []
    for directory in args.dirs:
        directory = Path(directory)
        meta = json.loads((directory / "manifest.json").read_text())
        if meta.get("schema") != "cvs2-p27-v1":
            raise ValueError(f"{directory}: unsupported manifest")
        trace = directory / "trace.csv"
        if digest(trace) != meta["trace_sha256"]:
            raise ValueError(f"{directory}: trace changed since recording")
        records.append((meta, read_trace(trace, meta["stop_flip"])))
    first, base = records[0]
    for meta, rows in records[1:]:
        for key in ("elf_sha256", "pad_sha256", "cards_sha256", "stop_flip", "env"):
            if meta.get(key) != first.get(key):
                raise ValueError(f"{meta['host']}: {key} differs from {first['host']}")
        fields = STATE + (("frame_hash",) if args.frames else ())
        for flip, (a, b) in enumerate(zip(base, rows), 1):
            for key in fields:
                if a[key] != b[key]:
                    raise ValueError(f"flip {flip} {key}: {first['host']}={a[key]} {meta['host']}={b[key]}")
        print(f"{meta['host']}: {len(rows)} state flips match {first['host']}" +
              ("; frame hashes match" if args.frames else ""))


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    sub = ap.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("record")
    r.add_argument("--native", action="store_true", required=True, help="the native game (the only recorder since P202)")
    r.add_argument("--bin", default=BIN, type=Path, help="native boot_slice (make -C port bootslice-native)")
    r.add_argument("--disc", default=ROOT / "disc", type=Path, help="extracted disc folder (SLUS_202.46, PS2/) or the .iso")
    r.add_argument("--pad", default=PAD, type=Path)
    r.add_argument("--cards", default=CARDS, type=Path, help="folder with the start cards mc0 and mc1")
    r.add_argument("--out", required=True, type=Path, help="fresh output directory")
    r.add_argument("--env", action="append", default=[], metavar="PORT_X=VALUE",
                   help="a test aid of the run, e.g. PORT_BOOT_UNLOCK_STAGES=3; kept in the manifest and compared")
    r.add_argument("--stop-flip", default=2600, type=int)
    r.add_argument("--min-fight-nodes", default=50, type=int,
                   help="stage-layer nodes that mark the fight (st05 has 50+, other stages fewer; P87)")
    r.add_argument("--seconds", default=600, type=int, help="give up after this long")
    c = sub.add_parser("compare")
    c.add_argument("dirs", nargs="+", type=Path)
    c.add_argument("--frames", action="store_true", help="also require equal reference-renderer frame hashes")
    args = ap.parse_args(argv)
    if args.cmd == "compare" and len(args.dirs) < 2:
        ap.error("compare requires at least two recordings")
    if args.cmd == "record" and (args.stop_flip < 1 or args.seconds < 1):
        ap.error("stop-flip and seconds must be positive")
    try:
        (record if args.cmd == "record" else compare)(args)
    except (ValueError, OSError, RuntimeError) as exc:
        print(f"determinism: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
