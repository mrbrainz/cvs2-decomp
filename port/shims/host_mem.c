/* flib Memory group (FLIB.md step 2), from the asm in set_136DB0 (fms*), flps2dmasend and flmatmul33.
 *
 * Frame heap (flFMS): one block, bottom pointer grows up (flAllocMemory), top pointer grows down
 * (flAllocMemoryS); sizes round up to the heap alignment (0x40, as flInitialize passes). No room ->
 * NULL. flGetFrame saves the bottom pointer, flReleaseFrame restores it (fmsGetFrame/fmsReleaseFrame
 * with index 0; flReleaseFrame restores the top pointer for an index-1 frame, but flGetFrame
 * only makes index-0 frames, so top allocations are never released by one).
 *
 * System memory handles: shimmed at the fl* level, not plmem*: mfl* (src/mflinit.c) only forwards to
 * plmem*(sysmemmgr), whose compaction moves blocks on the PS2. On the host each handle is its own
 * malloc block, so addresses never move and flCompact has nothing to do.
 *
 * TmpBuff: two 512 KB handle-backed buffers; Flush rewinds the one at index (flPs2State+0x3D8, flipped
 * by flFlip on the PS2; here port_tmpbuff_select). Overflow on the PS2 spins forever on
 * flPS2DmaWait + flFlip(0); on the host it is a fatal error (abort with a message). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_host.h"

typedef struct { uintptr_t mem, bottom0, top0, bottom, top, align; } FMS;
typedef struct { uintptr_t ptr; int index; } FMSFrame;

static FMS flFMS;
static void *fms_block;

#define FMS_ALIGN_UP(x, a) (((x) + (a) - 1) & ~((uintptr_t)(a) - 1))

void port_mem_init(unsigned size) {
    free(fms_block);
    fms_block = malloc(size + 0x40);
    if (!fms_block) { fprintf(stderr, "port_mem_init: cannot allocate %u bytes\n", size + 0x40); abort(); }
    flFMS.mem = (uintptr_t)fms_block; flFMS.align = 0x40;
    flFMS.bottom0 = flFMS.bottom = FMS_ALIGN_UP(flFMS.mem, 0x40);
    flFMS.top0 = flFMS.top = (flFMS.bottom + size) & ~(uintptr_t)0x3F;
}
static void fms_check(void) { if (!fms_block) port_mem_init(0x1700000); }

static void *fms_alloc(int size, int from_top) {
    uintptr_t n;
    fms_check();
    if (size < 0) return 0;  /* (uintptr_t)-1 would wrap the bounds check */
    n = FMS_ALIGN_UP((uintptr_t)size, flFMS.align);
    if (flFMS.bottom + n > flFMS.top) return 0;
    if (from_top) return (void *)(flFMS.top -= n);
    flFMS.bottom += n;
    return (void *)(flFMS.bottom - n);
}
/* P176: the PS2 address a frame-heap pointer stands for. The PS2 heap is the same 0x1700000-byte bump allocator
   from 0x800000 (flFMS 0x45F1F0 in a recomp dump: mem 0x800000, top 0x1F00000), so the same allocations sit at the
   same offsets; 0 when the address is not in the heap. Parity hashes and dumps use it (boot_slice.c guest_fnv). */
uintptr_t port_mem_guest_addr(uintptr_t p) {
    if (!fms_block || p < flFMS.bottom0 || p >= flFMS.top0) return 0;
    return 0x800000u + (p - flFMS.bottom0);
}
void *flAllocMemory(int size) { return fms_alloc(size, 0); }
void *flAllocMemoryS(int size) { return fms_alloc(size, 1); }
int flGetFrame(FMSFrame *f) { fms_check(); f->ptr = flFMS.bottom; f->index = 0; return 1; }
void flReleaseFrame(FMSFrame *f) { if (f->index == 0) flFMS.bottom = f->ptr; else flFMS.top = f->ptr; }

/* system memory handles (mflRegister/Retrieve/Release). mflInit gives plmemInit 0x3000 handles
   (src/mflinit.c); the fight holds more than 512 at once. */
#define MAX_HANDLES 0x3000
static void *handles[MAX_HANDLES];
static int handles_live, handles_peak;
int port_mem_handles_peak(void) { return handles_peak; }

int flPS2GetSystemMemoryHandle(int size, int type) {
    int i;
    (void)type;
    for (i = 1; i < MAX_HANDLES; i++)
        if (!handles[i]) {
            if (!(handles[i] = calloc(1, size > 0 ? (size_t)size : 1))) break;
            if (++handles_live > handles_peak) handles_peak = handles_live;
            return i;
        }
    fprintf(stderr, "flPS2GetSystemMemoryHandle: out of handles/memory (size %d)\n", size);
    abort();
}
void *flPS2GetSystemBuffAdrs(int h) { return (h > 0 && h < MAX_HANDLES) ? handles[h] : 0; }
int flPS2ReleaseSystemMemory(int h) {
    if (h <= 0 || h >= MAX_HANDLES || !handles[h]) return 0;
    free(handles[h]); handles[h] = 0; handles_live--;
    return 1;
}
void flCompact(void) {}

/* TmpBuff (flPs2State+0x3D8..0x3E8) */
#define TMPBUFF_SIZE 0x80000
static struct { int index; uintptr_t cur, end, ptr; int handle[2]; } tmp;

void flPS2SystemTmpBuffFlush(void) {
    tmp.cur = tmp.ptr = (uintptr_t)flPS2GetSystemBuffAdrs(tmp.handle[tmp.index]);
    tmp.end = tmp.cur + TMPBUFF_SIZE;
}
void flPS2SystemTmpBuffInit(void) {
    int i;
    for (i = 0; i < 2; i++) tmp.handle[i] = flPS2GetSystemMemoryHandle(TMPBUFF_SIZE, 1);
    flPS2SystemTmpBuffFlush();
}
void *flPS2GetSystemTmpBuff(int size, int align) {
    uintptr_t p = FMS_ALIGN_UP(tmp.ptr, (uintptr_t)(align > 0 ? align : 1));  /* 0: no alignment */
    if (size < 0 || p + (uintptr_t)size > tmp.end) {
        fprintf(stderr, "flPS2GetSystemTmpBuff: buffer %d overflow (%d bytes, %lu used)\n",
                tmp.index, size, (unsigned long)(tmp.ptr - tmp.cur));
        abort();
    }
    tmp.ptr = p + (uintptr_t)size;
    return (void *)p;
}
void port_tmpbuff_select(int index) { tmp.index = index & 1; }
