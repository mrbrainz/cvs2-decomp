#include "common.h"
#include "plw.h"
s32 Push_hitck();
void pshl01_00_ers();

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_set);

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_00_move);

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_00_int);

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_00_mov);

extern void (*pshl01_00_die_tbl__72[2])();
void pshl01_00_die();
void pshl01_00_die(PLW *wk) {
    pshl01_00_die_tbl__72[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_00_die0);

INCLUDE_ASM("asm/nonmatchings/pshl01", pshl01_00_die1);

void pshl01_00_ers(PLW *wk) {
    Push_hitck();
}
