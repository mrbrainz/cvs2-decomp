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

/* The CPU raster's STQ sprite texel coordinate (before truncation) for pixel offset i = x - unclipped x0 (or y):
 * RTZ(RTZ(RTZ(fma(d, RTZ((i + 0.5) / span), c)) / size) * size), with c = u0f, d = u1f - u0f (both RTZ). */
static inline float port_rtz_sprite_coord(int i, float span, float c, float d, float size) {
    const float tx = port_rtz_div((float)i + 0.5f, span);
    const float u = port_rtz_fma(d, tx, c);
    return port_rtz_mul(port_rtz_div(u, size), size);
}

#endif
