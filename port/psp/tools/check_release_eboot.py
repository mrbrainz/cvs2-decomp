#!/usr/bin/env python3
"""Fails unless an EBOOT.PBP carries no disc-derived data: ICON0, ICON1,
PIC0, PIC1, SND0 and DATA.PSAR all empty.

Usage: check_release_eboot.py EBOOT.PBP
"""
import struct
import sys

NAMES = [
    "PARAM.SFO",
    "ICON0.PNG",
    "ICON1.PMF",
    "PIC0.PNG",
    "PIC1.PNG",
    "SND0.AT3",
    "DATA.PSP",
    "DATA.PSAR",
]
EMPTY = {"ICON0.PNG", "ICON1.PMF", "PIC0.PNG", "PIC1.PNG", "SND0.AT3", "DATA.PSAR"}


def check_eboot(path: str) -> list[str]:
    """Return a list of non-empty forbidden PBP section names, or raise ValueError."""
    with open(path, "rb") as f:
        data = f.read()
    if len(data) < 40 or data[:4] != b"\x00PBP":
        raise ValueError(f"{path}: not an EBOOT.PBP")
    offs = list(struct.unpack_from("<8I", data, 8)) + [len(data)]
    return [n for i, n in enumerate(NAMES) if n in EMPTY and offs[i + 1] > offs[i]]


def main(argv: list[str] | None = None) -> int:
    args = sys.argv[1:] if argv is None else argv
    if len(args) != 1:
        sys.stderr.write("usage: check_release_eboot.py EBOOT.PBP\n")
        return 2
    try:
        bad = check_eboot(args[0])
    except (OSError, ValueError) as exc:
        sys.stderr.write(f"{exc}\n")
        return 1
    if bad:
        sys.stderr.write("not a release EBOOT, has: " + ", ".join(bad) + "\n")
        return 1
    print("release EBOOT OK: no art or game data")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
