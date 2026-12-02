#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
static void pl23_se_init();
void vs27_appear0();
#include "m2c.h"
static void pl23_se_set(PLW *a0);
void pl23_special();
void pl23_win0();
extern void (*pl23_sp0_tbl__404[])();
void pl23_sp0();
void pl23_sit_p01();
void pl23_sit_k01();
void pl23_nml_p01();
s32 pl_atck_move();
void pl23_nml_k01();
s32 efct23_set();
void pl23_init();
void em23_special();

void pl23_init(PLW *wk) {
    efct23_set();
}

extern void (*pl23_win_tbl__42[])();
void pl23_win();
void pl23_win(PLW *wk) {
    pl23_win_tbl__42[wk->step]();
}

void pl23_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl23_win1();
void pl23_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_00390610[];
void pl23_win2();
void pl23_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_00390610 + wk->win_pose) + 0x2C);
}

void pl23_win3();
void pl23_win3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->timer = (s16) wk->frm_03;
    }
}

void pl23_win4();
void pl23_win4(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v;
    if (temp_v0 == 0) {
        score_wait_wait(wk);
        return;
    }
    fa_wk_1C->v = (s16) (temp_v0 - 1);
    pl_char_move(wk);
}

extern void (*pl23_appear_tbl__75[])();
extern void (*vs04_appear_tbl__76[])();
extern void (*vs27_appear_tbl__77[])();
void pl23_appear();
void pl23_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if (temp_v1 == 4) {
        vs04_appear_tbl__76[wk->step]();
        return;
    }
    if (temp_v1 == 0x27) {
        vs27_appear_tbl__77[wk->step]();
        return;
    }
    pl23_appear_tbl__75[wk->step]();
}

void pl23_appear0();
void pl23_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl23_appear1();
void pl23_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

void pl23_appear2();
void pl23_appear2(PLW *wk) {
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

void vs04_appear0_00238EB0();
void vs04_appear0_00238EB0(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->unk_1B1[1] = 1;
    wk->vel_x = 0x18000;
    wk->acc_x = 0;
    wk->timer = 0x16;
    wk->timer2 = 0;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

M2C_UNK ef_phit_spe_ctr_set(PLW *, M2C_UNK, M2C_UNK);
void vs04_appear1_00238F20(PLW *wk);
void vs04_appear1_00238F20(PLW *wk) {
    PLW *temp_s0;
    s16 temp_a1;

    temp_s0 = wk->opp;
    if (Sys->unk_13F[3] == 0) {
        if (wk->timer <= 0) {
            temp_a1 = wk->timer2;
            switch (temp_a1) {
            case 0:
                wk->vel_x *= -4;
                wk->timer = 5;
                wk->timer2 += 1;
                ef_phit_spe_ctr_set(wk, -0x43, 0x58);
                Vib_req((s32) temp_s0->slot, 4);
                CpSnd_cm_vo_Req(wk, 0x2A);
                return;
            case 1:
                wk->vel_x = -(wk->vel_x / 4);
                wk->timer = 0x14;
                wk->timer2 += 1;
                return;
            case 2:
                wk->step += 1;
                pl_char_set(wk, ANIM_KIND_DM, 2);
                wk->vel_x = (wk->dir == 0) ? 0x30000 : -0x30000;
                wk->timer = 7;
                ef_phit_spe_ctr_set(wk, -0x43, 0x58);
                Vib_req((s32) temp_s0->slot, 4);
                CpSnd_cm_vo_Req(wk, 0x2A);
                return;
            }
        } else {
            pl_char_move(wk);
            if (wk->frm_02 != 0) {
                wk->timer -= 1;
                pl_rate_add_x(wk);
            }
        }
    }
}

extern u8 pl_init_pos_tbl[];
void vs04_appear2_002390A0();
void vs04_appear2_002390A0(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x3c]; s32 v; } *fa_wk_3C;
    s16 temp_v1;

    fa_wk_3C = (void *)wk;
    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1C->v;
    if (temp_v1 > 0) {
        fa_wk_1C->v = (s16) (temp_v1 - 1);
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        fa_wk_3C->v = *(s32 *)(pl_init_pos_tbl + (wk->slot * 0xC));
        wk->unk_1B1[1] = 0;
        fa_wk_1C->v = 0x66;
        pl_char_set(wk, ANIM_KIND_SP, 0x18);
    }
}

