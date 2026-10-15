#include "common.h"
#include "plw.h"
extern void (*ex_mode_move_jp__133[])();
void ex_mode_move();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/ex", arrow_flash_move);

INCLUDE_ASM("asm/nonmatchings/ex", arrow_flash_move2);

INCLUDE_ASM("asm/nonmatchings/ex", extra_option_move);

INCLUDE_ASM("asm/nonmatchings/ex", restore_extra_option);

INCLUDE_ASM("asm/nonmatchings/ex", restore_extra_option2);

INCLUDE_ASM("asm/nonmatchings/ex", exop_gurad_sub);

INCLUDE_ASM("asm/nonmatchings/ex", exop_gc_sub);

INCLUDE_ASM("asm/nonmatchings/ex", exop_gauge_sub);

void ex_mode_move(void *arg0) {
    ex_mode_move_jp__133[M2C_FIELD(arg0, s8 *, 0x23)]();
}

void op_dead_check(s32);
void ex_model_000();
void ex_model_000(s32 a0) {
    struct { s8 p[0x2]; s8 v; } *fa_a0_2;
    struct { s8 p[0x4]; s8 v; } *fa_a0_4;
    s8 temp_a1;

    fa_a0_4 = (void *)a0;
    fa_a0_2 = (void *)a0;
    temp_a1 = fa_a0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        fa_a0_4->v = (s8) (temp_a1 + 1);
        fa_a0_2->v = 1;
        /* fallthrough */
    case 0x1:
        op_dead_check(a0);
        break;
    case 0x63:
        Push_work();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_001);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_002);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_003);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_004_sub);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_004);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_005_sub);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_005);

INCLUDE_ASM("asm/nonmatchings/ex", extra_op_set00);
