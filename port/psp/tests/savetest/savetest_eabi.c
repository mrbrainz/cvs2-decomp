/* EABI32 entry & logger for standalone P178 savetest PRX (psp-gcc). */
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "psp_entry.h"
#include "psp_platform.h"

PSP_MODULE_INFO("cvs2_savetest", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(-1024);

static char game_dir[192] = "ms0:/PSP/GAME/cvs2_p178";
const char *psp_eboot_path;

void psp_log(const char *s)
{
    char lp[224];
    SceUID fd;
    if (!s) return;
    sniprintf(lp, sizeof lp, "%s/savetest.log", game_dir);
    fd = sceIoOpen(lp, PSP_O_WRONLY | PSP_O_APPEND | PSP_O_CREAT, 0777);
    if (fd >= 0) {
        sceIoWrite(fd, s, strlen(s));
        sceIoClose(fd);
    }
}

void savetest_report(const char *name, int pass, int d1, int d2)
{
    char line[192];
    const char *res = pass ? "PASS" : "FAIL";
    pspDebugScreenPrintf("%-34s %s (%d, %d)\n", name, res, d1, d2);
    sniprintf(line, sizeof line, "%-34s %s (%d, %d)\n", name, res, d1, d2);
    psp_log(line);
}

int savetest_run_o32(void);

int main(int argc, char **argv)
{
    int fails;
    char line[96];

    if (argc > 0 && argv[0]) {
        const char *e;
        psp_eboot_path = argv[0];
        e = strrchr(argv[0], '/');
        if (e && (size_t)(e - argv[0]) < sizeof game_dir) {
            size_t len = (size_t)(e - argv[0]);
            memcpy(game_dir, argv[0], len);
            game_dir[len] = 0;
        }
    }

    {
        char lp[224];
        SceUID fd;
        sniprintf(lp, sizeof lp, "%s/savetest.log", game_dir);
        fd = sceIoOpen(lp, PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777);
        if (fd >= 0) sceIoClose(fd);
    }

    psp_plat_init();
    pspDebugScreenInit();
    pspDebugScreenPrintf("CvS2 PSP P178 savetest\n\n");
    psp_log("[savetest] start\n");

    fails = savetest_run_o32();

    sniprintf(line, sizeof line, "\n[savetest] %s (fails=%d)\n",
              fails == 0 ? "ALL PASSED" : "FAILED", fails);
    pspDebugScreenPrintf("%s", line);
    psp_log(line);

    sceKernelDelayThread(1500000);
    sceKernelExitGame();
    return 0;
}
