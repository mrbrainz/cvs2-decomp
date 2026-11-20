#!/usr/bin/env python3
"""Compile one C file with ee-gcc (Docker image 'eegcc', see tools/libmatch/Dockerfile) and compare EVERY function
in the object against target splat .s files; prints the best-matching compiled function per target.
Usage: tools/libmatch/libgcc/libcmp.py <src.c> <cc> "<flags>" <target.s>... [-v]
Source dir is mounted at /w; compilers at $EEGCC_DIR (~/.cache/eegcc). Names are ignored
(SCE renamed fp-bit: dpadd = __adddf3 etc.), only normalized instruction streams compared."""
import os, re, subprocess, sys, difflib
sys.path.insert(0, os.path.dirname(__file__))
args = [a for a in sys.argv[1:] if a != "-v"]; V = "-v" in sys.argv
src, cc, flags, tgts = args[0], args[1], args[2], args[3:]
ccdir = os.environ.get("EEGCC_DIR", os.path.expanduser("~/.cache/eegcc"))
src = os.path.abspath(src); d, fn = os.path.dirname(src), os.path.basename(src)
if os.environ.get("LIBCMP_ROOT"):  # mount this dir at /w instead, so -I/w/... paths work
    d = os.path.abspath(os.environ["LIBCMP_ROOT"]); fn = os.path.relpath(src, d)
o = "obj/" + re.sub(r"\W", "_", f"{fn}.{cc}.{flags}")[:150] + ".o"
r = subprocess.run(["docker", "run", "--rm", "--platform", "linux/amd64", "-v", f"{ccdir}:/cc", "-v", f"{d}:/w", "-w", "/w",
    "eegcc", "sh", "-c", f"mkdir -p obj && PATH=/cc/{cc}/bin:$PATH ee-gcc -B/cc/{cc}/ee/bin/ -c {flags} {fn} -o /w/{o} && "
    f"mips-linux-gnu-objdump -dr -z --no-show-raw-insn -M no-aliases -EL {o}"], capture_output=True, text=True)
if r.returncode: print(r.stdout[-3000:] + r.stderr[-3000:]); sys.exit(1)
REGS = {"zero","at","v0","v1","a0","a1","a2","a3","t0","t1","t2","t3","t4","t5","t6","t7","s0","s1","s2","s3","s4","s5","s6","s7","t8","t9","gp","sp","fp","ra","s8"}
def norm(m, ops):
    ops = ops.replace("$", "").replace(" ", "")
    ops = re.sub(r"\bs8\b", "fp", ops)
    ops = re.sub(r"\((0x[0-9A-Fa-f]+)>>16\)", lambda x: hex(int(x.group(1), 16) >> 16), ops)
    ops = re.sub(r"\((0x[0-9A-Fa-f]+)&0xFFFF\)", lambda x: hex(int(x.group(1), 16) & 0xFFFF), ops)
    ops = re.sub(r"-?0x[0-9a-fA-F]+", lambda x: str(int(x.group(0), 16)), ops)
    if m in ("jal", "j") or m.startswith("b"):
        ops = ",".join(o for o in ops.split(",")[:-1] if o in REGS)
    ops = re.sub(r"%hi\([^)]*\)", "0", ops)
    ops = re.sub(r"%(lo|gp_rel)\(([^)+]*)(?:\+(0x[0-9A-Fa-f]+|\d+))?\)",
                 "0", ops)  # %lo/%gp_rel always 0: data layout is not compared
    if m == "lui": ops = ops.split(",")[0]
    r = f"{m} {ops}"
    r = {"sll zero,zero,0": "nop "}.get(r, r)
    r = re.sub(r"^(d?)negu (\w+),(\w+)$", r"\1subu \2,zero,\3", r)
    r = re.sub(r"^(mult|multu|div|divu) zero,", r"\1 ", r)
    r = re.sub(r"^beq zero,zero$", "b ", r)
    r = re.sub(r"^dli (\w+),(\d+)$", r"ori \1,zero,\2", r)
    r = re.sub(r"^(bne|beq) (\w+),zero$", lambda x: x.group(1)+"z "+x.group(2), r)
    return r
def strip(x):
    while x and x[-1] == "nop ": x.pop()
    return x
funcs, cur = {}, None
for l in r.stdout.splitlines():
    m = re.match(r"[0-9a-f]+ <(\S+)>:", l)
    if m: cur = m.group(1); funcs[cur] = []; continue
    if re.match(r"\s+[0-9a-f]+: R_", l):
        if not (re.search(r"R_MIPS_(LO16|GPREL16|LITERAL)", l) and cur and funcs[cur]): continue
        # relocated low half: zero the immediate (both sides), since data layout differs
        last = funcs[cur][-1]; funcs[cur][-1] = re.sub(r"(-?\d+)(\(\w+\))$|(?<=,)-?\d+$", lambda x: "0" + (x.group(2) or ""), last); continue
    m = re.match(r"\s+[0-9a-f]+:\s+(\S+)\s*(.*)", l)
    if m and cur: funcs[cur].append(norm(m.group(1), m.group(2).split("<")[0].strip()))
funcs = {k: strip(v) for k, v in funcs.items()}
def dcount(a, b): return sum(1 for x in difflib.unified_diff(a, b, lineterm="", n=0) if x[:1] in "+-" and x[:3] not in ("+++", "---"))
for t in tgts:
    a = []
    for l in open(t):
        m = re.match(r"\s+/\*.*?\*/\s+(\S+)\s*(.*)", l)
        if m: a.append(norm(m.group(1), re.sub(r"/\*.*?\*/", "", m.group(2))))
    a = strip(a)
    if not funcs: print("no funcs"); break
    best = min(funcs, key=lambda k: dcount(a, funcs[k]))
    n = dcount(a, funcs[best])
    print(f"{os.path.basename(t)[:-2]:24} {best:24} {'MATCH' if n == 0 else str(n)+' diff'} ({len(a)} insns)")
    if n and V: print("\n".join(list(difflib.unified_diff(a, funcs[best], lineterm="", n=1))[2:50]))
