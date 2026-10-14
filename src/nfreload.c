#include "common.h"
#include "plw.h"
#include "m2c.h"
extern s8 load_w[];
s8 LoadBusyCheck();
void nfReload_Init();

M2C_UNK ADXF_Close(s32);
s32 ADXF_GetStat(s32);
M2C_UNK LoadTask();
M2C_UNK flFlip(M2C_UNK);
extern s32 adxf;
void FcloseForce();
void FcloseForce(void) {
    if (adxf != 0) {
loop_1:
        if (ADXF_GetStat(adxf) == 2) {
            LoadTask();
            flFlip(0);
            goto loop_1;
        }
        ADXF_Close(adxf);
        adxf = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadBin);

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadBinReq);

s8 LoadBusyCheck(void) {
    return load_w[5];
}

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadBusyCheckOnce);

s32 LoadReqKill();
s32 LoadReqKill(void) {
    FcloseForce();
    return memset((s32) load_w, 0, 0x10);
}

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadTask);

INCLUDE_ASM("asm/nonmatchings/nfreload", nfInit_Texture);

void nfReload_Init(void) {

}

INCLUDE_ASM("asm/nonmatchings/nfreload", nfReload_Texture);

INCLUDE_ASM("asm/nonmatchings/nfreload", nfDisp_Sprite);

INCLUDE_ASM("asm/nonmatchings/nfreload", cpSetPaletteData);

INCLUDE_ASM("asm/nonmatchings/nfreload", cpChangePaletteFromMemory);

INCLUDE_ASM("asm/nonmatchings/nfreload", cpConvertPaletteNative);
