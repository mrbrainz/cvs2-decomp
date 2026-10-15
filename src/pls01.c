#include "common.h"
#include "plw.h"
void pls01_ers();
void pls01_die();

void free_set_00275780(s32, s32);
void pls01_set();
void pls01_set(PLW *arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 & 0xFF;
    switch (temp_a1) {                              /* irregular */
    case 0:
        free_set_00275780((s32) arg0, 0);
        break;
    case 1:
        free_set_00275780((s32) arg0, 2);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls01", free_set_00275780);

INCLUDE_ASM("asm/nonmatchings/pls01", pls01_move);

INCLUDE_ASM("asm/nonmatchings/pls01", pls01_int);

void pls01_mov();
void pls01_mov(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
        return;
    }
    if ((temp_a2->unk_004 != 1) || (temp_a2->unk_005 != 0) || (temp_a1 = temp_a2->unk_006, (temp_a1 != 7))) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
        return;
    }
    ef_char_move();
}

void pls01_die(PLW *wk) {
    wk->unk_004 += 1;
    pls01_ers(wk);
}

void pls01_ers(PLW *wk) {
    Push_work();
}
