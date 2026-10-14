#include "common.h"
#include "plw.h"
void pls1f_ers();
void pls1f_die();

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_set);

INCLUDE_ASM("asm/nonmatchings/pls1f", free_set_00284270);

INCLUDE_ASM("asm/nonmatchings/pls1f", efct_set_00284310);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_move);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_1_move);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_2_move);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_3_move);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_4_move);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_int);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_1_int);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_2_int);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_3_int);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_mov);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_1_mov);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_2_mov);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_3_mov);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_4_mov);

void pls1f_die(PLW *wk) {
    wk->unk_004 += 1;
    pls1f_ers(wk);
}

void pls1f_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_1_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls1f", pls1f_fr_3_pos_set);
