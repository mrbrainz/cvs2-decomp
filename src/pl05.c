#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl05_special();
void pl05_P_nage1();
extern void (*pl05_sp0_tbl__514[])();
void pl05_sp0();
void pl05_win0();
void pl05_init();
void em05_special();

void pl05_init(PLW *wk) {

}

extern void (*pl05_win_tbl__42[])();
void pl05_win();
void pl05_win(PLW *wk) {
    pl05_win_tbl__42[wk->step]();
}

void pl05_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl05_win1();
void pl05_win1(PLW *wk) {
    pl_char_move(wk);
    if (Sys->unk_125 == 0) {
        wk->step += 1;
        wk->unk_3C2[0] = 0;
        wk->unk_020 = (s8) wk->win_pose;
    }
}

extern void (*win_move_tbl__57[])();
void pl05_win2();
void pl05_win2(PLW *wk) {
    win_move_tbl__57[wk->unk_020]();
}

void type0_win(PLW *arg0);
void type0_win(PLW *arg0) {
    s16 temp_a0;
    u8 *temp_v1;
    u8 *field;

    temp_v1 = (u8 *)arg0 + 0x3C0;
    field = (u8 *)((u32)temp_v1 + 2);
    if (*field == 0) {
        pl_char_set(arg0, ANIM_KIND_SYS, arg0->unk_020 + 0x2C);
        *field += 1;
        arg0->timer = 0x78;
        arg0->vel_y = 0;
        return;
    }
    pl_char_move(arg0);
    if (arg0->frm_03 != 0) {
        arg0->vel_y += 0x400;
        arg0->pos_fx_y = arg0->ground_y + (aaCos(arg0->vel_y) * 0xA);
    }
    temp_a0 = arg0->timer;
    arg0->timer = temp_a0 - 1;
    if (temp_a0 == 0) {
        score_wait_set(arg0);
    }
}

void type1_win(PLW *arg0);
void type1_win(PLW *arg0) {
    s16 temp_a0;
    u8 *temp_v1;
    u8 *field;

    temp_v1 = (u8 *)arg0 + 0x3C0;
    field = (u8 *)((u32)temp_v1 + 2);
    if (*field == 0) {
        pl_char_set(arg0, ANIM_KIND_SYS, arg0->unk_020 + 0x2C);
        *field += 1;
        arg0->timer = 0x78;
        return;
    }
    pl_char_move(arg0);
    temp_a0 = arg0->timer;
    arg0->timer = temp_a0 - 1;
    if (temp_a0 == 0) {
        score_wait_set(arg0);
    }
}

extern void (*pl05_appear_tbl__84[2])();
void pl05_appear();
void pl05_appear(PLW *wk) {
    pl05_appear_tbl__84[wk->step]();
}

void pl05_app_int();
void pl05_app_int(PLW *wk) {
    wk->step += 1;
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    if (Rnd() & 1) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void pl05_app_mov(PLW *wk);
void pl05_app_mov(PLW *wk) {
    s8 temp_v1;

    if (Sys->unk_13F[3] == 0) {
        temp_v1 = wk->frm_03;
        if (temp_v1 & 1) {
            wk->frm_03 = temp_v1 & ~1;
            pls05_set(wk, 0, 0);
        }
        pl_suki_move(wk);
    }
}

extern void (*pl05_jatck_tbl__110[2])();
extern void (*pl05_nk_tbl__107[2])();
extern void (*pl05_np_tbl__106[2])();
extern void (*pl05_sk_tbl__109[])();
extern void (*pl05_sp_tbl__108[2])();
void pl05_atck(PLW *wk);
void pl05_atck(PLW *wk) {
    u8 temp_a1;

    temp_a1 = (u8) wk->unk_1F8[0];
    if (temp_a1 == 0) {
        wk->crouch = 0;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl05_np_tbl__106[wk->step](wk);
            return;
        }
        pl05_nk_tbl__107[wk->step](wk);
    } else if (temp_a1 == 1) {
        wk->crouch = 1;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl05_sp_tbl__108[wk->step](wk);
            return;
        }
        pl05_sk_tbl__109[wk->step](wk);
    } else if (temp_a1 == 2) {
        pl05_jatck_tbl__110[wk->step](wk);
    }
}

