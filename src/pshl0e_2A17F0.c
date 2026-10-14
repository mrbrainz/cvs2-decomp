#include "common.h"
#include "plw.h"
s32 Push_hitck();
void pshl0e_001_ers();

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_01_set);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_esj_set);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_001_move);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_esj_move);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_001_int);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_esj_int);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_001_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_esj_mov);

extern void (*pshl0e_001_die_tbl__124[2])();
void pshl0e_001_die();
void pshl0e_001_die(PLW *wk) {
    pshl0e_001_die_tbl__124[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_001_die0);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A17F0", pshl0e_001_die1);

void pshl0e_001_ers(PLW *wk) {
    Push_hitck();
}
