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

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_000);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_001);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_002);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_003);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_004_sub);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_004);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_005_sub);

INCLUDE_ASM("asm/nonmatchings/ex", ex_model_005);

INCLUDE_ASM("asm/nonmatchings/ex", extra_op_set00);