void vs27_appear0(PLW *wk) {
    wk->step += 1;
    wk->timer = 0x30;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void vs27_appear1();
void vs27_appear1(PLW *wk) {
    s16 temp_v0;

    if (Sys->unk_13F[3] == 0) {
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 <= 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x11);
            return;
        }
        pl_char_move(wk);
    }
}

void vs27_appear2(PLW *wk);
void vs27_appear2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        switch (wk->frm_03) {
        case 1:
            CpSnd_cm_vo_Req(wk, 0x2A);
            break;
        case 2:
            CpSnd_pl_vo_Req(wk, 0x2A);
            break;
        case 3:
            CpSnd_pl_vo_Req(wk, 0x1C);
            break;
        }
        wk->frm_03 = 0;
    }
    if ((s8)wk->frm_flags < 0) {
        wk->step += 1;
        wk->timer = 0x66;
        pl_char_set(wk, ANIM_KIND_SP, 0x18);
    }
}

extern void (*pl23_nk_tbl__166[2])();
extern void (*pl23_np_tbl__165[2])();
extern void (*pl23_sk_tbl__168[2])();
extern void (*pl23_sp_tbl__167[2])();
void pl23_atck();
void pl23_atck(PLW *wk) {
    if (wk->step == 0) {
        pl23_se_init();
    }
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl23_np_tbl__165[wk->step](wk);
        } else {
            pl23_nk_tbl__166[wk->step](wk);
        }
    } else {
        wk->crouch = 1;
        if ((u8) wk->is_kick == 0) {
            pl23_sp_tbl__167[wk->step](wk);
        } else {
            pl23_sk_tbl__168[wk->step](wk);
        }
    }
    pl23_se_set(wk);
}

void pl23_nml_p00();
void pl23_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x42) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl23_nml_p01(PLW *wk) {
    pl_atck_move();
}

void pl23_nml_k00();
void pl23_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x46) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl23_nml_k01(PLW *wk) {
    pl_atck_move();
}

