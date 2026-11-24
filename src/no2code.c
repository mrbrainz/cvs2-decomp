#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 no2code(s32 arg0, u8 *arg1);
s32 no2code(s32 arg0, u8 *arg1) {
    u8 sp8[8];
    s32 var_a2;
    s8 var_a3;
    u8 *var_a1;
    u8 *var_t0;
    u8 *var_t1;

    var_a1 = arg1;
    var_t1 = sp8;
    var_a2 = 0;
    var_a3 = 0;
    for (var_t0 = var_t1; var_a3 < 8; var_a3++) {
        *var_t0 = *(s8 *)(arg0 + var_a3) + 0x20;
        var_t0 += 1;
    }
    for (var_a3 = 0; var_a3 < 8; var_a3++) {
        *var_a1 = *var_t1;
        if (*var_t1 == 0x5E) {
            var_a1 += 1;
            *var_a1 = 0x59;
        }
        if (*(s8 *)(arg0 + var_a3) == 0) {
            var_a2 += 1;
        } else {
            var_a2 = 0;
        }
        var_a1 += 1;
        var_t1 += 1;
    }
    *var_a1 = 0;
    return 8 - var_a2;
}

s32 no2code2(s32 arg0, u8 *arg1);
s32 no2code2(s32 arg0, u8 *arg1) {
    u8 sp8[8];
    s32 var_a2;
    s8 var_a3;
    u8 *var_a1;
    u8 *var_t0;
    u8 *var_t1;

    var_a1 = arg1;
    var_t1 = sp8;
    var_a2 = 0;
    var_a3 = 0;
    for (var_t0 = var_t1; var_a3 < 8; var_a3++) {
        *var_t0 = *(s8 *)(arg0 + var_a3) + 0x20;
        var_t0 += 1;
    }
    for (var_a3 = 0; var_a3 < 8; var_a3++) {
        *var_a1 = *var_t1;
        if (*(s8 *)(arg0 + var_a3) == 0) {
            var_a2 += 1;
        } else {
            var_a2 = 0;
        }
        var_a1 += 1;
        var_t1 += 1;
    }
    *var_a1 = 0;
    return 8 - var_a2;
}

void no2codeOne(s32 arg0, s8 *arg1);
void no2codeOne(s32 arg0, s8 *arg1) {
    s8 *var_a1;
    s32 temp_v1;

    var_a1 = arg1;
    temp_v1 = arg0 + 0x20;
    *var_a1 = temp_v1;
    if ((temp_v1 & 0xFF) == 0x5E) {
        var_a1 += 1;
        *var_a1 = 0x59;
    }
    M2C_FIELD(var_a1, s8 *, 1) = 0;
}

s8 SelCharcode(s32 arg0, s8 arg1);
s8 SelCharcode(s32 arg0, s8 arg1) {
    if (arg0 == 0) {
        arg1 = (arg1 + 1) % 91;
        if (arg1 == 60) {
            arg1++;
        }
    } else {
        arg1 = (arg1 + 90) % 91;
        if (arg1 == 60) {
            arg1--;
        }
    }
    return arg1;
}

INCLUDE_ASM("asm/nonmatchings/no2code", EndingNameSet);

INCLUDE_ASM("asm/nonmatchings/no2code", EditNameSlangCheck);
