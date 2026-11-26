#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK SdrSetOutputMode(M2C_UNK);
void tmsndOutputMode(s32 arg0);
void tmsndOutputMode(s32 arg0) {
    if (arg0 == 1) {
        SdrSetOutputMode(1);
        return;
    }
    SdrSetOutputMode(0);
}

M2C_UNK SdrGetState(M2C_UNK, M2C_UNK);
s32 tmsndPackLoadStatus(void);
s32 tmsndPackLoadStatus(void) {
    return SdrGetState(0x8000000C, 1);
}

INCLUDE_ASM("asm/nonmatchings/tmsndoutputmode", PackLoadSub);

M2C_UNK ADXM_WaitVsync(void);
s32 PackLoadSub(s32, s32);
extern u8 tsb2_005528D0[];
s32 tmsndPackLoad(s32 arg0, s32 arg1);
s32 tmsndPackLoad(s32 arg0, s32 arg1);
s32 tmsndPackLoad(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_v0;
    s32 var_s1;

    temp_s0 = SdrGetState(0x8000000C, 1);
    temp_v0 = PackLoadSub(arg0, arg1);
    if (temp_v0 < 0) {
        return temp_v0;
    }
    var_s1 = 0xF0;
    while (temp_s0 == SdrGetState(0x8000000C, 1)) {
        ADXM_WaitVsync();
        var_s1 -= 1;
        if (var_s1 < 0) {
            memset((s32)(tsb2_005528D0 + (arg1 << 9)), 0, 0x200);
            return -1;
        }
    }
    if (tmsndPackLoadStatus() > 0) {
        do {
            ADXM_WaitVsync();
        } while (tmsndPackLoadStatus() > 0);
    }
    return 0;
}

s32 SdrPortClr(s32);
extern u8 tsb2_005528D0[];
s32 tmsndPackFree(s32 arg0);
s32 tmsndPackFree(s32 arg0) {
    s32 temp_s0;

    temp_s0 = SdrPortClr(arg0 & 0xFF);
    memset((s32) (tsb2_005528D0 + (arg0 << 9)), 0, 0x200);
    return temp_s0;
}

INCLUDE_ASM("asm/nonmatchings/tmsndoutputmode", tmsndRequest);

INCLUDE_ASM("asm/nonmatchings/tmsndoutputmode", tmsndPanChg);

INCLUDE_ASM("asm/nonmatchings/tmsndoutputmode", tmsndVolChg);
