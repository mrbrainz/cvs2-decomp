#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pshl2f0_jmp_tbl__52[])();
void pshl2f0_move();

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_set);

extern void (*pshl2f_move_jmp_tbl__44[])();
void pshl2f_move();
void pshl2f_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl2f_move_jmp_tbl__44[wk->unk_01C[4]]();
}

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

void pshl2f_rate_sub();
void pshl2f_rate_sub(PLW *wk) {
    M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + wk->unk_090);
    wk->unk_090 += wk->unk_098;
    M2C_FIELD(wk, s32 *, 0x40) = (s32) (M2C_FIELD(wk, s32 *, 0x40) + wk->unk_094);
    wk->unk_094 += wk->unk_09C;
}

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_pl_atck_ck);

INCLUDE_ASM("asm/nonmatchings/pshl2f1", pshl2f_routine);
