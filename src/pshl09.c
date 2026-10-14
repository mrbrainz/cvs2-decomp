#include "common.h"
#include "plw.h"
s32 Push_hitck();
void pshl09_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl09", pshl09_set);

INCLUDE_ASM("asm/nonmatchings/pshl09", pshl09_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl09", pshl09_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl09", pshl09_00_mov);

extern void (*pshl09_00_die_tbl__106[2])();
void pshl09_00_die();
void pshl09_00_die(PLW *wk) {
    pshl09_00_die_tbl__106[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl09", pshl09_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl09", pshl09_00_die1);

void pshl09_00_ers(PLW *wk) {
    Push_hitck();
}
