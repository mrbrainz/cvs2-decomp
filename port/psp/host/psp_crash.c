/* cvs2_crash.txt, whatever settings.txt says about the log (psp-gcc, EABI32).
 *
 * A report thread of its own watches for three things:
 *  - a CPU exception: cvs2exc.prx (../exc, kernel mode) parked the thread and
 *    left the registers (settings.txt crash_prx=on only);
 *  - a freeze: no game frame for FREEZE_POLLS. The game is left running, a
 *    recovery is noted. Also when HOME, Exit finds the game stuck;
 *  - a session that just stopped (battery, hard hang): cvs2_run.txt, written at
 *    each change of scene, is still there at the next start (settings.txt
 *    run_txt=on only).
 * Nothing here allocates: the heap may be what broke.
 * tools/crash_report.py names the addresses. */
#include <pspkernel.h>
#include <pspctrl.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <pspge.h>
#include <psprtc.h>
#include <kubridge.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "psp_crash.h"
#include "psp_entry.h"
#include "psp_platform.h"
#include "../exc/exc_shared.h"
#include "cvs2exc_prx.h"   /* generated: cvs2exc_prx[] */

#define POLL_US 250000
#define FREEZE_POLLS 60     /* 15 s: a bad disc read is retried for 8 s */
#define MAX_REPORTS 6       /* a session */
#define MAX_FILE (256 * 1024)
#define RING 4096

extern char _ftext[], _etext[], _end[];

static ExcShared S = { .magic = EXC_MAGIC };
static char crash_path[224], run_path[224], prx_path[224];
static char ring[RING];
static unsigned ring_n;     /* bytes ever written */
static char scene[128];
static volatile unsigned scene_n, frames;
static volatile int ended, home;
static SceUID main_thid = -1, crash_thid = -1, report_thid = -1;
static int reports, run_on;
static volatile int run_set, run_txt;   /* settings.txt run_txt, once it is read */

void psp_crash_note(const char *s) {
    unsigned n = ring_n;
    while (*s) ring[n++ % RING] = *s++;
    ring_n = n;
}

void psp_crash_frame(unsigned frame) { frames = frame; }

void psp_crash_scene(const char *s) {
    strncpy(scene, s, sizeof scene - 1);
    scene_n++;
}

/* ---- the file ---- */

static SceUID out_fd = -1;
static char out[2048];
static unsigned out_n;

static void out_flush(void) {
    if (out_fd >= 0 && out_n) sceIoWrite(out_fd, out, out_n);
    out_n = 0;
}

static void ch(char c) {
    if (out_n == sizeof out) out_flush();
    out[out_n++] = c;
}

/* %s %u %d %x (8 digits) */
static void p(const char *f, ...) {
    va_list ap;
    va_start(ap, f);
    for (; *f; f++) {
        char t[12];
        unsigned v;
        int n = 0;
        if (*f != '%') { ch(*f); continue; }
        switch (*++f) {
        case 's': { const char *s = va_arg(ap, const char *); while (*s) ch(*s++); break; }
        case 'x': v = va_arg(ap, unsigned); for (n = 28; n >= 0; n -= 4) ch("0123456789abcdef"[(v >> n) & 15]); break;
        case 'd':
        case 'u':
            v = va_arg(ap, unsigned);
            if (*f == 'd' && (int)v < 0) { ch('-'); v = 0u - v; }
            do t[n++] = (char)('0' + v % 10); while (v /= 10);
            while (n) ch(t[--n]);
            break;
        }
    }
    va_end(ap);
}

static int out_open(const char *path, int flags) {
    out_n = 0;
    out_fd = sceIoOpen(path, PSP_O_WRONLY | PSP_O_CREAT | flags, 0777);
    return out_fd >= 0;
}

static void out_close(void) {
    out_flush();
    if (out_fd >= 0) sceIoClose(out_fd);
    out_fd = -1;
}

static int report_open(const char *what) {
    ScePspDateTime t;
    SceIoStat st;
    if (reports >= MAX_REPORTS) return 0;
    reports++;
    memset(&st, 0, sizeof st);
    if (!out_open(crash_path, sceIoGetstat(crash_path, &st) >= 0 && st.st_size > MAX_FILE ? PSP_O_TRUNC : PSP_O_APPEND)) return 0;
    memset(&t, 0, sizeof t);
    sceRtcGetCurrentClockLocalTime(&t);
    p("\n==== %s ====\n%u-%u-%u %u:%u:%u\n", what, t.year, t.month, t.day, t.hour, t.minute, t.second);
    return 1;
}

