#include "common.h"
#include "plw.h"
void pls0a_die();
s32 Push_work();
void pls0a_ers();

INCLUDE_ASM("asm/nonmatchings/pls0a", pls0a_set);

INCLUDE_ASM("asm/nonmatchings/pls0a", pls0a_move);

INCLUDE_ASM("asm/nonmatchings/pls0a", type00_move_00277450);

INCLUDE_ASM("asm/nonmatchings/pls0a", type00_int_002774D0);

INCLUDE_ASM("asm/nonmatchings/pls0a", type00_mov_00277560);

INCLUDE_ASM("asm/nonmatchings/pls0a", ty00_m00_00277580);

INCLUDE_ASM("asm/nonmatchings/pls0a", type01_move_00277630);

INCLUDE_ASM("asm/nonmatchings/pls0a", type01_int_00277680);

INCLUDE_ASM("asm/nonmatchings/pls0a", type01_mov_002777F0);

INCLUDE_ASM("asm/nonmatchings/pls0a", ty01_m00_00277810);

INCLUDE_ASM("asm/nonmatchings/pls0a", type02_move);

INCLUDE_ASM("asm/nonmatchings/pls0a", type02_int);

INCLUDE_ASM("asm/nonmatchings/pls0a", type02_mov);

void pls0a_die(PLW *wk) {
    wk->unk_002[0] = 0;
    wk->unk_004 += 1;
}

void pls0a_ers(PLW *wk) {
    Push_work();
}
