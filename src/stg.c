#include "common.h"
#include "plw.h"
extern s8 stage_type;
extern void (*stage_wk_jmp_tbl__170[])();
void stage_wk_move();
void st0a_move();
void st06_move();
void st04_move();
void st02_move();
void st00_move();

INCLUDE_ASM("asm/nonmatchings/stg", stage_set_init);

INCLUDE_ASM("asm/nonmatchings/stg", stage_set_move);

void st00_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/stg", st01_move);

void st02_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/stg", st03_move);

void st04_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/stg", st05_move);

void st06_move(void) {

}

INCLUDE_ASM("asm/nonmatchings/stg", st07_move);

INCLUDE_ASM("asm/nonmatchings/stg", st08_move);

INCLUDE_ASM("asm/nonmatchings/stg", st09_move);

void st0a_move(void) {

}

void stage_wk_move(void) {
    stage_wk_jmp_tbl__170[stage_type]();
}

INCLUDE_ASM("asm/nonmatchings/stg", stg_tblmove_calc);

INCLUDE_ASM("asm/nonmatchings/stg", stg_tblrevs_calc);

INCLUDE_ASM("asm/nonmatchings/stg", stg_mdlmove_calc);

INCLUDE_ASM("asm/nonmatchings/stg", stg_mtnmove_calc_l);

INCLUDE_ASM("asm/nonmatchings/stg", stg_get_initpos);
