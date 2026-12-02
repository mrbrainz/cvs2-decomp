#include "common.h"
#include "plw.h"
void pl2c_win0();
void pl2c_spa0();
void pl2c_sp83();
#include "m2c.h"
void pl2c_special();
void pl2c_sp40();
extern void (*pl2c_sp0_tbl__673[])();
void pl2c_sp0();
void em2c_special();

M2C_UNK efct2c_set();
M2C_UNK pls2c_set(PLW *, M2C_UNK, M2C_UNK);
void pl2c_init();
void pl2c_init(PLW *wk) {
    efct2c_set();
    pls2c_set(wk, 4, 0);
}

extern void (*pl2c_win_tbl__42[])();
void pl2c_win();
void pl2c_win(PLW *wk) {
    pl2c_win_tbl__42[wk->step]();
}

void pl2c_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl2c_win1();
void pl2c_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_00391690[];
void pl2c_win2();
void pl2c_win2(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    u8 temp_a1;

    fa_wk_1C = (void *)wk;
    temp_a1 = *((u8 *)win_chr_tbl__57_00391690 + wk->win_pose);
    wk->step += 1;
    fa_wk_1C->v = 0;
    if (temp_a1 != 2) {
        pl_char_set(wk, ANIM_KIND_SYS, temp_a1 + 0x2C);
        return;
    }
    wk->step += 1;
    fa_wk_1C->v = 0x23;
    pls2c_set(wk, 1, 0);
}

void pl2c_win3(PLW *wk);
void pl2c_win3(PLW *wk) {
    s16 temp_v1_2;
    u8 temp_v1;

    pl_char_move(wk);
    if ((s8)wk->frm_flags == 1) {
        wk->frm_flags = 0;
        cam_shake_set(0U);
    }
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        temp_v1 = wk->win_pose;
        switch (temp_v1) {
        case 0:
        case 4:
            pl_speech(wk, 6);
            wk->timer = 0x1E;
            break;
        case 1:
        case 3:
        case 5:
            if (Rnd() & 1) {
                pl_speech(wk, 5);
                wk->timer = 0x48;
            } else {
                pl_speech(wk, 7);
                wk->timer = 0x36;
            }
            break;
        case 2:
            break;
        }
    }
    temp_v1_2 = wk->timer;
    if (temp_v1_2 != 0) {
        wk->timer = temp_v1_2 - 1;
    }
    if ((wk->timer == 0) && ((s8)wk->frm_flags < 0)) {
        score_wait_set(wk);
    }
}

void pl2c_win4();
void pl2c_win4(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;

    temp_v1 = wk->timer;
    if (temp_v1 != 0) {
        temp_v1_2 = temp_v1 - 1;
        wk->timer = temp_v1_2;
        if ((s16) temp_v1_2 == 0) {
            pl_char_set(wk, ANIM_KIND_SYS, 0x2E);
        }
    } else {
        score_wait_wait(wk);
    }
}

extern void (*pl2c_appear_tbl__98[])();
extern void (*vs02_appear_tbl__99[])();
void pl2c_appear();
void pl2c_appear(PLW *wk) {
    if (wk->opp->char_id == CHAR_CHU) {
        vs02_appear_tbl__99[wk->step]();
        return;
    }
    pl2c_appear_tbl__98[wk->step]();
}

void pl2c_appear0(PLW *wk);
void pl2c_appear0(PLW *wk) {
    s16 temp_a3;
    s8 temp_a0;

    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    wk->timer2 = 0;
    wk->unk_020 = (s8) (Rnd() % 3U);
    temp_a0 = wk->unk_020;
    switch (temp_a0) {                              /* irregular */
    case 0:
        wk->timer = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        break;
    case 1:
        wk->timer = 0x10;
        wk->dir ^= 1;
        wk->unk_1B1[1] = 1;
        wk->unk_1B1[0] = 1;
        wk->pos_x += (wk->slot == 0) ? 0x164 : -0x164;
        wk->pos_y = wk->ground_y + 0x50;
        wk->vel_x = 0xA4000;
        wk->acc_x = -0x2000;
        wk->vel_y = 0x58000;
        wk->acc_y = -0x5000;
        wk->air_flag = 1;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
        CpSnd_cm_vo_Req(wk, 0x54);
        break;
    case 2:
        wk->timer = 0;
        pls2c_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x52);
        break;
    }
}

extern void (*pl2c_appear_mov_tbl__121[])();
void pl2c_appear1();
void pl2c_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pl2c_appear_mov_tbl__121[wk->unk_020]();
    }
}

void pl2c_appear2();
void pl2c_appear2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        wk->unk_020 = 0;
        wk->timer = 0;
        wk->timer2 = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    pl_char_move(wk);
}

