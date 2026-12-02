#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pl20_ratex_sub();
void pl20_win0();
extern void (*pl20_sp0_tbl__412[])();
void pl20_sp0();
void pl20_nage0();
static void smoke_sub();
void pl20_init();
void em20_special();

void pl20_init(PLW *wk) {

}

extern void (*pl20_win_tbl__42[])();
void pl20_win();
void pl20_win(PLW *wk) {
    pl20_win_tbl__42[wk->step]();
}

void pl20_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl20_win1();
void pl20_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_003900E0[];
void pl20_win2();
void pl20_win2(PLW *wk) {
    wk->step += 1;
    wk->timer = 0x1E;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_003900E0 + wk->win_pose) + 0x2C);
}

M2C_UNK pl20_eff_set();
void pl20_win3(PLW *wk);
void pl20_win3(PLW *wk) {
    s16 temp_v0;
    s16 temp_v0_2;

    if ((s8) wk->frm_flags < 0) {
        temp_v0 = wk->timer;
        if (temp_v0 != 0) {
            temp_v0_2 = temp_v0 - 1;
            wk->timer = temp_v0_2;
            if ((s16) temp_v0_2 == 0) {
                score_wait_set(wk);
            }
        }
    } else if (wk->frm_03 == 9) {
        wk->frm_03 = 0;
        pl20_eff_set(wk, 0, 0);
        pl20_eff_set(wk, 1, 0);
    }
    pl_char_move(wk);
}

extern void (*pl20_appear_tbl__75[2])();
void pl20_appear();
void pl20_appear(PLW *wk) {
    pl20_appear_tbl__75[wk->step]();
}

void pl20_appear0();
void pl20_appear0(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if (wk->slot == Sys->unk_03B[0xD6]) {
            pl_to_normal();
            return;
        }
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
    }
}

void pl20_appear1();
void pl20_appear1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl20_jatck_tbl__100[2])();
extern void (*pl20_nk_tbl__97[2])();
extern void (*pl20_np_tbl__96[2])();
extern void (*pl20_sk_tbl__99[2])();
extern void (*pl20_sp_tbl__98[2])();
void pl20_atck();
void pl20_atck(PLW *wk) {
    u8 temp_v1;

    temp_v1 = (u8) wk->unk_1F8[0];
    if (temp_v1 == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl20_np_tbl__96[wk->step]();
            return;
        }
        pl20_nk_tbl__97[wk->step]();
        return;
    }
    if (temp_v1 == 1) {
        wk->crouch = 1;
        if ((u8) wk->is_kick == 0) {
            pl20_sp_tbl__98[wk->step]();
            return;
        }
        pl20_sk_tbl__99[wk->step]();
        return;
    }
    pl20_jatck_tbl__100[wk->step]();
}

void pl20_nml_p00();
void pl20_nml_p00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v0;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v0 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v0) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x20) {
            var_a1 = 0;
        } else {
            var_a1 = 1;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 2;
        } else {
            var_a1 = 3;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x3A) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl20_nml_k00();
void pl20_nml_k00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v1;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v1 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 8;
        } else {
            var_a1 = 9;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl20_sit_p00();
void pl20_sit_p00(PLW *wk) {
    u8 temp_a1;

    wk->step += 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {                              /* irregular */
    case 0:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_LP);
        break;
    case 1:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_MP);
        break;
    case 2:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HP);
        break;
    }
}

void pl20_sit_k00();
void pl20_sit_k00(PLW *wk) {
    u8 temp_a1;

    wk->step += 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {                              /* irregular */
    case 0:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_LK);
        break;
    case 1:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_MK);
        break;
    case 2:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

