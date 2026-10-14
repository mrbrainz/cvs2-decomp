#include "common.h"
#include "plw.h"
s32 Push_hitck();
void pshl10_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_set);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_01_move);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_01_int);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_00_mov);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_01_mov);

extern void (*pshl10_00_die_tbl__106[2])();
void pshl10_00_die();
void pshl10_00_die(PLW *wk) {
    pshl10_00_die_tbl__106[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_00_die1);

extern void (*pshl10_01_die_tbl__123[2])();
void pshl10_01_die();
void pshl10_01_die(PLW *wk) {
    pshl10_01_die_tbl__123[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_01_die0);

INCLUDE_ASM("asm/nonmatchings/pshl10", pshl10_01_die1);

void pshl10_00_ers(PLW *wk) {
    Push_hitck();
}