void pl2c_appear00(PLW *wk) {
    s32 tbl[3] = {0, 1, 2};
    s16 temp_v0;

    if (wk->timer2 == 0) {
        pl_char_move(wk);
        if (wk->frm_03 == 1) {
            wk->timer2 += 1;
            wk->timer = pl_speech(wk, tbl[(u32)(Sys->unk_03B[0xC6] + Rnd()) % 3]);
        }
    } else {
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SYS, 0x50);
            return;
        }
        pl_char_move(wk);
    }
}

extern u8 pl_init_pos_tbl[];

void pl2c_appear10(PLW *wk) {
    s16 temp_v1;
    s8 temp_a1;

    if (wk->timer2 == 0) {
        temp_v1 = wk->timer;
        if (temp_v1 > 0) {
            wk->timer = temp_v1 - 1;
            return;
        }
        pl_rate_add();
        if (land_pos_ck((s32) wk) == 1) {
            wk->timer2 += 1;
            wk->timer = 0;
            land_pos_set(wk);
            wk->air_flag = 0;
            wk->pos_fx_x = *(s32 *)(pl_init_pos_tbl + (wk->slot * 0xC));
            wk->pos_x += (s16)(wk->slot == 0 ? 0x18 : -0x18);
            wk->frm_time = 1;
            pl_char_move(wk);
            return;
        }
        pl_char_move(wk);
        if (wk->frm_03 == 2) {
            wk->frm_03 = 0;
            pls2c_set(wk, 3, 0);
        }
    } else {
        pl_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            wk->dir ^= 1;
            wk->unk_1B1[1] = 0;
            wk->unk_1B1[0] = 0;
            temp_a1 = wk->slot;
            wk->pos_fx_x = *(s32 *)(pl_init_pos_tbl + (temp_a1 * 0xC));
            pl2c_appear2(wk);
        }
    }
}

void pl2c_appear20();
void pl2c_appear20(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    s16 temp_v0;

    fa_wk_1E = (void *)wk;
    fa_wk_1C = (void *)wk;
    if (fa_wk_1E->v == 0) {
        pl_char_move(wk);
        if (wk->frm_03 == 1) {
            fa_wk_1E->v = (s16) (fa_wk_1E->v + 1);
            fa_wk_1C->v = pl_speech(wk, 1);
        }
    } else {
        temp_v0 = fa_wk_1C->v - 1;
        fa_wk_1C->v = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SYS, 0x53);
            return;
        }
        pl_char_move(wk);
    }
}

void vs02_appear0_00255BF0();
void vs02_appear0_00255BF0(PLW *wk) {
    wk->step += 1;
    wk->timer = 0;
    wk->acc_x = 0;
    wk->vel_x = 0;
    wk->vel_y = 0x40000;
    wk->acc_y = -0x4000;
    pl_char_set(wk, ANIM_KIND_SYS, 0x54);
}

void vs02_appear1_00255C30();
void vs02_appear1_00255C30(PLW *wk) {
    PLW *temp_a1;
    s16 temp_v0;
    s16 temp_v0_2;

    temp_a1 = wk->opp;
    if ((Sys->unk_13F[3] == 0) && (temp_a1->timer2 > 0)) {
        temp_v0 = wk->timer;
        if (temp_v0 != 0) {
            temp_v0_2 = temp_v0 - 1;
            wk->timer = temp_v0_2;
            if ((s16) temp_v0_2 == 0) {
                wk->step += 1;
                pl_char_set(wk, ANIM_KIND_SYS, 0x55);
                return;
            }
        }
        if (wk->frm_02 == 0) {
            pl_jump_sub(wk, temp_a1);
            pl_char_move(wk);
        } else {
            land_pos_set(wk);
            pl_char_move(wk);
        }
        if (wk->frm_03 == 1) {
            wk->frm_03 = 0;
            wk->timer = pl_speech(wk, 0);
        }
    }
}

extern void (*pl2c_jatck_tbl__205[2])();
extern void (*pl2c_nk_tbl__202[])();
extern void (*pl2c_np_tbl__201[])();
extern void (*pl2c_sk_tbl__204[])();
extern void (*pl2c_sp_tbl__203[2])();
void pl2c_atck();
void pl2c_atck(PLW *wk) {
    u8 temp_v0;

    temp_v0 = (u8) wk->unk_1F8[0];
    if (temp_v0 == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl2c_np_tbl__201[wk->step]();
            return;
        }
        pl2c_nk_tbl__202[wk->step]();
        return;
    }
    if ((temp_v0 & 0xFF) == 1) {
        wk->crouch = 1;
        if ((u8) wk->is_kick == 0) {
            pl2c_sp_tbl__203[wk->step]();
            return;
        }
        pl2c_sk_tbl__204[wk->step]();
        return;
    }
    wk->crouch = 0;
    pl2c_jatck_tbl__205[wk->step]();
}

void pl2c_nml_p00();
void pl2c_nml_p00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v0;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v0 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v0) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x20) {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 5;
            var_a1 = 0;
        } else {
            var_a1 = 1;
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 5;
        }
        break;
    case 1:
        ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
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