void pl05_nml_p00();
void pl05_nml_p00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v0;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v0 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v0) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 8) {
            var_a1 = 0;
        } else {
            var_a1 = 1;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 8) {
            var_a1 = 2;
        } else {
            var_a1 = 3;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 8) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl05_nml_k00();
void pl05_nml_k00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v1;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v1 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 8) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 8) {
            var_a1 = 8;
        } else {
            var_a1 = 9;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 8) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl05_sit_p00();
void pl05_sit_p00(PLW *wk) {
    u8 temp_a1;

    wk->step += 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {                              /* irregular */
    case 0:
        if (wk->lever_act & 8) {
            pl_atck_nml((s32) wk, NML_ANIM_CROUCH_LP);
            break;
        }
        pl_atck_nml((s32) wk, 0x1E);
        break;
    case 1:
        if (wk->lever_act & 8) {
            pl_atck_nml((s32) wk, NML_ANIM_CROUCH_MP);
            break;
        }
        pl_atck_nml((s32) wk, 0x1F);
        break;
    case 2:
        if (wk->lever_act & 8) {
            pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HP);
            break;
        }
        pl_atck_nml((s32) wk, 0x20);
        break;
    }
}

void pl05_sit_k00();
void pl05_sit_k00(PLW *wk) {
    u8 temp_a2;

    wk->step += 1;
    temp_a2 = wk->strength;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (wk->lever_act & 8) {
            pl_atck_nml((s32) wk, NML_ANIM_CROUCH_LK);
            break;
        }
        wk->step = 2;
        wk->vel_x = 0x80000;
        wk->acc_x = -0x10000;
        pl_atck_nml((s32) wk, 0x21);
        ef_smoke_dash_set(wk, (u8) wk->dir);
        break;
    case 1:
        if (wk->lever_act & 8) {
            pl_atck_nml((s32) wk, NML_ANIM_CROUCH_MK);
            break;
        }
        wk->step = 2;
        wk->vel_x = 0x98000;
        wk->acc_x = -0x10000;
        pl_atck_nml((s32) wk, 0x22);
        ef_smoke_dash_set(wk, (u8) wk->dir);
        break;
    case 2:
        if (wk->lever_act & 8) {
            pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
            break;
        }
        wk->step = 2;
        wk->vel_x = 0xB0000;
        wk->acc_x = -0x10000;
        pl_atck_nml((s32) wk, 0x23);
        ef_smoke_dash_set(wk, (u8) wk->dir);
        break;
    }
}

void pl05_sit_k02();
void pl05_sit_k02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if (wk->vel_x < 0) {
        wk->step = 1;
        pl_rate_clr(wk);
        pl_char_set(wk, ANIM_KIND_NML, wk->strength + 0x24);
    }
}

void pl05_jatck_set(PLW *wk);
void pl05_jatck_set(PLW *wk) {
    u8 temp_a3;
    s32 var_a1;

    wk->step = 3;
    temp_a3 = (u8) wk->is_kick;
    if ((temp_a3 == 0) && (wk->strength == 2) && (wk->lever_act & 2) && ((wk->ground_y + 0x30) < wk->pos_y)) {
        wk->unk_1F8[0] = 2;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 0;
        wk->vel_x = 0x54000;
        wk->acc_x = 0;
        wk->vel_y = -0x1F000;
        wk->acc_y = 0;
        rate_x_dir(wk);
        pl_atck_nml(wk, 0x33);
        return;
    }
    if ((temp_a3 != 0) && (wk->lever_act & 2) && ((wk->ground_y + 0x30) < wk->pos_y)) {
        wk->unk_1F8[0] = 2;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 0;
        switch (wk->strength) {
        case 0:
            wk->vel_x = 0x54000;
            wk->acc_x = 0;
            wk->vel_y = -0x1F000;
            wk->acc_y = 0;
            break;
        case 1:
            wk->vel_x = 0x34000;
            wk->acc_x = 0;
            wk->vel_y = -0x2E000;
            wk->acc_y = 0;
            break;
        case 2:
            wk->vel_x = 0x14000;
            wk->acc_x = 0;
            wk->vel_y = -0x3D000;
            wk->acc_y = 0;
            break;
        }
        rate_x_dir(wk);
        pl_atck_nml(wk, wk->strength + 0x34);
        return;
    }
    if (wk->unk_022 == 0) {
        if (temp_a3 == 0) {
            switch (wk->strength) {
            case 0: var_a1 = 0x12; break;
            case 1: var_a1 = 0x13; break;
            case 2: var_a1 = 0x14; break;
            }
        } else {
            switch (wk->strength) {
            case 0: var_a1 = 0x15; break;
            case 1: var_a1 = 0x16; break;
            case 2: var_a1 = 0x17; break;
            }
        }
    } else if (temp_a3 == 0) {
        switch (wk->strength) {
        case 0: var_a1 = 0x18; break;
        case 1: var_a1 = 0x19; break;
        case 2: var_a1 = 0x1A; break;
        }
    } else {
        switch (wk->strength) {
        case 0: var_a1 = 0x1B; break;
        case 1: var_a1 = 0x1C; break;
        case 2: var_a1 = 0x1D; break;
        }
    }
    if ((wk->lever_act & 8) != 8) {
        var_a1 += 0x15;
    }
    pl_atck_nml(wk, var_a1);
}

