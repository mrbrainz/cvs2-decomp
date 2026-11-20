#!/usr/bin/env python3
"""EE-GCC variant of tools/cmpfn.py: compile one C file with a decomp.me ee-gcc build (in Docker,
linux/amd64 + libc6:i386, image 'eegcc' from tools/libmatch/Dockerfile) and diff vs a splat .s.
Usage (from repo root): tools/libmatch/gcccmp.py <asm .s> <file.c> <compiler-dir> "<flags>" [-v]
  compiler-dir: under $EEGCC_DIR (default ~/.cache/eegcc), e.g. ee-gcc2.9-991111
Assembles with the compiler's own bundled `as` (delay-slot filling must be the old gas's).
Importable: target(asm), objdump_fns(o), diff_count(a, b)."""
import os, re, subprocess, sys, difflib
CCDIR = os.environ.get("EEGCC_DIR", os.path.expanduser("~/.cache/eegcc"))
REGS = {"zero","at","v0","v1","a0","a1","a2","a3","t0","t1","t2","t3","t4","t5","t6","t7","s0","s1","s2","s3","s4","s5","s6","s7","t8","t9","gp","sp","fp","ra","s8"}


def docker(mounts, cmd):
    v = sum((["-v", f"{h}:{c}"] for h, c in mounts), [])
    return subprocess.run(["docker", "run", "--rm", "--platform", "linux/amd64", "-v", f"{CCDIR}:/cc", *v,
                           "eegcc", "sh", "-c", cmd], capture_output=True, text=True)


def gcc_cmd(cc, flags, src, o, inc=""):
    return f"PATH=/cc/{cc}/bin:$PATH ee-gcc -B/cc/{cc}/ee/bin/ {inc} -c {flags} {src} -o {o}"


def norm(m, ops):  # same normalization as tools/cmpfn.py
    ops = ops.replace("$", "").replace(" ", "")
    ops = re.sub(r"\((0x[0-9A-Fa-f]+)>>16\)", lambda x: hex(int(x.group(1), 16) >> 16), ops)
    ops = re.sub(r"\((0x[0-9A-Fa-f]+)&0xFFFF\)", lambda x: hex(int(x.group(1), 16) & 0xFFFF), ops)
    ops = re.sub(r"-?0x[0-9a-fA-F]+", lambda x: str(int(x.group(0), 16)), ops)
    if m in ("jal", "j") or m.startswith("b"):
        ops = ",".join(o for o in ops.split(",")[:-1] if o in REGS)
    ops = re.sub(r"%hi\([^)]*\)", "0", ops)
    ops = re.sub(r"%(lo|gp_rel)\(([^)+]*)(?:\+(0x[0-9A-Fa-f]+|\d+))?\)",
                 lambda x: str(int(x.group(3), 0)) if x.group(3) else "0", ops)
    if m == "lui": ops = ops.split(",")[0]
    r = f"{m} {ops}"
    r = {"sll zero,zero,0": "nop "}.get(r, r)
    r = re.sub(r"^(mult|multu|div|divu) zero,", r"\1 ", r)
    r = re.sub(r"^beq zero,zero$", "b ", r)
    r = re.sub(r"^dli (\w+),(\d+)$", r"ori \1,zero,\2", r)
    r = re.sub(r"^(bne|beq) (\w+),zero$", lambda x: x.group(1)+"z "+x.group(2), r)
    return r


def strip(x):
    while x and x[-1] == "nop ": x.pop()
    return x


def target(asm):
    a = []
    for l in open(asm):
        m = re.match(r"\s+/\*.*?\*/\s+(\S+)\s*(.*)", l)
        if m: a.append(norm(m.group(1), re.sub(r"/\*.*?\*/", "", m.group(2))))
    return strip(a)


def objdump_fns(o):
    """{function name: normalized insns} for every function in an object."""
    dis = subprocess.run(["mipsel-linux-gnu-objdump", "-d", "-z", "--no-show-raw-insn", "-M", "no-aliases", o],
                         capture_output=True, text=True).stdout
    fns, cur = {}, None
    for l in dis.splitlines():
        h = re.match(r"[0-9a-f]+ <([^>]+)>:", l)
        if h: cur = fns.setdefault(h.group(1), [])
        m = re.match(r"\s+[0-9a-f]+:\s+(\S+)\s*(.*)", l)
        if m and cur is not None: cur.append(norm(m.group(1), m.group(2).split("<")[0].strip()))
    return {k: strip(v) for k, v in fns.items()}


def diff_count(a, b):
    d = list(difflib.unified_diff(a, b, lineterm="", n=1))
    return 0 if not d else sum(1 for x in d if x[:1] in "+-") - 2, d


if __name__ == "__main__":
    tgt, src, cc, flags = sys.argv[1:5]
    src = os.path.abspath(src); d, fn = os.path.dirname(src), os.path.basename(src)
    o = os.path.splitext(fn)[0] + f".{cc}.o"
    inc = os.path.abspath(os.path.join(os.path.dirname(__file__), "include"))
    mounts, incflag = [(d, "/w")], ""
    if os.path.isdir(inc):  # optional shared headers in tools/libmatch/include
        mounts.append((inc, "/inc")); incflag = "-I/inc"
    r = docker(mounts, f"cd /w && " + gcc_cmd(cc, flags, fn, o, incflag))
    if r.returncode: print(r.stdout + r.stderr); sys.exit(1)
    name = os.path.splitext(os.path.basename(tgt))[0]
    fns = objdump_fns(os.path.join(d, o))
    os.remove(os.path.join(d, o))
    n, diff = diff_count(target(tgt), fns.get(name, []))
    print(f"{cc} {flags}: {'MATCH' if not n else str(n)+' diff lines'}")
    if diff and "-v" in sys.argv: print("\n".join(diff[:60]))
