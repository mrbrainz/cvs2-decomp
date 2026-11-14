#include "common.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/make", make_bsmem);

static void *ins_bsmem(void *arg0, void *arg1) {
    void *var_v1;
    void *var_a2;
    s32 temp_a3;

    temp_a3 = M2C_FIELD(arg1, s16 *, 0);
    if ((arg0 == 0) || (M2C_FIELD(arg0, s16 *, 0) < temp_a3)) {
        M2C_FIELD(arg1, void **, 0xC) = arg0;
        return arg1;
    }
    var_a2 = arg0;
    var_v1 = M2C_FIELD(arg0, void **, 0xC);
    while (var_v1 != 0) {
        if (M2C_FIELD(var_v1, s16 *, 0) < temp_a3) {
            break;
        }
        var_a2 = var_v1;
        var_v1 = M2C_FIELD(var_v1, void **, 0xC);
    }
    M2C_FIELD(var_a2, void **, 0xC) = arg1;
    M2C_FIELD(arg1, void **, 0xC) = var_v1;
    return arg0;
}


INCLUDE_ASM("asm/nonmatchings/make", hchar_addbsmem);
