#include "common.h"
#include "plw.h"
extern void (*cs_menu_move_jp__432[])();
void cs_menu_move();
#include "m2c.h"
s32 joy_ok_ck_sub();

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", MainMenu);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_main_menu00);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_main_menu01);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_main_menu02);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_main_menu03);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_main_menu31);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_main_menu04);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_main_menu05);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_main_menu06);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_main_menu08);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_main_menu09);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", mode_enable_sub);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", mode_pad_enable_sub);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_menu_in_check);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", mode_cover_set);

s32 joy_ok_ck_sub(void) {
    return 0x10;
}

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", joy_ok_ck_each);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", joy_ok_ck);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", joy_cancel_ck_each);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", joy_cancel_ck);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", demo_exit_sub);

void cs_menu_move(void *arg0) {
    cs_menu_move_jp__432[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_menu_000);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_menu_001);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", lozenge_reset);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", lozenge_sub);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_menu_002);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_menu_003);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_menu_004);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_menu_005);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_menu_006);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", cs_menu_007);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", menu_model_set00);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", menu_model_set01);

INCLUDE_ASM("asm/nonmatchings/cs_151DB0", dc00_mes_disp);