void pl2c_nml_p02(PLW *wk);
void pl2c_nml_p02(PLW *wk) {
    u16 temp_v1;
    u16 var_v1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    } else {
        if ((wk->is_cpu == 0) && (wk->hit_flag != 0)) {
            temp_v1 = wk->atck_btn;
            if (temp_v1 != 0) {
                var_v1 = temp_v1 & 0xFFFF;
                wk->atck_btn = 0;
            } else {
                var_v1 = wk->lever_trg;
            }
            if ((var_v1 & 0xFFFF & 0x400) && !(wk->lever & 0xF)) {
                wk->step += 1;
                wk->hit_flag = 0;
                pl_char_set(wk, ANIM_KIND_NML, 0x21);
                return;
            }
        }
        return;
    }
}

void pl2c_nml_p03();
void pl2c_nml_p03(PLW *wk) {
    u16 temp_v1;
    u16 var_v1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((wk->is_cpu == 0) && (wk->hit_flag != 0)) {
        temp_v1 = wk->atck_btn;
        if (temp_v1 != 0) {
            var_v1 = temp_v1 & 0xFFFF;
            wk->atck_btn = 0;
        } else {
            var_v1 = wk->lever_trg;
        }
        if ((var_v1 & 0xFFFF & 0x400) && ((wk->lever & 0xF) == 8)) {
            wk->step = 7;
            wk->hit_flag = 0;
            wk->vel_x = 0x1C0000;
            wk->acc_x = 0;
            pl_rate_dir_x(wk);
            pls2c_set(wk, 2, 0);
            pl_char_set(wk, ANIM_KIND_NML, 0x22);
        }
    }
}

void pl2c_nml_p04();
void pl2c_nml_p04(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl2c_nml_p05(PLW *wk);
void pl2c_nml_p05(PLW *wk) {
    u16 temp_v1;
    u16 var_v1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    } else {
        if (wk->is_cpu == 0) {
            if (wk->hit_flag != 0) {
                temp_v1 = wk->atck_btn;
                if (temp_v1 != 0) {
                    var_v1 = temp_v1 & 0xFFFF;
                    wk->atck_btn = 0;
                } else {
                    var_v1 = wk->lever_trg;
                }
                if ((var_v1 & 0xFFFF & 0x10) && !(wk->lever & 0xF)) {
                    wk->step += 1;
                    wk->hit_flag = 0;
                    pl_char_set(wk, ANIM_KIND_NML, NML_ANIM_CLOSE_LK);
                    return;
                }
            }
            if ((wk->frm_03 < 0) && (pl_rensya(wk) == 1)) {
                wk->step = 0;
            }
        }
        return;
    }
}

void pl2c_nml_p06();
void pl2c_nml_p06(PLW *wk) {
    u16 temp_v1;
    u16 var_v1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((wk->is_cpu == 0) && (wk->hit_flag != 0)) {
        temp_v1 = wk->atck_btn;
        if (temp_v1 != 0) {
            var_v1 = temp_v1 & 0xFFFF;
            wk->atck_btn = 0;
        } else {
            var_v1 = wk->lever_trg;
        }
        if ((var_v1 & 0xFFFF & 0x200) && !(wk->lever & 0xF)) {
            wk->step = 4;
            wk->hit_flag = 0;
            pl_atck_nml((s32) wk, 0x23);
        }
    }
}

void pl2c_nml_p07();
void pl2c_nml_p07(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        wk->unk_1DA[0] = 6;
    }
}

void pl2c_nml_k00(PLW *wk, s32 arg1);
void pl2c_nml_k00(PLW *wk, s32 arg1) {
    s32 var_a1;
    u8 temp_a2;

    var_a1 = arg1;
    wk->step += 1;
    temp_a2 = wk->strength;
    switch (temp_a2) {
    case 0:
        if (wk->target_dist < 0x30) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
        break;
    case 1:
        if (wk->lever_act & 4) {
            wk->step = 2;
            wk->vel_y = 0x40000;
            var_a1 = 0x1E;
            wk->acc_y = -0x8000;
        } else if (wk->target_dist < 0x30) {
            wk->step = 6;
            var_a1 = 8;
            wk->jump_type = 0;
        } else {
            wk->step = 6;
            var_a1 = 9;
            wk->jump_type = 0;
        }
        break;
    case 2:
        if (wk->target_dist < 0x30) {
            var_a1 = 0xA;
            wk->step = 4;
        } else {
            var_a1 = 0xB;
            wk->step = 3;
        }
        break;
    }
    pl_atck_nml(wk, var_a1);
}

extern u8 pl2c_k02_tbl__353[];
void pl2c_nml_k02();
void pl2c_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    wk->vel_x = (((s32 *)pl2c_k02_tbl__353)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
    if (wk->frm_03 != 0) {
        wk->air_flag = 0;
        wk->pos_y = wk->ground_y;
        wk->pos_y_frac = 0;
        return;
    }
    wk->air_flag = 1;
    pl_rate_add_y(wk);
}

