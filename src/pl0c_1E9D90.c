#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pl16_csp_tbl__672[])();
void pl0c_csp();
static void sp53_miss();
void pl0c_win0();
void pl0c_spa0();
void pl0c_nage10();
void pl0c_appear10();
void pl0c_win3();
void pl0c_init();
void em0c_special();

void pl0c_init(PLW *wk) {

}

extern void (*pl0c_win_tbl__42[])();
void pl0c_win();
void pl0c_win(PLW *wk) {
    pl0c_win_tbl__42[wk->step]();
}

void pl0c_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl0c_win1();
void pl0c_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038D7B0[];
void pl0c_win2();
void pl0c_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038D7B0 + wk->win_pose) + 0x2C);
}

void pl0c_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl0c_appear_tbl__66[2])();
extern void (*pl0c_appear_vic_tbl__67[])();
void pl0c_appear();
void pl0c_appear(PLW *wk) {
    if (wk->opp->char_id == CHAR_VIC) {
        pl0c_appear_vic_tbl__67[wk->step]();
        return;
    }
    pl0c_appear_tbl__66[wk->step]();
}

void pl0c_appear0(PLW *wk);
void pl0c_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl0c_eff_set(wk, 0);
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl0c_appear1();
void pl0c_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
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
        if (wk->frm_02 == 2) {
            wk->frm_02 = 0;
            if (Rnd() & 1) {
                pl_speech(wk, 0);
                return;
            }
            pl_speech(wk, 1);
        }
    }
}

void pl0c_appear10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void pl0c_appear11();
void pl0c_appear11(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            M2C_FIELD(wk, s16 *, 0x3CA) = 0xB4;
        }
        pl_char_move(wk);
    }
}

