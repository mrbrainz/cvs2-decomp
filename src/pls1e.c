#include "common.h"
#include "plw.h"
void pls1e_die();
s32 Push_work();
void pls1e_ers();

INCLUDE_ASM("asm/nonmatchings/pls1e", pls1e_set);

INCLUDE_ASM("asm/nonmatchings/pls1e", pls1e_move);

INCLUDE_ASM("asm/nonmatchings/pls1e", type00_move_002831F0);

INCLUDE_ASM("asm/nonmatchings/pls1e", type00_int_00283270);

INCLUDE_ASM("asm/nonmatchings/pls1e", type00_mov_00283360);

INCLUDE_ASM("asm/nonmatchings/pls1e", ty00_m00_00283440);

INCLUDE_ASM("asm/nonmatchings/pls1e", ty00_m01_002834D0);

INCLUDE_ASM("asm/nonmatchings/pls1e", ty00_m02_00283500);

INCLUDE_ASM("asm/nonmatchings/pls1e", type01_move_00283560);

INCLUDE_ASM("asm/nonmatchings/pls1e", type01_int_002835B0);

INCLUDE_ASM("asm/nonmatchings/pls1e", type01_mov_002836C0);

INCLUDE_ASM("asm/nonmatchings/pls1e", ty01_m00_00283770);

INCLUDE_ASM("asm/nonmatchings/pls1e", ty01_m01_002837A0);

INCLUDE_ASM("asm/nonmatchings/pls1e", type02_move_00283810);

INCLUDE_ASM("asm/nonmatchings/pls1e", type02_int_00283890);

INCLUDE_ASM("asm/nonmatchings/pls1e", type02_mov_00283990);

INCLUDE_ASM("asm/nonmatchings/pls1e", type03_move_00283A10);

INCLUDE_ASM("asm/nonmatchings/pls1e", type03_int_00283A90);

INCLUDE_ASM("asm/nonmatchings/pls1e", type03_mov_00283B90);

INCLUDE_ASM("asm/nonmatchings/pls1e", type04_move_00283C10);

INCLUDE_ASM("asm/nonmatchings/pls1e", type04_int_00283C80);

INCLUDE_ASM("asm/nonmatchings/pls1e", type04_mov_00283DE0);

INCLUDE_ASM("asm/nonmatchings/pls1e", type05_move);

INCLUDE_ASM("asm/nonmatchings/pls1e", type05_int);

extern void (*type05_mov_tbl__213[2])();
void type05_mov();
void type05_mov(PLW *wk) {
    type05_mov_tbl__213[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls1e", ty05_m00);

INCLUDE_ASM("asm/nonmatchings/pls1e", ty05_m01);

void pls1e_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pls1e_ers(PLW *wk) {
    Push_work();
}