void pl2c_nml_k03();
void pl2c_nml_k03(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_02 != 0) {
        wk->vel_x = 0x100000;
        wk->frm_02 = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_rate_add_x(wk);
    }
}

void pl2c_nml_k04();
void pl2c_nml_k04(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x10000;
        wk->acc_x = 0;
        wk->vel_y = 0x38000;
        wk->acc_y = -0x6000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl2c_nml_k05();
void pl2c_nml_k05(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        wk->frm_time = 1;
        pl_char_move(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

void pl2c_nml_k06();
void pl2c_nml_k06(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_atck_move();
    if ((wk->hit_flag != 0) && (wk->jump_type == 1)) {
        temp_s0->juggle_cnt = 0;
        wk->air_flag = 1;
        pl_jump_set(wk);
    }
}

void pl2c_sit_p00();
void pl2c_sit_p00(PLW *wk) {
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

void pl2c_sit_k00();
void pl2c_sit_k00(PLW *wk) {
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
        wk->step = 2;
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

extern u8 pl2c_sit_k02_tbl__420[];
void pl2c_sit_k02();
void pl2c_sit_k02(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
        return;
    }
    wk->vel_x = (((s32 *)pl2c_sit_k02_tbl__420)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
}

void pl2c_jatck00(PLW *wk);
void pl2c_jatck00(PLW *wk) {
    u16 var_v0;

    if ((u8) wk->is_kick != 0) {
        pl_char_move(wk);
        if (wk->frm_02 == 0) {
            pl_rate_add(wk);
        }
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            wk->crouch = 0;
            land_pos_set(wk);
            wk->air_flag = 0;
            wk->atck_flag = 0;
            wk->atck_btn = 0;
            wk->unk_1DE[1] = 0;
            pl_com_clr(&wk->unk_258[0x10]);
            pl_to_clr(wk);
            if (wk->jump_type == -1) {
                wk->jump_type = 0;
                wk->wait_timer = 7;
            } else {
                wk->jump_type = 0;
                wk->wait_timer = 0;
            }
            wk->atck_flag = 0;
            wk->vel_x = 0x100000;
            wk->acc_x = 0;
            pl_rate_dir_x(wk);
            pl_atck_nml(wk, 0x20);
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
        }
    } else {
        if (wk->strength == 0) {
            if (wk->hit_flag != 0) {
                if (wk->atck_btn != 0) {
                    var_v0 = wk->atck_btn;
                } else {
                    var_v0 = wk->lever_trg;
                }
                if ((var_v0 & 0xFFFF & 0x400) && (wk->frm_02 != 0) && ((wk->lever & 0xF) == 4)) {
                    wk->strength = 2;
                    wk->hit_flag = 0;
                    pl_atck_nml(wk, 0x24);
                    return;
                }
                goto block_17;
            }
block_17:
            goto block_18;
        }
block_18:
        pl_char_move(wk);
        pl_jump_sub(wk);
        if (land_pos_ck((s32) wk) == 1) {
            pl_land_set(wk);
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
        }
    }
}

void pl2c_jatck_set(PLW *wk);
void pl2c_jatck_set(PLW *wk) {
    u8 temp_a1;

    wk->step = 3;
    temp_a1 = (u8) wk->is_kick;
    if ((temp_a1 != 0) && (wk->unk_022 >= 0) && ((wk->lever_act & 6) == 6) && ((wk->ground_y + 0x40) < wk->pos_y)) {
        wk->unk_1F8[0] = 2;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 0;
        wk->acc_x = 0;
        wk->vel_y = -0x20000;
        wk->acc_y = -0x4000;
        switch (wk->strength) {
        case 0: wk->vel_x = 0x20000; break;
        case 1: wk->vel_x = 0x40000; break;
        case 2: wk->vel_x = 0x60000; break;
        }
        rate_x_dir(wk);
        pl_atck_nml(wk, 0x1F);
        return;
    }
    if (wk->unk_022 == 0) {
        if (temp_a1 == 0) {
            switch (wk->strength) {
            case 0:
                wk->unk_1F8[0] = 2;
                wk->routine_0 = 1;
                wk->routine_1 = 0;
                wk->routine_2 = 5;
                wk->step = 0;
                pl_atck_nml(wk, NML_ANIM_NJUMP_LP);
                break;
            case 1: pl_atck_nml(wk, NML_ANIM_NJUMP_MP); break;
            case 2: pl_atck_nml(wk, NML_ANIM_NJUMP_HP); break;
            }
        } else {
            switch (wk->strength) {
            case 0: pl_atck_nml(wk, NML_ANIM_NJUMP_LK); break;
            case 1: pl_atck_nml(wk, NML_ANIM_NJUMP_MK); break;
            case 2: pl_atck_nml(wk, NML_ANIM_NJUMP_HK); break;
            }
        }
    } else if (temp_a1 == 0) {
        switch (wk->strength) {
        case 0:
            wk->unk_1F8[0] = 2;
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 5;
            wk->step = 0;
            pl_atck_nml(wk, NML_ANIM_DJUMP_LP);
            break;
        case 1: pl_atck_nml(wk, NML_ANIM_DJUMP_MP); break;
        case 2: pl_atck_nml(wk, NML_ANIM_DJUMP_HP); break;
        }
    } else {
        switch (wk->strength) {
        case 0: pl_atck_nml(wk, NML_ANIM_DJUMP_LK); break;
        case 1: pl_atck_nml(wk, NML_ANIM_DJUMP_MK); break;
        case 2: pl_atck_nml(wk, NML_ANIM_DJUMP_HK); break;
        }
    }
}

s32 cmd_gc2c_ck();
static s32 cmd_kyuu_ck(s32 arg0);
s32 cmd_provoke_ck_00257380(s32);
static s32 cmd_sp_maha_ck(s32 arg0);
static s32 cmd_sp_ranbu_ck_00256FB0(s32 arg0);
static s32 cmd_sp_ren_ck();
static s32 cmd_sp_you_ck(s32 arg0);
static s32 cmd_tensin_ck_00257090(s32 arg0);
static s32 cmd_tetu_ck(s32 arg0);
static s32 cmd_tora_ck(PLW *wk);
static s32 cmd_zetu_ck(s32 arg0);
void pl2c_special_ck();
void pl2c_special_ck(s32 arg0) {
    if ((cmd_sp_ren_ck() == 0) && (cmd_sp_maha_ck(arg0) == 0) && (cmd_sp_you_ck(arg0) == 0) && (cmd_sp_ranbu_ck_00256FB0(arg0) == 0) && (cmd_tensin_ck_00257090(arg0) == 0) && (cmd_tetu_ck(arg0) == 0) && (cmd_zetu_ck(arg0) == 0) && (cmd_kyuu_ck(arg0) == 0) && (cmd_tora_ck((PLW *) arg0) == 0) && (cmd_provoke_ck_00257380(arg0) == 0)) {
        cmd_gc2c_ck(arg0);
    }
}

static s32 cmd_sp_ren_ck(PLW *arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) ((u8 *)arg0 + 0x2E8);
    if (cmd_236236p_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_YUN_SOURAI_RENGEKI;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_sp_maha_ck(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x300;
    if (cmd_236236k_check(arg0, temp_s1) == 1) {
        if ((M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) &&
            (super_ck((PLW *) arg0) == 1) &&
            (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_sp_you_ck(s32 arg0) {
    s32 uninit_v0;
    u8 temp_a1;

    if (cmd_214214p_check(arg0, arg0 + 0x2F0) == 1) {
        if (super3_ck(arg0) == 1) {
            if (super_ok_ck((PLW *) arg0) == 1) {
                pl_super_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 0x6;
                temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                M2C_FIELD(arg0, s8 *, 0x142) = 2;
                pl_com_all_clr(arg0, (s32) temp_a1);
                return 1;
            }
        }
    }
    return 0;
}

static s32 cmd_sp_ranbu_ck_00256FB0(s32 arg0) {
    u8 *p = (u8 *) arg0;
    if (cmd_214214k_check(arg0, arg0 + 0x308) == 1) {
        if ((*(u8 *) (p + 0x1D6) == 0) && (super3_ck(arg0) == 1) && (super_ok_ck2(arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            *(s16 *) (p + 0x200) = 9;
            *(s8 *) (p + 0x1AF) = 1;
            *(s8 *) (p + 0x142) = 2;
            pl_com_all_clr(arg0);
            *(s8 *) (p + 0x22) = 0;
            if (*(u16 *) (p + 0x50A) & 0x20) {
                *(s8 *) (p + 0x22) = 1;
            }
            if (*(u16 *) (p + 0x50A) & 0x40) {
                *(s8 *) (p + 0x22) = 2;
            }
            return 1;
        }
    }
    return 0;
}

static s32 cmd_tensin_ck_00257090(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (cmd_63214k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x4;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

extern s32 pl_sp_punch(PLW *, s32 *);
static s32 cmd_tetu_ck(s32 arg0) {
    s32 temp_s0 = (s32) (PLW *) arg0 + 0x2C0;

    if (cmd_623p_check(((PLW *) arg0), temp_s0) == 1) {
        if (pl_sp_ok_ck(((PLW *) arg0)) == 1) {
            pl_special_set(((PLW *) arg0));
            M2C_FIELD(((PLW *) arg0), s16 *, 0x200) = 0;
            M2C_FIELD(((PLW *) arg0), u8 *, 0xA4) = (u8) M2C_FIELD(((PLW *) arg0), u8 *, 0x1B6);
            M2C_FIELD(((PLW *) arg0), s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, (s32 *) temp_s0);
            return 1;
        }
    }
    return 0;
}

extern s32 cmd_236p_check(PLW *, s32 *);
static s32 cmd_zetu_ck(s32 arg0) {
    s32 *temp_s0;

    temp_s0 = (s32 *) (arg0 + 0x2C8);
    if ((cmd_236p_check((PLW *) arg0, temp_s0) == 1) &&
        (pl_sp_ok_ck((PLW *) arg0) == 1)) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 1;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *) arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_kyuu_ck(s32 arg0) {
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

s32 cmd_214p_check();
static s32 cmd_tora_ck(PLW *wk) {
    s32 temp_v0;
    void *temp_s0;

    temp_s0 = (u8 *)wk + 0x2D8;
    temp_v0 = cmd_214p_check(wk, temp_s0);
    if (temp_v0 == 1) {
        if (pl_sp_ok_ck(wk) == 1) {
            pl_special_set(wk);
            wk->sp_id = SP_YUN_KOBOKUSHI;
            wk->dir = wk->opp_dir;
            wk->atck_flag = 1;
            wk->timer = 1;
            if (cmd_PP_check(wk) == 0) {
                wk->timer = 0;
            }
            pl_sp_punch(wk, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_00257380(s32 arg0) {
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
s32 cmd_gc2c_ck(s32 arg0) {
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

s32 em2c_special_ck(PLW *wk);
s32 em2c_special_ck(PLW *wk) {
    switch ((u16)wk->sp_id) {
    case SP_YUN_ZENPOU_TENSHIN:
    case SP_YUN_PROVOKE:
        wk->atck_flag = 0;
        return 1;
    case SP_YUN_KOBOKUSHI:
        wk->timer = 0;
    case SP_YUN_TETSUZANKOU:
    case SP_YUN_ZESSHOU_HOHOU:
    case SP_YUN_SENKYUTAI:
        return 1;
    case SP_YUN_SOURAI_RENGEKI:
        return em_super_ck();
    case SP_YUN_YOU_HOU:
        return em_super3_ck();
    case SP_YUN_HITEN_SOURYUJIN:
        wk->unk_022 = 0;
    case SP_YUN_RAISHIN_MAHHAKEN:
        return 0;
    default:
        return 0;
    }
}

void em2c_special(PLW *wk) {
    pl2c_special(wk);
}

extern void (*pl2c_sp_tbl__668[])();
void pl2c_special(PLW *wk) {
    pl2c_sp_tbl__668[(u16) wk->sp_id]();
}

void pl2c_sp0(PLW *wk) {
    pl2c_sp0_tbl__673[wk->step]();
}

void pl2c_sp00();
void pl2c_sp00(PLW *wk) {
    PLW *hp_opp = wk->opp;
    wk->step += 1;
    wk->acc_x = 0;
    hp_opp->juggle_timer = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
}

extern u32 pl2c_sp01_tbl__682[];
void pl2c_sp01(PLW *wk);
void pl2c_sp01(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    temp_v1 = wk->frm_02;
    if (temp_v1 == 2) {
        switch (wk->strength) {
        case 0:
            wk->vel_x = 0x100000;
            break;
        case 1:
            wk->vel_x = 0x2B0000;
            break;
        case 2:
            wk->vel_x = 0x240000;
            break;
        }
    } else {
        wk->vel_x = pl2c_sp01_tbl__682[temp_v1];
    }
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
}

extern void (*pl2c_sp1_tbl__700[])();
void pl2c_sp1();
void pl2c_sp1(PLW *wk) {
    pl2c_sp1_tbl__700[wk->step]();
}

void pl2c_sp10();
void pl2c_sp10(PLW *wk) {
    wk->step += 1;
    wk->acc_x = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
}

void pl2c_sp11(PLW *wk);
void pl2c_sp11(PLW *wk) {
    s8 temp_v1;
    u8 temp_a0;

    pl_char_move(wk);
    temp_v1 = wk->frm_02;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 == 1) {
            wk->vel_x = 0x60000;
        } else {
            wk->vel_x = 0x1A0000;
        }
        wk->frm_02 = 0;
        pl_rate_dir_x(wk);
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->acc_x = 0;
        temp_a0 = wk->strength;
        switch (temp_a0) {
        case 0:
            wk->vel_x = 0x50000;
            wk->vel_y = 0x20000;
            wk->acc_y = -0x3000;
block_16:
            break;
        case 1:
            wk->vel_x = 0x70000;
            wk->vel_y = 0x20000;
            wk->acc_y = -0x2800;
            goto block_16;
        case 2:
            wk->vel_x = 0x90000;
            wk->vel_y = 0x20000;
            wk->acc_y = -0x2400;
            goto block_16;
        }
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl2c_sp12();
void pl2c_sp12(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        wk->frm_time = 1;
        pl_char_move(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl2c_sp2_tbl__736[])();
void pl2c_sp2();
void pl2c_sp2(PLW *wk) {
    pl2c_sp2_tbl__736[wk->step]();
}

void pl2c_sp20(PLW *wk);
void pl2c_sp20(PLW *wk) {
    u8 temp_v1;

    temp_v1 = wk->strength;
    switch (temp_v1) {
    case 0: wk->step = 4; break;
    case 1: wk->step += 1; break;
    case 2: wk->step += 1; break;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

void pl2c_sp21();
void pl2c_sp21(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x200000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_rate_add_x(wk);
        wk->acc_y = -0x6000;
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->vel_x = 0;
            wk->vel_y = 0x50000;
block_12:
            break;
        case 1:
            wk->vel_x = 0x10000;
            wk->vel_y = 0x70000;
            goto block_12;
        case 2:
            wk->vel_x = 0x20000;
            wk->vel_y = 0x90000;
            goto block_12;
        }
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl2c_sp22();
void pl2c_sp22(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_y < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
        return;
    }
    pl_char_move(wk);
}

void pl2c_sp23();
void pl2c_sp23(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 7;
        wk->air_flag = 0;
        wk->unk_1B1[1] = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
        return;
    }
    pl_char_move(wk);
}

void pl2c_sp24();
void pl2c_sp24(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->vel_x = 0x200000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_rate_add_x(wk);
        wk->air_flag = 1;
        wk->vel_x = 0;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x8000;
    }
}

void pl2c_sp25();
void pl2c_sp25(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 9);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_to_sit(PLW *);
void pl2c_sp26();
void pl2c_sp26(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

extern void (*pl2c_sp3_tbl__798[2])();
void pl2c_sp3();
void pl2c_sp3(PLW *wk) {
    pl2c_sp3_tbl__798[wk->step]();
}

void pl2c_sp30();
void pl2c_sp30(PLW *wk) {
    wk->step += 1;
    pls2c_set(wk, 2, 0);
    pshl2c_set(wk, 2);
    if (wk->timer == 0) {
        super_add(wk, 4);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x15);
}

void pl2c_sp31();
void pl2c_sp31(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags == 1) {
        wk->frm_flags = 0;
        cam_shake_set(0U);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl2c_sp4_tbl__818[])();
void pl2c_sp4();
void pl2c_sp4(PLW *wk) {
    pl2c_sp4_tbl__818[wk->step]();
}

void pl2c_sp40(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x1D);
}

s32 catch_check(PLW *, M2C_UNK);
void pl2c_sp41();
void pl2c_sp41(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->atck_flag = 0;
        wk->frm_03 = 0;
        if (catch_check(wk, 0x2F) == 1) {
            wk->step += 1;
            super_add(wk, 4);
            ok_catch(wk);
            pl_catch_sd(wk);
            CpSnd_pl_vo_Req(wk, 8);
            catch_hosei1(wk);
            return;
        }
        wk->step = 3;
        pl_char_set(wk, ANIM_KIND_SP, 0x1E);
    }
}

void pl2c_sp42();
void pl2c_sp42(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_18C[1] = 1;
        catch_out(wk, 0x2F);
        dm_cnt_calc(wk, temp_s0);
        wk->dir ^= 1;
        pl_char_move(wk);
        return;
    }
    pl_char_move(wk);
    catch_hosei1(wk);
}

extern void (*pl2c_sp5_tbl__843[])();
void pl2c_sp5();
void pl2c_sp5(PLW *wk) {
    pl2c_sp5_tbl__843[wk->step]();
}

M2C_UNK combo_calc();
void pl2c_sp50();
void pl2c_sp50(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x16);
}

void pl2c_sp51();
void pl2c_sp51(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x14, 0x44);
    }
    pl_char_move(wk);
}

void pl2c_sp52();
void pl2c_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->vel_x = 0x140000;
        wk->acc_x = 0;
    }
}

void pl2c_sp53();
void pl2c_sp53(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    temp_a0 = wk->frm_02;
    if (temp_a0 == 1) {
        wk->frm_02 = 0;
        pl_rate_dir_x(wk);
    } else if (temp_a0 == 2) {
        wk->frm_02 = 0;
        wk->vel_x = -0x290000;
        wk->acc_x = 0;
        pl_rate_dir_x(wk);
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x60000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x4000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl2c_sp54();
void pl2c_sp54(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
    pl_char_move(wk);
}

extern void (*pl2c_sp6_tbl__892[])();
void pl2c_sp6();
void pl2c_sp6(PLW *wk) {
    pl2c_sp6_tbl__892[wk->step]();
}

void pl2c_sp60();
void pl2c_sp60(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x1C);
}

void pl2c_sp61();
void pl2c_sp61(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x10, 0x48);
    }
    pl_char_move(wk);
}

void pl2c_sp62();
void pl2c_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->vel_x = 0x140000;
        wk->acc_x = 0;
    }
}

void pl2c_sp63();
void pl2c_sp63(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        temp_s0->juggle_cnt = 0;
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pl_rate_dir_x(wk);
    }
}

extern void (*pl2c_sp7_tbl__922[2])();
void pl2c_sp7();
void pl2c_sp7(PLW *wk) {
    pl2c_sp7_tbl__922[wk->step]();
}

void pl2c_sp70();
void pl2c_sp70(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    if (!(Rnd() & 1)) {
        CpSnd_pl_vo_Req(wk, 0x10);
    } else {
        CpSnd_pl_vo_Req(wk, 0x11);
    }
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

extern void (*pl2c_sp8_tbl__934[])();
void pl2c_sp8();
void pl2c_sp8(PLW *wk) {
    pl2c_sp8_tbl__934[wk->step]();
}

M2C_UNK combo_calc();
void pl2c_sp80();
void pl2c_sp80(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x1F);
}

void pl2c_sp81();
void pl2c_sp81(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x20, 0x60);
        CpSnd_pl_vo_Req(wk, 0x20);
    }
    pl_char_move(wk);
}

M2C_UNK pshl2c_set(PLW *, M2C_UNK);
void pl2c_sp82();
void pl2c_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        pshl2c_set(wk, 0);
    }
}

void pl2c_sp83(PLW *wk) {
    if (wk->shell == 0) {
        wk->step += 1;
    }
}

extern void (*pl2c_sp9_tbl__961[])();
void pl2c_sp9();
void pl2c_sp9(PLW *wk) {
    pl2c_sp9_tbl__961[wk->step]();
}

void pl2c_sp90();
void pl2c_sp90(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x20);
}

void pl2c_sp91();
void pl2c_sp91(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x14, 0x2C);
    }
    pl_char_move(wk);
}

void pl2c_sp92();
void pl2c_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x8000;
        wk->vel_x = 0x40000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        CpSnd_pl_vo_Req(wk, 0xB);
    }
}

