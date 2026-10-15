#!/usr/bin/env python3
"""Compile matched game C (src/, read-only) for the host, link against libport_shims.a,
and report undefined symbols = functions/data still needed (unmatched asm, or a missing shim).

Output: build/port_report.txt (and a summary on stdout)."""
import argparse, concurrent.futures as cf, os, re, shlex, subprocess, sys
from collections import defaultdict

ap = argparse.ArgumentParser()
ap.add_argument("--cc", default="clang"); ap.add_argument("--cflags", default="")
ap.add_argument("--build", default="build"); ap.add_argument("--src", default="../src")
ap.add_argument("-j", type=int, default=os.cpu_count() or 4)
a = ap.parse_args()

objdir = os.path.join(a.build, "game"); os.makedirs(objdir, exist_ok=True)
srcs = sorted(f for f in os.listdir(a.src) if f.endswith(".c"))
cflags = shlex.split(a.cflags)

def compile_one(f):
    src = os.path.join(a.src, f); obj = os.path.join(objdir, f[:-2] + ".o")
    if os.path.exists(obj) and os.path.getmtime(obj) >= os.path.getmtime(src):
        return f, obj, ""
    r = subprocess.run([a.cc, *cflags, "-c", src, "-o", obj], capture_output=True, text=True)
    if r.returncode:
        if os.path.exists(obj): os.remove(obj)
        return f, None, r.stderr
    return f, obj, ""

ok, failed = [], {}
with cf.ThreadPoolExecutor(a.j) as ex:
    for f, obj, err in ex.map(compile_one, srcs):
        if obj: ok.append(obj)
        else: failed[f] = err

# Count asm (unmatched) vs C function bodies per TU
asm_re = re.compile(r'^\s*INCLUDE_ASM\(\s*"[^"]*"\s*,\s*(\w+)\s*\)', re.M)
asm_funcs = {}
for f in srcs:
    for n in asm_re.findall(open(os.path.join(a.src, f), errors="replace").read()):
        asm_funcs[n] = f

def nm(path, flags):
    r = subprocess.run(["nm", *flags, path], capture_output=True, text=True)
    return r.stdout.splitlines()

defined, refs = set(), defaultdict(set)
for obj in ok:
    tu = os.path.basename(obj)[:-2]
    for line in nm(obj, ["-g"]):
        p = line.split()
        if len(p) >= 2 and p[-2] == "U": refs[p[-1]].add(tu)
        elif len(p) >= 3 and p[-2] in "TDBSC": defined.add(p[-1])
c_funcs = {l.split()[-1] for o in ok for l in nm(o, ["-g"]) if len(l.split()) >= 3 and l.split()[-2] in "Tt"}

# Resolve: undefined in game objs minus game-defined minus shim/host names from symbols.txt.
# (Game TUs are 32-bit ELF objects, so the host linker can't be used directly.)
shim_names, host_names = set(), set()
for line in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "symbols.txt")):
    line = line.split("#")[0].strip()
    m = re.match(r"\[(\w+)\]\s*(.*)", line)
    if not m: continue
    names = {t.rstrip("*").partition(":")[0] for t in m.group(2).split()}
    (host_names if m.group(1).startswith("host") else shim_names).update(names)
ignore = {"_GLOBAL_OFFSET_TABLE_"}
undef = sorted(s for s in refs if s not in defined and s not in shim_names and s not in host_names and s not in ignore)
dups = sorted(defined & shim_names)
# symbol_addrs.txt says which names are functions (type:func); everything else is data.
sym_funcs = set()
sa = os.path.join(a.src, "..", "config", "symbol_addrs.txt")
if os.path.exists(sa):
    for line in open(sa):
        if "type:func" in line: sym_funcs.add(line.split("=")[0].strip())
cat_asm = [s for s in undef if s in asm_funcs]
cat_func = [s for s in undef if s not in asm_funcs and s in sym_funcs]
cat_fail = [s for s in undef if s not in asm_funcs and s not in sym_funcs]

out = []
w = out.append
w("# Port progress report (host build of matched C)\n")
w(f"TUs compiled: {len(ok)}/{len(srcs)}   failed: {len(failed)}")
w(f"Functions still INCLUDE_ASM in src/: {len(asm_funcs)}")
w(f"Matched C functions compiled for host: {len(c_funcs)}")
w(f"Shim symbols available: {len(shim_names)}")
w(f"Undefined after shims: {len(undef)}   shims now superseded by matched game C: {len(dups)}\n")
w(f"## Undefined, still unmatched asm in src/ ({len(cat_asm)}), i.e. port blockers called from matched C")
for s in sorted(cat_asm, key=lambda s: (-len(refs.get(s, ())), s)):
    w(f"  {s:40s} [{asm_funcs[s]}]  used by {len(refs.get(s, ()))} TU(s)")
w(f"\n## Undefined library/middleware functions with no shim yet ({len(cat_func)}), add to tools/symbols.txt")
for s in sorted(cat_func, key=lambda s: (-len(refs.get(s, ())), s)):
    w(f"  {s:40s} used by {len(refs.get(s, ()))} TU(s): {', '.join(sorted(refs.get(s, ()))[:4])}")
w(f"\n## Undefined data/unknown symbols ({len(cat_fail)}): globals still in asm/data, or functions in TUs that failed to compile")
for s in sorted(cat_fail, key=lambda s: (-len(refs.get(s, ())), s)):
    w(f"  {s:40s} used by {len(refs.get(s, ()))} TU(s): {', '.join(sorted(refs.get(s, ()))[:4])}")
if dups:
    w(f"\n## Shim names also defined by game C (drop the shim once verified) ({len(dups)})"); [w("  " + d) for d in dups]
w(f"\n## TUs that failed to compile on host ({len(failed)})")
for f, e in sorted(failed.items()):
    first = next((l for l in e.splitlines() if "error" in l), e.strip()[:200])
    w(f"  {f}: {first.strip()}")
rep = os.path.join(a.build, "port_report.txt")
open(rep, "w").write("\n".join(out) + "\n")
print("\n".join(out[:6]))
print(f"undefined: {len(cat_asm)} unmatched-asm funcs + {len(cat_func)} unshimmed lib funcs + {len(cat_fail)} data/other; full list: {rep}")
