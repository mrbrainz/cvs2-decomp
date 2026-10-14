#include "common.h"
#include "plw.h"
extern void (*pls2d_fr2_mov_jmp_tbl__158[])();
void pls2d_fr2_mov();
s32 Push_work();
void pls2d_ers();
void pls2d_die();

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_set);

INCLUDE_ASM("asm/nonmatchings/pls2d", free_set_0028F3C0);

INCLUDE_ASM("asm/nonmatchings/pls2d", free_set2_0028F470);

INCLUDE_ASM("asm/nonmatchings/pls2d", efct_set_0028F510);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr1_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr2_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr3_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr4_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr1_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr2_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr3_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr4_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr1_mov);

void pls2d_fr2_mov(PLW *wk) {
    pls2d_fr2_mov_jmp_tbl__158[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr2_mov0);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr2_mov1);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr2_mov2);

void pls2d_fr3_mov();
void pls2d_fr3_mov(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr4_mov);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_mov);

void pls2d_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls2d_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr5_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr5_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr5_mov);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr6_move);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr6_int);

INCLUDE_ASM("asm/nonmatchings/pls2d", pls2d_fr6_mov);
