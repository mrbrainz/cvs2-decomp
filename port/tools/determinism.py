#!/usr/bin/env python3
"""P27: compare per-flip guest state recorded on several hosts.

  python3 port/tools/determinism.py compare try/scratch/p27/mac try/scratch/p27/linux try/scratch/p27/windows

Each directory holds trace.csv (the state-hash columns) and manifest.json (schema cvs2-p27-v1: host, elf, pad and
card hashes, stop flip, fight flip, trace hash). The recording side ran the recomp probe and went with it (P202);
P210 brings it back for the native game (elf_digest, card_digest and read_trace below are its helpers).
"""
import argparse
import csv
import hashlib
import json
from pathlib import Path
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
    c = sub.add_parser("compare")
    c.add_argument("dirs", nargs="+", type=Path)
    c.add_argument("--frames", action="store_true", help="also require equal reference-renderer frame hashes")
    args = ap.parse_args(argv)
    if args.cmd == "compare" and len(args.dirs) < 2:
        ap.error("compare requires at least two recordings")
    try:
        compare(args)
    except (ValueError, OSError, RuntimeError) as exc:
        print(f"determinism: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