void pl05_jatck00();
void pl05_jatck00(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        pl_land_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->wait_timer = (s16) (wk->wait_timer + 5);
    }
}

s32 cmd_gc05_ck();
static s32 com_blast(s32 arg0);
static s32 com_fire(s32 arg0);
static s32 com_flame(s32 arg0);
static s32 com_ground(s32);
static s32 com_provoke_001D2B40(s32 arg0);
static s32 com_tenpest(PLW *arg0);
static s32 com_terepo(s32 arg0);
static s32 com_terepo0(s32 arg0);
static s32 com_terepo0_f(s32 arg0);
static s32 com_terepo_f(s32 arg0);
static s32 com_volkeino(s32 arg0);
void pl05_special_ck();
void pl05_special_ck(s32 arg0) {
    if ((com_tenpest((PLW *) arg0) == 0) && (com_ground(arg0) == 0) && (com_volkeino(arg0) == 0) && (com_terepo(arg0) == 0) && (com_terepo_f(arg0) == 0) && (com_terepo0(arg0) == 0) && (com_terepo0_f(arg0) == 0) && (com_flame(arg0) == 0) && (com_blast(arg0) == 0) && (com_fire(arg0) == 0) && (com_provoke_001D2B40(arg0) == 0)) {
        cmd_gc05_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc05_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 0xD;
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

static s32 com_ground(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) (arg0 + 0x300);
    if (cmd_236236p_check((PLW *) arg0, temp_s1) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

s32 super3_ck(PLW *);
static s32 com_tenpest(PLW *arg0) {
    if (cmd_6321463214p_check(arg0, (s16 *)((u8 *)arg0 + 0x308)) == 1) {
        if ((super3_ck(arg0) == 1) && (arg0->shell_cnt == 0) && (super_ok_ck(arg0) == 1)) {
            u8 temp_a1;
            pl_super_set(arg0);
            arg0->sp_id = SP_DHA_YOGA_TEMPEST;
            temp_a1 = arg0->opp_dir;
            arg0->dir = (s8) temp_a1;
            arg0->atck_flag = 1;
            arg0->strength = 2;
            pl_com_all_clr(arg0, temp_a1);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 com_volkeino(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x310;
    if (cmd_236236k_check(arg0, temp_s1) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xA;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 com_terepo(s32 arg0) {
    s32 temp_s0;
    u8 *temp_s2;

    temp_s0 = arg0 + 0x2D8;
    if (cmd_623p_check(arg0, temp_s0) == 1) {
        if (cmd_PP_check(arg0) == 1) {
            if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
                if (pl_sp_ok_ck(arg0) == 1) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 3;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
                    pl_sp_punch(arg0, temp_s0);
                    M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
                    M2C_FIELD(arg0, s8 *, 0x142) = 0;
                    return 1;
                }
            } else {
                temp_s2 = (u8 *) (arg0 + 0x3C0) + 3;
                if ((M2C_FIELD(arg0, u8 *, 0x3C3) == 0) && (pl_sp_ok_ck2(arg0) == 1)) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 3;
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
                    pl_sp_punch(arg0, temp_s0);
                    M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
                    M2C_FIELD(arg0, s8 *, 0x142) = 0;
                    *temp_s2 = 1;
                    return 1;
                }
            }
        }
    }
    return 0;
}

static s32 com_terepo_f(s32 arg0) {
    s32 temp_s0;
    u8 *temp_s2;

    temp_s0 = arg0 + 0x318;
    if (cmd_623k_check(arg0, temp_s0) == 1) {
        if (cmd_KK_check(arg0) == 1) {
            if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
                if (pl_sp_ok_ck(arg0) == 1) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 3;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
                    pl_sp_kick(arg0, temp_s0);
                    M2C_FIELD(arg0, s8 *, 0x1F9) = 1;
                    M2C_FIELD(arg0, s8 *, 0x142) = 0;
                    return 1;
                }
            } else {
                temp_s2 = (u8 *) (arg0 + 0x3C0) + 3;
                if ((M2C_FIELD(arg0, u8 *, 0x3C3) == 0) && (pl_sp_ok_ck2(arg0) == 1)) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 3;
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
                    pl_sp_kick(arg0, temp_s0);
                    M2C_FIELD(arg0, s8 *, 0x1F9) = 1;
                    M2C_FIELD(arg0, s8 *, 0x142) = 0;
                    *temp_s2 = 1;
                    return 1;
                }
            }
        }
    }
    return 0;
}

static s32 com_terepo0(s32 arg0) {
    s32 temp_s0;
    u8 *temp_s2;

    temp_s0 = arg0 + 0x2F8;
    if (cmd_421p_check(arg0, temp_s0) == 1) {
        if (cmd_PP_check(arg0) == 1) {
            if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
                if (pl_sp_ok_ck(arg0) == 1) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 7;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
                    pl_sp_punch(arg0, temp_s0);
                    M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
                    M2C_FIELD(arg0, s8 *, 0x142) = 0;
                    return 1;
                }
            } else {
                temp_s2 = (u8 *) (arg0 + 0x3C0) + 3;
                if ((M2C_FIELD(arg0, u8 *, 0x3C3) == 0) && (pl_sp_ok_ck2(arg0) == 1)) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 7;
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
                    pl_sp_punch(arg0, temp_s0);
                    M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
                    M2C_FIELD(arg0, s8 *, 0x142) = 0;
                    *temp_s2 = 1;
                    return 1;
                }
            }
        }
    }
    return 0;
}