static void state(void) {
    p("code %x-%x end %x (text %u bytes)\nframe %u, scene %s\n", (unsigned)_ftext, (unsigned)_etext, (unsigned)_end,
      (unsigned)(_etext - _ftext), frames, scene[0] ? scene : "none yet");
}

static void last_log(void) {
    unsigned n = ring_n, i = n > RING ? n - RING : 0;
    p("last log lines:\n");
    for (; i < n; i++) if (ring[i % RING]) ch(ring[i % RING]);
    p("\n");
}

static int is_ram(unsigned a) { return !(a & 3) && a >= 0x08800000u && a < 0x0C000000u - 4u; }

/* Words of the stack that point into the code: return addresses, some of them old */
static void stack_codes(unsigned sp, unsigned top) {
    int n = 0;
    unsigned a;
    if (!is_ram(sp)) { p("  stack pointer is bad\n"); return; }
    if (top <= sp || top - sp > 0x80000u) top = sp + 0x2000u;
    p("  stack:");
    for (a = sp; a < top && is_ram(a) && n < 48; a += 4) {
        unsigned v = *(const unsigned *)a;
        if (!(v & 3) && v >= (unsigned)_ftext + 8 && v < (unsigned)_etext) {
            p(" %x", v);
            n++;
        }
    }
    p("\n");
}

static void ask_kernel(const SceUID *ids, int n) {
    int i;
    memset(S.threads, 0, sizeof S.threads);
    for (i = 0; i < n; i++) S.threads[i].id = ids[i];
    S.nthreads = n;
    if (!S.ready) return;
    S.want = 1;
    for (i = 0; i < 20 && S.want; i++) sceKernelDelayThread(50000);
}

static void threads(void) {
    static SceUID ids[EXC_THREADS];
    int n = 0, i, j, self = sceKernelGetThreadId();
    if (sceKernelGetThreadmanIdList(SCE_KERNEL_TMID_Thread, ids, EXC_THREADS, &n) < 0) return;
    if (n > EXC_THREADS) n = EXC_THREADS;
    out_flush();
    ask_kernel(ids, n);
    if (!S.ready) p("cvs2exc.prx not loaded (crash_prx=on in settings.txt loads it): no thread positions or GE registers\n");
    p("ge: draw sync %d, regs", sceGeDrawSync(1));
    for (i = 0; i < 8; i++) p(" %x", S.ge[i]);
    p("\n");
    for (i = 0; i < n; i++) {
        static SceKernelThreadInfo t;
        const ExcThread *k = &S.threads[i];
        unsigned sp;
        memset(&t, 0, sizeof t);
        t.size = sizeof t;
        if (ids[i] == self || sceKernelReferThreadStatus(ids[i], &t) < 0) continue;
        if (!is_ram((unsigned)t.entry)) continue;   /* the system's */
        p("thread %s%s: status %d, wait %d id %x, priority %d\n  last call pc %x ra %x sp %x\n  registers: sp %x code", t.name,
          ids[i] == main_thid ? " (main)" : "", t.status, t.waitType, t.waitId, t.currentPriority,
          k->user_pc, k->user_ra, k->user_sp, k->sp);
        for (j = 0; j < 8 && k->code[j]; j++) p(" %x", k->code[j]);
        p("\n");
        sp = t.status != PSP_THREAD_WAITING && is_ram(k->sp) ? k->sp : k->user_sp;
        if (ids[i] != crash_thid && is_ram(sp)) stack_codes(sp, (unsigned)t.stack + (unsigned)t.stackSize);
    }
}

/* ---- crash ---- */

static const char *cause_name(unsigned c) {
    static const char *const n[] = { "interrupt", "TLB modified", "TLB load", "TLB store", "address error, load or code",
                                     "address error, store", "bus error, code", "bus error, data", "system call",
                                     "breakpoint", "bad instruction", "coprocessor unusable", "overflow", "trap", "14", "FPU" };
    c = (c >> 2) & 31;
    return c < 16 ? n[c] : "other";
}

