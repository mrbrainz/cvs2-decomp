"""P98/P204: tools/build_game.py (vendor messages, ISO extraction and reuse, ELF hash check, native staleness) on a
synthetic ISO9660 image written by bsdtar. No disc data needed."""
from pathlib import Path
import hashlib
import io
import os
import shutil
import subprocess
import sys
import tempfile
import unittest
from contextlib import redirect_stderr, redirect_stdout

import build_game

ROOT = Path(__file__).resolve().parents[1]
HAVE_BSDTAR = shutil.which('bsdtar') is not None


def make_iso(tree, iso):
    r = subprocess.run(['bsdtar', '-cf', str(iso), '--format', 'iso9660', '-C', str(tree), '.'],
                       stdin=subprocess.DEVNULL, capture_output=True, text=True)
    assert r.returncode == 0, r.stderr


def disc_tree(base, elf=b'fake elf'):
    (base / 'PS2').mkdir(parents=True)
    (base / 'MODULES').mkdir()
    (base / build_game.ELF_NAME).write_bytes(elf)
    (base / 'SYSTEM.CNF').write_text('BOOT2 = cdrom0:\\SLUS_202.46;1\nVER = 1.00\n')
    (base / 'PS2/AFS00.AFS').write_bytes(b'A' * 5000)
    (base / 'MODULES/PADMAN.IRX').write_bytes(b'irx')


def hashes_of(data):
    return hashlib.sha256(data).hexdigest(), hashlib.sha1(data).hexdigest()


class Hashes(unittest.TestCase):
    def test_expected_hashes_come_from_tracked_sources(self):
        sha256, sha1 = build_game.expected_hashes()
        self.assertEqual(len(sha256), 64)
        self.assertEqual(sha1, '037d8b486b5cdeccae12299ced6a89292cffc0c3')

    def test_wrong_elf_is_refused(self):
        with self.assertRaisesRegex(build_game.BuildError, 'not the SLUS-20246'):
            build_game.check_elf_bytes(b'other', 'x', hashes_of(b'right'))
        build_game.check_elf_bytes(b'right', 'x', hashes_of(b'right'))


