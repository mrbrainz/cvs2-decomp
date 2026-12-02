#include "common.h"
#include "plw.h"
void vs16_appear0();
void pl29_win0();
static void pl29_sp6_key_ck();
extern void (*pl29_sp0_tbl__552[])();
void pl29_sp0();
s32 lk_sp_ck_0024C520();
s32 hp_sp_ck_0024C540();
#include "m2c.h"
void pl29_special(PLW *wk);
void pl29_sit_p01();
void pl29_sit_k01();
void pl29_nml_p01();
s32 pl_atck_move();
void pl29_nml_k01();
s32 efct29_set();
void pl29_init();
void em29_special();

void pl29_init(PLW *wk) {
    wk->unk_3C9 = 0;
    efct29_set();
}

extern void (*pl29_win_tbl__42[])();
void pl29_win();
void pl29_win(PLW *wk) {
    pl29_win_tbl__42[wk->step]();
}

void pl29_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl29_win1();
void pl29_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl29_win2(PLW *arg0);
void pl29_win2(PLW *arg0) {
    s32 var_a2;
    u8 temp_v1;
    void *temp_a3;

    temp_a3 = (u8 *)arg0 + 0x3C0;
    if ((Sys->unk_03B[0xC6] == 0) && (Sys->unk_03B[0xD9] == 0)) {
        arg0->unk_020 = 0;
        arg0->timer = 3;
        var_a2 = 0x2C;
        arg0->timer2 = 0x3C;
        goto block_13;
    }
    temp_v1 = M2C_FIELD(temp_a3, u8 *, 9);
    switch (temp_v1) {                              /* irregular */
    case 7:
        var_a2 = 0x2E;
        arg0->unk_020 = 2;
        break;
    case 6:
    case 8:
    case 9:
        var_a2 = 0x2F;
        arg0->unk_020 = 3;
        break;
    default:
        arg0->unk_020 = 1;
        var_a2 = 0x2D;
        arg0->timer2 = 0x3C;
block_13:;
        break;
    }
    arg0->step += 1;
    M2C_FIELD(temp_a3, s8 *, 8) = 0;
    M2C_FIELD(temp_a3, u8 *, 9) = 0U;
    pl_char_set(arg0, ANIM_KIND_SYS, var_a2);
}

extern void (*win_move_tbl__72[])();
void pl29_win3();
void pl29_win3(PLW *wk) {
    win_move_tbl__72[wk->unk_020]();
}

void pl29_win_type0(PLW *arg0);
void pl29_win_type0(PLW *arg0) {
    struct { s8 p[0x8]; u8 v; } *fa_temp_s0_8;
    s16 temp_v0;
    s16 temp_v1;
    void *temp_s0;

    temp_v0 = arg0->timer2;
    temp_s0 = (u8 *)arg0 + 0x3C0;
    fa_temp_s0_8 = (void *)temp_s0;
    if (temp_v0 != 0) {
        arg0->timer2 = temp_v0 - 1;
    }
    if (fa_temp_s0_8->v == 0) {
        pl_char_move(arg0);
        if (arg0->frm_03 == 1) {
            temp_v1 = arg0->timer - 1;
            arg0->timer = temp_v1;
            if ((s16) temp_v1 == 0) {
                fa_temp_s0_8->v++;
                pl_char_set(arg0, ANIM_KIND_SYS, 0x53);
            }
            arg0->frm_03 = 0;
        }
    } else {
        if (arg0->timer2 == 0) {
            score_wait_wait(arg0);
            return;
        }
        pl_char_move(arg0);
    }
}

void pl29_win_type1(PLW *arg0);
void pl29_win_type1(PLW *arg0) {
    s16 temp_v0;
    u8 temp_a1;
    void *temp_s0;

    temp_a1 = arg0->unk_3C8[0];
    temp_s0 = (u8 *)arg0 + 0x3C0;
    switch (temp_a1) {                              /* irregular */
    case 0:
        pl_char_move(arg0);
        if (arg0->frm_03 == 1) {
            M2C_FIELD(temp_s0, u8 *, 8) += 1;
            arg0->frm_03 = 0;
            arg0->timer2 = 0x2A;
            return;
        }
        break;
    case 1:
        temp_v0 = arg0->timer2;
        if (temp_v0 <= 0) {
            score_wait_wait(arg0);
            return;
        }
        arg0->timer2 = temp_v0 - 1;
        pl_char_move(arg0);
        break;
    }
}

M2C_UNK pls29_set(PLW *, M2C_UNK, M2C_UNK);
void pl29_win_type2(PLW *arg0);
void pl29_win_type2(PLW *arg0) {
    struct { s8 p[0xa]; u8 v; } *fa_temp_s1_A;
    struct { s8 p[0x8]; u8 v; } *fa_temp_s1_8;
    s16 temp_v1;
    void *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x3C0;

    fa_temp_s1_8 = (void *)temp_s1;
    fa_temp_s1_A = (void *)temp_s1;
    pl_char_move(arg0);
    if (fa_temp_s1_8->v == 0) {
        if (arg0->frm_03 == 1) {
            arg0->timer = 0xB4;
            fa_temp_s1_8->v++;
            fa_temp_s1_A->v = 0U;
            pls29_set(arg0, 2, 0);
        }
    } else if (fa_temp_s1_A->v == 0) {
        temp_v1 = arg0->timer - 1;
        arg0->timer = temp_v1;
        if ((s16)temp_v1 <= 0) {
            goto block_6;
        }
    } else {
block_6:
        score_wait_set(arg0);
    }
}

void pl29_win_type3(PLW *arg0);
void pl29_win_type3(PLW *arg0) {
    s16 temp_v1;
    u8 temp_a2;
    u8 *w;

    w = arg0->unk_3C0;
    pl_char_move(arg0);
    temp_a2 = w[8];
    switch (temp_a2) {
    case 0:
        if (arg0->frm_03 == 1) {
            w[8] = temp_a2 + 1;
            arg0->timer = 0x30;
            pls29_set(arg0, 3, 0);
        }
        break;
    case 1:
        temp_v1 = arg0->timer - 1;
        arg0->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            w[8]++;
            pl_char_set(arg0, ANIM_KIND_SYS, 0x54);
        }
        break;
    case 2:
        if (arg0->frm_03 == 1) {
            w[8] = temp_a2 + 1;
            arg0->timer = 0x90;
        }
        break;
    case 3:
        if (arg0->timer == 0) {
            if ((s8) arg0->frm_flags < 0) {
                score_wait_set(arg0, 3, temp_a2);
            }
        } else {
            arg0->timer--;
        }
        break;
    }
}

