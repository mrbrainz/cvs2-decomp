#include "common.h"
#include "plw.h"
#include "m2c.h"

extern M2C_UNK *flVramList;
#include "common.h"
#include "plw.h"
extern u8 flVramControl[];
extern s32 flVramNum;

void flPS2VramInit(void) {
    s32 var_s0;
    u8 *var_s1;

    var_s1 = flVramControl;
    flVramNum = 0;
    flVramList = 0;
    var_s0 = 0;
    do {
        plMemset(var_s1, 0, 0x18);
        var_s0 += 1;
        var_s1 += 0x18;
    } while (var_s0 < 0x200);
}

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2PullVramWork);

M2C_UNK flPS2PushVramWork(s32 arg0);
M2C_UNK flPS2PushVramWork(s32 arg0) {
    M2C_UNK *prev;
    M2C_UNK *next;

    prev = (M2C_UNK *)((M2C_UNK *)arg0)[0];
    next = (M2C_UNK *)((M2C_UNK *)arg0)[1];
    if (prev != 0) {
        prev[1] = (s32)next;
    } else {
        flVramList = next;
    }
    if (next != 0) {
        next[0] = (s32)prev;
    }
    plMemset((void *)arg0, 0, 0x18);
    flVramNum -= 1;
}

extern M2C_UNK *flVramList;
void flPS2ChainVramWork(M2C_UNK *arg0, M2C_UNK *arg1);
void flPS2ChainVramWork(M2C_UNK *arg0, M2C_UNK *arg1) {
    M2C_UNK *var_v1;

    var_v1 = 0;
    if (arg0 != 0) {
        var_v1 = M2C_FIELD(arg0, M2C_UNK **, 4);
        M2C_FIELD(arg0, M2C_UNK **, 4) = arg1;
    } else {
        flVramList = arg1;
    }
    M2C_FIELD(arg1, M2C_UNK **, 0) = arg0;
    M2C_FIELD(arg1, M2C_UNK **, 4) = var_v1;
    if (var_v1 != 0) {
        *var_v1 = (s32) (arg1);
    }
}

s32 flPS2SearchVramList();
s32 flPS2SearchVramList(arg0)
s32 arg0;
{
    M2C_UNK *var_v0;

    var_v0 = flVramList;
    if (var_v0 != 0) {
        do {
            if (var_v0[2] == arg0) {
                return (s32)var_v0;
            }
            var_v0 = (M2C_UNK *)var_v0[1];
        } while (var_v0 != 0);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2AddVramList);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2RewriteVramList);

M2C_UNK flPS2PushVramWork(s32 arg0);
s32 flPS2SearchVramList();
s32 flPS2DeleteVramList(void);
s32 flPS2DeleteVramList(void) {
    s32 temp_v0;

    temp_v0 = flPS2SearchVramList();
    if (temp_v0 != 0) {
        flPS2PushVramWork(temp_v0);
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2GetVramFreeArea);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2SearchVramSpace);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2SearchVramChange);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flInitialize);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", interrupt);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flFlip);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flPS2VramFullClear);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flLogOut);

INCLUDE_ASM("asm/nonmatchings/flps2vraminit", flClear);
