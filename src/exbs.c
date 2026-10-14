#include "common.h"
#include "plw.h"
s32 StaffrollMain();
void ending_stuf();

INCLUDE_ASM("asm/nonmatchings/exbs", EndingMainMove);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_init);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_move);

INCLUDE_ASM("asm/nonmatchings/exbs", nmnm_ending);

INCLUDE_ASM("asm/nonmatchings/exbs", nmbs_ending);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_g_ending);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_r_ending);

INCLUDE_ASM("asm/nonmatchings/exbs", second_ending);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_camera_shake);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_camera_shake_set);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_sl_vo_work_init);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_sl_vo_init);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_sl_vo_move);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_cut_sub);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move);

INCLUDE_ASM("asm/nonmatchings/exbs", end_comm00);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move01);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move02);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move03);

INCLUDE_ASM("asm/nonmatchings/exbs", uvset04);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move04);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move05);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move06);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move07);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move08);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move09);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move0a);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move0b);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move0c);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move0d);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move0e);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move0f);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move10);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move11);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move12);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move13);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move13_sub);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set_move14);

INCLUDE_ASM("asm/nonmatchings/exbs", comn_dead_ck);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_set_sub);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_set_sub2);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_set_sub3);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set00);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set01);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set03);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set04);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set05);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set06);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set07);

INCLUDE_ASM("asm/nonmatchings/exbs", bs2_set00);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set10);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set11);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set12);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set13);

INCLUDE_ASM("asm/nonmatchings/exbs", exbs_set14);

INCLUDE_ASM("asm/nonmatchings/exbs", to_staff_init);

void ending_stuf(void) {
    StaffrollMain();
}

INCLUDE_ASM("asm/nonmatchings/exbs", ending_exit);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_mes_sub);

INCLUDE_ASM("asm/nonmatchings/exbs", ending_mes_sub2);

INCLUDE_ASM("asm/nonmatchings/exbs", dm_mes_put);

INCLUDE_ASM("asm/nonmatchings/exbs", dm_mes_put00);

INCLUDE_ASM("asm/nonmatchings/exbs", dm_mes_ini);

INCLUDE_ASM("asm/nonmatchings/exbs", dm_mes_put01);

INCLUDE_ASM("asm/nonmatchings/exbs", draw_dm_mes);

INCLUDE_ASM("asm/nonmatchings/exbs", dm_mes_name_set);

INCLUDE_ASM("asm/nonmatchings/exbs", dm_mes_choi_ck);
