#include "common.h"
#include "plw.h"
void pls17_ers();
void pls17_die();

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_set);

INCLUDE_ASM("asm/nonmatchings/pls17", efct_set_0027DE20);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_int);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_mov);

INCLUDE_ASM("asm/nonmatchings/pls17", efct_set2);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move2);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_int2);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_mov2);

INCLUDE_ASM("asm/nonmatchings/pls17", free_set2_0027E340);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move3);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_int3);

INCLUDE_ASM("asm/nonmatchings/pls17", free_set3);

INCLUDE_ASM("asm/nonmatchings/pls17", efct_set3);

INCLUDE_ASM("asm/nonmatchings/pls17", free_set4);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move4);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_int4);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_mov4);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_mv40);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_mv41);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_mv42);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move5);

void pls17_die(PLW *wk) {
    wk->unk_004 += 1;
    pls17_ers(wk);
}

void pls17_ers(PLW *wk) {
    Push_work();
}
