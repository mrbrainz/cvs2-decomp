#!/usr/bin/env python3
"""D27: compile one TU the way Capcom's multi-file mwccps2.exe batch did, with helper_use_regs[0] already set.

mwccps2.exe 2.4.1.01 keeps the GPR mask of synthesized runtime-helper arguments in static
helper_use_regs[0] (VA 0x5355C8) and never clears it (empty loop at 0x4A24EB). In the original
`mwccps2.exe -O3,p -c a.c b.c ...` build it stayed 0x30 ($a0|$a1) for every TU after set_136DB0
(0x136DB0, the first 2-GPR-arg double helper, dpadd), so later fptosi/fptoui/litodp/_dpfle calls
mark $a0/$a1 used (NOTES.md "MWCC PS2 helper_use_regs[0] leak").

As a compiler (mwccgap --mwcc-path, no --use-wibo), argv is mwccgap's `-c FLAGS -o OUT SRC`:
we run `wibo mwccps2.exe FLAGS -o TMPDIR/ SEED.c SRC` (SEED.c: one double addition, emits dpadd),
drop SEED.o and move SRC's object to OUT. The seed never enters src/ or the build.

As a module: seeded(tu) says whether a TU is compiled this way (after set_136DB0 in
config/cvs2.yaml link order) and mwccgap_args(tu) gives the --mwcc-path/--use-wibo arguments.
MWCC_SEED=0 / MWCC_SEED=1 forces seeding off / on for every TU (experiments only)."""
import os, re, shutil, subprocess, sys, tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MWCC = "tools/compilers/mwcps2-2.4-001213/mwccps2.exe"
WIBO = "wibo-macos" if sys.platform == "darwin" else "wibo-x86_64"  # as tools/mwcc.sh
SEED_AFTER = "set_136DB0"  # first TU whose dpadd leaves 0x5355C8 = 0x30
SEED_NAME = "__mwcc_seed"
SEED_SRC = "double __mwcc_seed(double a, double b) { return a + b; }\n"
WRAPPER = "tools/mwcc_seeded.py"


def c_tus(yaml_text):
    """C subsegment names in link order (config/cvs2.yaml `- [0x..., c, NAME]`)."""
    return re.findall(r"^\s+- \[0x[0-9A-Fa-f]+, c, (\S+)\]", yaml_text, re.M)


_SEEDED = None


def seeded_from(yaml_text):
    """TUs linked after SEED_AFTER (SEED_AFTER itself starts clean and sets the mask)."""
    names = c_tus(yaml_text)
    if SEED_AFTER not in names:
        raise SystemExit(f"mwcc_seeded: {SEED_AFTER} not in config/cvs2.yaml")
    return frozenset(names[names.index(SEED_AFTER) + 1:])


def seeded_set():
    global _SEEDED
    if _SEEDED is None:
        _SEEDED = seeded_from(open(os.path.join(ROOT, "config/cvs2.yaml")).read())
    return _SEEDED


def seeded(tu):
    force = os.environ.get("MWCC_SEED")
    if force in ("0", "1"):
        return force == "1"
    return tu in seeded_set()


def cache_epoch(tu):
    """R199: suffix for TU-context score cache keys (diff_causes, matching.py bands). Seeded TUs compile
    differently from the pre-D27 build, so a score cached before the seeded build must not count as current."""
    return ":seeded" if seeded(tu) else ""


def mwccgap_args(tu):
    """mwccgap compiler arguments for TU (relative to the repo root, as the other tools run there)."""
    if seeded(tu):
        return f"--mwcc-path {WRAPPER}"
    return f"--mwcc-path {MWCC} --use-wibo --wibo-path tools/bin/{WIBO}"


def tu_of_asm(path):
    """TU name from asm/nonmatchings/<tu>/<fn>.s (None otherwise)."""
    m = re.search(r"asm/nonmatchings/([^/]+)/[^/]+\.s$", path)
    return m.group(1) if m else None


def parse_args(argv):
    """mwccgap's argv: flags..., -o OUT, SRC (last). Returns (flags, out, src)."""
    if len(argv) < 3 or "-o" not in argv:
        raise ValueError("usage: mwcc_seeded.py FLAGS -o OUT SRC")
    i = argv.index("-o")
    out, src = argv[i + 1], argv[-1]
    flags = argv[:i] + argv[i + 2:-1]
    if i + 1 == len(argv) - 1:
        raise ValueError("no source file after -o OUT")
    if os.path.splitext(os.path.basename(src))[0] == SEED_NAME:
        raise ValueError(f"source may not be named {SEED_NAME}.c")
    return flags, out, src


def main(argv):
    flags, out, src = parse_args(argv)
    tmp = tempfile.mkdtemp(prefix="mwcc-seeded-")
    try:
        seed = os.path.join(tmp, SEED_NAME + ".c")
        with open(seed, "w") as f:
            f.write(SEED_SRC)
        objdir = os.path.join(tmp, "obj")
        os.mkdir(objdir)
        cmd = [os.path.join(ROOT, "tools/bin", WIBO), os.path.join(ROOT, MWCC), *flags, "-o", objdir + "/", seed, src]
        env = dict(os.environ)
        env.setdefault("MWCIncludes", ".")
        r = subprocess.run(cmd, stdin=subprocess.DEVNULL, env=env)
        obj = os.path.join(objdir, os.path.splitext(os.path.basename(src))[0] + ".o")
        if r.returncode or not os.path.isfile(obj):
            return r.returncode or 1
        if os.path.exists(out):
            os.remove(out)
        shutil.move(obj, out)
        return 0
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == "__main__":
    try:
        sys.exit(main(sys.argv[1:]))
    except ValueError as e:
        sys.exit(f"mwcc_seeded: {e}")