extern void (*pl29_appear_tbl__137[])();
extern void (*vs16_appear_tbl__138[])();
void pl29_appear();
void pl29_appear(PLW *wk) {
    if (wk->opp->char_id == CHAR_GEE) {
        vs16_appear_tbl__138[wk->step]();
        return;
    }
    pl29_appear_tbl__137[wk->step]();
}

void pl29_appear0();
void pl29_appear0(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if ((wk->slot == Sys->unk_03B[0xD6]) && (temp_a1->char_id != CHAR_TER)) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl29_appear1(PLW *wk);
void pl29_appear1(PLW *wk) {
    __typeof__(wk->opp) opp = wk->opp;
    s32 var_a1;

    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        if (opp->char_id == CHAR_TER) {
            var_a1 = 1;
        } else {
            var_a1 = 0;
        }
        pl_speech(wk, var_a1);
        pl_char_move(wk);
    }
}

void pl29_appear2();
void pl29_appear2(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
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
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        if (temp_s0->char_id == CHAR_TER) {
            pl_speech(wk, 2);
            return;
        }
        CpSnd_pl_vo_Req(wk, 0x30);
    }
}

void vs16_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

void vs16_appear1();
void vs16_appear1(void *a0) {
    if (Sys->unk_13F[3] == 0) {
        M2C_FIELD(a0, s8 *, 7) = (s8) (M2C_FIELD(a0, s8 *, 7) + 1);
        M2C_FIELD(a0, s16 *, 0x1C) = 0xC2;
        pl_speech(a0, (void *)3);
    }
}

void vs16_appear2();
void vs16_appear2(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v;
    if (temp_v0 != 0) {
        fa_wk_1C->v = (s16) (temp_v0 - 1);
    }
    if (wk->frm_03 == 1) {
        if (fa_wk_1C->v == 0) {
            wk->step += 1;
            fa_wk_1C->v = 0x2A;
            CpSnd_pl_vo_Req(wk, 9);
            pl_char_set(wk, ANIM_KIND_SYS, 0x52);
            return;
        }
        goto block_6;
    }
block_6:
    pl_char_move(wk);
}

void vs16_appear3();
void vs16_appear3(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v;
    if (temp_v0 != 0) {
        fa_wk_1C->v = (s16) (temp_v0 - 1);
    }
    if (((s8) wk->frm_flags < 0) && (fa_wk_1C->v == 0)) {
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

extern void (*pl29_nk_tbl__209[])();
extern void (*pl29_np_tbl__208[2])();
extern void (*pl29_sk_tbl__211[2])();
extern void (*pl29_sp_tbl__210[])();
void pl29_atck();
void pl29_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl29_np_tbl__208[wk->step]();
            return;
        }
        pl29_nk_tbl__209[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl29_sp_tbl__210[wk->step]();
        return;
    }
    pl29_sk_tbl__211[wk->step]();
}

void pl29_nml_p00();
void pl29_nml_p00(void *arg0, s32 arg1) {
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

void pl29_nml_p01(PLW *wk) {
    pl_atck_move();
}

void pl29_nml_k00();
void pl29_nml_k00(PLW *wk) {
    s32 saved_reg_s1;
    s32 var_s1;
    u8 temp_a1;

    var_s1 = saved_reg_s1;
    wk->step += 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {                              /* irregular */
    case 0:
        if (wk->target_dist < 0x30) {
            var_s1 = 6;
        } else {
            var_s1 = 7;
        }
        break;
    case 1:
        if (wk->lever_act & 4) {
            wk->step = 2;
            wk->vel_x = 0x10000;
            var_s1 = 0x1E;
            wk->acc_x = 0;
            pl_rate_dir_x(wk);
        } else {
            if (wk->target_dist < 0x30) {
                var_s1 = 8;
            } else {
                var_s1 = 9;
            }
        }
        break;
    case 2:
        if (wk->target_dist < 0x34) {
            var_s1 = 0xA;
        } else {
            var_s1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) wk, var_s1);
}

void pl29_nml_k01(PLW *wk) {
    pl_atck_move();
}

M2C_UNK pl_rate_dir_x(PLW *);
void pl29_nml_k02();
void pl29_nml_k02(PLW *wk) {
    pl_atck_move();
    if (wk->frm_03 == 1) {
        pl_rate_dir_x(wk);
    }
}

void pl29_sit_p00();
void pl29_sit_p00(PLW *wk) {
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
        wk->step = 2;
        wk->vel_x = 0xC0000;
        wk->acc_x = -0x3C000;
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HP);
        break;
    }
}

void pl29_sit_p01(PLW *wk) {
    pl_atck_move();
}

void pl29_sit_p02();
void pl29_sit_p02(PLW *wk) {
    pl_atck_move();
    if (wk->frm_03 == 1) {
        if (wk->vel_x < 0) {
            wk->vel_x = 0;
            wk->acc_x = 0;
        }
        pl_rate_dir_x(wk);
    }
}

void pl29_sit_k00();
void pl29_sit_k00(PLW *wk) {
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

void pl29_sit_k01(PLW *wk) {
    pl_atck_move();
}

void pl29_jatck_set(PLW *wk);
void pl29_jatck_set(PLW *wk) {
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

static s32 cmd_crack_ck(s32 arg0);
s32 cmd_gc29_ck();
static s32 cmd_hard_ck(s32 arg0);
s32 cmd_provoke_ck_0024C920(s32);
static s32 cmd_rage_ck(s32 arg0);
static s32 cmd_reppu_ck_0024C5F0(s32 arg0);
static s32 cmd_sinku_ck(s32 arg0);
static s32 cmd_sp_rage_ck(PLW *arg0);
static s32 cmd_sp_rave_ck(s32 arg0);
static s32 cmd_sp_rave_ck2(PLW *wk);
static s32 cmd_sp_shine_ck(s32 arg0);
static s32 cmd_tackle_ck(s32 arg0);
void pl29_special_ck();
void pl29_special_ck(s32 arg0) {
    if ((cmd_sp_rage_ck((PLW *) arg0) == 0) && (cmd_sp_shine_ck(arg0) == 0) && (cmd_sp_rave_ck(arg0) == 0) && (cmd_sp_rave_ck2((PLW *) arg0) == 0) && (cmd_sinku_ck(arg0) == 0) && (cmd_tackle_ck(arg0) == 0) && (cmd_rage_ck(arg0) == 0) && (cmd_reppu_ck_0024C5F0(arg0) == 0) && (cmd_hard_ck(arg0) == 0) && (cmd_crack_ck(arg0) == 0) && (cmd_provoke_ck_0024C920(arg0) == 0)) {
        cmd_gc29_ck(arg0);
    }
}

static s32 cmd_sp_rage_ck(PLW *arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) ((u8 *)arg0 + 0x2F0);
    if (cmd_236236p_check(arg0, temp_s1) == 1) {
        if (arg0->shell_cnt != 0) {
            return 0;
        }
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_ROK_RAISING_A_STORM;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s1);
            return 1;
        }
block_7:
        /* Duplicate return node #8. Try simplifying control flow for better match */
        goto end;
    }