void pl23_sit_p00();
void pl23_sit_p00(PLW *wk) {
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

void pl23_sit_p01(PLW *wk) {
    pl_atck_move();
}

void pl23_sit_k00();
void pl23_sit_k00(PLW *wk) {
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

void pl23_sit_k01(PLW *wk) {
    pl_atck_move();
}

void pl23_jatck_set(PLW *wk) {
    u8 temp_a0;
    u8 temp_a0_2;
    u8 temp_a0_3;
    u8 temp_a0_4;

    wk->step = 3;
    pl23_se_init();
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            temp_a0 = wk->strength;
            switch (temp_a0) {                      /* switch 1; irregular */
            case 0:                                 /* switch 1 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_LP);
                return;
            case 1:                                 /* switch 1 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_MP);
                return;
            case 2:                                 /* switch 1 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_HP);
                return;
            }
        } else {
            temp_a0_2 = wk->strength;
            switch (temp_a0_2) {                    /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_LK);
                return;
            case 1:                                 /* switch 2 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_MK);
                return;
            case 2:                                 /* switch 2 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_HK);
                return;
            }
        }
    } else if ((u8) wk->is_kick == 0) {
        temp_a0_3 = wk->strength;
        switch (temp_a0_3) {                        /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_LP);
            return;
        case 1:                                     /* switch 3 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_MP);
            return;
        case 2:                                     /* switch 3 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_HP);
            return;
        }
    } else {
        temp_a0_4 = wk->strength;
        switch (temp_a0_4) {                        /* switch 4; irregular */
        case 0:                                     /* switch 4 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_LK);
            return;
        case 1:                                     /* switch 4 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_MK);
            return;
        case 2:                                     /* switch 4 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_HK);
        }
    }
}


s32 cmd_gc23_ck();
static s32 cmd_golf_ck(s32 arg0);
static s32 cmd_guard_ck(s32 arg0);
static s32 cmd_kaiten_ck(s32 arg0);
static s32 cmd_kisyu_ck(s32 arg0);
s32 cmd_provoke_ck_00239CE0(s32);
static s32 cmd_sp_kaiten_ck(s32 arg0);
static s32 cmd_sp_ranbu_ck_002398C0(PLW *arg0);
static s32 cmd_tsuki_ck(s32 arg0);
void pl23_special_ck();
void pl23_special_ck(s32 arg0) {
    if ((cmd_sp_ranbu_ck_002398C0((PLW *) arg0) == 0) && (cmd_sp_kaiten_ck(arg0) == 0) && (cmd_golf_ck(arg0) == 0) && (cmd_guard_ck(arg0) == 0) && (cmd_kaiten_ck(arg0) == 0) && (cmd_kisyu_ck(arg0) == 0) && (cmd_tsuki_ck(arg0) == 0) && (cmd_provoke_ck_00239CE0(arg0) == 0)) {
        cmd_gc23_ck(arg0);
    }
}

s32 cmd_23623p_check(PLW *, s8 *);
static s32 cmd_sp_ranbu_ck_002398C0(PLW *arg0) {
    s32 input_result;
    s8 *temp_s0;

    temp_s0 = (void *) ((s32)arg0 + 0x2F0);
    input_result = cmd_23623p_check((PLW *)arg0, temp_s0);
    if (input_result == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_EAG_UNION_JACK_PLATINUM;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_sp_kaiten_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x2E8);
    if (cmd_214214p_check((PLW *) arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_kaiten_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C0;
    if (cmd_214p_check((PLW *) arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, (s32 *) temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_golf_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_623p_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_guard_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (cmd_236p_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_kisyu_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C8);
    if (cmd_214k_check((PLW *)arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((PLW *)arg0) == 1)) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_tsuki_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_41236k_check((PLW *)arg0, temp_s0) == 1 &&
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
s32 cmd_provoke_ck_00239CE0(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc23_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 8;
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

s32 em_super_ck();
s32 em23_special_ck();
s32 em23_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 7:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return 1;
    case 5:
    case 6:
        return em_super_ck();
    default:
        return 0;
    }
}

void em23_special(PLW *wk) {
    pl23_special(wk);
}

extern void (*pl23_sp_tbl__399[])();
void pl23_special(PLW *wk) {
    pl23_sp_tbl__399[(u16) wk->sp_id]();
}

void pl23_sp0(PLW *wk) {
    pl23_sp0_tbl__404[wk->step]();
}

void pl23_sp00(PLW *wk);
void pl23_sp00(PLW *wk) {
    s32 var_v0;
    u8 temp_v1;
    PLW *hp_opp = wk->opp;

    wk->step += 1;
    wk->timer = wk->strength + 1;
    temp_v1 = wk->strength;
    if (temp_v1 != 2) {
        var_v0 = 0x10000;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0;
            break;
        case 1:
            wk->vel_x = var_v0;
            goto block_8;
        }
    } else {
        var_v0 = 0x18000;
        wk->vel_x = var_v0;
block_8:;
    }
    wk->acc_x = 0;
    if ((s32) hp_opp->em_level >= 0x12) {
        wk->unk_196[2] = 1;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
    pl23_se_init(wk);
}

void pl23_sp01();
void pl23_sp01(PLW *wk) {
    s16 temp_v1;

    if (wk->frm_02 != 0) {
        pl_rate_dir_x(wk);
    }
    pl_char_move(wk);
    pl23_se_set(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
        }
    }
}

extern void (*pl23_sp1_tbl__429[])();
void pl23_sp1();
void pl23_sp1(PLW *wk) {
    pl23_sp1_tbl__429[wk->step]();
}

void pl23_sp10();
void pl23_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

void pl23_sp11();
void pl23_sp11(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x3C000;
            wk->vel_y = 0x60000;
            wk->acc_y = -0x7000;
block_11:
            break;
        case 1:
            wk->vel_x = 0x4C000;
            wk->vel_y = 0x68000;
            wk->acc_y = -0x7000;
            goto block_11;
        case 2:
            wk->vel_x = 0x60000;
            wk->vel_y = 0x80000;
            wk->acc_y = -0x8000;
            goto block_11;
        }
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        CpSnd_cm_vo_Req(wk, 0x3C);
        CpSnd_pl_vo_Req(wk, 0x1B);
    }
}

void pl23_sp12();
void pl23_sp12(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
        CpSnd_pl_vo_Req(wk, 0x2A);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl23_sp2_tbl__457[])();
void pl23_sp2();
void pl23_sp2(PLW *wk) {
    pl23_sp2_tbl__457[wk->step]();
}

void pl23_sp20(PLW *wk);
void pl23_sp20(PLW *wk) {
    wk->step += 1;
    switch (wk->strength) {
    case 0:
        wk->vel_x = 0x60000;
        break;
    case 1:
        wk->vel_x = 0xC0000;
        break;
    case 2:
        wk->vel_x = 0xC0000;
        break;
    }
    wk->acc_x = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
}

void pl23_sp21();
void pl23_sp21(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        CpSnd_cm_vo_Req(wk, 0x3E);
        CpSnd_pl_vo_Req(wk, 0xC);
        CpSnd_pl_vo_Req(wk, 0x28);
    }
}

M2C_UNK pl_rate_dir_x(PLW *);
void pl23_sp22();
void pl23_sp22(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir_x(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
    }
}

void pl23_sp23();
void pl23_sp23(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    switch (temp_a0) {                              /* irregular */
    case 2:
        CpSnd_pl_vo_Req(wk, 0x19);
        /* fallthrough */
    case 3:
        CpSnd_pl_vo_Req(wk, 0x28);
        break;
    case 4:
        wk->step += 1;
        CpSnd_pl_vo_Req(wk, 0x19);
        CpSnd_pl_vo_Req(wk, 0x2A);
        break;
    }
    wk->frm_03 = 0;
}

extern void (*pl23_sp3_tbl__490[])();
void pl23_sp3();
void pl23_sp3(PLW *wk) {
    pl23_sp3_tbl__490[wk->step]();
}

void pl23_sp30();
void pl23_sp30(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->unk_3C0[0] = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
}

void pl23_sp31();
void pl23_sp31(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        CpSnd_pl_vo_Req(wk, 0x2A);
    }
    if (wk->frm_03 == 3) {
        wk->frm_03 = 0;
        wk->step += 1;
        if (wk->unk_3C0[0] == 1) {
            CpSnd_pl_vo_Req(wk, 0x1C);
            wk->unk_3C0[0] = 0;
        }
    }
}

M2C_UNK pshl23_set(PLW *, PLW *);
void pl23_golf_set();
void pl23_golf_set(PLW *wk, PLW *atk) {
    wk->atck_flag = 1;
    wk->unk_3C0[0] = 1;
    CpSnd_cm_vo_Req(wk, 0x2A);
    pshl23_set(wk, atk);
    if (atk->unk_14F[1] == 0) {
        if (atk->unk_17C[0] != 0) {
            goto block_3;
        }
    } else {
block_3:
        atk->vital = -1;
        atk->routine_0 = 2;
        atk->routine_1 = 0;
        atk->unk_14F[1] = 0;
        atk->unk_17C[0] = 0;
    }
}

extern void (*pl23_sp4_tbl__516[])();
void pl23_sp4();
void pl23_sp4(PLW *wk) {
    pl23_sp4_tbl__516[wk->step]();
}

void pl23_sp40();
void pl23_sp40(PLW *wk) {
    wk->step += 1;
    wk->timer = 0x10;
    wk->timer2 = 0x3C;
    super_add(wk, 4);
    wk->unk_3C0[0] = 0;
    wk->unk_3C0[1] = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
}

extern u16 sp4key_tbl__525[3];
void pl23_sp41(PLW *wk);
void pl23_sp41(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;

    pl_char_move(wk);
    if ((wk->unk_3C0[0] == 0) && (wk->frm_03 == 1)) {
        wk->frm_03 = 0;
        wk->unk_3C0[0] = 1;
        CpSnd_pl_vo_Req(wk, 0x2B);
        CpSnd_pl_vo_Req(wk, 6);
    }
    if (wk->lever_act & sp4key_tbl__525[wk->strength]) {
        ;
    } else {
        wk->timer2 = 0;
    }
    temp_v1 = wk->timer;
    if (temp_v1 != 0) {
        wk->timer = temp_v1 - 1;
    } else {
        temp_v1_2 = wk->timer2;
        if (temp_v1_2 != 0) {
            wk->timer2 = temp_v1_2 - 1;
        }
    }
    if ((wk->timer | wk->timer2) == 0) {
        wk->step += 1;
        wk->timer2 = 0;
        wk->timer = 0;
        CpSnd_pl_vo_Req(wk, 0x2C);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
    }
}

void pl23_sp42();
void pl23_sp42(PLW *wk) {
    pl_suki_move();
    if (wk->frm_03 == 1) {
        CpSnd_pl_vo_Req(wk, 0x2A);
        if (wk->unk_3C0[1] == 0) {
            CpSnd_pl_vo_Req(wk, 0xA);
        }
        wk->frm_03 = 0;
        wk->unk_3C0[0] = 0;
        wk->unk_3C0[1] = 0;
    }
}

void pl23_gatck_set();
void pl23_gatck_set(PLW *wk) {
    PLW *temp_a2;

    temp_a2 = wk->opp;
    wk->unk_3C0[1] = 1;
    wk->hit_flag = -1;
    wk->hitstop = 0xC;
    temp_a2->hitstop2 = 0x16;
    ef_gcancel_set();
    CpSnd_pl_vo_Req(wk, 0x1A);
    pl_atemi_sd(wk);
}

extern void (*pl23_sp5_tbl__554[])();
void pl23_sp5();
void pl23_sp5(PLW *wk) {
    pl23_sp5_tbl__554[wk->step](wk);
    pl23_se_set(wk);
}

void pl23_sp50();
void pl23_sp50(PLW *wk) {
    wk->step += 1;
    wk->timer = (s16) (wk->strength + 3);
    pl23_se_init();
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1C);
}