static s32 com_terepo0_f(s32 arg0) {
    s32 temp_s0;
    u8 *temp_s2;

    temp_s0 = arg0 + 0x320;
    if (cmd_421k_check(arg0, temp_s0) == 1) {
        if (cmd_KK_check(arg0) == 1) {
            if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
                if (pl_sp_ok_ck(arg0) == 1) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 7;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
                    pl_sp_kick(arg0, temp_s0);
                    M2C_FIELD(arg0, s8 *, 0x1F9) = 1;
                    M2C_FIELD(arg0, s8 *, 0x142) = 0;
                    return 1;
                }
            } else {
                temp_s2 = (u8 *) (arg0 + 0x3C0) + 3;
                if ((M2C_FIELD(arg0, u8 *, 0x3C3) == 0) && (pl_sp_ok_ck2(arg0) == 1)) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 7;
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
                    pl_sp_kick(arg0, temp_s0);
                    M2C_FIELD(arg0, s8 *, 0x1F9) = 1;
                    M2C_FIELD(arg0, s8 *, 0x142) = 0;
                    *temp_s2 = 1;
                    return 1;
                }
            }
        }
    }
    return 0;
}

static s32 com_flame(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C8);
    if (cmd_63214p_check((PLW *)arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((PLW *)arg0) == 1)) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_blast(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D0;
    if (cmd_63214k_check((PLW *)arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((PLW *)arg0) == 1)) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_fire(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C0);
    if (cmd_236p_check((PLW *)arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((PLW *)arg0) == 1)) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_provoke_001D2B40(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            if ((M2C_FIELD(arg0, u8 *, 0x3C3) == 0) && (pl_sp_ok_ck2(arg0) == 1)) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 5;
                M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                return 1;
            }
        } else if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em05_special_ck(PLW *wk);
