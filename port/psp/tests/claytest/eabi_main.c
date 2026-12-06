/* EABI32 entry point for cvs2_claytest PRX (P20). */
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <stdio.h>
#include <string.h>
#include "claytest.h"

PSP_MODULE_INFO("cvs2_claytest", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(-1024);

static char game_dir[192] = "ms0:/PSP/GAME/cvs2_p20";

void ct_log(const char *s)
{
    char lp[224];
    SceUID fd;
    pspDebugScreenPrintf("%s", s);
    sniprintf(lp, sizeof lp, "%s/claytest.log", game_dir);
    fd = sceIoOpen(lp, PSP_O_WRONLY | PSP_O_APPEND | PSP_O_CREAT, 0777);
    if (fd >= 0) {
        sceIoWrite(fd, s, strlen(s));
        sceIoClose(fd);
    }
}

void ct_report(const char *name, int pass, const char *detail)
{
    char line[256];
    if (detail && detail[0]) {
        sniprintf(line, sizeof line, "%-38s %s (%s)\n", name, pass ? "PASS" : "FAIL", detail);
    } else {
        sniprintf(line, sizeof line, "%-38s %s\n", name, pass ? "PASS" : "FAIL");
    }
    ct_log(line);
}

void ct_report_fmt(const CtReportArgs *r)
{
    char detail[128];
    sniprintf(detail, sizeof detail, r->fmt, r->a, r->b, r->c, r->d);
    ct_report(r->name, r->pass, detail);
}

static int env_autoexit(void)
{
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

static int exit_cb(int a, int b, void *c)
{
    (void)a; (void)b; (void)c;
    sceKernelExitGame();
    return 0;
}

static int cb_thread(SceSize a, void *b)
{
    (void)a; (void)b;
    sceKernelRegisterExitCallback(sceKernelCreateCallback("exit", exit_cb, NULL));
    sceKernelSleepThreadCB();
    return 0;
}

int main(int argc, char **argv)
{
    int t, fails;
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
    ct_log("CvS2 PSP: P20 Hardware-T&L Clay 3D test\n");
    fails = run_clay_tests();
    if (fails == 0) {
        ct_log("[claytest] ALL PASSED\n");
    } else {
        char msg[64];
        sniprintf(msg, sizeof msg, "[claytest] FAIL (%d checks)\n", fails);
        ct_log(msg);
    }

    if (env_autoexit()) {
        sceKernelExitGame();
        return 0;
    }
    for (;;) sceDisplayWaitVblankStart();
}
