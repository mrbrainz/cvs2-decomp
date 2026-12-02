#include "common.h"
#include "plw.h"
#include "m2c.h"
static s32 water_sd_ck();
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

M2C_UNK sdPortSoundOffN(M2C_UNK);
M2C_UNK sdStageVoiceOffN();
void CpSnd_pause_on();
void CpSnd_pause_on(PLW *wk) {
    sdPortSoundOffN(1);
    sdPortSoundOffN(3);
    sdPortSoundOffN(4);
    sdStageVoiceOffN();
    sdStreamPauseN(1);
}

void CpSnd_pause_off(PLW *wk) {
    sdStreamPauseN(0);
}

extern CS_OPTION_WORK CS_Option_Work;
M2C_UNK sdStreamStartN();
void CpSnd_stream_play();
void CpSnd_stream_play(s32 arg0) {
    if (CS_Option_Work.unk_00[0xB] != 0) {
        sdStreamStartN();
    }
}

M2C_UNK sdRequestN(M2C_UNK, s32, M2C_UNK, M2C_UNK);
s32 get_2d_pan();
s32 CpSnd_cm_vo_Req();
s32 CpSnd_cm_vo_Req(arg0, arg1)
PLW *arg0;
s32 arg1;
{
    s32 temp_v0;

    if (CS_Option_Work.unk_00[0xC] != 0) {
        temp_v0 = get_2d_pan(arg0);
        sdRequestN(0x11, arg1 & 0xFF, ((temp_v0 & 0xFFFF) / 24) & 0xF, (s32) arg0->slot);
    }
}

s32 CpSnd_cw_vo_Req();
s32 CpSnd_cw_vo_Req(arg0, arg1)
PLW *arg0;
s32 arg1;
{
    s32 temp_v0;

    if (CS_Option_Work.unk_00[0xC] != 0) {
        temp_v0 = get_2d_pan(arg0);
        sdRequestN(0x11, arg1 & 0xFF, ((temp_v0 & 0xFFFF) / 24) & 0xF, (s32) arg0->pl_slot);
    }
}

void CpSnd_pl_vo_Req();
void CpSnd_pl_vo_Req();
void CpSnd_pl_vo_Req(wk, arg1)
PLW *wk;
u8 arg1;
{
    s32 pan;
    s32 ch;
    s32 st;

    if (CS_Option_Work.unk_00[0xC] != 0) {
        st = wk->slot;
        ch = (st != 0 && player_work->char_id == wk->char_id) ? 3 : (s8)st + 3;
        pan = get_2d_pan(wk);
        pan = (pan & 0xFFFF) / 24;
        if (wk->char_id == CHAR_SAG && (arg1 & 0x3F) == 0x1E) {
            arg1 = 10;
        }
        if (wk->char_id == CHAR_RUG && (arg1 & 0x3F) == 0x1A) {
            arg1 = 10;
        }
        if (wk->char_id == CHAR_GOD && (arg1 & 0x3F) == 0x1A) {
            arg1 = 10;
        }
        sdRequestN(wk->slot + 3 + ch * 0x10, arg1 & 0xFF, pan & 0xF, wk->slot);
    }
}

void CpSnd_wk_vo_Req(PLW *wk, s32 arg1);
void CpSnd_wk_vo_Req(PLW *wk, s32 arg1) {
    s32 pan;
    s8 no;
    s32 ch;

    if (CS_Option_Work.unk_00[0xC] != 0) {
        pan = get_2d_pan(wk);
        no = wk->pl_slot;
        pan = (pan & 0xFFFF) / 24;
        ch = no + 3;
        sdRequestN(ch + (ch * 0x10), arg1 & 0xFF, pan & 0xF, no);
    }
}

void CpSnd_st_vo_Req();
void CpSnd_st_vo_Req(PLW *wk) {
    if (CS_Option_Work.unk_00[0xC] != 0) {
        sdRequestN(0x22, (s32) wk & 0xFF, 0, 0);
    }
}

s32 get_2d_pan2();
void CpSnd_sw_vo_Req(PLW *wk, s32 arg1);
void CpSnd_sw_vo_Req(PLW *wk, s32 arg1) {
    s32 temp_v0;

    if (CS_Option_Work.unk_00[0xC] != 0) {
        temp_v0 = get_2d_pan2();
        sdRequestN(0x22, arg1 & 0xFF, ((temp_v0 & 0xFFFF) / 24) & 0xF, 0);
    }
}