end:
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_sp_shine_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F8;
    if (cmd_236236k_check(arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 super3_ck(s32);
void pl_com_all_clr(s32, s32);
static s32 cmd_sp_rave_ck(s32 arg0) {
    u8 temp_a1;

    if (cmd_632146k_check(arg0, arg0 + 0x300) == 1) {
        if ((super3_ck(arg0) == 1) && (lk_sp_ck_0024C520((PLW *) arg0) != 0) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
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

extern u16 rave_sw_tbl[];
static s32 cmd_sp_rave_ck2(PLW *wk) {
    u16 temp_a2;
    u8 *temp_a3;
    void *temp_a1;

    temp_a1 = (u8 *)wk + 0x308;
    temp_a3 = wk->unk_3C0;
    if ((wk->routine_0 != 1) || (wk->routine_1 != 0) || (wk->routine_2 != 8) || (*(u16 *)&wk->sp_id != SP_ROK_NEO_DEADLY_RAVE)) {
        return 0;
    }
    if (wk->frm_02 != 0) {
        temp_a2 = rave_sw_tbl[temp_a3[3]];
        if (temp_a2 != 0) {
            if (wk->lever_trg == temp_a2) {
                temp_a3[4] = 1;
                return 1;
            }
        } else if ((cmd_214p_check(wk, temp_a1) == 1) && (hp_sp_ck_0024C540(wk) != 0)) {
            pl_super_set(wk);
            *(u16 *)&wk->sp_id = 9U;
            wk->dir = wk->opp_dir;
            wk->atck_flag = 1;
            wk->strength = 2;
            return 1;
        }
    }
    return 0;
}

s32 lk_sp_ck_0024C520(void *arg0) {
    return !(M2C_FIELD(arg0, u16 *, 0x4FE) & 0x10) ? 0 : 1;
}

s32 hp_sp_ck_0024C540(void *arg0) {
    return !(M2C_FIELD(arg0, u16 *, 0x4FE) & 0x400) ? 0 : 1;
}

static s32 cmd_rage_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_214k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_reppu_ck_0024C5F0(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C0;
    if (cmd_236p_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }

    }
    return 0;
}

static s32 cmd_tackle_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C8;
    if ((chg_28p_check((void *) arg0, (void *) temp_s0) == 1) &&
        (pl_sp_ok_ck((void *) arg0) == 1)) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 1;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((void *) arg0, (void *) temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_hard_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_214p_check((PLW *)arg0, temp_s0) == 1 &&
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

s32 round1_p_check();
static s32 cmd_sinku_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2E0;
    if (round1_p_check(arg0, temp_s0) == 1) {
        if ((pl_sp_ok_ck(arg0) == 1) ||
            ((M2C_FIELD(arg0, s8 *, 5) == 0) &&
             (M2C_FIELD(arg0, s8 *, 6) == 7) &&
             (M2C_FIELD(arg0, u16 *, 0x200) == 3) &&
             (M2C_FIELD(arg0, u8 *, 0x142) == 2) &&
             (M2C_FIELD(arg0, s8 *, 0xB0) >= 4))) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, u16 *, 0x200) = 4U;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_crack_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2E8;
    if (cmd_236k_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_0024C920(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xA;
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
s32 cmd_gc29_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 0xB;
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

extern s32 em_super_ck();
extern s32 em_super3_ck();
s32 em29_special_ck(PLW *wk);
s32 em29_special_ck(PLW *wk) {
    u16 temp_v0;

    temp_v0 = (u16) wk->sp_id;
    switch (temp_v0) {
    case 4:
    case 5:
    case 10:
        wk->atck_flag = 0;
    case 1:
    case 2:
    case 3:
        return 1;
    case 0:
        if (wk->shell_cnt != 0) {
            goto zero;
        }
        return 1;
    case 6:
        if (wk->shell_cnt != 0) {
            goto zero;
        }
        return em_super_ck();
    case 7:
        return em_super_ck();
    case 8:
        if (wk->shell_cnt != 0) {
            goto zero;
        }
        return em_super3_ck();
    case 9:
    default:
    zero:
        return 0;
    }
}

void em29_special(PLW *wk) {
    pl29_special(wk);
}

extern void (*pl29_sp_tbl__538[])(PLW *);
void pl29_special(PLW *wk) {
    u16 temp_a0;
    u8 *temp_s0;
    PLW *temp_s1;

    temp_s1 = wk->opp;
    temp_s0 = wk->unk_3C0;
    pl29_sp_tbl__538[(u16) wk->sp_id](wk);
    temp_a0 = (u16) wk->sp_id;
    if (((temp_a0 == 6) || ((u32) (temp_a0 - 7) < 3U)) && (temp_s1->vital < 0)) {
        temp_s0[9] = (u8) temp_a0;
    }
}

void pl29_sp0(PLW *wk) {
    pl29_sp0_tbl__552[wk->step]();
}

void pl29_sp00();
void pl29_sp00(PLW *wk) {
    wk->step += 1;
    wk->unk_3C5[1] = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
}

void pl29_sp01(PLW *wk);
void pl29_sp01(PLW *wk) {
    s8 temp_a0;
    s8 *p = (s8 *)((u8 *)wk + 0x3C0);

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    switch (temp_a0) {                              /* irregular */
    case 1:
        pshl29_set(wk, 0, 0);
        p[6] = 1;
        break;
    case 2:
        pshl29_set(wk, 1, 0);
        break;
    case 4:
        wk->step += 1;
        break;
    }
    wk->frm_03 = 0;
}

extern void (*pl29_sp1_tbl__570[])();
void pl29_sp1();
void pl29_sp1(PLW *wk) {
    pl29_sp1_tbl__570[wk->step]();
}

void pl29_sp10();
void pl29_sp10(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x10000;
        wk->vel_y = 0x50000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x18000;
        wk->vel_y = 0x70000;
        goto block_9;
    case 2:
        wk->vel_x = 0x1C000;
        wk->vel_y = 0x90000;
        goto block_9;
    }
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

void pl29_sp11(PLW *wk);
void pl29_sp11(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir == 0) {
            wk->pos_x -= temp_a0;
        } else {
            wk->pos_x += temp_a0;
        }
        wk->frm_02 = 0;
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
    }
}

void pl29_sp12();
void pl29_sp12(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (wk->vel_y <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
    }
}

void pl29_sp13();
void pl29_sp13(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
    }
}

extern void (*pl29_sp2_tbl__607[])();
void pl29_sp2();
void pl29_sp2(PLW *wk) {
    pl29_sp2_tbl__607[wk->step]();
}

void pl29_sp20();
void pl29_sp20(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0xA0000;
        wk->vel_y = 0x5000;
block_9:
        break;
    case 1:
        wk->vel_x = 0xB0000;
        wk->vel_y = 0x7000;
        goto block_9;
    case 2:
        wk->vel_x = 0xC0000;
        wk->vel_y = 0xA000;
        goto block_9;
    }
    wk->acc_x = -0x400;
    wk->acc_y = -0x1000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
}

void pl29_sp21();
void pl29_sp21(PLW *arg0) {
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    pl_char_move(arg0);
    if (arg0->frm_03 == 2) {
        arg0->frm_03 = 0;
        pls29_set(arg0, 4, 0);
    }
    if (arg0->frm_03 == 1) {
        arg0->frm_03 = 0;
        arg0->step += 1;
        arg0->air_flag = 1;
        CpSnd_cm_vo_Req(arg0, 0x54);
        CpSnd_cm_vo_Req(arg0, 0x30);
        pls29_set(arg0, 5, 0);
        M2C_FIELD(temp_s0, s8 *, 0xC) = 1;
        M2C_FIELD(temp_s0, s8 *, 0xD) = 3;
    }
}

void pl29_sp22(PLW *arg0);
void pl29_sp22(PLW *arg0) {
    u8 *temp_s0 = (u8 *)arg0 + 0x3C0;
    u8 temp_v1;
    u8 temp_v0;

    pl_char_move(arg0);
    pl_jump_sub(arg0);
    if (arg0->hit_flag != 0) {
        if (arg0->strength == 2) {
            arg0->step = 5;
            arg0->acc_x = (arg0->dir != 0) ? -0x10000 : 0x10000;
            pl_char_set(arg0, ANIM_KIND_SP, 0x15);
            return;
        }
    }

    if (land_pos_ck((s32)arg0) == 1) {
        arg0->step++;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        arg0->atck_flag = 0;
        arg0->acc_x = (arg0->dir != 0) ? -0x18000 : 0x18000;
        pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x12);
        return;
    }

    temp_v1 = --temp_s0[0xC];
    if ((u8)temp_v1 == 0) {
        temp_s0[0xC] = 1;
        temp_v0 = temp_s0[0xD];
        if (temp_v0 != 0) {
            temp_s0[0xD] = temp_v0 - 1;
        }
        pls29_set(arg0, 6, temp_s0[0xD]);
    }
}

void pl29_sp23(PLW *arg0);
void pl29_sp23(PLW *arg0) {
    struct { s8 p[0xc]; u8 v; } *fa_temp_s0_C;
    struct { s8 p[0xd]; u8 v; } *fa_temp_s0_D;
    s8 temp_a0;
    u8 temp_v0;
    s32 temp_v1;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;

    fa_temp_s0_D = (void *)temp_s0;

    fa_temp_s0_C = (void *)temp_s0;
    pl_rate_add_x();
    pl_char_move(arg0);
    temp_a0 = arg0->frm_03;
    switch (temp_a0) {                              /* irregular */
    case 1:
        arg0->step += 1;
        arg0->vel_x = 0;
        arg0->acc_x = 0;
        return;
    case 2:
        arg0->frm_03 = 0;
        pls29_set(arg0, 6, 3);
        pls29_set(arg0, 6, 4);
        pls29_set(arg0, 6, 5);
        return;
    case 3:
        arg0->frm_03 = 0;
        pls29_set(arg0, 5, 1);
        return;
    case 4:
        temp_v1 = ((u8 *)temp_s0)[0xC];
        temp_v1 -= 1;
        fa_temp_s0_C->v = temp_v1;
        if (!(temp_v1 & 0xFF)) {
            fa_temp_s0_C->v = 1U;
            temp_v0 = fa_temp_s0_D->v;
            if (temp_v0 != 0) {
                fa_temp_s0_D->v = (u8) (temp_v0 - 1);
            }
            pls29_set(arg0, 6, (s32) fa_temp_s0_D->v);
        }
        break;
    }
}

void pl29_sp24();
void pl29_sp24(PLW *wk) {
    s8 temp_a0;

    pl_rate_add_x();
    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    switch (temp_a0) {                              /* irregular */
    case 1:
        wk->frm_03 = 0;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->air_flag = 0;
        land_pos_set(wk);
        pls29_set(wk, 5, 1);
        break;
    case 2:
        wk->step = 4;
        wk->frm_03 = 0;
        pls29_set(wk, 6, 3);
        pls29_set(wk, 6, 4);
        pls29_set(wk, 6, 5);
        break;
    }
}

extern void (*pl29_sp3_tbl__669[])();
void pl29_sp3();
void pl29_sp3(PLW *wk) {
    pl29_sp3_tbl__669[wk->step]();
}

extern M2C_UNK pl29sp3_runtime_tbl0__674;
extern M2C_UNK pl29sp3_runtime_tbl1__675;
void pl29_sp30(PLW *wk);
void pl29_sp30(PLW *wk) {
    wk->step += 1;
    wk->vel_x = (wk->dir != 0) ? 0x68000 : -0x68000;
    wk->acc_x = 0;
    wk->timer = ((short *)&pl29sp3_runtime_tbl0__674)[wk->strength];
    wk->timer2 = ((short *)&pl29sp3_runtime_tbl1__675)[wk->strength];
    if (wk->strength == 2) {
        wk->unk_240[5] = 1;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x16);
    CpSnd_cm_vo_Req(wk, 0x3E);
}

extern M2C_UNK hit_range__685;
void pl29_sp31(PLW *wk);
void pl29_sp31(PLW *wk) {
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 temp_v1;
    s32 var_a1;
    u8 temp_a0;

    var_a1 = wk->pos_x - wk->opp->pos_x;
    if (var_a1 < 0) {
        var_a1 = -var_a1;
    }
    temp_a0 = wk->strength;
    if (var_a1 > ((u16 *)&hit_range__685)[temp_a0]) goto movement;
    if (wk->timer2 == 0) {
        temp_v1 = temp_a0 & 0xFF;
        if (temp_v1 == 0) {
            wk->step = 3;
            wk->air_flag = 1;
            wk->vel_x = 0x60000;
            wk->acc_x = -0x4000;
            wk->vel_y = 0x60000;
            wk->acc_y = -0x8000;
            if (wk->dir == 0) {
                wk->vel_x = -wk->vel_x;
                wk->acc_x = -wk->acc_x;
            }
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
            ef_jmp_set(wk);
            CpSnd_cm_vo_Req(wk, 0x3C);
            return;
        }
        if (temp_v1 == 1) {
            wk->step += 1;
            wk->acc_x = (wk->dir != 0) ? -0x8000 : 0x8000;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1C);
            return;
        }
        wk->vel_x = (wk->dir != 0) ? 0xA8000 : -0xA8000;
        wk->step = 4;
        pl_char_set(wk, ANIM_KIND_SP, 0x1B);
        wk->disp_flags = 0x20;
        wk->alpha = 0.9f;
        CpSnd_pl_vo_Req(wk, 6);
        CpSnd_pl_vo_Req(wk, 0x2A);
        return;
    }
movement:
    pl_char_move(wk);
    pl_rate_add_x(wk);
    temp_v1_2 = wk->timer2;
    if (temp_v1_2 != 0) {
        wk->timer2 = temp_v1_2 - 1;
    }
    temp_v1_3 = wk->timer - 1;
    wk->timer = temp_v1_3;
    if ((s16) temp_v1_3 == 0) {
        wk->step += 1;
        wk->acc_x = (wk->dir != 0) ? -0x8000 : 0x8000;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1C);
    }
}

