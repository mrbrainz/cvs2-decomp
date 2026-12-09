#!/usr/bin/env python3
"""Tests for the native host of the translated wasm module (wasm_host*.c, wasm_native.sh): a synthetic module is
built with the boot slice's link flags and run under node and natively. Needs emcc and node; a translator that is
not installed is skipped. No disc data.

WASM_TEST_MODULE=DIR keeps the synthetic module in DIR, or uses the one already there: the Windows CI job runs the one
the Linux job built (P103), so it needs no emcc."""
import os
import pathlib
import shutil
import subprocess
import sys
import tempfile
import unittest

here = pathlib.Path(__file__).resolve().parent
W2C2 = pathlib.Path(os.environ.get('W2C2', here.parent.parent / 'tools' / 'compilers' / 'w2c2'))

MODULE = os.environ.get('WASM_TEST_MODULE')
WINDOWS = sys.platform == 'win32'
EXE = 'boot_slice.exe' if WINDOWS else 'boot_slice'

GUEST = r'''
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

void port_host_sleep(double ms); /* include/port_os.h */
__attribute__((import_module("env"), import_name("port_snd_host_push"))) int port_snd_host_push(const short *pcm, unsigned frames);
__attribute__((import_module("env"), import_name("port_pad_host_read"))) int port_pad_host_read(void *out16);
__attribute__((import_module("env"), import_name("port_pad_host_rumble"))) void port_pad_host_rumble(int port, int small, int large);
__attribute__((import_module("env"), import_name("port_hal_host_create"))) int port_hal_host_create(int w, int h, float sx, float sy, int headless);
__attribute__((import_module("env"), import_name("port_host_present"))) void port_host_present(const void *rgba, int w, int h);
static void bits(const char *name, float v) { unsigned u; memcpy(&u, &v, 4); printf("fp %s %08x\n", name, u); }

int main(int argc, char **argv) {
    char buf[64], big[300];
    struct stat s;
    struct dirent *e;
    FILE *f;
    DIR *d;
    int i, fd;
    time_t t = 86400;
    printf("args %d %s %s\n", argc, argv[0], argc > 1 ? argv[1] : "-");
    printf("env %s %d\n", getenv("PORT_X"), getenv("HOME") != NULL);
    if (argc > 1 && !strcmp(argv[1], "trap")) { void (*volatile fn)(void) = 0; fn(); }
    if (argc > 1 && !strcmp(argv[1], "wild")) return *(volatile int *)0xf0000000u;
    if (argc > 1 && !strcmp(argv[1], "snd")) {   /* P155: the audio import (shims/host_snd.c port_snd_pump) */
        static short pcm[8] = { 1, -1, 2, -2, 3, -3, 0x7fff, -0x8000 };
        printf("snd %d\n", port_snd_host_push(pcm, 4));
        return 0;
    }
    if (argc > 1 && !strcmp(argv[1], "rumble")) {   /* P230: the motor import (shims/host_pad.c scePadSetActDirect) */
        port_pad_host_rumble(0, 1, 255);
        port_pad_host_rumble(1, 0, 128);
        port_pad_host_rumble(7, 1, 1000);   /* no such port: ignored */
        port_pad_host_rumble(0, 0, 0);
        printf("rumble done\n");
        return 0;
    }
    if (argc > 1 && !strcmp(argv[1], "pad")) {   /* P190: the pad import (shims/host_pad.c port_pad_poll) */
        unsigned char w[16];
        memset(w, 0xee, sizeof w);
        i = port_pad_host_read(w);
        printf("pad %d", i);
        for (fd = 0; fd < 16; fd++) printf(" %02x", w[fd]);
        printf("\n");
        return 0;
    }
    if (argc > 1 && !strcmp(argv[1], "window")) {   /* P103: no GPU, so the window shows the CPU frames */
        static unsigned px[64 * 48];
        printf("gpu %d\n", port_hal_host_create(64, 48, 1, 1, 0));
        for (i = 0; i < 3; i++) port_host_present(px, 64, 48);
        printf("shown\n");
        return 0;
    }
    for (i = 0; i < 64; i++) { char *p = malloc(1 << 20); if (!p) return 2; p[0] = (char)i; } /* heap growth */
    printf("grown %p\n", (void *)malloc(16));
    printf("mkdir %d %d\n", mkdir("d", 0777), mkdir("d", 0777));
    f = fopen("d/b", "w"); fputs("bravo", f); fclose(f);
    f = fopen("d/a", "w"); fputs("alpha\n", f); fclose(f);
    f = fopen("d/a", "a"); fputs("more", f); fclose(f);
    f = fopen("d/a", "r"); i = (int)fread(buf, 1, sizeof buf, f); fseek(f, 2, SEEK_SET); printf("read %d %c\n", i, fgetc(f)); fclose(f);
    printf("missing %d\n", fopen("d/none", "r") == NULL);
    printf("stat %d %ld %d\n", stat("d/a", &s), (long)s.st_size, S_ISREG(s.st_mode));
    fd = open("d/b", O_RDONLY);
    printf("fstat %d %ld tty %d\n", fstat(fd, &s), (long)s.st_size, isatty(fd));
    close(fd);
    d = opendir("d");
    while ((e = readdir(d))) printf("entry %s %d\n", e->d_name, e->d_type);
    closedir(d);
    printf("unlink %d %d rmdir %d\n", unlink("d/a"), unlink("d/b"), rmdir("d"));
    strftime(big, sizeof big, "%Y-%m-%d %H:%M %Z", localtime(&t));
    printf("time %s %d\n", big, time(NULL) > 1700000000);
    {
        volatile float one = 1, three = 3, five = 5, tiny = 0x1.8p-24f;
        volatile double tenth = 0.1;
        volatile int n = 16777219;
        bits("div", one / three);
        bits("add", one + tiny);
        bits("sqrt", __builtin_sqrtf(five));
        bits("int", (float)n);
        bits("demote", (float)tenth);
    }
    {
        struct timespec a, b;
        clock_gettime(CLOCK_MONOTONIC, &a);
        port_host_sleep(200);
        clock_gettime(CLOCK_MONOTONIC, &b);
        printf("slept %d\n", (b.tv_sec - a.tv_sec) * 1000 + (b.tv_nsec - a.tv_nsec) / 1000000 >= 199);
    }
    puts("end");
    return 0;
}
'''

