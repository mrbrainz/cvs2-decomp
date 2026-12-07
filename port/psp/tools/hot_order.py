#!/usr/bin/env python3
"""Hot-routine ordering for the PSP link (ld --section-ordering-file).

    hot_order.py ELF HOT.TXT [HOT.TXT ...] -o port/psp/hot_order.ld [--budget KB] [--core KB]

ELF is a -DCVS2_PSP_HOTPROF=ON build's cvs2_psp (before psp-prxgen), HOT.TXT
the hot.txt files its runs wrote.  Functions are ranked by calls (summed over
the runs) and taken until --budget KB of code; the output puts their
.text.<name> sections first in .text, hottest first (one that does not fit is
passed over for smaller ones).

The default budget takes every called function, so code that is never called
(sorted by name after them) cannot move hot code when it changes.  Library
and asm code the counts cannot see (LIBS) goes in after the first --core KB,
and each data section starts at a fixed offset in an 8 KB period (0x2000,
the Allegrex I/D-cache way size; PHASES) so code-size changes do not move its
cache mapping.
"""
import argparse
import os
import shutil
import subprocess
import sys

LIBS = [
    "*libpspgu.a:*(.text)",
    "*libc.a:libc_a-memcpy.o(.text)",
    "*libc.a:libc_a-memset.o(.text)",
    "*libc.a:libc_a-memcmp.o(.text)",
]
HEAD = ["*psp_vfpu.o(.text)"]   # asm the counts cannot see, called several times per model
PHASES = [(".rodata", 0x1810), (".data", 0x1A00), (".bss", 0x1880)]


def find_psp_nm():
    env_pspdev = os.environ.get("PSPDEV")
    if env_pspdev:
        cand = os.path.join(env_pspdev, "bin", "psp-nm")
        if os.path.exists(cand):
            return cand
    root = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", ".."))
    for base in (
        os.path.join(root, "tools", "pspdev"),
        os.path.expanduser("~/Sites/mvc2-psp/private/toolchains/pspdev"),
        "/usr/local/pspdev",
        "/opt/pspdev",
    ):
        cand = os.path.join(base, "bin", "psp-nm")
        if os.path.exists(cand):
            return cand
    return shutil.which("psp-nm") or "psp-nm"


def parse_nm_output(text):
    by_addr = {}
    for line in text.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in "tT":
            by_addr.setdefault(int(p[0], 16), (p[3], int(p[1], 16)))
    return by_addr


def symbols(elf, nm_path=None):
    nm = nm_path or find_psp_nm()
    out = subprocess.run([nm, "-S", "--defined-only", elf], capture_output=True, text=True, check=True).stdout
    return parse_nm_output(out)


def load_hot_files(paths, ref_link):
    calls = {}
    for path in paths:
        with open(path) as f:
            header = f.readline().split()
            if len(header) < 2:
                continue
            ref = int(header[1], 16)
            delta = ref_link - ref
            for line in f:
                parts = line.split()
                if len(parts) < 2:
                    continue
                ad = int(parts[0], 16) + delta
                calls[ad] = calls.get(ad, 0) + int(parts[1])
    return calls


def rank_and_pack(syms, calls, budget_kb, core_kb):
    ranked, miss = [], 0
    for ad, n in sorted(calls.items(), key=lambda kv: (-kv[1], kv[0])):
        if ad not in syms:
            miss += 1
            continue
        name, size = syms[ad]
        if name.startswith("__cyg_profile") or name == "psp_hot_dump":
            continue
        ranked.append((name, size, n))

    out, used, seen = [], 0, set()
    budget_bytes = budget_kb * 1024
    for name, size, _n in ranked:
        if name in seen or used + size > budget_bytes:
            continue
        seen.add(name)
        out.append(name)
        used += size

    ncore, cu, cs = 0, 0, set()
    core_bytes = core_kb * 1024
    for name, size, _n in ranked:
        if name in cs or cu + size > core_bytes:
            continue
        cs.add(name)
        cu += size
        ncore += 1
    return out, ncore, used, miss


def write_linker_script(out_path, placed, ncore, used_bytes):
    with open(out_path, "w") as f:
        f.write(
            "/* Hot routines first in .text, by call count (port/psp/tools/hot_order.py,\n"
            " * %d functions, %d KB) */\n" % (len(placed), used_bytes // 1024)
        )
        f.write(".text : {\n")
        for lib in HEAD:
            f.write("  %s\n" % lib)
        libs_written = False
        for k, name in enumerate(placed):
            f.write("  *(.text.%s)\n" % name)
            if k + 1 == ncore:
                f.write("  /* Library and asm code the call counts cannot see */\n")
                for lib in LIBS:
                    f.write("  %s\n" % lib)
                libs_written = True
        if not libs_written:
            f.write("  /* Library and asm code the call counts cannot see */\n")
            for lib in LIBS:
                f.write("  %s\n" % lib)
        f.write("}\n")
        f.write(
            "/* Each data section starts at a fixed offset in an 8 KB period (0x2000,\n"
            " * the cache way size), so code-size changes do not move its cache mapping */\n"
        )
        for sec, ph in PHASES:
            f.write("%s : {\n  . = ALIGN(0x2000) + 0x%X;\n}\n" % (sec, ph))


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("elf")
    ap.add_argument("hot", nargs="+")
    ap.add_argument("-o", "--out", required=True)
    ap.add_argument("--budget", type=int, default=4096, help="KB of code to place first")
    ap.add_argument("--core", type=int, default=96, help="KB of the hottest code before LIBS")
    a = ap.parse_args(argv)

    syms = symbols(a.elf)
    ref_link = next((ad for ad, (n, _) in syms.items() if n == "psp_hot_dump"), None)
    if ref_link is None:
        sys.exit("psp_hot_dump not in the ELF: not a CVS2_PSP_HOTPROF build")

    calls = load_hot_files(a.hot, ref_link)
    placed, ncore, used, miss = rank_and_pack(syms, calls, a.budget, a.core)
    write_linker_script(a.out, placed, ncore, used)
    print("%d functions, %d KB placed (of %d counted, %d unmapped)" % (len(placed), used // 1024, len(calls), miss))


if __name__ == "__main__":
    main()
