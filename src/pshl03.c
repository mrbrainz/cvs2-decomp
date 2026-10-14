#include "common.h"
#include "plw.h"
s32 Push_hitck();
void pshl03_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_00_set);

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_01_mov);

extern void (*pshl03_00_die_tbl__122[2])();
void pshl03_00_die();
void pshl03_00_die(PLW *wk) {
    pshl03_00_die_tbl__122[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl03", pshl03_00_die1);

void pshl03_00_ers(PLW *wk) {
    Push_hitck();
}
