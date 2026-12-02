#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl02_special();
extern void (*app_move_tbl__100[])();
void pl02_app_mov();
void pl02_win0();
void pl02_sp60();
void pl02_win3();
s32 pl_suki_move();
void pl02_sit_k03();
s32 efct02_set();
void pl02_init();
void em02_special();

void pl02_init(PLW *wk) {
    efct02_set();
}

extern void (*pl02_win_tbl__42[])();
void pl02_win();
void pl02_win(PLW *wk) {
    pl02_win_tbl__42[wk->step]();
}

void pl02_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl02_win1();
void pl02_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57[6];
void pl02_win2(PLW *wk);
void pl02_win2(PLW *wk) {
    wk->step += 1;
    if (Sys->unk_03B[0xE0] == 1) {
        wk->win_pose = 5;
        pl_char_set(wk, ANIM_KIND_SYS, 0x31);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, win_chr_tbl__57[wk->win_pose] + 0x2C);
}

void pl02_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl02_appear_tbl__69[2])();
void pl02_appear();
void pl02_appear(PLW *wk) {
    pl02_appear_tbl__69[wk->step]();
}

void pl02_app_int(PLW *wk);
void pl02_app_int(PLW *wk) {
    PLW *temp_a1;
    s8 temp_v1;

    temp_a1 = wk->opp;
    wk->step += 1;
    wk->unk_3C2[0] = 0;
    temp_v1 = temp_a1->char_id;
    switch (temp_v1) {                              /* irregular */
    case 20:
        wk->unk_020 = 1;
        break;
    case 23:
        wk->unk_020 = 2;
        break;
    case 44:
        wk->unk_020 = 3;
        break;
    case 8:
    case 10:
    case 13:
    case 17:
    case 22:
    case 24:
    case 25:
    case 26:
    case 31:
    case 32:
    case 45:
    case 46:
    case 47:
        wk->unk_020 = 4;
        break;
    default:
        wk->unk_020 = 0;
        break;
    }
    if ((wk->slot == Sys->unk_03B[0xD6]) && (wk->unk_020 == 0)) {
        pl_to_normal();
        return;
    }
    pl02_app_mov();
}

void pl02_app_mov(PLW *wk) {
    app_move_tbl__100[wk->unk_020]();
}

void type00_app(PLW *wk);
void type00_app(PLW *wk) {
    if (M2C_FIELD(wk->unk_3C0, u8 *, 2) == 0) {
        M2C_FIELD(wk->unk_3C0, u8 *, 2) += 1;
        if (!(Rnd() & 1)) {
            pl_char_set(wk, ANIM_KIND_SYS, 0x24);
            return;
        }
        pl_char_set(wk, ANIM_KIND_SYS, 0x5A);
        return;
    }
    if (Sys->unk_13F[3] == 0) {
        pl_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            pl_to_normal(wk);
        }
    }
}

void type01_app(PLW *arg0);
void type01_app(PLW *arg0) {
    s8 *base = (s8 *)arg0->unk_3C0;
    u8 *p = (u8 *)(base + 2);
    s16 temp_v1_2;
    u8 temp_v1;

    if (*(u8 *)&arg0->unk_3C2[0] != 0) {
        if (Sys->unk_13F[3] == 0) {
            pl_char_move(arg0);
            goto block_3;
        }
    } else {
block_3:
        temp_v1 = *p;
        switch (temp_v1) {
        case 0:
            *p += 1;
            arg0->timer = 0;
            arg0->timer2 = 0;
            pl_char_set(arg0, ANIM_KIND_SYS, 0x50);
            return;
        case 1:
        case 3:
            if (arg0->frm_03 != 0) {
                *p += 1;
                arg0->timer = pl_speech(arg0, arg0->frm_03);
            }
            break;
        case 2:
        case 4:
            temp_v1_2 = arg0->timer - 1;
            arg0->timer = temp_v1_2;
            if ((s16) temp_v1_2 == 0) {
                *p += 1;
                arg0->timer2 += 1;
                pl_char_set(arg0, ANIM_KIND_SYS, arg0->timer2 + 0x50);
            }
            break;
        case 5:
            if ((s8) arg0->frm_flags < 0) {
                arg0->timer2 = 0;
                pl_to_normal(arg0);
            }
            break;
        }
    }
}

