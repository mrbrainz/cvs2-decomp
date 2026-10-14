#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void pshl0d_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_set);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_02_move);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_05_move);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_08_move);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_02_int);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_05_int);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_08_int);

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_00_mov);

extern void (*pshl0d_00_die_tbl__146[2])();
void pshl0d_00_die();
void pshl0d_00_die(PLW *wk) {
    pshl0d_00_die_tbl__146[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0d", pshl0d_00_die0);

M2C_UNK shell_char_move();
void pshl0d_00_die1();
void pshl0d_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
    shell_char_move();
}

void pshl0d_00_ers(PLW *wk) {
    Push_hitck();
}
