#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 water_sd_ck();
void pl_vc_stop();
void pl_trijump_sd();
void pl_suka_vc();
void pl_sting_sd();
void pl_sp1_hit_sd();
void pl_sp0_hit_sd();
void pl_sliding_sd();
void pl_shell_hit_sd();
void pl_setoff_sd();
void pl_sd_stop();
void pl_oricom_vc();
void pl_n_max_sd();
void pl_kiai_vc();
void pl_kiai_sd();
void pl_kiai_off_sd();
void pl_jdef_sd();
void pl_gd_cancel_sd();
void pl_down_vc();
void pl_dm_stop();
void pl_chou2_vc();
void pl_chou1_vc();
void pl_block_vc();
void pl_block_sd();
void pl_all_stop();
void pl_adv_vc();
void pl_counter_sd();
s32 sdStreamPauseN(s32);
void CpSnd_pause_off();

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_pause_on);

void CpSnd_pause_off(PLW *wk) {
    sdStreamPauseN(0);
}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_stream_play);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_cm_vo_Req);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_cw_vo_Req);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_pl_vo_Req);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_wk_vo_Req);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_st_vo_Req);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_sw_vo_Req);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_st_pan_Req);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_st_vol_Req);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_cm_sd_Req);

M2C_UNK sdRequestN(M2C_UNK, s32, M2C_UNK, M2C_UNK);
void CpSnd_cm_sd_Req2();
void CpSnd_cm_sd_Req2(s32 arg0, M2C_UNK arg1) {
    sdRequestN(0x11, arg0 & 0xFF, arg1, 0);
}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_na_vo_Req);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_sl_vo_Req);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_sl_vol_Req);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CreditSd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_die1_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_die2_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_dm0_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_dm1_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_punch0_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_punch1_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_punch2_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_kick0_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_kick1_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_kick2_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_blade0_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_blade1_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_blade2_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_explose_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_fire_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_elec_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_tight_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_bite_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_bone_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_down1_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_down2_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_down3_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_down4_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_fstep_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_fstepe_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_rune_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_bstep_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_bstepe_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_jump_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_land_sd);

void pl_trijump_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x31);
}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_spin_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_sake_vc);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_atemi_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_guard_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_crash_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_catch_sd);

void pl_sliding_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x30);
}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_spcom_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_oricom_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_piyo_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_piyo_stop);

void pl_kiai_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x42);
}

void pl_kiai_off_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x43);
}

void pl_kiai_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0xF);
}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_escape_vc);

void pl_suka_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0xE);
}

void pl_chou1_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x10);
}

void pl_chou2_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x11);
}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_gauge_max_sd);

void pl_oricom_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x40);
}

void pl_block_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x41);
}

void pl_adv_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x42);
}

void pl_down_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x44);
}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_speech);

void pl_setoff_sd(void *a0) {
    CpSnd_cw_vo_Req(a0, (void *)0x2A);
}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_nuke_sd);

void pl_sting_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0xC);
}

void pl_shell_hit_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x16);
}

void pl_sp0_hit_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x17);
}

void pl_sp1_hit_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x18);
}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_no_hit_sd);

void pl_gd_cancel_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x47);
}

void pl_counter_sd(PLW *wk) {

}

void pl_block_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x49);
}

void pl_jdef_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x4D);
}

void pl_n_max_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x4A);
}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_n_stock_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_k_stock_sd);

void pl_vc_stop(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x34);
}

void pl_sd_stop(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x35);
}

void pl_dm_stop(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x47);
}

void pl_all_stop(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x36);
}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_hit_tbl_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_chr_tbl_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", wk_chr_tbl_sd);

s32 water_sd_ck(void) {
    return 0;
}