s32 em05_special_ck(PLW *wk) {
    switch ((u16)wk->sp_id) {
    case SP_DHA_YOGA_TELEPORT:
    case SP_DHA_YOGA_TELEPORT_GROUND:
    case 11:
    case 12:
        wk->unk_022 = wk->dir ^ wk->unk_49C[5];
        if (wk->strength == 0) {
            wk->unk_1F8[1] = 0;
        } else {
            wk->unk_1F8[1] = 1;
        }
        wk->atck_flag = 0;
        return 1;
    case SP_DHA_PROVOKE:
        if (wk->air_flag != 0) goto ret0;
        wk->atck_flag = 0;
        return 1;
    case SP_DHA_YOGA_FIRE:
    case SP_DHA_YOGA_FLAME:
    case SP_DHA_YOGA_BLAST:
        if (wk->air_flag != 0) goto ret0;
        if (wk->shell_cnt != 0) goto ret0;
        return 1;
    case SP_DHA_PROVOKE_2:
        if (wk->air_flag == 0) goto ret0;
        wk->atck_flag = 0;
        return 1;
    case SP_DHA_YOGA_TEMPEST:
        if (wk->air_flag != 0) goto ret0;
        if (wk->shell_cnt != 0) goto ret0;
        return em_super3_ck(wk);
    case SP_DHA_YOGA_STREAM:
    case SP_DHA_YOGA_VOLCANO:
        if (wk->air_flag != 0) goto ret0;
        if (wk->shell_cnt != 0) goto ret0;
        return em_super_ck(wk);
    }
ret0:
    return 0;
}

void em05_special(PLW *wk) {
    pl05_special(wk);
}

extern void (*pl05_sp_tbl__509[])();
void pl05_special(PLW *wk) {
    pl05_sp_tbl__509[(u16) wk->sp_id]();
}

void pl05_sp0(PLW *wk) {
    pl05_sp0_tbl__514[wk->step]();
}

void pl05_sp00();
void pl05_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xB);
}

M2C_UNK pshl05_set(PLW *, M2C_UNK, M2C_UNK);
void pl05_sp01();
void pl05_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl05_set(wk, 0, 0);
        CpSnd_pl_vo_Req(wk, 0x28);
    }
}

extern void (*pl05_sp1_tbl__529[])();
void pl05_sp1();
void pl05_sp1(PLW *wk) {
    pl05_sp1_tbl__529[wk->step]();
}

void pl05_sp10();
void pl05_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
}

void pl05_sp11();
void pl05_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl05_set(wk, 1, 0);
        CpSnd_pl_vo_Req(wk, 0x29);
    }
}

void pl05_sp12();
void pl05_sp12(PLW *wk) {
    pl_char_move(wk);
    if (wk->link == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x11);
    }
}

extern void (*pl05_sp2_tbl__550[])();
void pl05_sp2();
void pl05_sp2(PLW *wk) {
    pl05_sp2_tbl__550[wk->step]();
}

void pl05_sp20();
void pl05_sp20(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
}

void pl05_sp21();
void pl05_sp21(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl05_set(wk, 2, 0);
        CpSnd_pl_vo_Req(wk, 0x29);
    }
}

void pl05_sp22();
void pl05_sp22(PLW *wk) {
    if (wk->link == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x15);
    }
}

extern void (*pl05_sp3_tbl__571[])();
void pl05_sp3();
void pl05_sp3(PLW *wk) {
    wk->unk_19B[1] = 1;
    pl05_sp3_tbl__571[wk->step]();
}

void pl05_sp30();
void pl05_sp30(PLW *wk) {
    PLW *hp_opp = wk->opp;
    wk->step += 1;
    wk->atck_flag = 0;
    wk->unk_240[5] = 1;
    M2C_FIELD(wk, s16 *, 0x3C4) = (s16) hp_opp->pos_x;
    M2C_FIELD(wk, s32 *, 0x3C8) = 0xA;
    pl_char_set(wk, ANIM_KIND_SP, 7);
}