NEAREST = {'div': '3eaaaaab', 'add': '3f800001', 'sqrt': '400f1bbd', 'int': '4b800002', 'demote': '3dcccccd'}


def tools():
    found = []
    if shutil.which('wasm2c'):
        found.append('wasm2c')
    if (W2C2 / 'w2c2' / 'build' / 'w2c2').exists():
        found.append('w2c2')
    return found


def built():
    return bool(MODULE) and pathlib.Path(MODULE, 'boot_slice.wasm').is_file()


@unittest.skipUnless((built() or shutil.which('emcc')) and shutil.which('node') and tools(), 'needs emcc, node and a translator')
class Native(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory()
        cls.dir = pathlib.Path(cls.tmp.name)
        cls.module = pathlib.Path(MODULE).resolve() if MODULE else cls.dir
        if not built():
            cls.module.mkdir(parents=True, exist_ok=True)
            (cls.module / 'guest.c').write_text(GUEST)
            subprocess.run(['emcc', '-O1', 'guest.c', '-o', 'boot_slice.js', '-sENVIRONMENT=node', '-sALLOW_MEMORY_GROWTH=1',
                            '-sSTACK_OVERFLOW_CHECK=2', '-sNODERAWFS=1', '-sEXIT_RUNTIME=1',
                            '--pre-js', str(here / 'wasm_env.js'),
                            '--js-library', str(here / 'wasm_sleep.js'), '-sEXPORTED_RUNTIME_METHODS=ENV'], cwd=cls.module, check=True)
        for t in tools():   # bash from the PATH: on Windows a bare "bash" can be WSL's
            subprocess.run([shutil.which('bash'), (here / 'wasm_native.sh').as_posix(), (cls.module / 'boot_slice.wasm').as_posix(),
                            (cls.dir / t).as_posix(), t], check=True)

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def run_guest(self, command, *args, **env):
        if not WINDOWS:   # the Windows C runtime does not know zone names
            env['TZ'] = 'Asia/Kolkata'
        with tempfile.TemporaryDirectory() as cwd:
            return subprocess.run([*command, *args], cwd=cwd, capture_output=True, text=True,
                                  env=dict(os.environ, PORT_X='seen', **env), stdin=subprocess.DEVNULL)

    def node(self):
        return ['node', str(self.module / 'boot_slice.js')]

    def test_same_behaviour_and_memory_as_node(self):
        dump = self.dir / 'node.mem'
        want = self.run_guest(self.node(), 'one', PORT_BOOT_MEMDUMP=str(dump))
        self.assertEqual(want.returncode, 0, want.stderr)
        self.assertIn('\nend\n', want.stdout)
        for t in tools():
            with self.subTest(t):
                other = self.dir / ('%s.mem' % t)
                # same length of path, which lives in guest memory
                other = other.with_name(('%s.mem' % t).rjust(len(dump.name), '_')[-len(dump.name):])
                got = self.run_guest([str(self.dir / t / EXE)], 'one', PORT_BOOT_MEMDUMP=str(other))
                self.assertEqual((got.returncode, got.stdout), (0, want.stdout), got.stderr)
                self.assertEqual(other.stat().st_size, dump.stat().st_size)

    def test_translated_float_operations_round_to_nearest(self):
        def fp(r):
            return dict(l.split()[1:] for l in r.stdout.splitlines() if l.startswith('fp '))
        for t in tools():
            with self.subTest(t):
                exe = [str(self.dir / t / EXE)]
                self.assertEqual(fp(self.run_guest(exe)), NEAREST)

    @unittest.skipIf(WINDOWS, 'no resource module')
    def test_sleep_blocks_without_using_the_processor(self):
        import resource
        for command in [self.node(), *([str(self.dir / t / EXE)] for t in tools())]:
            with self.subTest(command[0]):
                r = self.run_guest(command, 'one')
                self.assertIn('slept 1\n', r.stdout)
        for t in tools():  # natively the 200 ms sleep must not show up as processor time
            before = resource.getrusage(resource.RUSAGE_CHILDREN)
            self.run_guest([str(self.dir / t / EXE)], 'one')
            after = resource.getrusage(resource.RUSAGE_CHILDREN)
            self.assertLess(after.ru_utime + after.ru_stime - before.ru_utime - before.ru_stime, 0.15)

    def test_audio_push_is_captured_headless(self):
        # P155: node and a headless native run have no device (-1); PORT_SND_PCM_OUT gets the pushed frames as is
        self.assertIn('snd -1\n', self.run_guest(self.node(), 'snd').stdout)
        for t in tools():
            with self.subTest(t), tempfile.TemporaryDirectory() as out:
                pcm = pathlib.Path(out) / 'a.pcm'
                r = self.run_guest([str(self.dir / t / EXE)], 'snd', PORT_HEADLESS='1', PORT_SND_PCM_OUT=str(pcm))
                self.assertIn('snd -1\n', r.stdout)
                self.assertEqual(pcm.read_bytes(), bytes.fromhex('0100ffff0200feff0300fdffff7f0080'))

    def test_pad_read(self):
        # P190: node and a headless native run have no live input (-1, buffer untouched); with SDL3 a native run fills
        # both pads (u32 buttons, four stick bytes each). Buttons and sticks depend on what is connected, so only the
        # answer and that all 16 bytes were written are checked.
        untouched = 'pad -1' + ' ee' * 16 + '\n'
        self.assertIn(untouched, self.run_guest(self.node(), 'pad').stdout)
        sdl = bool(os.environ.get('SDL3_DIR')) or subprocess.run(['pkg-config', '--exists', 'sdl3']).returncode == 0
        for t in tools():
            with self.subTest(t):
                exe = [str(self.dir / t / EXE)]
                self.assertIn(untouched, self.run_guest(exe, 'pad', PORT_HEADLESS='1').stdout)
                r = self.run_guest(exe, 'pad', PORT_HEADLESS='0', PORT_INPUT='keyboard')
                if not sdl:
                    self.assertIn(untouched, r.stdout)
                    continue
                line = [l for l in r.stdout.splitlines() if l.startswith('pad ')][0].split()
                self.assertEqual(line[1], '0', r.stderr)
                self.assertNotIn('ee', line[2:])
                self.assertEqual(line[6:10] + line[14:18], ['80'] * 8)   # keyboard only: both pads' sticks centred

    def test_pad_rumble(self):
        # P230: the motor import links on every host and returns; headless, live (whatever gamepad is connected, none
        # in CI) and under a stand-in (PORT_PAD_RECORD_TEST) alike, and node has a stub.
        self.assertIn('rumble done', self.run_guest(self.node(), 'rumble').stdout)
        for t in tools():
            with self.subTest(t):
                exe = [str(self.dir / t / EXE)]
                for env in ({'PORT_HEADLESS': '1'}, {'PORT_HEADLESS': '0', 'PORT_INPUT': 'keyboard'},
                            {'PORT_HEADLESS': '0', 'PORT_PAD_RECORD_TEST': 'S1'}):
                    r = self.run_guest(exe, 'rumble', **env)
                    self.assertEqual(r.returncode, 0, r.stderr)
                    self.assertIn('rumble done', r.stdout)

    def test_window_without_a_gpu(self):
        # P103: an unknown SDL_GPU_DRIVER stands for a machine without Vulkan; the dummy video driver needs no display
        sdl = bool(os.environ.get('SDL3_DIR')) or subprocess.run(['pkg-config', '--exists', 'sdl3']).returncode == 0
        if not sdl:
            self.skipTest('needs SDL3')
        for t in tools():
            with self.subTest(t):
                r = self.run_guest([str(self.dir / t / EXE)], 'window', PORT_HEADLESS='0', PORT_NO_DIALOG='1',
                                   SDL_GPU_DRIVER='none', SDL_VIDEO_DRIVER='dummy')
                self.assertEqual(r.returncode, 0, r.stderr)
                self.assertIn('gpu 0\nshown\n', r.stdout)
                self.assertIn('[video] CPU frames shown by SDL renderer', r.stderr)

    def test_bad_indirect_call_traps(self):
        for t in tools():
            with self.subTest(t):
                r = self.run_guest([str(self.dir / t / EXE)], 'trap')
                self.assertEqual(r.returncode, 134, r.stderr)
                self.assertIn('[host] wasm trap', r.stderr)

    def test_wasm2c_traps_a_wild_read(self):
        if 'wasm2c' not in tools():
            self.skipTest('wasm2c not installed')
        r = self.run_guest([str(self.dir / 'wasm2c' / EXE)], 'wild')
        self.assertEqual(r.returncode, 134, r.stderr)


if __name__ == '__main__':
    unittest.main()