void pl29_sp32();
void pl29_sp32(PLW *wk) {
    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step = 5;
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
}

void pl29_sp33();
void pl29_sp33(PLW *wk) {
    pl_jump_sub();
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        pls29_set(wk, 8, 0);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 5;
        wk->disp_flags = 0;
        wk->alpha_bits = 0x3F800000;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1F);
    }
}

void pl29_suki_move();
void pl29_sp34(PLW *wk);
void pl29_sp34(PLW *wk) {
    f32 temp_f0;
    f32 temp_f0_2;
    s8 temp_a0;
    s8 temp_a0_2;
    s8 temp_a1;

    pl_rate_add_x();
    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    switch (temp_a0) {                              /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        wk->disp_flags = 0x20;
        temp_f0 = wk->alpha - 0.1f;
        wk->alpha = temp_f0;
        if (temp_f0 < 0.1f) {
            wk->alpha = 0.1f;
            break;
        }
        break;
    case 2:                                         /* switch 1 */
        wk->disp_flags = 0x20;
        wk->alpha += 0.2f;
        if (wk->alpha > 1.0f) {
            wk->alpha = 1.0f;
        }
        break;
    case 3:                                         /* switch 1 */
        wk->frm_03 = 0;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->disp_flags = 0;
        wk->alpha = 1.0f;
        CpSnd_cm_vo_Req(wk, 0x4B);
        if ((wk->dir == 0 && (u8) wk->wall_edge == 1) || (wk->dir == 1 && (u8) wk->wall_edge == 2)) {
            wk->unk_19B[1] = 1;
        }
        break;
    case 4:                                         /* switch 1 */
        if (wk->is_cpu != 0) {
            temp_a0_2 = wk->frm_02;
            if (temp_a0_2 != 0) {
                if (((s32) wk->em_level >= temp_a0_2) && !(Rnd() & 3)) {
                    wk->step = 0;
                    wk->sp_id = SP_ROK_EVAC_TOSS;
                    wk->dir = (s8) wk->opp_dir;
                }
                wk->frm_02 = 0;
                break;
            }
        }
        break;
    case 8:                                         /* switch 1 */
        wk->dir ^= 1;
        pl29_suki_move(wk);
        break;
    }
}

