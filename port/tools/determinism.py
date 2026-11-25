#!/usr/bin/env python3
"""P27: record and compare per-flip guest state across host probe builds.

Examples:
  python3 port/tools/determinism.py record --probe port/build/recomp-O1/probe \
      --elf disc/SLUS_202.46 --disc disc --out try/scratch/p27/mac
  python3 port/tools/determinism.py compare try/scratch/p27/mac try/scratch/p27/linux try/scratch/p27/windows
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
PAD = Path(__file__).with_name("p27_boot_to_fight.pad")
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


def record(args):
    probe, elf, disc, pad = (Path(p).resolve() for p in (args.probe, args.elf, args.disc, args.pad))
    for path in (probe, elf, disc, pad):
        if not path.exists():
            raise FileNotFoundError(path)
    out = Path(args.out).resolve()
    out.mkdir(parents=True, exist_ok=True)
    cards = [ROOT / "port/recomp/mc0", ROOT / "port/recomp/mc1"]
    initial_cards = card_digest(cards)
    for card in cards:
        if (out / card.name).exists():
            raise FileExistsError(f"{out / card.name}: use a fresh output directory")
        shutil.copytree(card, out / card.name)
    trace, log = out / "trace.csv", out / "probe.log"
    env = os.environ.copy()
    env.update(PORT_HEADLESS="1", CVS2_PROBE_PAD="@" + str(pad),
               CVS2_PROBE_STATE_HASH=str(trace), CVS2_PROBE_STOP_FLIP=str(args.stop_flip),
               CVS2_PROBE_SECONDS=str(args.seconds), CVS2_PROBE_PNG=str(out / "first_frame.png"))
    with log.open("w") as f:
        try:
            run = subprocess.run([str(probe), str(elf), str(disc)], cwd=out, env=env,
                                 stdin=subprocess.DEVNULL, stdout=f, stderr=subprocess.STDOUT,
                                 timeout=args.seconds + 30)
        except subprocess.TimeoutExpired as exc:
            raise RuntimeError(f"probe timeout; see {log}") from exc
    if run.returncode:
        raise RuntimeError(f"probe exit {run.returncode}; see {log}")
    rows = read_trace(trace, args.stop_flip)
    fight = next((int(r["flip"]) for r in rows if int(r["fight_nodes"]) >= args.min_fight_nodes), None)
    if fight is None:
        raise RuntimeError(f"fight scene not reached by flip {args.stop_flip}; see {log}")
    manifest = dict(schema="cvs2-p27-v1", host=platform.system() + "/" + platform.machine(),
                    elf_sha256=elf_digest(elf), pad_sha256=digest(pad), cards_sha256=initial_cards,
                    stop_flip=args.stop_flip,
                    fight_flip=fight, trace_sha256=digest(trace), frames=len(rows))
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
        for key in ("elf_sha256", "pad_sha256", "cards_sha256", "stop_flip"):
            if meta[key] != first[key]:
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
    r.add_argument("--probe", default=ROOT / "port/build/recomp-O1/probe", type=Path)
    r.add_argument("--elf", default=ROOT / "disc/SLUS_202.46", type=Path)
    r.add_argument("--disc", default=ROOT / "disc", type=Path)
    r.add_argument("--pad", default=PAD, type=Path)
    r.add_argument("--out", required=True, type=Path)
    r.add_argument("--stop-flip", default=2100, type=int)
    r.add_argument("--min-fight-nodes", default=50, type=int,
                   help="stage-layer nodes that mark the fight (st05 has 50+, other stages fewer; P87)")
    r.add_argument("--seconds", default=180, type=int)
    c = sub.add_parser("compare")
    c.add_argument("dirs", nargs="+", type=Path)
    c.add_argument("--frames", action="store_true", help="also require equal reference-renderer frame hashes")
    args = ap.parse_args(argv)
    if args.cmd == "compare" and len(args.dirs) < 2:
        ap.error("compare requires at least two recordings")
    if args.cmd == "record":
        if args.stop_flip < 1 or args.seconds < 1:
            ap.error("stop-flip and seconds must be positive")
    try:
        (record if args.cmd == "record" else compare)(args)
    except (ValueError, OSError, RuntimeError) as exc:
        print(f"determinism: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
