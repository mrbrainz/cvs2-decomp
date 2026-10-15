/* flib memory-card glue (flupdate): ps2McModuleInit, ps2McInit, ps2McSync over the sceMc* shims in host_file.c.
   The per-call wrappers ps2McOpen/Read/... are game code (pshl15, still asm): they issue sceMc*, store the
   command and args in Ps2_card_work, and ps2McSync polls sceMcSync and re-issues them on error. */
#include <string.h>
#include "port_mc.h"

int sceMcInit(void); int sceMcSync(int mode, int *cmd, int *result);
void *flMemset(void *, int, int);
/* pshl15 wrappers, re-issued by ps2McSync on error (signatures from their asm). */
int ps2McGetInfo(int port, int slot);
int ps2McChdir(int port, int slot, const char *name);
int ps2McMkdir(int port, int slot, const char *name);
int ps2McGetDir(int port, int slot, const char *name, int maxent, void *table);
int ps2McFormat(int port, int slot);
int ps2McOpen(int port, int slot, const char *name, int mode);
int ps2McClose(int fd);
int ps2McSeek(int fd, int offset, int whence);
int ps2McRead(int fd, void *buf, int size);
int ps2McWrite(int fd, void *buf, int size);
int ps2McFlush(int fd);
int ps2McDelete(int port, int slot, const char *name);
int ps2McGetEntSpace(int port, int slot, const char *name);

PS2_CARD_WORK Ps2_card_work;
unsigned char Ps2_slot_work[2][12];

/* PS2: flPS2IopModuleLoad of the mcman/mcserv IRX modules, returns 1. Host: nothing to load. */
int ps2McModuleInit(void) { return 1; }

/* sceMcInit until it stops returning -101 (IOP not ready), clear the work areas, return 1. */
int ps2McInit(void) {
    while (sceMcInit() == -101) {}
    flMemset(&Ps2_card_work, 0, sizeof Ps2_card_work);
    flMemset(Ps2_slot_work, 0, sizeof Ps2_slot_work);
    return 1;
}

/* Re-issue the failed command (cmd cleared first so the wrapper accepts it). */
static int retry(void) {
    PS2_CARD_WORK *w = &Ps2_card_work;
    int cmd = w->cmd;
    w->cmd = 0;
    switch (cmd) {
    case 0x01: ps2McGetInfo(w->port, w->slot); break;
    case 0x02: ps2McOpen(w->port, w->slot, w->name, w->mode); break;
    case 0x03: ps2McClose(w->fd); break;
    case 0x04: ps2McSeek(w->fd, w->offset, w->whence); break;
    case 0x05: ps2McRead(w->fd, w->buf, w->size); break;
    case 0x06: ps2McWrite(w->fd, w->buf, w->size); break;
    case 0x0A: ps2McFlush(w->fd); break;
    case 0x0B: ps2McMkdir(w->port, w->slot, w->name); break;
    case 0x0C: ps2McChdir(w->port, w->slot, w->name); break;
    case 0x0D: ps2McGetDir(w->port, w->slot, w->name, w->maxent, w->table); break;
    case 0x0F: ps2McDelete(w->port, w->slot, w->name); break;
    case 0x10: ps2McFormat(w->port, w->slot); break;
    case 0x12: ps2McGetEntSpace(w->port, w->slot, w->name); break;
    }
    return -1;
}

/* Poll the pending glue command. wait=0: one sceMcSync(1) poll; wait!=0: loop until done (including retries).
   Returns 0 = no command pending or it succeeded (cmd and retry cleared), -1 = still busy or re-issued after
   an error, 1 = failed after the retries ran out (cmd cleared; GetInfo -1/-2 "new card" also returns 1).
   Results stay in Ps2_card_work.cmd/result. The host sceMcSync finishes every call at once, so busy only
   comes from a re-issue. */
int ps2McSync(int wait) {
    PS2_CARD_WORK *w = &Ps2_card_work;
    int r, err;
    for (;;) {
        if (!w->cmd) return 0;
        if (wait) { while (sceMcSync(1, &w->cmd, &w->result) != 1) {} }
        else if (sceMcSync(1, &w->cmd, &w->result) != 1) return -1;
        r = w->result;
        switch (w->cmd) {
        case 0x01:                                   /* GetInfo: < -2 retried, -1/-2 reported as 1 */
            if (r < -2) err = 1;
            else if (r < 0) { w->cmd = 0; return 1; }
            else err = 0;
            break;
        case 0x02: case 0x04: case 0x05: case 0x06: case 0x0B: case 0x0C: case 0x0D: case 0x12:
            err = r < 0; break;                      /* fd / byte count / entry count / space on success */
        case 0x03: case 0x0A: case 0x0F: case 0x10:
            err = r != 0; break;
        default:
            err = 0; break;
        }
        if (!err) { w->cmd = 0; w->retry = 0; return 0; }
        if (--w->retry == 0) { w->cmd = 0; return 1; }
        retry();
        if (!wait) return -1;
    }
}
