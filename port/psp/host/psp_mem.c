/* PSP memory manager and HWM profiler (clang o32, P14).
 *
 * Replaces port/shims/host_mem.c on PSP:
 * - Sizes flFMS and TmpBuff from psp_mem_profile()
 * - Allocates flFMS zeroed (calloc) so 4 KB zero-page scanning measures true written footprint
 * - Tracks flFMS bottom/top/combined peaks, min gap, system-memory handle counts & byte peaks,
 *   TmpBuff peaks, flTexture/flPalette/FLClay live & peak counts, and min largest free block.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"
#include "port_host.h"
#include "psp_entry.h"
#include "psp_mem.h"
#include "psp_memprofile.h"
#include "psp_pool.h"
#include "psp_vol.h"

typedef struct { uintptr_t mem, bottom0, top0, bottom, top, align; } FMS;
typedef struct { uintptr_t ptr; int index; } FMSFrame;

static FMS flFMS;
static void *fms_block;
static unsigned fms_alloc_size;

static unsigned fms_bottom_peak, fms_top_peak, fms_combined_peak, fms_min_gap;
static unsigned fms_oom_count, fms_alloc_calls, fms_allocs_calls;

#define FMS_ALIGN_UP(x, a) (((x) + (a) - 1) & ~((uintptr_t)(a) - 1))
#define PG 4096u

void port_mem_init(unsigned size) {
    unsigned eff = psp_mem_profile()->flfms_bytes;
    (void)size;
    free(fms_block);
    fms_block = calloc(1, (size_t)eff + 0x40u);
    if (!fms_block) {
        printf("[mem] FATAL: port_mem_init cannot allocate %u KB\n", (eff + 0x40u) >> 10);
        abort();
    }
    fms_alloc_size = eff;
    flFMS.mem = (uintptr_t)fms_block;
    flFMS.align = 0x40;
    flFMS.bottom0 = flFMS.bottom = FMS_ALIGN_UP(flFMS.mem, 0x40);
    flFMS.top0 = flFMS.top = (flFMS.bottom + eff) & ~(uintptr_t)0x3F;
    fms_bottom_peak = fms_top_peak = fms_combined_peak = 0;
    fms_min_gap = (unsigned)(flFMS.top0 - flFMS.bottom0);
    fms_oom_count = fms_alloc_calls = fms_allocs_calls = 0;
}

static void fms_check(void) {
    if (!fms_block) port_mem_init(0x1700000);
}

static void *fms_alloc(int size, int from_top) {
    uintptr_t n;
    unsigned bot_used, top_used, comb, gap;
    fms_check();
    if (size < 0) return 0;
    n = FMS_ALIGN_UP((uintptr_t)size, flFMS.align);
    if (flFMS.bottom + n > flFMS.top) {
        fms_oom_count++;
        printf("[hwm] OOM flAllocMemory%s(%d): bottom %u KB + top %u KB > %u KB\n",
               from_top ? "S" : "", size,
               (unsigned)((flFMS.bottom - flFMS.bottom0) >> 10),
               (unsigned)((flFMS.top0 - flFMS.top) >> 10),
               (unsigned)((flFMS.top0 - flFMS.bottom0) >> 10));
        return 0;
    }
    if (from_top) {
        fms_allocs_calls++;
        flFMS.top -= n;
    } else {
        fms_alloc_calls++;
        flFMS.bottom += n;
    }
    bot_used = (unsigned)(flFMS.bottom - flFMS.bottom0);
    top_used = (unsigned)(flFMS.top0 - flFMS.top);
    comb = bot_used + top_used;
    gap = (unsigned)(flFMS.top - flFMS.bottom);
    if (bot_used > fms_bottom_peak) fms_bottom_peak = bot_used;
    if (top_used > fms_top_peak) fms_top_peak = top_used;
    if (comb > fms_combined_peak) fms_combined_peak = comb;
    if (gap < fms_min_gap) fms_min_gap = gap;
    return from_top ? (void *)flFMS.top : (void *)(flFMS.bottom - n);
}

uintptr_t port_mem_guest_addr(uintptr_t p) {
    if (!fms_block || p < flFMS.bottom0 || p >= flFMS.top0) return 0;
    return 0x800000u + (p - flFMS.bottom0);
}

/* P234: FMS_LOG=1 in env.txt logs each flFMS allocation of 32 KB or more with its caller (what fills the heap). */
static int fms_log = -1;
static struct { uintptr_t p; unsigned n; uintptr_t ra; } fms_big[8];   /* scanned by psp_mem_hwm_report */
static unsigned fms_nbig;
static void *fms_alloc_logged(int size, int from_top, void *ra) {
    void *p = fms_alloc(size, from_top);
    if (fms_log < 0) { const char *e = getenv("FMS_LOG"); fms_log = e && *e && *e != '0'; }
    if (fms_log && p && size >= (32 << 10) && fms_nbig < 8) {
        fms_big[fms_nbig].p = (uintptr_t)p; fms_big[fms_nbig].n = (unsigned)size; fms_big[fms_nbig++].ra = (uintptr_t)ra;
    }
    if (fms_log && size >= (32 << 10))
        printf("[fms] %s %d KB at +%u KB, caller %08x\n", from_top ? "top" : "bottom", size >> 10,
               p ? (unsigned)(((uintptr_t)p - flFMS.bottom0) >> 10) : 0u, (unsigned)(uintptr_t)ra);
    return p;
}
void *flAllocMemory(int size) { return fms_alloc_logged(size, 0, __builtin_return_address(0)); }
void *flAllocMemoryS(int size) { return fms_alloc_logged(size, 1, __builtin_return_address(0)); }
int flGetFrame(FMSFrame *f) { fms_check(); f->ptr = flFMS.bottom; f->index = 0; return 1; }
void flReleaseFrame(FMSFrame *f) { if (f->index == 0) flFMS.bottom = f->ptr; else flFMS.top = f->ptr; }