extern void (*pl29_sp4_tbl__772[])();
void pl29_sp4();
void pl29_sp4(PLW *wk) {
    pl29_sp4_tbl__772[wk->step]();
}

void pl29_sp40();
void pl29_sp40(PLW *wk) {
    wk->step += 1;
    wk->timer2 = -1;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x21);
}

void pl29_sp41(PLW *arg0);
void pl29_sp41(PLW *arg0) {
    void *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x3C0;
    pl_char_move(arg0);
    if (arg0->frm_03 == 1) {
        arg0->frm_03 = 0;
        if (catch_check(arg0, 0x30) == 1) {
            arg0->step = 3;
            arg0->timer = 0x10;
            M2C_FIELD(temp_s1, s8 *, 0) = 0;
            M2C_FIELD(temp_s1, s8 *, 1) = 0;
            M2C_FIELD(temp_s1, s8 *, 2) = 0;
            super_add(arg0, 4);
            ok_catch(arg0);
            pl_catch_sd(arg0);
            return;
        }
        arg0->step += 1;
        pl_char_set(arg0, ANIM_KIND_SP, 0x23);
    }
}

static s32 pl29_sp4_key_ck2();
static s32 pl29_sp4_key_ck();
void pl29_sp42(PLW *arg0);
void pl29_sp42(PLW *arg0) {
    s16 temp_v0;
    s8 var_v0;
    u8 temp_v1;
    s8 *temp_s0;

    temp_v0 = arg0->timer;
    temp_s0 = (s8 *)arg0 + 0x3C0;
    if (temp_v0 != 0) {
        arg0->timer = temp_v0 - 1;
        if (pl29_sp4_key_ck() == 1) {
            temp_s0[0] = 1;
            temp_s0[1] = 0;
            temp_s0[2] = 0;
            arg0->timer = 0;
        }
    } else if (temp_s0[0] == 1 && temp_s0[1] == 0) {
        if (pl29_sp4_key_ck2() == 1) {
            temp_v1 = ++*(u8 *)&temp_s0[2];
            if (temp_v1 == 7) {
                temp_s0[1] = 1;
                *(u8 *)&temp_s0[2] = 0xB4;
            }
        } else {
            temp_s0[1] = -1;
        }
    } else if (temp_s0[1] == 1 && pl29_sp4_key_ck2(arg0) == 0) {
        temp_s0[2] = 0;
    }
    pl_char_move(arg0);
    catch_hosei0(arg0);
    if (arg0->frm_03 == 4) {
        arg0->frm_03 = 0;
        ef_zanzo_set((s32)arg0, 8);
    }
    if (arg0->frm_03 == 2) {
        if (arg0->is_cpu != 0) {
            arg0->frm_03 = 0;
            if (!(Rnd() & 3)) {
                temp_s0[0] = 1;
                arg0->timer = 0;
            } else {
                temp_s0[0] = 0;
            }
        }
        if (temp_s0[0] == 1) {
            arg0->frm_03 = 0;
            pl_char_set(arg0, ANIM_KIND_SP, 0x22);
        }
    }
    if (arg0->frm_03 == 1) {
        if (arg0->is_cpu != 0 && temp_s0[0] == 1 && (Rnd() & 1) == 1) {
            temp_s0[1] = 1;
            temp_s0[2] = 0x1E;
        }
        arg0->frm_03 = 0;
        if (temp_s0[1] == 1) {
            var_v0 = 4;
        } else {
            var_v0 = 6;
        }
        arg0->step = var_v0;
        catch_out(arg0, 0x30);
    }
}

