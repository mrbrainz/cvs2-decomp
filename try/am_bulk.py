#!/usr/bin/env python3
"""Bulk-score an automatch transform on saved drafts: try/am_bulk.py FUNC [--jobs N] [--write] [--max-diff D]
FUNC[:ARG] = name of a code->code|None function in tools/automatch.py (e.g. switch_break). For every
`diff=N` row in try/am/results.txt, applies it to try/am/<fn>.c, scores with cmpfn; prints
MATCH/better/worse counts. --write keeps improved drafts and updates their results rows."""
import sys, os, re, subprocess, argparse
from concurrent.futures import ThreadPoolExecutor
ap = argparse.ArgumentParser(); ap.add_argument("func"); ap.add_argument("--jobs", type=int, default=max(1, os.cpu_count() - 2))
ap.add_argument("--write", action="store_true"); ap.add_argument("--max-diff", type=int, default=10**9)
a = ap.parse_args()
sys.argv = ["x"]; sys.path.insert(0, "tools")
import automatch
fname, _, farg = a.func.partition(":")
_tf = getattr(automatch, fname)
tf = (lambda c: _tf(c, eval(farg))) if farg else _tf
a.func = a.func.replace(":", "_")
rows = [l.split() for l in open("try/am/results.txt")]
todo = []
for r in rows:
    if len(r) >= 3 and r[2].startswith("diff=") and int(r[2][5:]) <= a.max_diff and os.path.exists(f"try/am/{r[0]}.c"):
        c = open(f"try/am/{r[0]}.c").read()
        n = tf(c, open(f"asm/nonmatchings/{r[1]}/{r[0]}.s").read()) if fname == "const_args" else tf(c)
        if n and n != c: todo.append((r, n))
print(f"{len(todo)} drafts changed by {a.func}", flush=True)
os.makedirs(f"build/bulk_{a.func}", exist_ok=True)
def score(item):
    r, n = item
    fn, tu = r[0], r[1]
    d = f"build/bulk_{a.func}/{fn}"; os.makedirs(d, exist_ok=True)
    open(f"{d}/{fn}.c", "w").write(n)
    try:
        o = subprocess.run(["python3", "tools/cmpfn.py", f"asm/nonmatchings/{tu}/{fn}.s", f"{d}/{fn}.c", "-c -O3,p"], capture_output=True, text=True, timeout=300).stdout
    except subprocess.TimeoutExpired:
        return r, n, None
    m = re.search(r"-O3,p: (MATCH|(\d+) diff lines)", o)
    return r, n, (0 if m and m.group(1) == "MATCH" else int(m.group(2)) if m else None)
res = list(ThreadPoolExecutor(a.jobs).map(score, todo))
old = lambda r: int(r[2][5:])
ma = [x for x in res if x[2] == 0]; be = [x for x in res if x[2] and x[2] < old(x[0])]
wo = [x for x in res if x[2] is not None and x[2] > old(x[0])]
print(f"MATCH {len(ma)}  better {len(be)}  worse {len(wo)}  same {len(res)-len(ma)-len(be)-len(wo)}")
print("MATCH:", " ".join(x[0][0] for x in ma))
if a.write:
    upd = {x[0][0]: x for x in ma + be}
    out = []
    for l in open("try/am/results.txt"):
        r = l.split()
        if r and r[0] in upd:
            x = upd[r[0]]; open(f"try/am/{r[0]}.c", "w").write(x[1])
            r[2] = "MATCH" if x[2] == 0 else f"diff={x[2]}"; l = " ".join(r) + "\n"
        out.append(l)
    open("try/am/results.txt", "w").writelines(out)
    print("written", len(upd))