static void psp_mem_pools_report(const char *when) {
    extern unsigned psp_tex_ge_trimmed(void);
    unsigned u, pk, x;
    if (psp_vol_pool_on) {
        psp_vol_stats(&u, &pk, &x);
        printf("[vol] %s: pool %u KB in use, peak %u KB, %u heap fallbacks, %u texture copies trimmed\n", when,
               u, pk, x, psp_tex_ge_trimmed());
    }
    if (psp_spare_on) {
        psp_spare_stats(&u, &pk, &x);
        printf("[mem] %s: spare %u KB in use, peak %u KB of %u KB\n", when, u, pk, x);
    }
}

/* System memory handles */
/* P234: with FMS_LOG=1, live and highest live bytes per calling function (who holds the handles). */
static struct { uintptr_t ra; unsigned live, peak, n; } hcall[48];
static unsigned char *handle_who;   /* index into hcall + 1, per handle; FMS_LOG only */
static int hcall_log = -1;
static void hcall_add(int h, uintptr_t ra, int sz) {
    unsigned i;
    if (hcall_log < 0) { const char *e = getenv("FMS_LOG"); hcall_log = e && *e && *e != '0'; }
    if (!hcall_log) return;
    if (!handle_who && !(handle_who = calloc(0x3000, 1))) { hcall_log = 0; return; }
    if (sz < 0) {   /* release */
        if (!handle_who[h]) return;
        i = handle_who[h] - 1u; handle_who[h] = 0;
        hcall[i].live -= (unsigned)-sz;
        return;
    }
    for (i = 0; i < 48 && hcall[i].ra && hcall[i].ra != ra; i++) {}
    if (i == 48) return;
    hcall[i].ra = ra; hcall[i].live += (unsigned)sz; hcall[i].n++;
    if (hcall[i].live > hcall[i].peak) hcall[i].peak = hcall[i].live;
    handle_who[h] = (unsigned char)(i + 1u);
}
#define MAX_HANDLES 0x3000
static void *handles[MAX_HANDLES];
static uint32_t handle_sizes[MAX_HANDLES];
static int handles_live, handles_peak;
static uint64_t handle_bytes_live, handle_bytes_peak;
static unsigned handle_largest, handle_alloc_calls, handle_oom_count;

int port_mem_handles_peak(void) { return handles_peak; }

int flPS2GetSystemMemoryHandle(int size, int type) {
    int i;
    size_t sz = size > 0 ? (size_t)size : 1u;
    (void)type;
    for (i = 1; i < MAX_HANDLES; i++) {
        if (!handles[i]) {
            void *p = psp_spare_calloc(sz);   /* P233, PSP-1000 */
            if (!p) p = calloc(1, sz);
            if (!p) break;
            handles[i] = p;
            handle_sizes[i] = (uint32_t)sz;
            handle_alloc_calls++;
            if (++handles_live > handles_peak) handles_peak = handles_live;
            handle_bytes_live += sz;
            if (handle_bytes_live > handle_bytes_peak) handle_bytes_peak = handle_bytes_live;
            if ((unsigned)sz > handle_largest) handle_largest = (unsigned)sz;
            hcall_add(i, (uintptr_t)__builtin_return_address(0), (int)sz);
            return i;
        }
    }
    handle_oom_count++;
    psp_mem_pools_report("oom");
    printf("[hwm] OOM flPS2GetSystemMemoryHandle(size=%d, live=%d, bytes=%llu KB)\n",
           size, handles_live, (unsigned long long)(handle_bytes_live >> 10));
    abort();
}

