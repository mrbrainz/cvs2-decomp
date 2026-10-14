#include "common.h"
#include "plw.h"
s32 Push_work();
void pls00_ers();

INCLUDE_ASM("asm/nonmatchings/pls00", oricom_atck_ck);

INCLUDE_ASM("asm/nonmatchings/pls00", oricom_jatck_ck);

INCLUDE_ASM("asm/nonmatchings/pls00", pls00_set);

INCLUDE_ASM("asm/nonmatchings/pls00", free_set_00275410);

INCLUDE_ASM("asm/nonmatchings/pls00", pls00_move);

INCLUDE_ASM("asm/nonmatchings/pls00", pls00_int);

INCLUDE_ASM("asm/nonmatchings/pls00", pls00_mov);

void pls00_die();
void pls00_die(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        pls00_ers();
        return;
    }
    ef_char_move();
}

void pls00_ers(PLW *wk) {
    Push_work();
}
