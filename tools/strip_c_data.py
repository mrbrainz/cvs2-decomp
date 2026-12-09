#!/usr/bin/env python3
"""Cut data symbols listed in config/c_data.txt out of asm/data/*.s (they are in C now).

Each removed block is replaced by `.section <sec>.after_<name>`, so the asm that
followed it lands in its own section. configure.py (patch_ld) then links, per TU and
section: asm(<sec>), C(<sec>.<name1>), asm(<sec>.after_<name1>), C(<sec>.<name2>), ...
The C object's section is named by tools/name_c_data.py.
Usage: strip_c_data.py config/c_data.txt asm/data"""
import glob, os, re, sys

FLAGS = {"data": '"wa"', "rodata": '"a"', "sdata": '"wa"'}
UA = {".short": ".2byte", ".half": ".2byte", ".word": ".4byte"}
BAD = (".float", ".double", ".dword", ".quad", ".long")
symbols = {}
for line in open("config/symbol_addrs.txt"):
    m = re.match(r"(\w+) = 0x([0-9A-Fa-f]+);.*size:0x([0-9A-Fa-f]+)", line)
    if m:
        symbols[m[1]] = int(m[2], 16) + int(m[3], 16)


def data_end(lines):
    """Original address after the last of these lines, from splat's `/* off vram BYTES */` comments, or None.
    A string's byte comment (on the next line) includes its padding to 4, so it counts only once `.align 2` follows."""
    aligned = False
    for k in range(len(lines) - 1, -1, -1):
        l = lines[k].strip()
        if re.match(r"\.align\s+2$", l):
            aligned = True
        m = re.match(r"\.Lafter_(\w+):$", l)
        if m:
            return symbols.get(m[1])
        m = re.match(r"/\*\s*\w+\s+([0-9A-F]{8})\s+([0-9A-F]+)\s*\*/\s*\.(?:word|short|half|byte|float|double|dword)\b", l)
        if m:
            return int(m[1], 16) + len(m[2]) // 2
        m = re.match(r"/\*\s*([0-9A-F]+)\s*\*/$", l)
        if m:
            a = re.match(r"\s*/\*\s*\w+\s+([0-9A-F]{8})\s*\*/\s*\.asciz?\b", lines[k - 1]) if k else None
            return int(a[1], 16) + len(m[1]) // 2 if a and aligned and len(m[1]) % 8 == 0 else None
        if l and not re.match(r"\.align\b|(non)?matching\b|enddlabel\b|dlabel\b", l):
            return None
    return None


names = {l.split("#")[0].strip() for l in open(sys.argv[1])} - {""}
for p in sorted(glob.glob(f"{sys.argv[2]}/*.s")):
    sec = os.path.basename(p).rsplit(".", 2)[1]
    lines = open(p).read().split("\n")
    out, skip, split = [], None, None
    unaligned = False
    for l in lines:
        old = re.match(r"\.space \(-\(\(\. - \.Lafter_\w+\) \+ \d+\)\) & (\d+)$", l)
        if old and skip is None and data_end(out) is not None:
            # written by an earlier run of this script: many of these in one file make gas fail ("Infinite loop")
            out.append(f".space {-data_end(out) & int(old[1])}")
            continue
        if split and unaligned:
            # The after-section starts at an address that is not 4-aligned. gas
            # aligns .short/.word to the section start, so use the unaligned forms
            # to keep the following asm at its original addresses.
            m = re.match(r"(\s*(?:/\*.*?\*/\s*)?)(\.\w+)(\s.*|)$", l)
            if m and m[2] in BAD:
                sys.exit(f"{p}: {split}: {m[2]} after an unaligned cut is not supported")
            if m and m[2] in UA:
                l = m[1] + UA[m[2]] + m[3]
        if split and re.match(r"\s*\.align\s+\d+\s*$", l):
            # The split section starts at its original address, which need not
            # be aligned to later directives. Preserve their original padding
            # without increasing the new ELF section's alignment.
            power = int(l.split()[1])
            if symbols[split] % (1 << power) == 0:
                # The split section starts aligned to this power, so a plain
                # .align pads the same bytes. Keeping it avoids a chain of
                # self-referencing .space frags, which gas rejects as an
                # "Infinite loop" when there are many (win.rodata after anon_676).
                out.append(l)
                continue
            if data_end(out) is not None:
                out.append(f".space {-data_end(out) & ((1 << power) - 1)}")
                continue
            out.append(f".space (-((. - .Lafter_{split}) + {symbols[split]})) & {(1 << power) - 1}")
            continue
        if skip is None and l.startswith("nonmatching ") and l.split()[1] in names:
            skip = l.split()[1]
            if sec not in FLAGS:
                sys.exit(f"{p}: {skip}: section .{sec} not supported")
            continue
        if skip is not None:
            # cut only the symbol itself; padding after enddlabel belongs to what follows
            if l.strip() == f"enddlabel {skip}":
                if skip not in symbols:
                    sys.exit(f"{p}: {skip}: no original address and size")
                out.append(f".section .{sec}.after_{skip}, {FLAGS[sec]}")
                out.append(f".Lafter_{skip}:")
                skip, split = None, skip
                unaligned = symbols[split] % 4 != 0
            continue
        out.append(l)
    if skip is not None:
        sys.exit(f"{p}: {skip}: no 'enddlabel {skip}'; file left unchanged")
    if out != lines:
        open(p, "w").write("\n".join(out))
