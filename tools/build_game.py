#!/usr/bin/env python3
"""P204/P217: build the native game in one command. It needs no disc, MW compiler or splat; playing it needs your
own Capcom vs. SNK 2 disc (SLUS-20246, NTSC-U).

  python3 tools/build_game.py                                          # build the game (and CvS2.app on macOS)
  python3 tools/build_game.py --iso "PATH/TO/Capcom vs SNK 2.iso"   # also check that your image is the right disc
  python3 tools/build_game.py --matching [--iso ...]                   # decompilation setup too: disc/, asm/, build/

Steps (each is skipped when it is already up to date):
  1. setup check: the newlib submodule, Emscripten, wabt (wasm2c), clang, SDL3 (pkg-config sdl3), bsdtar with --iso,
     and on macOS cargo-tauri for the app. Anything missing is reported with what to do.
  2. --iso: check the image's SLUS_202.46: SHA-256 (ELF_SHA256 below) and SHA-1 from config/cvs2.yaml. Another disc or
     region fails here.
  3. --matching (needs the venv with splat, mwccgap, the MW PS2 compiler, wibo, mipsel binutils and ninja): extract the
     ISO into disc/ with bsdtar (files whose size already matches are kept), then configure.py (splits the ELF with
     splat) and ninja: the byte-identical matching build in build/, ending with tools/check.py OK.
  4. make -C port bootslice-native: every game TU to wasm32, translated to C by wasm2c and built for this host
     (about 3-4 min) -> OUT/native/boot_slice.
  5. macOS: make -C port app -> build/app/CvS2.app (the launcher with the game inside). --no-app skips it.
Prints how to run the game. Outputs stay in ignored paths (disc/, asm/, build/, port/build/); never commit or share
them. OUT is separate from the developer builds in try/scratch, so this never overwrites a binary another session runs.
"""
import argparse
import hashlib
import os
import pathlib
import platform
import re
import shutil
import subprocess
import sys
import time

ROOT = pathlib.Path(__file__).resolve().parents[1]
ELF_NAME = 'SLUS_202.46'
ELF_SHA256 = '46ab088ecadb7b4542c397bdd63747931260dbc040f08fa2fca8593e3e1dad2d'  # retail SLUS-20246 ELF
MWCC_DIR = 'tools/compilers/mwcps2-2.4-001213'
NATIVE_BUILD = 'about 3-4 min on an M-series Mac'
# What the native build reads besides src/ and config/ (a newer file there means rebuild)
NATIVE_INPUTS = ('src', 'include', 'config', 'port/shims', 'port/tools', 'port/game', 'port/include')


class BuildError(Exception):
    pass


def log(msg):
    print('[build_game] ' + msg, flush=True)


def expected_hashes(root=ROOT):
    """(sha256, sha1) of the SLUS-20246 ELF: ELF_SHA256 and the splat config's sha1."""
    m1 = re.search(r'^\s*sha1:\s*([0-9a-f]{40})', (root / 'config/cvs2.yaml').read_text(), re.M)
    if not m1:
        raise BuildError('cannot read the expected ELF SHA-1 from config/cvs2.yaml')
    return ELF_SHA256, m1[1]


