/* PSP volatile memory (partition 5, 4 MB at 0x08400000; P233, PSP-1000 profile).
 *
 * sceKernelVolatileMemLock hands the partition to a user-mode program. Measured on a PSP-3000 (nakagawa-recomp
 * PR 1153): a second Lock blocks (no nesting), TryLock while held returns 0x802b0200, any thread's Unlock releases
 * it. So this file is its only owner. UNVERIFIED (PPSSPP PR 16052): sleep waits for it to be unlocked.
 *
 * VOL_PROBE=1 in env.txt: lock at boot, fill the 4 MB with a pattern and hold it; check the pattern every 300
 * frames and after a wake, and log what changed ("[vol]" lines). For the sleep and dialog questions on hardware.
 * VOL_PROBE=2: the same, but let it go when the power switch is flicked and around each savedata call, take it
 * back after (wake, sleep not coming within 5 s, dialog closed) and log how much the system changed meanwhile.
 * PSP-1000, VOL_PROBE=1 (2026-12-10): held, the power switch did not sleep and every savedata call failed.
 * PSP-1000, VOL_PROBE=2 with the unlock in the power callback: savedata worked (the utility wrote 39 of 64 blocks
 * loading, 8 saving), but sleep froze the game. So the unlock is made by the main thread at the frame end, after
 * audio and GE are quiet, and the game then asks for the sleep itself (psp_vol_sleep).
 *
 * Pool (switch VOL_TEX, psp1000 profile only): the texture caches (psp_tex_ge RAM copies, psp_gpu_bridge staging)
 * allocate here with psp_vol_alloc / psp_vol_free; full or not held, they fall back to the heap. Before a save or a
 * sleep the caches drop everything here (psp_vol_drop_caches) and rebuild on the next draw.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <pspsuspend.h>
#include <psppower.h>

#include "psp_vol.h"
#include "psp_pool.h"
#include "psp_platform.h"

static int psp_vol_suspended(void) { return psp_plat_suspended(); }

static uint32_t *vol;
static int vol_size, probe = -1;
static unsigned frames;
static int held, reload_due;
int psp_vol_pool_on;   /* switch VOL_TEX (psp_memprofile.c) */

static PspPool pool;
static uint32_t pool_fallbacks;

int psp_vol_owns(const void *p) { return psp_pool_owns(&pool, p); }

void *psp_vol_alloc(size_t n) {
    void *p = held && psp_vol_pool_on ? psp_pool_alloc(&pool, n) : NULL;
    if (p) return p;
    pool_fallbacks++;
    return memalign(16, n);
}

void psp_vol_free(void *p) {
    if (!p) return;
    if (!psp_vol_owns(p)) free(p);
    else if (held) psp_pool_free(&pool, p);   /* not held: given back, nothing of it is live */
}

void psp_vol_stats(unsigned *used_kb, unsigned *peak_kb, unsigned *fallbacks) {
    *used_kb = pool.used >> 10; *peak_kb = pool.peak >> 10; *fallbacks = pool_fallbacks;
}
static unsigned released_at;
static const char *released_for;

static uint32_t pat(unsigned i) { return (i * 2654435761u) ^ 0xC5D2A11Bu; }
static void fill(void) {
    unsigned i, n = (unsigned)vol_size / 4u;
    for (i = 0; i < n; i++) vol[i] = pat(i);
}

/* Boot, after psp_mem_profile set the switches. */
void psp_vol_probe_start(void) {
    const char *e = getenv("VOL_PROBE");
    void *p = NULL;
    int sz = 0, rc;
    probe = e && *e ? atoi(e) : 0;
    if (psp_vol_pool_on) probe = 0;   /* the pool owns the memory; the probe fills it with a pattern */
    if (!probe && !psp_vol_pool_on) return;
    rc = sceKernelVolatileMemTryLock(0, &p, &sz);
    printf("[vol] %s: TryLock rc %08x ptr %08x size %d\n", probe ? "probe" : "pool", (unsigned)rc,
           (unsigned)(uintptr_t)p, sz);
    if (rc != 0 || !p || sz <= 0) { probe = 0; psp_vol_pool_on = 0; return; }
    vol = (uint32_t *)p;
    vol_size = sz;
    held = 1;
    if (probe) { fill(); printf("[vol] probe: %d KB filled, held\n", sz >> 10); return; }
    pool.base = (uint8_t *)p;
    pool.size = (uint32_t)sz;
    psp_pool_reset(&pool);
}

