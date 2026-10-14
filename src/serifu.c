#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/serifu", SerifuInit);

M2C_UNK serifu_move_sub(M2C_UNK);
extern s8 CS_Pause_Work[];
void SerifuMove();
void SerifuMove(void) {
    s8 temp_a0;

    temp_a0 = Sys->unk_030;
    if ((temp_a0 == 0x60) && (CS_Pause_Work[0] == 0) && (screen_fade_ck(temp_a0) == 0) && (Sys->unk_152[0] != 0) && (Sys->unk_03B[0xB] == 5)) {
        serifu_move_sub(0);
        serifu_move_sub(1);
    }
}

INCLUDE_ASM("asm/nonmatchings/serifu", SerifuDraw);

INCLUDE_ASM("asm/nonmatchings/serifu", serifu_move_sub);

INCLUDE_ASM("asm/nonmatchings/serifu", serifu_window);

INCLUDE_ASM("asm/nonmatchings/serifu", serifu_window_sub);
