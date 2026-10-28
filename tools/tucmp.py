#!/usr/bin/env python3
"""Score a draft inside its TU without touching src/: tools/tucmp.py TU FN DRAFT.c [-v] [--base REV] [--sub "OLD=>NEW" ...]
Takes src/<TU>.c from git (HEAD, or --base), replaces INCLUDE_ASM(..., FN) with DRAFT.c via automatch._apply_one
(the integration splice), compiles with the ninja flags, and diffs FN only (cmpfn normalization).
Catches IPA effects (MWCC keeps regs live across calls to TU functions) that cmpfn alone cannot."""
import shlex
import re, subprocess, sys, os, tempfile
WIBO = "wibo-macos" if sys.platform == "darwin" else "wibo-x86_64"  # as tools/mwcc.sh
sys.argv, rest = sys.argv[:1], sys.argv[1:]
v = "-v" in rest; rest = [x for x in rest if x != "-v"]
base = "HEAD"
if "--base" in rest: i = rest.index("--base"); base = rest[i+1]; del rest[i:i+2]
subs = []
while "--sub" in rest: i = rest.index("--sub"); subs.append(rest[i+1].split("=>")); del rest[i:i+2]
tu, fn, draft = rest
src = subprocess.run(["git", "show", f"{base}:src/{tu}.c"], capture_output=True, text=True, check=True).stdout
for x, y in subs: assert x in src, x; src = src.replace(x, y)
pat = re.compile(r'INCLUDE_ASM\("asm/nonmatchings/[^"]+",\s*%s\);' % re.escape(fn))
assert pat.search(src), "no INCLUDE_ASM for " + fn
scratch = tempfile.mkdtemp(prefix="tucmp-", dir=os.environ.get("MATCH_SCRATCH"))
os.makedirs(scratch, exist_ok=True)
# Splice exactly as integration does (automatch._apply_one), so a rescore MATCH means the TU builds.
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import automatch as am
os.makedirs(f"{scratch}/draft"); open(f"{scratch}/draft/{fn}.c", "w").write(open(draft).read())
am.OUT = f"{scratch}/draft"
src = am._apply_one(src, tu, fn)
if src is None: print("draft has no definition of " + fn); print("compile"); sys.exit(1)
c = f"{scratch}/tu_{fn}.c"; o = f"{scratch}/tu_{fn}.o"
open(c, "w").write(src)
r = subprocess.run(f"MWCIncludes=. .venv/bin/python tools/mwccgap/mwccgap.py {shlex.quote(c)} {shlex.quote(o)} --mwcc-path tools/compilers/mwcps2-2.4-001213/mwccps2.exe --use-wibo --wibo-path tools/bin/{WIBO} --as-march r5900 --as-mabi o64 --macro-inc-path include/gap_prelude.inc -O3,p -c -Iinclude", shell=True, capture_output=True, text=True, stdin=subprocess.DEVNULL, timeout=300)
if r.returncode: print(r.stdout[-2000:] + r.stderr[-1000:]); print("compile"); sys.exit(1)
cf = open("tools/cmpfn.py").read()
g = {"re": re}; exec(cf[cf.index("def norm"):cf.index("a = []")], g); norm = g["norm"]
tgt = subprocess.run(f"grep -rl 'glabel {fn}$' asm/nonmatchings/{tu}", shell=True, capture_output=True, text=True).stdout.split()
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
if not a or not b:
    sys.exit("comparison failed: empty disassembly")
while a and a[-1].strip() == "nop": a.pop()
while b and b[-1].strip() == "nop": b.pop()
import difflib
diff = list(difflib.unified_diff(a, b, "target", "tu", lineterm="", n=1))
print(f"{tu}/{fn}: {'MATCH' if not diff else str(sum(1 for x in diff if x[:1] in '+-')-2)+' diff lines'}")
if diff and v: print("\n".join(diff[:int(os.environ.get("TUN","60"))]))