class Vendor(unittest.TestCase):
    def test_everything_missing_is_listed_with_a_fix(self):
        with tempfile.TemporaryDirectory() as d:
            problems = build_game.missing_vendor(Path('x.iso'), which=lambda _: None, root=Path(d), home=Path(d),
                                                 matching=True)
        text = '\n'.join(problems)
        for word in ('bsdtar', 'xcode-select', 'brew install ninja', 'pkg-config', 'mipsel-linux-gnu-binutils',
                     'brew install emscripten', 'brew install wabt', '.venv/bin/pip install -r requirements.txt',
                     'git submodule update --init', build_game.MWCC_DIR, 'wibo', 'cargo install tauri-cli'):
            self.assertIn(word, text)
        self.assertNotIn('PS2Recomp', text)

    def test_game_alone_needs_no_matching_setup(self):   # P217
        with tempfile.TemporaryDirectory() as d:
            text = '\n'.join(build_game.missing_vendor(None, which=lambda _: None, root=Path(d), home=Path(d)))
        for word in ('ninja', 'mipsel', 'splat', 'mwccgap', build_game.MWCC_DIR, 'wibo', 'bsdtar'):
            self.assertNotIn(word, text)
        for word in ('port/third_party/newlib', 'brew install emscripten', 'brew install wabt'):
            self.assertIn(word, text)

    def test_sdl3_missing(self):
        with tempfile.TemporaryDirectory() as d:
            problems = build_game.missing_vendor(None, which=lambda t: '/usr/bin/' + t, root=Path(d),
                                                 pkg_config_ok=False)
        self.assertTrue(any('brew install sdl3' in p for p in problems))
        self.assertFalse(any('bsdtar' in p for p in problems))

    def test_no_app_needs_no_tauri(self):
        with tempfile.TemporaryDirectory() as d:
            problems = build_game.missing_vendor(None, which=lambda t: None if t == 'cargo-tauri' else t,
                                                 root=Path(d), pkg_config_ok=True, app=False)
        self.assertFalse(any('tauri' in p for p in problems))

    def test_complete_setup(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            for p in ('.venv/bin/splat', 'tools/mwccgap/mwccgap.py', 'port/third_party/newlib/newlib/x',
                      build_game.MWCC_DIR + '/mwccps2.exe', 'tools/bin/wibo-macos', 'tools/bin/wibo-x86_64'):
                (root / p).parent.mkdir(parents=True, exist_ok=True)
                (root / p).write_text('')
            self.assertEqual(build_game.missing_vendor(Path('x'), which=lambda t: t, root=root,
                                                       pkg_config_ok=True, matching=True), [])

    def test_main_reports_missing_setup_without_traceback(self):
        err = io.StringIO()
        saved = build_game.missing_vendor
        build_game.missing_vendor = lambda iso, **_: ['ninja: brew install ninja']
        try:
            with redirect_stderr(err):
                self.assertEqual(build_game.main([]), 1)
        finally:
            build_game.missing_vendor = saved
        self.assertIn('build_game: error: missing build setup', err.getvalue())
        self.assertIn('brew install ninja', err.getvalue())


@unittest.skipUnless(HAVE_BSDTAR, 'bsdtar not installed')
class Extract(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.base = Path(self.tmp.name)

    def tearDown(self):
        self.tmp.cleanup()

    def test_extract_then_reuse(self):
        disc_tree(self.base / 'src')
        iso = self.base / 'game.iso'
        make_iso(self.base / 'src', iso)
        self.assertEqual(build_game.iso_members(iso)['PS2/AFS00.AFS'], 5000)
        disc = self.base / 'disc'
        self.assertEqual(build_game.extract(iso, disc, hashes_of(b'fake elf')), 4)
        self.assertEqual((disc / 'PS2/AFS00.AFS').read_bytes(), b'A' * 5000)
        self.assertTrue(os.access(disc / build_game.ELF_NAME, os.W_OK))
        self.assertEqual(build_game.extract(iso, disc, hashes_of(b'fake elf')), 0)  # second run: nothing to do
        (disc / 'MODULES/PADMAN.IRX').write_bytes(b'truncated!')  # wrong size: only this file again
        self.assertEqual(build_game.extract(iso, disc, hashes_of(b'fake elf')), 1)
        self.assertEqual((disc / 'MODULES/PADMAN.IRX').read_bytes(), b'irx')

    def test_wrong_disc_is_refused_before_extracting(self):
        disc_tree(self.base / 'src', elf=b'a different region')
        iso = self.base / 'game.iso'
        make_iso(self.base / 'src', iso)
        with self.assertRaisesRegex(build_game.BuildError, 'not the SLUS-20246'):
            build_game.extract(iso, self.base / 'disc', hashes_of(b'fake elf'))
        self.assertFalse((self.base / 'disc/PS2/AFS00.AFS').exists())

    def test_other_game_names_its_boot_file(self):
        src = self.base / 'src'
        (src / 'PS2').mkdir(parents=True)
        (src / 'SLES_123.45').write_bytes(b'x')
        (src / 'SYSTEM.CNF').write_text('BOOT2 = cdrom0:\\SLES_123.45;1\n')
        iso = self.base / 'game.iso'
        make_iso(src, iso)
        with self.assertRaisesRegex(build_game.BuildError, r'boots cdrom0:\\SLES_123.45'):
            build_game.extract(iso, self.base / 'disc', hashes_of(b'x'))

    def test_not_an_image(self):
        bad = self.base / 'bad.iso'
        bad.write_bytes(b'\0' * 4096)
        with self.assertRaises(build_game.BuildError):
            build_game.extract(bad, self.base / 'disc', hashes_of(b'x'))


class Staleness(unittest.TestCase):
    def test_newer_input_means_rebuild(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            for top in build_game.NATIVE_INPUTS:
                (root / top).mkdir(parents=True)
            listed = root / 'config/guest_pointers.txt'
            listed.write_text('x')
            os.utime(listed, (1000, 1000))
            game = root / 'out/boot_slice'
            self.assertFalse(build_game.native_up_to_date(game, root))   # not built
            game.parent.mkdir()
            game.write_text('bin')
            self.assertTrue(build_game.native_up_to_date(game, root))
            os.utime(game, (1000, 1000))
            os.utime(listed, None)
            self.assertFalse(build_game.native_up_to_date(game, root))   # newer input


class RunLogged(unittest.TestCase):
    def test_hides_only_the_expected_warning_and_keeps_failures(self):
        script = 'import sys; print(%r + " x"); print("real warning", file=sys.stderr); sys.exit(int(sys.argv[1]))' % (
            build_game.PROTOTYPE_NOISE)
        with tempfile.TemporaryDirectory() as tmp:
            logfile = Path(tmp, 'new/build.log')
            for code in (0, 3):
                with redirect_stdout(io.StringIO()) as o:
                    if code:
                        with self.assertRaisesRegex(build_game.BuildError, 'exit 3'):
                            build_game.run_logged([sys.executable, '-c', script, code], 'step', logfile)
                    else:
                        build_game.run_logged([sys.executable, '-c', script, code], 'step', logfile)
                self.assertIn('real warning', o.getvalue())
                self.assertNotIn(build_game.PROTOTYPE_NOISE, o.getvalue())
                self.assertIn(build_game.PROTOTYPE_NOISE, logfile.read_text())


if __name__ == '__main__':
    unittest.main()