void pl29_sp43();
void pl29_sp43(PLW *arg0) {
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    if (pl29_sp4_key_ck2() == 0) {
        M2C_FIELD(temp_s0, s8 *, 2) = 0;
    }
    pl_char_move(arg0);
    if (arg0->frm_03 == 3) {
        arg0->frm_03 = 0;
        arg0->step += 1;
        arg0->dir ^= 1;
        arg0->atck_flag = 1;
        pl_char_set(arg0, ANIM_KIND_SP, 0x24);
        arg0->timer2 = (s16) arg0->frm_sprite;
        M2C_FIELD(temp_s0, s8 *, 0xB) = 0;
    }
}

void pl29_sp44(PLW *arg0);
void pl29_sp44(PLW *arg0) {
    struct { s8 p[0xb]; u8 v; } *fa_temp_s1_B;
    struct { s8 p[0x2]; u8 v; } *fa_temp_s1_2;
    void *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x3C0;

    fa_temp_s1_2 = (void *)temp_s1;
    fa_temp_s1_B = (void *)temp_s1;

    if (*(u8 *)&arg0->unk_3C2[0] != 0) {
        fa_temp_s1_2->v -= 1;
    }
    if (pl29_sp4_key_ck2(arg0) == 0) {
        fa_temp_s1_2->v = 0U;
    }
    pl_char_move(arg0);
    if (arg0->frm_03 == 1) {
        if (fa_temp_s1_2->v == 0) {
            arg0->frm_03 = 0;
            arg0->step = 7;
            arg0->timer2 = 0;
            arg0->no_atemi = 1;
            pl_char_set(arg0, ANIM_KIND_SP, 0x25);
            return;
        }
        if (fa_temp_s1_B->v == 0) {
            fa_temp_s1_B->v = 1U;
            pls29_set(arg0, 3, 1);
        }
    }
}

void pl29_sp45(PLW *wk);
void pl29_sp45(PLW *wk) {
    s8 *p;
    PLW *temp_s2;

    p = (s8 *)wk->unk_3C0;
    temp_s2 = wk->opp;
    if (wk->frm_03 == 7) {
        wk->frm_03 = 0;
        wk->timer2 = wk->frm_sprite;
    }
    pl29_suki_move(wk);
    if ((s8) wk->frm_flags < 0) {
        temp_s2->juggle_cnt = 0;
    }
    if ((wk->frm_03 == 1) && (p[1] != 1)) {
        wk->frm_03 = 0;
        wk->dir ^= 1;
    }
}

void pl29_sp46();
void pl29_sp46(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->step = 6;
        wk->timer2 = -1;
        ef_zanzo_set((s32) wk, 8);
    }
}

s32 cmd_PPP_check();
static s32 pl29_sp4_key_ck(void) {
    return cmd_PPP_check() == 1;
}

static s32 pl29_sp4_key_ck2(PLW *wk) {
    u16 temp_a0;

    if (wk->is_cpu != 0) {
        return 1;
    }
    temp_a0 = wk->lever;
    if (((temp_a0 & 0x300) == 0x300) || ((temp_a0 & 0x600) == 0x600) || ((temp_a0 & 0x500) == 0x500)) {
        return 1;
    }
    return 0;
}

extern void (*pl29_sp5_tbl__896[])();
void pl29_sp5();
void pl29_sp5(PLW *wk) {
    pl29_sp5_tbl__896[wk->step]();
}

void pl29_sp50();
void pl29_sp50(PLW *wk) {
    wk->step += 1;
    wk->timer2 = -1;
    super_add(wk, 2);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x26);
}

void pl29_sp51();
void pl29_sp51(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
    }
}

void pl29_sp52();
void pl29_sp52(PLW *wk) {
    s8 temp_a2;

    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        ef_zanzo_set((s32) wk, 8);
    }
    if (wk->frm_03 == 1) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->air_flag = 1;
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
    }
}

void pl29_sp53();
void pl29_sp53(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2C);
    }
}

void pl29_sp54();
void pl29_sp54(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->timer2 = (s16) wk->frm_sprite;
    }
}

void pl29_crack_set();
void pl29_crack_set(PLW *wk) {
    PLW *temp_s1;
    u8 temp_a0;

    temp_s1 = wk->opp;
    pl_special_set(wk);
    wk->step = 3;
    wk->sp_id = SP_ROK_CRACK_COUNTER;
    wk->hitstop2 = 8;
    temp_s1->hitstop2 = 0x20;
    wk->atck_flag = 1;
    pl_atemi_sd(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x29);
    temp_a0 = wk->strength;
    switch (temp_a0) {                              /* irregular */
    case 0:
        ef_pgcancel_set(wk, -0x1C, 0x58);
        break;
    case 1:
        ef_pgcancel_set(wk, -0x1C, 0x40);
        break;
    case 2:
        ef_pgcancel_set(wk, -0x14, 0x20);
        break;
    }
}

extern void (*pl29_sp6_tbl__939[])();
void pl29_sp6();
void pl29_sp6(PLW *wk) {
    pl29_sp6_tbl__939[wk->step]();
}

void pl29_sp60();
void pl29_sp60(PLW *arg0) {
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    arg0->step += 1;
    combo_calc();
    pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x2F);
    arg0->timer = 0x3C;
    M2C_FIELD(temp_s0, s8 *, 5) = 0;
    M2C_FIELD(temp_s0, s8 *, 0xB) = 0;
    arg0->no_atemi = 1;
    pl29_sp6_key_ck(arg0);
}

void pl29_sp61();
void pl29_sp61(PLW *wk) {
    pl_char_move(wk);
    pl29_sp6_key_ck(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->super_freeze = 1;
        if (wk->strength == 2) {
            pl_spcom_ef(wk, -2, 0x46);
            return;
        }
        pl_spcom_ef(wk, 3, 0x72);
    }
}

