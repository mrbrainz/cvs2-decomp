#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK SdrPortStop(s32);
void tmsndPortStop(s32 arg0);
void tmsndPortStop(s32 arg0) {
    SdrPortStop(arg0 & 0xFF);
}

M2C_UNK SdrAllStop();
s32 tmsndAllStop(void);
s32 tmsndAllStop(void) {
    return SdrAllStop();
}

M2C_UNK SdrPortMasterVol(s32, s32);
void tmsndPortVol(s32 arg0, s32 arg1);
void tmsndPortVol(s32 arg0, s32 arg1) {
    SdrPortMasterVol(arg0 & 0xFF, (arg1 * 2) & 0xFFFF);
}

void _adxError(void);
void _adxError(void) {

}

INCLUDE_ASM("asm/nonmatchings/tmsndportstop", Adx_init);

INCLUDE_ASM("asm/nonmatchings/tmsndportstop", adxLoadPT);

u32 ADXT_GetStat(s32);
extern s32 adxt[];
s32 adxf_open_ck(void);
s32 adxf_open_ck(void) {
    u32 temp_v0;

    if (adxt[0] == 0) {
        return 1;
    }
    temp_v0 = ADXT_GetStat(adxt[0]);
    switch (temp_v0) {
    case 0:
    case 3:
    case 5:
        return 1;
    default:
    case 1:
    case 2:
    case 4:
        return 0;
    }
}
