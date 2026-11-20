#!/usr/bin/env python3
"""Map each function in the newlib TUs (config/cvs2.yaml, ieee754_1102B0 .. swsetup) to a newlib-1.8.2
source file defining it, compile that file with ee-gcc, compare (libcmp.py). Newlib tree copied under
tools/libmatch/libgcc/newlib (gitignored) so Docker can mount it.
Usage: newlib_batch.py <asm/nonmatchings dir> <newlib/newlib dir> "<flags>" [tu-glob]"""
import os, re, sys, glob, subprocess, fnmatch, collections
asm, nl, flags = sys.argv[1:4]; pat = sys.argv[4] if len(sys.argv) > 4 else "*"
here = os.path.dirname(os.path.abspath(__file__)); root = os.path.join(here, "../../..")
y = open(os.path.join(root, "config/cvs2.yaml")).read()
y = y[y.index("ieee754_1102B0") - 40: y.index("c, swsetup]") + 20]
tus = re.findall(r"c, (\w+)\]", y)
srcs = sorted(p for p in glob.glob(nl + "/lib*/**/*.c", recursive=True) if "/sys/" not in p and "/machine/" not in p and "/test/" not in p)
text = {p: open(p, errors="replace").read() for p in srcs}
byname = {}
for p in sorted(srcs, key=lambda p: "/mathfp/" in p): byname.setdefault(os.path.basename(p), p)
def conv(n):  # fdlibm file naming: e_/ef_ (__ieee754_), k_/kf_ (__kernel_), s_/sf_, w_/wf_
    out = []
    for pre, kinds in (("__ieee754_", ("e", "ef")), ("__kernel_", ("k", "kf")), ("", ("s", "sf", "w", "wf"))):
        if not n.startswith(pre) or (pre == "" and n.startswith("__")): continue
        st = n[len(pre):]
        for k in kinds:
            if k.endswith("f"):
                if st.endswith("f"): out.append(f"{k}_{st[:-1]}.c")
            else: out.append(f"{k}_{st}.c")
    return sorted((byname[x] for x in out if x in byname), key=lambda p: "/mathfp/" in p)
def find(n):
    c = conv(n)
    if c: return c[0]
    if n + ".c" in byname and "/libm/test/" not in byname[n + ".c"]: return byname[n + ".c"]
    rx = re.compile(r"(_DEFUN\s*\(\s*%s\s*,|^\s*[\w ]*\b%s\s*\(\s*[^;]*$)" % (re.escape(n), re.escape(n)), re.M)
    c = [p for p, t in text.items() if rx.search(t)]
    c.sort(key=lambda p: ("/libm/math/" not in p and "/libc/" not in p, len(p)))
    return c[0] if c else None
jobs = collections.defaultdict(list)
for tu in tus:
    if not fnmatch.fnmatch(tu, pat): continue
    for s in sorted(glob.glob(f"{asm}/{tu}/*.s")):
        n = os.path.basename(s)[:-2]; src = find(n)
        if src: jobs[src].append(s)
        else: print(f"{n:24} (no source)  [{tu}]")
inc = "-I/w/shim -I/w/newlib/libc/include -I/w/newlib/libm/common -I/w/newlib/libc/stdio -I/w/newlib/libc/stdlib -D_COMPILING_NEWLIB -DMALLOC_PROVIDED"
for src, ts in sorted(jobs.items()):
    rel = os.path.relpath(src, here)
    r = subprocess.run([os.path.join(here, "libcmp.py"), rel, "ee-gcc2.9-991111", f"{flags} {inc} -I/w/{os.path.dirname(rel)}"] + ts + (["-v"] if "-v" in sys.argv else []),
                       capture_output=True, text=True, cwd=here, env=dict(os.environ, LIBCMP_ROOT=here))
    out = (r.stdout + r.stderr).strip()
    if r.returncode: out = f"{os.path.basename(ts[0])[:-2]:24} COMPILE {rel}: " + out.splitlines()[0] if out else "?"
    print(out, f"  <- {os.path.relpath(src, nl)}", flush=True)
