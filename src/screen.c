#include "common.h"
#include "plw.h"
void screen_stop_here();
extern s32 ScreenWork[];
s32 screen_fade_ck();

s32 screen_init();
s32 screen_init(void) {
    memset((s32) ScreenWork, 0, 0x20);
    return Work_chain_init(9);
}

INCLUDE_ASM("asm/nonmatchings/screen", screen_fade_set);

INCLUDE_ASM("asm/nonmatchings/screen", screen_fade_in);

INCLUDE_ASM("asm/nonmatchings/screen", screen_fade_out);

INCLUDE_ASM("asm/nonmatchings/screen", screen_stop_in);

INCLUDE_ASM("asm/nonmatchings/screen", screen_stop_out);

void screen_stop_here(void) {

}

INCLUDE_ASM("asm/nonmatchings/screen", screen_wipe_in);

INCLUDE_ASM("asm/nonmatchings/screen", wipe_in00);

INCLUDE_ASM("asm/nonmatchings/screen", wipe_in01);

INCLUDE_ASM("asm/nonmatchings/screen", wipe_in02);

INCLUDE_ASM("asm/nonmatchings/screen", screen_wipe_out);

INCLUDE_ASM("asm/nonmatchings/screen", wipe_out00);

INCLUDE_ASM("asm/nonmatchings/screen", wipe_out01);

INCLUDE_ASM("asm/nonmatchings/screen", wipe_out02);

INCLUDE_ASM("asm/nonmatchings/screen", screen_move);

s32 screen_fade_ck(void) {
    return ScreenWork[3];
}

INCLUDE_ASM("asm/nonmatchings/screen", wipe_screen_mv);
