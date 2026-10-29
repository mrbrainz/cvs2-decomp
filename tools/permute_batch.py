#!/usr/bin/env python3
"""Run tools/permute.py over a list of near misses, N at a time, and score each best output
with cmpfn. Usage (repo root):
  tools/permute_batch.py LIST [--time 300] [--par 4] [-j 2] [--out OUTPUT]
LIST: lines `fn` (asm/nonmatchings/*/fn.s, draft try/am/fn.c). One summary line per function
in --out (`fn MATCH <source.c>` / `fn diff=N <source.c>` / `fn none`). source.c is clang -E'd:
splice the function back into the draft with tools/permute_splice.py before `automatch apply`."""
import argparse, glob, os, re, subprocess, sys, tempfile
from pathlib import Path
from match_results import results_lock
import scratch_runs

ROOT = Path(__file__).resolve().parent.parent
MAIN = Path(subprocess.check_output(["git", "-C", str(ROOT), "rev-parse", "--path-format=absolute", "--git-common-dir"], text=True).strip()).parent
from concurrent.futures import ThreadPoolExecutor
ap = argparse.ArgumentParser()
ap.add_argument("list"); ap.add_argument("--time", type=int, default=300)
ap.add_argument("--par", type=int, default=4); ap.add_argument("-j", type=int, default=2)
ap.add_argument("--out", help="summary path (default: logs/batch.txt inside a new scratch run)")
a = ap.parse_args()
PY = str(MAIN / ".venv/bin/python")
list_path = Path(a.list).resolve()
out_path = Path(a.out).resolve() if a.out else None
fns = [l.split()[0] for l in list_path.read_text().splitlines() if l.strip()]
os.chdir(MAIN)


def one(fn):
    asm = glob.glob(f"asm/nonmatchings/*/{fn}.s")
    if not asm:
        return f"{fn} noasm"
    parent = run / "targets" / fn
    parent.mkdir(parents=True, exist_ok=True)
    work = Path(tempfile.mkdtemp(prefix="attempt-", dir=parent)) / "run"
    launched = subprocess.run([PY, str(MAIN / "tools/permute.py"), fn, "--work-dir", str(work), "--time", str(a.time), "-j", str(a.j),
                    "--extra=--stop-on-zero"], stdin=subprocess.DEVNULL,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, env=run_env)
    if launched.returncode:
        return f"{fn} error (permuter exit {launched.returncode})"
    outs = glob.glob(str(work / "output-*/source.c"))
    best = None
    for src in outs:
        r = subprocess.run([PY, "tools/cmpfn.py", asm[0], src, "-c -O3,p"], capture_output=True,
                           text=True, stdin=subprocess.DEVNULL, timeout=120, env=run_env).stdout.strip().splitlines()
        last = r[-1] if r else ""
        if "MATCH" in last:
            return f"{fn} MATCH {src}"
        m = re.search(r"(\d+) diff lines", last)
        if m and (best is None or int(m.group(1)) < best[0]):
            best = (int(m.group(1)), src)
    return f"{fn} diff={best[0]} {best[1]}" if best else f"{fn} none"


with scratch_runs.scope('permuter-batch', repo=MAIN) as run:
    run_env = scratch_runs.environment()
    out_path = out_path or run / 'logs/batch.txt'
    out_path.parent.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(a.par) as ex:
        for r in ex.map(one, fns):
            with results_lock(out_path), out_path.open("a") as f:
                f.write(r + "\n")
    print("done", len(fns), "MATCH", sum(" MATCH " in l for l in out_path.open()))