void pl0c_appear12();
void pl0c_appear12(PLW *wk) {
    M2C_FIELD(wk, s16 *, 0x3CA) = (s16) (M2C_FIELD(wk, s16 *, 0x3CA) - 1);
    if (M2C_FIELD(wk, s16 *, 0x3CA) <= 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl0c_appear13();
void pl0c_appear13(PLW *wk) {
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 0;
    wk->step = 0;
    wk->unk_1B4[0] = 0;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

extern void (*pl0c_nk_tbl__119[2])();
extern void (*pl0c_np_tbl__118[2])();
extern void (*pl0c_sk_tbl__121[2])();
extern void (*pl0c_sp_tbl__120[2])();
void pl0c_atck();
void pl0c_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl0c_np_tbl__118[wk->step]();
            return;
        }
        pl0c_nk_tbl__119[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl0c_sp_tbl__120[wk->step]();
        return;
    }
    pl0c_sk_tbl__121[wk->step]();
}

void pl0c_nml_p00();
void pl0c_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x2C) {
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

void pl0c_nml_k00();
void pl0c_nml_k00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v1;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v1 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x28) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl0c_sit_p00();
void pl0c_sit_p00(PLW *wk) {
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

void pl0c_sit_k00();
void pl0c_sit_k00(PLW *wk) {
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

void pl0c_jatck_set(PLW *wk);
void pl0c_jatck_set(PLW *wk) {
    u8 temp_a1;
    u8 temp_a1_2;
    u8 temp_a1_3;
    u8 temp_a1_4;

    wk->step = 3;
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            temp_a1 = wk->strength;
            switch (temp_a1) {
            case 0:
                pl_atck_nml(wk, NML_ANIM_NJUMP_LP);
                break;
            case 1:
                pl_atck_nml(wk, NML_ANIM_NJUMP_MP);
                break;
            case 2:
                pl_atck_nml(wk, NML_ANIM_NJUMP_HP);
                break;
            }
        } else {
            temp_a1_2 = wk->strength;
            switch (temp_a1_2) {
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
        temp_a1_3 = wk->strength;
        switch (temp_a1_3) {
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
        temp_a1_4 = wk->strength;
        switch (temp_a1_4) {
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

static s32 cmd_alw_ck(s32 arg0);
static s32 cmd_asn_ck(s32 arg0);
static s32 cmd_cns2_ck(PLW *arg0);
static s32 cmd_cns_ck(s32 arg0);
static s32 cmd_csp_ck(s32 arg0);
static s32 cmd_fgc_ck(s32 arg0);
s32 cmd_gc0c_ck();
static s32 cmd_prv_ck(s32);
static s32 cmd_rsb_ck(PLW *arg0);
static s32 cmd_sds_ck(s32 arg0);
void pl0c_special_ck();
void pl0c_special_ck(s32 arg0) {
    if ((cmd_rsb_ck((PLW *) arg0) == 0) && (cmd_sds_ck(arg0) == 0) && (cmd_fgc_ck(arg0) == 0) && (cmd_csp_ck(arg0) == 0) && (cmd_asn_ck(arg0) == 0) && (cmd_cns_ck(arg0) == 0) && (cmd_cns2_ck((PLW *) arg0) == 0) && (cmd_alw_ck(arg0) == 0) && (cmd_prv_ck(arg0) == 0)) {
        cmd_gc0c_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc0c_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 0xA;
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

M2C_UNK combo_kick(s32, s32);
static s32 cmd_rsb_ck(PLW *arg0) {
    s32 temp_s0;

    temp_s0 = (s32)arg0 + 0x2F8;
    if (cmd_214214k_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_CAM_REVERSE_SHAFT_BREAKER;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_kick((s32) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

extern void pl_sp_kick();
static s32 cmd_cns_ck(s32 arg0) {
    s32 temp_s0;
    s32 var_a0;

    temp_s0 = arg0 + 0x2E8;
    if (cmd_214k_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            var_a0 = 0x40;
            if (M2C_FIELD(arg0, s32 *, 0x94) < 0) {
                var_a0 = 0x58;
            }
            if ((var_a0 < (M2C_FIELD(arg0, s16 *, 0x42) + M2C_FIELD(arg0, s16 *, 0x20E))) && (pl_sp_ok_ck2(arg0) == 1)) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 5;
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                pl_sp_kick(arg0, temp_s0);
                return 1;
            }
        }
    }
    return 0;
}

void pl_com_clr(void *);
static s32 cmd_cns2_ck(PLW *arg0) {
    s16 var_v1;
    u16 temp_v1;
    void *temp_a2;

    temp_a2 = (void *) ((u8 *)arg0 + 0x308);
    if ((arg0->routine_0 == 1) && (arg0->routine_1 == 0) && (arg0->routine_2 == 7) && (*(u16 *)&arg0->sp_id == SP_CAM_HOOLIGAN_COMBINATION) && (arg0->air_flag != 0)) {
        M2C_FIELD(temp_a2, s8 *, 4) = 1;
        if (arg0->lever_chg & 0x70) {
            var_v1 = 0x40;
            if (arg0->vel_y < 0) {
                var_v1 = 0x38;
            }
            if ((arg0->pos_y + arg0->ground_y) > var_v1) {
                M2C_FIELD(arg0, s8 *, 0x3CC) = 1;
                temp_v1 = arg0->lever_chg;
                if (temp_v1 & 0x40) {
                    M2C_FIELD(arg0, s8 *, 0x3CD) = 2;
                } else if (temp_v1 & 0x20) {
                    M2C_FIELD(arg0, s8 *, 0x3CD) = 1;
                } else {
                    M2C_FIELD(arg0, s8 *, 0x3CD) = 0;
                }
                pl_com_clr(temp_a2);
            }
        }
    }
    return 0;
}

static s32 cmd_sds_ck(s32 arg0) {
    s32 temp_v0;
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F0;
    temp_v0 = cmd_23623k_check(arg0, temp_s0);
    if (temp_v0 == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

extern s32 cmd_623k_check();
static s32 cmd_csp_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C0;
    if (cmd_623k_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_fgc_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_1239p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x3;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_asn_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C8;
    if ((cmd_63214p_check(arg0, temp_s0) == 1) && (pl_sp_ok_ck(arg0) == 1)) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 1;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, u8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *) arg0, (s32 *) temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_alw_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_236k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x2;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

s32 cmd_start_check();
static s32 cmd_prv_ck(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em0c_special_ck(void *arg0);
s32 em0c_special_ck(void *arg0) {
    s16 var_a1;
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 4:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
    case 3:
        return 1;
    case 2:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            return 1;
        }
        break;
    case 5:
        if ((M2C_FIELD(arg0, s8 *, 0x157) != 0) && (M2C_FIELD(arg0, s8 *, 0x22) < 0)) {
            var_a1 = 0x40;
            if (M2C_FIELD(arg0, s32 *, 0x94) < 0) {
                var_a1 = 0x58;
            }
            var_a1 += M2C_FIELD(arg0, s16 *, 0x20E);
            if ((s16)var_a1 < M2C_FIELD(arg0, s16 *, 0x42)) {
                return 1;
            }
            break;
        }
        break;
    case 6:
    case 7:
        if (em_super_ck() == 1) {
            return 1;
        }
        break;
    }
    return 0;
}

extern void (*pl0c_sp_tbl__371[])();
void pl0c_special();
void pl0c_special(PLW *wk) {
    pl0c_sp_tbl__371[(u16) wk->sp_id]();
}

void em0c_special(PLW *wk) {
    pl0c_special(wk);
}

extern void (*pl0c_sp0_tbl__380[])();
void pl0c_sp0();
void pl0c_sp0(PLW *wk) {
    pl0c_sp0_tbl__380[wk->step]();
}

M2C_UNK super_add(PLW *, M2C_UNK);
void pl0c_sp00();
void pl0c_sp00(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
    super_add(wk, 4);
}

void pl0c_sp01(PLW *wk);
void pl0c_sp01(PLW *wk) {
    u8 temp_v1;
    u8 *p = wk->unk_3C0;

    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
        p[0] = 7;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x70000;
            wk->acc_x = -0x3000;
block_11:;
            break;
        case 1:
            wk->vel_x = 0x70000;
            wk->acc_x = -0x3000;
            goto block_11;
        case 2:
            wk->vel_x = 0x70000;
            wk->acc_x = -0x3000;
            goto block_11;
        }
    }
    pl_char_move(wk);
}

static void spike_bound_set(PLW *wk);
static void spike_bound_set(PLW *wk) {
    wk->unk_19E[2] = 1;
    if ((u16)wk->sp_id == SP_CAM_CANNON_SPIKE) {
        wk->step = 4;
    } else {
        wk->step = 8;
    }
    wk->vel_x = -0x18000;
    wk->acc_x = 0;
    wk->vel_y = 0xA0000;
    wk->acc_y = -0x8000;
    pl_char_set(wk, ANIM_KIND_SP, 9);
}

M2C_UNK pl_rate_dir_x();
void pl0c_sp02();
void pl0c_sp02(PLW *wk) {

    if (wk->hit_flag == 0) {
        pl_rate_dir_x(wk);
        wk->unk_3C0[0] -= 1;
        if ((s32) wk->unk_3C0[0] <= 0) {
            wk->step += 1;
            switch (wk->strength) {
            case 0:
                wk->vel_y = 0x60000;
                break;
            case 1:
                wk->vel_y = 0x80000;
                break;
            case 2:
                wk->vel_y = 0xA0000;
                break;
            }
            wk->acc_y = -0x6000;
        }
        pl_char_move(wk);
        return;
    }
    spike_bound_set(wk);
}

void pl0c_sp03();
void pl0c_sp03(PLW *wk) {
    if (wk->hit_flag != 0) {
        spike_bound_set(wk);
        return;
    }
    pl_rate_dir();
    if (wk->vel_x < 0) {
        wk->acc_x = 0;
        wk->vel_x = 0;
    }
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->vel_x = 0x8000;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
    }
    pl_char_move(wk);
}

void pl0c_sp04();
void pl0c_sp04(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0xC);
        wk->frm_time = (s8) wk->strength + 3;
        return;
    }
    pl_char_move(wk);
}

void pl0c_sp05();
void pl0c_sp05(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0c_sp1_tbl__444[])();
void pl0c_sp1();
void pl0c_sp1(PLW *wk) {
    pl0c_sp1_tbl__444[wk->step]();
}

void pl0c_sp10();
void pl0c_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    wk->crouch = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x14);
}

void pl0c_sp11(PLW *wk);
void pl0c_sp11(PLW *wk) {
    u8 temp_v1;

    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
        temp_v1 = wk->strength;
        switch (temp_v1) {
        case 0:
            wk->vel_x = 0x40000;
            wk->acc_x = -0x1200;
            wk->vel_y = 0x40000;
            wk->acc_y = -0x7000;
block_11:
            break;
        case 1:
            wk->vel_x = 0x50000;
            wk->acc_x = -0x1900;
            wk->vel_y = 0x4E000;
            wk->acc_y = -0x8000;
            goto block_11;
        case 2:
            wk->vel_x = 0x60000;
            wk->acc_x = -0x2000;
            wk->vel_y = 0x5C000;
            wk->acc_y = -0x9000;
            goto block_11;
        }
    }
    pl_char_move(wk);
}

void pl0c_sp12();
void pl0c_sp12(PLW *wk) {

    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_rate_dir(wk);
    if ((wk->vel_y < 0) && (land_pos_ck((s32) wk) == 1)) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        land_pos_set(wk);
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->acc_y = 0;
        wk->vel_y = 0;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x18;
        } else {
            wk->pos_x = wk->pos_x - 0x18;
        }
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

extern void (*pl0c_sp2_tbl__476[])();
void pl0c_sp2();
void pl0c_sp2(PLW *wk) {
    pl0c_sp2_tbl__476[wk->step]();
}

void pl0c_sp20();
void pl0c_sp20(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    wk->crouch = 0;
    super_add(wk, 4);
    if (wk->air_flag != 0) {
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x31);
    } else {
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xD);
    }
    wk->unk_3C0[1] = (u8) wk->air_flag;
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp21_rate_tbl[];
void pl0c_sp21();
void pl0c_sp21(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_smoke_attack_set(wk, 0x10);
        wk->vel_x = sp21_rate_tbl[wk->strength].f0;
        wk->vel_y = sp21_rate_tbl[wk->strength].f1;
        wk->acc_x = sp21_rate_tbl[wk->strength].f2;
        wk->acc_y = sp21_rate_tbl[wk->strength].f3;
        wk->unk_3C5[1] = ((s8) wk->strength * 4) + 0xC;
    }
}

