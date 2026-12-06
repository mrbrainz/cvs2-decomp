/* EABI32 entry & logger for standalone P21 sndtest PRX (psp-gcc). */
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_platform.h"

PSP_MODULE_INFO("cvs2_sndtest", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(-1024);

static char game_dir[192] = "ms0:/PSP/GAME/cvs2_p21";

void psp_log(const char *s) {
    char lp[224];
    SceUID fd;
    if (!s) return;
    sniprintf(lp, sizeof lp, "%s/sndtest.log", game_dir);
    fd = sceIoOpen(lp, PSP_O_WRONLY | PSP_O_APPEND | PSP_O_CREAT, 0777);
    if (fd >= 0) {
        sceIoWrite(fd, s, strlen(s));
        sceIoClose(fd);
    }
}

void sndtest_report(const char *name, int pass, int d1, int d2) {
    char line[192];
    const char *res = pass ? "PASS" : "FAIL";
    pspDebugScreenPrintf("%-34s %s (%d, %d)\n", name, res, d1, d2);
    sniprintf(line, sizeof line, "%-34s %s (%d, %d)\n", name, res, d1, d2);
    psp_log(line);
}

void sndtest_sleep_ms(int ms) {
    if (ms > 0) sceKernelDelayThread((SceUInt)ms * 1000u);
}

static void load_env(void) {
    char ep[224], buf[1024];
    SceUID fd;
    int n;
    char *p;
    sniprintf(ep, sizeof ep, "%s/env.txt", game_dir);
    fd = sceIoOpen(ep, PSP_O_RDONLY, 0);
    if (fd < 0) return;
    n = sceIoRead(fd, buf, sizeof buf - 1);
    sceIoClose(fd);
    if (n <= 0) return;
    buf[n] = 0;
    p = buf;
    while (*p) {
        char *nl = strchr(p, '\n');
        char *eq;
        if (nl) *nl = 0;
        {
            size_t len = strlen(p);
            if (len > 0 && p[len - 1] == '\r') p[len - 1] = 0;
        }
        if (p[0] && p[0] != '#') {
            eq = strchr(p, '=');
            if (eq) {
                *eq = 0;
                setenv(p, eq + 1, 1);
            }
        }
        if (!nl) break;
        p = nl + 1;
    }
}

int sndtest_run_o32(void);

int main(int argc, char **argv) {
    int fails;
    char line[96];

    if (argc > 0 && argv[0]) {
        const char *e = strrchr(argv[0], '/');
        if (e && (size_t)(e - argv[0]) < sizeof game_dir) {
            size_t len = (size_t)(e - argv[0]);
            memcpy(game_dir, argv[0], len);
            game_dir[len] = 0;
        }
    }

    {
        char lp[224];
        SceUID fd;
        sniprintf(lp, sizeof lp, "%s/sndtest.log", game_dir);
        fd = sceIoOpen(lp, PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777);
        if (fd >= 0) sceIoClose(fd);
    }

    load_env();
    psp_plat_init();
    pspDebugScreenInit();
    pspDebugScreenPrintf("CvS2 PSP P21 sndtest\n\n");
    psp_log("[sndtest] start\n");

    fails = sndtest_run_o32();
    psp_plat_mark_main_done();

    sniprintf(line, sizeof line, "[sndtest] %s (fails=%d)\n",
              fails == 0 ? "ALL PASSED" : "FAILED", fails);
    pspDebugScreenPrintf("\n%s", line);
    psp_log(line);

    {
        const char *ae = getenv("AUTOEXIT");
        if (ae && *ae && *ae != '0') {
            sceKernelExitGame();
            return 0;
        }
    }

    for (;;)
        sceDisplayWaitVblankStart();
}
