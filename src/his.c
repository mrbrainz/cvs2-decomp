#include "common.h"
#include "plw.h"
extern void (*his_mode_move_jp__144[])();
void his_mode_move();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/his", history_option_move);

void his_mode_move(void *arg0) {
    his_mode_move_jp__144[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/his", his_model_000);

INCLUDE_ASM("asm/nonmatchings/his", his_model_001);

INCLUDE_ASM("asm/nonmatchings/his", his_model_002);

INCLUDE_ASM("asm/nonmatchings/his", his_model_003);

INCLUDE_ASM("asm/nonmatchings/his", his_model_004_sub);

INCLUDE_ASM("asm/nonmatchings/his", his_model_004);

INCLUDE_ASM("asm/nonmatchings/his", his_model_005_sub);

INCLUDE_ASM("asm/nonmatchings/his", his_model_005);

INCLUDE_ASM("asm/nonmatchings/his", his_model_006);

INCLUDE_ASM("asm/nonmatchings/his", his_model_007);

INCLUDE_ASM("asm/nonmatchings/his", history_op_set00);

INCLUDE_ASM("asm/nonmatchings/his", history_op_set01);

INCLUDE_ASM("asm/nonmatchings/his", history_op_set02);
