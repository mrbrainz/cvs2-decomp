#!/usr/bin/env python3
"""Run decomp-permuter on one function. Usage (from the repo root):
  tools/permute.py <fn> [--draft try/am/<fn>.c] [--time 600] [-j 4] [--setup-only]
Builds try/perm/<fn>/ (base.c = draft preprocessed with clang -E, target.o = the splat .s
assembled, compile.sh = tools/permute/compile.sh, settings.toml), then runs the permuter with a
wall-clock limit. Best candidates land in try/perm/<fn>/output-*/. Kills its own process group at exit."""
import argparse, glob, os, shutil, signal, subprocess, sys, time
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# deps (asm/, .venv, toolchains, permuter clone) are gitignored: use the main checkout's
MAIN = os.path.dirname(subprocess.check_output(
    ["git", "-C", ROOT, "rev-parse", "--path-format=absolute", "--git-common-dir"], text=True).strip())
ap = argparse.ArgumentParser()
ap.add_argument("fn"); ap.add_argument("--draft"); ap.add_argument("--time", type=int, default=600)
ap.add_argument("-j", type=int, default=4); ap.add_argument("--setup-only", action="store_true")
ap.add_argument("--extra", default="", help="extra permuter args, e.g. '--stop-on-zero'")
a = ap.parse_args()
os.chdir(MAIN)
asm = glob.glob(f"asm/nonmatchings/*/{a.fn}.s")
if not asm: sys.exit(f"no asm/nonmatchings/*/{a.fn}.s")
draft = a.draft or f"try/am/{a.fn}.c"
d = f"try/perm/{a.fn}"
shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
# target.o: o64 like mwccgap (gas -mabi=eabi maps splat $t0..$t3 to regs 12..15)
with open(f"{d}/target.s", "w") as f:
    f.write('.include "macro.inc"\n.set noat\n.set noreorder\n.section .text\n' + open(asm[0]).read())
subprocess.run(["mipsel-linux-gnu-as", "-EL", "-march=r5900", "-mabi=o64", "-G0", "-no-pad-sections",
                "-Iinclude", "-o", f"{d}/target.o", f"{d}/target.s"], check=True)
subprocess.run(f"clang -E -P -Iinclude {draft} -o {d}/base.c", shell=True, check=True)
cs = open(os.path.join(ROOT, "tools/permute/compile.sh")).read().replace("\n", f"\nPERMUTE_ROOT='{MAIN}'\n", 1)
open(f"{d}/compile.sh", "w").write(cs); os.chmod(f"{d}/compile.sh", 0o755)
with open(f"{d}/settings.toml", "w") as f:
    f.write(f'func_name = "{a.fn}"\ncompiler_type = "base"\n'
            'objdump_command = "mipsel-linux-gnu-objdump -drz -m mips:5900 -M gpr-names=32"\n')
# sanity: base must compile
if subprocess.run([f"{d}/compile.sh", f"{d}/base.c", "-o", f"{d}/base.o"]).returncode:
    sys.exit(f"base.c does not compile ({draft}); check it with ninja (wibo hides errors)")
if a.setup_only: sys.exit(0)
cmd = [".venv/bin/python", "tools/decomp-permuter/permuter.py", d, "-j", str(a.j), "--best-only",
       "--no-context-output", "--quiet"] + a.extra.split()
p = subprocess.Popen(cmd, stdin=subprocess.DEVNULL, start_new_session=True)
try:
    p.wait(timeout=a.time)
except subprocess.TimeoutExpired:
    pass
finally:  # kill only our own process group (permuter + its wibo children); never pkill wibo
    for sig in (signal.SIGINT, signal.SIGKILL):
        try: os.killpg(p.pid, sig)
        except (ProcessLookupError, PermissionError): break
        time.sleep(3)
outs = sorted(glob.glob(f"{d}/output-*"), key=lambda s: int(s.split("-")[-2]) if s.split("-")[-2].isdigit() else 1e9)
print(f"{a.fn}: best = {outs[0] if outs else 'none (no improvement over base)'}")
