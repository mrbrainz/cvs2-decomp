#include "common.h"
#include "plw.h"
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

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", CpSnd_cm_sd_Req2);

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

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_trijump_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_spin_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_sake_vc);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_atemi_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_guard_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_crash_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_catch_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_sliding_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_spcom_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_oricom_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_piyo_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_piyo_stop);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_kiai_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_kiai_off_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_kiai_vc);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_escape_vc);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_suka_vc);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_chou1_vc);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_chou2_vc);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_gauge_max_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_oricom_vc);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_block_vc);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_adv_vc);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_down_vc);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_speech);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_setoff_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_nuke_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_sting_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_shell_hit_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_sp0_hit_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_sp1_hit_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_no_hit_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_gd_cancel_sd);

void pl_counter_sd(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_block_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_jdef_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_n_max_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_n_stock_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_k_stock_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_vc_stop);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_sd_stop);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_dm_stop);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_all_stop);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_hit_tbl_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", pl_chr_tbl_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", wk_chr_tbl_sd);

INCLUDE_ASM("asm/nonmatchings/pl_2BD270", water_sd_ck);
