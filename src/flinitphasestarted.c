#include "common.h"
#include "plw.h"

extern s32 flPs2State[];
void flInitPhaseStarted(void);
void flInitPhaseStarted(void) {
    flPs2State[245] = 0;
}

extern s32 flPs2State[];
void flInitPhaseFinished(void);
void flInitPhaseFinished(void) {
    flPs2State[245] = 2;
}

extern s8 flPadFixedAnalogSelectSwitch[4];
void tarPADFixedAnalogSelectSwitch(s32 arg0);
void tarPADFixedAnalogSelectSwitch(s32 arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        flPadFixedAnalogSelectSwitch[i] = arg0;
    }
}

INCLUDE_ASM("asm/nonmatchings/flinitphasestarted", tarPADInit);

typedef struct {
    s8 unk_00;
    s8 unk_01;
    s8 unk_02;
    s8 unk_03;
    s32 unk_04;
    s32 unk_08;
} PadSlot;
s32 scePadPortOpen(s32, s32, s32);
void pad_port_open(s32 arg0, s32 arg1, PadSlot *arg2);
void pad_port_open(s32 arg0, s32 arg1, PadSlot *arg2) {
    if (scePadPortOpen(arg0, arg1, arg2->unk_08) == 1) {
        arg2->unk_00 = 1;
        arg2->unk_01 = 0xA;
        arg2->unk_02 = arg0;
        arg2->unk_03 = arg1;
    }
}

extern u8 tarpad_root[];
extern s32 ps2pad_backup[];
extern s32 ps2pad_clear[];
extern s32 ps2pad_state[];
void ps2PADWorkClear(void);
void ps2PADWorkClear(void) {
    flpad_ram_clear((s32 *) tarpad_root, 0xD0);
    flpad_ram_clear(ps2pad_state, 0x80);
    flpad_ram_clear(ps2pad_backup, 0x80);
    flpad_ram_clear(ps2pad_clear, 0x20);
}

typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} PadCfg;
extern PadCfg ps2pad_config[];
void mlPADConfigSetACRtoXX(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void mlPADConfigSetACRtoXX(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    ps2pad_config[arg0].a = arg1;
    ps2pad_config[arg0].b = arg2;
    ps2pad_config[arg0].c = arg3;
}

INCLUDE_ASM("asm/nonmatchings/flinitphasestarted", tarPADRead);

INCLUDE_ASM("asm/nonmatchings/flinitphasestarted", PADRead_for_PS2);
