#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/flupdate", padconf_setup_depth);

INCLUDE_ASM("asm/nonmatchings/flupdate", flupdate_pad_stick_dir);

void flupdate_pad_button_data(s32 arg0, s32 arg1);
void flupdate_pad_button_data(s32 arg0, s32 arg1) {
    s32 temp_a1;
    s32 temp_a1_2;

    M2C_FIELD(arg0, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    temp_a1 = M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) (temp_a1 & (M2C_FIELD(arg0, s32 *, 0xC) ^ temp_a1));
    temp_a1_2 = M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (temp_a1_2 & (temp_a1_2 ^ M2C_FIELD(arg0, s32 *, 8)));
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) | M2C_FIELD(arg0, s32 *, 0x14));
}

INCLUDE_ASM("asm/nonmatchings/flupdate", flupdate_pad_on_cnt);

M2C_UNK tarPADFixedAnalogSelectSwitch();
void mlPADFixedAnalogSelectSwitch(void);
void mlPADFixedAnalogSelectSwitch(void) {
    tarPADFixedAnalogSelectSwitch();
}

M2C_UNK flPS2IopModuleLoad(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 anon_17[];
extern u8 anon_18[];
s32 ps2McModuleInit(void);
s32 ps2McModuleInit(void) {
    flPS2IopModuleLoad((void *)anon_17, 0, 0, 0);
    flPS2IopModuleLoad((void *)anon_18, 0, 0, 0);
    return 1;
}

extern s32 Ps2_card_work[];
extern u8 Ps2_slot_work[];
M2C_UNK flMemset(s32 *, M2C_UNK, M2C_UNK);
s32 sceMcInit();
s32 ps2McInit(void);
s32 ps2McInit(void) {
    s32 var_s0;
    u8 *var_s1;

    do {

    } while (sceMcInit() == -0x65);
    flMemset(Ps2_card_work, 0, 0x64);
    var_s1 = Ps2_slot_work;
    var_s0 = 0;
    do {
        flMemset((s32 *) var_s1, 0, 0xC);
        var_s0 += 1;
        var_s1 += 0xC;
    } while (var_s0 < 2);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/flupdate", ps2McSync);
