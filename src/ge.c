#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void ge_model_020_sub();
extern void (*gr_mode_move_jp__751[])();
void gr_edit_move();
#include "m2c.h"
s32 ex_usable_check();

INCLUDE_ASM("asm/nonmatchings/ge", spr_window_set);

INCLUDE_ASM("asm/nonmatchings/ge", GrooveEditMain);

INCLUDE_ASM("asm/nonmatchings/ge", groove_edit00);

INCLUDE_ASM("asm/nonmatchings/ge", groove_edit00_sub);

INCLUDE_ASM("asm/nonmatchings/ge", groove_edit01);

INCLUDE_ASM("asm/nonmatchings/ge", groove_edit02);

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit);

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0000);

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0001);

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0002);

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0003);

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0004);

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0005);

INCLUDE_ASM("asm/nonmatchings/ge", subsystem_check);

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0006);

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0007);

INCLUDE_ASM("asm/nonmatchings/ge", ge_window_set);

INCLUDE_ASM("asm/nonmatchings/ge", ge_warning_disp);

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0008);

INCLUDE_ASM("asm/nonmatchings/ge", mode_edit_0009);

INCLUDE_ASM("asm/nonmatchings/ge", mode_save);

INCLUDE_ASM("asm/nonmatchings/ge", mode_load);

INCLUDE_ASM("asm/nonmatchings/ge", groove_edit03);

INCLUDE_ASM("asm/nonmatchings/ge", groove_edit04);

INCLUDE_ASM("asm/nonmatchings/ge", groove_edit05);

INCLUDE_ASM("asm/nonmatchings/ge", copy_gr_sub);

INCLUDE_ASM("asm/nonmatchings/ge", copy_groove_work);

INCLUDE_ASM("asm/nonmatchings/ge", restore_gr_sub);

INCLUDE_ASM("asm/nonmatchings/ge", restore_groove_work);

INCLUDE_ASM("asm/nonmatchings/ge", restore_groove_work2);

INCLUDE_ASM("asm/nonmatchings/ge", copy_buff_to_buff);

INCLUDE_ASM("asm/nonmatchings/ge", possibility_buy_goods);

INCLUDE_ASM("asm/nonmatchings/ge", groove_money_limit_ck);

s32 ex_usable_check(s16 *arg0) {
    return *arg0 < 0xFA1;
}

void gr_edit_move(void *arg0) {
    gr_mode_move_jp__751[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_000);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_001);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_002);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_003);

INCLUDE_ASM("asm/nonmatchings/ge", ex_sel_dead_check);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_004);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_005);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_006);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_007);

INCLUDE_ASM("asm/nonmatchings/ge", edit_dead_check);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_008);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_009);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_009_sub);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_009_flash);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_010);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_011);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_012_sub);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_012);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_013_sub);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_013);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_014);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_015);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_016);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_017_sub);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_018);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_019);

INCLUDE_ASM("asm/nonmatchings/ge", ge_model_020);

void ge_model_020_sub(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F48B439;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0;
}

INCLUDE_ASM("asm/nonmatchings/ge", ge_mes_disp);

INCLUDE_ASM("asm/nonmatchings/ge", gr_menu_set00);

INCLUDE_ASM("asm/nonmatchings/ge", gr_menu_set01);

INCLUDE_ASM("asm/nonmatchings/ge", gr_menu_set02);

INCLUDE_ASM("asm/nonmatchings/ge", gr_menu_set03);

INCLUDE_ASM("asm/nonmatchings/ge", gr_menu_set04);
