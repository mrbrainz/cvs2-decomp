#!/usr/bin/env python3
"""P98: build the playable game from your own Capcom vs. SNK 2 disc (SLUS-20246, NTSC-U) in one command.

  python3 tools/build_game.py --iso "PATH/TO/Capcom vs SNK 2.iso"   # first run: extract, check, generate, build
  python3 tools/build_game.py                                          # later runs: reuse disc/ and the objects

Steps (each is skipped when it is already up to date):
  1. vendor check: PS2Recomp built in tools/compilers/ps2recomp/out, cmake, ninja, make, c++, pkg-config sdl3
     (and bsdtar with --iso). Anything missing is reported with what to install.
  2. extract the ISO into disc/ with bsdtar (libarchive reads ISO9660; no mount). Files whose size already
     matches are kept. The ELF hash is checked before the 200 MB of data is extracted.
  3. check disc/SLUS_202.46: SHA-256 as the player checks it (port/recomp/disc_image.cpp) and SHA-1 from
     config/cvs2.yaml. Another disc or region fails here.
  4. tools/recomp_regen.py --elf disc/SLUS_202.46 -> port/build/game/gen/out2 (about 11 s).
  5. make -C port build/libport_shims.a (host shims).
  6. tools/recomp_build.py --opt 1 -> port/build/game/O1/{cvs2,probe}. The first build compiles about 13,900
     generated bodies: about 25-30 min at -j8 on an M-series Mac. Later builds reuse the objects (seconds).
Prints the path of the runnable binary. Everything written is disc-derived and stays in ignored paths
(disc/, port/build/); never commit it. The build directory is separate from the developer builds
(port/build/recomp-O1, generated from the ninja ELF), so this never overwrites a binary another session runs.
"""
import argparse
import hashlib
import os
import pathlib
import re
import shutil
import subprocess
import sys
import time

ROOT = pathlib.Path(__file__).resolve().parents[1]
PS2RECOMP = ROOT / 'tools/compilers/ps2recomp'
PS2RECOMP_COMMIT = 'e5636981a1c9'  # port/recomp/README.md
ELF_NAME = 'SLUS_202.46'
FIRST_BUILD = 'about 25-30 min at -j8 on an M-series Mac'


class BuildError(Exception):
    pass


def log(msg):
    print('[build_game] ' + msg, flush=True)


def expected_hashes(root=ROOT):
    """(sha256, sha1) of the SLUS-20246 ELF: the player's own check and the splat config, so neither is copied."""
    cfg = (root / 'port/recomp/disc_image.cpp').read_text()
    yaml = (root / 'config/cvs2.yaml').read_text()
    m256 = re.search(r'expected_elf_sha256\[\]\s*=\s*"([0-9a-f]{64})"', cfg)
    m1 = re.search(r'^\s*sha1:\s*([0-9a-f]{40})', yaml, re.M)
    if not (m256 and m1):
        raise BuildError('cannot read the expected ELF hashes from port/recomp/disc_image.cpp / config/cvs2.yaml')
    return m256[1], m1[1]


def missing_vendor(iso, which=shutil.which, root=ROOT, pkg_config_ok=None):
    """List of 'what is missing: what to do' lines (empty when the setup is complete)."""
    problems = []
    if iso is not None and not which('bsdtar'):
        problems.append('bsdtar (reads the ISO): macOS ships it in /usr/bin; on Linux install libarchive-tools')
    for tool, hint in (('c++', 'Xcode command line tools: xcode-select --install'),
                       ('make', 'Xcode command line tools: xcode-select --install'),
                       ('cmake', 'brew install cmake'), ('ninja', 'brew install ninja'),
                       ('pkg-config', 'brew install pkg-config')):
        if not which(tool):
            problems.append('%s: %s' % (tool, hint))
    if which('pkg-config'):
        ok = pkg_config_ok if pkg_config_ok is not None else subprocess.run(
            ['pkg-config', '--exists', 'sdl3'], stdin=subprocess.DEVNULL).returncode == 0
        if not ok:
            problems.append('SDL3 (window, sound, gamepad; found through pkg-config sdl3): brew install sdl3')
    out = root / 'tools/compilers/ps2recomp/out'
    needed = [out / 'ps2xAnalyzer/ps2_analyzer', out / 'ps2xRecomp/ps2_recomp', out / 'ps2xRuntime/libps2_runtime.a',
              out / 'build.ninja']
    lost = [str(p.relative_to(root)) for p in needed if not p.exists()]
    if lost:
        problems.append(
            'PS2Recomp, built (missing %s). Clone and build it once, unmodified:\n'
            '      git clone https://github.com/ran-j/PS2Recomp tools/compilers/ps2recomp\n'
            '      git -C tools/compilers/ps2recomp checkout %s\n'
            '      cmake -S tools/compilers/ps2recomp -B tools/compilers/ps2recomp/out -G Ninja '
            '-DCMAKE_BUILD_TYPE=Release -DPS2X_BUILD_RUNTIME=ON -DPS2X_BUILD_TEST=OFF -DPS2X_BUILD_STUDIO=OFF\n'
            '      cmake --build tools/compilers/ps2recomp/out -j8\n'
            '    (port/recomp/README.md "Build")' % (', '.join(lost), PS2RECOMP_COMMIT))
    return problems


