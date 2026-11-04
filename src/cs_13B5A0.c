#include "common.h"
#include "plw.h"
#include "m2c.h"
extern union { f32 v_f32[0x80 / 4]; s8 v_s8[0x80 / 1]; } CS_Option_Work;
extern f32 CS_Adjust_X;
extern f32 CS_Adjust_Y;

void AdjustScreen();

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plReport);

void plMemset(s8 *arg0, s8 arg1, s32 arg2);
void plMemset(s8 *arg0, s8 arg1, s32 arg2) {
    s32 i;

    for (i = 0; i < arg2; i++) {
        *arg0++ = arg1;
    }
}

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plMemcpy);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plMemmove);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plCalcAddress);

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plDrawPixel);

extern void plDrawPixel(s32, void *);
void plDrawPixel_3(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void plDrawPixel_3(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct { s16 x; s16 y; s32 color; } pixel;
    pixel.x = arg1;
    pixel.y = arg2;
    pixel.color = arg3;
    plDrawPixel(arg0, &pixel);
}

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", plGetColor);

s32 plGetColor(s32, s32, M2C_UNK);
s32 plConvertContext(s32 *arg0, M2C_UNK arg1);
s32 plConvertContext(s32 *arg0, M2C_UNK arg1) {
    s32 var_s0;
    s32 var_s1;

    for (var_s1 = 0; var_s1 < arg0[2]; var_s1++) {
        for (var_s0 = 0; var_s0 < arg0[1]; var_s0++) {
            plDrawPixel_3((s32) arg0, var_s0, var_s1, plGetColor(var_s0, var_s1, arg1));
        }
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_IORead);

void CS_key_repeat(void *arg0);
void CS_key_repeat(void *arg0) {
    struct { s8 p[0x10]; u16 v; } *fa_arg0_10;
    struct { s8 p[0x12]; u16 v; } *fa_arg0_12;
    u16 temp_v1;

    fa_arg0_12 = (void *)arg0;
    fa_arg0_10 = (void *)arg0;
    fa_arg0_10->v = 0U;
    if (M2C_FIELD(arg0, u16 *, 2) == M2C_FIELD(arg0, u16 *, 0)) {
        fa_arg0_12->v += 1;
        temp_v1 = fa_arg0_12->v;
        if (((s32) temp_v1 > 0x1E) && ((s32) temp_v1 > 0x23)) {
            fa_arg0_12->v = 0x1EU;
            fa_arg0_10->v = (u16) M2C_FIELD(arg0, u16 *, 0);
        }
    } else {
        fa_arg0_12->v = 0U;
    }
}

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

M2C_UNK CS_ConfigSet();
s32 CS_SoftReset();
s32 CS_SoftReset(s32 arg0) {
    SystemSleep = 0x1E;
    Sys->unk_030 = 0x40;
    Sys->unk_000[0] = 1;
    Sys->unk_000[1] = 0;
    Sys->unk_000[2] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    Sys->unk_000[0x27] = 5;
    Sys->unk_03B[0x1A] = 0;
    Sys->unk_000[0x26] = 0;
    Sys->unk_03B[0x1D] = 0;
    Sys->unk_03B[0x1F] = 0;
    LoadReqKill(1);
    GameTransReset();
    SysTransReset();
    screen_init();
    Work_init_all_all();
    bg_set(0);
    CS_ConfigSet();
    sdStreamStopN();
    sdAllSoundOffN();
    Vib_stop();
    nwInit_WorkSoftReset();
    Texture_Init();
    return Palette_Init();
}

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_ConfDefault);

M2C_UNK sdSoundModeSetN(M2C_UNK);
void CS_SoundDefault();
void CS_SoundDefault(void) {
    if (CS_Option_Work.v_s8[0x5] != 0) {
        sdSoundModeSetN(1);
        return;
    }
    sdSoundModeSetN(0);
}

void AdjustScreen(void) {
    CS_Adjust_X = CS_Option_Work.v_f32[4];
    CS_Adjust_Y = CS_Option_Work.v_f32[5];
}

INCLUDE_ASM("asm/nonmatchings/cs_13B5A0", CS_InitLoad);