void pl0c_sp22(PLW *wk) {
    if ((wk->unk_3C0[1] != 0) && (wk->hit_flag >= 0)) {
        wk->unk_3C5[1] -= 1;
        if (wk->unk_3C5[1] <= 0) {
            wk->step = 6;
            wk->vel_x = 0x20000;
            wk->vel_y = 0;
            wk->acc_x = 0;
            wk->acc_y = -0x6000;
            pl_char_set(wk, ANIM_KIND_SP, 0x34);
            return;
        }
    }
    pl_rate_dir(wk);
    if (wk->ground_y > wk->pos_y + ((s8) wk->frame->unk_0B[0] & 0xFFFF)) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->acc_y = 0;
        wk->vel_y = 0;
        wk->vel_x = 0x30000;
        switch (wk->strength) {
        case 0:
            wk->acc_x = -0x4000;
            break;
        case 1:
            wk->acc_x = -0x3800;
            break;
        case 2:
            wk->acc_x = -0x3000;
            break;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x10);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_rate_dir_x();
void pl0c_sp23();
void pl0c_sp23(PLW *wk) {
    pl_rate_dir_x();
    if (wk->vel_x < 0) {
        wk->step += 1;
        wk->acc_x = 0;
        wk->vel_x = 0;
    }
}

M2C_UNK pl_to_sit();
void pl0c_sp24();
void pl0c_sp24(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

void pl0c_sp25();
void pl0c_sp25(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step = 3;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            pl_char_set(wk, ANIM_KIND_SP, 0x2C);
            return;
        }
        pl_char_move(wk);
        return;
    }
    pl_char_move(wk);
}

void pl0c_sp26();
void pl0c_sp26(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step = 3;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            wk->acc_x = -0x4000;
            pl_char_set(wk, ANIM_KIND_SP, 0x35);
            return;
        }
        pl_char_move(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0c_sp3_tbl__545[])();
void pl0c_sp3();
void pl0c_sp3(PLW *wk) {
    pl0c_sp3_tbl__545[wk->step]();
}

