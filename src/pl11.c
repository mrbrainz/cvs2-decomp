#include "common.h"
#include "plw.h"
#include "m2c.h"
void rekka11_rate_set2();
void pl11_special();
extern void (*pl11_sp0_tbl__509[])();
void pl11_sp0();
void vs10_appear0_001FEDF0();
void pl11_sp51();
void pl11_sp30();
void pl11_win3();
s32 efct11_set();
void pl11_init();
void em11_special();

void pl11_init(PLW *wk) {
    wk->unk_196[0] = 1;
    efct11_set();
}

extern void (*pl11_win_tbl__42[])();
void pl11_win();
void pl11_win(PLW *wk) {
    pl11_win_tbl__42[wk->step]();
}

void pl11_win0();
void pl11_win0(PLW *wk) {
    wk->step += 1;
    wk->unk_3C2[1] = 0;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl11_win1();
void pl11_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern void (*pl11_win2_tbl__57[])();
void pl11_win2();
void pl11_win2(PLW *wk) {
    pl11_win2_tbl__57[(u8) wk->unk_3C2[1]]();
}

extern u8 win_chr_tbl__62_003F08A0[6];
void pl11_win20(PLW *arg0);
void pl11_win20(PLW *arg0) {
    u8 temp_v1;
    void *temp_a2;

    temp_v1 = arg0->win_pose;
    temp_a2 = (u8 *)arg0 + 0x3C0;
    switch (temp_v1) {
    case 0:
    case 2:
    case 4:
        arg0->step += 1;
        pl_char_set(arg0, ANIM_KIND_SYS, win_chr_tbl__62_003F08A0[arg0->win_pose] + 0x2C);
        return;
    case 1:
    case 3:
    case 5:
        M2C_FIELD(temp_a2, u8 *, 3) += 1;
        arg0->wait_timer = pl_speech(arg0, 3);
        pl_char_set(arg0, ANIM_KIND_SYS, win_chr_tbl__62_003F08A0[arg0->win_pose] + 0x2C);
        /* fallthrough */
    default:
        return;
    }
}

void pl11_win21(PLW *arg0);
void pl11_win21(PLW *arg0) {
    s16 temp_v0;
    void *temp_v1;

    temp_v0 = arg0->wait_timer - 1;
    arg0->wait_timer = temp_v0;
    temp_v1 = (u8 *)arg0 + 0x3C0;
    if ((s16) temp_v0 == 0) {
        M2C_FIELD(temp_v1, u8 *, 3) += 1;
        arg0->wait_timer = pl_speech(arg0, 7);
        pl_char_set(arg0, ANIM_KIND_SYS, 0x52);
        return;
    }
    pl_char_move(arg0);
}

void pl11_win22(PLW *arg0);
void pl11_win22(PLW *arg0) {
    s16 temp_v0;
    void *temp_v1;

    temp_v0 = arg0->wait_timer - 1;
    arg0->wait_timer = temp_v0;
    temp_v1 = (u8 *)arg0 + 0x3C0;
    if ((s16) temp_v0 == 0) {
        M2C_FIELD(temp_v1, u8 *, 3) += 1;
        CpSnd_pl_vo_Req(arg0, 0x3D);
        arg0->wait_timer = 0x88;
        pl_char_set(arg0, ANIM_KIND_SYS, 0x53);
        return;
    }
    pl_char_move(arg0);
}

void pl11_win23();
void pl11_win23(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl11_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl11_appear_tbl__99[])();
extern void (*vs0a_appear_tbl__101[])();
extern void (*vs10_appear_tbl__100[])();
void pl11_appear();
void pl11_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if (temp_v1 == 0x10) {
        vs10_appear_tbl__100[wk->step]();
        return;
    }
    if (temp_v1 == 0xA) {
        vs0a_appear_tbl__101[wk->step]();
        return;
    }
    pl11_appear_tbl__99[wk->step]();
}

void pl11_appear0();
void pl11_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl11_appear1();
void pl11_appear1(PLW *wk) {
    s32 temp_v0;

    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        temp_v0 = Rnd() & 1;
        switch (temp_v0) {                          /* irregular */
        case 0:
            pl_speech(wk, 0);
            wk->timer = 0x78;
block_8:
            break;
        case 1:
            pl_speech(wk, 1);
            wk->timer = 0x1E;
            goto block_8;
        }
        pl_char_move(wk);
    }
}

