#include "common.h"
#include "plw.h"
extern void (*adj_mode_move_jp__118[])();
void adj_mode_move();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/adj", display_adjust_move);

INCLUDE_ASM("asm/nonmatchings/adj", restore_display_adjust);

void adj_mode_move(void *arg0) {
    adj_mode_move_jp__118[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_000);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_001);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_002);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_003);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_004);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_005);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_006);

INCLUDE_ASM("asm/nonmatchings/adj", adj_model_007);

INCLUDE_ASM("asm/nonmatchings/adj", display_set00);

INCLUDE_ASM("asm/nonmatchings/adj", display_set01);