def iso_members(iso):
    """{path: size} of the regular files in an ISO9660 image (bsdtar -tvf)."""
    r = subprocess.run(['bsdtar', '-tvf', str(iso)], stdin=subprocess.DEVNULL, capture_output=True, text=True)
    if r.returncode:
        raise BuildError('bsdtar cannot read %s as a disc image: %s' % (iso, r.stderr.strip()))
    members = {}
    for line in r.stdout.splitlines():
        parts = line.split(None, 8)  # mode links owner group size month day time|year name
        if len(parts) == 9 and parts[0].startswith('-'):
            name = parts[8]
            members[name[2:] if name.startswith('./') else name] = int(parts[4])
    return members


def iso_read(iso, member):
    r = subprocess.run(['bsdtar', '-xOf', str(iso), member], stdin=subprocess.DEVNULL, capture_output=True)
    if r.returncode:
        raise BuildError('cannot read %s from %s: %s' % (member, iso, r.stderr.decode(errors='replace').strip()))
    return r.stdout


def check_elf_bytes(data, source, hashes):
    sha256, sha1 = hashes
    if hashlib.sha256(data).hexdigest() != sha256 or hashlib.sha1(data).hexdigest() != sha1:
        raise BuildError('%s is not the SLUS-20246 (Capcom vs. SNK 2, NTSC-U) ELF: SHA-256 %s, expected %s. '
                         'Only that disc is supported.' % (source, hashlib.sha256(data).hexdigest(), sha256))


def extract(iso, disc, hashes):
    """Extract iso into disc, keeping files whose size already matches. Returns the number of files written."""
    members = iso_members(iso)
    if ELF_NAME not in members:
        boot = ''
        if 'SYSTEM.CNF' in members:
            m = re.search(r'BOOT2\s*=\s*(\S+)', iso_read(iso, 'SYSTEM.CNF').decode(errors='replace'))
            boot = ' (it boots %s)' % m[1] if m else ''
        raise BuildError('%s has no %s%s: this is not the SLUS-20246 NTSC-U disc' % (iso, ELF_NAME, boot))
    for need in ('SYSTEM.CNF', 'PS2/AFS00.AFS'):
        if need not in members:
            raise BuildError('%s has no %s: incomplete or damaged image' % (iso, need))
    todo = sorted(n for n, size in members.items()
                  if not ((disc / n).is_file() and (disc / n).stat().st_size == size))
    if not todo:
        return 0
    if ELF_NAME in todo:  # hash first: no 200 MB extraction from the wrong disc
        check_elf_bytes(iso_read(iso, ELF_NAME), '%s in %s' % (ELF_NAME, iso), hashes)
    disc.mkdir(parents=True, exist_ok=True)
    log('extracting %d files from %s into %s' % (len(todo), iso, disc))
    for n in todo:  # ISO files are read-only; make them replaceable before and after
        if (disc / n).exists():
            os.chmod(disc / n, 0o644)
    r = subprocess.run(['bsdtar', '-xf', str(iso), '-C', str(disc), *todo], stdin=subprocess.DEVNULL,
                       capture_output=True, text=True)
    if r.returncode:
        raise BuildError('bsdtar failed to extract %s: %s' % (iso, r.stderr.strip()))
    for n in todo:
        os.chmod(disc / n, 0o644)
        if (disc / n).stat().st_size != members[n]:
            raise BuildError('extracted %s has the wrong size' % (disc / n))
    for d in {(disc / n).parent for n in todo}:
        os.chmod(d, 0o755)
    return len(todo)