extern void (*type02_app_tbl__143[])();
void type02_app();
void type02_app(PLW *wk) {
    type02_app_tbl__143[(u8) wk->unk_3C2[0]]();
}

void ty02_app00();
void ty02_app00(PLW *wk) {
    (*(u8 *)&wk->unk_3C2[0]) += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x53);
    wk->unk_3C0[1] = 0;
    wk->timer = 1;
    wk->timer2 = 0;
}

void ty02_app01(PLW *wk);
void ty02_app01(PLW *wk) {
    s16 temp_a1;

    if (Sys->unk_13F[3] == 0) {
        temp_a1 = wk->timer;
        wk->timer = temp_a1 - 1;
        if (temp_a1 == 0) {
            (*(u8 *)&wk->unk_3C2[0]) += 1;
            pls02_set(wk, 0, 0);
            CpSnd_pl_vo_Req(wk, 0x21);
            wk->timer = 0x59;
        }
    }
}

void ty02_app02();
void ty02_app02(PLW *wk) {
    s16 temp_a1;

    temp_a1 = wk->timer;
    wk->timer = temp_a1 - 1;
    if (temp_a1 == 0) {
        (*(u8 *)&wk->unk_3C2[0]) += 1;
        CpSnd_pl_vo_Req(wk, 0x22);
        wk->timer = 0x86;
        wk->timer -= 0xF;
    }
}

void ty02_app03();
void ty02_app03(PLW *wk) {
    s16 temp_a0;

    if (wk->timer == 0x37) {
        wk->timer2 = 1;
    }
    temp_a0 = wk->timer;
    wk->timer = temp_a0 - 1;
    if (temp_a0 == 0) {
        (*(u8 *)&wk->unk_3C2[0]) += 1;
        wk->unk_3C0[1] = 1;
        CpSnd_pl_vo_Req(wk, 0x23);
        wk->timer = -1;
    }
}

void ty02_app04();
void ty02_app04(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;

    pl_char_move(wk);
    temp_v1 = wk->timer;
    if (temp_v1 < 0) {
        if (wk->frm_03 != 0) {
            wk->frm_03 = 0;
            wk->timer = pl_speech(wk, 5);
        }
    } else {
        temp_v1_2 = temp_v1 - 1;
        wk->timer = temp_v1_2;
        if ((s16) temp_v1_2 == 0) {
            (*(u8 *)&wk->unk_3C2[0]) += 1;
            pl_char_set(wk, ANIM_KIND_SYS, 0x54);
        }
    }
}