extern u8 pl0e_sp50_tbl[];
void pl0c_sp30();
void pl0c_sp30(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    wk->step += 1;
    wk->crouch = 0;
    wk->unk_196[1] = 1;
    wk->unk_1B4[1] = 1;
    super_add(wk, 4);
    M2C_FIELD(wk, s16 *, 0x3C8) = (s16) (((s16 *)pl0e_sp50_tbl)[temp_s1->char_id]);
    wk->unk_3C7 = 0;
    wk->unk_3CA[2] = 0;
    wk->unk_3CA[3] = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x17);
}

void pl0c_sp31();
void pl0c_sp31(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->vel_x = 0x20000;
            wk->acc_x = 0;
            wk->vel_y = 0x70000;
            wk->acc_y = -0x5800;
block_11:;
            break;
        case 1:
            wk->vel_x = 0x3C000;
            wk->acc_x = 0;
            wk->vel_y = 0x64000;
            wk->acc_y = -0x5800;
            goto block_11;
        case 2:
            wk->vel_x = 0x58000;
            wk->acc_x = 0;
            wk->vel_y = 0x58000;
            wk->acc_y = -0x5800;
            goto block_11;
        }
    }
}

void pl0c_sp32();
void pl0c_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->pos_y += 0x28;
        CpSnd_cm_vo_Req(wk, 0x3D);
    }
}

static s32 sp5_pos_ck(void *arg0);
static s32 sp5_pos_ck(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x94) < 0) {
        if (M2C_FIELD(arg0, s16 *, 0x42) >
            M2C_FIELD(arg0, s16 *, 0x20E) + 0x10) {
            return 1;
        }
    }
    return 0;
}

static void sp53_miss(PLW *wk) {
    wk->step = 7;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x1B);
}

M2C_UNK catch_hosei0();
M2C_UNK catch_hosei1();
static void sp5_catch_pos_ck(PLW *wk);
static void sp5_catch_pos_ck(PLW *wk) {
    PLW *temp_s2;
    s32 var_s0;

    temp_s2 = wk->opp;
    var_s0 = 0x18;
    pl_catch_sd(wk);
    wk->step = 4;
    if (temp_s2->air_flag == 0) {
        if (temp_s2->crouch == 0) {
            if (M2C_FIELD(wk, s16 *, 0x3C8) > (s16)(wk->pos_y - temp_s2->pos_y)) {
                goto block_4;
            }
        }
    } else {
block_4:
        var_s0 = 0x19;
        wk->step = 5;
    }
    pl_char_set(wk, ANIM_KIND_SP, var_s0);
    ok_catch(wk);
    if (var_s0 == 0x18) {
        catch_hosei1(wk);
        return;
    }
    catch_hosei0(wk);
}

static void sp5_catch_pos_ck(PLW *wk);
void pl0c_sp33(PLW *arg0);
void pl0c_sp33(PLW *arg0) {
    pl_rate_dir(arg0);
    if (arg0->vel_y < 0) {
        if (land_pos_ck((s32) arg0) != 0) {
            arg0->step = 6;
            land_pos_set(arg0);
            arg0->air_flag = 0;
            pl_land_sd(arg0);
            ef_gr_set(arg0, 0, 0);
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x6D);
            return;
        }
    }
    if (sp5_pos_ck(arg0) == 0) {
        pl_char_move(arg0);
        return;
    }
    if (arg0->is_cpu == 0) {
        if (arg0->lever_chg & 0x700) {
            if (!(arg0->lever2 & 0xC)) {
                sp53_miss(arg0);
                return;
            }
            if (jp_catch_check4((s32) arg0, 0x59) == 0) {
                sp53_miss(arg0);
                return;
            }
            sp5_catch_pos_ck(arg0);
            return;
        }
        if ((u8) arg0->unk_3CA[2] != 0) {
            arg0->step = 8;
            return;
        }
        pl_char_move(arg0);
        return;
    }
    if (jp_catch_check4((s32) arg0, 0x59) == 0) {
        pl_char_move(arg0);
        return;
    }
    sp5_catch_pos_ck(arg0);
}

extern void (*pl16_flt_tbl__628[])();
void pl0c_flt();
void pl0c_flt(PLW *wk) {
    pl16_flt_tbl__628[(s8) wk->unk_3C7](wk);
    if (wk->frm_03 >= 0) {
        catch_hosei0(wk);
        return;
    }
    catch_hosei1(wk);
}

void pl0c_flt0();
void pl0c_flt0(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 >= 0) {
        wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
    }
}

void pl0c_flt1();
void pl0c_flt1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
        wk->vel_x = 0x10000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x7000;
    }
}

void pl0c_flt2();
void pl0c_flt2(PLW *wk) {
    if (wk->frm_03 != 2) {
        pl_char_move(wk);
    }
    pl_rate_dir(wk);
    if ((wk->vel_y < 0) && (land_pos_ck((s32) wk) == 1)) {
        wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
        wk->air_flag = 0;
        ef_gr_set(wk, 0x58, 0);
        ef_sp_gr_hit_set(wk, 0x58, 0);
        land_pos_set(wk);
        catch_dm_calc(wk, 0x5B);
        wk->frm_time = 1;
        pl_char_move(wk);
        CpSnd_cm_vo_Req(wk, 0x34);
        CpSnd_cm_vo_Req(wk->opp, 5);
    }
}

 catch_out();
