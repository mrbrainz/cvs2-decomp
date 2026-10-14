#include "common.h"
#include "plw.h"
void pshl0a_die();
s32 Push_hitck();
void pshl0a_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0a", pshl0a_set);

INCLUDE_ASM("asm/nonmatchings/pshl0a", pshl0a_move);

INCLUDE_ASM("asm/nonmatchings/pshl0a", pshl0a_int);

INCLUDE_ASM("asm/nonmatchings/pshl0a", pshl0a_mov);

void pshl0a_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pshl0a_ers(PLW *wk) {
    Push_hitck();
}