void pl2c_sp93();
void pl2c_sp93(PLW *wk) {
    PLW *temp_s1;
    s8 temp_v1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    temp_v1 = wk->hit_flag;
    if (temp_v1 < 0) {
        wk->step += 1;
        wk->vel_x = -0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x6000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x21);
        return;
    }
    if (temp_v1 == 1) {
        wk->step = 6;
        ok_catch(wk);
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        temp_s1->air_flag = 0;
        temp_s1->down_flag = 0;
        temp_s1->crouch = 0;
        pshl2c_set(wk, 1);
        pls2c_set(wk, 5, 0);
        CpSnd_pl_vo_Req(wk, 0x1F);
        pl_char_set(wk, ANIM_KIND_SP, 0x23);
        catch_hosei0(wk);
        return;
    }
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->step = 5;
        pl_char_set(wk, ANIM_KIND_SP, 0x22);
    }
}

void pl2c_sp94();
void pl2c_sp94(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x22);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl2c_sp95();
void pl2c_sp95(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl2c_sp96();
void pl2c_sp96(PLW *wk) {
    if (M2C_FIELD(wk->shell, s16 *, 0x42) == wk->ground_y) {
        wk->step += 1;
    }
}

void pl2c_sp97();
void pl2c_sp97(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags == 1) {
        wk->frm_flags = 0;
        catch_out(wk, 0x4B);
    }
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->vel_x = -0x30000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl2c_sp98();
void pl2c_sp98(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        pl_rate_add_x(wk);
        return;
    }
    wk->step += 1;
}

