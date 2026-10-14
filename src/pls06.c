#include "common.h"
#include "plw.h"
extern void (*pls06_jmp_tbl__53[])();
void type00_move_00276770();
void pls06_ers();
void pls06_die();

INCLUDE_ASM("asm/nonmatchings/pls06", pls06_set);

INCLUDE_ASM("asm/nonmatchings/pls06", pls06_move);

void type00_move_00276770(PLW *wk) {
    pls06_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls06", type00_int_00276790);

extern void (*type00_mov_tbl__63_003F0F54[2])();
void type00_mov_00276840();
void type00_mov_00276840(PLW *wk) {
    type00_mov_tbl__63_003F0F54[wk->unk_005]();
}

void ty00_m00_00276860();
void ty00_m00_00276860(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

void pls06_die(PLW *wk) {
    wk->unk_004 += 1;
    pls06_ers(wk);
}

void pls06_ers(PLW *wk) {
    Push_work();
}