M2C_UNK super_time_set(PLW *);
void pl29_sp62(PLW *wk);
void pl29_sp62(PLW *wk) {
    pl_char_move(wk);
    pl29_sp6_key_ck(wk);
    if (wk->frm_03 != 1) {
        wk->step = (wk->strength == 2) ? 3 : 4;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
}

void pl29_sp63(PLW *arg0);
void pl29_sp63(PLW *arg0) {
    struct { s8 p[0xb]; u8 v; } *fa_temp_s1_B;
    s16 temp_v1;
    void *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x3C0;

    fa_temp_s1_B = (void *)temp_s1;
    pl_char_move(arg0);
    pl29_sp6_key_ck(arg0);
    temp_v1 = arg0->timer;
    if (temp_v1 != 0) {
        arg0->timer = temp_v1 - 1;
    }
    if (arg0->frm_03 == 2) {
        if (arg0->timer == 0) {
            arg0->step += 1;
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x32);
            return;
        }
        if (fa_temp_s1_B->v == 0) {
            fa_temp_s1_B->v = 1U;
            pls29_set(arg0, 3, 2);
            pls29_set(arg0, 3, 3);
        }
    }
}

extern u8 pl29_sp6_hit_tbl__984[4];
extern u8 pl29_sp6_time_tbl__983[3];
void pl29_sp64(PLW *wk);
void pl29_sp64(PLW *wk) {
    u8 *sub = (u8 *)wk + 0x3C0;
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->step += 1;
        sub[7] = pl29_sp6_hit_tbl__984[wk->strength];
        wk->timer = (s16) pl29_sp6_time_tbl__983[wk->strength];
        wk->timer2 = 0;
        if (wk->strength == 2) {
            pls29_set(wk, 1, 1);
            pls29_set(wk, 1, 2);
            pls29_set(wk, 1, 4);
        } else {
            pls29_set(wk, 1, 0);
            pls29_set(wk, 1, 3);
        }
        pshl29_set(wk, 3, 0);
    }
}

void pl29_sp65(PLW *arg0);
void pl29_sp65(PLW *arg0) {
    s32 temp_v1;
    u8 *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    pl_char_move(arg0);
    if (arg0->frm_03 != 0) {
        arg0->frm_03 = 0;
        temp_v1 = temp_s0[7] - 1;
        temp_s0[7] = temp_v1;
        if ((temp_v1 & 0xFF) <= 0) {
            arg0->step += 1;
            temp_s0[5] = 1;
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x35);
        }
    }
}

static void pl29_sp6_key_ck(PLW *wk) {
    if (!(wk->lever_act & 0x700)) {
        wk->timer = 0;
    }
}

extern void (*pl29_sp7_tbl__1009[])();
void pl29_sp7();
void pl29_sp7(PLW *wk) {
    pl29_sp7_tbl__1009[wk->step]();
}

M2C_UNK combo_calc();
void pl29_sp70();
void pl29_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x38);
}

void pl29_sp71();
void pl29_sp71(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x34, 0x48);
    }
    pl_char_move(wk);
}

void pl29_sp72();
void pl29_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl29_sp73();
void pl29_sp73(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0xC0000;
            wk->vel_y = 0x5000;
block_11:
            break;
        case 1:
            wk->vel_x = 0xC0000;
            wk->vel_y = 0x8000;
            goto block_11;
        case 2:
            wk->vel_x = 0xC0000;
            wk->vel_y = 0xA000;
            goto block_11;
        }
        wk->acc_x = 0;
        wk->acc_y = -0x1000;
        rate_x_dir(wk);
        CpSnd_pl_vo_Req(wk, 0x20);
        pls29_set(wk, 0xA, (s32) wk->strength);
    }
}

void pl29_sp74(PLW *wk);
void pl29_sp74(PLW *wk) {
    pl_jump_sub();
    pl_char_move(wk);
    if ((wk->hit_flag == 1) && (wk->strength == 2) && (wk->frm_03 == 1)) {
        wk->frm_03 = 0;
        wk->acc_x = (wk->dir != 0) ? -0x1000 : 0x1000;
        wk->step = 7;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x3E);
        return;
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->atck_flag = 0;
        wk->acc_x = (wk->dir != 0) ? -0x18000 : 0x18000;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3B);
    }
}

void pl29_sp75();
void pl29_sp75(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        pl_rate_clr_x(wk);
    }
}

void pl29_sp76(PLW *wk);
void pl29_sp76(PLW *wk) {
    PLW *temp_s1;
    s8 temp_a0;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        pl_rate_clr(wk);
    } else {
        pl_rate_add_x(wk);
    }
    if (wk->frm_03 == 3) {
        wk->frm_03 = 0;
        temp_s1->juggle_cnt = 0;
    }
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir == 0) {
            wk->pos_x -= temp_a0;
        } else {
            wk->pos_x += (s8)temp_a0;
        }
        wk->frm_02 = 0;
    }
    if (wk->frm_03 == 1) {
        wk->step++;
        wk->air_flag = 1;
        wk->vel_x = 0x1C000;
        wk->acc_x = 0;
        wk->vel_y = 0x90000;
        wk->acc_y = -0x6000;
        rate_x_dir(wk);
    }
}

void pl29_sp77();
void pl29_sp77(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (wk->vel_y <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x3F);
    }
}

void pl29_sp78();
void pl29_sp78(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 6;
        wk->air_flag = 0;
        wk->atck_flag = 0;
        land_pos_set(wk);
        pl_rate_clr(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x40);
    }
}

extern void (*pl29_sp8_tbl__1092[])();
void pl29_sp8();
void pl29_sp8(PLW *wk) {
    pl29_sp8_tbl__1092[wk->step]();
}

void pl29_sp80();
void pl29_sp80(PLW *wk) {
    wk->step += 1;
    wk->unk_3C4 = 0;
    wk->unk_3C2[1] = 0;
    wk->strength = 2;
    combo_calc();
    pl_rate_clr(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x41);
}

void pl29_sp81();
void pl29_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0, 0x48);
    }
}

void pl29_sp82();
void pl29_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl29_sp83();
void pl29_sp83(PLW *wk) {
    s8 temp_a1;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->frm_03 = 0;
        wk->timer = 0x28;
        wk->vel_x = 0x68000;
        wk->acc_x = 0;
        rate_x_dir(wk);
    }
}

void pl29_sp84();
void pl29_sp84(PLW *wk) {
    s16 temp_v1_2;

    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->hit_flag != 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        wk->vel_x = wk->vel_x / 4;
        super_time_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x44);
        return;
    }
    temp_v1_2 = wk->timer - 1;
    wk->timer = temp_v1_2;
    if ((s16) temp_v1_2 == 0) {
        wk->step = 6;
        pl_char_set(wk, ANIM_KIND_SP, 0x43);
        pl_land_sd(wk);
    }
}