/* A handle on memory that stays the caller's (size 0: released without a free). SS_SHARE: the fighters' sprite sets,
   which stay in the game's flFMS for as long as their handles are drawn (README "PSP-1000"). */
int psp_mem_borrow(const void *p) {
    int i;
    for (i = 1; i < MAX_HANDLES; i++)
        if (!handles[i]) {
            handles[i] = (void *)p;
            handle_sizes[i] = 0;
            if (++handles_live > handles_peak) handles_peak = handles_live;
            return i;
        }
    abort();
}

void *flPS2GetSystemBuffAdrs(int h) { return (h > 0 && h < MAX_HANDLES) ? handles[h] : 0; }

int flPS2ReleaseSystemMemory(int h) {
    if (h <= 0 || h >= MAX_HANDLES || !handles[h]) return 0;
    if (handle_sizes[h]) {   /* 0: borrowed */
        hcall_add(h, 0, -(int)handle_sizes[h]);
        if (!psp_spare_free(handles[h])) free(handles[h]);
    }
    handles[h] = 0;
    handle_bytes_live -= handle_sizes[h];
    handle_sizes[h] = 0;
    handles_live--;
    return 1;
}

void flCompact(void) {}

/* TmpBuff */
static struct { int index; uintptr_t cur, end, ptr; int handle[2]; unsigned size; } tmp;
static unsigned tmpbuff_peak[2], tmpbuff_calls, tmpbuff_oom_count;

void flPS2SystemTmpBuffFlush(void) {
    tmp.cur = tmp.ptr = (uintptr_t)flPS2GetSystemBuffAdrs(tmp.handle[tmp.index]);
    tmp.end = tmp.cur + tmp.size;
}

void flPS2SystemTmpBuffInit(void) {
    int i;
    tmp.size = psp_mem_profile()->tmpbuff_bytes;
    for (i = 0; i < 2; i++) tmp.handle[i] = flPS2GetSystemMemoryHandle((int)tmp.size, 1);
    flPS2SystemTmpBuffFlush();
}

void *flPS2GetSystemTmpBuff(int size, int align) {
    uintptr_t p = FMS_ALIGN_UP(tmp.ptr, (uintptr_t)(align > 0 ? align : 1));
    unsigned used;
    if (size < 0 || p + (uintptr_t)size > tmp.end) {
        tmpbuff_oom_count++;
        printf("[hwm] OOM flPS2GetSystemTmpBuff: buf %d (%d B, %u/%u B used)\n",
               tmp.index, size, (unsigned)(tmp.ptr - tmp.cur), tmp.size);
        abort();
    }
    tmp.ptr = p + (uintptr_t)size;
    tmpbuff_calls++;
    used = (unsigned)(tmp.ptr - tmp.cur);
    if (used > tmpbuff_peak[tmp.index]) tmpbuff_peak[tmp.index] = used;
    return (void *)p;
}

void port_tmpbuff_select(int index) { tmp.index = index & 1; }

/* Table & free-block tracking */
static int tex_peak, pal_peak;
static unsigned min_free_kb = 0xFFFFFFFFu;

void psp_mem_sample_free(void) {
    unsigned kb = psp_largest_malloc_kb();
    if (kb < min_free_kb) min_free_kb = kb;
}

unsigned psp_mem_min_free_kb(void) {
    if (min_free_kb == 0xFFFFFFFFu) psp_mem_sample_free();
    return min_free_kb;
}

unsigned psp_mem_oom_total(void) {
    return fms_oom_count + handle_oom_count + tmpbuff_oom_count;
}

static void scan_fms_pages(unsigned *written_kb, unsigned *hi_bot_kb, unsigned *lo_top_kb) {
    const uint8_t *base = (const uint8_t *)flFMS.bottom0;
    unsigned total = (unsigned)(flFMS.top0 - flFMS.bottom0);
    unsigned pages = 0, hi_bot = 0, lo_top = total;
    unsigned o;
    for (o = 0; o + PG <= total; o += PG) {
        const uint32_t *w = (const uint32_t *)(const void *)(base + o);
        unsigned k = 0;
        while (k < PG / 4u && !w[k]) k++;
        if (k < PG / 4u) {
            pages++;
            if (o + PG <= fms_bottom_peak + PG && o + PG > hi_bot) hi_bot = o + PG;
            if (fms_top_peak > 0 && o >= total - fms_top_peak - PG && o < lo_top) lo_top = o;
        }
    }
    *written_kb = (pages * PG) >> 10;
    *hi_bot_kb = hi_bot >> 10;
    *lo_top_kb = fms_top_peak ? ((total - lo_top) >> 10) : 0;
}

