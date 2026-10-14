#include "common.h"
#include "plw.h"
void pls11_ers();
void pls11_die();

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_set);

INCLUDE_ASM("asm/nonmatchings/pls11", exp11_set);

INCLUDE_ASM("asm/nonmatchings/pls11", yami_kasu11_set);

INCLUDE_ASM("asm/nonmatchings/pls11", free_set_0027B5C0);

INCLUDE_ASM("asm/nonmatchings/pls11", efct_set_0027B660);

INCLUDE_ASM("asm/nonmatchings/pls11", exp_fr_set_0027B6F0);

INCLUDE_ASM("asm/nonmatchings/pls11", exp_bk_set_0027B790);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_move);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_1_move);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_2_move);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_3_move);

INCLUDE_ASM("asm/nonmatchings/pls11", yami_kasu11_move);

INCLUDE_ASM("asm/nonmatchings/pls11", exp11_move);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_int);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_1_int);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_2_int);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_3_int);

INCLUDE_ASM("asm/nonmatchings/pls11", exp11_int);

INCLUDE_ASM("asm/nonmatchings/pls11", yami_kasu11_int);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_mov);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_1_mov);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_2_mov);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_3_mov);

INCLUDE_ASM("asm/nonmatchings/pls11", exp11_mov);

void pls11_die(PLW *wk) {
    wk->unk_004 += 1;
    pls11_ers(wk);
}

void pls11_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_1_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_fr_3_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls11", pls11_prio_set);
