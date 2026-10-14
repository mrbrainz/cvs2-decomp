#!/usr/bin/env python3
"""Remove data symbols listed in config/c_data.txt from asm/data/*.s (they are in C now).
Usage: strip_c_data.py config/c_data.txt asm/data"""
import glob, sys

names = {l.strip() for l in open(sys.argv[1]) if l.strip() and not l.startswith("#")}
for p in glob.glob(f"{sys.argv[2]}/*.s"):
    lines = open(p).read().split("\n")
    out, skip = [], False
    for l in lines:
        if l.startswith("nonmatching "):
            skip = l.split()[1] in names
        if not skip:
            out.append(l)
    if len(out) != len(lines):
        open(p, "w").write("\n".join(out))