void psp_mem_hwm_report(const char *when, int scan_pages) {
    int i, tex_live = 0, pal_live = 0;
    int clay_live = 0, clay_peak = 0;
    unsigned clay_b_live = 0, clay_b_peak = 0;
    unsigned cur_free_kb = psp_largest_malloc_kb();
    unsigned floor_kb;
    extern void psp_clay_hwm(int *live, int *peak, unsigned *bytes_live, unsigned *bytes_peak);

    if (cur_free_kb < min_free_kb) min_free_kb = cur_free_kb;
    for (i = 0; i < FL_TEXTURE_MAX; i++) {
        if (flTexture[i].used) tex_live++;
        if (flPalette[i].used) pal_live++;
    }
    if (tex_live > tex_peak) tex_peak = tex_live;
    if (pal_live > pal_peak) pal_peak = pal_live;
    psp_clay_hwm(&clay_live, &clay_peak, &clay_b_live, &clay_b_peak);

    psp_mem_report(when);
    printf("[mem] %s: largest malloc block %u KB (min observed %u KB)\n",
           when, cur_free_kb, min_free_kb);
    printf("[hwm] %s: flFMS %u KB | bottom peak %u KB, top peak %u KB, combined peak %u KB, min gap %u KB, calls %u/%u, oom %u\n",
           when, fms_alloc_size >> 10, fms_bottom_peak >> 10, fms_top_peak >> 10,
           fms_combined_peak >> 10, fms_min_gap >> 10, fms_alloc_calls, fms_allocs_calls, fms_oom_count);
    if (scan_pages && fms_block) {
        unsigned w_kb = 0, hb_kb = 0, lt_kb = 0;
        scan_fms_pages(&w_kb, &hb_kb, &lt_kb);
        printf("[hwm] %s: flFMS 4KB pages written %u KB, highest bottom %u KB, lowest top %u KB\n",
               when, w_kb, hb_kb, lt_kb);
    }
    printf("[hwm] %s: handles live %d/peak %d (max %d), bytes live %u KB/peak %u KB (largest %u KB), calls %u, oom %u\n",
           when, handles_live, handles_peak, MAX_HANDLES,
           (unsigned)(handle_bytes_live >> 10), (unsigned)(handle_bytes_peak >> 10),
           handle_largest >> 10, handle_alloc_calls, handle_oom_count);
    printf("[hwm] %s: TmpBuff 2x %u KB | peak[0] %u B, peak[1] %u B, calls %u, oom %u\n",
           when, tmp.size >> 10, tmpbuff_peak[0], tmpbuff_peak[1], tmpbuff_calls, tmpbuff_oom_count);
    printf("[hwm] %s: tables clay live %d/peak %d (%u KB), tex live %d/peak %d/%d, pal live %d/peak %d/%d\n",
           when, clay_live, clay_peak, clay_b_peak >> 10,
           tex_live, tex_peak, FL_TEXTURE_MAX, pal_live, pal_peak, FL_TEXTURE_MAX);
    floor_kb = (fms_combined_peak >> 10) + (unsigned)(handle_bytes_peak >> 10) +
               (clay_b_peak >> 10);
    printf("[hwm] %s: live arena floor = %u KB (flFMS %u + handles_incl_tmp %u + clay %u; TmpBuff %u)\n",
           when, floor_kb, fms_combined_peak >> 10, (unsigned)(handle_bytes_peak >> 10),
           clay_b_peak >> 10, (2u * tmp.size) >> 10);
    if (scan_pages && fms_log > 0) {   /* P234: written part of each big flFMS block (heap starts zeroed) */
        unsigned b;
        for (b = 0; b < fms_nbig; b++) {
            unsigned o, w = 0, hi = 0;
            for (o = 0; o + PG <= fms_big[b].n; o += PG) {
                const uint32_t *q = (const uint32_t *)(const void *)(fms_big[b].p + o);
                unsigned k = 0;
                while (k < PG / 4u && !q[k]) k++;
                if (k < PG / 4u) { w += PG; hi = o + PG; }
            }
            printf("[fms] %s: block %u KB (caller %08x): written %u KB, highest %u KB\n", when, fms_big[b].n >> 10,
                   (unsigned)fms_big[b].ra, w >> 10, hi >> 10);
        }
    }
    psp_mem_pools_report(when);
    if (hcall_log > 0) {
        unsigned c;
        printf("[handles] %s: psp_mem_hwm_report at %08x\n", when, (unsigned)(uintptr_t)&psp_mem_hwm_report);
        for (c = 0; c < 48 && hcall[c].ra; c++)
            if (hcall[c].peak >= (64u << 10))
                printf("[handles] %s: caller %08x live %u KB, highest %u KB, %u allocs\n", when, (unsigned)hcall[c].ra,
                       hcall[c].live >> 10, hcall[c].peak >> 10, hcall[c].n);
    }
}
