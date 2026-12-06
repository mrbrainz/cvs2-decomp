/* EABI32 entry for standalone disctest PRX (psp-gcc). */
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include "psp_entry.h"

PSP_MODULE_INFO("cvs2_disctest", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(-1024);

static char game_dir[192] = "ms0:/PSP/GAME/cvs2_p16";
const char *psp_game_dir(void) { return game_dir; }
const char *psp_eboot_path;

static char log_path[224];

void psp_log(const char *s) {
    SceUID fd;
    pspDebugScreenPrintf("%s", s);
    if (!log_path[0]) sniprintf(log_path, sizeof log_path, "%s/disctest.log", game_dir);
    fd = sceIoOpen(log_path, PSP_O_WRONLY | PSP_O_APPEND | PSP_O_CREAT, 0777);
    if (fd >= 0) {
        sceIoWrite(fd, s, strlen(s));
        sceIoClose(fd);
    }
}

void psp_mem_report(const char *when) { (void)when; }
void psp_prx_image_report(void) {}

int psp_mkdir_shim(const char *path) {
    int r = sceIoMkdir(path, 0777);
    return (r >= 0 || (unsigned)r == 0x80010011u) ? 0 : -1;
}

int __real_fseeko(FILE *, off_t, int);
int psp_fseeko_shim(const struct psp_fseeko_args *a) {
    return __real_fseeko(a->f, a->off, a->whence);
}

off_t __real_lseek(int, off_t, int);
off_t psp_lseek_shim(const struct psp_lseek_args *a) {
    return __real_lseek(a->fd, a->off, a->whence);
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

static int exit_cb(int a, int b, void *c) { (void)a; (void)b; (void)c; sceKernelExitGame(); return 0; }
static int cb_thread(SceSize a, void *b) {
    (void)a; (void)b;
    sceKernelRegisterExitCallback(sceKernelCreateCallback("exit", exit_cb, NULL));
    sceKernelSleepThreadCB();
    return 0;
}

int disctest_run(void);

int main(int argc, char **argv) {
    int t, rc;
    SceUID fd;
    if (argc > 0 && argv[0]) {
        const char *e = strrchr(argv[0], '/');
        if (e && (size_t)(e - argv[0]) < sizeof game_dir) {
            size_t len = (size_t)(e - argv[0]);
            memcpy(game_dir, argv[0], len);
            game_dir[len] = 0;
        }
        psp_eboot_path = argv[0];
    }
    t = sceKernelCreateThread("cb", cb_thread, 0x11, 0x1000, 0, 0);
    if (t >= 0) sceKernelStartThread(t, 0, 0);
    pspDebugScreenInit();

    sniprintf(log_path, sizeof log_path, "%s/disctest.log", game_dir);
    fd = sceIoOpen(log_path, PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777);
    if (fd >= 0) sceIoClose(fd);

    rc = disctest_run();
    if (env_autoexit() || rc >= 0) {
        sceKernelExitGame();
        return 0;
    }
    for (;;) sceDisplayWaitVblankStart();
}
