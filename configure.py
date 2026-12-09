#!/usr/bin/env python3
"""Generate build.ninja. Usage: .venv/bin/python configure.py [--split]"""
import argparse, glob, json, os, re, subprocess, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "tools"))
import mwcc_seeded  # noqa: E402

ROOT = os.path.dirname(os.path.abspath(__file__))
PY = ".venv/bin/python"
BASENAME = "SLUS_202.46"
TARGET = f"disc/{BASENAME}"
MWCC_FLAGS = "-O3,p -c"  # see NOTES.md "Compiler flags"
CROSS = "mipsel-linux-gnu-"
AS_FLAGS = "-EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -Iinclude"
# Per-TU data asm (asm/data): the bytes already carry the original layout, so drop
# GNU as's default 16-byte section alignment, which would pad between objects.
DATA_ALIGN1 = " ".join(f"--set-section-alignment {s}=1" for s in
                       (".data", ".rodata", ".sdata", ".sbss", ".bss"))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--split", action="store_true", help="re-run splat first")
    a = ap.parse_args()
    os.chdir(ROOT)
    if a.split or not os.path.exists(f"build/{BASENAME}.ld.orig"):
        if os.path.exists(f"build/{BASENAME}.ld.orig"):
            os.remove(f"build/{BASENAME}.ld.orig")
        subprocess.check_call([".venv/bin/splat", "split", "config/cvs2.yaml"])
        subprocess.check_call([PY, "-I", "tools/fix_vu0.py", "asm"])
        subprocess.check_call([PY, "-I", "tools/fix_jtbl.py", "asm/data"])
        subprocess.check_call([PY, "-I", "tools/strip_c_data.py", "config/c_data.txt", "asm/data"])
        drop_matched_asm()

    patch_ld(f"build/{BASENAME}.ld")
    n = []
    w = n.append
    w(f"""cflags = {MWCC_FLAGS} -Iinclude
rule cc
  command = MWCIncludes=. {PY} tools/mwccgap/mwccgap.py $in $out $mwcc --as-march r5900 --as-mabi o64 --macro-inc-path include/gap_prelude.inc $cflags && {PY} -I tools/fix_align.py $out config/symbol_addrs.txt && {PY} -I tools/name_c_data.py $out {TARGET} config/symbol_addrs.txt
  description = cc $in
rule as
  command = {CROSS}as {AS_FLAGS} -o $out $in && {CROSS}objcopy {DATA_ALIGN1} $extra_align $out
  description = as $in
rule bin
  command = printf '.section .data, "wa"\\n.incbin "%s"\\n' $in | {CROSS}as {AS_FLAGS} -o $out -
  description = bin $in
rule bin128
  command = printf '.section .data, "wa"\\n.balign 128\\n.incbin "%s"\\n' $in | {CROSS}as {AS_FLAGS} -o $out -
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
        seed = mwcc_seeded.seeded(stem)  # D27: multi-file helper_use_regs[0] state (NOTES.md)
        w(f"build {o}: cc {c} | include/common.h include/plw.h include/groove.h include/input.h include/states.h include/anim.h include/chars.h include/sp_ids.h include/gap_prelude.inc tools/name_c_data.py include/macro.inc {' '.join(asm)}"
          + (f" {mwcc_seeded.WRAPPER}" if seed else "") + f"\n  mwcc = {mwcc_seeded.mwccgap_args(stem)}")
    for s in sorted(glob.glob("asm/data/*.s")):
        o = f"build/{s}.o"
        objs.append(o)
        # sections split off by strip_c_data.py need the same alignment fix
        extra = " ".join(f"--set-section-alignment {x}=1" for x in
                         re.findall(r"^\.section (\S+),", open(s).read(), re.M))
        w(f"build {o}: as {s}" + (f"\n  extra_align = {extra}" if extra else ""))
    for b in sorted(glob.glob("assets/*.bin")):
        o = f"build/{b}.o"
        objs.append(o)
        # vutext starts on a 128-byte boundary; the pad before it was trailing nops of usbKbConnectChk.s
        w(f"build {o}: {'bin128' if b.endswith('/vutext.bin') else 'bin'} {b}")
    ld = f"build/{BASENAME}.ld"
    w(f"build build/{BASENAME}.elf: ld | {' '.join(objs)} {ld}\n  ldscript = {ld}")
    w(f"build build/{BASENAME}: objcopy build/{BASENAME}.elf")
    w(f"build build/{BASENAME}.ok: check build/{BASENAME}")
    w(f"default build/{BASENAME}.ok\n")
    with open("build.ninja", "w") as f:
        f.write("\n".join(n))
    write_objdiff()


def drop_matched_asm():
    """splat regenerates asm/nonmatchings/<tu>/<fn>.s for functions already in C; remove them."""
    for c in glob.glob("src/*.c"):
        tu = os.path.splitext(os.path.basename(c))[0]
        used = set(re.findall(r'INCLUDE_ASM\("asm/nonmatchings/[^"]+", (\w+)\)', open(c).read()))
        for s in glob.glob(f"asm/nonmatchings/{tu}/*.s"):
            if os.path.splitext(os.path.basename(s))[0] not in used:
                os.remove(s)


def patch_ld(path):
    """Interleave C-defined data with the TU's asm data (see tools/strip_c_data.py).

    For `build/asm/data/<tu>.<sec>.s.o(.<sec>);` whose asm has `.section .<sec>.after_<name>`
    markers, emit asm(.<sec>), C(.<sec>.<name>), asm(.<sec>.after_<name>), ... in file
    order. Rebuilt from a pristine copy (<path>.orig) so it is idempotent."""
    orig = path + ".orig"
    if not os.path.exists(orig):
        os.replace(path, orig) if os.path.exists(path) else None
    s = open(orig).read()
    pat = re.compile(r"^(\s*)build/asm/data/(\S+)\.(data|rodata|sdata)\.s\.o\(\.\3\);$", re.M)

    def sub(m):
        ind, tu, sec = m.groups()
        asm = f"asm/data/{tu}.{sec}.s"
        cuts = re.findall(rf"^\.section \.{sec}\.after_(\S+),", open(asm).read(), re.M) if os.path.exists(asm) else []
        out = [m.group(0)]
        for nm in cuts:
            out.append(f"{ind}build/src/{tu}.c.o(.{sec}.{nm});")
            out.append(f"{ind}build/asm/data/{tu}.{sec}.s.o(.{sec}.after_{nm});")
        return "\n".join(out)
    open(path, "w").write(pat.sub(sub, s))


def write_objdiff():
    """objdiff.json: one unit per c subsegment in config/cvs2.yaml."""
    names = re.findall(r"^\s+- \[0x[0-9A-Fa-f]+, c, (\S+)\]", open("config/cvs2.yaml").read(), re.M)
    cfg = {
        "$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
        "custom_make": "ninja", "build_target": False, "build_base": True,
        "watch_patterns": ["*.c", "*.h"],
        "units": [{"name": u, "target_path": f"expected/build/src/{u}.c.o",
                   "base_path": f"build/src/{u}.c.o", "metadata": {"source_path": f"src/{u}.c"}}
                  for u in names],
    }
    with open("objdiff.json", "w") as f:
        json.dump(cfg, f, indent=2)
        f.write("\n")


if __name__ == "__main__":
    main()