M2C_UNK sdPanSetN(M2C_UNK, s32, s32, s32);
void CpSnd_st_pan_Req(PLW *wk, s32 arg1, s32 arg2);
void CpSnd_st_pan_Req(PLW *wk, s32 arg1, s32 arg2) {
    if (CS_Option_Work.unk_00[0xC] != 0) {
        sdPanSetN(0x22, arg1 & 0xFF, arg2, 0);
    }
}

M2C_UNK sdVolumeSet2N();
void CpSnd_st_vol_Req(PLW *wk, s32 arg1, s32 arg2);
void CpSnd_st_vol_Req(PLW *wk, s32 arg1, s32 arg2) {
    if (CS_Option_Work.unk_00[0xC] != 0) {
        sdVolumeSet2N(0x22, arg1 & 0xFF, arg2);
    }
}

void CpSnd_cm_sd_Req();
void CpSnd_cm_sd_Req(s32 arg0, s32 arg1) {
    if (CS_Option_Work.unk_00[0xC] != 0) {
        sdRequestN(0x11, arg0 & 0xFF, arg1, 0);
    }
}

void CpSnd_cm_sd_Req2();
void CpSnd_cm_sd_Req2(s32 arg0, M2C_UNK arg1) {
    sdRequestN(0x11, arg0 & 0xFF, arg1, 0);
}

void CpSnd_na_vo_Req();
void CpSnd_na_vo_Req(s32 no, s32 kind) {
    if (CS_Option_Work.unk_00[0xC] != 0) {
        sdRequestN(0x11, no & 0xFF, kind, 0);
    }
}

void CpSnd_sl_vo_Req();
void CpSnd_sl_vo_Req(s32 arg0, s32 arg1, s32 arg2) {
    if (CS_Option_Work.unk_00[0xC] != 0) {
        sdRequestN(0x33, arg0 & 0xFF, arg1, 0);
    }
}

M2C_UNK sdVolumeSet2N(M2C_UNK, s32, M2C_UNK);
void CpSnd_sl_vol_Req();
void CpSnd_sl_vol_Req(s32 arg0, M2C_UNK arg1) {
    if (CS_Option_Work.unk_00[0xC] != 0) {
        sdVolumeSet2N(0x33, arg0 & 0xFF, arg1);
    }
}

void CreditSd();
void CreditSd(PLW *wk) {
    u32 temp_s0;

    if (CS_Option_Work.unk_00[0xC] != 0) {
        if (wk == 0) {
            CpSnd_cm_sd_Req(0x9F, 8);
            return;
        }
        temp_s0 = Rnd() % 3U;
        CpSnd_cm_sd_Req(0x92, 8);
        CpSnd_na_vo_Req((temp_s0 + 0x7D) & 0xFF, 8);
    }
}

void pl_die1_sd();
void pl_die1_sd(PLW *wk) {
    if (wk->ko_state == 0) {
        pl_all_stop();
        wk->ko_state = 1;
    }
}

void pl_die2_sd();
void pl_die2_sd(PLW *wk) {
    if (wk->ko_state == 0) {
        pl_all_stop();
        wk->ko_state = 1;
    }
}

void pl_dm0_sd();
void pl_dm0_sd(PLW *wk) {
    pl_all_stop();
    if ((wk->vital >= 0) && !(Rnd() & 3)) {
        CpSnd_pl_vo_Req(wk, ((Rnd() & 1) + 1) & 0xFF);
    }
}

extern ATKBOX *hit_keeper[2];
extern u8 damage_level_tbl__198[];
void pl_dm1_sd();
void pl_dm1_sd(PLW *wk) {
    ATKBOX *temp_s1;
    s8 temp_a0;
    s8 temp_a0_2;

    temp_s1 = hit_keeper[wk->slot];
    pl_all_stop();
    temp_a0 = temp_s1->unk_0F;
    if ((temp_a0 >= 0) && (wk->vital >= 0)) {
        temp_a0_2 = *((u8 *)damage_level_tbl__198 + temp_a0);
        switch (temp_a0_2) {                        /* irregular */
        case 0:
            if (!(Rnd() & 3)) {
                CpSnd_pl_vo_Req(wk, ((Rnd() & 1) + 1) & 0xFF);
                return;
            }
            break;
        case 1:
            if (!(Rnd() & 3)) {
                CpSnd_pl_vo_Req(wk, ((Rnd() & 1) + 2) & 0xFF);
                return;
            }
            break;
        case 2:
            if (!(Rnd() & 1)) {
                CpSnd_pl_vo_Req(wk, ((Rnd() & 1) + 2) & 0xFF);
            }
            break;
        }
    }
}


