#include "common.h"
#include "plw.h"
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


extern struct { s32 f0; s32 f1; s32 f2; s32 f3; s32 f4; s32 f5; s32 f6; } hchar[];
void hchar_addbsmem(s32 arg0, void *arg1);
void hchar_addbsmem(s32 arg0, void *arg1) {
    void *temp_t0;
    void **temp_t1;
    void *var_a0;
    void *var_a1;

    var_a1 = arg1;
    temp_t1 = (void **)((u8 *)&hchar[0].f2 + arg0 * sizeof(hchar[0]));
    var_a0 = *temp_t1;
    if (var_a1 != 0) {
        do {
            temp_t0 = M2C_FIELD(var_a1, void **, 0xC);
            var_a0 = ins_bsmem(var_a0, var_a1);
            var_a1 = temp_t0;
        } while (temp_t0 != 0);
    }
    *temp_t1 = var_a0;
}
