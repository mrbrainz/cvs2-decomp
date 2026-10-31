#include "common.h"
#include "plw.h"
#include "m2c.h"

void tk_eff_dummy();
extern s32 tk_dialog_mv04_0032E5A0[];
void tk_disp_dialog5(s32 arg0);
void tk_disp_dialog5(s32 arg0) {
    tk_bg_set();
    tk_eff_set(1, 0x41, (s32 *) tk_eff_dummy);
    tk_eff_set(1, 0xAE, (s32 *) tk_eff_dummy);
    M2C_FIELD(tk_eff_set(1, 0x1B, (s32 *) (void (*)()) tk_dialog_mv04_0032E5A0), s32 *, 0x14) = arg0;
}

INCLUDE_ASM("asm/nonmatchings/tk_32E530", tk_dialog_mv04_0032E5A0);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", tk_disp_user03);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", tk_side_vs);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", vs_rank_set);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", re_rank_set);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", vs_char_set);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", tk_WinLose_re);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", tk_cursor_re);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", tk_plate_re);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", result_char_set);