M2C_UNK CpSnd_cm_vo_Req(s32, M2C_UNK);

void pl_punch0_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 0);
}


M2C_UNK CpSnd_cm_vo_Req(s32, M2C_UNK);

void pl_punch1_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 1);
}


M2C_UNK CpSnd_cm_vo_Req(s32, M2C_UNK);

void pl_punch2_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 2);
}

 CpSnd_cm_vo_Req();

void pl_kick0_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 4);
}

 CpSnd_cm_vo_Req();

void pl_kick1_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 5);
}

 CpSnd_cm_vo_Req();

void pl_kick2_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 6);
}

void pl_blade0_sd();
void pl_blade0_sd(PLW *wk) {
    pl_all_stop();
    if ((u8) wk->opp->unk_196[0] != 0) {
        CpSnd_cm_vo_Req(wk, 8);
        return;
    }
    CpSnd_cm_vo_Req(wk, 0);
}

void pl_blade1_sd();
void pl_blade1_sd(PLW *wk) {
    pl_all_stop();
    if ((u8) wk->opp->unk_196[0] != 0) {
        CpSnd_cm_vo_Req(wk, 9);
        return;
    }
    CpSnd_cm_vo_Req(wk, 1);
}

void pl_blade2_sd();
void pl_blade2_sd(PLW *wk) {
    pl_all_stop();
    if ((u8) wk->opp->unk_196[0] != 0) {
        CpSnd_cm_vo_Req(wk, 0xA);
        return;
    }
    CpSnd_cm_vo_Req(wk, 2);
}

void pl_explose_sd();
void pl_explose_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 0x10);
}

void pl_fire_sd();
void pl_fire_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 0x11);
}

void pl_elec_sd();
void pl_elec_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 0x12);
}

void pl_tight_sd();
void pl_tight_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 0x13);
}

void pl_bite_sd();
void pl_bite_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 0x14);
}

void pl_bone_sd();
void pl_bone_sd(s32 arg0) {
    pl_all_stop();
    CpSnd_cm_vo_Req(arg0, 0x15);
}

void pl_down1_sd();
void pl_down1_sd(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x32);
    if (water_sd_ck(arg0) != 0) {
        CpSnd_cm_vo_Req(arg0, (void *)0xFF);
    }
}

void pl_down2_sd();
void pl_down2_sd(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x33);
    if (water_sd_ck(arg0) != 0) {
        CpSnd_cm_vo_Req(arg0, (void *)0xFF);
    }
}

void pl_down3_sd();
void pl_down3_sd(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x34);
    if (water_sd_ck(arg0) != 0) {
        CpSnd_cm_vo_Req(arg0, (void *)0xFF);
    }
}

void pl_down4_sd();
void pl_down4_sd(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x35);
    if (water_sd_ck(arg0) != 0) {
        CpSnd_cm_vo_Req(arg0, (void *)0xFF);
    }
}

void pl_fstep_sd();
void pl_fstep_sd(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x3E);
    if (water_sd_ck(arg0) != 0) {
        CpSnd_cm_vo_Req(arg0, (void *)0xFF);
    }
}

void pl_fstepe_sd();
void pl_fstepe_sd(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x36);
    if (water_sd_ck(arg0) != 0) {
        CpSnd_cm_vo_Req(arg0, (void *)0xFF);
    }
}

void pl_rune_sd();
void pl_rune_sd(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x4B);
    if (water_sd_ck(arg0) != 0) {
        CpSnd_cm_vo_Req(arg0, (void *)0xFF);
    }
}

void pl_bstep_sd();
void pl_bstep_sd(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x3F);
    if (water_sd_ck(arg0) != 0) {
        CpSnd_cm_vo_Req(arg0, (void *)0xFF);
    }
}

void pl_bstepe_sd();
void pl_bstepe_sd(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x37);
    if (water_sd_ck(arg0) != 0) {
        CpSnd_cm_vo_Req(arg0, (void *)0xFF);
    }
}

