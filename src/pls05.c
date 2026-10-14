#include "common.h"
#include "plw.h"
extern void (*pls05_jmp_tbl__53[])();
void type00_move_00276410();
void pls05_ers();
void pls05_die();

INCLUDE_ASM("asm/nonmatchings/pls05", pls05_set);

INCLUDE_ASM("asm/nonmatchings/pls05", pls05_move);

void type00_move_00276410(PLW *wk) {
    pls05_jmp_tbl__53[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls05", type00_int_00276430);

extern void (*type00_mov_tbl__63[2])();
void type00_mov_002764E0();
void type00_mov_002764E0(PLW *wk) {
    type00_mov_tbl__63[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls05", ty00_m00_00276500);

INCLUDE_ASM("asm/nonmatchings/pls05", ty00_m01_00276590);

void pls05_die(PLW *wk) {
    wk->unk_004 += 1;
    pls05_ers(wk);
}

void pls05_ers(PLW *wk) {
    Push_work();
}
