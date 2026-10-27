#!/usr/bin/env python3
"""Compile one scratch C file and diff it against a splat .s (normalized: relocs, branch
targets, nop/b/bnez aliases). Usage:
  tools/cmpfn.py asm/nonmatchings/<tu>/<fn>.s <dir>/<fn>.c "-c -O3,p" [-v]
Runs MWCC with stdin=/dev/null (wibo blocks on an inherited tty stdin)."""
import shlex
import re, subprocess, sys
tgt, src, flags = sys.argv[1], sys.argv[2], sys.argv[3]
import os, tempfile
scratch = tempfile.mkdtemp(prefix="cmpfn-", dir=os.environ.get("MATCH_SCRATCH"))
os.makedirs(scratch, exist_ok=True)  # objects only; sources can live anywhere (e.g. try/)
fn = os.path.splitext(os.path.basename(src))[0]
WIBO = "wibo-macos" if sys.platform == "darwin" else "wibo-x86_64"  # as tools/mwcc.sh
def norm(m, ops):
    ops = ops.replace("$", "").replace(" ", "")
    # splat writes lui/ori immediates as (0xVALUE >> 16) / (0xVALUE & 0xFFFF)
    ops = re.sub(r"\((0x[0-9A-Fa-f]+)>>16\)", lambda x: hex(int(x.group(1), 16) >> 16), ops)
    ops = re.sub(r"\((0x[0-9A-Fa-f]+)&0xFFFF\)", lambda x: hex(int(x.group(1), 16) & 0xFFFF), ops)
    ops = re.sub(r"-?0x[0-9a-fA-F]+", lambda x: str(int(x.group(0), 16)), ops)
    if m in ("jal", "j") or m.startswith("b"):  # targets differ
        ops = ",".join(o for o in ops.split(",")[:-1] if o in REGS)  # last operand = target (may print as e.g. "a0")
    # relocated immediates: objdump shows the addend (0 for %hi), splat shows sym + 0xN
    ops = re.sub(r"%hi\([^)]*\)", "0", ops)
    ops = re.sub(r"%(lo|gp_rel)\(([^)+]*)(?:\+(0x[0-9A-Fa-f]+|\d+))?\)",
                 lambda x: str(int(x.group(3), 0)) if x.group(3) else "0", ops)
    if m in ("lui",): ops = ops.split(",")[0]
    r = f"{m} {ops}"
    r = {"sll zero,zero,0": "nop "}.get(r, r)
    r = re.sub(r"^(mult|multu|div|divu) zero,", r"\1 ", r)  # 3-operand form with rd=zero is the same encoding
    r = re.sub(r"^beq zero,zero$", "b ", r)
    r = re.sub(r"^dli (\w+),(\d+)$", r"ori \1,zero,\2", r)  # objdump's alias for ori rX,zero,imm
    r = re.sub(r"^(bne|beq) (\w+),zero$", lambda x: x.group(1)+"z "+x.group(2), r)
    return r
REGS = {"zero","at","v0","v1","a0","a1","a2","a3","t0","t1","t2","t3","t4","t5","t6","t7","s0","s1","s2","s3","s4","s5","s6","s7","t8","t9","gp","sp","fp","ra","s8"}
a = []
for l in open(tgt):
    m = re.match(r"\s+/\*.*?\*/\s+(\S+)\s*(.*)", l)
    if m: a.append(norm(m.group(1), re.sub(r"/\*.*?\*/", "", m.group(2))))
o = f"{scratch}/{fn}.o"
# Own process group + timeout: a hung wibo is killed with its children, not orphaned (CMPFN_TIMEOUT s).
p = subprocess.Popen(f"MWCIncludes=. .venv/bin/python tools/mwccgap/mwccgap.py {shlex.quote(src)} {shlex.quote(o)} --mwcc-path tools/compilers/mwcps2-2.4-001213/mwccps2.exe --use-wibo --wibo-path tools/bin/{WIBO} --as-march r5900 --as-mabi o64 --macro-inc-path include/gap_prelude.inc {flags} -Iinclude", shell=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, stdin=subprocess.DEVNULL, start_new_session=True)
try:
    out, _ = p.communicate(timeout=float(os.environ.get("CMPFN_TIMEOUT", "120")))
except subprocess.TimeoutExpired:
    os.killpg(p.pid, 9)
    p.communicate()
    print("compile timeout")
    sys.exit(1)
r = subprocess.CompletedProcess(p.args, p.returncode, out)
if r.returncode:  # MWCC's diagnostics on stdout, for callers that repair drafts (automatch.cast_repair)
    print(r.stdout)
    sys.exit(1)
def objdump(*sel):
    return subprocess.run(["mipsel-linux-gnu-objdump", "-d", "-z", "--no-show-raw-insn", "-M", "no-aliases", *sel, o],
                          capture_output=True, text=True, check=True).stdout
# Only fn: other functions in the object (statics, splice helpers) are not diffs. Whole object
# when the symbol is not found under that name.
d = objdump(f"--disassemble={fn}")
if not re.search(r"^\s+[0-9a-f]+:", d, re.M):
    d = objdump()
b = []
for l in d.splitlines():
    m = re.match(r"\s+[0-9a-f]+:\s+(\S+)\s*(.*)", l)
    if m:
        ops = re.sub(r"\(([a-z0-9]+)\)", r"(\1)", m.group(2)).split("<")[0].strip()
        b.append(norm(m.group(1), ops))
if not a or not b:
    sys.exit("comparison failed: empty disassembly")
while a and a[-1].strip() == "nop": a.pop()
while b and b[-1].strip() == "nop": b.pop()
import difflib
diff = list(difflib.unified_diff(a, b, "target", flags, lineterm="", n=1))
print(f"{flags}: {'MATCH' if not diff else str(sum(1 for x in diff if x[:1] in '+-')-2)+' diff lines'}")
if diff and "-v" in sys.argv: print("\n".join(diff[:60]))
