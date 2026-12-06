/* P156: EE single-precision behaviour as explicit operations, for the wasm32 build (and its wasm2c native
   translation). tools/ee_float_ir.py rewrites the float arithmetic and conversions of the compiled guest code
   into calls to these, so the result does not depend on a host rounding mode (wasm has none). Everything
   here assumes the default round-to-nearest mode.

   The reference was the recomp's ee_fpu.h over PS2Recomp's ps2_runtime_macros.h, run with the host rounding
   toward zero, frozen as tests/ee_float_ref.txt before the recomp was removed (P202); tests/test_ee_float.cpp
   compares against it:
     add, sub   smaller operand masked to one guard bit (as PCSX2), result chopped
     mul, sqrt  result chopped
     div        rounded to nearest
     int->float chopped
     PS2 values no infinities, NaNs or denormals: exponent 255 is an ordinary exponent, results saturate to
                +-0x7FFFFFFF and flush to +-0 (not looked for on add/sub/mul operands, as in the reference)
   Two float->int conversions exist: cvt.w.s (GCC-built library code, saturating) and the MWCC helpers
   fptosi/fptoui (game code; from their asm: NaN gives 0, fptoui gives 0 for negatives, else saturating).
   Doubles are soft-float on the PS2 and round to nearest, so they stay host operations. */
#ifndef EEF_FLOAT_H
#define EEF_FLOAT_H

/* `used`: the definitions must be in each unit's IR before the rewrite adds calls to them */
#define EE_OP static __inline__ __attribute__((used, unused))

EE_OP unsigned eef_bits(float x) { union { float f; unsigned u; } v; v.f = x; return v.u; }
EE_OP float eef_float(unsigned u) { union { float f; unsigned u; } v; v.u = u; return v.f; }

/* d rounded toward zero (d exact) */
EE_OP float eef_chop(double d) {
    float f = (float)d;
    if (__builtin_fabs((double)f) > __builtin_fabs(d)) f = eef_float(eef_bits(f) - 1);
    return f;
}

/* true when a host result r (and for div/sqrt the operands) is also the PS2 result */
EE_OP int eef_normal(float r) { return eef_bits(r) * 2u + 0x01000000u >= 0x02000000u; }
EE_OP int eef_special(float x) {
    unsigned t = eef_bits(x) & 0x7FFFFFFFu;
    return t != 0u && t - 0x00800000u >= 0x7F000000u;
}

EE_OP double eef_to_double(float x) {
    unsigned b = eef_bits(x), e = b & 0x7F800000u;
    if (e == 0u) return (double)eef_float(b & 0x80000000u);
    if (e == 0x7F800000u) return (double)eef_float(b - 0x00800000u) * 2.0;
    return (double)x;
}

EE_OP float eef_from_double(double d, int chop) {
    double m = __builtin_fabs(d);
    unsigned sign = __builtin_signbit(d) ? 0x80000000u : 0u;
    if (m >= 0x1p129) return eef_float(sign | 0x7FFFFFFFu);
    if (m < 0x1p-126) return eef_float(sign);
    if (m >= 0x1p128) { /* convert one exponent lower, then put exponent 255 back */
        unsigned b = eef_bits(chop ? eef_chop(d * 0.5) : (float)(d * 0.5));
        if ((b & 0x7F800000u) == 0x7F800000u) return eef_float(sign | 0x7FFFFFFFu);
        return eef_float(b + 0x00800000u);
    }
    return chop ? eef_chop(d) : (float)d;
}

/* add.s/sub.s alignment: with exponent difference d >= 25 only the sign of the smaller operand is left,
   1..24 clear its low d-1 mantissa bits (as the reference did) */