extern u8 Cos_Player_tbl[];
s32 pl_jump_sd(PLW *arg0);
s32 pl_jump_sd(PLW *arg0) {
    s32 var_v0;

    if (*((u8 *)Cos_Player_tbl + arg0->char_id) != 0) {
        CpSnd_cm_vo_Req(arg0, (u8)((arg0->jump_type == 1) ? 0x3C : 0x3A));
    } else {
        CpSnd_cm_vo_Req(arg0, (u8)((arg0->jump_type == 1) ? 0x3D : 0x3B));
    }
    var_v0 = water_sd_ck(arg0);
    if (var_v0 != 0) {
        var_v0 = CpSnd_cm_vo_Req(arg0, 0xFF);
    }
    return var_v0;
}

s32 pl_land_sd();
s32 pl_land_sd(PLW *arg0) {
    s32 var_v0;
    s32 var_v0_2;

    if (arg0->jump_type == 1) {
        var_v0_2 = 0x41;
    } else {
        var_v0_2 = 0x40;
    }
    CpSnd_cm_vo_Req(arg0, var_v0_2 & 0xFF);
    var_v0 = water_sd_ck(arg0);
    if (var_v0 != 0) {
        var_v0 = CpSnd_cm_vo_Req(arg0, 0xFF);
    }
    return var_v0;
}

void pl_trijump_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x31);
}

extern u8 Cos_Player_tbl[];
void pl_spin_sd(PLW *wk);
void pl_spin_sd(PLW *wk) { CpSnd_cm_vo_Req(wk, (Cos_Player_tbl[wk->char_id] != 0 ? 0x38 : 0x39)&0xff); }

void pl_sake_vc();
void pl_sake_vc(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x21);
    CpSnd_pl_vo_Req(arg0, (void *)0x45);
}

void pl_atemi_sd();
void pl_atemi_sd(PLW *wk) {
    CpSnd_cm_vo_Req(wk, (void *)0x4C);
    CpSnd_pl_vo_Req(wk->opp, (void *)0x36);
}

void pl_guard_sd(PLW *wk);
void pl_guard_sd(PLW *wk) {
    PLW *em;
    ATKBOX *hk;
    s32 v;
    s8 no;
    s8 eno;

    em = wk->opp;
    hk = hit_keeper[wk->slot];
    pl_all_stop();
    no = wk->char_id;
    if (!((no != 0x1E) && ((u32)(no - 0x23) >1U) && ((u32)(no - 0x2A) >1U) && (no != 0x2F))) {
        eno = em->char_id;
        if ((eno == 8) && ((u8)em->unk_196[0] != 0) && (hk->unk_0F >= 6) && (hk->unk_0F < 9)) {
            if ((wk->guard_bar - 0x10) < 0) {
                v = 0x2D;
            } else {
                v = 0x2C;
            }
            CpSnd_cm_vo_Req(wk, v & 0xFF);
            if (Rnd() & 1) {
                CpSnd_pl_vo_Req(wk, 0x32);
            } else {
                CpSnd_pl_vo_Req(wk, 0x33);
            }
        } else {
            if (!(((hk->unk_0F < 6) || (hk->unk_0F > 8)) && (hk->unk_0F != 0x15))) {
                if (eno != 8) {
                    if (Rnd() & 1) {
                        CpSnd_pl_vo_Req(wk, 0x32);
                    } else {
                        CpSnd_pl_vo_Req(wk, 0x33);
                    }
                }
            }
        }
    }
    no = wk->char_id;
    if ((no == 8) && ((u8)wk->unk_196[0] != 0)) {
        if ((wk->guard_bar - 0x10) < 0) {
            v = 0x2F;
        } else {
            v = 0x2E;
        }
        CpSnd_cm_vo_Req(wk, v & 0xFF);
    } else if (((no == 0x2B) || (no == 0x1E)) && (hk->unk_0F == 0x15)) {
        if ((wk->guard_bar - 0x10) < 0) {
            v = 0x2F;
        } else {
            v = 0x2E;
        }
        CpSnd_cm_vo_Req(wk, v & 0xFF);
    } else {
        if ((wk->guard_bar - 0x10) < 0) {
            v = 0x2D;
        } else {
            v = 0x2C;
        }
        CpSnd_cm_vo_Req(wk, v & 0xFF);
    }
}

