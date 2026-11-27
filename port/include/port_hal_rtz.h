/* Round-toward-zero float steps independent of the current rounding mode (P104).
 *
 * The recomp GS raster draws under the guest's FE_TOWARDZERO. Its STQ sprite texel is a chain of float steps
 * (gs_raster.cpp drawSprite + sampleTexture, arm64 -O2: fdiv, fmadd, fdiv, fmul, fcvtzs), so where the exact value is a
 * whole texel the result lands at k or just below it. These helpers give the round-toward-zero result of each step from
 * round-to-nearest arithmetic and fma error terms; port_hal_shaders.h repeats them in MSL and GLSL. They are exact for
 * finite normal values without overflow (the sprite coordinates here); the C copy is tested against the hardware mode
 * in port/tests/test_hal_rtz.c.
 *
 * The algorithm helpers below assume round-to-nearest (TwoSum); host code that needs a result in any mode uses
 * port_rtz_hw, which runs the operation under FE_TOWARDZERO itself.
 *
 * `L` launders a value through a bit XOR with zero: the shaders use a uniform zero there so that fast-math compilers
 * cannot fold fma(a, b, -(a * b)) or TwoSum into zero. In C it is the identity. */
#ifndef PORT_HAL_RTZ_H
#define PORT_HAL_RTZ_H

#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

static inline float port_rtz_bits(float x, int32_t d) { uint32_t u; memcpy(&u, &x, 4); u = (uint32_t)((int32_t)u + d); memcpy(&x, &u, 4); return x; }
static inline float port_rtz_L(float x) { volatile float v = x; return v; }
/* one ulp toward zero (x != 0) */
static inline float port_rtz_down(float x) { return port_rtz_bits(x, -1); }

/* RTZ(a * b) */
static inline float port_rtz_mul(float a, float b) {
    float p = port_rtz_L(a * b);
    if (p == 0.0f) return p;
    float e = fmaf(a, b, -p);
    return (e != 0.0f && (e < 0.0f) != (p < 0.0f)) ? port_rtz_down(p) : p;
}

/* RTZ(a / b), b != 0 */
static inline float port_rtz_div(float a, float b) {
    if (a == 0.0f) return 0.0f * b;
    const float A = fabsf(a), B = fabsf(b);
    float q = port_rtz_L(A / B);
    for (int i = 0; i < 4 && q > 0.0f && fmaf(-q, B, A) < 0.0f; i++) q = port_rtz_down(q);
    for (int i = 0; i < 4; i++) {
        const float n = port_rtz_bits(q, 1);
        if (fmaf(-n, B, A) < 0.0f) break;
        q = n;
    }
    return ((a < 0.0f) != (b < 0.0f)) ? -q : q;
}

/* exact a + b = s + e */
static inline float port_rtz_two_sum(float a, float b, float *e) {
    const float s = port_rtz_L(a + b);
    const float bb = port_rtz_L(s - a);
    const float ab = port_rtz_L(s - bb);
    *e = port_rtz_L(a - ab) + port_rtz_L(b - bb);
    return s;
}

/* RTZ(d * t + c) with one rounding (fmadd under FE_TOWARDZERO) */
static inline float port_rtz_fma(float d, float t, float c) {
    const float p = port_rtz_L(d * t);
    const float ep = fmaf(d, t, -p);                     /* d * t = p + ep exactly */
    float es, et, e2;
    const float s = port_rtz_two_sum(p, c, &es);         /* p + c = s + es */
    const float t2 = port_rtz_two_sum(es, ep, &et);      /* es + ep = t2 + et */
    const float s2 = port_rtz_two_sum(s, t2, &e2);       /* X = s2 + e2 + et, |et| < the grid of e2 */
    if (s2 == 0.0f) return 0.0f;
    const float r = e2 != 0.0f ? e2 : et;                /* sign of X - s2 */
    return (r != 0.0f && (r < 0.0f) != (s2 < 0.0f)) ? port_rtz_down(s2) : s2;
}

/* RTZ(a - b) */
static inline float port_rtz_sub(float a, float b) {
    float e;
    const float s = port_rtz_two_sum(a, -b, &e);
    if (s == 0.0f) return 0.0f;
    return (e != 0.0f && (e < 0.0f) != (s < 0.0f)) ? port_rtz_down(s) : s;
}

/* a op b under FE_TOWARDZERO whatever the caller's mode ('/' '*' '-'), volatile so the operation stays between the
 * mode switches */
static inline float port_rtz_hw(char op, float a, float b) {
    const int mode = fegetround();
    fesetround(FE_TOWARDZERO);
    volatile float va = a, vb = b, r;
    r = op == '/' ? va / vb : op == '*' ? va * vb : va - vb;
    fesetround(mode);
    return r;
}

