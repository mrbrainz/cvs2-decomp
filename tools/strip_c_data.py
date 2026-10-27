#!/usr/bin/env python3
"""Cut data symbols listed in config/c_data.txt out of asm/data/*.s (they are in C now).

Each removed block is replaced by `.section <sec>.after_<name>`, so the asm that
followed it lands in its own section. configure.py (patch_ld) then links, per TU and
section: asm(<sec>), C(<sec>.<name1>), asm(<sec>.after_<name1>), C(<sec>.<name2>), ...
The C object's section is named by tools/name_c_data.py.
Usage: strip_c_data.py config/c_data.txt asm/data"""
import glob, os, sys

FLAGS = {"data": '"wa"', "rodata": '"a"', "sdata": '"wa"'}
names = {l.split("#")[0].strip() for l in open(sys.argv[1])} - {""}
for p in sorted(glob.glob(f"{sys.argv[2]}/*.s")):
    sec = os.path.basename(p).rsplit(".", 2)[1]
    lines = open(p).read().split("\n")
    out, skip, split = [], None, False
    for l in lines:
        if split and l.strip().startswith(".align"):
            # a split-off section starts at an unaligned address; the original padding
            # is already explicit (pad words), so .align would only add bytes. Kept for
            # the rest of the file on purpose: any later .align would raise the section's
            # alignment and move its start.
            continue
        if skip is None and l.startswith("nonmatching ") and l.split()[1] in names:
            skip = l.split()[1]
            if sec not in FLAGS:
                sys.exit(f"{p}: {skip}: section .{sec} not supported")
            continue
        if skip is not None:
            # cut only the symbol itself; padding after enddlabel belongs to what follows
            if l.strip() == f"enddlabel {skip}":
                out.append(f".section .{sec}.after_{skip}, {FLAGS[sec]}")
                skip, split = None, True
            continue
        out.append(l)
    if skip is not None:
        sys.exit(f"{p}: {skip}: no 'enddlabel {skip}'; file left unchanged")
    if len(out) != len(lines):
        open(p, "w").write("\n".join(out))
