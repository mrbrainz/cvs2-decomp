#!/usr/bin/env python3
"""Run tools/permute.py over a list of near misses, N at a time, and score each best output
with cmpfn. Usage (repo root):
  tools/permute_batch.py LIST [--time 300] [--par 4] [-j 2] [--out try/perm/batch.txt]
LIST: lines `fn` (asm/nonmatchings/*/fn.s, draft try/am/fn.c). One summary line per function
in --out (`fn MATCH <source.c>` / `fn diff=N <source.c>` / `fn none`). source.c is clang -E'd:
splice the function back into the draft with tools/permute_splice.py before `automatch apply`."""
import argparse, glob, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
ap = argparse.ArgumentParser()
ap.add_argument("list"); ap.add_argument("--time", type=int, default=300)
ap.add_argument("--par", type=int, default=4); ap.add_argument("-j", type=int, default=2)
ap.add_argument("--out", default="try/perm/batch.txt")
a = ap.parse_args()
PY = ".venv/bin/python"
fns = [l.split()[0] for l in open(a.list) if l.strip()]


def one(fn):
    asm = glob.glob(f"asm/nonmatchings/*/{fn}.s")
    if not asm:
        return f"{fn} noasm"
    subprocess.run([PY, "tools/permute.py", fn, "--time", str(a.time), "-j", str(a.j),
                    "--extra", "--stop-on-zero"], stdin=subprocess.DEVNULL,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    outs = glob.glob(f"try/perm/{fn}/output-*/source.c")
    best = None
    for src in outs:
        r = subprocess.run([PY, "tools/cmpfn.py", asm[0], src, "-c -O3,p"], capture_output=True,
                           text=True, stdin=subprocess.DEVNULL, timeout=120).stdout.strip().splitlines()
        last = r[-1] if r else ""
        if "MATCH" in last:
            return f"{fn} MATCH {src}"
        m = re.search(r"(\d+) diff lines", last)
        if m and (best is None or int(m.group(1)) < best[0]):
            best = (int(m.group(1)), src)
    return f"{fn} diff={best[0]} {best[1]}" if best else f"{fn} none"


os.makedirs(os.path.dirname(a.out), exist_ok=True)
with ThreadPoolExecutor(a.par) as ex, open(a.out, "a") as f:
    for r in ex.map(one, fns):
        f.write(r + "\n"); f.flush()
print("done", len(fns), "MATCH", sum(" MATCH " in l for l in open(a.out)))
