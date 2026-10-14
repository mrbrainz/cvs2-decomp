#include "common.h"
#include "plw.h"
extern void (*type00_mov_tbl__66[])();
void type00_mov_002880B0();
void pls26_ers();
void pls26_die();

INCLUDE_ASM("asm/nonmatchings/pls26", pls26_set);

INCLUDE_ASM("asm/nonmatchings/pls26", pls26_move);

INCLUDE_ASM("asm/nonmatchings/pls26", type00_move_00287F40);

INCLUDE_ASM("asm/nonmatchings/pls26", type00_int_00287FA0);

void type00_mov_002880B0(PLW *wk) {
    type00_mov_tbl__66[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls26", ty00_m00_002880D0);

INCLUDE_ASM("asm/nonmatchings/pls26", ty00_m01_00288100);

INCLUDE_ASM("asm/nonmatchings/pls26", ty00_m02_00288180);

INCLUDE_ASM("asm/nonmatchings/pls26", type01_move_002881D0);

INCLUDE_ASM("asm/nonmatchings/pls26", type01_int_00288230);

INCLUDE_ASM("asm/nonmatchings/pls26", type01_mov_00288360);

INCLUDE_ASM("asm/nonmatchings/pls26", ty01_ofst_sub);

INCLUDE_ASM("asm/nonmatchings/pls26", type02_move_00288460);

INCLUDE_ASM("asm/nonmatchings/pls26", type02_int_002884C0);

INCLUDE_ASM("asm/nonmatchings/pls26", type02_mov_002885D0);

INCLUDE_ASM("asm/nonmatchings/pls26", ty02_m00);

INCLUDE_ASM("asm/nonmatchings/pls26", ty02_m01);

INCLUDE_ASM("asm/nonmatchings/pls26", type03_move_00288660);

INCLUDE_ASM("asm/nonmatchings/pls26", type03_int_00288680);

INCLUDE_ASM("asm/nonmatchings/pls26", type03_mov_00288790);

INCLUDE_ASM("asm/nonmatchings/pls26", type04_move_00288810);

INCLUDE_ASM("asm/nonmatchings/pls26", type04_int_00288830);

INCLUDE_ASM("asm/nonmatchings/pls26", type04_mov_00288940);

INCLUDE_ASM("asm/nonmatchings/pls26", type05_move_002889E0);

INCLUDE_ASM("asm/nonmatchings/pls26", type05_int_00288A00);

INCLUDE_ASM("asm/nonmatchings/pls26", type05_mov_00288B10);

INCLUDE_ASM("asm/nonmatchings/pls26", type06_move);

INCLUDE_ASM("asm/nonmatchings/pls26", type06_int);

INCLUDE_ASM("asm/nonmatchings/pls26", type06_mov);

INCLUDE_ASM("asm/nonmatchings/pls26", type07_move);

INCLUDE_ASM("asm/nonmatchings/pls26", type07_int);

INCLUDE_ASM("asm/nonmatchings/pls26", type07_mov);

INCLUDE_ASM("asm/nonmatchings/pls26", type08_move);

INCLUDE_ASM("asm/nonmatchings/pls26", type08_int);

INCLUDE_ASM("asm/nonmatchings/pls26", type08_mov);

INCLUDE_ASM("asm/nonmatchings/pls26", type09_move);

INCLUDE_ASM("asm/nonmatchings/pls26", type09_mov);

INCLUDE_ASM("asm/nonmatchings/pls26", type0A_move);

INCLUDE_ASM("asm/nonmatchings/pls26", type0A_int);

INCLUDE_ASM("asm/nonmatchings/pls26", type0A_mov);

INCLUDE_ASM("asm/nonmatchings/pls26", type0B_move);

INCLUDE_ASM("asm/nonmatchings/pls26", type0B_int);

INCLUDE_ASM("asm/nonmatchings/pls26", type0B_mov);

INCLUDE_ASM("asm/nonmatchings/pls26", type0C_move);

INCLUDE_ASM("asm/nonmatchings/pls26", type0C_int);

INCLUDE_ASM("asm/nonmatchings/pls26", type0C_mov);

INCLUDE_ASM("asm/nonmatchings/pls26", type0D_move);

INCLUDE_ASM("asm/nonmatchings/pls26", type0D_int);

INCLUDE_ASM("asm/nonmatchings/pls26", type0D_mov);

void pls26_die(PLW *wk) {
    wk->unk_004 += 1;
    pls26_ers(wk);
}

void pls26_ers(PLW *wk) {
    Push_work();
}