void pl23_sp51();
void pl23_sp51(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x28, 0x60);
    }
}

M2C_UNK super_time_set(PLW *);
void pl23_sp52();
void pl23_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl23_sp53();
void pl23_sp53(PLW *wk) {
    s16 temp_v1;
    s8 var_v0;

    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        efct23_smoke_set(wk);
    }
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->hit_flag = 0;
            if (wk->strength == 2) {
                var_v0 = 4;
            } else {
                var_v0 = 6;
            }
            wk->step = var_v0;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1F);
        }
    }
}

void pl23_sp54();
void pl23_sp54(PLW *wk) {
    PLW *hp_opp = wk->opp;
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        if (wk->hit_flag == 1) {
            wk->step += 1;
            hp_opp->juggle_cnt = 0;
            ok_catch(wk);
            pl_char_set(wk, ANIM_KIND_SP, 0x22);
            catch_hosei0(wk);
            CpSnd_pl_vo_Req(wk, 0x19);
        } else {
            wk->step = 6;
        }
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->hit_flag = 0;
    }
    pl_char_move(wk);
}

void pl23_sp55();
void pl23_sp55(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->step += 1;
        wk->hit_flag = 0;
        catch_out(wk, 0x38);
        return;
    }
    catch_hosei0(wk);
}

