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
    /* triangles: the CPU raster's drawTriangle chain in hardware RTZ vs port_rtz_tri_* in nearest */
    long tri_px = 0;
    for (int k = 0; k < 20000; k++) {
        float fx[3], fy[3], t[8];
        const int grid = rnd() % 2;   /* half the triangles on a 1/16 grid with .5 edges, where centres hit edges */
        for (int i = 0; i < 3; i++) {
            fx[i] = grid ? (float)(int)(rnd() % 1024) / 16.0f + 100.0f : frand(-20, 660);
            fy[i] = grid ? (float)(int)(rnd() % 1024) / 16.0f + 100.0f : frand(-20, 240);
        }
        fesetround(FE_TONEAREST);
        if (!port_rtz_tri_setup(fx, fy, t)) continue;
        fesetround(FE_TOWARDZERO);
        volatile float A0 = fy[1] - fy[2], B0 = fx[2] - fx[1], A1 = fy[2] - fy[0], B1 = fx[0] - fx[2];
        volatile float dn = fmaf(A0, B1, B0 * (fy[0] - fy[2]));
        volatile float iad = 1.0f / fabsf(dn), wind = dn < 0.0f ? -1.0f : 1.0f;
        fesetround(FE_TONEAREST);
        check("tri setup", t[2], A0, fx[0], fy[0], 0); check("tri setup", t[3], B0, fx[1], fy[1], 0);
        check("tri setup", t[4], A1, fx[2], fy[2], 0); check("tri setup", t[5], B1, fx[0], fx[1], 0);
        check("tri setup", t[6], wind, dn, 0, 0); check("tri setup", t[7], iad, dn, 0, 0);
        const float s0 = frand(-2, 2), s1 = frand(-2, 2), s2 = frand(-2, 2);
        const int minx = (int)floorf(fminf(fx[0], fminf(fx[1], fx[2]))), miny = (int)floorf(fminf(fy[0], fminf(fy[1], fy[2])));
        for (int p = 0; p < 64; p++, n++, tri_px++) {
            const int x = minx + (int)(rnd() % 48), y = miny + (int)(rnd() % 48);
            fesetround(FE_TOWARDZERO);
            volatile float px = (float)x + 0.5f, py = (float)y + 0.5f;
            volatile float dy = py - fy[2], dx = px - fx[2];
            volatile float e0 = B0 * dy, e1 = B1 * dy;
            volatile float w0 = iad * (wind * fmaf(A0, dx, e0)), w1 = iad * (wind * fmaf(A1, dx, e1));
            volatile float w2 = (1.0f - w0) - w1;
            volatile float sv = fmaf(s2, w2, fmaf(s0, w0, s1 * w1));
            fesetround(FE_TONEAREST);
            float w[3];
            port_rtz_tri_weights(t, (float)x + 0.5f, (float)y + 0.5f, w);
            check("tri w0", w[0], w0, (float)x, (float)y, 0); check("tri w1", w[1], w1, (float)x, (float)y, 0);
            check("tri w2", w[2], w2, (float)x, (float)y, 0);
            check("tri lerp", port_rtz_tri_lerp(s0, s1, s2, w), sv, s0, s1, s2);
            {   /* integer Z: the raster's double chain under RTZ, + 0.5, truncate */
                const float zz[3] = { (float)(rnd() % 16777216u), (float)(rnd() % 16777216u), (float)(rnd() % 4096u) };
                if (p & 1) { const float zc = (float)(rnd() % 16777216u); float *zp = (float *)zz; zp[1] = zc; zp[2] = zc; }
                fesetround(FE_TOWARDZERO);
                volatile double d = fma((double)zz[2], (double)w2, fma((double)zz[0], (double)w0, (double)zz[1] * (double)w1));
                volatile double dz = d + 0.5;
                const float want = dz < 0 ? 0.0f : (float)(uint32_t)dz;
                fesetround(FE_TONEAREST);
                if (want < 16777216.0f) check("tri z", port_rtz_tri_zint(zz, w), want, zz[0], zz[1], zz[2]);   /* float Z range */
            }
        }
    }
    printf("test_hal_rtz: %ld triangle pixels\n", tri_px);
    printf("test_hal_rtz: %ld cases, %ld sprite texels on an exact boundary (%ld land below it on the CPU), %d failures\n",
           n, boundary, below, fails);
    return fails ? 1 : 0;
}
