#include "common.h"
#include "plw.h"
extern void (*type00_mov_tbl__68[])();
void type00_mov();
void pls02_ers();
void pls02_die();

INCLUDE_ASM("asm/nonmatchings/pls02", pls02_set);

INCLUDE_ASM("asm/nonmatchings/pls02", pls02_move);

INCLUDE_ASM("asm/nonmatchings/pls02", type00_move);

INCLUDE_ASM("asm/nonmatchings/pls02", type00_int);

void type00_mov(PLW *wk) {
    type00_mov_tbl__68[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls02", ty00_m00);

INCLUDE_ASM("asm/nonmatchings/pls02", ty00_m01);

INCLUDE_ASM("asm/nonmatchings/pls02", ty00_m02);

INCLUDE_ASM("asm/nonmatchings/pls02", ty00_m03);

void pls02_die(PLW *wk) {
    wk->unk_004 += 1;
    pls02_ers(wk);
}

void pls02_ers(PLW *wk) {
    Push_work();
}