void ty02_app05();
void ty02_app05(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void type03_app(PLW *arg0);
void type03_app(PLW *arg0) {
    s8 *base = (s8 *)arg0->unk_3C0;
    u8 *p = (u8 *)(base + 2);
    s16 temp_v1_2;
    u8 temp_v1;

    if (*(u8 *)&arg0->unk_3C2[0] != 0) {
        if (Sys->unk_13F[3] == 0) {
            pl_char_move(arg0);
            goto block_3;
        }
    } else {
block_3:
        temp_v1 = *p;
        switch (temp_v1) {
        case 0:
            *p += 1;
            arg0->timer = 0;
            arg0->timer2 = 0;
            pl_char_set(arg0, ANIM_KIND_SYS, 0x55);
            return;
        case 1:
        case 3:
            if (arg0->frm_03 != 0) {
                *p += 1;
                arg0->timer = pl_speech(arg0, arg0->frm_03);
            }
            break;
        case 2:
        case 4:
            temp_v1_2 = arg0->timer - 1;
            arg0->timer = temp_v1_2;
            if ((s16) temp_v1_2 == 0) {
                *p += 1;
                arg0->timer2 += 1;
                pl_char_set(arg0, ANIM_KIND_SYS, arg0->timer2 + 0x55);
            }
            break;
        case 5:
            if ((s8) arg0->frm_flags < 0) {
                arg0->timer2 = 0;
                pl_to_normal(arg0);
            }
            break;
        }
    }
}

void type04_app(PLW *arg0);
void type04_app(PLW *arg0) {
    u8 *work = (void *)((PLW *)arg0)->unk_3C0;
    u8 *step = &work[2];
    s16 temp_v1;

    if (*step != 0) {
        if (Sys->unk_13F[3] != 0) {
            return;
        }
        pl_char_move(arg0);
    }

    switch (*step) {
    case 0:
        (*step)++;
        arg0->timer = 0;
        pl_char_set(arg0, ANIM_KIND_SYS, 0x58);
        break;
    case 1:
        if (arg0->frm_03 != 0) {
            (*step)++;
            arg0->timer = pl_speech(arg0, 6);
        }
        break;
    case 2:
        temp_v1 = arg0->timer - 1;
        arg0->timer = temp_v1;
        if (temp_v1 == 0) {
            (*step)++;
            pl_char_set(arg0, ANIM_KIND_SYS, 0x59);
        }
        break;
    case 3:
        if ((s8)arg0->frm_flags < 0) {
            pl_to_normal(arg0);
        }
        break;
    }
}

extern void (*pl02_jatck_tbl__238[])();
extern void (*pl02_nk_tbl__235[])();
extern void (*pl02_np_tbl__234[2])();
extern void (*pl02_sk_tbl__237[])();
extern void (*pl02_sp_tbl__236[2])();
void pl02_atck(PLW *wk);
void pl02_atck(PLW *wk) {
    u8 temp_a1;

    temp_a1 = (u8) wk->unk_1F8[0];
    if (temp_a1 == 0) {
        wk->crouch = 0;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl02_np_tbl__234[wk->step](wk);
            return;
        }
        pl02_nk_tbl__235[wk->step](wk);
    } else if (temp_a1 == 1) {
        wk->crouch = 1;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl02_sp_tbl__236[wk->step](wk);
            return;
        }
        pl02_sk_tbl__237[wk->step](wk);
    } else if (temp_a1 == 2) {
        pl02_jatck_tbl__238[wk->step](wk);
    }
}

void pl02_nml_p00();
void pl02_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x40) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl02_nml_k00(void *arg0, M2C_UNK arg1);
void pl02_nml_k00(void *arg0, M2C_UNK arg1) {
    M2C_UNK var_a1;
    u8 temp_a2;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_a2 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_a2) {
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 6;
        } else {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            var_a1 = 7;
            ((struct { s8 p[0x1c]; s16 v; } *)arg0)->v = 0;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1E;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
                var_a1 = 8;
            } else {
                var_a1 = 9;
            }
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
            var_a1 = 0xA;
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 5;
        } else {
            if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
                ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 4;
                ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0x60000;
                ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = 0;
                ((struct { s8 p[0x94]; s32 v; } *)arg0)->v = 0;
                ((struct { s8 p[0x9c]; s32 v; } *)arg0)->v = 0;
                rate_x_dir(arg0);
                var_a1 = 0x26;
            } else {
                var_a1 = 0xB;
            }
        }
        break;
    }
    pl_atck_nml(arg0, var_a1);
}

void pl02_nml_k02();
void pl02_nml_k02(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    fa_wk_1C = (void *)wk;
    pl_atck_move();
    if (wk->is_cpu == 0) {
        if (wk->atck_btn & 0x10) {
            fa_wk_1C->v = 1;
        }
        if (wk->frm_03 != 0) {
            if (fa_wk_1C->v != 0) {
                fa_wk_1C->v = 0;
                wk->step += 1;
                pl_atck_nml((s32) wk, 0x23);
                return;
            }
            wk->step = 1;
        }
    }
}