void pl05_sp31(PLW *wk);
void pl05_sp31(PLW *wk) {
    s32 t;
    s16 d;

    pl_char_move(wk);
    t = ((s32 *)wk->unk_3C0)[2];
    if (t > 0) {
        ((s32 *)wk->unk_3C0)[2] = t - 1;
        wk->disp_flags = 0x20;
        wk->alpha = (f32) ((s32 *)wk->unk_3C0)[2] / 10.0f;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->unk_3C0[0] = 0x20;
        d = wk->pos_x - ((s16 *)wk->unk_3C0)[2];
        ((s16 *)wk->unk_3C0)[3] = d;
        if (d < 0) {
            ((s16 *)wk->unk_3C0)[3] = -((s16 *)wk->unk_3C0)[3];
        }
        if ((u8)wk->unk_1F8[1] == 0) {
            wk->vel_x = 0x40000;
        } else {
            wk->vel_x = 0x80000;
        }
        wk->acc_x = 0;
        rate_x_dir(wk);
    }
}

void pl05_sp32();
void pl05_sp32(PLW *wk) {
    PLW *temp_s1;
    u8 temp_a0;

    temp_s1 = wk->opp;
    pl_rate_add_x();
    temp_a0 = wk->unk_3C0[0];
    wk->unk_3C0[0] = temp_a0 - 1;
    if (temp_a0 == 0) {
        wk->step += 1;
        wk->disp_flags = 0x20;
        wk->alpha_bits = 0;
        pl_char_set(wk, ANIM_KIND_SP, 8);
        pl_rate_add_x(wk);
        if ((wk->pos_x - temp_s1->pos_x) < 0) {
            wk->dir = 1;
            return;
        }
        wk->dir = 0;
    }
}

void pl05_sp33(PLW *wk);
void pl05_sp33(PLW *wk) {
    u8 *base = (u8 *)wk + 0x3C0;
    s32 temp_v1;

    temp_v1 = M2C_FIELD(base, s32 *, 8);
    if (temp_v1 < 0x14) {
        M2C_FIELD(base, s32 *, 8) = temp_v1 + 1;
        wk->disp_flags = 0x20;
        wk->alpha = (f32) M2C_FIELD(base, s32 *, 8) / 20.0f;
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        if (wk->air_flag == 0) {
            wk->step += 1;
            wk->disp_flags = 0;
            wk->alpha = 1.0f;
            pl_land_sd(wk);
            pl_char_set(wk, ANIM_KIND_SP, 0x2C);
            return;
        }
        wk->unk_022 = 0;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x5000;
        pl_to_ochi(wk);
        wk->unk_240[5] = 0;
        wk->step = 1;
    }
}

extern void (*pl05_sp4_tbl__618[2])();
void pl05_sp4();
void pl05_sp4(PLW *wk) {
    pl05_sp4_tbl__618[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl05_sp40();
void pl05_sp40(PLW *wk) {
    provoke_gauge_up();
    wk->step += 1;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 9);
}

extern void (*pl05_sp5_tbl__627[2])();
void pl05_sp5();
void pl05_sp5(PLW *wk) {
    pl05_sp5_tbl__627[wk->step]();
}

void pl05_sp50();
void pl05_sp50(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    provoke_gauge_up();
    wk->wait_timer = 0xF0;
    wk->vel_x = 0;
    wk->acc_x = 0;
    wk->vel_y = 0x8000;
    wk->acc_y = -0x800;
    pl_char_set(wk, ANIM_KIND_SP, 0xA);
}

void pl05_sp51(PLW *wk);
void pl05_sp51(PLW *wk) {
    s16 temp_v1_3;
    s32 temp_v1;
    u16 temp_v1_2;

    pl_rate_add_y();
    pl_char_move(wk);
    temp_v1 = wk->vel_y;
    if (temp_v1 < (s32) 0xFFFE0000) {
        wk->vel_y = temp_v1 - wk->acc_y;
    }
    if (wk->is_cpu == 0) {
        temp_v1_2 = wk->raw_lever;
        if (temp_v1_2 & 0xC) {
            if (temp_v1_2 & 4) {
                wk->pos_fx_x = wk->pos_fx_x - 0x4000;
            } else {
                wk->pos_fx_x = wk->pos_fx_x + 0x4000;
            }
        }
    }
    if (land_pos_ck((s32) wk) != 1) {
        temp_v1_3 = wk->wait_timer - 1;
        wk->wait_timer = temp_v1_3;
        if ((s16) temp_v1_3 == 0) {
            goto block_12;
        }
    } else {
block_12:
        pl_to_ochi(wk);
    }
}

extern void (*pl05_sp6_tbl__653[])();
void pl05_sp6();
void pl05_sp6(PLW *wk) {
    pl05_sp6_tbl__653[wk->step]();
}

M2C_UNK combo_calc(PLW *);
void pl05_sp60();
void pl05_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_3C0[0] = 0x32;
    wk->unk_190[3] = 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x19);
    combo_calc(wk);
}

