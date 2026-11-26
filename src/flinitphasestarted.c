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

INCLUDE_ASM("asm/nonmatchings/flinitphasestarted", tarPADFixedAnalogSelectSwitch);

INCLUDE_ASM("asm/nonmatchings/flinitphasestarted", tarPADInit);

INCLUDE_ASM("asm/nonmatchings/flinitphasestarted", pad_port_open);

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

INCLUDE_ASM("asm/nonmatchings/flinitphasestarted", mlPADConfigSetACRtoXX);

INCLUDE_ASM("asm/nonmatchings/flinitphasestarted", tarPADRead);

INCLUDE_ASM("asm/nonmatchings/flinitphasestarted", PADRead_for_PS2);
