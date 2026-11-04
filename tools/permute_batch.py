#!/usr/bin/env python3
"""Run tools/permute.py over a list of near misses, N at a time, and score each best output
with cmpfn. Usage (repo root):
  tools/permute_batch.py LIST [--time 300] [--par 4] [-j 2] [--out OUTPUT]
LIST: lines `fn` (asm/nonmatchings/*/fn.s, draft try/am/fn.c). One summary line per function
in --out (`fn MATCH <source.c>` / `fn diff=N <source.c>` / `fn none`). source.c is clang -E'd:
splice the function back into the draft with tools/permute_splice.py before `automatch apply`."""
import argparse, glob, json, os, re, subprocess, sys, tempfile, time, uuid
from pathlib import Path
from match_results import results_lock, read_lines
import scratch_runs

ROOT = Path(__file__).resolve().parent.parent
MAIN = Path(subprocess.check_output(["git", "-C", str(ROOT), "rev-parse", "--path-format=absolute", "--git-common-dir"], text=True).strip()).parent
from concurrent.futures import ThreadPoolExecutor
ap = argparse.ArgumentParser()
ap.add_argument("list"); ap.add_argument("--time", type=int, default=300)
ap.add_argument("--par", type=int, default=4); ap.add_argument("-j", type=int, default=2)
ap.add_argument("--out", help="summary path (default: logs/batch.txt inside a new scratch run)")
a = ap.parse_args()
py = MAIN / ".venv/bin/python"
PY = str(py) if (py.is_file() and os.access(py, os.X_OK)) else sys.executable
list_path = Path(a.list).resolve()
out_path = Path(a.out).resolve() if a.out else None
fns = [l.split()[0] for l in list_path.read_text().splitlines() if l.strip()]
os.chdir(MAIN)


def diff_before(fn):
    """Latest automatch score of the seed draft (try/am/results.txt), else None."""
    last = None
    try:
        for line in read_lines("try/am/results.txt"):
            p = line.split()
            if len(p) >= 3 and p[0] == fn:
                last = p[2]
    except OSError:
        return None
    return 0 if last == "MATCH" else int(last[5:]) if last and re.fullmatch(r"diff=\d+", last) else None


def log_result(fn, asm, line, t0):
    """R73: one cpu attempt row per function (tier permuter, cost 0) for the dashboard."""
    import matching as m
    p = line.split()
    after = 0 if p[1] == "MATCH" else int(p[1][5:]) if re.fullmatch(r"diff=\d+", p[1]) else None
    tu = Path(asm).parent.name if asm else None
    try:
        m.log_attempt(m.Queue(m.default_queue()), kind="cpu", target=f"{tu}/{fn}" if tu else fn, owner="permute_batch",
                      tier="permuter", model="none", tokens_in=0, tokens_out=0, cost_usd=0.0,
                      wall_s=round(time.time() - t0, 1), diff_before=diff_before(fn), diff_after=after,
                      outcome="match" if after == 0 else "fail", evidence=str(run.name), run_id=uuid.uuid4().hex,
                      session=batch_session, limitations=None if after is not None else p[1])
    except (OSError, ValueError) as error:  # telemetry must never stop the batch
        print(f"attempt log failed for {fn}: {error}", file=sys.stderr)


def one(fn):
    t0 = time.time()
    asm = glob.glob(f"asm/nonmatchings/*/{fn}.s")
    if not asm:
        return f"{fn} noasm"
    line = scored(fn, asm, t0)
    log_result(fn, asm[0], line, t0)
    return line


def promote(src):
    """R145: the batch work directory is deleted on exit; keep the improved draft in matching.db."""
    import match_db
    return match_db.promote_file(MAIN / "try/matching", src)


def scored(fn, asm, t0):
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
            return f"{fn} MATCH {promote(src)}"
        m = re.search(r"(\d+) diff lines", last)
        if m and (best is None or int(m.group(1)) < best[0]):
            best = (int(m.group(1)), src)
    return f"{fn} diff={best[0]} {promote(best[1])}" if best else f"{fn} none"


batch_session = uuid.uuid4().hex
with scratch_runs.scope('permuter-batch', repo=MAIN) as run:
    run_env = scratch_runs.environment()
    out_path = out_path or run / 'logs/batch.txt'
    out_path.parent.mkdir(parents=True, exist_ok=True)
    with scratch_runs.locked(run) as manifest:  # R73: lets the dashboard show progress
        manifest['settings'] = dict(total=len(fns), out=str(out_path), time=a.time, par=a.par)
    with ThreadPoolExecutor(a.par) as ex:
        for r in ex.map(one, fns):
            with results_lock(out_path), out_path.open("a") as f:
                f.write(r + "\n")
            with scratch_runs.locked(run) as manifest:  # R146: progress survives the deleted work directory (runs table)
                manifest.setdefault('results', []).append(r.split(" ", 2)[0] + " " + r.split(" ", 2)[1] if len(r.split(" ", 2)) > 1 else r)
    print("done", len(fns), "MATCH", sum(" MATCH " in l for l in out_path.open()))
