#!/usr/bin/env python3
"""Run decomp-permuter on one function. Usage (from the repo root):
  tools/permute.py <fn> [--draft try/am/<fn>.c] [--time 600] [-j 4] [--setup-only]
Builds a unique try/runs/<run>/targets/<fn>/ directory (base.c = draft preprocessed with clang -E, target.o = the splat .s
assembled, compile.sh = tools/permute/compile.sh, settings.toml), then runs the permuter with a
wall-clock limit. Best candidates land in that directory's output-*/. Kills its own process group at exit."""
import argparse, glob, os, re, shlex, signal, subprocess, sys, tempfile, time
import xplat
import scratch_runs
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# deps (asm/, .venv, toolchains, permuter clone) are gitignored: use the main checkout's
MAIN = os.path.dirname(subprocess.check_output(
    ["git", "-C", ROOT, "rev-parse", "--path-format=absolute", "--git-common-dir"], text=True).strip())
ap = argparse.ArgumentParser()
ap.add_argument("fn"); ap.add_argument("--draft"); ap.add_argument("--time", type=int, default=600)
ap.add_argument("-j", type=int, default=4); ap.add_argument("--setup-only", action="store_true")
ap.add_argument("--work-dir", help="new, non-existing directory for this run")
ap.add_argument("--extra", default="", help="extra permuter args, e.g. '--stop-on-zero'")
a = ap.parse_args()
if not re.fullmatch(r"[A-Za-z_]\w*", a.fn): sys.exit("invalid function name")
# Resolve user paths before selecting the checkout that owns ignored dependencies.
draft = os.path.abspath(a.draft) if a.draft else os.path.join(MAIN, "try/am", a.fn + ".c")
work_dir = os.path.abspath(a.work_dir) if a.work_dir else None
os.chdir(MAIN)
asm = glob.glob(f"asm/nonmatchings/*/{a.fn}.s")
if not asm: sys.exit(f"no asm/nonmatchings/*/{a.fn}.s")
with scratch_runs.scope('permuter', repo=MAIN) as run:
    run_env = scratch_runs.environment()
    if work_dir:
        os.makedirs(work_dir, exist_ok=False)
        d = work_dir
    else:
        d = str(run / "targets" / a.fn)
        os.makedirs(d)
    # target.o: o64 like mwccgap (gas -mabi=eabi maps splat $t0..$t3 to regs 12..15)
    with open(f"{d}/target.s", "w") as f:
        f.write('.include "macro.inc"\n.set noat\n.set noreorder\n.section .text\n' + open(asm[0]).read())
    subprocess.run(["mipsel-linux-gnu-as", "-EL", "-march=r5900", "-mabi=o64", "-G0", "-no-pad-sections",
                    "-Iinclude", "-o", f"{d}/target.o", f"{d}/target.s"], check=True, env=run_env)
    subprocess.run(["clang", "-E", "-P", "-Iinclude", draft, "-o", f"{d}/base.c"], check=True, stdin=subprocess.DEVNULL, env=run_env)
    cs = open(os.path.join(MAIN, "tools/permute/compile.sh")).read().replace("\n", f"\nPERMUTE_ROOT={shlex.quote(MAIN)}\n", 1)
    open(f"{d}/compile.sh", "w").write(cs); os.chmod(f"{d}/compile.sh", 0o755)
    with open(f"{d}/settings.toml", "w") as f:
        f.write(f'func_name = "{a.fn}"\ncompiler_type = "base"\n'
                'objdump_command = "mipsel-linux-gnu-objdump -drz -m mips:5900 -M gpr-names=32"\n')
    # sanity: base must compile
    if subprocess.run([f"{d}/compile.sh", f"{d}/base.c", "-o", f"{d}/base.o"], stdin=subprocess.DEVNULL, env=run_env).returncode:
        sys.exit(f"base.c does not compile ({draft}); check it with ninja (wibo hides errors)")
    if a.setup_only:
        sys.exit(0)
    cmd = [os.path.join(MAIN, ".venv/bin/python"), os.path.join(MAIN, "tools/decomp-permuter/permuter.py"), d, "-j", str(a.j), "--best-only",
           "--no-context-output", "--quiet"] + shlex.split(a.extra)
    p = subprocess.Popen(cmd, cwd=d, stdin=subprocess.DEVNULL, env=run_env, **xplat.group_kwargs())
    timed_out = False
    try:
        p.wait(timeout=a.time)
    except subprocess.TimeoutExpired:
        timed_out = True
    finally:  # kill only our own process group (permuter + its wibo children); never pkill wibo
        for sig in (signal.SIGINT, xplat.SIGKILL):
            try: xplat.killpg(p.pid, sig)
            except (ProcessLookupError, PermissionError): break
            time.sleep(3)
    if not timed_out and p.returncode:
        sys.exit(f"permuter exited with status {p.returncode}")
    outs = sorted(glob.glob(f"{d}/output-*"), key=lambda s: int(s.split("-")[-2]) if s.split("-")[-2].isdigit() else 1e9)
    print(f"{a.fn}: best = {outs[0] if outs else 'none (no improvement over base)'}")
