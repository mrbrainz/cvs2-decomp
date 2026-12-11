/* PSP module entry (psp-gcc, EABI32): kernel setup, log, EABI shims, then o32 host. */
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <psppower.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "psp_crash.h"
#include "psp_entry.h"
#include "psp_platform.h"

PSP_MODULE_INFO("cvs2", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
PSP_MAIN_THREAD_STACK_SIZE_KB(512);
PSP_HEAP_SIZE_KB(-1024);   /* all user memory except 1 MB for kernel/threads */

static char game_dir[192] = "ms0:/PSP/GAME/cvs2";
const char *psp_game_dir(void) { return game_dir; }
const char *psp_eboot_path;

static const char *gpath(char *b, unsigned n, const char *name) {
    /* sniprintf only: snprintf in libc_o32.c is o32 */
    if (strlen(game_dir) + 1 + strlen(name) >= n) { b[0] = 0; return b; }
    strcpy(b, game_dir);
    strcat(b, "/");
    strcat(b, name);
    return b;
}

static char lp[224];
#define LOG_PATH (lp[0] ? lp : gpath(lp, sizeof lp, "cvs2_psp.log"))
static int log_ok;
int psp_log_screen;
static char early[4096];   /* lines before psp_log_start; with the log off, kept in case the game fails to start */
static unsigned early_n;

void psp_log(const char *s) {
    if (s != early) psp_crash_note(s);
    if (psp_log_screen)
        pspDebugScreenPrintf("%s", s);
    if (log_ok) {
        SceUID fd = sceIoOpen(LOG_PATH, PSP_O_WRONLY | PSP_O_APPEND | PSP_O_CREAT, 0777);
        if (fd >= 0) {
            sceIoWrite(fd, s, strlen(s));
            sceIoClose(fd);
        }
    } else if (early_n + strlen(s) < sizeof early) {
        strcpy(early + early_n, s);
        early_n += strlen(s);
    }
}

void psp_log_start(int on) {
    char prev[224];
    int screen = psp_log_screen;
    if (log_ok) return;
    gpath(prev, sizeof prev, "cvs2_psp.prev.log");
    sceIoRemove(prev);
    if (!on) { sceIoRemove(LOG_PATH); return; }
    sceIoRename(LOG_PATH, prev);
    log_ok = 1;
    psp_log_screen = 0;
    psp_log(early);
    psp_log_screen = screen;
}

/* EABI32 bridge shims (single pointer arg) */
int __real_fseeko(FILE *, off_t, int);
int psp_fseeko_shim(const struct psp_fseeko_args *a) {
    return __real_fseeko(a->f, a->off, a->whence);
}

off_t __real_lseek(int, off_t, int);
off_t psp_lseek_shim(const struct psp_lseek_args *a) {
    return __real_lseek(a->fd, a->off, a->whence);
}

int psp_mkdir_shim(const char *path) {
    int r = sceIoMkdir(path, 0777);
    return (r >= 0 || (unsigned)r == 0x80010011u) ? 0 : -1;
}

int psp_read_file_range(const struct psp_read_args *a) {
    SceUID fd = sceIoOpen(a->path, PSP_O_RDONLY, 0);
    unsigned got = 0;
    if (fd < 0) return -1;
    if (a->offset && sceIoLseek32(fd, (int)a->offset, PSP_SEEK_SET) < 0) {
        sceIoClose(fd);
        return -2;
    }
    while (got < a->size) {
        int r = sceIoRead(fd, (char *)a->buf + got, a->size - got);
        if (r <= 0) break;
        got += (unsigned)r;
    }
    sceIoClose(fd);
    return (int)got;
}

extern char _ftext[], _etext[], _fdata[], _edata[], _fbss[], _end[];

void psp_prx_image_report(void) {
    char b[192];
    unsigned text_kb = (unsigned)(_etext - _ftext) >> 10;
    unsigned ro_kb = (unsigned)(_fdata - _etext) >> 10;
    unsigned data_kb = (unsigned)(_fbss - _fdata) >> 10;
    unsigned bss_kb = (unsigned)(_end - _fbss) >> 10;
    unsigned tot_kb = (unsigned)(_end - _ftext) >> 10;
    sniprintf(b, sizeof b,
              "[mem] prx image: total %u KB (.text %u KB, .rodata %u KB, .data %u KB, .bss %u KB)\n",
              tot_kb, text_kb, ro_kb, data_kb, bss_kb);
    psp_log(b);
    sniprintf(b, sizeof b, "[host] code base 0x%08x\n", (unsigned)(uintptr_t)_ftext);
    psp_log(b);
}

void psp_mem_report(const char *when) {
    char b[224];
    struct mallinfo mi = mallinfo();
    sniprintf(b, sizeof b,
              "[mem] %s: kernel free %u KB (largest %u KB), malloc arena %u KB, in use %u KB, free %u KB\n",
              when, sceKernelTotalFreeMemSize() / 1024, sceKernelMaxFreeMemSize() / 1024,
              (unsigned)mi.arena / 1024, (unsigned)mi.uordblks / 1024, (unsigned)mi.fordblks / 1024);
    psp_log(b);
}

int main(int argc, char **argv) {
    int rc;

    psp_eboot_path = argc > 0 ? argv[0] : NULL;
    if (psp_eboot_path) {
        const char *e = strrchr(psp_eboot_path, '/');
        unsigned n = e ? (unsigned)(e - psp_eboot_path) : 0;
        if (n && n < sizeof game_dir) {
            memcpy(game_dir, psp_eboot_path, n);
            game_dir[n] = 0;
        }
    }

    psp_plat_init();
    pspDebugScreenInit();

    psp_log("[host] start\n");
    psp_prx_image_report();
    psp_crash_init();
    rc = cvs2_psp_run();
    if (rc) psp_log_start(1);
    {
        char line[64];
        sniprintf(line, sizeof line, "[host] done rc=%d\n", rc);
        psp_log(line);
    }
    psp_crash_end();
    psp_plat_mark_main_done();   /* last: after HOME, Exit the game is ended at once */
    sceKernelExitGame();
    return 0;
}

/* A block of the user partition outside newlib's heap (psp_spare.c), or NULL. */
void *psp_user_block(unsigned n) {
    SceUID id = sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER, "cvs2_spare", PSP_SMEM_Low, n, NULL);
    return id >= 0 ? sceKernelGetBlockHeadAddr(id) : NULL;
}
