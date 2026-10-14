#include "common.h"
#include "plw.h"
extern void (*pshl2f0_jmp_tbl__52[])();
void pshl2f0_move();

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_set);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_move);

void pshl2f0_move(PLW *wk) {
    pshl2f0_jmp_tbl__52[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_int);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_mov);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_die);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_die0);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_die1);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_die2);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f0_ers);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_move);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_int);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_mov);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_free00);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_free01);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_free02);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_die);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_ers);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_exp0_pull);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f1_exp1_pull);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f2_move);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f2_int);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f2_mov);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f2_die);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f2_ers);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_init_comn);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_char_set);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_rate_sub);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_pl_atck_ck);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_routine);
