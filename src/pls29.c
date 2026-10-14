#include "common.h"
#include "plw.h"
extern void (*type02_mov_tbl__177[])();
void type02_mov_0028BCC0();
void pls29_die();
s32 Push_work();
void pls29_ers();

INCLUDE_ASM("asm/nonmatchings/pls29", pls29_set);

INCLUDE_ASM("asm/nonmatchings/pls29", ef_delshl29_set);

INCLUDE_ASM("asm/nonmatchings/pls29", pls29_move);

INCLUDE_ASM("asm/nonmatchings/pls29", type00_move_0028B280);

INCLUDE_ASM("asm/nonmatchings/pls29", type00_int_0028B300);

INCLUDE_ASM("asm/nonmatchings/pls29", type00_mov_0028B3E0);

INCLUDE_ASM("asm/nonmatchings/pls29", type01_move_0028B480);

INCLUDE_ASM("asm/nonmatchings/pls29", type01_int_0028B520);

INCLUDE_ASM("asm/nonmatchings/pls29", type01_mov_0028B610);

INCLUDE_ASM("asm/nonmatchings/pls29", ty01_m00_0028B6D0);

INCLUDE_ASM("asm/nonmatchings/pls29", ty01_m01_0028B7B0);

INCLUDE_ASM("asm/nonmatchings/pls29", ty01_m02);

INCLUDE_ASM("asm/nonmatchings/pls29", type02_move_0028B900);

INCLUDE_ASM("asm/nonmatchings/pls29", type02_int_0028B980);

INCLUDE_ASM("asm/nonmatchings/pls29", type02_target_set);

void type02_mov_0028BCC0(PLW *wk) {
    type02_mov_tbl__177[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls29", ty02_m00_0028BCE0);

INCLUDE_ASM("asm/nonmatchings/pls29", ty02_m01_0028BDC0);

INCLUDE_ASM("asm/nonmatchings/pls29", ty02_m02);

INCLUDE_ASM("asm/nonmatchings/pls29", type03_move_0028BE30);

INCLUDE_ASM("asm/nonmatchings/pls29", type03_int_0028BEB0);

INCLUDE_ASM("asm/nonmatchings/pls29", type03_mov_0028BFA0);

INCLUDE_ASM("asm/nonmatchings/pls29", type03_die);

INCLUDE_ASM("asm/nonmatchings/pls29", type03_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls29", type04_move_0028C1C0);

INCLUDE_ASM("asm/nonmatchings/pls29", type04_int_0028C240);

INCLUDE_ASM("asm/nonmatchings/pls29", type04_mov_0028C340);

INCLUDE_ASM("asm/nonmatchings/pls29", type05_move_0028C3C0);

INCLUDE_ASM("asm/nonmatchings/pls29", type05_int_0028C440);

INCLUDE_ASM("asm/nonmatchings/pls29", type05_mov_0028C580);

INCLUDE_ASM("asm/nonmatchings/pls29", type06_move_0028C600);

INCLUDE_ASM("asm/nonmatchings/pls29", type06_int_0028C680);

INCLUDE_ASM("asm/nonmatchings/pls29", type06_mov_0028C850);

INCLUDE_ASM("asm/nonmatchings/pls29", type07_move_0028C8F0);

INCLUDE_ASM("asm/nonmatchings/pls29", type07_int_0028C970);

INCLUDE_ASM("asm/nonmatchings/pls29", type07_mov_0028CA00);

INCLUDE_ASM("asm/nonmatchings/pls29", type08_move_0028CA70);

INCLUDE_ASM("asm/nonmatchings/pls29", type08_int_0028CAF0);

INCLUDE_ASM("asm/nonmatchings/pls29", type08_mov_0028CB80);

INCLUDE_ASM("asm/nonmatchings/pls29", type09_move_0028CC00);

INCLUDE_ASM("asm/nonmatchings/pls29", type0a_move_0028CCE0);

INCLUDE_ASM("asm/nonmatchings/pls29", type0a_int_0028CD60);

INCLUDE_ASM("asm/nonmatchings/pls29", type0a_mov_0028CDF0);

void pls29_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pls29_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls29", pls29_char_set);
