#include "common.h"
#include "plw.h"
#include "m2c.h"
extern f32 CS_Adjust_X;
extern f32 CS_Adjust_Y;
extern f32 CS_Option_Work[];
void AdjustScreen();

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plReport);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plMemset);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plMemcpy);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plMemmove);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plCalcAddress);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plDrawPixel);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plDrawPixel_3);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plGetColor);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plConvertContext);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_IORead);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_key_repeat);

extern s32 acr_timer;
extern s32 SystemSleep;
M2C_UNK CS_IORead(s32);
M2C_UNK flPS2SetDispalyXY(s32, s32);
s32 fptosi(f32);
extern s32 OverIntFlag;
s32 VBlankInIrq();
s32 VBlankInIrq(void) {
    s32 temp_a0;
    s32 temp_s0;

    temp_s0 = fptosi(CS_Adjust_X);
    flPS2SetDispalyXY(temp_s0, fptosi(CS_Adjust_Y));
    M2C_FIELD(Sys, s32 *, 0x18) = (s32) (M2C_FIELD(Sys, s32 *, 0x18) + 1);
    temp_a0 = OverIntFlag + 1;
    OverIntFlag = temp_a0;
    acr_timer += 0x411B;
    if (SystemSleep != 0) {
        SystemSleep -= 1;
    }
    CS_IORead(temp_a0);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_SoftResetCheck);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_SoftReset);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_ConfDefault);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_SoundDefault);

void AdjustScreen(void) {
    CS_Adjust_X = CS_Option_Work[4];
    CS_Adjust_Y = CS_Option_Work[5];
}

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_InitLoad);
