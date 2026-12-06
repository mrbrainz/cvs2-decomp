/* P15: EE single-precision rounding on the Allegrex FPU (o32).
 *
 * The Allegrex FPU gives the EE's single-precision rounding directly when
 * FCSR RM = 1 (toward zero) and FS = 1 (flush denormals to zero), with all
 * trap enables and cause bits cleared (PSP threads start with 0x0e00
 * invalid/div0/overflow traps enabled; EE never traps).
 *
 * psp_fpu_init() sets that on the calling thread (FCSR is per-thread).
 * CVS2_PS2FP_OFF=1 (or MVC2_PS2FP_OFF=1) keeps RM=0 (round to nearest)
 * for A/B checks.
 *
 * Doubles use libgcc soft-float, whose __truncdfsf2 always rounds to nearest.
 * Link with -Wl,--wrap=__truncdfsf2 so double -> float follows FCSR RM=1
 * (toward zero, denormal results to signed zero, finite overflow to
 * +-FLT_MAX, inf/NaN via __real___truncdfsf2). */
#include <stdlib.h>
#include "psp_fpu.h"

static int nearest;

static void fcsr_apply(void)
{
    unsigned fcsr;
    __asm__ volatile("cfc1 %0, $31" : "=r"(fcsr));
    /* RM = 1 (or 0 if nearest), FS = 1 (bit 24); clear enables (7..11) and causes (12..17) */
    fcsr = (fcsr & ~(3u | 0x1F80u | 0x3F000u)) | (nearest ? 0u : 1u) | (1u << 24);
    __asm__ volatile("ctc1 %0, $31" : : "r"(fcsr));
}

unsigned psp_fpu_init(void)
{
    const char *e = getenv("CVS2_PS2FP_OFF");
    unsigned fcsr;
    if (!e || !*e)
        e = getenv("MVC2_PS2FP_OFF");
    nearest = e && *e && *e != '0';
    fcsr_apply();
    __asm__ volatile("cfc1 %0, $31" : "=r"(fcsr));
    return fcsr;
}

int psp_fpu_nearest(void)
{
    return nearest;
}

float __real___truncdfsf2(double d);
float __wrap___truncdfsf2(double d)
{
    union { double d; unsigned long long u; } in = { d };
    union { unsigned u; float f; } out;
    unsigned fcsr, sign, e;
    __asm__ volatile("cfc1 %0, $31" : "=r"(fcsr));
    if ((fcsr & 3u) != 1u)
        return __real___truncdfsf2(d);
    sign = (unsigned)(in.u >> 32) & 0x80000000u;
    e = (unsigned)(in.u >> 52) & 0x7FFu;
    if (e == 0x7FFu)                    /* inf, NaN: as converted */
        return __real___truncdfsf2(d);
    if ((int)e - 1023 + 127 >= 255)     /* beyond the largest float */
        out.u = sign | 0x7F7FFFFFu;
    else if ((int)e - 1023 + 127 <= 0)  /* below the smallest normal: signed zero */
        out.u = sign;
    else
        out.u = sign | ((e - 1023 + 127) << 23) | ((unsigned)(in.u >> 29) & 0x7FFFFFu);
    return out.f;
}

int psp_fptosi(float x)
{
    union { float f; unsigned u; } v = { x };
    unsigned b = v.u;
    if ((b & 0x7FFFFFFFu) > 0x7F800000u)
        return 0;
    if ((b & 0x7F800000u) >= 0x4F000000u)
        return (b & 0x80000000u) ? (-0x7FFFFFFF - 1) : 0x7FFFFFFF;
    return (int)x;
}

unsigned psp_fptoui(float x)
{
    union { float f; unsigned u; } v = { x };
    unsigned b = v.u;
    if ((b & 0x7FFFFFFFu) > 0x7F800000u || (b & 0x80000000u))
        return 0u;
    if (b >= 0x4F800000u)
        return 0xFFFFFFFFu;
    return (unsigned)x;
}
