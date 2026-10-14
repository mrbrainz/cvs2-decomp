#include "common.h"
#include "plw.h"
extern void (*pls27_ty01_tbl__54[])();
void type01_move_00289AB0();
void pls27_ers();
void pls27_die();

INCLUDE_ASM("asm/nonmatchings/pls27", pls27_set);

INCLUDE_ASM("asm/nonmatchings/pls27", pls27_move);

void type01_move_00289AB0(PLW *wk) {
    pls27_ty01_tbl__54[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls27", type01_int_00289AD0);

INCLUDE_ASM("asm/nonmatchings/pls27", type01_mov_00289BE0);

INCLUDE_ASM("asm/nonmatchings/pls27", type01_die_00289C60);

INCLUDE_ASM("asm/nonmatchings/pls27", type02_move_00289CC0);

INCLUDE_ASM("asm/nonmatchings/pls27", type02_int_00289CE0);

INCLUDE_ASM("asm/nonmatchings/pls27", type02_mov_00289E10);

INCLUDE_ASM("asm/nonmatchings/pls27", type02_die);

INCLUDE_ASM("asm/nonmatchings/pls27", type03_move_00289F40);

INCLUDE_ASM("asm/nonmatchings/pls27", type03_int_00289F60);

INCLUDE_ASM("asm/nonmatchings/pls27", type03_mov_0028A0E0);

INCLUDE_ASM("asm/nonmatchings/pls27", type04_move_0028A130);

INCLUDE_ASM("asm/nonmatchings/pls27", type04_int_0028A150);

INCLUDE_ASM("asm/nonmatchings/pls27", type04_mov_0028A280);

INCLUDE_ASM("asm/nonmatchings/pls27", type05_move_0028A420);

INCLUDE_ASM("asm/nonmatchings/pls27", type05_int_0028A440);

INCLUDE_ASM("asm/nonmatchings/pls27", type05_mov_0028A550);

void pls27_die(PLW *wk) {
    wk->unk_004 += 1;
    pls27_ers(wk);
}

void pls27_ers(PLW *wk) {
    Push_work();
}