M2C_UNK ef_phit_sup_set(PLW *, M2C_UNK, M2C_UNK);
void pl23_sp57();
void pl23_sp57(PLW *wk) {
    pl_suki_move();
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        ef_phit_sup_set(wk, 8, 0xBE);
    }
}

extern void (*pl23_sp6_tbl__616[])();
void pl23_sp6();
void pl23_sp6(PLW *wk) {
    pl23_sp6_tbl__616[wk->step]();
}

M2C_UNK combo_calc();
void pl23_sp60();
void pl23_sp60(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x23);
    pl23_se_init(wk);
}

void pl23_sp61();
void pl23_sp61(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 1) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0xC, 0x44);
    }
}

void pl23_sp62();
void pl23_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl23_sp63(PLW *wk);
void pl23_sp63(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    pl23_se_set(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 != 0) {
        if (wk->dir == 0) { wk->pos_x -= (s8)temp_a0; } else { wk->pos_x += (s8)temp_a0; }
        wk->frm_03 = 0;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x26);
    }
}

void pl23_sp64();
void pl23_sp64(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 1) {
        wk->step += 1;
        wk->frm_02 = 0;
        wk->vel_x = 0x120000;
        wk->acc_x = 0;
    }
}

void pl23_sp65();
void pl23_sp65(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir_x(wk);
    if (wk->frm_02 == 1) {
        wk->step += 1;
        wk->frm_02 = 0;
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
}

void pl23_sp66(PLW *wk);
void pl23_sp66(PLW *wk) {
    s8 temp_v1;

    pl_suki_move();
    temp_v1 = wk->frm_03;
    if (temp_v1 != 0) {
        if (wk->dir == 0) { wk->pos_x -= (s8)temp_v1; } else { wk->pos_x += (s8)temp_v1; }
        wk->frm_03 = 0;
    }
    pl23_se_set(wk);
}

extern void (*pl23_sp7_tbl__672[])();
void pl23_sp7();
void pl23_sp7(PLW *wk) {
    pl23_sp7_tbl__672[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl23_sp70();
void pl23_sp70(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    wk->timer = 0x66;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x18);
}

void pl23_sp71();
void pl23_sp71(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x19);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl23_sp7_tbl__688[2])();
void pl23_sp8();
void pl23_sp8(PLW *wk) {
    pl23_sp7_tbl__688[wk->step]();
}

void pl23_sp80();
void pl23_sp80(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x29);
    pl23_se_init(wk);
}