void pl_crash_sd();
void pl_crash_sd(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x44);
    CpSnd_pl_vo_Req(arg0, (void *)5);
}

void pl_piyo_stop(PLW *);
s32 pl_catch_sd();
s32 pl_catch_sd(PLW *arg0) {
    pl_piyo_stop(arg0->opp);
    pl_all_stop(arg0->opp);
    return CpSnd_cm_vo_Req(arg0, 0x2B);
}

void pl_sliding_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x30);
}

void pl_spcom_sd(PLW *wk);
void pl_spcom_sd(PLW *wk) {
    s32 temp_v0;
    u32 pan;
    s32 temp_a1;
    s8 temp_v1;
    s32 sd;

    temp_v0 = get_2d_pan();
    pan = (u16)temp_v0;
    temp_v1 = wk->groove;
    temp_a1 = (s32)pan / 24;

    switch (temp_v1) {
    case 0:
    case 1:
    case 2:
        sd = 0x60;
        break;
    case 3:
    case 4:
    case 5:
        sd = 0x61;
        break;
    default:
        return;
    }
    CpSnd_cm_sd_Req((u8)sd, temp_a1 & 0xF);
}

void pl_oricom_sd(PLW *wk);
void pl_oricom_sd(PLW *wk) {
    s32 temp_v0;

    temp_v0 = get_2d_pan();
    CpSnd_cm_sd_Req(0x62, ((temp_v0 & 0xFFFF) / 24) & 0xF);
}

void pl_piyo_sd();
void pl_piyo_sd(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->groove;
    switch (temp_v1) {
    case -1:
    case 0:
    case 1:
    case 2:
        CpSnd_cm_vo_Req(wk, 0x45);
        return;
    case 3:
    case 4:
    case 5:
        CpSnd_cm_vo_Req(wk, 0x46);
        /* fallthrough */
    default:
        return;
    }
}

void pl_piyo_stop(PLW *arg0) {
    s8 temp_a1 = arg0->groove;
    if (temp_a1 == -1) {
        goto doit;
    }
    switch (temp_a1) {
    case 0:
    case 1:
    case 2:
    doit:
        CpSnd_cm_vo_Req(arg0, (void *)0x4F);
        break;
    }
}

void pl_kiai_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x42);
}

void pl_kiai_off_sd(void *a0) {
    CpSnd_cm_vo_Req(a0, (void *)0x43);
}

void pl_kiai_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0xF);
}

void pl_escape_vc();
void pl_escape_vc(PLW *wk) {
    CpSnd_pl_vo_Req(wk, ((Rnd() & 1) + 6) & 0xFF);
    CpSnd_cm_vo_Req(wk, 0x3F);
    if (water_sd_ck(wk) != 0) {
        CpSnd_cm_vo_Req(wk, 0xFF);
    }
}

void pl_suka_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0xE);
}

void pl_chou1_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x10);
}

void pl_chou2_vc(void *a0) {
    CpSnd_pl_vo_Req(a0, (void *)0x11);
}

void pl_gauge_max_sd(s32 arg0);
void pl_gauge_max_sd(s32 arg0) {
    s32 temp_a1_2;
    s32 temp_v0;
    s8 temp_a1;
    s8 temp_v1;

    temp_a1 = Sys->unk_030;
    if (temp_a1 != 0x40) {
        temp_v0 = get_2d_pan(arg0);
        temp_v1 = M2C_FIELD(arg0, s8 *, 0x1E9);
        temp_a1_2 = (temp_v0 & 0xFFFF) / 24;
        switch (temp_v1) {
        case -1:
        case 0:
        case 1:
        case 2:
            CpSnd_cm_sd_Req((M2C_FIELD(arg0, s8 *, 0x548) + 0x70) & 0xFF, 0);
            return;
        case 3:
        case 4:
        case 5:
            CpSnd_cm_sd_Req((M2C_FIELD(arg0, s8 *, 0x548) + 0x72) & 0xFF, temp_a1_2 & 0xF);
            break;
        }
    } else {
    }
}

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