void pl20_jatck_set(PLW *wk);
void pl20_jatck_set(PLW *wk) {
    wk->step = 3;
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            switch (wk->strength) {
            case 0:
                pl_atck_nml(wk, NML_ANIM_NJUMP_LP);
                break;
            case 1:
                pl_atck_nml(wk, NML_ANIM_NJUMP_MP);
                break;
            case 2:
                wk->unk_1F8[0] = 2;
                wk->routine_0 = 1;
                wk->routine_1 = 0;
                wk->routine_2 = 5;
                wk->step = 0;
                pl_atck_nml(wk, NML_ANIM_NJUMP_HP);
                break;
            }
        } else {
            switch (wk->strength) {
            case 0:
                pl_atck_nml(wk, NML_ANIM_NJUMP_LK);
                break;
            case 1:
                pl_atck_nml(wk, NML_ANIM_NJUMP_MK);
                break;
            case 2:
                pl_atck_nml(wk, NML_ANIM_NJUMP_HK);
                break;
            }
        }
    } else if ((u8) wk->is_kick == 0) {
        switch (wk->strength) {
        case 0:
            pl_atck_nml(wk, NML_ANIM_DJUMP_LP);
            break;
        case 1:
            pl_atck_nml(wk, NML_ANIM_DJUMP_MP);
            break;
        case 2:
            pl_atck_nml(wk, NML_ANIM_DJUMP_HP);
            break;
        }
    } else {
        switch (wk->strength) {
        case 0:
            pl_atck_nml(wk, NML_ANIM_DJUMP_LK);
            break;
        case 1:
            pl_atck_nml(wk, NML_ANIM_DJUMP_MK);
            break;
        case 2:
            pl_atck_nml(wk, NML_ANIM_DJUMP_HK);
            break;
        }
    }
}

void pl20_jatck00(PLW *wk);
void pl20_jatck00(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        if (wk->lever_act & 4) {
            switch (wk->jump_type) {
            case -1: wk->vel_x = -0x10000; break;
            case 0: wk->vel_x = -0x18000; break;
            case 1: wk->vel_x = -0x28000; break;
            }
            if (wk->dir != 0) wk->vel_x = -wk->vel_x;
        } else if (wk->lever_act & 8) {
            switch (wk->jump_type) {
            case -1: wk->vel_x = 0x10000; break;
            case 0: wk->vel_x = 0x18000; break;
            case 1: wk->vel_x = 0x28000; break;
            }
            if (wk->dir != 0) wk->vel_x = -wk->vel_x;
        } else { wk->vel_x = 0; }
    } else { wk->vel_x = 0; }
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) { pl_land_set(wk); pl_land_sd(wk); ef_gr_set(wk,0,0); }
}

static s32 cmd_crzyb_ck(s32 arg0);
static s32 cmd_dshs_ck(s32 arg0);
static s32 cmd_dshu_ck(s32 arg0);
s32 cmd_gc20_ck();
static s32 cmd_gdss_ck(s32 arg0);
static s32 cmd_gdsu_ck(s32 arg0);
static s32 cmd_head_ck(s32 arg0);
static s32 cmd_provoke_hk(s32);
static s32 cmd_trnp_lhk(s32 arg0);
static s32 cmd_trnp_lhp(s32 arg0);
static s32 cmd_trnp_lmk(s32 arg0);
static s32 cmd_trnp_lmp(s32 arg0);
static s32 cmd_trnp_mhk(s32 arg0);
static s32 cmd_trnp_mhp(s32 arg0);
static s32 com_ex_turn_ck(s32 arg0);
void pl20_special_ck();
void pl20_special_ck(s32 arg0) {
    if ((com_ex_turn_ck(arg0) == 0) && (cmd_crzyb_ck(arg0) == 0) && (cmd_dshs_ck(arg0) == 0) && (cmd_dshu_ck(arg0) == 0) && (cmd_gdss_ck(arg0) == 0) && (cmd_gdsu_ck(arg0) == 0) && (cmd_head_ck(arg0) == 0) && (cmd_trnp_lmp(arg0) == 0) && (cmd_trnp_lhp(arg0) == 0) && (cmd_trnp_mhp(arg0) == 0) && (cmd_trnp_lmk(arg0) == 0) && (cmd_trnp_lhk(arg0) == 0) && (cmd_trnp_mhk(arg0) == 0) && (cmd_provoke_hk(arg0) == 0)) {
        cmd_gc20_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc20_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 0xC;
                M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                M2C_FIELD(arg0, s8 *, 0x142) = 1;
                pl_gc_set(arg0);
                return 1;
            }
        }
    }
    return 0;
}

