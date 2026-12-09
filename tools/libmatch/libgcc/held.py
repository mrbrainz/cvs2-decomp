#!/usr/bin/env python3
"""Re-verify the newlib/libgcc functions recorded in held.txt: copy the locally fetched upstream sources (see
tools/libmatch/README.md "libgcc / newlib"; nothing is downloaded) into the gitignored work dir
try/scratch/libgcc_work/held, apply our patches (PATCHES below) and score each function byte-exact with
gccscore.py (compiler + flags from held.txt; symbols from build/SLUS_202.46.elf or $GCCSCORE_ELF).
Usage: tools/libmatch/libgcc/held.py [FN ...] [-v]       exit 1 unless every listed function is byte-exact."""
import os, shutil, subprocess, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
import gcccmp, gccscore  # noqa: E402

PATCHES = ['fp-bit.sce.patch', 'newlib.sce.patch']       # -p0 from the libgcc dir, applied in order
UPSTREAM = ['fp-bit.c', 'newlib', 'shim']
OURS = ['sf-bit.c', 'supplement']                        # committed C, copied alongside
WORK = gccscore.WORK / 'held'
INC = '-I/w/held/shim -I/w/held/newlib/libc/include -I/w/held/newlib/libm/common'


def recipes():
    """[(tu, fn, src, form, cc, flags)] from held.txt."""
    out = []
    for line in (HERE / 'held.txt').read_text().splitlines():
        if line.strip() and not line.startswith('#'):
            tu, fn, src, form, cc, flags = line.split(None, 5)
            out.append((tu, fn, src, form, cc, flags))
    return out


def prepare():
    missing = [p for p in UPSTREAM if not (HERE / p).exists()]
    if missing:
        sys.exit(f'missing upstream {missing}: fetch them as tools/libmatch/README.md says')
    shutil.rmtree(WORK, ignore_errors=True)
    WORK.mkdir(parents=True)
    for p in UPSTREAM + OURS:
        (shutil.copytree if (HERE / p).is_dir() else shutil.copy)(HERE / p, WORK / p)
    for p in PATCHES:
        cmd = ['patch', '-s', '-f', '-p0', '-d', str(WORK), '-i', str(HERE / p)]
        if subprocess.run(cmd + ['-R', '--dry-run'], capture_output=True).returncode == 0:
            continue  # upstream copy already patched in place (README: run_all.sh wants fp-bit.c patched)
        r = subprocess.run(cmd + ['-N'], capture_output=True, text=True)
        if r.returncode:
            sys.exit(f'{p} does not apply:\n{r.stdout}{r.stderr}')
    (WORK / 'obj').mkdir()
    os.chmod(WORK / 'obj', 0o777)
    stamp = os.urandom(8).hex()  # the VM's bind mount can lag a fresh tree: wait until the container sees it
    (WORK / 'stamp').write_text(stamp)
    for _ in range(100):
        r = subprocess.run(['docker', 'exec', gccscore.NAME, 'cat', '/w/held/stamp'], capture_output=True, text=True)
        if r.stdout == stamp:
            break
        time.sleep(0.2)


def compile_src(src, fn, cc, flags):
    o = f'obj/{fn}.o'
    inc = f'{INC} -I/w/held/{os.path.dirname(src)}'
    for _ in range(3):  # retried: a file the mount has not shown yet fails like a missing header
        r = subprocess.run(['docker', 'exec', gccscore.NAME, 'sh', '-c',
                            f'cd /w/held && {gcccmp.gcc_cmd(cc, flags, src, o, inc)}'], capture_output=True, text=True)
        if r.returncode == 0 and (WORK / o).exists():
            return WORK / o, ''
        time.sleep(1)
    return None, r.stderr or r.stdout


def main(argv):
    v = '-v' in argv
    only = [a for a in argv if a != '-v']
    gccscore.container()
    prepare()
    syms = gccscore.symbols(os.environ.get('GCCSCORE_ELF') or gccscore.ROOT / 'build/SLUS_202.46.elf')
    bad = total = 0
    for tu, fn, src, form, cc, flags in recipes():
        if only and fn not in only:
            continue
        gccscore.compile_c = lambda text, stem, a=(src, fn, cc, flags): compile_src(*a)
        ok, msg = gccscore.score(gccscore.ROOT / f'asm/nonmatchings/{tu}/{fn}.s', '', fn, syms, v)
        total += 1
        bad += not ok
        print(f'{tu + "/" + fn:<36} {form:<8} {src:<30} {msg if v else msg.split(chr(10))[0][:200]}')
    print(f'{total - bad}/{total} byte-exact')
    return bool(bad)


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
