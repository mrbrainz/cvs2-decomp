#include "common.h"
#include "plw.h"
s32 Push_work();
void pls04_ers();

INCLUDE_ASM("asm/nonmatchings/pls04", pls04_set);

INCLUDE_ASM("asm/nonmatchings/pls04", free_set_00275F70);

INCLUDE_ASM("asm/nonmatchings/pls04", pls04_move);

INCLUDE_ASM("asm/nonmatchings/pls04", pls04_int);

INCLUDE_ASM("asm/nonmatchings/pls04", pls04_mov);

void pls04_die();
void pls04_die(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        pls04_ers();
        return;
    }
    ef_char_move();
}

void pls04_ers(PLW *wk) {
    Push_work();
}