void pl0c_flt3(s32 a0) {
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x3B0);
    M2C_FIELD(a0, s8 *, 0x3C7) = (s8) (M2C_FIELD(a0, s8 *, 0x3C7) + 1);
    M2C_FIELD(a0, s8 *, 0x157) = 1;
    M2C_FIELD(temp_a2, s8 *, 0x1D2) = 1;
    catch_out(a0, 0x60, (s32) temp_a2);
    M2C_FIELD(a0, s32 *, 0x90) = 0x13000;
    M2C_FIELD(a0, s32 *, 0x98) = 0;
    M2C_FIELD(a0, s32 *, 0x94) = 0x80000;
    M2C_FIELD(a0, s32 *, 0x9C) = 0xFFFF5000;
}

void pl0c_flt4();
void pl0c_flt4(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->frm_time = 1;
        pl_char_move(wk);
    }
    pl_rate_dir(wk);
    if ((wk->vel_y < 0) && (land_pos_ck((s32) wk) == 1)) {
        wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

void pl0c_csp(PLW *wk) {
    pl16_csp_tbl__672[(s8) wk->unk_3C7]();
}

void pl0c_csp0();
void pl0c_csp0(PLW *wk) {
    u8 temp_a1;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        temp_a1 = (s8) wk->unk_3C7 + 1;
        wk->unk_3C7 = temp_a1;
        wk->air_flag = 1;
        wk->vel_x = 0x40000;
        wk->acc_x = -0x800;
        wk->vel_y = 0x48000;
        wk->acc_y = -0x3800;
        catch_hosei0(wk);
        return;
    }
    pl_char_move(wk);
    catch_hosei1(wk);
}

void pl0c_csp1();
void pl0c_csp1(PLW *wk) {
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) != 0) {
            wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_land_sd(wk);
            wk->frm_time = 1;
            pl_char_move(wk);
            catch_hosei0(wk);
            ef_sp_gr_hit_set(wk, -0x30, 0);
            return;
        }
        goto block_4;
    }
block_4:
    pl_rate_dir(wk);
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    catch_hosei0(wk);
}

M2C_UNK catch_dm_calc(PLW *, M2C_UNK);
void pl0c_csp2();
void pl0c_csp2(PLW *wk) {
    wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
    wk->unk_1B1[1] = 0;
    cam_shake_set(0U);
    ef_gr_set(wk, -0x40, -8);
    wk->down_flag = 1;
    wk->unk_3C0[0] = 0x10;
    catch_dm_calc(wk, 0x5A);
    CpSnd_cm_vo_Req(wk, 5);
    catch_hosei0(wk);
    CpSnd_cm_vo_Req(wk, 0x34);
}

 catch_out();
void pl0c_csp3(s32 a0) {
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x3B0);
    M2C_FIELD(a0, u8 *, 0x3C0) -= 1;
    if ((s32) M2C_FIELD(a0, u8 *, 0x3C0) <= 0) {
        M2C_FIELD(a0, s8 *, 0x3C7) += 1;
        M2C_FIELD(temp_a2, s8 *, 0x1D2) = 1;
        catch_out(a0, 0x61, (s32) temp_a2);
        M2C_FIELD(a0, s32 *, 0x90) = 0xFFFE0000;
        M2C_FIELD(a0, s32 *, 0x98) = 0;
        M2C_FIELD(a0, s32 *, 0x94) = 0x50000;
        M2C_FIELD(a0, s32 *, 0x9C) = -0x3C00;
    }
}

void pl0c_csp4();
void pl0c_csp4(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_time = 1;
        pl_char_move(wk);
    }
    pl_rate_dir(wk);
    if (wk->vel_y >= 0) {
        pl_char_move(wk);
        return;
    }
    if (land_pos_ck((s32) wk) == 1) {
        pl_to_sit(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl16_les_tbl__719[])();
void pl0c_les();
void pl0c_les(PLW *wk) {
    pl16_les_tbl__719[(s8) wk->unk_3C7]();
}

void pl0c_les0();
void pl0c_les0(PLW *wk) {
    wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
    wk->crouch = 1;
    wk->atck_flag = 1;
    wk->acc_x = -0x3800;
    wk->vel_y = 0;
    wk->acc_y = 0;
}

void pl0c_les1();
void pl0c_les1(PLW *wk) {
    pl_rate_dir_x(wk);
    if (wk->vel_x < 0) {
        wk->acc_x = 0;
        wk->vel_x = 0;
    }
    if (wk->vel_x == 0) {
        wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
        wk->frm_time = 1;
        pl_char_move(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

void pl0c_les2();
void pl0c_les2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl16_miss_tbl__746[2])();
void pl0c_miss();
void pl0c_miss(PLW *wk) {
    pl16_miss_tbl__746[(s8) wk->unk_3C7]();
}

void pl0c_mis0();
void pl0c_mis0(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        return;
    }
    pl_char_move(wk);
}

void pl0c_mis1();
void pl0c_mis1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl16_str_tbl__765[])();
void pl0c_strike();
void pl0c_strike(PLW *wk) {
    pl16_str_tbl__765[(s8) wk->unk_3C7]();
}

void pl0c_str00();
void pl0c_str00(PLW *wk) {
    u8 temp_v1;

    wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
    wk->air_flag = 1;
    wk->hit_flag = 0;
    wk->atck_flag = 1;
    super_add(wk, 4);
    wk->strength = (*(u8 *)&wk->unk_3CA[3]);
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x40000;
        wk->acc_x = -0x1000;
block_10:
        break;
    case 1:
        wk->vel_x = 0x60000;
        wk->acc_x = -0x1800;
        goto block_10;
    case 2:
        wk->vel_x = 0x80000;
        wk->acc_x = -0x2000;
        goto block_10;
    }
    wk->vel_y = -0x40000;
    wk->acc_y = -0x8000;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x6A);
}

