/* port_hal_rtz.h (P104): the round-to-nearest emulation of round-toward-zero float steps, the algorithm the HAL
 * shaders repeat for STQ sprites, checked against the hardware FE_TOWARDZERO mode. Built with -frounding-math
 * -ffp-contract=off so the reference is the plain operation under the mode. */
#include "port_hal_rtz.h"

#include <fenv.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static uint64_t rng = 0x9E3779B97F4A7C15ull;
static uint32_t rnd(void) { rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return (uint32_t)(rng >> 16); }
static float frand(float lo, float hi) { return lo + (hi - lo) * (float)(rnd() & 0xFFFFFF) / 16777216.0f; }
static int same(float a, float b) { return !memcmp(&a, &b, 4) || (a == 0.0f && b == 0.0f); }

/* the CPU raster's steps (gs_raster.cpp drawSprite STQ path + sampleTexture), in hardware RTZ */
static float hw_coord(int i, float span, float c, float d, float size) {
    volatile float a = (float)i + 0.5f, sp = span, vc = c, vd = d, sz = size;
    volatile float tx = a / sp;
    volatile float u = fmaf(vd, tx, vc);
    volatile float s = u / sz;
    volatile float r = s * sz;
    return r;
}

static int fails;
static void check(const char *what, float got, float want, float a, float b, float c) {
    if (same(got, want)) return;
    if (fails++ < 10) printf("FAIL %s(%.9g, %.9g, %.9g): %.9g, want %.9g\n", what, a, b, c, got, want);
}

int main(void) {
    long n = 0;
    /* single steps over wide ranges and both signs */
    for (int k = 0; k < 2000000; k++, n++) {
        const float a = frand(-1024, 1024), b = frand(-1024, 1024), c = frand(-1024, 1024);
        fesetround(FE_TOWARDZERO);
        volatile float va = a, vb = b, vc = c;
        const float wm = va * vb, wd = va / vb, wf = fmaf(va, vb, vc), ws = va - vb;
        fesetround(FE_TONEAREST);
        check("mul", port_rtz_mul(a, b), wm, a, b, 0);
        if (b != 0.0f) check("div", port_rtz_div(a, b), wd, a, b, 0);
        check("fma", port_rtz_fma(a, b, c), wf, a, b, c);
        check("sub", port_rtz_sub(a, b), ws, a, b, 0);
        check("hw/", port_rtz_hw('/', a, b), wd, a, b, 0);   /* the guarded op, called under nearest */
        fesetround(FE_TOWARDZERO);
        const float hw_in_rtz = port_rtz_hw('-', a, b);
        fesetround(FE_TONEAREST);
        check("hw-", hw_in_rtz, ws, a, b, 0);
    }
    /* small products with tiny addends: fma near cancellation and exact zeros */
    for (int k = 0; k < 500000; k++, n++) {
        const float a = frand(-4, 4), b = frand(-4, 4);
        const float c = -(a * b) + frand(-1e-5f, 1e-5f);
        fesetround(FE_TOWARDZERO);
        volatile float va = a, vb = b, vc = c;
        const float wf = fmaf(va, vb, vc);
        fesetround(FE_TONEAREST);
        check("fma~0", port_rtz_fma(a, b, c), wf, a, b, c);
    }
    /* whole sprite chains: texture sizes 8..1024, spans 1..640, texel-exact and s/q-derived coordinates */
    long boundary = 0, below = 0;
    for (int k = 0; k < 40000; k++) {
        const float size = (float)(8 << (rnd() % 8));
        const int span = 1 + (int)(rnd() % 640);
        float c, d;
        const int kind = rnd() % 3;
        fesetround(FE_TOWARDZERO);
        if (kind == 0) {          /* s = texel / size, q = 1: exact texel origins, 2:1 / 1:1 / 1:2 scales */
            const int t0 = (int)(rnd() % (unsigned)size), scl = (int)(rnd() % 3);
            const int t1 = t0 + (scl == 0 ? 2 * span : scl == 1 ? span : span / 2 + 1);
            volatile float s0 = (float)t0 / size, s1 = (float)t1 / size, q = 1.0f, sz = size;
            c = (s0 / q) * sz; volatile float u1 = (s1 / q) * sz; d = u1 - c;
        } else {                  /* arbitrary s/q */
            volatile float q0 = frand(0.25f, 4), q1 = frand(0.25f, 4), s0 = frand(0, 1) * q0, s1 = frand(0, 1.5f) * q1, sz = size;
            c = (s0 / q0) * sz; volatile float u1 = (s1 / q1) * sz; d = u1 - c;
        }
        fesetround(FE_TONEAREST);
        for (int i = 0; i < span; i++, n++) {
            fesetround(FE_TOWARDZERO);
            const float want = hw_coord(i, (float)span, c, d, size);
            fesetround(FE_TONEAREST);
            const float got = port_rtz_sprite_coord(i, (float)span, c, d, size);
            check("sprite", got, want, (float)i, (float)span, c);
            const double exact = (double)c + (double)d * (((double)i + 0.5) / span);
            if (exact == (double)(long)exact) { boundary++; if (want < (float)exact) below++; }
        }
    }
    printf("test_hal_rtz: %ld cases, %ld sprite texels on an exact boundary (%ld land below it on the CPU), %d failures\n",
           n, boundary, below, fails);
    return fails ? 1 : 0;
}
