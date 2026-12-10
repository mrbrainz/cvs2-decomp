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
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <pspsuspend.h>
#include <psppower.h>

#include "psp_vol.h"
#include "psp_platform.h"

static int psp_vol_suspended(void) { return psp_plat_suspended(); }

static uint32_t *vol;
static int vol_size, probe = -1;
static unsigned frames;
static int held;
static unsigned released_at;
static const char *released_for;

static uint32_t pat(unsigned i) { return (i * 2654435761u) ^ 0xC5D2A11Bu; }

void psp_vol_probe_start(void) {
    const char *e = getenv("VOL_PROBE");
    void *p = NULL;
    int sz = 0, rc;
    unsigned i, n;
    probe = e && *e ? atoi(e) : 0;
    if (!probe) return;
    rc = sceKernelVolatileMemTryLock(0, &p, &sz);
    printf("[vol] probe: TryLock rc %08x ptr %08x size %d\n", (unsigned)rc, (unsigned)(uintptr_t)p, sz);
    if (rc != 0 || !p || sz <= 0) { probe = 0; return; }
    vol = (uint32_t *)p;
    vol_size = sz;
    held = 1;
    n = (unsigned)sz / 4u;
    for (i = 0; i < n; i++) vol[i] = pat(i);
    printf("[vol] probe: %d KB filled, held\n", sz >> 10);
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
    if (bad) {   /* fill again, so the next check shows only new changes */
        for (i = 0; i < n; i++) vol[i] = pat(i);
    }
}

static void fill(void) {
    unsigned i, n = (unsigned)vol_size / 4u;
    for (i = 0; i < n; i++) vol[i] = pat(i);
}

/* Main thread, from psp_power_tick once audio and GE are quiet: let the memory go, then ask for the sleep the
   kernel refused while it was held. 1 = sleep requested. */
int psp_vol_sleep(void) {
    int rc, sr;
    if (probe != 2 || !held) return 0;
    psp_vol_probe_check("before sleep");
    rc = sceKernelVolatileMemUnlock(0);
    held = 0;
    released_at = frames;
    released_for = "sleep";
    sr = scePowerRequestSuspend();
    printf("[vol] released for sleep: rc %08x, scePowerRequestSuspend %08x\n", (unsigned)rc, (unsigned)sr);
    return 1;
}

void psp_vol_release(const char *why) {
    int rc;
    if (probe != 2 || !held) return;
    psp_vol_probe_check(why[0] == 's' ? "before save" : "before release");
    rc = sceKernelVolatileMemUnlock(0);
    held = 0;
    released_at = frames;
    released_for = why;
    printf("[vol] released for %s: rc %08x\n", why, (unsigned)rc);
}

void psp_vol_reacquire(const char *why) {
    void *p = NULL;
    int sz = 0, rc;
    if (probe != 2 || held) return;
    rc = sceKernelVolatileMemTryLock(0, &p, &sz);
    printf("[vol] taken back (%s, %u frames later): rc %08x ptr %08x size %d\n", why, frames - released_at,
           (unsigned)rc, (unsigned)(uintptr_t)p, sz);
    if (rc != 0 || p != (void *)vol) return;
    held = 1;
    psp_vol_probe_check(why);   /* what the system wrote while it was free */
    fill();
}

void psp_vol_tick(int woke) {
    if (probe <= 0) return;
    frames++;
    if (!held && released_for && released_for[0] == 's' && released_for[1] == 'l') {
        if (woke) psp_vol_reacquire("after wake");
        else if (frames - released_at > 300u && !psp_vol_suspended()) psp_vol_reacquire("sleep did not come");
    }
    if (woke && held) psp_vol_probe_check("after wake");
    if (held && frames % 300u == 0) psp_vol_probe_check("frame");
}