extern u8 Player_words[];
s32 pl_speech(PLW *arg0, s32 arg1);
s32 pl_speech(PLW *arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s1;
    s32 v;

    temp_s0 = arg1 * 4;
    temp_s1 = ((s32 *)Player_words)[arg0->char_id];
    v = *(u16 *)(temp_s1 + temp_s0);
    if ((s16) v == -1) {
        return 0;
    }
    v = (u8) (s8) v;
    if ((s8) v == -1) {
        return 0;
    }
    CpSnd_pl_vo_Req(arg0, v);
    return *(u16 *)(temp_s0 + temp_s1 + 2);
}

void pl_setoff_sd(void *a0) {
    CpSnd_cw_vo_Req(a0, (void *)0x2A);
}

void pl_nuke_sd();
void pl_nuke_sd(void *arg0) {
    CpSnd_cm_vo_Req(arg0, (void *)0x29);
    CpSnd_pl_vo_Req(arg0, (void *)5);
    CpSnd_pl_vo_Req(M2C_FIELD(arg0, void **, 0x3B0), (void *)5);
}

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

void pl_no_hit_sd();
void pl_no_hit_sd(void *arg0) {
    CpSnd_pl_vo_Req(arg0, (void *)0x36);
    CpSnd_cm_vo_Req(arg0, (void *)0x19);
}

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

void pl_n_stock_sd(PLW *wk);
void pl_n_stock_sd(PLW *wk) {
    s32 pan;
    s32 sound;

    pan = (u16)get_2d_pan();
    sound = wk->slot + 0x74;
    pan = (pan / 24) & 0xF;
    CpSnd_cm_sd_Req(sound & 0xFF, pan);
}


void pl_k_stock_sd(PLW *wk) {
    s32 temp_v0;

    CpSnd_cm_sd_Req((wk->slot + 0x76) & 0xFF, ((((get_2d_pan()) & 0xFFFF) / 24)) & 0xF);
}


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

extern void (*hit_sd_tbl__730[])();
void pl_hit_tbl_sd(PLW *wk, s8 no);
void pl_hit_tbl_sd(PLW *wk, s8 no) {
    s32 temp_a1 = no;
    if (temp_a1 != -1) {
        hit_sd_tbl__730[temp_a1](wk, temp_a1);
    }
}

void pl_chr_tbl_sd(PLW *wk, u16 code);
void pl_chr_tbl_sd(PLW *wk, u16 code) {
    s32 c = code & 0xFFFF;
    s32 t = c & 0xF000;
    s32 v;

    if (t == 0x1000) {
        if ((wk->char_id == CHAR_BAL) && (((u8)c == 0x26) || ((u32)((u8)c - 0x27) < 2U))) {
            if ((u8)wk->unk_196[0] == 0) {
                CpSnd_cm_vo_Req(wk, ((u8)c - 6) & 0xFF);
            } else {
                CpSnd_cm_vo_Req(wk, (u8)c & 0xFF);
            }
        } else {
            CpSnd_cm_vo_Req(wk, c & 0xFF);
        }
        v = c & 0xF00;
        if (v == 0x100) {
            if (!(Rnd() & 3)) {
                CpSnd_pl_vo_Req(wk, ((Rnd() & 1) + 8) & 0xFF);
            }
        } else if (v == 0x200) {
            if (!(Rnd() & 3)) {
                CpSnd_pl_vo_Req(wk, ((Rnd() & 1) + 9) & 0xFF);
            }
        } else if (v == 0x300) {
            if (!(Rnd() & 1)) {
                CpSnd_pl_vo_Req(wk, ((Rnd() & 1) + 9) & 0xFF);
            }
        }
    } else if (t == 0x3000) {
        CpSnd_pl_vo_Req(wk, c & 0xFF);
    } else if (t == 0xF000) {
        pl_speech(wk, c & 0xFF);
    }
}

void CpSnd_wk_vo_Req(PLW *wk, s32 arg1);
void wk_chr_tbl_sd(s32 a0, u16 a1);
void wk_chr_tbl_sd(s32 a0, u16 a1) {
    s32 temp_a2;

    temp_a2 = a1 & 0xF000;
    if (temp_a2 == 0x1000) {
        CpSnd_cw_vo_Req(a0, a1 & 0xFF, temp_a2);
    } else if (temp_a2 == 0x3000) {
        CpSnd_wk_vo_Req((PLW *) a0, a1 & 0xFF);
    }
}

static s32 water_sd_ck(void) {
    return 0;
}