void psp_vol_probe_check(const char *when) {
    unsigned i, n, bad = 0, first = 0, blocks = 0, last_block = ~0u;
    if (probe <= 0 || !vol) return;
    n = (unsigned)vol_size / 4u;
    for (i = 0; i < n; i++)
        if (vol[i] != pat(i)) {
            if (!bad) first = i * 4u;
            bad++;
            if ((i >> 14) != last_block) { blocks++; last_block = i >> 14; }   /* 64 KB blocks */
        }
    if (bad || when[0] != 'f')
        printf("[vol] probe %s: %u words changed (first at +%u KB, %u of %d 64 KB blocks)\n", when, bad,
               first >> 10, blocks, vol_size >> 16);
    if (bad) fill();   /* so the next check shows only new changes */
}

static int managed(void) { return probe == 2 || psp_vol_pool_on; }

/* Before the memory goes: the caches forget what they keep in it (GE idle first). */
static void give_back(const char *why) {
    int rc;
    if (psp_vol_pool_on) {
        psp_vol_drop_caches();
        psp_snd_drop_pool();
        printf("[vol] pool given back for %s: %u KB in use, peak %u KB, %u heap fallbacks\n", why,
               pool.used >> 10, pool.peak >> 10, pool_fallbacks);
    } else {
        psp_vol_probe_check(why[0] == 's' && why[1] == 'a' ? "before save" : "before sleep");
    }
    rc = sceKernelVolatileMemUnlock(0);
    held = 0;
    released_at = frames;
    released_for = why;
    if (rc) printf("[vol] unlock for %s: rc %08x\n", why, (unsigned)rc);
}

/* Main thread, from psp_power_tick once audio and GE are quiet: let the memory go, then ask for the sleep the
   kernel refused while it was held. 1 = sleep requested. */
int psp_vol_sleep(void) {
    int sr;
    if (!managed() || !held) return 0;
    give_back("sleep");
    sr = scePowerRequestSuspend();
    if (sr) printf("[vol] scePowerRequestSuspend %08x\n", (unsigned)sr);
    return 1;
}

void psp_vol_release(const char *why) {
    if (!managed() || !held) return;
    give_back(why);
}

void psp_vol_reacquire(const char *why) {
    void *p = NULL;
    int sz = 0, rc;
    if (!managed() || held) return;
    rc = sceKernelVolatileMemTryLock(0, &p, &sz);
    if (rc != 0 || p != (void *)vol) {
        printf("[vol] take back (%s) failed: rc %08x ptr %08x\n", why, (unsigned)rc, (unsigned)(uintptr_t)p);
        return;
    }
    held = 1;
    if (psp_vol_pool_on) { psp_pool_reset(&pool); reload_due = 1; return; }
    printf("[vol] taken back (%s, %u frames later)\n", why, frames - released_at);
    psp_vol_probe_check(why);   /* what the system wrote while it was free */
    fill();
}

void psp_vol_tick(int woke) {
    if (!managed() && probe <= 0) return;
    frames++;
    if (!held && released_for && released_for[0] == 's' && released_for[1] == 'l') {
        if (woke) psp_vol_reacquire("after wake");
        else if (frames - released_at > 300u && !psp_vol_suspended()) psp_vol_reacquire("sleep did not come");
    }
    if (reload_due && held) {   /* a frame after taking it back: sound packs from the disc */
        int n = psp_snd_reload_dropped();
        reload_due = 0;
        printf("[vol] %d sound packs loaded again after %s\n", n, released_for ? released_for : "?");
    }
    if (probe > 0 && held && (woke || frames % 300u == 0)) psp_vol_probe_check(woke ? "after wake" : "frame");
}
