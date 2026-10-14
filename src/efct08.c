#include "common.h"
#include "plw.h"
void efct08_ers();
void efct08_die();

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_set);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_move);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_int);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_mov);

void efct08_die(PLW *wk) {
    wk->unk_004 += 1;
    efct08_ers(wk);
}

void efct08_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_char_set);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_mask_set);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_set);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_mask_move);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_mask_int);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_mask_mov);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_char_set);

void mask_remove_ck();
void mask_remove_ck(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (!(Rnd() & 3)) {
        wk->unk_01C[6] = 0x10;
        CpSnd_pl_vo_Req(temp_s0, 2);
        mask_set(temp_s0);
    }
}

INCLUDE_ASM("asm/nonmatchings/efct08", mask_move);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_int);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_mov);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_mv0);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_mv1);

INCLUDE_ASM("asm/nonmatchings/efct08", mask_char_set2);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_nail_set);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_set);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_nail_move);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_nail_int);

INCLUDE_ASM("asm/nonmatchings/efct08", efct08_nail_mov);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_char_set);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_remove_ck);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_move);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_int);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_mov);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_mv0);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_mv1);

INCLUDE_ASM("asm/nonmatchings/efct08", nail_char_set2);