#define EEF_ALIGN(a, b)                                                                   \
    do {                                                                                      \
        unsigned x = eef_bits(a), y = eef_bits(b);                                    \
        int d = (int)((x >> 23) & 0xFF) - (int)((y >> 23) & 0xFF);                            \
        if (d >= 25) y &= 0x80000000u;                                                        \
        else if (d > 0) y &= 0xFFFFFFFFu << (d - 1);                                          \
        else if (d <= -25) x &= 0x80000000u;                                                  \
        else if (d < 0) x &= 0xFFFFFFFFu << (-d - 1);                                         \
        a = eef_float(x); b = eef_float(y);                                           \
    } while (0)

/* The aligned sum and the product of two floats are exact in double, so one chop gives the result. */
#define EEF_CHOPPED(name, op)                                                             \
    EE_OP float name##_op(float a, float b) {                                                 \
        float r = eef_chop((double)a op (double)b);                                       \
        if (eef_normal(r)) return r;                                                      \
        if (!(eef_special(a) | eef_special(b) | eef_special(r))) return r;        \
        return eef_from_double(eef_to_double(a) op eef_to_double(b), 1);          \
    }
EEF_CHOPPED(eef_add, +)
EEF_CHOPPED(eef_sub, -)
EEF_CHOPPED(eef_mul, *)

EE_OP float eef_fadd(float a, float b) { EEF_ALIGN(a, b); return eef_add_op(a, b); }
EE_OP float eef_fsub(float a, float b) { EEF_ALIGN(a, b); return eef_sub_op(a, b); }
EE_OP float eef_fmul(float a, float b) { return eef_mul_op(a, b); }

EE_OP float eef_fdiv(float a, float b) {
    float r;
    if ((eef_bits(b) & 0x7F800000u) == 0u) /* x/0 */
        return eef_float(((eef_bits(a) ^ eef_bits(b)) & 0x80000000u) | 0x7FFFFFFFu);
    r = a / b;
    if (eef_normal(a) && eef_normal(b) && eef_normal(r)) return r;
    if (!(eef_special(a) | eef_special(b) | eef_special(r))) return r;
    return eef_from_double(eef_to_double(a) / eef_to_double(b), 0);
}

/* square root toward zero; a negative operand gives NaN (the recomp's flSqrt is a host sqrtf) */
EE_OP float eef_fsqrt(float a) {
    float r = (float)__builtin_sqrt((double)a);
    if ((double)r * (double)r > (double)a) r = eef_float(eef_bits(r) - 1);
    return r;
}

EE_OP float eef_i2f(int x) { return eef_chop((double)x); }
EE_OP float eef_u2f(unsigned x) { return eef_chop((double)x); }

/* cvt.w.s: truncates, saturates by sign from 2^31 up (exponent 255 included) */
EE_OP int eef_cvt_w_s(float x) {
    unsigned b = eef_bits(x);
    if ((b & 0x7F800000u) >= 0x4F000000u) return (b & 0x80000000u) ? -0x7FFFFFFF - 1 : 0x7FFFFFFF;
    return (int)x;
}

/* double->float in library code (libgcc dptofp): a double NaN made by the soft-float 0.0 / 0.0 becomes
   0x7FB00000, as the recomp computes it in powf's error path; other NaN payloads are not modelled */
EE_OP float eef_d2f(double d) { return d != d ? eef_float(0x7FB00000u) : (float)d; }

/* MWCC helper fptosi (asm of TU fpcmp: __unpack_f, then the class and exponent tests) */
EE_OP int eef_fptosi(float x) {
    unsigned b = eef_bits(x);
    if ((b & 0x7FFFFFFFu) > 0x7F800000u) return 0;
    return eef_cvt_w_s(x);
}

/* MWCC helper fptoui */
EE_OP unsigned eef_fptoui(float x) {
    unsigned b = eef_bits(x);
    if ((b & 0x7FFFFFFFu) > 0x7F800000u || (b & 0x80000000u)) return 0u;
    if (b >= 0x4F800000u) return 0xFFFFFFFFu; /* 2^32 and up, and +infinity */
    return (unsigned)x;
}

#endif