def missing_vendor(iso, which=shutil.which, root=ROOT, pkg_config_ok=None, app=True, home=None, matching=False):
    """List of 'what is missing: what to do' lines (empty when the setup is complete)."""
    problems = []
    xcode = 'Xcode command line tools: xcode-select --install'
    if iso is not None and not which('bsdtar'):
        problems.append('bsdtar (reads the ISO): macOS ships it in /usr/bin; on Linux install libarchive-tools')
    tools = [('ninja', 'brew install ninja'),
             ('mipsel-linux-gnu-as', 'brew install mipsel-linux-gnu-binutils (as, ld, objcopy for the matching build)')]
    for tool, hint in (('make', xcode), ('clang', xcode), ('pkg-config', 'brew install pkg-config'),
                       *(tools if matching else ()), ('emcc', 'Emscripten (wasm32 build): brew install emscripten'),
                       ('wasm2c', 'wabt (wasm to C): brew install wabt')):
        if not which(tool):
            problems.append('%s: %s' % (tool, hint))
    if which('pkg-config'):
        ok = pkg_config_ok if pkg_config_ok is not None else subprocess.run(
            ['pkg-config', '--exists', 'sdl3'], stdin=subprocess.DEVNULL).returncode == 0
        if not ok:
            problems.append('SDL3 (window, sound, gamepad; found through pkg-config sdl3): brew install sdl3')
    if matching and not (root / '.venv/bin/splat').exists():
        problems.append('Python venv with splat: python3 -m venv .venv && .venv/bin/pip install -r requirements.txt')
    lost = [s for s in (*(['tools/mwccgap/mwccgap.py'] if matching else ()), 'port/third_party/newlib/newlib') if not (root / s).exists()]
    if lost:
        problems.append('submodules (%s): git submodule update --init' % ', '.join(lost))
    if matching and not (root / MWCC_DIR / 'mwccps2.exe').is_file():
        problems.append('the MW PS2 compiler 2.4.1.01 (mwcps2-2.4-001213, not distributed here): put it in %s/'
                        % MWCC_DIR)
    wibo = 'wibo-macos' if platform.system() == 'Darwin' else 'wibo-x86_64'
    if matching and not (root / 'tools/bin' / wibo).is_file():
        problems.append('wibo (runs the compiler): put %s in tools/bin/ (NOTES.md "Running the compiler")' % wibo)
    if app and not (which('cargo-tauri') or ((home or pathlib.Path.home()) / '.cargo/bin/cargo-tauri').exists()):
        problems.append('tauri-cli (the app; --no-app skips it): install Rust (rustup.rs), then '
                        "cargo install tauri-cli --locked --version '^2'")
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


def check_iso(iso):
    """{path: size} of the image's files; stops unless it looks like the SLUS-20246 disc."""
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
    return members


def extract(iso, disc, hashes):
    """Extract iso into disc, keeping files whose size already matches. Returns the number of files written."""
    members = check_iso(iso)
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


def run(cmd, what, env=None):
    r = subprocess.run([str(c) for c in cmd], cwd=ROOT, stdin=subprocess.DEVNULL,
                       env=None if env is None else {**os.environ, **env})
    if r.returncode:
        raise BuildError('%s failed (exit %d)' % (what, r.returncode))


# LLVM's wasm back end says this for every old-style call whose arguments differ from the function's (the game has
# hundreds) and has no switch for it. tools/wasm_link.py repairs those calls and lists any it cannot.
PROTOTYPE_NOISE = 'warning: prototype-less function used with conflicting signatures:'


def run_logged(cmd, what, logfile):
    """run() with the whole output in logfile; the terminal gets all of it but PROTOTYPE_NOISE lines."""
    logfile.parent.mkdir(parents=True, exist_ok=True)
    hidden = 0
    with open(logfile, 'w') as f, subprocess.Popen(
            [str(c) for c in cmd], cwd=ROOT, stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            text=True, errors='replace') as p:
        for line in p.stdout:
            f.write(line)
            if line.startswith(PROTOTYPE_NOISE):
                hidden += 1
            else:
                print(line, end='', flush=True)
    if hidden:
        log('%d expected old-style call warnings not shown (full output: %s)' % (hidden, logfile))
    if p.returncode:
        raise BuildError('%s failed (exit %d); full output: %s' % (what, p.returncode, logfile))


def running(paths):
    """Paths among `paths` that a live process is executing (ps comm is the full executable path on macOS)."""
    r = subprocess.run(['ps', '-axo', 'comm='], stdin=subprocess.DEVNULL, capture_output=True, text=True)
    live = {line.strip() for line in r.stdout.splitlines()}
    return [p for p in paths if str(p) in live or os.path.realpath(p) in live]


def newest_input(root=ROOT):
    """Latest mtime among the native build's tracked inputs."""
    newest = 0.0
    for top in NATIVE_INPUTS:
        for dirpath, dirs, files in os.walk(root / top):
            dirs[:] = [d for d in dirs if d not in ('__pycache__', 'build')]
            for f in files:
                newest = max(newest, os.stat(os.path.join(dirpath, f)).st_mtime)
    return newest


def native_up_to_date(game, root=ROOT):
    """The game is newer than every tracked input."""
    return game.is_file() and game.stat().st_mtime >= newest_input(root)


