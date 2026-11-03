#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef union { s8 a[0x1000]; struct { s8 p2_s16[0x2]; s16 f2_s16; }; struct { s8 p5_s8[0x5]; s8 f5_s8; }; } load_w_W;
extern load_w_W load_w;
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

extern u8 LoadQArea[];
void LoadBinReq(s32 arg0, s32 arg1);
void LoadBinReq(s32 arg0, s32 arg1) {
    struct { s8 p[0x4]; s32 v; } *fa_temp_a2_4;
    void *temp_a2;

    temp_a2 = (u8 *)LoadQArea + (load_w.f2_s16 * 0x10);

    fa_temp_a2_4 = (void *)temp_a2;
    M2C_FIELD(temp_a2, s32 *, 0) = arg0;
    fa_temp_a2_4->v = arg1;
    load_w.f2_s16 += 1;
    load_w.f2_s16 = (s16) (load_w.f2_s16 & 0x1F);
    load_w.f5_s8 = 1;
}

s8 LoadBusyCheck(void) {
    return load_w.a[5];
}

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadBusyCheckOnce);

s32 LoadReqKill();
s32 LoadReqKill(void) {
    FcloseForce();
    return memset((s32) load_w.a, 0, 0x10);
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
