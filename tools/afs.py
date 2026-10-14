#!/usr/bin/env python3
"""Read entries of the game's AFS archives (disc/PS2/AFS0n.AFS).

Game file numbers (LoadBin, 0x13C5C0) are (afs << 16) | entry; afs 0 in the high half
means AFS02 (LoadBin substitutes 2). Header: "AFS\\0", u32 count, then count x (u32 offset,
u32 size).

Usage: afs.py list <n>              entries of AFS0n
       afs.py get <fileno> <out>    write one entry (fileno as in the ELF tables)"""
import struct, sys

def entry(fileno, disc="disc/PS2"):
    afs, idx = fileno >> 16, fileno & 0xFFFF
    afs = afs or 2
    with open(f"{disc}/AFS{afs:02d}.AFS", "rb") as f:
        magic, n = struct.unpack("<4sI", f.read(8))
        assert magic == b"AFS\0" and idx < n, (magic, idx, n)
        f.seek(8 + idx * 8)
        off, size = struct.unpack("<II", f.read(8))
        f.seek(off)
        return f.read(size)

if __name__ == "__main__":
    if sys.argv[1] == "list":
        with open(f"disc/PS2/AFS{int(sys.argv[2]):02d}.AFS", "rb") as f:
            _, n = struct.unpack("<4sI", f.read(8))
            for i in range(n):
                print(i, *map(hex, struct.unpack("<II", f.read(8))))
    elif sys.argv[1] == "get":
        open(sys.argv[3], "wb").write(entry(int(sys.argv[2], 0)))
