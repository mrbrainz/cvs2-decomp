#include "common.h"
#include "plw.h"
void pls10_ers();
void pls10_die();

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_set);

INCLUDE_ASM("asm/nonmatchings/pls10", exp10_set);

INCLUDE_ASM("asm/nonmatchings/pls10", free_set_002797D0);

INCLUDE_ASM("asm/nonmatchings/pls10", efct_set_00279880);

INCLUDE_ASM("asm/nonmatchings/pls10", exp_fr_set);

INCLUDE_ASM("asm/nonmatchings/pls10", exp_bk_set);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_1_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_2_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_3_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_5_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_6_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_7_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_8_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_bk_1_move);

INCLUDE_ASM("asm/nonmatchings/pls10", exp10_move);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_int);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_1_int);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_2_int);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_3_int);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_5_int);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_6_int);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_bk_1_int);

INCLUDE_ASM("asm/nonmatchings/pls10", exp10_int);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_mov);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_1_mov);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_2_mov);

extern void (*pls10_fr_3_jmp_tbl__300[2])();
void pls10_fr_3_mov();
void pls10_fr_3_mov(PLW *wk) {
    pls10_fr_3_jmp_tbl__300[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_30_mv);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_31_mv);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_5_mov);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_6_mov);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_7_mov);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_8_mov);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_bk_1_mov);

INCLUDE_ASM("asm/nonmatchings/pls10", exp10_mov);

void pls10_die(PLW *wk) {
    wk->unk_004 += 1;
    pls10_ers(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_5_die);

void pls10_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_1_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_fr_5_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls10", pls10_prio_set);