void pl11_appear2();
void pl11_appear2(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

void pl11_appear3();
void pl11_appear3(PLW *wk) {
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

void vs10_appear0_001FEDF0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void vs10_appear1_001FEE10();
void vs10_appear1_001FEE10(PLW *wk) {
    PLW *hp_opp = wk->opp;
    if ((Sys->unk_13F[3] == 0) && (hp_opp->step == 3)) {
        wk->step += 1;
    }
}

void vs10_appear2(PLW *wk);
void vs10_appear2(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->frm_02;
    if (temp_v1 == -1) {
        wk->step += 1;
        wk->wait_timer = pl_speech(wk, 2);
    } else if (temp_v1 == 2) {
        wk->frm_02 = 0;
        pls11_set(wk, 2);
    } else if (temp_v1 == 1) {
        wk->frm_02 = 0;
        pls11_set(wk, 1);
    }
    pl_char_move(wk);
}

void vs10_appear3();
void vs10_appear3(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
        return;
    }
    pl_char_move(wk);
}

void vs10_appear4();
void vs10_appear4(PLW *wk) {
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

extern struct { s32 f0; s32 f1; s32 f2; } pl_init_pos_tbl[];
void vs0a_appear0(PLW *wk) {
    s8 temp_v1;

    wk->step += 1;
    wk->unk_1B1[1] = 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x54);
    temp_v1 = wk->slot;
    if (temp_v1 == 0) {
        wk->pos_fx_x = pl_init_pos_tbl[(s8) temp_v1].f0 + 0x800000;
    } else {
        wk->pos_fx_x = pl_init_pos_tbl[(s8) temp_v1].f0 + 0xFF800000;
    }
}


void vs0a_appear1();
void vs0a_appear1(PLW *wk) {
    PLW *hp_opp = wk->opp;
    if ((Sys->unk_13F[3] == 0) && (hp_opp->timer2 != 0)) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x55);
    }
}

void vs0a_appear2();
void vs0a_appear2(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 6);
    }
}

M2C_UNK pshl11_set(PLW *, M2C_UNK);
void vs0a_appear3();
void vs0a_appear3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl11_set(wk, 0);
        wk->shell_cnt += 1;
    }
}

void vs0a_appear4();
void vs0a_appear4(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0xA);
    }
}

void vs0a_appear5(PLW *wk);
void vs0a_appear5(PLW *wk) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v1;
    s32 var_a0;
    s8 idx;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x21);
        idx = wk->slot;
        temp_a0 = wk->pos_fx_x;
        temp_a1 = pl_init_pos_tbl[idx].f0;
        temp_v1 = ((temp_a1 - temp_a0) / 20) * 0xF;
        var_a0 = temp_v1 >> 4;
        if (temp_v1 < 0) {
            var_a0 = (s32) (temp_v1 + 0xF) >> 4;
        }
        wk->vel_x = var_a0;
        wk->acc_x = 0;
        wk->vel_y = 0x3E000;
        wk->acc_y = -0x6000;
    }
}

void vs0a_appear6();
void vs0a_appear6(PLW *wk) {
    s8 temp_a1;

    if (wk->frm_03 == 0) {
        pl_rate_add();
    }
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        temp_a1 = wk->slot;
        wk->pos_fx_x = *(s32 *)((u8 *)pl_init_pos_tbl + (temp_a1 * 0xC));
        pl_land_sd(wk, temp_a1);
        ef_gr_set(wk, 0, 0);
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x23);
        wk->unk_1B1[1] = 0;
    }
}

void vs0a_appear7();
void vs0a_appear7(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        wk->timer = pl_speech(wk, 1);
    }
}

void vs0a_appear8();
void vs0a_appear8(PLW *wk) {
    s16 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->timer;
    wk->timer = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl11_nk_tbl__245[2])();
extern void (*pl11_np_tbl__244[])();
extern void (*pl11_sk_tbl__247[2])();
extern void (*pl11_sp_tbl__246[2])();
void pl11_atck();
void pl11_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl11_np_tbl__244[wk->step]();
            return;
        }
        pl11_nk_tbl__245[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl11_sp_tbl__246[wk->step]();
        return;
    }
    pl11_sk_tbl__247[wk->step]();
}

void pl11_nml_p00(PLW *arg0, s32 arg1);
void pl11_nml_p00(PLW *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v0;
    void *temp_a3;

    arg0->step = (s8) (arg0->step + 1);
    temp_v0 = arg0->strength;
    temp_a3 = (u8 *)arg0 + 0x3C0;
    switch (temp_v0) {
    case 0:
        if (arg0->target_dist < 0x20) {
            var_a1 = 0;
        } else {
            var_a1 = 1;
        }
        break;
    case 1:
        if (arg0->lever_act & 4) {
            var_a1 = 0x20;
        } else {
            M2C_FIELD(temp_a3, s8 *, 2) = 0;
            if (arg0->target_dist < 0x2C) {
                arg0->step = 2;
                var_a1 = 2;
            } else {
                var_a1 = 3;
                arg0->step = 2;
            }
        }
        break;
    case 2:
        if (arg0->target_dist < 0x42) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
        break;
    default:
        var_a1 = arg1;
        break;
    }
    pl_atck_nml(arg0, var_a1);
}