void pl0c_str01();
void pl0c_str01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->unk_3C7 = (s8) wk->unk_3C7 + 1;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl0c_str02();
void pl0c_str02(PLW *wk) {
    if (pl_jump_sub() != 0) {
        wk->unk_3C7 = 4;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x2C);
        return;
    }
    pl_char_move(wk);
}

void pl0c_str03();
void pl0c_str03(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck2(wk, -0x28) == 1) {
        wk->unk_3C7 = 4;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x2C);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0c_sp4_tbl__800[2])();
void pl0c_sp4();
void pl0c_sp4(PLW *wk) {
    pl0c_sp4_tbl__800[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl0c_sp40();
void pl0c_sp40(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

void pl0c_sp41();
void pl0c_sp41(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0c_sp5_tbl__816[])();
void pl0c_sp5();
void pl0c_sp5(PLW *wk) {
    pl0c_sp5_tbl__816[wk->step]();
}

void pl0c_sp50(PLW *wk);
void pl0c_sp50(PLW *wk) {
    wk->step += 1;
    wk->air_flag = 1;
    super_add(wk, 4);
    switch (wk->strength) {
    case 0:
        wk->vel_x = 0x34000;
        break;
    case 1:
        wk->vel_x = 0x42000;
        break;
    case 2:
        wk->vel_x = 0x50000;
        break;
    }
    wk->vel_y = -0x30000;
    wk->acc_y = -0x6000;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x29);
}

void pl0c_sp51();
void pl0c_sp51(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl0c_sp52();
void pl0c_sp52(PLW *wk) {
    if (pl_jump_sub() != 0) {
        wk->step = 4;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x2C);
        return;
    }
    pl_char_move(wk);
}

void pl0c_sp53();
void pl0c_sp53(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 4;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x2C);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0c_sp6_tbl__851[])();
void pl0c_sp6();
void pl0c_sp6(PLW *wk) {
    pl0c_sp6_tbl__851[wk->step]();
}

M2C_UNK combo_calc();
void pl0c_sp60();
void pl0c_sp60(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
}

void pl0c_sp61();
void pl0c_sp61(PLW *wk) {
    if (wk->frm_03 < 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x18, 0x20);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
extern u8 pl0c_sp62_tbl[];
void pl0c_sp62(PLW *wk);
void pl0c_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 >= 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
        wk->vel_x = (((s32 *)pl0c_sp62_tbl)[wk->strength]);
        wk->acc_x = -0x1000;
        wk->vel_y = 0;
        wk->acc_y = -0x1800;
        switch (wk->strength) {
        case 0:
            wk->unk_3C5[1] = 0xC;
            break;
        case 1:
            wk->unk_3C5[1] = 0x10;
            break;
        case 2:
        default:
            wk->unk_3C5[1] = 0x14;
            break;
        }
        CpSnd_cm_vo_Req(wk, 0x24);
    }
}

void pl0c_sp63();
void pl0c_sp63(PLW *wk) {
    pl_rate_dir_x(wk);
    wk->unk_3C5[1] -= 1;
    if (wk->unk_3C5[1] == 0) {
        wk->step += 1;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->air_flag = 0;
        wk->vel_x = 0x30000;
        wk->acc_x = -0x4000;
        wk->acc_y = 0;
        wk->vel_y = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x24);
        return;
    }
    pl_char_move(wk);
}

void pl0c_sp64();
void pl0c_sp64(PLW *wk) {
    pl_rate_dir_x(wk);
    if (wk->vel_x < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x25);
        return;
    }
    pl_char_move(wk);
}

void pl0c_sp65(PLW *wk);
void pl0c_sp65(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        wk->unk_3C0[0] = 5;
        wk->hit_flag = 0;
        switch (wk->strength) {
        case 0:
            wk->vel_x = 0x50000;
            break;
        case 1:
            wk->vel_x = 0x60000;
            break;
        case 2:
        default:
            wk->vel_x = 0x70000;
            break;
        }
        wk->acc_x = -0x3000;
        wk->acc_y = 0;
        wk->vel_y = 0;
    }
    pl_char_move(wk);
}

void pl0c_sp66(PLW *wk);
void pl0c_sp66(PLW *wk) {
    u8 temp_v1;

    pl_rate_dir_x(wk);
    if ((wk->frm_03 != 0) && (wk->hit_flag != 0)) {
        spike_bound_set(wk);
        return;
    }
    wk->hit_flag = 0;
    wk->unk_3C0[0] -= 1;
    if ((s32) wk->unk_3C0[0] <= 0) {
        wk->step += 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {
        case 0:
            wk->vel_y = 0x60000;
            break;
        case 1:
            wk->vel_y = 0x80000;
            break;
        case 2:
        default:
            wk->vel_y = 0xA0000;
            break;
        }
        wk->acc_y = -0x6000;
    }
    pl_char_move(wk);
}

void pl0c_sp67();
void pl0c_sp67(PLW *wk) {
    if ((wk->frm_03 != 0) && (wk->hit_flag != 0)) {
        spike_bound_set(wk);
        return;
    }
    wk->hit_flag = 0;
    if (wk->vel_x < 0) {
        wk->acc_x = 0;
        wk->vel_x = 0;
    }
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->vel_x = 0x8000;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
    }
    pl_rate_dir(wk);
    pl_char_move(wk);
}