void pl05_sp61();
void pl05_sp61(PLW *wk) {
    wk->unk_3C0[0] -= 1;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x24, 0x5A);
        CpSnd_pl_vo_Req(wk, 0x1D);
    }
    pl_char_move(wk);
}

void pl05_sp62();
void pl05_sp62(PLW *wk) {
    u8 temp_v1;

    temp_v1 = wk->unk_3C0[0];
    wk->unk_3C0[0] = temp_v1 - 1;
    if ((s32) temp_v1 <= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->unk_022 = 0x10;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1A);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK CpSnd_pl_vo_Req(PLW *, M2C_UNK);
void pl05_sp63();
void pl05_sp63(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        CpSnd_pl_vo_Req(wk, 0x1E);
    }
}

void pl05_sp64();
void pl05_sp64(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->unk_190[3] = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x27);
    }
}

extern void (*pl05_sp7_tbl__687[])();
void pl05_sp7();
void pl05_sp7(PLW *wk) {
    wk->unk_19B[1] = 1;
    pl05_sp7_tbl__687[wk->step]();
}

void pl05_sp70();
void pl05_sp70(PLW *wk) {
    PLW *hp_opp = wk->opp;
    wk->step += 1;
    wk->atck_flag = 0;
    wk->unk_240[5] = 1;
    M2C_FIELD(wk, s16 *, 0x3C4) = (s16) hp_opp->pos_x;
    M2C_FIELD(wk, s32 *, 0x3C8) = 0xA;
    pl_char_set(wk, ANIM_KIND_SP, 7);
}

void pl05_sp71(PLW *wk);
void pl05_sp71(PLW *wk) {
    s32 t;
    s16 d;

    pl_char_move(wk);
    t = ((s32 *)wk->unk_3C0)[2];
    if (t > 0) {
        ((s32 *)wk->unk_3C0)[2] = t - 1;
        wk->disp_flags = 0x20;
        wk->alpha = (f32) ((s32 *)wk->unk_3C0)[2] / 10.0f;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->unk_3C0[0] = 0x16;
        d = wk->pos_x - ((s16 *)wk->unk_3C0)[2];
        ((s16 *)wk->unk_3C0)[3] = d;
        if (d < 0) {
            ((s16 *)wk->unk_3C0)[3] = -((s16 *)wk->unk_3C0)[3];
        }
        if ((u8)wk->unk_1F8[1] == 0) {
            wk->vel_x = -0x700000;
        } else {
            wk->vel_x = -0xF00000;
        }
        wk->acc_x = 0;
        rate_x_dir(wk);
        pl_rate_add_x(wk);
    }
}

extern void (*pl05_sp8_tbl__712[])();
void pl05_sp8();
void pl05_sp8(PLW *wk) {
    pl05_sp8_tbl__712[wk->step]();
}

void pl05_sp80();
void pl05_sp80(PLW *wk) {
    wk->step += 1;
    wk->unk_190[3] = 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x25);
    combo_calc(wk);
}

void pl05_sp81();
void pl05_sp81(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x24, 0x5A);
        CpSnd_pl_vo_Req(wk, 0x1D);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl05_sp82();
void pl05_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl05_sp83();
void pl05_sp83(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl05_set(wk, 3, 0);
        CpSnd_pl_vo_Req(wk, 0x1F);
        pl_sliding_sd(wk);
        CpSnd_pl_vo_Req(wk, 0x2C);
    }
}

void pl05_sp84();
void pl05_sp84(PLW *wk) {
    if (wk->link == 0) {
        wk->step += 1;
        wk->unk_190[3] = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x26);
    }
}