void pl11_nml_p02(void *arg0);
void pl11_nml_p02(void *arg0) {
    PLW *wk = arg0;
    u16 temp_v1;
    u16 var_v1;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    pl_atck_move();
    if ((M2C_FIELD(arg0, s8 *, 0x153) != 0) && (M2C_FIELD(arg0, s8 *, 0x549) == 0)) {
        temp_v1 = wk->atck_btn;
        if (temp_v1 != 0) {
            var_v1 = temp_v1 & 0xFFFF;
            wk->atck_btn = 0U;
        } else {
            var_v1 = M2C_FIELD(arg0, u16 *, 0x4F8);
        }
        if ((var_v1 & 0xFFFF & 0x200) && ((M2C_FIELD(arg0, u16 *, 0x4F4) & 0xF) == 4)) {
            M2C_FIELD(temp_s0, u8 *, 2) = 1U;
        }
    }
    if ((M2C_FIELD(arg0, s8 *, 0xB0) != 0) && (M2C_FIELD(temp_s0, u8 *, 2) != 0)) {
        M2C_FIELD(arg0, s8 *, 7) = 1;
        pl_atck_nml(arg0, 0x21);
    }
}

void pl11_nml_k00();
void pl11_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1F;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
                var_a1 = 8;
            } else {
                var_a1 = 9;
            }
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

void pl11_sit_p00();
void pl11_sit_p00(PLW *wk) {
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

void pl11_sit_k00();
void pl11_sit_k00(PLW *wk) {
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

void pl11_jatck_set(PLW *wk);
void pl11_jatck_set(PLW *wk) {
    u8 temp_a2;

    wk->step = 3;
    temp_a2 = wk->strength;
    if ((temp_a2 == 0) && ((u8) wk->is_kick != 0) && ((wk->lever_act & 0xF) == 8)) {
        pl_atck_nml(wk, 0x1e);
        return;
    }
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            switch (temp_a2) {                      /* switch 1; irregular */
            case 0:                                 /* switch 1 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_LP);
                break;
            case 1:                                 /* switch 1 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_MP);
                break;
            case 2:                                 /* switch 1 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_HP);
                break;
            }
        } else {
            switch (temp_a2) {                      /* switch 2; irregular */
            case 0:                                 /* switch 2 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_LK);
                break;
            case 1:                                 /* switch 2 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_MK);
                break;
            case 2:                                 /* switch 2 */
                pl_atck_nml(wk, NML_ANIM_NJUMP_HK);
                break;
            }
        }
    } else if ((u8) wk->is_kick == 0) {
        switch (temp_a2) {                          /* switch 3; irregular */
        case 0:                                     /* switch 3 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_LP);
            break;
        case 1:                                     /* switch 3 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_MP);
            break;
        case 2:                                     /* switch 3 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_HP);
            break;
        }
    } else {
        switch (temp_a2) {                          /* switch 4; irregular */
        case 0:                                     /* switch 4 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_LK);
            break;
        case 1:                                     /* switch 4 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_MK);
            break;
        case 2:                                     /* switch 4 */
            pl_atck_nml(wk, NML_ANIM_DJUMP_HK);
            break;
        }
    }
}

