/* PSP boot-time memory profile (clang o32, P14; adapted from mvc2-psp).
 *
 * PSPSDK gives newlib's heap all user RAM minus 1 MB (PSP_HEAP_SIZE_KB(-1024)):
 * ~50 MB on PSP-2000+ (MEMSIZE=1), ~15.7 MB after PRX image on PSP-1000.
 * Probes largest contiguous malloc block at boot and configures flFMS and TmpBuff
 * budgets (overridable via PSP_FLFMS_KB / PSP_TMPBUFF_KB).
 */
#include <stdio.h>
#include <stdlib.h>
#include "psp_memprofile.h"

#define MB (1u << 20)
#define KB (1u << 10)
#define STEP (64u << 10)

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

    active_profile.name = boot_largest_kb < 32u * KB ? "psp1000-unsupported" : "psp2000+";
    active_profile.flfms_bytes = 12u * MB;
    active_profile.tmpbuff_bytes = 64u * KB;

    if ((e = getenv("PSP_FLFMS_KB")) != NULL && *e) {
        unsigned kb = (unsigned)strtoul(e, NULL, 10);
        if (kb >= 1024u) active_profile.flfms_bytes = kb * KB;
    }
    if ((e = getenv("PSP_TMPBUFF_KB")) != NULL && *e) {
        unsigned kb = (unsigned)strtoul(e, NULL, 10);
        if (kb >= 16u) active_profile.tmpbuff_bytes = kb * KB;
    }

    printf("[mem] profile %s: largest malloc block %u KB at boot; flFMS %u KB, TmpBuff 2x %u KB\n",
           active_profile.name, boot_largest_kb,
           active_profile.flfms_bytes >> 10, active_profile.tmpbuff_bytes >> 10);
    if (boot_largest_kb < 32u * KB) {
        printf("[mem] WARNING: PSP-1000 (<32 MB user heap) is unsupported by CvS2 live arena floor\n");
    }
    return &active_profile;
}
