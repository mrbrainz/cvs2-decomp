#include "common.h"
#include "plw.h"
#include "m2c.h"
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

void st05_move();
void st05_move(void *arg0) {
    struct { s8 p[0x3d]; s8 v; } *fa_arg0_3D;
    struct { s8 p[0x40]; s16 v; } *fa_arg0_40;
    s8 temp_a1;

    fa_arg0_40 = (void *)arg0;
    fa_arg0_3D = (void *)arg0;
    temp_a1 = fa_arg0_3D->v;
    switch (temp_a1) {                              /* irregular */
    case 0:
        fa_arg0_3D->v = (s8) (temp_a1 + 1);
        fa_arg0_40->v = 0x4B0;
        break;
    case 1:
        fa_arg0_40->v = (s16) (fa_arg0_40->v - 1);
        if (fa_arg0_40->v < 0) {
            fa_arg0_3D->v = (s8) (fa_arg0_3D->v + 1);
            cam_shake_set(4U);
        }
        /* fallthrough */
    case 2:
        break;
    }
}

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