static s32 cmd_aoihana_ck(s32 arg0);
s32 cmd_gc11_ck();
static s32 cmd_kototuki_ck_001FFD10(s32 arg0);
static s32 cmd_kuzukaze_ck(s32 arg0);
static s32 cmd_oniyaki_ck(s32 arg0);
s32 cmd_provoke_ck_001FFFF0(s32);
static s32 cmd_yamibarai_ck(s32 arg0);
static s32 cmd_yaotome_ck(PLW *arg0);
static s32 cmd_yasakazuki_ck(s32 arg0);
void pl11_special_ck();
void pl11_special_ck(s32 arg0) {
    if ((cmd_yaotome_ck((PLW *) arg0) == 0) && (cmd_yasakazuki_ck(arg0) == 0) && (cmd_kuzukaze_ck(arg0) == 0) && (cmd_kototuki_ck_001FFD10(arg0) == 0) && (cmd_oniyaki_ck(arg0) == 0) && (cmd_yamibarai_ck(arg0) == 0) && (cmd_aoihana_ck(arg0) == 0) && (cmd_provoke_ck_001FFFF0(arg0) == 0)) {
        cmd_gc11_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc11_ck(s32 arg0) {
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

static s32 cmd_yaotome_ck(PLW *arg0) {
    s8 *temp_s0 = (s8 *)arg0 + 0x2F0;

    if (cmd_2363214p_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_IOR_MAIDEN_MASHER;
            arg0->dir = (s8)arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_yasakazuki_ck(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) (arg0 + 0x2F8);
    if (cmd_2141236p_check((PLW *) arg0, temp_s1) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_kuzukaze_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D8;
    if (cmd_632146p_check(arg0, temp_s0) == 1 && pl_sp_ok_ck(arg0) == 1) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 3;
        M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
        pl_sp_punch(arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_kototuki_ck_001FFD10(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E8);
    if (cmd_63214k_check((PLW *)arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *)arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            pl_sp_kick((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_oniyaki_ck(s32 arg0) {
    s32 temp_s0 = arg0 + 0x2C0;

    if (cmd_623p_check((PLW *) arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_yamibarai_ck(s32 arg0) {
    s32 *command = (s32 *) (arg0 + 0x2C8);

    if (cmd_236p_check((PLW *) arg0, command) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck((PLW *) arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, command);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_aoihana_ck(s32 arg0) {
    void *temp_s0;
    struct { u8 a, b; } *temp_s1;

    temp_s0 = (void *) (arg0 + 0x2E0);
    temp_s1 = (void *) (arg0 + 0x3C0);
    if ((M2C_FIELD(arg0, s8 *, 4) == 1) && (M2C_FIELD(arg0, s8 *, 5) == 0) && (M2C_FIELD(arg0, s8 *, 6) == 7) && (M2C_FIELD(arg0, u16 *, 0x200) == 4)) {
        M2C_FIELD(temp_s0, s8 *, 4) = 1;
        if (cmd_214p_check(arg0, temp_s0) == 1) {
            temp_s1->a = 1;
            temp_s1->b++;
            pl_sp_punch(arg0, temp_s0);
            pl_com_clr((PLW *)temp_s0);
            return 1;
        }
        goto done;
    }
    if ((cmd_214p_check(arg0, temp_s0) == 1) && (pl_sp_ok_ck(arg0) == 1)) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, u16 *, 0x200) = 4U;
        M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch(arg0, temp_s0);
        pl_com_clr((PLW *)temp_s0);
        return 1;
    }
done:
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_001FFFF0(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em11_special_ck();
s32 em11_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 2:
    case 3:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
    case 4:
    case 5:
        return 1;
    case 1:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return 1;
        }
        break;
    case 7:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return em_super_ck();
        }
        break;
    case 6:
        return em_super_ck();
    }
    return 0;
}

void em11_special(PLW *wk) {
    pl11_special(wk);
}

extern void (*pl11_sp_tbl__504[])();
void pl11_special(PLW *wk) {
    pl11_sp_tbl__504[(u16) wk->sp_id]();
}

void pl11_sp0(PLW *wk) {
    pl11_sp0_tbl__509[wk->step]();
}

void pl11_sp00();
void pl11_sp00(PLW *wk) {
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
        wk->vel_x = 0x20000;
        wk->vel_y = 0x90000;
        goto block_9;
    }
    wk->acc_x = -0x2000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

void pl11_sp01(PLW *wk);
void pl11_sp01(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - 0x10;
        } else {
            wk->pos_x = wk->pos_x + 0x10;
        }
        wk->frm_02 = 0;
    }

    temp_a0 = wk->frm_03;
    if (temp_a0 == 0) {
        wk->step++;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    } else if (temp_a0 == 2) {
        wk->frm_03 = 1;
        pls11_set(wk, 0);
    }
}

M2C_UNK pl_jump_sub();
void pl11_sp02();
void pl11_sp02(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl11_sp03();
void pl11_sp03(PLW *wk) {
    pl_rate_add_y();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
    }
}

extern void (*pl11_sp1_tbl__549[])();
void pl11_sp1();
void pl11_sp1(PLW *wk) {
    pl11_sp1_tbl__549[wk->step]();
}

void pl11_sp10();
void pl11_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

M2C_UNK pshl11_set(PLW *, M2C_UNK);
void pl11_sp11();
void pl11_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pshl11_set(wk, 0);
        wk->shell_cnt += 1;
        wk->step += 1;
    }
}

extern void (*pl11_sp2_tbl__564[])();
void pl11_sp2();
void pl11_sp2(PLW *wk) {
    pl11_sp2_tbl__564[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl11_sp20();
void pl11_sp20(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 9);
}

void pl11_sp21();
void pl11_sp21(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (!(Rnd() & 1)) {
            CpSnd_pl_vo_Req(wk, 0x10);
            wk->wait_timer = 0x63;
        } else {
            CpSnd_pl_vo_Req(wk, 0x11);
            wk->wait_timer = 0x68;
        }
    }
}

void pl11_sp22();
void pl11_sp22(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->wait_timer - 1;
    wk->wait_timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

extern void (*pl11_sp3_tbl__588[])();
void pl11_sp3();
void pl11_sp3(PLW *wk) {
    pl11_sp3_tbl__588[wk->step](wk);
    catch_hosei0(wk);
}

void pl11_sp30(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0xA);
}

void pl11_sp31();
void pl11_sp31(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        if (catch_check(wk, 0x20) == 1) {
            wk->step += 1;
            super_add(wk, 4);
            pl_char_set(wk, ANIM_KIND_SP, 0xB);
            pl_catch_sd(wk);
            ok_catch(wk);
            return;
        }
        wk->step = 4;
        return;
    }
    pl_char_move(wk);
}

M2C_UNK dm_cnt_calc(PLW *, PLW *);
void pl11_sp32();
void pl11_sp32(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x20);
        dm_cnt_calc(wk, temp_s0);
        return;
    }
    pl_char_move(wk);
}

void pl11_sp33();
void pl11_sp33(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl11_sp4_tbl__621[])();
void pl11_sp4();
void pl11_sp4(PLW *wk) {
    pl11_sp4_tbl__621[wk->step]();
}

void pl11_sp40();
void pl11_sp40(PLW *wk) {
    wk->step += 1;
    wk->unk_3C0[0] = 0;
    wk->unk_3C0[1] = 0;
    wk->unk_3C2[0] = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    super_add(wk, 4);
    if (wk->is_cpu != 0) {
        wk->wait_timer = (s16) (wk->em_arg0 & 0xF);
    }
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
}

extern void (*pl11_sp41_tbl__632[])();
void pl11_sp41();
void pl11_sp41(PLW *wk) {
    pl11_sp41_tbl__632[(u8) wk->unk_3C2[0]]();
}

void rekka11_rate_set();
void pl11_sp410();
void pl11_sp410(PLW *arg0) {
    void *temp_v1;

    temp_v1 = (u8 *)arg0 + 0x3C0;
    if (arg0->frm_03 != 0) {
        M2C_FIELD(temp_v1, u8 *, 2) += 1;
        rekka11_rate_set();
    }
    pl_char_move(arg0);
}

void pl11_sp411();
void pl11_sp411(PLW *arg0) {
    void *temp_v1;

    temp_v1 = (u8 *)arg0 + 0x3C0;
    if (arg0->frm_03 != 0) {
        pl_rate_add_x();
    } else {
        M2C_FIELD(temp_v1, u8 *, 2) += 1;
    }
    pl_char_move(arg0);
}

void pl11_sp412(PLW *wk);
void pl11_sp412(PLW *wk) {
    u8 *p = &wk->unk_3C0[0];
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        goto block_9;
    }
    if (wk->frm_02 != 0) {
        if (wk->is_cpu != 0) {
            if (wk->wait_timer > 0) {
                p[0] = 1;
            } else {
                p[0] = 0;
            }
        }
        if (p[0] != 0) {
            wk->step += 1;
            p[2] = 0;
            p[0] = 0;
            rekka11_rate_set(wk);
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
            return;
        }
        goto block_9;
    }
block_9:
    pl_char_move(wk);
}

extern void (*pl11_sp42_tbl__666[])();
void pl11_sp42();
void pl11_sp42(PLW *wk) {
    pl11_sp42_tbl__666[(u8) wk->unk_3C2[0]]();
}

void pl11_sp420();
void pl11_sp420(PLW *arg0) {
    void *temp_v1;

    temp_v1 = (u8 *)arg0 + 0x3C0;
    if (arg0->frm_03 != 0) {
        M2C_FIELD(temp_v1, u8 *, 2) += 1;
        rekka11_rate_set();
    }
    pl_char_move(arg0);
}

void pl11_sp421();
void pl11_sp421(PLW *arg0) {
    void *temp_v1;

    temp_v1 = (u8 *)arg0 + 0x3C0;
    if (arg0->frm_03 != 0) {
        pl_rate_add_x();
    } else {
        M2C_FIELD(temp_v1, u8 *, 2) += 1;
    }
    pl_char_move(arg0);
}

void pl11_sp422(PLW *wk);
void pl11_sp422(PLW *wk) {
    u8 *temp_a1;

    temp_a1 = wk->unk_3C0;
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        goto block_9;
    }
    if (wk->frm_02 != 0) {
        if (wk->is_cpu == 1) {
            if (wk->wait_timer == 2) {
                temp_a1[0] = 1;
            } else {
                temp_a1[0] = 0;
            }
        }
        if (temp_a1[0] != 0) {
            wk->step += 1;
            temp_a1[2] = 0;
            rekka11_rate_set(wk, temp_a1);
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
            return;
        }
        goto block_9;
    }
block_9:
    pl_char_move(wk);
}

extern void (*pl11_sp43_tbl__700[])();
void pl11_sp43();
void pl11_sp43(PLW *wk) {
    pl11_sp43_tbl__700[(u8) wk->unk_3C2[0]]();
}

void pl11_sp430();
void pl11_sp430(PLW *wk) {
    (*(u8 *)&wk->unk_3C2[0]) += 1;
    rekka11_rate_set2(wk);
    ef_jmp_set(wk);
    pl_char_move(wk);
}

void pl11_sp431();
void pl11_sp431(PLW *arg0) {
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    pl_jump_sub();
    if (arg0->vel_y < 0) {
        M2C_FIELD(temp_s0, u8 *, 2) += 1;
        arg0->frm_time = 1;
        pl_char_move(arg0);
        return;
    }
    if (arg0->frm_03 == 0) {
        pl_char_move(arg0);
    }
}

void pl11_sp432(PLW *wk) {
    u8 *p = (u8 *)wk + 0x3C0;
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        p[2] += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
        return;
    }
    pl_char_move(wk);
}


extern struct { s32 a; s32 b; } rekka11_rate_tbl__725[];
void rekka11_rate_set(s32 a0) {
    s32 temp_a1;

    temp_a1 = M2C_FIELD(a0, u8 *, 0x142) * 8;
    M2C_FIELD(a0, s32 *, 0x90) = rekka11_rate_tbl__725[M2C_FIELD(a0, u8 *, 0x142)].a;
    M2C_FIELD(a0, s32 *, 0x98) = rekka11_rate_tbl__725[M2C_FIELD(a0, u8 *, 0x142)].b;
    rate_x_dir(a0, temp_a1);
}

void rekka11_rate_set2(PLW *wk) {
    u8 temp_v1;

    wk->air_flag = 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x58000;
        wk->vel_y = 0x40000;
        wk->acc_x = 0;
        wk->acc_y = -0x6000;
block_10:;
        break;
    case 1:
        wk->vel_x = 0x64000;
        wk->vel_y = 0x40000;
        wk->acc_x = 0;
        wk->acc_y = -0x6000;
        goto block_10;
    case 2:
        wk->vel_x = 0x70000;
        wk->vel_y = 0x40000;
        wk->acc_x = 0;
        wk->acc_y = -0x6000;
        goto block_10;
    }
    rate_x_dir(wk);
}

