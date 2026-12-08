#!/usr/bin/env python3
"""Score a draft inside its TU without touching src/: tools/tucmp.py TU FN DRAFT.c [-v] [--base REV] [--sub "OLD=>NEW" ...]
  [--record OWNER TOKEN]  R232: also write the result as a kind='tucmp' attempt on that claim (matching.db)
  [--spliced] [--asm FILE] [--json FILE]  R162 (tools/match_workbench.py): --srcfile already holds the draft in place;
                          target .s to use; structured result. TUCMP_TIMEOUT: compile limit in seconds (300).
Takes src/<TU>.c from git (HEAD, or --base), replaces INCLUDE_ASM(..., FN) with DRAFT.c via automatch._apply_one
(the integration splice), compiles with the ninja flags, and diffs FN only (cmpfn normalization).
Catches IPA effects (MWCC keeps regs live across calls to TU functions) that cmpfn alone cannot."""
import shlex
from match_normalize import norm, compare_instructions, reconcile_large_relocations, annotate_branches, s_branch_offsets, objdump_branch_offsets
import re, subprocess, sys, os, tempfile
sys.argv, rest = sys.argv[:1], sys.argv[1:]
v = "-v" in rest; rest = [x for x in rest if x != "-v"]
base = "HEAD"
if "--base" in rest: i = rest.index("--base"); base = rest[i+1]; del rest[i:i+2]
srcfile = None
if "--srcfile" in rest: i = rest.index("--srcfile"); srcfile = rest[i+1]; del rest[i:i+2]
record = None
if "--record" in rest: i = rest.index("--record"); record = rest[i+1:i+3]; del rest[i:i+3]
spliced = "--spliced" in rest; rest = [x for x in rest if x != "--spliced"]
asmfile = jsonfile = None
if "--asm" in rest: i = rest.index("--asm"); asmfile = rest[i+1]; del rest[i:i+2]
if "--json" in rest: i = rest.index("--json"); jsonfile = rest[i+1]; del rest[i:i+2]
subs = []
while "--sub" in rest: i = rest.index("--sub"); subs.append(rest[i+1].split("=>")); del rest[i:i+2]
tu, fn, draft = rest


def recorded(result):
    """R232: write the score to the claim; a recording failure is reported, never changes the score or exit code."""
    if not record:
        return
    try:
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import matching
        matching.record_tucmp(matching.Queue(matching.default_queue()), f"{tu}/{fn}", record[0], record[1], result,
                              open(draft).read())
    except Exception as exc:  # noqa: BLE001
        print(f"tucmp: not recorded ({exc})", file=sys.stderr)


def to_json(**result):
    if jsonfile:
        import json
        with open(jsonfile, "w") as f:
            json.dump(result, f)


def compile_failed(why=""):
    to_json(result="compile", error=why.strip())
    recorded("compile"); sys.exit(1)


src = open(srcfile).read() if srcfile else subprocess.run(["git", "show", f"{base}:src/{tu}.c"], capture_output=True, text=True, check=True).stdout
for x, y in subs: assert x in src, x; src = src.replace(x, y)
pat = re.compile(r'INCLUDE_ASM\("asm/nonmatchings/[^"]+",\s*%s\);' % re.escape(fn))
assert spliced or pat.search(src), "no INCLUDE_ASM for " + fn
scratch = tempfile.mkdtemp(prefix="tucmp-", dir=os.environ.get("MATCH_SCRATCH"))
os.makedirs(scratch, exist_ok=True)
# Splice exactly as integration does (automatch._apply_one), so a rescore MATCH means the TU builds.
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import automatch as am
try:
    src = src if spliced else am.splice_draft(src, tu, fn, draft)
except ValueError as error:  # R222: e.g. a helper the TU already defines
    print(error); print("compile"); compile_failed(str(error))