extern u8 rave_char_tbl[8];
extern u16 rave_sw_tbl[];
void pl29_sp85(PLW *arg0);
void pl29_sp85(PLW *arg0) {
    struct { s8 p[0x3]; u8 v; } *fa_temp_s0_3;
    struct { s8 p[0x4]; u8 v; } *fa_temp_s0_4;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;

    fa_temp_s0_4 = (void *)temp_s0;

    fa_temp_s0_3 = (void *)temp_s0;
    pl_rate_add_x();
    pl_char_move(arg0);
    if ((s8) arg0->frm_flags < 0) {
        pl_to_normal(arg0);
        return;
    }
    if ((arg0->is_cpu != 0) && (arg0->frm_02 == 2)) {
        if (rave_sw_tbl[fa_temp_s0_3->v] != 0) {
            fa_temp_s0_4->v = 1U;
            goto block_8;
        }
        arg0->step = 0;
        arg0->sp_id = SP_ROK_NEO_DEADLY_RAVE_FOLLOWUP;
        return;
    }
block_8:
    if (fa_temp_s0_4->v != 0) {
        fa_temp_s0_4->v = 0U;
        pl_char_set(arg0, ANIM_KIND_SP, (s32) rave_char_tbl[fa_temp_s0_3->v]);
        ((u8 *)temp_s0)[3] += 1;
    }
}

extern void (*pl29_sp9_tbl__1145[])();
void pl29_sp9();
void pl29_sp9(PLW *wk) {
    pl29_sp9_tbl__1145[wk->step]();
}

void pl29_sp90();
void pl29_sp90(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x42);
    wk->no_atemi = 1;
    M2C_FIELD(Sys, s16 *, 0x11C) = -1;
    pls29_set(wk, 9, 0);
    pl_rate_clr(wk);
}

void pl29_sp91(PLW *wk);
void pl29_sp91(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        if (M2C_FIELD(Sys, s16 *, 0x11C) <= -1) {
            M2C_FIELD(Sys, s16 *, 0x11C) = 0;
        }
        wk->step += 1;
    }
}

extern void (*pl29_spa_tbl__1163[2])();
void pl29_spa();
void pl29_spa(PLW *wk) {
    pl29_spa_tbl__1163[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl29_spa0();
void pl29_spa0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

extern void (*pl29_spb_tbl__1176[])();
void pl29_spb();
void pl29_spb(PLW *wk) {
    pl29_spb_tbl__1176[wk->step]();
}

void pl29_spb0();
void pl29_spb0(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->vel_x = 0xA0000;
    wk->vel_y = 0x5000;
    wk->acc_x = 0;
    wk->acc_y = -0x1000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x4D);
}

void pl29_spb1();
void pl29_spb1(PLW *arg0) {
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    pl_char_move(arg0);
    if (arg0->frm_03 == 2) {
        arg0->frm_03 = 0;
        pls29_set(arg0, 4, 0);
    }
    if (arg0->frm_03 == 1) {
        arg0->frm_03 = 0;
        arg0->step += 1;
        arg0->air_flag = 1;
        CpSnd_cm_vo_Req(arg0, 0x54);
        CpSnd_cm_vo_Req(arg0, 0x30);
        pls29_set(arg0, 5, 0);
        M2C_FIELD(temp_s0, s8 *, 0xC) = 1;
        M2C_FIELD(temp_s0, s8 *, 0xD) = 3;
    }
}

void pl29_spb2(PLW *arg0);
void pl29_spb2(PLW *arg0) {
    u8 *w;
    u8 t;

    w = arg0->unk_3C0;
    pl_char_move(arg0);
    pl_jump_sub(arg0);
    if (land_pos_ck((s32) arg0) == 1) {
        arg0->step += 1;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        arg0->atck_flag = 0;
        arg0->acc_x = (arg0->dir != 0) ? -0xC000 : 0xC000;
        pl_char_set(arg0, ANIM_KIND_SP, 0x4E);
        return;
    }
    if (--w[0xC] == 0) {
        w[0xC] = 1;
        if (w[0xD] != 0) {
            w[0xD]--;
        }
        pls29_set(arg0, 6, w[0xD]);
    }
}

void pl29_spb3(PLW *arg0);
void pl29_spb3(PLW *arg0) {
    struct { s8 p[0xc]; u8 v; } *fa_temp_s0_C;
    struct { s8 p[0xd]; u8 v; } *fa_temp_s0_D;
    s8 temp_a0;
    u8 temp_v0;
    s32 temp_v1;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;

    fa_temp_s0_D = (void *)temp_s0;

    fa_temp_s0_C = (void *)temp_s0;
    pl_rate_add_x();
    pl_char_move(arg0);
    temp_a0 = arg0->frm_03;
    switch (temp_a0) {                              /* irregular */
    case 1:
        arg0->step += 1;
        arg0->vel_x = 0;
        arg0->acc_x = 0;
        return;
    case 2:
        arg0->frm_03 = 0;
        pls29_set(arg0, 6, 3);
        pls29_set(arg0, 6, 4);
        pls29_set(arg0, 6, 5);
        return;
    case 3:
        arg0->frm_03 = 0;
        pls29_set(arg0, 5, 1);
        return;
    case 4:
        temp_v1 = ((u8 *)temp_s0)[0xC];
        temp_v1 -= 1;
        fa_temp_s0_C->v = temp_v1;
        if (!(temp_v1 & 0xFF)) {
            fa_temp_s0_C->v = 1U;
            temp_v0 = fa_temp_s0_D->v;
            if (temp_v0 != 0) {
                fa_temp_s0_D->v = (u8) (temp_v0 - 1);
            }
            pls29_set(arg0, 6, (s32) fa_temp_s0_D->v);
        }
        break;
    }
}

extern void (*pl29_nage_tbl__1224[])();
void pl29_nage();
void pl29_nage(PLW *wk) {
    pl29_nage_tbl__1224[wk->step](wk);
    catch_hosei0(wk);
}

void pl29_nage0();
void pl29_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 1);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 2);
}

void pl29_nage1();
void pl29_nage1(PLW *wk) {
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->frm_03 = 0;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x49);
            return;
        }
        catch_out(wk, 0x4A);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        if (wk->unk_1DA[2] == 0) {
            catch_dm_calc(wk, 0x4B);
            cam_shake_set(0U);
            ef_sp_gr_hit_set(wk, 0x40, 0);
            pl_down3_sd(wk);
            return;
        }
        catch_dm_calc(wk, 0x4C);
        ef_phit_set(wk, -0x24, 0x4C);
    }
}

void pl29_nage2();
void pl29_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] == 0) {
            wk->dir ^= 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_to_clr(PLW *);
void pl29_suki_move(PLW *wk) {
    if (((s8) wk->frm_flags < 0) || (wk->frm_03 == 8)) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 1;
        land_pos_set(wk);
        pl_to_clr(wk);
        wk->crouch = 0;
        return;
    }
    pl_char_move(wk);
}
