#include "common.h"
#include "plw.h"
extern void (*bt_mode_move_jp__156[])();
static void bt_mode_move();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/bt", button_config_move);

INCLUDE_ASM("asm/nonmatchings/bt", button_conf_input_check);

INCLUDE_ASM("asm/nonmatchings/bt", button_conf_pad_check);

INCLUDE_ASM("asm/nonmatchings/bt", restore_button_config);

static void bt_mode_move(void *arg0) {
    bt_mode_move_jp__156[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/bt", bt_model_000);

INCLUDE_ASM("asm/nonmatchings/bt", bt_model_001);

INCLUDE_ASM("asm/nonmatchings/bt", bt_model_002);

INCLUDE_ASM("asm/nonmatchings/bt", bt_model_003);

INCLUDE_ASM("asm/nonmatchings/bt", bt_model_004);

INCLUDE_ASM("asm/nonmatchings/bt", button_set00);
