#!/usr/bin/env python3
"""Generate build.ninja. Usage: .venv/bin/python configure.py [--split]"""
import argparse, glob, os, subprocess, sys

ROOT = os.path.dirname(os.path.abspath(__file__))
PY = ".venv/bin/python"
BASENAME = "SLUS_202.46"
TARGET = f"disc/{BASENAME}"
MWCC_FLAGS = "-O4 -c"  # UNVERIFIED: -O3/-O4 both match so far
CROSS = "mipsel-linux-gnu-"
AS_FLAGS = "-EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -Iinclude"
WIBO = "wibo-macos" if sys.platform == "darwin" else "wibo-x86_64"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--split", action="store_true", help="re-run splat first")
    a = ap.parse_args()
    os.chdir(ROOT)
    if a.split or not os.path.exists(f"build/{BASENAME}.ld"):
        subprocess.check_call([".venv/bin/splat", "split", "config/cvs2.yaml"])
        subprocess.check_call([PY, "-I", "tools/fix_vu0.py", "asm"])
        subprocess.check_call([PY, "-I", "tools/fix_jtbl.py", "asm/data"])

    n = []
    w = n.append
    w(f"""cflags = {MWCC_FLAGS} -Iinclude
rule cc
  command = MWCIncludes=. {PY} tools/mwccgap/mwccgap.py $in $out --mwcc-path tools/compilers/mwcps2-2.4-001213/mwccps2.exe --use-wibo --wibo-path tools/bin/{WIBO} --as-march r5900 --as-mabi o64 --macro-inc-path include/gap_prelude.inc $cflags && {PY} -I tools/fix_align.py $out config/symbol_addrs.txt
  description = cc $in
rule as
  command = {CROSS}as {AS_FLAGS} -o $out $in
  description = as $in
rule bin
  command = printf '.section .data, "wa"\\n.incbin "%s"\\n' $in | {CROSS}as {AS_FLAGS} -o $out -
  description = bin $in
rule ld
  command = {CROSS}ld -EL -T config/undefined_syms_auto.txt -T config/undefined_funcs_auto.txt -T $ldscript -Map build/{BASENAME}.map --no-check-sections -o $out
  description = ld $out
rule objcopy
  command = {CROSS}objcopy -O binary $in $out
rule check
  command = {PY} -I tools/check.py $in {TARGET} && touch $out
  description = check $in
""")
    objs = []
    for c in sorted(glob.glob("src/**/*.c", recursive=True)):
        o = f"build/{c}.o"
        objs.append(o)
        # INCLUDE_ASM files are implicit inputs (mwccgap emits no depfile)
        stem = os.path.splitext(os.path.basename(c))[0]
        asm = sorted(glob.glob(f"asm/nonmatchings/{stem}/*.s"))
        w(f"build {o}: cc {c} | include/common.h include/plw.h include/gap_prelude.inc include/macro.inc {' '.join(asm)}")
    for s in sorted(glob.glob("asm/data/*.s")):
        o = f"build/{s}.o"
        objs.append(o)
        w(f"build {o}: as {s}")
    for b in sorted(glob.glob("assets/*.bin")):
        o = f"build/{b}.o"
        objs.append(o)
        w(f"build {o}: bin {b}")
    ld = f"build/{BASENAME}.ld"
    w(f"build build/{BASENAME}.elf: ld | {' '.join(objs)} {ld}\n  ldscript = {ld}")
    w(f"build build/{BASENAME}: objcopy build/{BASENAME}.elf")
    w(f"build build/{BASENAME}.ok: check build/{BASENAME}")
    w(f"default build/{BASENAME}.ok\n")
    with open("build.ninja", "w") as f:
        f.write("\n".join(n))


if __name__ == "__main__":
    main()