extern void (*pl11_sp5_tbl__738[])();
void pl11_sp5();
void pl11_sp5(PLW *wk) {
    pl11_sp5_tbl__738[wk->step](wk);
    catch_hosei0(wk);
}

extern u8 sp5_time_tbl__743[];
void pl11_sp50(PLW *wk);
void pl11_sp50(PLW *wk) {
    s32 temp_a1;

    wk->step += 1;
    temp_a1 = wk->strength * 2;
    wk->timer = *((s16 *)((u8 *)sp5_time_tbl__743 + temp_a1));
    wk->vel_x = 0x60000;
    wk->acc_x = 0;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
}

void pl11_sp51(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl11_sp52(PLW *wk);
void pl11_sp52(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;
    s32 var_v1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    pl_rate_add_x(wk);
    var_v1 = wk->pos_x - temp_s1->pos_x;
    temp_v1 = (s16) ((var_v1 < 0) ? -var_v1 : var_v1);
    if (temp_v1 < 0x40) {
        wk->step = 4;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
        return;
    }
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        wk->step = 3;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1B);
    }
}

void pl11_sp54();
void pl11_sp54(PLW *wk) {
    s8 temp_v0;

    temp_v0 = wk->hit_flag;
    if (temp_v0 != 0) {
        if (temp_v0 < 0) {
            wk->step = 5;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
            return;
        }
        wk->step = 6;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
        ok_catch(wk);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

M2C_UNK exp11_set(PLW *, M2C_UNK, M2C_UNK, M2C_UNK);
void pl11_sp56();
void pl11_sp56(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        cam_shake_set(1U);
        exp11_set(wk, 0, -0x52, 7);
        ef_sp_gr_hit_set(wk, -0x55, 0);
        catch_out(wk, wk->strength + 0x50);
    }
}

void pl11_sp57();
void pl11_sp57(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        exp11_set(wk, 0, -0x6F, 0x19);
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        exp11_set(wk, 0, -0x2F, 0x29);
    }
}

