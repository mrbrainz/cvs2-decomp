#include "common.h"
#include "plw.h"
void efct03_ers();
void efct03_die();

INCLUDE_ASM("asm/nonmatchings/efct03", efct03_set);

INCLUDE_ASM("asm/nonmatchings/efct03", efct03_move);

INCLUDE_ASM("asm/nonmatchings/efct03", efct03_int);

INCLUDE_ASM("asm/nonmatchings/efct03", efct03_mov);

void efct03_die(PLW *wk) {
    wk->unk_004 += 1;
    efct03_ers(wk);
}

void efct03_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct03", efct03_char_set);