def matching_build(iso, disc, hashes):
    """--matching: disc/ from the ISO, then the byte-identical build (asm/, build/)."""
    if iso:
        n = extract(iso, disc, hashes)
        log('disc: %s' % ('%d files extracted' % n if n else 'up to date (%s)' % disc))
    elf = disc / ELF_NAME
    if not elf.is_file() or not (disc / 'PS2').is_dir():
        raise BuildError('no extracted disc in %s: pass --iso PATH (your own SLUS-20246 image)' % disc)
    check_elf_bytes(elf.read_bytes(), str(elf), hashes)
    log('ELF: SLUS-20246 hash OK')
    if disc != ROOT / 'disc':  # splat and ninja read disc/SLUS_202.46
        link = ROOT / 'disc'
        if not link.exists():
            link.symlink_to(disc)
        elif link.resolve() != disc:
            raise BuildError('disc/ already holds another disc folder; the matching build reads disc/')
    if not (ROOT / 'build.ninja').is_file() or not (ROOT / 'asm').is_dir():
        log('configure.py: splitting the ELF with splat (first run, about a minute)')
    run([ROOT / '.venv/bin/python', 'configure.py'], 'configure.py')
    log('matching build: ninja (ends with tools/check.py OK)')
    run(['ninja'], 'ninja')


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--iso', type=pathlib.Path, help='your SLUS-20246 disc image (.iso), to check it')
    ap.add_argument('--matching', action='store_true', help='also extract the disc and run the matching build')
    ap.add_argument('--disc', type=pathlib.Path, default=ROOT / 'disc',
                    help='extracted disc folder for --matching (default disc/)')
    ap.add_argument('--out', type=pathlib.Path, default=ROOT / 'port/build/game',
                    help='build folder (default port/build/game): wasm/ = wasm32 module, native/ = the game')
    ap.add_argument('--no-app', action='store_true', help='skip CvS2.app (macOS); the game binary is still built')
    ap.add_argument('--rebuild', action='store_true', help='rebuild the native game even if it looks up to date')
    a = ap.parse_args(argv)
    disc, out = a.disc.resolve(), a.out.resolve()
    app = platform.system() == 'Darwin' and not a.no_app
    try:
        t0 = time.monotonic()
        problems = missing_vendor(a.iso, app=app, matching=a.matching)
        if problems:
            raise BuildError('missing build setup:\n  - ' + '\n  - '.join(problems))
        hashes = expected_hashes()
        iso = None
        if a.iso:
            iso = a.iso.expanduser().resolve()
            if not iso.is_file():
                raise BuildError('no such ISO: %s' % iso)
            check_iso(iso)
            check_elf_bytes(iso_read(iso, ELF_NAME), '%s in %s' % (ELF_NAME, iso), hashes)
            log('ISO: SLUS-20246 hash OK')
        if a.matching:
            matching_build(iso, disc, hashes)
        wasm, native = out / 'wasm', out / 'native'
        game = native / 'boot_slice'
        if native_up_to_date(game) and not a.rebuild:
            log('native game: up to date (%s; --rebuild to redo)' % game)
        else:
            busy = running([game])
            if busy:
                raise BuildError('%s is running: quit it before rebuilding' % ', '.join(map(str, busy)))
            log('native game: wasm32 build, wasm2c and host compile, %s' % NATIVE_BUILD)
            run_logged(['make', '-s', '-C', 'port', 'bootslice-native', 'WASM_BOOT=%s' % wasm, 'NATIVE_BOOT=%s' % native],
                       'make -C port bootslice-native', out / 'build.log')
            if not game.is_file():
                raise BuildError('build finished without %s' % game)
        bundle = ROOT / 'build/app/CvS2.app'
        if app:
            log('macOS app: make -C port app')
            run(['make', '-s', '-C', 'port', 'app'], 'make -C port app', env={'GAME_BIN': str(game)})
        disc_arg = str(iso) if iso else str(disc) if (disc / ELF_NAME).is_file() else 'PATH/TO/your disc.iso'
        lines = ['done in %.0f s.' % (time.monotonic() - t0)]
        if app:
            lines.append('Open the app (choose your disc in it the first time):\n    open "%s"' % bundle)
        lines.append('Or run the game directly:\n    "%s" --disc "%s"' % (game, disc_arg))
        log(' '.join(lines[:1]) + '\n' + '\n'.join(lines[1:]))
        log('These files come from your disc: never commit, upload or share them.')
        print(bundle if app else game)
        return 0
    except BuildError as e:
        print('build_game: error: %s' % e, file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