s32 chg_4646k_check(s32, s32);
s32 super3_ck(s32);
void pl_com_all_clr(s32, s32);
static s32 com_ex_turn_ck(s32 arg0) {
    u8 temp_a1;

    if (chg_4646k_check(arg0, arg0 + 0x2F8) == 1) {
        if ((super3_ck(arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 2;
            pl_com_all_clr(arg0, (s32) temp_a1);
            return 1;
        }
    }
    return 0;
}

s32 chg_4646p_check(s32, s32);
static s32 cmd_crzyb_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x300);
    if (chg_4646p_check(arg0, (s32) temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_dshs_ck(s32 arg0) {
    s32 *temp_s0;

    temp_s0 = (s32 *) (arg0 + 0x2C0);
    if ((chg_46p_check((void *) arg0, temp_s0) == 1) &&
        (pl_sp_ok_ck((void *) arg0) == 1)) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, u8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *) arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_dshu_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C8;
    if ((chg_46k_check(arg0, temp_s0) == 1) && (pl_sp_ok_ck(arg0) == 1)) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 1;
        M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick(arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_gdss_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (chg_43p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x2;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_gdsu_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (chg_43k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x3;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_head_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (chg_28p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x4;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_trnp_lmp(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    u8 temp_a1;

    temp_s0 = arg0 + 0x2E8;
    temp_s1 = schg_LMP_check(arg0, temp_s0);
    if (temp_s1 != 0) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = (s8) (temp_s1 - 1);
            pl_com_clr(temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_trnp_lhp(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    u8 temp_a1;

    temp_s0 = arg0 + 0x308;
    temp_s1 = schg_LHP_check(arg0, temp_s0);
    if (temp_s1 != 0) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = (s8) (temp_s1 - 1);
            pl_com_clr(temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_trnp_mhp(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    u8 temp_a1;

    temp_s0 = arg0 + 0x310;
    temp_s1 = schg_MHP_check(arg0, temp_s0);
    if (temp_s1 != 0) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 10;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = (s8) (temp_s1 - 1);
            pl_com_clr(temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_trnp_lmk(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    u8 temp_a1;

    temp_s0 = arg0 + 0x318;
    temp_s1 = schg_LMK_check(arg0, temp_s0);
    if (temp_s1 != 0) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 11;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = (s8) (temp_s1 - 1);
            pl_com_clr(temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_trnp_lhk(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    u8 temp_a1;

    temp_s0 = arg0 + 0x328;
    temp_s1 = schg_LHK_check(arg0, temp_s0);
    if (temp_s1 != 0) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 14;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = (s8) (temp_s1 - 1);
            pl_com_clr(temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_trnp_mhk(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;
    u8 temp_a1;

    temp_s0 = arg0 + 0x330;
    temp_s1 = schg_MHK_check(arg0, temp_s0);
    if (temp_s1 != 0) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 14;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = (s8) (temp_s1 - 1);
            pl_com_clr(temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
static s32 cmd_provoke_hk(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em20_special_ck(PLW *wk);
s32 em20_special_ck(PLW *wk) {
    switch ((u16)wk->sp_id) {
    case SP_BIS_GIGATON_BLOW:
        return em_super3_ck();
    case SP_BIS_CRAZY_BUFFALO:
        return em_super_ck();
    case SP_BIS_PROVOKE:
        wk->atck_flag = 0;
    case SP_BIS_DASH_STRAIGHT:
    case SP_BIS_DASH_UPPERCUT:
    case SP_BIS_DASH_GROUND_STRAIGHT:
    case SP_BIS_DASH_GROUND_UPPERCUT:
    case SP_BIS_BUFFALO_HEAD_BUTT:
    case SP_BIS_TURN_PUNCH_LMP:
    case SP_BIS_TURN_PUNCH_LHP:
    case SP_BIS_TURN_PUNCH_MHP:
    case SP_BIS_TURN_PUNCH_LMK:
        return 1;
    default:
        return 0;
    }
}

extern void (*pl20_sp_tbl__403[])();
void pl20_special();
void pl20_special(PLW *wk) {
    pl20_sp_tbl__403[(u16) wk->sp_id]();
}

void em20_special(PLW *wk) {
    pl20_special(wk);
}

void pl20_sp0(PLW *wk) {
    pl20_sp0_tbl__412[wk->step]();
}

void pl20_sp00(PLW *wk);
void pl20_sp00(PLW *wk) {
    s32 var_v0;
    u16 temp_v1_2;
    u8 temp_v1;

    wk->step += 1;
    wk->unk_196[2] = 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {
    case 0:
        var_v0 = 0x400000;
        wk->vel_y = var_v0;
        break;
    case 1:
        var_v0 = 0x800000;
        wk->vel_y = var_v0;
        break;
    case 2:
        var_v0 = 0xC00000;
        wk->vel_y = var_v0;
        break;
    }
    super_add(wk, 4);
    wk->acc_y = 0x40;
    wk->vel_x = 0x80000;
    wk->acc_x = 0;
    wk->timer = 0xFF;
    if ((s32)(u16)wk->sp_id >= 2) {
        wk->crouch = 1;
    } else {
        wk->crouch = 0;
    }
    wk->vel_x = 0x80000;
    temp_v1_2 = (u16)wk->sp_id;
    switch (temp_v1_2) {
    case 0:
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xB);
        break;
    case 1:
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
        break;
    case 2:
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x11);
        break;
    case 3:
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x14);
        break;
    }
    CpSnd_cm_vo_Req(wk, 0x3D);
    ef_smoke_attack_set(wk, 0x10);
}

void pl20_sp01(PLW *wk);
void pl20_sp01(PLW *wk)
{
  PLW *opp = wk->opp;
  s32 flag;
  s32 dx;
  wk->vel_y -= wk->vel_x;
  flag = 0;
  if (wk->vel_y < 0)
  {
    flag = 1;
  }
  else
    if (((u8) wk->unk_19B[0]) != 0)
  {
    flag = 1;
  }
  else
  {
    dx = (s16) (wk->pos_x - opp->pos_x);
    if (dx < 0)
    {
      dx = (s16) (-dx);
    }
    if (wk->acc_y > ((s16) dx))
    {
      flag = 1;
    }
    else
      if (((u8) wk->wall_edge) & (1 << wk->dir))
    {
      flag = 1;
    }
    else
    {
      smoke_sub(wk);
      pl20_ratex_sub(wk);
      if (wk->frm_03 == 0)
      {
        pl_char_move(wk);
      }
    }
  }
  if (flag != 0)
  {
    wk->step += 1;
    wk->frm_time = 1;
    wk->acc_x = -0xA000;
    pl_char_move(wk);
  }
}

void pl20_sp02();
void pl20_sp02(PLW *wk) {
    pl20_ratex_sub(wk);
    if (wk->vel_x < 0) {
        wk->step += 1;
        CpSnd_cm_vo_Req(wk, 0x36);
    }
    pl_char_move(wk);
}

void pl20_sp03();
void pl20_sp03(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if ((s32) (u16) wk->sp_id >= 2) {
            pl_to_sit();
            return;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl20_sp4_tbl__472[])();
void pl20_sp4();
void pl20_sp4(PLW *wk) {
    pl20_sp4_tbl__472[wk->step]();
}

void pl20_sp40();
void pl20_sp40(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->unk_196[2] = 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x68000;
        wk->acc_x = -0x5800;
        break;
    case 1:
        wk->vel_x = 0x88000;
        wk->acc_x = -0x2800;
        break;
    case 2:
        wk->vel_x = 0xA8000;
        wk->acc_x = 0;
        break;
    }
    wk->vel_y = 0xC0000;
    wk->acc_y = -0x12000;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x22);
}

void pl20_sp41();
void pl20_sp41(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        CpSnd_cm_vo_Req(wk, 0x3D);
        CpSnd_pl_vo_Req(wk, 0x26);
        ef_jmp_set(wk);
    }
}

void pl20_sp42();
void pl20_sp42(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x7000;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

void pl20_sp43();
void pl20_sp43(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl20_sp5_tbl__507[])();
void pl20_sp5();
void pl20_sp5(PLW *wk) {
    pl20_sp5_tbl__507[wk->step]();
}

void pl20_sp50();
void pl20_sp50(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s32 *, 0x3C4) = (s32) wk->strength;
    wk->timer = 0x18;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x17);
}

extern u8 sp51_tbl[];
void pl20_sp51();
void pl20_sp51(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->vel_x = (((s32 *)sp51_tbl)[wk->strength]);
        wk->acc_x = -0x6000;
        CpSnd_cm_vo_Req(wk, 0x3D);
        ef_smoke_attack_set(wk, 0x10);
    }
    pl_char_move(wk);
}

void pl20_sp52();
void pl20_sp52(PLW *wk) {
    smoke_sub();
    pl20_ratex_sub(wk);
    if (wk->vel_x < 0) {
        wk->step += 1;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl20_sp6_tbl__530[])();
void pl20_sp6();
void pl20_sp6(PLW *wk) {
    pl20_sp6_tbl__530[wk->step]();
}

void pl20_sp60();
void pl20_sp60(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x32);
    provoke_gauge_up(wk);
    if (Rnd() & 1) {
        CpSnd_pl_vo_Req(wk, 0x10);
        return;
    }
    CpSnd_pl_vo_Req(wk, 0x11);
}

void pl20_sp61();
void pl20_sp61(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x33);
    }
    pl_char_move(wk);
}

void pl20_sp62();
void pl20_sp62(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x34);
    }
    pl_char_move(wk);
}

void pl20_sp63();
void pl20_sp63(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x37);
    }
    pl_char_move(wk);
}

extern void (*pl20_sp7_tbl__560[])();
void pl20_sp7();
void pl20_sp7(PLW *wk) {
    pl20_sp7_tbl__560[wk->step]();
}

M2C_UNK pl20_eff_set(PLW *, M2C_UNK, M2C_UNK);
void pl20_sp70();
void pl20_sp70(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->crouch = 0;
    wk->super_freeze = 0;
    wk->timer = 0xFF;
    wk->strength = 2;
    combo_calc(wk);
    pl20_eff_set(wk, 5, 0);
    pl20_eff_set(wk, 6, 0);
    pl_char_set(wk, ANIM_KIND_SP, 0x31);
}

void pl20_sp71();
void pl20_sp71(PLW *wk) {
    if (wk->frm_03 < 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x32, 0x44);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl20_sp72();
void pl20_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 >= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

extern u8 sp73_tbl_003901D8[];
void pl20_sp73(PLW *wk);
void pl20_sp73(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        pshl20_00_set(wk, 0);
        wk->vel_x = (((s32 *)sp73_tbl_003901D8)[wk->strength]);
        wk->acc_x = -0x6000;
        CpSnd_cm_vo_Req(wk, 0x3D);
        CpSnd_pl_vo_Req(wk, 0x16);
        CpSnd_pl_vo_Req(wk, 0x29);
        ef_smoke_attack_set(wk, 0x10);
    }
    pl_char_move(wk);
}

void pl20_sp74();
void pl20_sp74(PLW *wk) {
    pl20_ratex_sub(wk);
    if (wk->vel_x < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern void (*pl20_sp8_tbl__593[])();
void pl20_sp8();
void pl20_sp8(PLW *wk) {
    pl20_sp8_tbl__593[wk->step]();
}

void pl20_sp80();
void pl20_sp80(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->super_freeze = 0;
    wk->timer = 0xC;
    combo_calc();
    M2C_FIELD(wk, s32 *, 0x3C8) = (s32) (wk->strength + 1);
    M2C_FIELD(wk, s32 *, 0x3C4) = (s32) (wk->strength + 1);
    pl_char_set(wk, ANIM_KIND_SP, 0x25);
}

void pl20_sp81();
void pl20_sp81(PLW *wk) {
    if (wk->frm_03 < 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x15, 0x54);
    }
    pl_char_move(wk);
}

void pl20_sp82();
void pl20_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 >= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->acc_y = 0x400000;
        wk->vel_x = 0x80000;
        wk->acc_x = -0xA000;
        wk->timer = 0xC;
        if (wk->lever2 & 0x70) {
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2B);
        } else {
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x28);
        }
        CpSnd_pl_vo_Req(wk, 0x27);
        ef_smoke_attack_set(wk, 0x14);
    }
}

void pl20_sp83();
void pl20_sp83(PLW *wk) {
    s32 var_a2;

    if (wk->frm_03 == 0) {
        if (wk->vel_x != 0) {
            smoke_sub();
            pl20_ratex_sub(wk);
            if (wk->vel_x < 0) {
                wk->vel_x = 0;
            }
        }
        if ((s8) wk->frm_flags >= 0) {
            pl_char_move(wk);
            return;
        }
        wk->vel_x = 0x80000;
        wk->acc_x = -0xA000;
        wk->timer = 0xC;
        if (wk->is_cpu == 0) {
            if (wk->lever2 & 0x70) {
                var_a2 = 0x2B;
            } else {
                var_a2 = 0x28;
            }
        } else {
            if (wk->air_flag != 0) {
                var_a2 = 0x28;
            } else {
                var_a2 = 0x2B;
            }
        }
        M2C_FIELD(wk, s32 *, 0x3C4) = (s32) (M2C_FIELD(wk, s32 *, 0x3C4) - 1);
        if (M2C_FIELD(wk, s32 *, 0x3C4) < 0) {
            wk->step += 1;
            var_a2 = wk->strength + 0x2E;
        }
        pl_char_set(wk, ANIM_KIND_SP, var_a2);
        CpSnd_cm_vo_Req(wk, 0x3D);
        return;
    }
    pl_char_move(wk);
}

void pl20_sp84();
void pl20_sp84(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
}

void pl20_sp85();
void pl20_sp85(PLW *wk) {
    smoke_sub();
    pl20_ratex_sub(wk);
    if (wk->vel_x < 0) {
        wk->step += 1;
        pl_char_move(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

static void pl20_ratex_sub(void *arg0) {

    if (M2C_FIELD(arg0, s8 *, 0xA4) != 0) {
        M2C_FIELD(arg0, s32 *, 0x3C) = M2C_FIELD(arg0, s32 *, 0x3C) + M2C_FIELD(arg0, s32 *, 0x90);
    } else {
        M2C_FIELD(arg0, s32 *, 0x3C) = M2C_FIELD(arg0, s32 *, 0x3C) - M2C_FIELD(arg0, s32 *, 0x90);
    }
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + M2C_FIELD(arg0, s32 *, 0x98));
}

static void smoke_sub(PLW *wk) {

}

extern void (*pl20_spc_tbl__669[])();
void pl20_spc();
void pl20_spc(PLW *wk) {
    pl20_spc_tbl__669[wk->step]();
}

void pl20_spc0();
void pl20_spc0(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    wk->vel_x = 0x68000;
    wk->acc_x = -0x5800;
    wk->vel_y = 0xC0000;
    wk->acc_y = -0x12000;
    pl_char_set(wk, ANIM_KIND_SP, 7);
}

void pl20_spc1();
void pl20_spc1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        CpSnd_cm_vo_Req(wk, 0x3D);
        CpSnd_pl_vo_Req(wk, 0x26);
        ef_jmp_set(wk);
    }
}

void pl20_spc2();
void pl20_spc2(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x7000;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

void pl20_spc3();
void pl20_spc3(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl20_nage_tbl1__706[2])();
extern void (*pl20_nage_tbl__704[2])();
void pl20_nage();
void pl20_nage(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        pl20_nage_tbl__704[wk->step]();
        catch_hosei0(wk);
        return;
    }
    pl20_nage_tbl1__706[wk->step]();
    catch_hosei0(wk);
}

void pl20_nage0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 1);
}

void pl20_nage1();
void pl20_nage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        ef_phit_set(wk, -0x48, 0x38);
        catch_out(wk, 0x5C);
        CpSnd_cm_vo_Req(wk->opp, 2);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

void pl20_nage10();
void pl20_nage10(PLW *wk) {
    wk->step += 1;
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    pl_char_set(wk, ANIM_KIND_SP, 5);
}

void pl20_nage11();
void pl20_nage11(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x62);
        CpSnd_cm_vo_Req(temp_s0, 5);
        Vib_req((s32) wk->slot, 3);
        ef_sp_gr_hit_set(temp_s0, 0, 0);
        wk->unk_1B1[1] = 0;
        cam_shake_set(0U);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->dir = (s8) wk->opp_dir;
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

void pl20_command_clr();
void pl20_command_clr(PLW *wk) {
    pl_com_clr(&wk->unk_258[0x68]);
    pl_com_clr(&wk->unk_258[0x70]);
    pl_com_clr(&wk->unk_258[0x78]);
    pl_com_clr(wk->unk_2D8);
    pl_com_clr(&wk->unk_2DC[4]);
    pl_com_clr(&wk->unk_2DC[0x14]);
    pl_com_clr(&wk->unk_2DC[0x1C]);
    pl_com_clr(&wk->unk_2DC[0x24]);
}