extern void (*pl11_sp6_tbl__802[])();
void pl11_sp6();
void pl11_sp6(PLW *wk) {
    pl11_sp6_tbl__802[wk->step](wk);
    catch_hosei0(wk);
}

M2C_UNK combo_calc();
void pl11_sp60();
void pl11_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_022 = wk->dir;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x27);
}

void pl11_sp61(PLW *wk);
void pl11_sp61(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        if (wk->dir == 0) {
            wk->vel_x = -0x70000;
        } else {
            wk->vel_x = 0x70000;
        }
        wk->acc_x = 0;
        pl_spcom_ef(wk, 0, 0x6C);
    }
}

void pl11_sp62();
void pl11_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x28);
        wk->timer = (s16) ((wk->strength + 1) * 0x10);
    }
}

void pl11_sp63(PLW *wk);
void pl11_sp63(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1_2;
    s8 temp_v1;

    temp_s1 = wk->opp;
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_rate_add_x(wk);
    temp_v1 = wk->hit_flag;
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            wk->step += 1;
            ok_catch(wk);
            temp_s1->air_flag = 0;
            temp_s1->down_flag = 0;
            temp_s1->crouch = 0;
            wk->invuln_flag = 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2C);
            return;
        }
        wk->step = 6;
        pl_char_set(wk, ANIM_KIND_SP, 0x2B);
        return;
    }
    temp_v1_2 = wk->timer - 1;
    wk->timer = temp_v1_2;
    if ((s16)temp_v1_2 == 0) {
        wk->step = 6;
        wk->frm_time = 1;
        pl_char_move(wk);
        if (wk->dir == 0) {
            wk->vel_x = -0x30000;
        } else {
            wk->vel_x = 0x30000;
        }
        wk->acc_x = 0;
    }
}

