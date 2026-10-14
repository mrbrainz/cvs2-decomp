#include "common.h"
#include "plw.h"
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

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", VBlankInIrq);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_SoftResetCheck);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_SoftReset);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_ConfDefault);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_SoundDefault);

void AdjustScreen(void) {
    CS_Adjust_X = CS_Option_Work[4];
    CS_Adjust_Y = CS_Option_Work[5];
}

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_InitLoad);