if src is None: print("draft has no definition of " + fn); print("compile"); compile_failed("draft has no definition of " + fn)
c = f"{scratch}/tu_{fn}.c"; o = f"{scratch}/tu_{fn}.o"
open(c, "w").write(src)
import mwcc_guard, mwcc_seeded  # D27: TUs after set_136DB0 compile seeded (NOTES.md)
mwcc_guard.refuse_if_stuck()
msg = mwcc_guard.precheck_message(open(draft).read(), src)
if msg:
    print(msg); print("compile"); compile_failed(msg)
rc, out, timed_out = mwcc_guard.run_bounded(f"MWCIncludes=. .venv/bin/python tools/mwccgap/mwccgap.py {shlex.quote(c)} {shlex.quote(o)} {mwcc_seeded.mwccgap_args(tu)} --as-march r5900 --as-mabi o64 --macro-inc-path include/gap_prelude.inc -O3,p -c -Iinclude", float(os.environ.get("TUCMP_TIMEOUT", "300")), shell=True)
if timed_out:
    print("compile timeout"); compile_failed("compile timeout")
r = subprocess.CompletedProcess([], rc, out, "")
if r.returncode:
    out = r.stdout + r.stderr
    end = out.find("Errors caused tool to abort.")  # MWCC's message, not the traceback after it
    why = out[max(0, end - 2000):end + 28] if end >= 0 else r.stdout[-2000:] + r.stderr[-1000:]
    print(why); print("compile"); compile_failed(why)
tgt = [asmfile] if asmfile else subprocess.run(f"grep -rl 'glabel {fn}$' asm/nonmatchings/{tu}", shell=True, capture_output=True, text=True).stdout.split()
if not tgt:
    sys.exit(f"tucmp: no asm for {fn} under asm/nonmatchings/{tu}")
tgt = tgt[0]
a = []
for l in open(tgt):
    m = re.match(r"\s+/\*.*?\*/\s+(\S+)\s*(.*)", l)
    if m: a.append(norm(m.group(1), re.sub(r"/\*.*?\*/", "", m.group(2))))
d = subprocess.run(["mipsel-linux-gnu-objdump", "-d", "-z", "--no-show-raw-insn", "-M", "no-aliases", f"--disassemble={fn}", o], capture_output=True, text=True, check=True).stdout
b = []
for l in d.splitlines():
    m = re.match(r"\s+[0-9a-f]+:\s+(\S+)\s*(.*)", l)
    if m: b.append(norm(m.group(1), re.sub(r"\(([a-z0-9]+)\)", r"(\1)", m.group(2)).split("<")[0].strip()))
a = annotate_branches(a, s_branch_offsets(open(tgt).read().splitlines()))
b = annotate_branches(b, objdump_branch_offsets(d))
dr = subprocess.run(["mipsel-linux-gnu-objdump", "-dr", "-z", "--no-show-raw-insn", "-M", "no-aliases", f"--disassemble={fn}", o], capture_output=True, text=True, check=True).stdout
try:
    diff = compare_instructions(reconcile_large_relocations(open(tgt).read().splitlines(), dr.splitlines(), a, b), b, "tu")
except ValueError as exc:
    sys.exit(str(exc))
import lui_check
lt, lc = lui_check.mismatches(open(tgt).read().splitlines(), dr.splitlines())
lines = sum(1 for x in diff if x[:1] in '+-') - 2
to_json(result='MATCH' if not diff else 'diff', diff=max(lines, 0), target=a, compiled=b, objdump=dr, lui=[lt, lc])
print(f"{tu}/{fn}: {'MATCH' if not diff else str(lines)+' diff lines'}")
recorded('MATCH' if not diff else f'diff={lines}')
if lt or lc: print("LUI MISMATCH: target-only " + ",".join(f"0x{x:04X}" for x in lt) + " draft-only " + ",".join(f"0x{x:04X}" for x in lc))
if diff and v: print("\n".join(diff[:int(os.environ.get("TUN","60"))]))