void pl2c_sp99();
void pl2c_sp99(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x80000;
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x6000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl2c_sp9a();
void pl2c_sp9a(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_char_move(wk);
    }
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

extern void (*pl2c_spa_tbl__1048[])();
void pl2c_spa();
void pl2c_spa(PLW *wk) {
    pl2c_spa_tbl__1048[wk->step]();
}

void pl2c_spa0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x24);
}

void pl2c_spa1();
void pl2c_spa1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x200000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_rate_add_x(wk);
        wk->acc_y = -0x6000;
        wk->vel_x = 0x10000;
        wk->vel_y = 0x70000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl2c_spa2();
void pl2c_spa2(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_y < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x25);
        return;
    }
    pl_char_move(wk);
}

void pl2c_spa3();
void pl2c_spa3(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x26);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl2c_nage_tbl__1085[])();
void pl2c_nage();
void pl2c_nage(PLW *wk) {
    pl2c_nage_tbl__1085[wk->step](wk);
    catch_hosei0(wk);
}

void pl2c_nage0();
void pl2c_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 2);
        return;
    }
    wk->dir ^= 1;
    pl_char_set(wk, ANIM_KIND_SP, 1);
}

void pl2c_nage1();
void pl2c_nage1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x31);
            temp_s0->unk_240[9] = 0;
            return;
        }
        catch_out(wk, 0x30);
        return;
    }
    pl_char_move(wk);
}

void pl2c_nage2();
void pl2c_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
