#include "common.h"
#include "plw.h"
s32 Push_hitck();
void pshl0f_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0f", pshl0f_set);

INCLUDE_ASM("asm/nonmatchings/pshl0f", pshl0f_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl0f", pshl0f_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl0f", pshl0f_00_mov);

extern void (*pshl0f_00_die_tbl__102[2])();
void pshl0f_00_die();
void pshl0f_00_die(PLW *wk) {
    pshl0f_00_die_tbl__102[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0f", pshl0f_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl0f", pshl0f_00_die1);

void pshl0f_00_ers(PLW *wk) {
    Push_hitck();
}