void pl0c_sp68();
void pl0c_sp68(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_rate_dir(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4A);
    }
}

extern void (*pl0c_sp7_tbl__938[])();
void pl0c_sp7();
void pl0c_sp7(PLW *wk) {
    pl0c_sp7_tbl__938[wk->step]();
}

void pl0c_sp70();
void pl0c_sp70(PLW *wk) {
    wk->step += 1;
    wk->crouch = 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 0x36);
}

void pl0c_sp71();
void pl0c_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 < 0) {
        wk->step += 1;
        wk->timer = 9;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 9, 0x4C);
    }
}

void pl0c_sp72();
void pl0c_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 >= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

extern struct { s32 a; s32 b; } sp73_tbl[];
void pl0c_sp73();
void pl0c_sp73(PLW *wk) {
    s16 temp_v0;

    if (wk->oricom_timer != 0) {
        if (wk->strength == 0) {
            if (wk->hit_flag != 0) {
                wk->hit_flag = 0;
                temp_v0 = wk->timer - 1;
                wk->timer = temp_v0;
                if ((s16) temp_v0 == 0) {
                    wk->no_atk_flag = 1;
                }
            }
        }
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_y = sp73_tbl[wk->strength].a;
        wk->acc_y = sp73_tbl[wk->strength].b;
    }
}

void pl0c_sp74();
void pl0c_sp74(PLW *wk) {
    s16 temp_v0;

    if (wk->oricom_timer != 0) {
        if (wk->strength == 0) {
            if (wk->hit_flag != 0) {
                wk->hit_flag = 0;
                temp_v0 = wk->timer - 1;
                wk->timer = temp_v0;
                if ((s16) temp_v0 == 0) {
                    wk->no_atk_flag = 1;
                }
            }
        }
    }
    pl_rate_add_y(wk);
    if (wk->vel_y >= 0) {
        if (wk->is_cpu != 0) {
            if (Rnd() & 1) {
                wk->frm_time = 1;
            }
        } else if (wk->lever2_trg & 0x77F) {
            wk->frm_time = 1;
        }
    } else {
        wk->step += 1;
        wk->acc_y = -0x800;
        wk->no_atk_flag = 1;
        wk->timer = 0;
    }
    pl_char_move(wk);
}

void pl0c_sp75();
void pl0c_sp75(PLW *wk) {
    pl_rate_add_y();
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->acc_y = -0x5800;
        pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 0x37);
        return;
    }
    wk->timer = (s16) (wk->timer + 1);
    wk->timer = (s16) (wk->timer & 1);
    if (!(wk->wait_timer & 1)) {
        pl_char_move(wk);
    }
}

void pl0c_sp76();
void pl0c_sp76(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x63);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0c_spa_tbl__1011[])();
void pl0c_spa();
void pl0c_spa(PLW *wk) {
    pl0c_spa_tbl__1011[wk->step]();
}

void pl0c_spa0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x66);
}

void pl0c_spa1(PLW *wk);
void pl0c_spa1(PLW *wk) {
    char *p = (char *)&wk->unk_3C0[0];
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
        *p = 7;
        wk->vel_x = 0x50000;
        wk->acc_x = -0x3000;
    }
    pl_char_move(wk);
}

static void gc_bound_set();
static void gc_bound_set(PLW *wk) {
    wk->unk_19E[2] = 1;
    wk->step = 4;
    wk->vel_x = -0x18000;
    wk->acc_x = 0;
    wk->vel_y = 0xA0000;
    wk->acc_y = -0x8000;
    pl_char_set(wk, ANIM_KIND_SP, 0x68);
}


#include "common.h"
#include "plw.h"
void pl0c_spa2(PLW *wk) {
    if (wk->hit_flag == 0) {
        pl_rate_dir_x(wk);
        wk->unk_3C0[0] -= 1;
        if ((s32) wk->unk_3C0[0] <= 0) {
            wk->step += 1;
            wk->vel_y = 0x60000;
            wk->acc_y = -0x6000;
        }
        pl_char_move(wk);
        return;
    }
    gc_bound_set(wk);
}


#include "common.h"
#include "plw.h"
void pl0c_spa3(PLW *wk) {
    if (wk->hit_flag != 0) {
        gc_bound_set(wk);
        return;
    }
    pl_rate_dir();
    if (wk->vel_x < 0) {
        wk->acc_x = 0;
        wk->vel_x = 0;
    }
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->vel_x = 0x8000;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x67);
    }
    pl_char_move(wk);
}

void pl0c_spa4();
void pl0c_spa4(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x69);
        wk->frm_time += 3;
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0c_jnage_tbl1__1060[])();
extern void (*pl0c_jnage_tbl__1059[])();
extern void (*pl0c_nage_tbl1__1058[])();
extern void (*pl0c_nage_tbl__1057[])();
void pl0c_nage();
void pl0c_nage(PLW *wk) {
    if ((u8) wk->unk_1F8[0] != 0) {
        if (wk->unk_1DA[2] != 0) {
            pl0c_jnage_tbl1__1060[wk->step]();
            return;
        }
        pl0c_jnage_tbl__1059[wk->step]();
        return;
    }
    if (wk->unk_1DA[2] == 0) {
        pl0c_nage_tbl1__1058[wk->step]();
        return;
    }
    pl0c_nage_tbl__1057[wk->step]();
}

void pl0c_nage00();
void pl0c_nage00(PLW *wk) {
    wk->step += 1;
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x1D);
    catch_hosei1(wk);
}

