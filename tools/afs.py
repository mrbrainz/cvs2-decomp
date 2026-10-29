#!/usr/bin/env python3
"""Read entries of the game's AFS archives (disc/PS2/AFS0n.AFS).

Game file numbers (LoadBin, 0x13C5C0) are (afs << 16) | entry; afs 0 in the high half
means AFS02 (LoadBin substitutes 2). Header: "AFS\\0", u32 count, then count x (u32 offset,
u32 size).

Usage: afs.py list <n>              entries of AFS0n
       afs.py get <fileno> <out>    write one entry (fileno as in the ELF tables)"""
import struct, sys

def _require(condition, message):
    """Keep safety/format checks active under python -O."""
    if not condition:
        raise ValueError(message)


def entry(fileno, disc="disc/PS2"):
    afs, idx = fileno >> 16, fileno & 0xFFFF
    afs = afs or 2
    with open(f"{disc}/AFS{afs:02d}.AFS", "rb") as f:
        magic, n = struct.unpack("<4sI", f.read(8))
        _require(magic == b"AFS\0" and 0 <= idx < n, (magic, idx, n))
        f.seek(8 + idx * 8)
        off, size = struct.unpack("<II", f.read(8))
        f.seek(off)
        return f.read(size)

def count(n, disc="disc/PS2"):
    """Number of entries in AFS0n (TD-072: one header read for every tool)."""
    with open(f"{disc}/AFS{n:02d}.AFS", "rb") as f:
        magic, cnt = struct.unpack("<4sI", f.read(8))
    _require(magic == b"AFS\0", magic)
    return cnt


def archive_entry(n, idx, disc="disc/PS2"):
    """Entry idx of AFS0n by archive number (entry() maps archive 0 to AFS02: game file numbers)."""
    return entry((n << 16) | idx, disc) if n else _read(f"{disc}/AFS00.AFS", idx)

def _read(path, idx):
    with open(path, "rb") as f:
        magic, n = struct.unpack("<4sI", f.read(8))
        if magic != b"AFS\0" or idx >= n:
            raise ValueError(f"{path}: bad magic or entry {idx} >= {n}")
        f.seek(8 + idx * 8)
        off, size = struct.unpack("<II", f.read(8))
        f.seek(off)
        return f.read(size)

if __name__ == "__main__":
    if sys.argv[1] == "list":
        n = count(int(sys.argv[2]))
        with open(f"disc/PS2/AFS{int(sys.argv[2]):02d}.AFS", "rb") as f:
            f.seek(8)
            for i in range(n):
                print(i, *map(hex, struct.unpack("<II", f.read(8))))
    elif sys.argv[1] == "get":
        open(sys.argv[3], "wb").write(entry(int(sys.argv[2], 0)))