/* fma(a, b, c) with one rounding under FE_TOWARDZERO whatever the caller's mode */
static inline float port_rtz_hw_fma(float a, float b, float c) {
    const int mode = fegetround();
    fesetround(FE_TOWARDZERO);
    volatile float va = a, vb = b, vc = c, r;
    r = fmaf(va, vb, vc);
    fesetround(mode);
    return r;
}

/* The CPU raster's triangle setup (gs_raster.cpp drawTriangle, arm64 -O2): with fx/fy the vertex positions minus
 * XYOFFSET, t[0..3] = fx2, fy2, A0 = fy1 - fy2, B0 = fx2 - fx1 and t[4..7] = A1 = fy2 - fy0, B1 = fx0 - fx2, winding,
 * 1 / |denom|, denom = fma(A0, B1, B0 * (fy0 - fy2)); every step rounded toward zero. Returns 0 for a triangle the
 * raster skips (|denom| < 0.001). */
static inline int port_rtz_tri_setup(const float fx[3], const float fy[3], float t[8]) {
    t[0] = fx[2]; t[1] = fy[2];
    t[2] = port_rtz_hw('-', fy[1], fy[2]); t[3] = port_rtz_hw('-', fx[2], fx[1]);
    t[4] = port_rtz_hw('-', fy[2], fy[0]); t[5] = port_rtz_hw('-', fx[0], fx[2]);
    const float denom = port_rtz_hw_fma(t[2], t[5], port_rtz_hw('*', t[3], port_rtz_hw('-', fy[0], fy[2])));
    if (fabsf(denom) < 0.001f) return 0;
    t[6] = denom < 0.0f ? -1.0f : 1.0f;
    t[7] = port_rtz_hw('/', 1.0f, fabsf(denom));
    return 1;
}

/* Per pixel (centre px, py = pixel + 0.5), round-to-nearest emulation as in the shaders:
 * w0 = iad * (wind * fma(A0, px - fx2, B0 * (py - fy2))), w1 likewise with A1/B1, w2 = (1 - w0) - w1. */
static inline void port_rtz_tri_weights(const float t[8], float px, float py, float w[3]) {
    const float dx = port_rtz_sub(px, t[0]), dy = port_rtz_sub(py, t[1]);
    w[0] = port_rtz_mul(t[7], port_rtz_mul(t[6], port_rtz_fma(t[2], dx, port_rtz_mul(t[3], dy))));
    w[1] = port_rtz_mul(t[7], port_rtz_mul(t[6], port_rtz_fma(t[4], dx, port_rtz_mul(t[5], dy))));
    w[2] = port_rtz_sub(port_rtz_sub(1.0f, w[0]), w[1]);
}

/* attribute a0..a2 at weights w: fma(a2, w2, fma(a0, w0, a1 * w1)) (s, t, q and FST u, v) */
static inline float port_rtz_tri_lerp(float a0, float a1, float a2, const float w[3]) {
    return port_rtz_fma(a2, w[2], port_rtz_fma(a0, w[0], port_rtz_mul(a1, w[1])));
}

/* The raster's triangle Z: (uint32)(z0 w0 + z1 w1 + z2 w2 + 0.5) in double; here floor of the exact sum + 0.5 from float
 * products with fma error terms and TwoSum (the shaders' tzint), exact while vertex Z < 2^24. */
static inline float port_rtz_tri_zint(const float zz[3], const float w[3]) {
    const float p0 = port_rtz_L(zz[0] * w[0]), p1 = port_rtz_L(zz[1] * w[1]), p2 = port_rtz_L(zz[2] * w[2]);
    float lo = fmaf(zz[0], w[0], -p0) + fmaf(zz[1], w[1], -p1) + fmaf(zz[2], w[2], -p2), e1, e2;
    const float s = port_rtz_two_sum(port_rtz_two_sum(p1, p0, &e1), p2, &e2);
    lo += e1 + e2;
    const float n = floorf(s);                            /* s - n is exact */
    const float k = floorf(port_rtz_L(port_rtz_L(s - n) - 0.5f) + lo) + 1.0f;
    return n + k < 0.0f ? 0.0f : n + k;
}

/* The CPU raster's STQ sprite texel coordinate (before truncation) for pixel offset i = x - unclipped x0 (or y):
 * RTZ(RTZ(RTZ(fma(d, RTZ((i + 0.5) / span), c)) / size) * size), with c = u0f, d = u1f - u0f (both RTZ). */
static inline float port_rtz_sprite_coord(int i, float span, float c, float d, float size) {
    const float tx = port_rtz_div((float)i + 0.5f, span);
    const float u = port_rtz_fma(d, tx, c);
    return port_rtz_mul(port_rtz_div(u, size), size);
}

#endif