void pl02_nml_k03();
void pl02_nml_k03(PLW *wk) {
    pl_atck_move();
    if (wk->is_cpu == 0) {
        if (wk->atck_btn & 0x10) {
            wk->timer = 1;
        }
        if (wk->frm_03 != 0) {
            wk->step = 1;
            if (wk->timer != 0) {
                pl_atck_nml((s32) wk, 0x24);
            }
        }
    }
}

void pl02_nml_k04();
void pl02_nml_k04(PLW *wk) {
    pl_atck_move();
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pl_rate_add_x(wk);
    }
}

M2C_UNK pl_jump_set(PLW *);
void pl02_nml_k05();
void pl02_nml_k05(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_atck_move();
    if ((wk->hit_flag != 0) && (wk->jump_type == 1)) {
        temp_s0->juggle_cnt = 0;
        wk->air_flag = 1;
        pl_jump_set(wk);
    }
}

void pl02_sit_p00();
void pl02_sit_p00(PLW *wk) {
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

void pl02_sit_k00();
void pl02_sit_k00(PLW *wk) {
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
        if (wk->lever_act & 4) {
            wk->step = 2;
            wk->air_flag = 1;
            wk->crouch = 0;
            wk->vel_x = 0x20000;
            wk->acc_x = 0;
            wk->vel_y = 0xA0000;
            wk->acc_y = -0x8000;
            rate_x_dir(wk);
            pl_atck_nml((s32) wk, 0x1F);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

void pl02_sit_k02();
void pl02_sit_k02(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->crouch = 0;
        wk->step += 1;
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_NML, 0x22);
        pl_land_sd(wk);
    }
}

void pl02_sit_k03(PLW *wk) {
    wk->crouch = 0;
    pl_suki_move();
}

void pl02_jatck_set(PLW *wk);
void pl02_jatck_set(PLW *wk) {
    u8 temp_a3;

    wk->step = 3;
    temp_a3 = wk->strength;
    if (temp_a3 == 1) {
        if (((u8) wk->is_kick != 0) && ((wk->lever_act & 0xF) == 2)) {
            wk->unk_1F8[0] = 2;
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 5;
            wk->step = 0;
            pl_atck_nml(wk, 0x20);
            return;
        }
        goto block_5;
    }
block_5:
    if ((temp_a3 == 2) && (wk->unk_022 != 0) && ((u8) wk->is_kick == 0)) {
        wk->unk_1F8[0] = 2;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 1;
        wk->timer = 0;
        pl_atck_nml(wk, NML_ANIM_DJUMP_HP);
        return;
    }
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            switch (temp_a3) {                      /* switch 1; irregular */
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
            switch (temp_a3) {                      /* switch 2; irregular */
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
        switch (temp_a3) {                          /* switch 3; irregular */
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
        switch (temp_a3) {                          /* switch 4; irregular */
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

M2C_UNK pl_land_set();
void pl02_jatck00();
void pl02_jatck00(PLW *wk) {
    PLW *temp_s0;
    s32 temp_v0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (wk->hit_flag != 0) {
        wk->vel_x = -0x40000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x6000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        if (((u8) temp_s0->wall_edge != 0) || ((u8) wk->wall_edge != 0)) {
            temp_v0 = wk->vel_x;
            if (temp_v0 < 0) {
                wk->vel_x = -temp_v0;
                wk->acc_x = -wk->acc_x;
            }
            if (wk->pos_x > 0) {
                wk->vel_x = -wk->vel_x;
                wk->acc_x = -wk->acc_x;
            }
        }
        wk->unk_022 = 1;
        if (wk->dir != 0) {
            if (wk->vel_x < 0) {
                wk->unk_022 = -1;
                goto block_15;
            }
        } else if (wk->vel_x > 0) {
            wk->unk_022 = -1;
block_15:;
        }
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 3;
        wk->step = 1;
    }
    if (land_pos_ck((s32) wk) == 1) {
        pl_land_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl02_jatck01();
void pl02_jatck01(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if (wk->is_cpu == 0) {
        if ((wk->frm_03 != 0) && ((wk->lever_trg & 0x400) || (wk->atck_btn & 0x400))) {
            wk->step += 1;
            pl_atck_nml((s32) wk, 0x21);
            return;
        }
        goto block_6;
    }
block_6:
    if (land_pos_ck((s32) wk) == 1) {
        pl_land_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

M2C_UNK pl_land_set(PLW *);
void pl02_jatck02();
void pl02_jatck02(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        pl_land_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

s32 cmd_gc02_ck();
static s32 com_houyoku(PLW *arg0);
static s32 com_hyaku(s32 arg0);
static s32 com_kikou(s32 arg0);
static s32 com_kikous(s32);
static s32 com_provoke(s32);
static s32 com_spin_k(PLW *arg0);
void pl02_special_ck();
void pl02_special_ck(s32 arg0) {
    if ((com_houyoku((PLW *) arg0) == 0) && (com_kikous(arg0) == 0) && (com_kikou(arg0) == 0) && (com_spin_k((PLW *) arg0) == 0) && (com_hyaku(arg0) == 0) && (com_provoke(arg0) == 0)) {
        cmd_gc02_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc02_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 6;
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

M2C_UNK combo_kick(PLW *, s32);
static s32 com_houyoku(PLW *arg0) {
    s32 temp_s0;
    s32 ret;

    temp_s0 = (s32)arg0 + 0x2D8;
    ret = cmd_236236k_check(arg0, temp_s0);
    if (ret == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_CHU_HOUYOKUSEN;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_kikous(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) (arg0 + 0x2E8);
    if (cmd_236236p_check((PLW *) arg0, temp_s1) == 1) {
        if ((M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

extern s32 chg_28k_check(PLW *s1, void *s0);
extern void pl_sp_kick(PLW *s1, void *s0);
static s32 com_spin_k(PLW *arg0) {
    PLW *s1 = arg0;
    void *s0 = (char *) s1 + 0x2C0;

    if (chg_28k_check(s1, s0) == 1) {
        if (pl_sp_ok_ck(s1) == 1) {
            pl_special_set(s1);
            s1->sp_id = SP_CHU_SPINNING_BIRD_KICK;
            M2C_FIELD(s1, u8 *, 0xA4) = (u8) s1->opp_dir;
            M2C_FIELD(s1, s8 *, 0x1AF) = 1;
            pl_sp_kick(s1, s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_kikou(s32 arg0) {
    s32 temp_s0 = arg0 + 0x2D0;

    if (cmd_41236p_check(arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_hyaku(s32 arg0) {
    s32 temp_s0 = arg0 + 0x2E0;

    if (rapid_k_check((PLW *) arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick((PLW *) arg0, (void *) temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
static s32 com_provoke(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em02_special_ck();
s32 em02_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 1:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
    case 4:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            return 1;
        }
        break;
    case 2:
        if ((M2C_FIELD(arg0, s8 *, 0x157) == 0) && (M2C_FIELD(arg0, u8 *, 0x1D6) == 0)) {
            return 1;
        }
        break;
    case 5:
        if ((M2C_FIELD(arg0, s8 *, 0x157) == 0) && (M2C_FIELD(arg0, u8 *, 0x1D6) == 0)) {
            return em_super_ck();
        }
        break;
    case 3:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            return em_super_ck();
        }
        break;
    }
    return 0;
}

void em02_special(PLW *wk) {
    pl02_special(wk);
}

extern void (*pl02_sp_tbl__560[])();
void pl02_special(PLW *wk) {
    pl02_sp_tbl__560[(u16) wk->sp_id]();
}

extern void (*pl02_sp0_tbl__565[])();
void pl02_sp0();
void pl02_sp0(PLW *wk) {
    pl02_sp0_tbl__565[wk->step]();
}

void pl02_sp00();
void pl02_sp00(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 4);
    pl_at_mv_x(wk);
}

void pl02_sp01();
void pl02_sp01(PLW *wk) {
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->timer = (s16) (wk->strength + 1);
        wk->vel_x = 0x38000;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 7);
    }
}

void pl02_sp02();
void pl02_sp02(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    pl_rate_dir_x(wk);
    if ((s8) wk->frm_flags < 0) {
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 <= 0) {
            wk->step += 1;
            wk->air_flag = 0;
            land_pos_set(wk);
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xA);
            pl_at_mv_x(wk);
            wk->vel_x = 0x20000;
        }
    }
}

void pl02_sp03();
void pl02_sp03(PLW *wk) {
    pl_rate_dir_x(wk);
    if (wk->frm_03 != 0) {
        wk->air_flag = 0;
        wk->frm_03 = 0;
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
}

extern void (*pl02_sp1_tbl__597[2])();
void pl02_sp1();
void pl02_sp1(PLW *wk) {
    pl02_sp1_tbl__597[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl02_sp10();
void pl02_sp10(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x10);
}

extern void (*pl02_sp2_tbl__606[])();
void pl02_sp2();
void pl02_sp2(PLW *wk) {
    pl02_sp2_tbl__606[wk->step]();
}

void pl02_sp20();
void pl02_sp20(PLW *wk) {
    super_add(wk, 4);
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xD);
}

M2C_UNK pshl02_set(PLW *, M2C_UNK, M2C_UNK);
void pl02_sp21();
void pl02_sp21(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl02_set(wk, 0, 0);
    }
}

extern void (*pl02_sp3_tbl__621[])();
void pl02_sp3();
void pl02_sp3(PLW *wk) {
    pl02_sp3_tbl__621[wk->step]();
}

M2C_UNK combo_calc(PLW *);
void pl02_sp30();
void pl02_sp30(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x22);
    combo_calc(wk);
}

void pl02_sp31();
void pl02_sp31(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x29, 0xE);
    }
}

M2C_UNK super_time_set(PLW *);
void pl02_sp32();
void pl02_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl02_sp33();
void pl02_sp33(PLW *wk) {
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->timer = (s16) (wk->strength + 4);
        wk->vel_x = 0xC0000;
        wk->acc_x = 0;
        rate_x_dir(wk);
    }
}

void pl02_sp34();
void pl02_sp34(PLW *wk) {
    s16 temp_v1;

    pl_rate_add_x();
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if (((s16) temp_v1 <= 0) || ((u8) wk->unk_19B[0] != 0)) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

void pl02_sp35();
void pl02_sp35(PLW *wk) {
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->hit_flag = 0;
        wk->jump_type = 0;
        pl_com_clr(&wk->unk_258[0x10]);
    }
}

void pl02_sp36();
void pl02_sp36(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
    if ((wk->hit_flag == 1) && (wk->jump_type == 1)) {
        temp_s0->juggle_cnt = 0;
        wk->air_flag = 1;
        pl_jump_set(wk);
    }
}

extern void (*pl02_sp4_tbl__671[])();
void pl02_sp4();
void pl02_sp4(PLW *wk) {
    pl02_sp4_tbl__671[wk->step]();
}

void pl02_sp40();
void pl02_sp40(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x11);
}

void pl02_sp41(PLW *wk);
void pl02_sp41(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_3C0[0] = 0;
        temp_a0 = wk->strength;
        switch (temp_a0) {
        case 0:
            wk->timer = 0x10;
            M2C_FIELD(wk, s16 *, 0x3C4) = 0x10;
            break;
        case 1:
            wk->timer = 0xC;
            M2C_FIELD(wk, s16 *, 0x3C4) = 0x20;
            break;
        case 2:
            wk->timer = 8;
            M2C_FIELD(wk, s16 *, 0x3C4) = 0x40;
            break;
        default:
            break;
        }
    }
}

void pl02_sp42(PLW *wk);
void pl02_sp42(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;
    u16 temp_a0;
    u16 temp_a0_2;
    u16 temp_a0_3;
    u8 *work;
    u16 *flags;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->is_cpu == 0) {
        M2C_FIELD(wk, u16 *, 0x3C6) = (u16) ((s16) wk->lever2_trg & 0x70);
    }
    if ((temp_s1->vital < 0) || (wk->is_cpu != 0) || (Sys->unk_13E != 0) || (Sys->unk_13B != 0) || (Sys->unk_032 != 0)) {
        M2C_FIELD(wk, u16 *, 0x3C6) = 0U;
    }
    if (wk->is_cpu != 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            temp_a0 = M2C_FIELD(wk, u16 *, 0x3C4);
            switch (temp_a0) {
            case 0x10:
                pl_char_set(wk, ANIM_KIND_SP, 0x17);
                return;
            case 0x20:
                pl_char_set(wk, ANIM_KIND_SP, 0x18);
                return;
            case 0x40:
                pl_char_set(wk, ANIM_KIND_SP, 0x19);
                return;
            }
        }
    } else {
        work = wk->unk_3C0;
        flags = (u16 *) &((u16 *)work)[3];
        if (*flags == 0) {
            temp_v1 = wk->timer - 1;
            wk->timer = temp_v1;
            if ((s16) temp_v1 <= 0) {
                wk->step += 1;
                temp_a0_2 = M2C_FIELD(wk, u16 *, 0x3C4);
                switch (temp_a0_2) {
                case 0x10:
                    pl_char_set(wk, ANIM_KIND_SP, 0x17);
                    break;
                case 0x20:
                    pl_char_set(wk, ANIM_KIND_SP, 0x18);
                    break;
                case 0x40:
                    pl_char_set(wk, ANIM_KIND_SP, 0x19);
                    break;
                }
            }
        } else {
            wk->unk_1B4[1] = 1;
            wk->unk_3C0[0] = 1;
            if ((*flags & 0x10) == 0x10) {
                wk->timer = 0x10;
                M2C_FIELD(wk, u16 *, 0x3C4) = 0x10U;
            }
            if ((*flags & 0x20) == 0x20) {
                wk->timer = 0xE;
                M2C_FIELD(wk, u16 *, 0x3C4) = 0x20U;
            }
            if ((*flags & 0x40) == 0x40) {
                wk->timer = 0xC;
                M2C_FIELD(wk, u16 *, 0x3C4) = 0x40U;
            }
        }
        if (((s8) wk->frm_flags < 0) && (wk->unk_3C0[0] != 0)) {
            wk->unk_3C0[0] = 0;
            temp_a0_3 = M2C_FIELD(wk, u16 *, 0x3C4);
            switch (temp_a0_3) {
            case 0x10:
                pl_char_set(wk, ANIM_KIND_SP, 0x14);
                return;
            case 0x20:
                pl_char_set(wk, ANIM_KIND_SP, 0x15);
                return;
            case 0x40:
                pl_char_set(wk, ANIM_KIND_SP, 0x16);
                break;
            }
        }
    }
}

extern void (*pl02_sp5_tbl__736[])();
void pl02_sp5();
void pl02_sp5(PLW *wk) {
    pl02_sp5_tbl__736[wk->step]();
}

void pl02_sp50();
void pl02_sp50(PLW *wk) {
    wk->step += 1;
    wk->no_atemi = 1;
    wk->unk_190[3] = 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x1A);
    combo_calc(wk);
}

void pl02_sp51();
void pl02_sp51(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x20, 0x68);
    }
}

void pl02_sp52();
void pl02_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        super_time_set(wk);
        wk->super_freeze = 0;
    }
}

void pl02_sp53();
void pl02_sp53(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pshl02_set(wk, 1, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1B);
    }
}

void pl02_sp54();
void pl02_sp54(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pshl02_set(wk, 1, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
        return;
    }
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        pshl02_set(wk, 1, 0);
    }
}

void pl02_sp55();
void pl02_sp55(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x21);
        return;
    }
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        pshl02_set(wk, 1, 0);
    }
}

extern void (*pl02_sp6_tbl__781[2])();
void pl02_sp6();
void pl02_sp6(PLW *wk) {
    pl02_sp6_tbl__781[wk->step]();
}

void pl02_sp60(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x25);
}

extern void (*pl02_nage_tbl__794[2])();
void pl02_nage();
void pl02_nage(PLW *wk) {
    pl02_nage_tbl__794[wk->step](wk);
    catch_hosei0(wk);
}

void pl02_nage_int();
void pl02_nage_int(PLW *wk) {
    wk->step += 1;
    wk->unk_3C2[0] = 0;
    if ((u8) wk->unk_1F8[0] == 0) {
        if (wk->unk_1DA[2] == 0) {
            wk->unk_020 = 0;
            pl_char_set(wk, ANIM_KIND_SP, 0);
            return;
        }
        wk->unk_020 = 2;
        pl_char_set(wk, ANIM_KIND_SP, 3);
        return;
    }
    wk->unk_020 = 1;
    pl_char_set(wk, ANIM_KIND_SP, 1);
    if (wk->lever_act & 8) {
        wk->dir ^= 1;
    }
}

extern void (*pl02_nage_mov_tbl__811[])();
void pl02_nage_mov();
void pl02_nage_mov(PLW *wk) {
    pl02_nage_mov_tbl__811[wk->unk_020]();
}

extern void (*nage_koshu_tbl__816[2])();
void nage_koshu();
void nage_koshu(PLW *wk) {
    nage_koshu_tbl__816[(u8) wk->unk_3C2[0]]();
}

void koshu_mv00(PLW *wk);
void koshu_mv00(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir == 0) {
            wk->pos_x += (s8) temp_a0;
        } else {
            wk->pos_x = wk->pos_x - (s8) temp_a0;
        }
        wk->frm_02 = 0;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->unk_1EE[7] = 1;
        catch_out(wk, 0x51);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*nage_ryusei_tbl__835[2])();
void nage_ryusei();
void nage_ryusei(PLW *wk) {
    nage_ryusei_tbl__835[(u8) wk->unk_3C2[0]]();
}

void ryusei_mv00();
void ryusei_mv00(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        pl_rate_add(wk);
    }
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        if ((s8) wk->frm_flags < 0) {
            (*(u8 *)&wk->unk_3C2[0]) += 1;
            wk->air_flag = 0;
            ef_gr_set(wk, 0, 0);
            pl_land_sd(wk);
            pl_char_set(wk, ANIM_KIND_SP, 2);
        }
    }
}

void ryusei_mv01(PLW *wk);
void ryusei_mv01(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    if (wk->catch_state != 0) {
        catch_out(wk, 0x53);
    }
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir == 0) {
            wk->pos_x += (s8) temp_a0;
        } else {
            wk->pos_x = wk->pos_x - (s8) temp_a0;
        }
        wk->frm_02 = 0;
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*nage_gyaku_tbl__864[2])();
void nage_gyaku(PLW *wk);
void nage_gyaku(PLW *wk) {
    nage_gyaku_tbl__864[(u8) wk->unk_3C2[0]](wk);
    catch_hosei0(wk);
}

void gyaku_mv00();
void gyaku_mv00(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x52);
        temp_s0->unk_240[9] = 0;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        temp_s0->invuln_flag = 1;
    }
}
