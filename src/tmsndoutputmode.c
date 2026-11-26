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
void tmsndPackLoadStatus(void);
void tmsndPackLoadStatus(void) {
    SdrGetState(0x8000000C, 1);
}

INCLUDE_ASM("asm/nonmatchings/tmsndoutputmode", PackLoadSub);

INCLUDE_ASM("asm/nonmatchings/tmsndoutputmode", tmsndPackLoad);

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