void pl23_sp81();
void pl23_sp81(PLW *wk) {
    pl_suki_move();
    pl23_se_set(wk);
}

extern void (*pl23_nage_tbl__705[])();
void pl23_nage();
void pl23_nage(PLW *wk) {
    pl23_nage_tbl__705[wk->step](wk);
    catch_hosei0(wk);
}

void pl23_nage0();
void pl23_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x1A);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x1B);
}

void pl23_nage1();
void pl23_nage1(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a0;

    temp_s0 = wk->opp;
    if (wk->frm_03 == 1) {
        if (wk->unk_1DA[2] == 0) {
            wk->step += 2;
            wk->unk_1F2[3] = -1;
            catch_out(wk, 0x34);
            return;
        }
        wk->step += 1;
        catch_out(wk, 0x35);
        return;
    }
    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 0x10) {
        switch (temp_a0) {                          /* irregular */
        case 16:
            CpSnd_cm_vo_Req(wk, 0x32);
            ef_gr_hit_set(wk, -0x20, 0);
            Vib_req((s32) temp_s0->slot, 3);
            break;
        case 17:
            CpSnd_pl_vo_Req(wk, 0x2A);
            CpSnd_pl_vo_Req(wk, 8);
            break;
        case 18:
            CpSnd_cm_vo_Req(wk, 6);
            ef_phit_set(wk, -0x20, 0x10);
            catch_dm_calc(wk, 0x52);
            ef_sp_gr_hit_set(wk, -0x20, 0);
            break;
        case 19:
            ef_phit_set(wk, -0x10, 0x40);
            break;
        }
        wk->frm_03 = 0;
    }
}

void pl23_nage2();
void pl23_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl23_nage3();
void pl23_nage3(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x2B);
    }
}

void pl23_nage4(PLW *wk);
void pl23_nage4(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir == 0) {
            wk->pos_x -= temp_a0;
        } else {
            wk->pos_x += (s8) temp_a0;
        }
        wk->frm_02 = 0;
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

static void pl23_se_init(PLW *wk) {
    M2C_FIELD(wk, s32 *, 0x3C0) = 0;
}

static void pl23_se_set(PLW *a0) {
    void *temp_a2;
    void **slot = (void **)((u8 *)a0 + 0x3C0);

    temp_a2 = a0->frame;
    if (M2C_FIELD(temp_a2, u8 *, 0xC) != 0) {
        if (temp_a2 != *slot) {
            *slot = temp_a2;
            CpSnd_pl_vo_Req(a0, (s32) M2C_FIELD(a0->frame, u8 *, 0xC), (s32)temp_a2);
        }
    } else {
        *slot = 0;
    }
}
