#include "common.h"
#include "plw.h"
extern void (*pls2c_ty00_tbl__54[])();
void type00_move_0028E5D0();
void pls2c_ers();
void pls2c_die();

INCLUDE_ASM("asm/nonmatchings/pls2c", pls2c_set);

INCLUDE_ASM("asm/nonmatchings/pls2c", pls2c_move);

void type00_move_0028E5D0(PLW *wk) {
    pls2c_ty00_tbl__54[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls2c", type00_int_0028E5F0);

INCLUDE_ASM("asm/nonmatchings/pls2c", type00_mov_0028E700);

INCLUDE_ASM("asm/nonmatchings/pls2c", type01_move_0028E770);

INCLUDE_ASM("asm/nonmatchings/pls2c", type01_int_0028E790);

INCLUDE_ASM("asm/nonmatchings/pls2c", type01_mov_0028E930);

INCLUDE_ASM("asm/nonmatchings/pls2c", type02_move_0028E9D0);

INCLUDE_ASM("asm/nonmatchings/pls2c", type02_int_0028E9F0);

INCLUDE_ASM("asm/nonmatchings/pls2c", type02_mov_0028EAF0);

INCLUDE_ASM("asm/nonmatchings/pls2c", type03_move_0028EB90);

INCLUDE_ASM("asm/nonmatchings/pls2c", type03_int_0028EBB0);

INCLUDE_ASM("asm/nonmatchings/pls2c", type03_mov_0028ED00);

INCLUDE_ASM("asm/nonmatchings/pls2c", type04_move_0028EDB0);

INCLUDE_ASM("asm/nonmatchings/pls2c", type04_int_0028EDD0);

INCLUDE_ASM("asm/nonmatchings/pls2c", type04_mov_0028EEB0);

INCLUDE_ASM("asm/nonmatchings/pls2c", type05_move_0028F000);

INCLUDE_ASM("asm/nonmatchings/pls2c", type05_int_0028F020);

INCLUDE_ASM("asm/nonmatchings/pls2c", type05_mov_0028F100);

void pls2c_die(PLW *wk) {
    wk->unk_004 += 1;
    pls2c_ers(wk);
}

void pls2c_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls2c", pls2c_char_set);