extern void (*pl05_sp9_tbl__745[])();
void pl05_sp9();
void pl05_sp9(PLW *wk) {
    pl05_sp9_tbl__745[wk->step]();
}

void pl05_sp90();
void pl05_sp90(PLW *wk) {
    wk->step += 1;
    wk->unk_190[3] = 1;
    wk->strength = 2;
    pl_char_set(wk, ANIM_KIND_SP, 0x23);
    combo_calc(wk);
}

void pl05_sp91();
void pl05_sp91(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x24, 0x5A);
        CpSnd_pl_vo_Req(wk, 0x1D);
    }
    pl_char_move(wk);
}

void pl05_sp92();
void pl05_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl05_sp93();
void pl05_sp93(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl05_set(wk, 5, 0);
        CpSnd_pl_vo_Req(wk, 0x2C);
    }
}

void pl05_sp94();
void pl05_sp94(PLW *wk) {
    if (wk->link == 0) {
        wk->step += 1;
        wk->unk_190[3] = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x24);
    }
}

extern void (*pl05_spa_tbl__778[])();
void pl05_spa();
void pl05_spa(PLW *wk) {
    pl05_spa_tbl__778[wk->step]();
}

void pl05_spa0();
void pl05_spa0(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    wk->unk_190[3] = 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x2A);
    combo_calc(wk);
}

void pl05_spa1();
void pl05_spa1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x3B, 0x29);
        CpSnd_pl_vo_Req(wk, 0x1D);
    }
    pl_char_move(wk);
}

void pl05_spa2();
void pl05_spa2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl05_spa3();
void pl05_spa3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl05_set(wk, 4, 0);
        CpSnd_pl_vo_Req(wk, 0x2C);
    }
}

void pl05_spa4();
void pl05_spa4(PLW *wk) {
    if (wk->link == 0) {
        wk->step += 1;
        wk->unk_190[3] = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x2B);
    }
}

extern void (*pl05_spd_tbl__811[])();
void pl05_spd();
void pl05_spd(PLW *wk) {
    pl05_spd_tbl__811[wk->step]();
}

void pl05_spd0();
void pl05_spd0(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0xB0000;
    wk->acc_x = -0x10000;
    ef_smoke_dash_set(wk, (u8) wk->dir);
    pl_char_set(wk, ANIM_KIND_SP, 0x2D);
}

void pl05_spd1();
void pl05_spd1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if (wk->vel_x < 0) {
        wk->step += 1;
        pl_rate_clr(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x2E);
    }
}

extern void (*pl05_K_nage_tbl__833[])();
extern void (*pl05_P_nage_tbl__832[])();
void pl05_nage();
void pl05_nage(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        pl05_P_nage_tbl__832[wk->step]();
        catch_hosei0(wk);
        return;
    }
    pl05_K_nage_tbl__833[wk->step]();
    catch_hosei0(wk);
}

void pl05_P_nage0();
void pl05_P_nage0(PLW *wk) {
    wk->step += 1;
    wk->wait_timer = 0xB4;
    wk->timer = 0;
    wk->timer2 = 0;
    pl_char_set(wk, ANIM_KIND_SP, 4);
    pl05_P_nage1(wk);
}

void pl05_P_nage1(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v0;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        ef_phit_set(wk, -0x2E, 0x46);
        temp_v0 = wk->timer;
        if (temp_v0 == 0) {
            wk->timer = temp_v0 + 1;
            catch_dm_calc3(wk, 2);
        } else {
            catch_dm_calc3(wk, 3);
        }
        if ((temp_s1->vital <= 0) || (wk->timer2 != 0)) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 5);
            return;
        }
        goto block_9;
    }
block_9:
    pl_furi_check(wk);
    if ((wk->timer != 0) && (pl_nige_check(wk, temp_s1) == 1)) {
        wk->timer2 = 1;
    }
}

void pl05_P_nage2();
void pl05_P_nage2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 1);
        ef_phit_set(wk, -0x2E, 0x46);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl05_K_nage0();
void pl05_K_nage0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 6);
    wk->dir ^= 1;
    wk->opp_dir ^= 1;
}

void pl05_K_nage1();
void pl05_K_nage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 4);
        return;
    }
    pl_char_move(wk);
}

void pl05_K_nage2();
void pl05_K_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