static void crash(void) {
    static SceKernelThreadInfo t;
    const unsigned *r = S.regs;
    unsigned i, epc = r[EXC_EPC];
    int saved;
    SceCtrlData pad;

    crash_thid = S.crash_thread;
    if (main_thid != crash_thid) sceKernelSuspendThread(main_thid);
    reports = 0;   /* freezes never use up a crash's place */
    saved = report_open("CRASH");
    if (saved) {
        memset(&t, 0, sizeof t);
        t.size = sizeof t;
        sceKernelReferThreadStatus(crash_thid, &t);
        p("%s in thread %s\nepc %x ra %x badvaddr %x cause %x status %x\nlo %x hi %x fcsr %x\n", cause_name(r[EXC_CAUSE]),
          t.name, epc, r[31], r[EXC_BADVADDR], r[EXC_CAUSE], r[EXC_STATUS], r[EXC_LO], r[EXC_HI], r[EXC_FSR]);
        state();
        for (i = 0; i < 32; i++) p("r%u %x%s", i, r[i], i % 4 == 3 ? "\n" : "  ");
        out_flush();
        stack_codes(r[29], (unsigned)t.stack + (unsigned)t.stackSize);
        if (is_ram(epc - 16) && is_ram(epc + 16)) {
            p("  code at epc-16:");
            for (i = 0; i < 8; i++) p(" %x", ((const unsigned *)(epc - 16))[i]);
            p("\n");
        }
        last_log();
        out_close();
        /* Again for the part that asks the kernel: the above is on the memory stick */
        if (out_open(crash_path, PSP_O_APPEND)) {
            threads();
            p("==== end ====\n");
            out_close();
        }
        sceIoRemove(run_path);
    }
    pspDebugScreenInit();
    pspDebugScreenSetBackColor(0x00400000);
    pspDebugScreenClear();
    pspDebugScreenPrintf("\n  Capcom vs SNK 2 crashed.\n\n  %s\n\n", saved ? "The report is in cvs2_crash.txt, in the game folder." :
                         "The report could not be saved. Photograph this screen.");
    pspDebugScreenPrintf("  EPC %08X  RA %08X  address %08X  cause %08X\n\n  Press X to exit.\n", epc, r[31], r[EXC_BADVADDR], r[EXC_CAUSE]);
    for (;;) {
        sceKernelDelayThread(50000);
        memset(&pad, 0, sizeof pad);
        if (sceCtrlPeekBufferPositive(&pad, 1) > 0 && (pad.Buttons & PSP_CTRL_CROSS)) sceKernelExitGame();
    }
}

/* ---- the report thread ---- */

static void write_run(void) {
    if (!run_txt || !out_open(run_path, PSP_O_TRUNC)) return;
    state();
    last_log();
    out_close();
}

static void last_session(void) {
    int n;
    SceUID fd = sceIoOpen(run_path, PSP_O_RDONLY, 0);
    if (fd < 0) return;
    if (report_open("THE SESSION BEFORE THIS ONE JUST STOPPED")) {
        p("No exit and no crash report: switched off, or the whole PSP hung. At its last change of scene:\n");
        out_flush();
        while ((n = sceIoRead(fd, out, sizeof out)) > 0) { out_n = (unsigned)n; out_flush(); }
        p("==== end ====\n");
        out_close();
    }
    sceIoClose(fd);
    reports = 0;
}

static void freeze(void) {
    state();
    last_log();
    threads();
    p("==== end ====\n");
    out_close();
}

static int report_thread(SceSize args, void *argp) {
    unsigned seen = 0, scene_seen = 0;
    int still = 0, frozen = 0, stuck = 0;   /* stuck: frozen, kept after HOME */
    (void)args;
    (void)argp;
    while (!ended) {
        sceKernelDelayThread(POLL_US);
        if (S.crashed) crash();
        if (ended) break;
        if (run_set) {
            run_set = 0;
            if (run_txt) {
                last_session();
                write_run();
            } else {
                sceIoRemove(run_path);   /* left by a session that had it on */
            }
        }
        if (scene_n != scene_seen) {
            scene_seen = scene_n;
            write_run();
        }
        if (frames != seen || psp_plat_suspended() || psp_plat_exit_requested()) {
            if (frozen && frames != seen && report_open("the game went on after that freeze")) out_close();
            if (frames != seen) stuck = 0;
            seen = frames;
            still = frozen = 0;
        } else if (seen && ++still == FREEZE_POLLS && report_open("FREEZE")) {
            frozen = stuck = 1;
            p("no new frame for %u s\n", FREEZE_POLLS * (POLL_US / 1000) / 1000);
            freeze();
        }
        if (home) {
            unsigned f = frames;
            sceKernelDelayThread(POLL_US);
            if (f != frames || ended) break;   /* only slow to end */
            if (report_open("FREEZE, ended by HOME, Exit")) {
                if (stuck) { p("the freeze above\n"); out_close(); }
                else freeze();
            }
            break;
        }
    }
    if (run_txt) sceIoRemove(run_path);
    return 0;
}

