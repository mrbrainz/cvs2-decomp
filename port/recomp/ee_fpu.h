// P07: EE FPU rounding for the generated guest bodies (force-included by tools/recomp_build.py; PS2Recomp is
// not edited). The probe runs the guest with the host round mode at FE_TOWARDZERO (probe.cpp), which gives
// the EE's chopped add/sub/mul/madd. Two operations need more than the round mode:
//  - div.s rounds to nearest (PCSX2's separate EE "division rounding" setting defaults to Nearest; checked
//    against PCSX2 on flTan 0x125CF0 -> __kernel_tanf 0x1136F8, see port/recomp/README.md "FPU").
//  - cvt.w.s truncates and saturates (+big -> 0x7FFFFFFF, -big -> 0x80000000); the runtime's nearbyintf cast
//    is undefined out of range and differs between arm64 and x86-64 (P27).
// The generated code is also built with -frounding-math and -ffp-contract=off so clang neither folds float
// constants in round-to-nearest nor fuses mul+add into an FMA the EE does not have.
#pragma once
#include "ps2_runtime_macros.h"
#include <cfenv>
#include <cstdint>
#include <bit>

inline float cvs2_ee_fdiv(float a, float b)
{
#pragma STDC FENV_ACCESS ON
    const int mode = std::fegetround();
    std::fesetround(FE_TONEAREST);
    const float r = ps2_fdiv(a, b);
    std::fesetround(mode);
    return r;
}

inline int32_t cvs2_ee_cvt_w_s(float x)
{
    const uint32_t bits = std::bit_cast<uint32_t>(x);
    if ((bits & 0x7F800000u) >= 0x4F000000u)  // |x| >= 2^31 (incl. exponent 255, which the EE treats as a number)
        return (bits & 0x80000000u) ? INT32_MIN : INT32_MAX;
    return static_cast<int32_t>(x);  // C++ conversion truncates toward zero, independent of the round mode
}

// add.s/sub.s (and adda/madd/msub, which the generated code also routes through FPU_ADD_S/FPU_SUB_S): the EE
// aligns with one guard bit, so bits of the smaller operand below it are lost before the add. Same operand
// masking as PCSX2's FPU_ADD_SUB (iFPU.cpp, on by default): exponent difference d >= 25 -> sign only,
// 1..24 -> clear the low d-1 mantissa bits. UNVERIFIED on hardware; matches PCSX2 on fpu_cases.txt.
inline void cvs2_ee_align(float &a, float &b)
{
    uint32_t x = std::bit_cast<uint32_t>(a), y = std::bit_cast<uint32_t>(b);
    const int d = int((x >> 23) & 0xFF) - int((y >> 23) & 0xFF);
    if (d >= 25) y &= 0x80000000u;
    else if (d > 0) y &= 0xFFFFFFFFu << (d - 1);
    else if (d <= -25) x &= 0x80000000u;
    else if (d < 0) x &= 0xFFFFFFFFu << (-d - 1);
    a = std::bit_cast<float>(x); b = std::bit_cast<float>(y);
}
inline float cvs2_ee_fadd(float a, float b) { cvs2_ee_align(a, b); return ps2_fadd(a, b); }
inline float cvs2_ee_fsub(float a, float b) { cvs2_ee_align(a, b); return ps2_fsub(a, b); }

#undef FPU_ADD_S
#define FPU_ADD_S(a, b) cvs2_ee_fadd((float)(a), (float)(b))
#undef FPU_SUB_S
#define FPU_SUB_S(a, b) cvs2_ee_fsub((float)(a), (float)(b))
#undef FPU_DIV_S
#define FPU_DIV_S(a, b) cvs2_ee_fdiv((float)(a), (float)(b))
#undef FPU_CVT_W_S
#define FPU_CVT_W_S(a) cvs2_ee_cvt_w_s((float)(a))