void pl0c_nage01();
void pl0c_nage01(PLW *wk) {
    s8 temp_a2;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->vel_x = -0x10000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x7000;
        catch_hosei0(wk);
        return;
    }
    catch_hosei1(wk);
}

void pl0c_nage02();
void pl0c_nage02(PLW *wk) {
    if (wk->frm_03 != 2) {
        pl_char_move(wk);
    }
    pl_rate_dir(wk);
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            land_pos_set(wk);
            wk->frm_time = 1;
            pl_char_move(wk);
        }
    }
    catch_hosei0(wk);
}

void pl0c_nage03();
void pl0c_nage03(PLW *wk) {
    wk->step += 1;
    ef_sp_gr_hit_set(wk, 0x58, 0);
    wk->unk_1B1[1] = 0;
    cam_shake_set(0U);
    catch_dm_calc(wk, 0x5D);
    catch_hosei0(wk);
    CpSnd_cm_vo_Req(wk, 5);
    CpSnd_cm_vo_Req(wk, 0x34);
}

void pl0c_nage04();
void pl0c_nage04(PLW *wk) {
    s8 temp_a1;

    pl_char_move(wk);
    if (wk->frm_03 < 0) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->frm_03 = 0;
        wk->vel_x = 0x13000;
        wk->vel_y = 0x80000;
        wk->acc_x = 0;
        wk->acc_y = -0xB000;
        catch_hosei0(wk);
        catch_out(wk, 0xC7);
        return;
    }
    catch_hosei0(wk);
}

void pl0c_nage05();
void pl0c_nage05(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->frm_time = 1;
        pl_char_move(wk);
    }
    pl_rate_dir(wk);
    if ((wk->vel_y < 0) && (land_pos_ck((s32) wk) == 1)) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

void pl0c_nage10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x1E);
}

void pl0c_nage11();
void pl0c_nage11(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 < 0) {
            catch_hosei1(wk);
            return;
        }
        wk->step += 1;
        wk->frm_03 = 0;
    }
}

M2C_UNK catch_dm_calc(PLW *, M2C_UNK);
void pl0c_nage12();
void pl0c_nage12(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        ef_sp_gr_hit_set(wk, -0x40, 0);
        wk->unk_1B1[1] = 0;
        cam_shake_set(0U);
        catch_dm_calc(wk, 0x5C);
        CpSnd_cm_vo_Req(wk, 0x34);
        CpSnd_cm_vo_Req(wk, 5);
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

void pl0c_nage13();
void pl0c_nage13(PLW *wk) {
    if (wk->frm_03 < 0) {
        wk->step += 1;
        pl_char_move(wk);
        catch_hosei0(wk);
        catch_out(wk, 0x55);
        return;
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

extern s16 scroll_work[];
void pl0c_jnage00(PLW *wk);
void pl0c_jnage00(PLW *wk) {
    wk->step++;
    if (wk->is_cpu != 0) {
        if (wk->dir != 0) {
            if (wk->pos_x > scroll_work[3]) {
                wk->dir = 0;
            }
        } else {
            if (wk->pos_x < scroll_work[3]) {
                wk->dir = 1;
            }
        }
    } else if (wk->lever2 & 8) {
        wk->dir ^= 1;
    }

    pl_char_set(wk, ANIM_KIND_SP, 0x20);
    wk->timer = 0xC;
    wk->vel_y = 0;
    catch_hosei0(wk);
}

void pl0c_jnage01();
void pl0c_jnage01(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
    if (wk->timer <= 0) {
        wk->step += 1;
    }
    catch_hosei0();
}

void pl0c_jnage02();
void pl0c_jnage02(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x57);
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

void pl0c_jnage03();
void pl0c_jnage03(PLW *wk) {
    pl_rate_add_y();
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            pl_to_normal(wk);
            return;
        }
        goto block_4;
    }
block_4:
    pl_char_move(wk);
}

void pl0c_jnage10();
void pl0c_jnage10(PLW *wk) {
    wk->step += 1;
    wk->dir ^= 1;
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->vel_x = 0;
    wk->acc_y = -0x4000;
    wk->timer = 0xC;
    pl_char_set(wk, ANIM_KIND_SP, 0x1F);
    catch_hosei1(wk);
}

void pl0c_jnage11();
void pl0c_jnage11(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
    if (wk->timer <= 0) {
        wk->step += 1;
    }
    catch_hosei1();
}

void pl0c_jnage12();
void pl0c_jnage12(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_rate_dir(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        if (wk->frm_03 != 0) {
            wk->step += 1;
            wk->vel_x = 0x20000;
            wk->vel_y = 0x80000;
            wk->acc_x = 0;
            wk->acc_y = -0x6000;
            wk->unk_1B1[1] = 0;
            cam_shake_set(0U);
            ef_sp_gr_hit_set(wk, 0x30, -4);
            catch_dm_calc(wk, 0x5E);
            CpSnd_cm_vo_Req(wk, 0x34);
        }
    }
    catch_hosei0(wk);
}

void pl0c_jnage13();
void pl0c_jnage13(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 >= 0) {
        catch_hosei0(wk);
        return;
    }
    wk->step += 1;
    wk->frm_03 = 0;
    wk->air_flag = 1;
    catch_out(wk, 0x58);
}

void pl0c_jnage14();
void pl0c_jnage14(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_rate_dir(wk);
    if ((wk->vel_y < 0) && (land_pos_ck((s32) wk) == 1)) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl0c_suki_sit();
void pl0c_suki_sit(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
