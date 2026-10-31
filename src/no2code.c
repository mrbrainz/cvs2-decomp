#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/no2code", no2code);

INCLUDE_ASM("asm/nonmatchings/no2code", no2code2);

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

INCLUDE_ASM("asm/nonmatchings/no2code", SelCharcode);

INCLUDE_ASM("asm/nonmatchings/no2code", EndingNameSet);

INCLUDE_ASM("asm/nonmatchings/no2code", EditNameSlangCheck);