void pl11_sp64();
void pl11_sp64(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x2D);
    }
    if ((s8) wk->frm_flags < 0) {
        if (temp_s1->vital < 0) {
            wk->step = 8;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2F);
            return;
        }
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x32);
    }
}

void pl11_sp65(PLW *wk);
void pl11_sp65(PLW *wk) {
    s8 temp_a0;
    u8 temp_a0_2;

    pl_char_move(wk);
    if ((wk->catch_state == 0) && (wk->frm_03 == 2)) {
        wk->frm_03 = 0;
        ok_catch(wk);
    }
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir != 0) {
            wk->pos_x += (s8) temp_a0;
        } else {
            wk->pos_x = wk->pos_x - (s8) temp_a0;
        }
        wk->frm_02 = 0;
    }
    if ((wk->strength == 1) && (wk->frm_03 < 0)) {
        wk->frm_03 = 0;
        wk->unk_1B1[1] = 0;
        cam_shake_set(0U);
        ef_sp_gr_hit_set(wk, -0x55, 0);
        exp11_set(wk, 0, -0x4F, 9);
        catch_dm_calc(wk, 0x39);
    }
    if ((wk->strength == 2) && (wk->frm_03 < 0)) {
        wk->frm_03 = 0;
        wk->unk_1B1[1] = 0;
        cam_shake_set(0U);
        ef_sp_gr_hit_set(wk, 0x18, 0);
        exp11_set(wk, 1, 0x1C, 0xE);
        catch_dm_calc(wk, 0x38);
    }
    if (wk->frm_03 == 1) {
        wk->step = 7;
        wk->frm_03 = 0;
        cam_shake_set(1U);
        wk->invuln_flag = 0;
        temp_a0_2 = wk->strength;
        switch (temp_a0_2) {
        case 0:
            exp11_set(wk, 0, -0x1E, 0x4B);
            catch_out(wk, 0x2A);
            return;
        case 1:
            ef_sp_gr_hit_set(wk, -0x55, 0);
            exp11_set(wk, 0, -0x4F, 9);
            catch_out(wk, 0x36);
            return;
        case 2:
            ef_sp_gr_hit_set(wk, 0x18, 0);
            exp11_set(wk, 1, 0x1C, 0xE);
            catch_out(wk, 0x37);
            break;
        }
    }
}

void pl11_sp66();
void pl11_sp66(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
    }
}