def run(cmd, what):
    r = subprocess.run([str(c) for c in cmd], cwd=ROOT, stdin=subprocess.DEVNULL)
    if r.returncode:
        raise BuildError('%s failed (exit %d)' % (what, r.returncode))


def running(paths):
    """Paths among `paths` that a live process is executing (ps comm is the full executable path on macOS)."""
    r = subprocess.run(['ps', '-axo', 'comm='], stdin=subprocess.DEVNULL, capture_output=True, text=True)
    live = {line.strip() for line in r.stdout.splitlines()}
    return [p for p in paths if str(p) in live or os.path.realpath(p) in live]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--iso', type=pathlib.Path, help='your SLUS-20246 disc image (.iso); omit to reuse --disc')
    ap.add_argument('--disc', type=pathlib.Path, default=ROOT / 'disc', help='extracted disc folder (default disc/)')
    ap.add_argument('--out', type=pathlib.Path, default=ROOT / 'port/build/game',
                    help='build folder (default port/build/game): gen/ = generated C++, O1/ = objects and binaries')
    ap.add_argument('--jobs', type=int, default=os.cpu_count() or 8, help='parallel compiles (default: all cores)')
    ap.add_argument('--regen', action='store_true', help='regenerate the PS2Recomp output even if it exists')
    a = ap.parse_args(argv)
    disc, out = a.disc.resolve(), a.out.resolve()
    try:
        if ROOT not in out.parents:  # recomp_regen.py writes repo-relative paths into its config
            raise BuildError('--out must be inside the repository: %s' % out)
        t0 = time.monotonic()
        problems = missing_vendor(a.iso)
        if problems:
            raise BuildError('missing build setup:\n  - ' + '\n  - '.join(problems))
        hashes = expected_hashes()
        elf = disc / ELF_NAME
        if a.iso:
            iso = a.iso.expanduser().resolve()
            if not iso.is_file():
                raise BuildError('no such ISO: %s' % iso)
            n = extract(iso, disc, hashes)
            log('disc: %s' % ('%d files extracted' % n if n else 'up to date (%s)' % disc))
        elif not elf.is_file() or not (disc / 'PS2').is_dir():
            raise BuildError('no extracted disc in %s: pass --iso PATH (your own SLUS-20246 image)' % disc)
        check_elf_bytes(elf.read_bytes(), str(elf), hashes)
        log('ELF: SLUS-20246 hash OK')
        gen = out / 'gen'
        out2 = gen / 'out2'
        if out2.is_dir() and any(out2.glob('*.cpp')) and not a.regen:
            log('generated C++: up to date (%s; --regen to redo)' % out2)
        else:
            log('generating C++ with PS2Recomp (about 11 s)')
            run([sys.executable, 'tools/recomp_regen.py', '--elf', elf, '--dir', os.path.relpath(gen, ROOT),
                 '--force'], 'tools/recomp_regen.py')
        run(['make', '-s', '-C', 'port', 'build/libport_shims.a'], 'make -C port build/libport_shims.a')
        log('host shims: built')
        build = out / 'O1'
        busy = running([build / 'cvs2', build / 'probe'])
        if busy:
            raise BuildError('%s is running: quit it before rebuilding' % ', '.join(map(str, busy)))
        first = not (build.is_dir() and len(list(build.glob('*_0x*.o'))) > 10000)
        log('building the game at -O1 with %d jobs: %s' % (
            a.jobs, 'first build, %s' % FIRST_BUILD if first else 'reusing objects (seconds unless sources changed)'))
        run([sys.executable, 'tools/recomp_build.py', '--opt', '1', '--generated', out2, '--out', build,
             '--labels', out / 'switch_resume_labels.json', '--elf', elf, '--jobs', a.jobs], 'tools/recomp_build.py')
        game = build / 'cvs2'
        if not game.is_file():
            raise BuildError('build finished without %s' % game)
        rel = os.path.relpath(game, ROOT)
        disc_arg = '' if disc == ROOT / 'disc' else ' --disc "%s"' % disc
        log('done in %.0f s. Run the game from the repository root:\n    %s%s' % (
            time.monotonic() - t0, rel if '/' in rel else './' + rel, disc_arg))
        print(game)
        return 0
    except BuildError as e:
        print('build_game: error: %s' % e, file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
