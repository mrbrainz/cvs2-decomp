#!/usr/bin/env python3
"""Compile one scratch C file and diff it against a splat .s (normalized: relocs, branch
targets leaving the function, nop/b/bnez aliases; intra-function branch offsets compared, R223). Usage:
  tools/cmpfn.py asm/nonmatchings/<tu>/<fn>.s <dir>/<fn>.c "-c -O3,p" [-v]
Runs MWCC with stdin=/dev/null (wibo blocks on an inherited tty stdin)."""
import shlex
from match_normalize import norm, compare_instructions, reconcile_large_relocations, annotate_branches, s_branch_offsets, objdump_branch_offsets
import re, subprocess, sys
tgt, src, flags = sys.argv[1], sys.argv[2], sys.argv[3]
import os, tempfile
scratch = tempfile.mkdtemp(prefix="cmpfn-", dir=os.environ.get("MATCH_SCRATCH"))
os.makedirs(scratch, exist_ok=True)  # objects only; sources can live anywhere (e.g. try/)
fn = os.path.splitext(os.path.basename(src))[0]
WIBO = "wibo-macos" if sys.platform == "darwin" else "wibo-x86_64"  # as tools/mwcc.sh
a = []
for l in open(tgt):
    m = re.match(r"\s+/\*.*?\*/\s+(\S+)\s*(.*)", l)
    if m: a.append(norm(m.group(1), re.sub(r"/\*.*?\*/", "", m.group(2))))
o = f"{scratch}/{fn}.o"
# Own process group + timeout: a hung wibo is killed with its children, not orphaned (CMPFN_TIMEOUT s).
py = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), ".venv/bin/python")
py_bin = py if (os.path.isfile(py) and os.access(py, os.X_OK)) else sys.executable
import mwcc_guard
mwcc_guard.refuse_if_stuck()
msg = mwcc_guard.precheck_message(open(src).read())
if msg:  # fail fast: drafts with undeclared names make MWCC hang (set MWCC_PRECHECK=0 to bypass)
    print(msg); print("compile"); sys.exit(1)
rc, out, timed_out = mwcc_guard.run_bounded(f"MWCIncludes=. {shlex.quote(py_bin)} tools/mwccgap/mwccgap.py {shlex.quote(src)} {shlex.quote(o)} --mwcc-path tools/compilers/mwcps2-2.4-001213/mwccps2.exe --use-wibo --wibo-path tools/bin/{WIBO} --as-march r5900 --as-mabi o64 --macro-inc-path include/gap_prelude.inc {flags} -Iinclude", float(os.environ.get("CMPFN_TIMEOUT", "120")), shell=True)
if timed_out:
    print("compile timeout")
    sys.exit(1)
r = subprocess.CompletedProcess([], rc, out)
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
a = annotate_branches(a, s_branch_offsets(open(tgt).read().splitlines()))
b = annotate_branches(b, objdump_branch_offsets(d))
try:
    dr = subprocess.run(["mipsel-linux-gnu-objdump", "-dr", "-z", "--no-show-raw-insn", "-M", "no-aliases", f"--disassemble={fn}", o], capture_output=True, text=True, check=True).stdout
    diff = compare_instructions(reconcile_large_relocations(open(tgt).read().splitlines(), dr.splitlines(), a, b), b, flags)
except ValueError as exc:
    sys.exit(str(exc))
print(f"{flags}: {'MATCH' if not diff else str(sum(1 for x in diff if x[:1] in '+-')-2)+' diff lines'}")
if diff and "-v" in sys.argv: print("\n".join(diff[:60]))