/* ---- start, end, tests ---- */

static int prx_same(void) {
    static unsigned char b[1024];
    unsigned at = 0;
    int n, same = 1;
    SceUID fd = sceIoOpen(prx_path, PSP_O_RDONLY, 0);
    if (fd < 0) return 0;
    while (same && (n = sceIoRead(fd, b, sizeof b)) > 0) {
        same = at + (unsigned)n <= sizeof cvs2exc_prx && !memcmp(b, cvs2exc_prx + at, (unsigned)n);
        at += (unsigned)n;
    }
    sceIoClose(fd);
    return same && at == sizeof cvs2exc_prx;
}

static void load_prx(void) {
    ExcShared *arg = &S;
    int m, r = -1, st = 0;
    if (!prx_same()) {
        SceUID fd = sceIoOpen(prx_path, PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777);
        if (fd >= 0) {
            sceIoWrite(fd, cvs2exc_prx, sizeof cvs2exc_prx);
            sceIoClose(fd);
        }
    }
    m = kuKernelLoadModule(prx_path, 0, NULL);
    if (m >= 0) r = sceKernelStartModule(m, sizeof arg, &arg, &st, NULL);
    {
        char b[96];
        sniprintf(b, sizeof b, "[crash] cvs2exc.prx: load %08x start %08x, %s\n", (unsigned)m, (unsigned)r,
                  S.ready ? "crash reports on" : "NO crash reports");
        psp_log(b);
    }
}

static void game_path(char *b, const char *name) {
    strcpy(b, psp_game_dir());   /* < 192 */
    strcat(b, name);
}

void psp_crash_init(void) {
    main_thid = sceKernelGetThreadId();
    S.text_lo = (unsigned)_ftext + 8;
    S.text_hi = (unsigned)_etext;
    game_path(crash_path, "/cvs2_crash.txt");
    game_path(run_path, "/cvs2_run.txt");
    game_path(prx_path, "/cvs2exc.prx");
    /* PSPLink has its own exception handler, and is reset rather than left */
    if (strncmp(crash_path, "host", 4)) run_on = 1;
    report_thid = sceKernelCreateThread("cvs2_report", report_thread, 0x11, 0x2000, PSP_THREAD_ATTR_USER, NULL);
    if (report_thid >= 0) sceKernelStartThread(report_thid, 0, NULL);
}

void psp_crash_prx(int on) {
    if (!run_on) return;
    if (on) load_prx();
    else sceIoRemove(prx_path);   /* left by a session that had it on */
}

void psp_crash_run(int on) {
    if (!run_on) return;
    run_txt = on;
    run_set = 1;   /* the report thread does the rest */
}

void psp_crash_home(void) {
    SceUInt us = 4000000;
    home = 1;
    if (report_thid >= 0) sceKernelWaitThreadEnd(report_thid, &us);
}

void psp_crash_end(void) {
    SceUInt us = 1000000;
    ended = 1;
    if (report_thid >= 0) sceKernelWaitThreadEnd(report_thid, &us);   /* it removes cvs2_run.txt */
}

static int test_thread(SceSize args, void *argp) {
    (void)args;
    (void)argp;
    *(volatile int *)4 = 1;
    return 0;
}

void psp_crash_test(int kind) {
    psp_log((kind & 1) == 0 ? "[crash] FREEZETEST\n" : "[crash] CRASHTEST\n");
    if (kind == 3) {
        SceUID t = sceKernelCreateThread("cvs2_test", test_thread, 0x18, 0x1000, PSP_THREAD_ATTR_USER, NULL);
        if (t >= 0) sceKernelStartThread(t, 0, NULL);
    }
    if (kind == 1) {
        *(volatile int *)4 = 1;
        /* Only an emulator gets here: the report without the kernel's part */
        S.regs[EXC_EPC] = S.regs[31] = (unsigned)psp_crash_test;
        S.regs[29] = (unsigned)__builtin_frame_address(0);
        S.regs[EXC_CAUSE] = 5 << 2;
        S.crash_thread = sceKernelGetThreadId();
        S.crashed = 1;
        sceKernelSleepThread();
    }
    if (kind == 4) psp_plat_test_exit();
    while (kind == 2 || kind == 4) __asm__ volatile("nop");
}
