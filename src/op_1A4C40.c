#include "common.h"
#include "plw.h"
extern void (*op_mode_move_jp__326[])();
void op_mode_move();
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", OptionModeMain);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_option_init_sub);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_option_00);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_option_01);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_option_02);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", option_menu_return);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", game_option_move);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", restore_game_option);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_option_03);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_option_04);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_option_05);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", shot_ok_ck);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", shot_ok_ck_no_snd);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", shot_ng_ck);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", shot_ng_ck_no_snd);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_swdata);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_snd_cur);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_snd_cur2);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_snd_cur3);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_snd_cur4);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_snd_ok);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_snd_ok2);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", cs_snd_can);

void op_mode_move(void *arg0) {
    op_mode_move_jp__326[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_dead_check);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_000);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_001);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_002);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_003);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_004_sub);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_004);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_005_sub);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_005);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_006_sub);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_006);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_007);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_model_008);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", option_set_common);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", option_set_common_sub);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", option_bg_set);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", option_set00);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_menu_set00);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_change_ck);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", yes_no_disp_yu);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", yes_no_disp_yu2);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_buff_set);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", gfDisp_yu);

INCLUDE_ASM("asm/nonmatchings/op_1A4C40", op_item_flash_sub);
