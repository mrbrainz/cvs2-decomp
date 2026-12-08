/* sceIo disc reader (psp-gcc, EABI32): 64-bit SceOff sceIo bridge shims.
 * Sequential reads skip the seek.
 *
 * The file loader and the audio thread (music) read the same image: a
 * semaphore keeps one's seek and read together. A suspend kills open memory
 * stick files: the next read fails, so the file is opened again by its path
 * and the read repeated until the stick is back (P180). */
#include <pspkernel.h>
#include <pspiofilemgr.h>
#include <stdio.h>
#include <string.h>
#include "psp_disc_io.h"

#define MAX_FILES   4
#define READ_MAX    (64u * 1024u)   /* one read at most, so music never waits for a whole file */
#define RETRY_US    100000
#define RETRIES     80              /* 8 s */

__attribute__((weak)) void psp_log(const char *s) { (void)s; }

/* Callers hold an index into this, which outlives a reopen. */
static struct { int used; SceUID fd; SceOff pos; char path[192]; } files[MAX_FILES];
static SceUID sema = -1;
static unsigned st_bytes, st_us;

static void lock(void)
{
    if (sema < 0) sema = sceKernelCreateSema("cvs2_disc_io", 0, 1, 1, NULL);   /* first use: open, before audio */
    sceKernelWaitSema(sema, 1, NULL);
}
static void unlock(void) { sceKernelSignalSema(sema, 1); }

int psp_disc_io_open(const char *path, unsigned *size_lo, unsigned *size_hi)
{
    SceUID fd;
    SceOff sz;
    int i;
    if (strlen(path) >= sizeof files[0].path) return -1;
    fd = sceIoOpen(path, PSP_O_RDONLY, 0);
    if (fd < 0) return -1;
    sz = sceIoLseek(fd, 0, PSP_SEEK_END);
    if (sz <= 0) {
        sceIoClose(fd);
        return -1;
    }
    lock();
    for (i = 0; i < MAX_FILES && files[i].used; i++) {}
    if (i < MAX_FILES) {
        files[i].used = 1;
        files[i].fd = fd;
        files[i].pos = -1;
        strcpy(files[i].path, path);
    }
    unlock();
    if (i == MAX_FILES) {
        sceIoClose(fd);
        return -1;
    }
    if (size_lo) *size_lo = (unsigned)sz;
    if (size_hi) *size_hi = (unsigned)(sz >> 32);
    return i;
}

/* Bytes read (0 = end of file), < 0 = error. */
static int read_at(int h, SceOff off, void *dst, unsigned n)
{
    int r;
    if (files[h].fd < 0) return -1;
    if (files[h].pos != off && sceIoLseek(files[h].fd, off, PSP_SEEK_SET) != off) return -1;
    files[h].pos = -1;
    r = sceIoRead(files[h].fd, dst, n);
    if (r >= 0) files[h].pos = off + r;
    return r;
}

int psp_disc_io_read(const PspDiscRead *a)
{
    SceOff off = (SceOff)a->off_lo | ((SceOff)a->off_hi << 32);
    unsigned t0 = sceKernelGetSystemTimeLow(), n = a->n < READ_MAX ? a->n : READ_MAX;
    int h = a->fd, r, tries;
    if (h < 0 || h >= MAX_FILES || !files[h].used) return 0;
    lock();
    r = read_at(h, off, a->dst, n);
    for (tries = 0; r < 0 && tries < RETRIES; tries++) {
        if (tries) sceKernelDelayThread(RETRY_US);
        if (files[h].fd >= 0) sceIoClose(files[h].fd);
        files[h].fd = sceIoOpen(files[h].path, PSP_O_RDONLY, 0);
        files[h].pos = -1;
        r = read_at(h, off, a->dst, n);
    }
    if (tries) {
        char b[64];
        sniprintf(b, sizeof b, "[disc] reopened after %d tries: %08x\n", tries, (unsigned)r);
        psp_log(b);
    }
    if (r > 0) {
        st_bytes += (unsigned)r;
        st_us += sceKernelGetSystemTimeLow() - t0;
    }
    unlock();
    return r < 0 ? 0 : r;
}

static void (*job_fn)(void *);
static void *job_arg;
static SceUID job_sema = -1;

static int loader_thread(SceSize args, void *argp)
{
    (void)args; (void)argp;
    for (;;) {
        sceKernelWaitSema(job_sema, 1, NULL);
        job_fn(job_arg);
    }
    return 0;
}

int psp_disc_io_run(void (*fn)(void *), void *arg)
{
    static int up;   /* 1 = running, -1 = cannot */
    if (!up) {
        SceUID t;
        job_sema = sceKernelCreateSema("cvs2_loader", 0, 0, 1, NULL);
        /* below audio (0x12) and music (0x13), above the game: it mostly waits for the stick */
        t = job_sema < 0 ? -1 : sceKernelCreateThread("cvs2_loader", loader_thread, 0x14, 0x4000, PSP_THREAD_ATTR_USER, NULL);
        up = t >= 0 && sceKernelStartThread(t, 0, NULL) >= 0 ? 1 : -1;
    }
    if (up < 0) return -1;
    job_fn = fn;
    job_arg = arg;
    sceKernelSignalSema(job_sema, 1);
    return 0;
}

void psp_disc_io_wait(void) { sceKernelDelayThread(500); }

void psp_disc_io_close(int h)
{
    if (h < 0 || h >= MAX_FILES || !files[h].used) return;
    lock();
    if (files[h].fd >= 0) sceIoClose(files[h].fd);
    files[h].used = 0;
    unlock();
}

void psp_disc_io_stats(unsigned *bytes, unsigned *us)
{
    if (bytes) *bytes = st_bytes;
    if (us) *us = st_us;
    st_bytes = st_us = 0;
}
