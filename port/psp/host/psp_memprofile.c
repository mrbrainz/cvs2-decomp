/* PSP boot-time memory profile (clang o32, P14; adapted from mvc2-psp).
 *
 * PSPSDK gives newlib's heap all user RAM minus 1 MB (PSP_HEAP_SIZE_KB(-1024)):
 * ~50 MB on PSP-2000+ (MEMSIZE=1), ~15.7 MB after PRX image on PSP-1000.
 * Probes largest contiguous malloc block at boot and configures flFMS and TmpBuff
 * budgets (overridable via PSP_FLFMS_KB / PSP_TMPBUFF_KB).
 *
 * P234 (user, 2026-12-10): the PSP-2000+ path stays as it is; PSP-1000 support is a set of alternatives, one switch
 * each (switches[] below), on by default only in the psp1000 profile. One becomes the 2000+ default only if an A/B
 * on the PSP-2003 shows no degradation (port/psp/README.md "PSP-1000"). env.txt:
 *   PSP_PROFILE=1000|2000     force a profile (default: psp1000 when the boot heap is under 32 MB)
 *   PSP_HEAP_CAP_KB=<KB>      hold the heap down to <KB> (a 2000+ playing a PSP-1000's heap)
 *   PSP_SW_<NAME>=0|1         force one switch
 */
#include <stdio.h>
#include <stdlib.h>
#include "psp_memprofile.h"
#include "psp_pool.h"
#include "psp_pad.h"

#define MB (1u << 20)
#define KB (1u << 10)
#define STEP (64u << 10)

extern int port_cpu_fb_lazy;   /* host_render.c */
extern int psp_vol_pool_on;    /* psp_vol.c */

/* One PSP-1000 alternative: env name (PSP_SW_<name>), default per profile, the variable it sets. */
int psp_ss_share;
static const struct { const char *name; int on_2000, on_1000; int *var; } switches[] = {
    {"LAZY_FB", 0, 1, &port_cpu_fb_lazy},   /* CPU frame and Z buffers made on first use (2x 1,120 KB) */
    {"VOL_TEX", 0, 1, &psp_vol_pool_on},    /* texture caches in the 4 MB volatile memory (P233); 1000 only (user) */
    {"SPARE_RAM", 0, 1, &psp_spare_on},     /* system memory handles in unused user RAM (P233, psp_spare.c) */
    {"SS_SHARE", 0, 1, &psp_ss_share},      /* sprite sets drawn from the loaded file, not a copy (P233, host_ss.c) */
    {"NUB", 0, 1, &psp_pad_nub_auto},      /* the nub moves the fighter too: its d-pad misses diagonals (UNVERIFIED) */
};
static void *ballast;   /* PSP_HEAP_CAP_KB: held for the whole run */

static PspMemProfile active_profile;
static int probed;
static unsigned boot_largest_kb;

unsigned psp_largest_malloc_kb(void) {
    unsigned lo = 0, hi = (64u * MB) / STEP;
    while (hi - lo > 1u) {
        unsigned mid = (lo + hi) / 2u;
        /* volatile: prevent clang from eliding an unused malloc/free pair. */
        void *volatile p = malloc((size_t)mid * STEP);
        if (p) {
            free(p);
            lo = mid;
        } else {
            hi = mid;
        }
    }
    return lo * (STEP >> 10);
}

unsigned psp_boot_largest_kb(void) {
    if (!probed) psp_mem_profile();
    return boot_largest_kb;
}

const PspMemProfile *psp_mem_profile(void) {
    const char *e;
    if (probed) return &active_profile;
    probed = 1;
    boot_largest_kb = psp_largest_malloc_kb();

    if ((e = getenv("PSP_HEAP_CAP_KB")) != NULL && *e) {
        unsigned cap = (unsigned)strtoul(e, NULL, 10);
        if (cap >= 1024u && cap < boot_largest_kb && (ballast = malloc((size_t)(boot_largest_kb - cap) * KB))) {
            active_profile.cap_kb = cap;
            boot_largest_kb = psp_largest_malloc_kb();
        }
    }
    active_profile.psp1000 = boot_largest_kb < 32u * KB;
    if ((e = getenv("PSP_PROFILE")) != NULL && *e)
        active_profile.psp1000 = strtoul(e, NULL, 10) == 1000u;
    active_profile.name = active_profile.psp1000 ? "psp1000" : "psp2000+";
    /* psp1000: flFMS from the 9,813 KB peak (README RAM table) + 427 KB; UNVERIFIED on the PSP-1000 itself. */
    active_profile.flfms_bytes = active_profile.psp1000 ? 10240u * KB : 12u * MB;
    active_profile.tmpbuff_bytes = 64u * KB;
    {
        unsigned i;
        char env[32];
        for (i = 0; i < sizeof switches / sizeof switches[0]; i++) {
            *switches[i].var = active_profile.psp1000 ? switches[i].on_1000 : switches[i].on_2000;
            snprintf(env, sizeof env, "PSP_SW_%s", switches[i].name);
            if ((e = getenv(env)) != NULL && *e) *switches[i].var = *e != '0';
            printf("[mem] switch %s=%d\n", switches[i].name, *switches[i].var);
        }
    }

    if ((e = getenv("PSP_FLFMS_KB")) != NULL && *e) {
        unsigned kb = (unsigned)strtoul(e, NULL, 10);
        if (kb >= 1024u) active_profile.flfms_bytes = kb * KB;
    }
    if ((e = getenv("PSP_TMPBUFF_KB")) != NULL && *e) {
        unsigned kb = (unsigned)strtoul(e, NULL, 10);
        if (kb >= 16u) active_profile.tmpbuff_bytes = kb * KB;
    }

    printf("[mem] profile %s: largest malloc block %u KB at boot%s; flFMS %u KB, TmpBuff 2x %u KB\n",
           active_profile.name, boot_largest_kb, active_profile.cap_kb ? " (capped)" : "",
           active_profile.flfms_bytes >> 10, active_profile.tmpbuff_bytes >> 10);
    return &active_profile;
}
