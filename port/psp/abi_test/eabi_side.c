/* psp-gcc (EABI32) side of the P13 ABI test: the PSP SDK's convention. */
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <stdio.h>
#include <string.h>
#include "abi_shim.h"

PSP_MODULE_INFO("cvs2_abi", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(-1024);

static char game_dir[192] = "ms0:/PSP/GAME/cvs2_abi";

static void log_line(const char *s) {
    char lp[224];
    SceUID fd;
    sniprintf(lp, sizeof lp, "%s/abi_test.log", game_dir);
    fd = sceIoOpen(lp, PSP_O_WRONLY | PSP_O_APPEND | PSP_O_CREAT, 0777);
    if (fd >= 0) {
        sceIoWrite(fd, s, strlen(s));
        sceIoClose(fd);
    }
}

static int env_autoexit(void) {
    char ep[224], buf[512];
    SceUID fd;
    int n;
    sniprintf(ep, sizeof ep, "%s/env.txt", game_dir);
    fd = sceIoOpen(ep, PSP_O_RDONLY, 0);
    if (fd < 0) return 0;
    n = sceIoRead(fd, buf, sizeof buf - 1);
    sceIoClose(fd);
    if (n <= 0) return 0;
    buf[n] = 0;
    return strstr(buf, "AUTOEXIT=1") != NULL;
}

int g4(int a, int b, int c, int d) { return a + 2 * b + 3 * c + 4 * d; }
int g6f(int a, int b, int c, int d, int e, float x) { return a + b + c + d + 10 * e + (int)(x * 100); }
float g_half(int a) { return a * 0.5f; }

/* shim: one pointer in, int out; identical in o32 and EABI32 */
int shim_g6f(const struct g6f_args *p) { return g6f(p->a, p->b, p->c, p->d, p->e, p->x); }

/* EABI caller of an o32 callback; canaries sit around the outgoing area */
int call_cb(int (*cb)(int, int, int, int), int *canary_ok) {
    volatile int c0 = 0x1234, c1 = 0x5678, c2 = 0x9abc, c3 = 0xdef0;
    int r = cb(1, 2, 3, 4);
    *canary_ok = c0 == 0x1234 && c1 == 0x5678 && c2 == 0x9abc && c3 == 0xdef0;
    return r;
}

void report(const char *name, int got, int want) {
    char line[160];
    const char *res = (got == want) ? "PASS" : "FAIL";
    pspDebugScreenPrintf("%-24s %s (got %d want %d)\n", name, res, got, want);
    sniprintf(line, sizeof line, "%-24s %s (got %d want %d)\n", name, res, got, want);
    log_line(line);
}

static int exit_cb(int a, int b, void *c) { (void)a; (void)b; (void)c; sceKernelExitGame(); return 0; }
static int cb_thread(SceSize a, void *b) {
    (void)a; (void)b;
    sceKernelRegisterExitCallback(sceKernelCreateCallback("exit", exit_cb, NULL));
    sceKernelSleepThreadCB();
    return 0;
}

int main(int argc, char **argv) {
    int t;
    if (argc > 0 && argv[0]) {
        const char *e = strrchr(argv[0], '/');
        if (e && (size_t)(e - argv[0]) < sizeof game_dir) {
            size_t len = (size_t)(e - argv[0]);
            memcpy(game_dir, argv[0], len);
            game_dir[len] = 0;
        }
    }
    t = sceKernelCreateThread("cb", cb_thread, 0x11, 0x1000, 0, 0);
    if (t >= 0) sceKernelStartThread(t, 0, 0);
    pspDebugScreenInit();
    pspDebugScreenPrintf("CvS2 PSP: o32 <-> EABI32 test\n\n");
    log_line("CvS2 PSP: o32 <-> EABI32 test\n");
    run_o32_tests();
    pspDebugScreenPrintf("\ndone\n");
    log_line("[abi_test] done\n");
    if (env_autoexit()) {
        sceKernelExitGame();
        return 0;
    }
    for (;;) sceDisplayWaitVblankStart();
}