void pl11_sp67(PLW *wk);
void pl11_sp67(PLW *wk) {
    s8 temp_a0_3;
    u8 temp_a0;
    u8 temp_a0_2;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        temp_a0 = wk->strength;
        switch (temp_a0) {
        case 0:
            exp11_set(wk, 0, -0x3E, 0x5B);
            break;
        case 1:
            exp11_set(wk, 0, -0x6F, 0x19);
            break;
        case 2:
            exp11_set(wk, 1, 4, 0x2E);
            break;
        }
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        temp_a0_2 = wk->strength;
        switch (temp_a0_2) {
        case 0:
            exp11_set(wk, 0, 2, 0x6B);
            break;
        case 1:
            exp11_set(wk, 0, -0x2F, 0x29);
            break;
        case 2:
            exp11_set(wk, 1, 0x3C, 0x1E);
            break;
        }
    }
    temp_a0_3 = wk->frm_02;
    if (temp_a0_3 != 0) {
        if (wk->dir != 0) {
            wk->pos_x += (s8) temp_a0_3;
        } else {
            wk->pos_x = wk->pos_x - (s8) temp_a0_3;
        }
        wk->frm_02 = 0;
    }
    if ((s8) wk->frm_flags < 0) {
        if (wk->strength == 2) {
            wk->dir ^= 1;
        }
        pl_to_normal(wk);
    }
}

extern void (*pl11_sp7_tbl__918[])();
void pl11_sp7();
void pl11_sp7(PLW *wk) {
    pl11_sp7_tbl__918[wk->step]();
}

void pl11_sp70(PLW *arg0);
void pl11_sp70(PLW *arg0) {
    PLW *temp_a2;
    void *temp_a1;
    u8 temp_v1;

    temp_v1 = arg0->strength;
    temp_a2 = arg0->opp;
    temp_a1 = (u8 *)arg0 + 0x3C0;
    switch (temp_v1) {
    case 0: temp_a2->unk_189[0] = 0x3A; break;
    case 1: temp_a2->unk_189[0] = 0x3B; break;
    case 2: temp_a2->unk_189[0] = 0x3C; break;
    }
    arg0->step += 1;
    M2C_FIELD(temp_a1, s8 *, 4) = 0;
    M2C_FIELD(temp_a1, s8 *, 5) = 1;
    combo_calc(arg0, temp_a1, temp_a2);
    pl_char_set(arg0, ANIM_KIND_SP, 0x35);
}

void pl11_sp71(PLW *wk);
void pl11_sp71(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        wk->timer = 0x32;
        pls11_set(wk, 3);
        pl_spcom_ef(wk, 0x1D, 0x4F);
    }
    pl_char_move(wk);
}

void pl11_sp72();
void pl11_sp72(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        fa_wk_1C->v = 0x3C;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x36);
    }
}

void pl11_sp73();
void pl11_sp73(PLW *wk) {
    s16 temp_v0;

    if (!(wk->lever_act & 0x700) || (temp_v0 = wk->timer - 1, wk->timer = temp_v0, ((s16) temp_v0 == 0))) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x39);
        return;
    }
    pl_char_move(wk);
}

void pl11_sp74();
void pl11_sp74(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = (s8) wk->frm_flags;
    if (temp_v1 < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((temp_v1 == 0) && (wk->frm_03 != 0)) {
        wk->frm_03 = 0;
        pshl11_set(wk, 1);
        if (wk->strength == 0) {
            wk->shell_cnt += 1;
        }
    }
}

extern void (*pl11_sp8_tbl__965[])();
void pl11_sp8();
void pl11_sp8(PLW *wk) {
    pl11_sp8_tbl__965[wk->step]();
}

void pl11_sp80();
void pl11_sp80(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->vel_x = 0x18000;
    wk->vel_y = 0x70000;
    wk->acc_x = -0x2000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x3E);
}

void pl11_sp81(PLW *wk);
void pl11_sp81(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - 0x10;
        } else {
            wk->pos_x = wk->pos_x + 0x10;
        }
        wk->frm_02 = 0;
    }

    temp_a0 = wk->frm_03;
    if (temp_a0 == 0) {
        wk->step++;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    } else if (temp_a0 == 2) {
        wk->frm_03 = 1;
        pls11_set(wk, 0);
    }
}

void pl11_sp82();
void pl11_sp82(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl11_sp83();
void pl11_sp83(PLW *wk) {
    pl_rate_add_y();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x3F);
    }
}

extern void (*pl11_nage_tbl__1005[])();
void pl11_nage();
void pl11_nage(PLW *wk) {
    pl11_nage_tbl__1005[wk->step](wk);
    if (wk->frm_03 == 2) {
        catch_hosei1(wk);
        return;
    }
    catch_hosei0(wk);
}

void pl11_nage0();
void pl11_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x3C);
        return;
    }
    wk->vel_x = -0x40000;
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x3C);
}

void pl11_nage1();
void pl11_nage1(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v1;

    temp_v1 = wk->frm_03;
    temp_s0 = wk->opp;
    if (temp_v1 == 1) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x2B);
        } else {
            catch_out(wk, 0x2C);
        }
        ef_phit_blade_set(temp_s0, -0x1E, 0x43);
        return;
    }
    if (temp_v1 == 2) {
        pl_jump_sub(wk);
    }
    pl_char_move(wk);
}
