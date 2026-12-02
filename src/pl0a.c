#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl0a_special();
extern void (*app_move_tbl__84_0038D250[])();
void pl0a_app_mov();
void pl0a_win0();
s32 efct0a_set();
void pl0a_init();
void em0a_special();

void pl0a_init(PLW *wk) {
    efct0a_set();
}

extern void (*pl0a_win_tbl__42[])();
void pl0a_win();
void pl0a_win(PLW *wk) {
    pl0a_win_tbl__42[wk->step]();
}

void pl0a_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

M2C_UNK pl_at_mv_x(PLW *);
void pl0a_win1();
void pl0a_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
}

extern u8 win_chr_tbl__57_003F06F0[6];
void pl0a_win2(PLW *wk);
void pl0a_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, win_chr_tbl__57_003F06F0[wk->win_pose] + 0x2C);
    pl_at_mv_x(wk);
}

M2C_UNK pl_at_mv_x(PLW *);
void pl0a_win3();
void pl0a_win3(PLW *wk) {
    score_wait_wait(wk);
    pl_at_mv_x(wk);
}

extern void (*pl0a_appear_tbl__66[2])();
void pl0a_appear();
void pl0a_appear(PLW *wk) {
    pl0a_appear_tbl__66[wk->step]();
}

void pl0a_app_int(PLW *wk);
void pl0a_app_int(PLW *wk) {
    PLW *temp_a1;
    s8 temp_v1;

    temp_a1 = wk->opp;
    wk->step += 1;
    wk->unk_3C9 = 0;
    temp_v1 = temp_a1->char_id;
    if (temp_v1 == 22) {
        wk->unk_020 = 1;
        pl0a_app_mov();
    } else if (temp_v1 == 17) {
        wk->unk_020 = 2;
        pl0a_app_mov();
    } else if (temp_v1 == 25) {
        wk->unk_020 = 3;
        pl0a_app_mov();
    } else {
        if (wk->slot == Sys->unk_03B[0xD6]) {
            pl_to_normal();
        } else {
            wk->unk_020 = 0;
            pl0a_app_mov();
        }
    }
}

void pl0a_app_mov(PLW *wk) {
    app_move_tbl__84_0038D250[wk->unk_020]();
}

extern void (*type00_app_tbl__89[])();
void type00_app_001E1C20();
void type00_app_001E1C20(PLW *wk) {
    type00_app_tbl__89[(u8) wk->unk_3C9]();
}

void ty00_app00_001E1C40();
void ty00_app00_001E1C40(PLW *wk) {
    wk->unk_3C9 += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void ty00_app01_001E1C60();
void ty00_app01_001E1C60(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if ((Sys->unk_13F[3] == 0) && ((temp_s1->char_id != CHAR_RUG) || (temp_s1->timer2 != 0))) {
        wk->unk_3C9 += 1;
        if (Rnd() & 1) {
            pl_speech(wk, 0);
            wk->timer = 0x54;
        } else {
            pl_speech(wk, 1);
            wk->timer = 0x8A;
        }
    }
}

void ty00_app02();
void ty00_app02(PLW *wk) {
    s16 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->timer;
    wk->timer = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->unk_3C9 += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x54);
    }
}

M2C_UNK pls0a_set(PLW *, M2C_UNK, M2C_UNK);
void ty00_app03();
void ty00_app03(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        pls0a_set(wk, 1, 0);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*type01_app_tbl__125[])();
void type01_app_001E1DD0();
void type01_app_001E1DD0(PLW *wk) {
    type01_app_tbl__125[(u8) wk->unk_3C9]();
}

void ty01_app00_001E1DF0();
void ty01_app00_001E1DF0(PLW *wk) {
    wk->unk_3C9 += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

void ty01_app01_001E1E10();
void ty01_app01_001E1E10(PLW *wk) {
    pl_char_move(wk);
    if (Sys->unk_13F[3] == 0) {
        wk->unk_3C9 += 1;
    }
}

M2C_UNK ef_phit_spe_set(PLW *, M2C_UNK, M2C_UNK);
void ty01_app02_001E1E50();
void ty01_app02_001E1E50(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (temp_s0->timer2 != 0) {
        ef_phit_spe_set(wk, 0x1A, 0);
        Vib_req((s32) wk->slot, 4);
        pl_char_set(wk, ANIM_KIND_SYS, 0x52);
        wk->unk_3C9 += 1;
        wk->timer = 8;
    }
}

extern s16 mark_pos_t[];
void ty01_app03_001E1ED0(PLW *wk);
void ty01_app03_001E1ED0(PLW *wk) {
    s16 temp_v0;
    s32 temp_a1;

    temp_v0 = wk->timer;
    if (temp_v0 != 0) {
        wk->timer = temp_v0 - 1;
        temp_a1 = wk->timer * 2;
        ef_phit_spe_set(wk, (s32) mark_pos_t[temp_a1], (s32) mark_pos_t[temp_a1 + 1]);
    }
    pl_suki_move(wk);
}

extern void (*type02_app_tbl__153[])();
void type02_app_001E1F40();
void type02_app_001E1F40(PLW *wk) {
    type02_app_tbl__153[(u8) wk->unk_3C9]();
}

extern struct { s32 f0; s32 f1; s32 f2; } pl_init_pos_tbl[];
void ty02_app00_001E1F60(PLW *wk) {
    s8 temp_v1;

    wk->unk_3C9 += 1;
    wk->unk_1B1[1] = 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x53);
    temp_v1 = wk->slot;
    if (temp_v1 == 0) {
        wk->pos_fx_x = pl_init_pos_tbl[(s8) temp_v1].f0 + 0xB00000;
    } else {
        wk->pos_fx_x = pl_init_pos_tbl[(s8) temp_v1].f0 + 0xFF500000;
    }
    wk->dir ^= 1;
    wk->timer2 = 0;
}


void ty02_app01_001E2020();
void ty02_app01_001E2020(PLW *wk) {
    if (wk->slot == 0) {
        wk->dir = 0;
    } else {
        wk->dir = 1;
    }
    pl_char_move(wk);
    if (Sys->unk_13F[3] == 0) {
        wk->unk_3C9 += 1;
        wk->timer = pl_speech(wk, 0);
    }
}

void ty02_app02_001E2090();
void ty02_app02_001E2090(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    s16 temp_a0;

    fa_wk_1E = (void *)wk;
    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    temp_a0 = fa_wk_1C->v;
    fa_wk_1C->v = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->unk_3C9 += 1;
        fa_wk_1E->v = 1;
        fa_wk_1C->v = 0x1E;
    }
}

void ty02_app03_001E20E0();
void ty02_app03_001E20E0(PLW *wk) {
    s16 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->timer;
    wk->timer = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->unk_3C9 += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x15);
    }
}

void ty02_app04_001E2130(PLW *wk);
void ty02_app04_001E2130(PLW *wk) {
    s32 temp_a2;
    s32 temp_a3;

    pl_char_move(wk);
    if ((s8)wk->frm_flags < 0) {
        wk->unk_3C9 += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x16);
        temp_a2 = wk->pos_fx_x;
        temp_a3 = pl_init_pos_tbl[wk->slot].f0;
        wk->vel_x = (temp_a3 - temp_a2) / 48;
        wk->acc_x = 0;
        wk->vel_y = 0x90000;
        wk->acc_y = -0x6000;
    }
}

void ty02_app05_001E21E0();
void ty02_app05_001E21E0(PLW *wk) {
    s8 temp_a1;

    pl_rate_add();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        temp_a1 = wk->slot;
        wk->pos_fx_x = *(s32 *)((u8 *)pl_init_pos_tbl + (temp_a1 * 0xC));
        wk->unk_3C9 += 1;
        pl_land_sd(wk, temp_a1);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x17);
        wk->unk_1B1[1] = 0;
    }
}

void ty02_app06();
void ty02_app06(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal(wk);
    }
}

extern void (*pl0a_jatck_tbl__209[2])();
extern void (*pl0a_nk_tbl__206[2])();
extern void (*pl0a_np_tbl__205[2])();
extern void (*pl0a_sk_tbl__208[])();
extern void (*pl0a_sp_tbl__207[2])();
void pl0a_atck(PLW *wk);
void pl0a_atck(PLW *wk) {
    u8 temp_a1;

    temp_a1 = (u8) wk->unk_1F8[0];
    if (temp_a1 == 0) {
        wk->crouch = 0;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl0a_np_tbl__205[wk->step](wk);
            return;
        }
        pl0a_nk_tbl__206[wk->step](wk);
    } else if (temp_a1 == 1) {
        wk->crouch = 1;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl0a_sp_tbl__207[wk->step](wk);
            return;
        }
        pl0a_sk_tbl__208[wk->step](wk);
    } else if (temp_a1 == 2) {
        pl0a_jatck_tbl__209[wk->step](wk);
    }
}

void pl0a_nml_p00();
void pl0a_nml_p00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v0;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v0 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v0) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x28) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x38) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl0a_nml_k00();
void pl0a_nml_k00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v1;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v1 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x32) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x32) {
            var_a1 = 8;
        } else {
            var_a1 = 9;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x32) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl0a_sit_p00();
void pl0a_sit_p00(PLW *wk) {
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

void pl0a_sit_k00();
void pl0a_sit_k00(PLW *wk) {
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
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

void pl0a_sit_k02();
void pl0a_sit_k02(PLW *wk) {
    pl_atck_move();
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = -0xE0000;
        wk->acc_x = 0x8000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl0a_sit_k03();
void pl0a_sit_k03(PLW *wk) {
    pl_rate_add_x();
    if (wk->vel_x == 0) {
        wk->step += 1;
        pl_rate_clr_x(wk);
        pl_char_move(wk);
    }
}

void pl0a_jatck00();
void pl0a_jatck00(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if (wk->is_cpu == 0) {
        if ((wk->frm_03 == 0) && ((wk->atck_btn & 0x200) || (wk->lever_trg & 0x200))) {
            wk->step += 1;
            pl_atck_nml((s32) wk, 0x1E);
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
void pl0a_jatck01();
void pl0a_jatck01(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        pl_land_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl0a_jatck_set(PLW *wk);
void pl0a_jatck_set(PLW *wk) {
    wk->step = 3;
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            switch (wk->strength) {
            case 0: pl_atck_nml(wk, NML_ANIM_NJUMP_LP); break;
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
    } else if ((u8) wk->is_kick == 0) {
        switch (wk->strength) {
        case 0: pl_atck_nml(wk, NML_ANIM_DJUMP_LP); break;
        case 1:
            wk->unk_1F8[0] = 2;
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 5;
            wk->step = 0;
            pl_atck_nml(wk, NML_ANIM_DJUMP_MP);
            break;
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

static s32 cmd_crush(s32 arg0);
static s32 cmd_devil(s32 arg0);
s32 cmd_gc0a_ck();
static s32 cmd_night(s32 arg0);
static s32 cmd_press(s32 arg0);
static s32 cmd_provoke(s32);
static s32 cmd_psy_hand(s32 arg0);
static s32 cmd_psyco(s32 arg0);
static s32 cmd_warp_CL_ck(s32 arg0);
static s32 cmd_warp_CR_ck(s32 arg0);
static s32 cmd_warp_LL_ck(s32 arg0);
static s32 cmd_warp_RR_ck(s32 arg0);
static s32 cmd_wnee(s32 arg0);
void pl0a_special_ck();
void pl0a_special_ck(s32 arg0) {
    if ((cmd_psyco(arg0) == 0) && (cmd_night(arg0) == 0) && (cmd_warp_LL_ck(arg0) == 0) && (cmd_warp_CL_ck(arg0) == 0) && (cmd_warp_CR_ck(arg0) == 0) && (cmd_warp_RR_ck(arg0) == 0) && (cmd_psy_hand(arg0) == 0) && (cmd_devil(arg0) == 0) && (cmd_press(arg0) == 0) && (cmd_crush(arg0) == 0) && (cmd_wnee(arg0) == 0) && (cmd_provoke(arg0) == 0)) {
        cmd_gc0a_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc0a_ck(s32 arg0) {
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

extern s32 cmd_421k_check();
extern s32 cmd_KK_check();
extern void pl_sp_kick();
static s32 cmd_warp_LL_ck(s32 arg0)
{
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C8;
    if (cmd_421k_check(arg0, temp_s0) == 1) {
        if (cmd_KK_check(arg0) != 1) {
            return 0;
        }
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x22) = M2C_FIELD(arg0, s8 *, 0xA4);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_kick(arg0, temp_s0);
            M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_warp_CL_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_421p_check((PLW *)arg0, temp_s0) == 1) {
        if (cmd_PP_check((PLW *)arg0) != 1) {
            return 0;
        }
        if (pl_sp_ok_ck((PLW *)arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x22) = M2C_FIELD(arg0, s8 *, 0xA4);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_punch((PLW *)arg0, temp_s0);
            M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

extern s32 cmd_623p_check(PLW *, s32);
static s32 cmd_warp_CR_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2E0;
    if (cmd_623p_check((PLW *) arg0, temp_s0) == 1) {
        if (cmd_PP_check((void *) arg0) != 1) {
            return 0;
        }
        if (pl_sp_ok_ck((void *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, s8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x22) = M2C_FIELD(arg0, s8 *, 0xA4);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_punch((PLW *) arg0, (s32 *) temp_s0);
            M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_warp_RR_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x328;
    if (cmd_623k_check(arg0, temp_s0) == 1) {
        if (cmd_KK_check(arg0) != 1) {
            return 0;
        }
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xD;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x22) = M2C_FIELD(arg0, s8 *, 0xA4);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_kick(arg0, temp_s0);
            M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_night(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F0;
    
    if (chg_4646k_check(arg0, temp_s0) == 1) {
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

s32 chg_4646p_check(s32, s32);
s32 super3_ck(s32);
void pl_com_all_clr(s32, s32);
static s32 cmd_psyco(s32 arg0) {
    u8 temp_a1;

    if (chg_4646p_check(arg0, arg0 + 0x330) == 1) {
        if (super3_ck(arg0) == 1) {
            if (super_ok_ck((PLW *) arg0) == 1) {
                pl_super_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 0xE;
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

static s32 cmd_psy_hand(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x308);
    if (cmd_623p_check((PLW *) arg0, (s32) temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x9;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_crush(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E8);
    if (chg_46p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x5;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_devil(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2F8);
    if (chg_28p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x7;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_press(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x300);
    if (chg_28k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x8;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

extern s32 chg_46k_check();
static s32 cmd_wnee(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C0;
    if (chg_46k_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
static s32 cmd_provoke(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

int em0a_special_ck(PLW *wk);
int em0a_special_ck(PLW *wk) {
    u16 temp_v0;

    temp_v0 = (u16) wk->sp_id;
    switch (temp_v0) {
    case 2:
        wk->atck_flag = 0;
        /* fallthrough */
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 13:
        if (wk->air_flag == 0) {
            return 1;
        }
        break;
    case 6:
        if (wk->air_flag == 0) {
            return em_super_ck();
        }
        break;
    case 14:
        if (wk->air_flag == 0) {
            return em_super3_ck();
        }
        break;
    default:
        break;
    }
    return 0;
}

void em0a_special(PLW *wk) {
    pl0a_special(wk);
}

extern void (*pl0a_sp_tbl__537[])();
void pl0a_special(PLW *wk) {
    pl0a_sp_tbl__537[(u16) wk->sp_id]();
}

extern void (*pl0a_sp00_tbl__542[])();
void pl0a_sp00();
void pl0a_sp00(PLW *wk) {
    pl0a_sp00_tbl__542[wk->step]();
}

void pl0a_sp000();
void pl0a_sp000(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp0_rate_t[];
void pl0a_sp001();
void pl0a_sp001(PLW *wk) {
    s32 temp_a1;
    s32 temp_a2;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = sp0_rate_t[wk->strength].f0;
        temp_a2 = wk->strength * 0x10;
        wk->acc_x = sp0_rate_t[wk->strength].f1;
        temp_a1 = wk->strength * 0x10;
        wk->vel_y = sp0_rate_t[wk->strength].f2;
        wk->acc_y = sp0_rate_t[wk->strength].f3;
        rate_x_dir(wk, temp_a1, temp_a2);
    }
}

void pl0a_sp002();
void pl0a_sp002(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
}

extern void (*pl0a_sp02_tbl__581[2])();
void pl0a_sp02();
void pl0a_sp02(PLW *wk) {
    pl0a_sp02_tbl__581[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl0a_sp020();
void pl0a_sp020(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 6);
}

extern void (*pl0a_sp03_tbl__590[])();
void pl0a_sp03();
void pl0a_sp03(PLW *wk) {
    wk->unk_19B[1] = 1;
    pl0a_sp03_tbl__590[wk->step]();
}

void pl0a_sp030();
void pl0a_sp030(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x3C4) = 0xA;
    pl_char_set(wk, ANIM_KIND_SP, 0x3B);
    pl_at_mv_x(wk);
}

M2C_UNK pls0a_set(PLW *, M2C_UNK, M2C_UNK);
void pl0a_sp031();
void pl0a_sp031(PLW *wk) {
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->timer = 0xC;
        pls0a_set(wk, 2, 0);
        pls0a_set(wk, 2, 1);
    }
}

extern s16 scroll_work[64];
void pl0a_sp032(PLW *wk);
void pl0a_sp032(PLW *wk) {
    PLW *temp_s0;
    s8 *base;
    s16 *p;
    s16 temp_v1;
    s16 temp_v1_2;
    u16 temp_v1_3;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_at_mv_x(wk);
    base = (s8 *)wk->unk_3C0;
    p = (s16 *)(base + 4);
    temp_v1 = *p;
    if (temp_v1 > 0) {
        *p = temp_v1 - 1;
        wk->disp_flags = 0x20;
        wk->alpha = (f32) *p / 10.0f;
    }
    temp_v1_2 = wk->timer - 1;
    wk->timer = temp_v1_2;
    if ((s16) temp_v1_2 <= 0) {
        wk->step += 1;
        wk->timer = 0x10;
        wk->alpha = 0.0f;
        temp_v1_3 = (u16) wk->sp_id;
        switch (temp_v1_3) {                        /* irregular */
        case 1:
            if (wk->dir != 0) {
                wk->pos_x = scroll_work[0x4E / 2] - 0x40;
            } else {
                wk->pos_x = scroll_work[0x50 / 2] + 0x40;
            }
block_20:
            break;
        case 3:
            if (wk->dir != 0) {
                wk->pos_x = wk->pos_x - 0x60;
            } else {
                wk->pos_x = wk->pos_x + 0x60;
            }
            goto block_20;
        case 4:
            if (wk->dir != 0) {
                wk->pos_x = wk->pos_x + 0x60;
            } else {
                wk->pos_x = wk->pos_x - 0x60;
            }
            goto block_20;
        case 13:
            if (wk->dir != 0) {
                wk->pos_x = scroll_work[0x50 / 2] + 0x40;
            } else {
                wk->pos_x = scroll_work[0x4E / 2] - 0x40;
            }
            goto block_20;
        }
        if ((wk->pos_x - temp_s0->pos_x) < 0) {
            wk->dir = 1;
        } else {
            wk->dir = 0;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x3C);
        pl_at_mv_x(wk);
    }
}

void pl0a_sp033();
void pl0a_sp033(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
    }
}

void pl0a_sp034(PLW *wk);
void pl0a_sp034(PLW *wk) {
    s16 temp_v1;
    s16 *base = (s16 *) ((u8 *) wk + 0x3C0);
    s16 *value = base + 2;

    temp_v1 = *value;
    if (temp_v1 < 0xA) {
        *value = (s16) (temp_v1 + 1);
        wk->disp_flags = 0x20;
        wk->alpha = (f32) *value / 10.0f;
        return;
    }
    wk->step += 1;
    wk->disp_flags = 0;
    wk->alpha = 1.0f;
}

void pl0a_sp035();
void pl0a_sp035(PLW *wk) {
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl0a_sp05_tbl__657[])();
void pl0a_sp05();
void pl0a_sp05(PLW *wk) {
    pl0a_sp05_tbl__657[wk->step]();
}

M2C_UNK pl_rate_clr();
M2C_UNK super_add(PLW *, M2C_UNK);
void pl0a_sp050();
void pl0a_sp050(PLW *wk) {
    wk->step += 1;
    pl_rate_clr();
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 7);
}

extern M2C_UNK sp51_hit_cnt_t;
extern u8 sp51_rate_t[];
extern M2C_UNK sp51_time_t;
void pl0a_sp051(PLW *wk);
void pl0a_sp051(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->unk_190[3] = 1;
        wk->unk_19B[0] = 0;
        wk->vel_x = (((s32 *)sp51_rate_t)[wk->strength]);
        wk->acc_x = 0;
        wk->timer = ((s16 *)&sp51_time_t)[wk->strength];
        wk->timer2 = ((s16 *)&sp51_hit_cnt_t)[wk->strength];
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl0a_sp052(PLW *wk) {
    s16 temp_a0;
    s16 temp_v1;

    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        temp_v1 = wk->timer2 - 1;
        wk->timer2 = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->no_atk_flag = 1;
        }
    }
    if ((((u8) wk->unk_1DE[2] - wk->dir) == 1) || (temp_a0 = wk->timer, wk->timer = temp_a0 - 1, (temp_a0 == 0))) {
        wk->step += 1;
        wk->unk_19B[0] = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0xA);
        if (wk->dir != 0) {
            wk->acc_x = -wk->acc_x;
            return;
        }
    }
}


void pl0a_sp053();
void pl0a_sp053(PLW *wk) {
    s8 temp_a0;

    pl_rate_add_x();
    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_rate_clr(wk);
        pl_land_sd(wk);
        land_pos_set(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl0a_sp06_tbl__695[])();
void pl0a_sp06();
void pl0a_sp06(PLW *wk) {
    pl0a_sp06_tbl__695[wk->step]();
}

M2C_UNK combo_calc(PLW *);
void pl0a_sp060();
void pl0a_sp060(PLW *wk) {
    wk->step += 1;
    wk->air_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xB);
    combo_calc(wk);
}

void pl0a_sp061();
void pl0a_sp061(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x1C, 0x35);
    }
}

M2C_UNK super_time_set(PLW *);
void pl0a_sp062();
void pl0a_sp062(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp63_rate_t_0038D3D0[];
void pl0a_sp063();
void pl0a_sp063(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = sp63_rate_t_0038D3D0[wk->strength].f0;
        wk->acc_x = sp63_rate_t_0038D3D0[wk->strength].f1;
        wk->vel_y = sp63_rate_t_0038D3D0[wk->strength].f2;
        wk->acc_y = sp63_rate_t_0038D3D0[wk->strength].f3;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp64_rate_t_0038D400[];
void pl0a_sp064();
void pl0a_sp064(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
        wk->vel_x = sp64_rate_t_0038D400[wk->strength].f0;
        wk->acc_x = sp64_rate_t_0038D400[wk->strength].f1;
        wk->vel_y = sp64_rate_t_0038D400[wk->strength].f2;
        wk->acc_y = sp64_rate_t_0038D400[wk->strength].f3;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl0a_sp065();
void pl0a_sp065(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if ((wk->frm_03 == 0) && (pl_rate_add(wk), (land_pos_ck((s32) wk) == 1))) {
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        wk->air_flag = 0;
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->step = 0xA;
            pl_char_set(wk, ANIM_KIND_SP, 0x11);
            return;
        case 1:
            wk->step += 1;
            wk->unk_196[2] = 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x12);
            return;
        case 2:
            wk->step = 8;
            wk->air_flag = 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x13);
            wk->vel_x = -0x8000;
            if (wk->dir != 0) {
                wk->vel_x = -wk->vel_x;
            }
            break;
        }
    }
}

void pl0a_sp066();
void pl0a_sp066(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->vel_x = -0x80000;
        wk->acc_x = 0x4000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl0a_sp067();
void pl0a_sp067(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step = 0xA;
    }
}

void pl0a_sp068();
void pl0a_sp068(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->vel_x = 0x24000;
        wk->acc_x = 0;
        wk->vel_y = 0x70000;
        wk->acc_y = -0x5000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl0a_sp069();
void pl0a_sp069(PLW *wk) {
    pl_rate_add();
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x14);
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
}

extern void (*pl0a_sp07_tbl__776[])();
void pl0a_sp07();
void pl0a_sp07(PLW *wk) {
    pl0a_sp07_tbl__776[wk->step]();
}

void pl0a_sp070(PLW *wk);
void pl0a_sp070(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x15);
    wk->unk_3CA[0] = 0;
    wk->unk_3CA[2] = 0;
    if (wk->is_cpu != 0) {
        switch (M2C_FIELD(wk, u16 *, 0x49A) & 0xF) {
        case 1:
            wk->timer = 0xA;
            break;
        case 2:
            wk->timer = 0x18;
            break;
        default:
            wk->timer = 0xFF;
            break;
        }
    }
}

void pl0a_sp071(PLW *wk);
void pl0a_sp071(PLW *wk) {
    PLW *temp_s1;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v1;
    s32 var_a0;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x16);
        pl_jump_sd(wk);
        temp_a1 = temp_s1->pos_fx_x;
        temp_a0 = wk->pos_fx_x;
        temp_v1 = ((temp_a1 - temp_a0) / 80) * 0x18;
        var_a0 = temp_v1 >> 4;
        if (temp_v1 < 0) {
            var_a0 = (s32) (temp_v1 + 0xF) >> 4;
        }
        wk->vel_x = var_a0;
        wk->acc_x = 0;
        wk->vel_y = 0x90000;
        wk->acc_y = -0x6000;
    }
}

void pl0a_sp072();
void pl0a_sp072(PLW *wk) {
    PLW *temp_s0;
    s16 temp_a0;

    temp_s0 = wk->opp;
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 4;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x17);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        return;
    }
    pl_char_move(wk);
    if (wk->pos_y >= (wk->ground_y + 0x40)) {
        if (wk->is_cpu == 0) {
            if (wk->lever_chg & 0x700) {
                wk->unk_3CA[0] = 1;
                goto block_9;
            }
        } else {
            temp_a0 = wk->timer;
            wk->timer = temp_a0 - 1;
            if (temp_a0 == 0) {
                wk->unk_3CA[0] = 1;
block_9:;
            }
        }
    }
    if ((u8) wk->unk_3CA[0] != 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
        if (wk->pos_x < temp_s0->pos_x) {
            wk->dir = 0;
        } else {
            wk->dir = 1;
        }
        wk->vel_x = -0x50000;
        wk->acc_x = 0x2000;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x6000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl0a_sp073(PLW *wk);
void pl0a_sp073(PLW *wk) {
    PLW *temp_s0;
    u8 *flag;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        wk->dir ^= 1;
    }
    if (wk->frm_03 == 0) {
        if (wk->lever_act & 4) {
            if (wk->dir == 0) {
                wk->vel_x = -0x30000;
            } else {
                wk->vel_x = 0x30000;
            }
        }
        if (wk->lever_act & 8) {
            if (wk->dir == 0) {
                wk->vel_x = 0x30000;
            } else {
                wk->vel_x = -0x30000;
            }
        }
    }
    flag = (u8 *)wk->unk_3C0 + 12;
    if (*flag == 0) {
        if (wk->pos_y < (wk->ground_y + 0x40)) {
            *flag = 1;
            if (wk->pos_x < temp_s0->pos_x) {
                wk->dir = 0;
            } else {
                wk->dir = 1;
            }
        }
    }
    pl_rate_add(wk, flag);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x17);
        wk->dir ^= 1;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
}

extern void (*pl0a_sp08_tbl__849[])();
void pl0a_sp08();
void pl0a_sp08(PLW *wk) {
    pl0a_sp08_tbl__849[wk->step]();
}

void pl0a_sp080(PLW *wk);
void pl0a_sp080(PLW *wk) {
    s16 var_v1;

    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x15);
    wk->unk_3CA[1] = 0;
    wk->unk_3CA[3] = 0;
    if (wk->is_cpu != 0) {
        switch ((u16)wk->em_arg0 & 0xF) {
        case 1: wk->timer = 0x20; break;
        default: wk->timer = 0xFF; break;
        }
    }
}

void pl0a_sp081(PLW *wk);
void pl0a_sp081(PLW *wk) {
    PLW *temp_s1;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v1;
    s32 var_a0;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x16);
        pl_jump_sd(wk);
        temp_a1 = temp_s1->pos_fx_x;
        temp_a0 = wk->pos_fx_x;
        temp_v1 = ((temp_a1 - temp_a0) / 40) * 0xF;
        var_a0 = temp_v1 >> 4;
        if (temp_v1 < 0) {
            var_a0 = (s32) (temp_v1 + 0xF) >> 4;
        }
        wk->vel_x = var_a0;
        wk->acc_x = 0;
        wk->vel_y = 0x90000;
        wk->acc_y = -0x6000;
    }
}

void pl0a_sp082();
void pl0a_sp082(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 7;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x17);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        return;
    }
    if (wk->vel_y < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1B);
    }
}

void pl0a_sp083();
void pl0a_sp083(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 7;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x17);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        return;
    }
    if (wk->hit_flag != 0) {
        wk->step += 1;
        temp_s0->hitstop = 0x10;
        pl_char_set(wk, ANIM_KIND_SP, 0x1E);
    }
}

void pl0a_sp084();
void pl0a_sp084(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x5000;
        if (wk->lever_act & 4) {
            wk->vel_x = 0x80000;
            wk->acc_x = -0x5000;
            if (wk->dir != 0) {
                wk->vel_x = -wk->vel_x;
                wk->acc_x = -wk->acc_x;
            }
        }
        if (wk->lever_act & 8) {
            wk->vel_x = -0x80000;
            wk->acc_x = 0x5000;
            if (wk->dir != 0) {
                wk->vel_x = -wk->vel_x;
                wk->acc_x = -wk->acc_x;
            }
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x1F);
    }
}

void pl0a_sp085(PLW *wk);
void pl0a_sp085(PLW *wk) {
    PLW *temp_s0;
    s16 temp_a0;

    temp_s0 = wk->opp;
    if (wk->lever_act & 4) {
        if (wk->dir == 0) {
            wk->vel_x = -0x40000;
        } else {
            wk->vel_x = 0x40000;
        }
    }
    if (wk->lever_act & 8) {
        if (wk->dir == 0) {
            wk->vel_x = 0x40000;
        } else {
            wk->vel_x = -0x40000;
        }
    }
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 7;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x17);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        return;
    }
    pl_char_move(wk);
    if (wk->pos_y >= (wk->ground_y + 0x40)) {
        if (wk->is_cpu == 0) {
            if (wk->lever_chg & 0x700) {
                wk->unk_3CA[1] = 1;
                goto block_19;
            }
        } else {
            temp_a0 = wk->timer;
            wk->timer = temp_a0 - 1;
            if (temp_a0 == 0) {
                wk->unk_3CA[1] = 1;
block_19:;
            }
        }
    }
    if (((u8) wk->unk_3CA[1] != 0) && (wk->frm_03 == 0)) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x20);
        wk->dir = temp_s0->dir ^ 1;
    }
}

void pl0a_sp086(PLW *wk);
void pl0a_sp086(PLW *wk) {

    if (wk->lever_act & 4) {
        if (wk->dir == 0) {
            wk->vel_x = -0x40000;
        } else {
            wk->vel_x = 0x40000;
        }
    }
    if (wk->lever_act & 8) {
        if (wk->dir == 0) {
            wk->vel_x = 0x40000;
        } else {
            wk->vel_x = -0x40000;
        }
    }
    pl_rate_add(wk);
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x17);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
}

extern void (*pl0a_sp09_tbl__946[])();
void pl0a_sp09();
void pl0a_sp09(PLW *wk) {
    pl0a_sp09_tbl__946[wk->step]();
}

void pl0a_sp090();
void pl0a_sp090(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x23);
}

M2C_UNK pshl0a_set(PLW *);
void pl0a_sp091();
void pl0a_sp091(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl0a_set(wk);
    }
}

extern void (*pl0a_sp0a_tbl__961[])();
void pl0a_sp0a();
void pl0a_sp0a(PLW *wk) {
    pl0a_sp0a_tbl__961[wk->step]();
}

extern struct { s32 a; s32 b; } spa0_rate_t[];
extern u8 spa0_time_t[3];
void pl0a_sp0a0(PLW *wk);
void pl0a_sp0a0(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    wk->vel_x = spa0_rate_t[wk->strength].a;
    wk->acc_x = spa0_rate_t[wk->strength].b;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->timer = (s16) spa0_time_t[wk->strength];
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x26);
    CpSnd_pl_vo_Req(wk, 6);
    CpSnd_cm_vo_Req(wk, 0x3D);
}

extern struct { s32 a; s32 b; } spa1_rate_t[];
void pl0a_sp0a1();
void pl0a_sp0a1(PLW *wk) {
    s16 temp_a0;

    pl_char_move(wk);
    if ((wk->frm_03 != 0) && ((pl_rate_add_x(wk), temp_a0 = wk->timer, wk->timer = (s16) (temp_a0 - 1), (temp_a0 == 0)) || (wk->target_dist < 0x38))) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x29);
        wk->vel_x = spa1_rate_t[wk->strength].a;
        wk->acc_x = spa1_rate_t[wk->strength].b;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl0a_sp0a2();
void pl0a_sp0a2(PLW *wk) {
    pl_char_move(wk);
    if ((wk->vel_x * wk->acc_x) < 0) {
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2C);
    }
}

void pl0a_sp0a3();
void pl0a_sp0a3(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 != 0) {
        if ((s8) temp_a0 & 2) {
            wk->frm_03 = temp_a0 & ~2;
            if (wk->dir == 0) {
                wk->pos_x -= 0x20;
            } else {
                wk->pos_x += 0x20;
            }
        } else if ((wk->vel_x * wk->acc_x) < 0) {
            pl_rate_add_x(wk);
        }
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl0a_sp0b_tbl__1008[])();
void pl0a_sp0b();
void pl0a_sp0b(PLW *wk) {
    pl0a_sp0b_tbl__1008[wk->step]();
}

void pl0a_sp0b0();
void pl0a_sp0b0(PLW *wk) {
    wk->step += 1;
    wk->air_flag = 1;
    wk->unk_19B[0] = 0;
    pl_rate_clr_x();
    pl_char_set(wk, ANIM_KIND_SP, 0x2F);
    combo_calc(wk);
}

void pl0a_sp0b1();
void pl0a_sp0b1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x13, 0x3F);
    }
}

void pl0a_sp0b2();
void pl0a_sp0b2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

extern u8 spb0_rate_t[];
extern u8 spb0_time_t[4];
void pl0a_sp0b3(PLW *wk);
void pl0a_sp0b3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = *(s32 *)(spb0_rate_t + (wk->strength * 8));
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
        wk->timer = (s16) spb0_time_t[wk->strength];
    }
}

void pl0a_sp0b4(PLW *wk);
void pl0a_sp0b4(PLW *wk) {
    PLW *temp_s0;
    s16 temp_a0;
    s8 temp_v1;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_rate_add_x(wk);
    temp_v1 = wk->hit_flag;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 < 0) {
            wk->step = 7;
            pl_char_set(wk, ANIM_KIND_SP, 0x35);
            wk->air_flag = 1;
            wk->vel_x = 0x14000;
            wk->acc_x = 0;
            wk->vel_y = 0x70000;
            wk->acc_y = -0x5000;
            if (wk->dir != 0) {
                wk->vel_x = -wk->vel_x;
                wk->acc_x = -wk->acc_x;
            }
            pl_sd_stop(wk);
            return;
        }
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x30);
        land_pos_set(temp_s0);
        ok_catch(wk);
        CpSnd_pl_vo_Req(wk, 0x1D);
        pl_tight_sd(temp_s0);
        pl_down4_sd(wk);
        CpSnd_cm_vo_Req(temp_s0, 0x15);
        catch_hosei1(wk);
        temp_s0->vel_x = -0x8000;
        temp_s0->acc_x = 0;
        if (wk->dir != 0) {
            temp_s0->vel_x = -temp_s0->vel_x;
        }
        return;
    }
    temp_a0 = wk->timer;
    wk->timer = temp_a0 - 1;
    if ((temp_a0 == 0) || (((u8) wk->wall_edge - wk->dir) == 1)) {
        wk->step = 9;
        pl_char_set(wk, ANIM_KIND_SP, 0x34);
        wk->acc_x = ((s32 *) (spb0_rate_t + 4))[wk->strength * 2];
        if (wk->dir != 0) {
            wk->acc_x = -wk->acc_x;
        }
        pl_sd_stop(wk);
    }
}

extern s16 heart_buru_t[4];
void pl0a_sp0b5(PLW *wk);
void pl0a_sp0b5(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_rate_add_x(temp_s0);
    wk->timer += 1;
    wk->timer &= 3;
    temp_s0->pos_x += heart_buru_t[wk->timer];
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_dm_calc(wk, wk->strength + 0x21);
        ef_phit_sup_set(wk, -0x4F, 0x36);
        pl_tight_sd(temp_s0);
        CpSnd_cm_vo_Req(temp_s0, 0x15);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x33);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
    pl_char_move(wk);
    catch_hosei1(wk);
}

void pl0a_sp0b6();
void pl0a_sp0b6(PLW *wk) {
    s8 temp_a0;
    s8 temp_a0_2;

    pl_char_move(wk);
    catch_hosei0(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        catch_out(wk, wk->strength + 0x4B);
    }
    temp_a0_2 = wk->frm_03;
    if (temp_a0_2 & 2) {
        wk->frm_03 = temp_a0_2 & ~2;
        wk->dir ^= 1;
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl0a_sp0b7();
void pl0a_sp0b7(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
}

void pl0a_sp0b9();
void pl0a_sp0b9(PLW *wk) {
    s8 temp_a0;

    if ((wk->vel_x * wk->acc_x) < 0) {
        pl_rate_add_x();
    }
    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        land_pos_set(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl0a_sp0c_tbl__1090[])();
void pl0a_sp0c();
void pl0a_sp0c(PLW *wk) {
    pl0a_sp0c_tbl__1090[wk->step]();
}

void pl0a_sp0c0();
void pl0a_sp0c0(PLW *wk) {
    wk->step += 1;
    wk->vel_x = -0x80000;
    wk->acc_x = 0x3800;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->timer = 0xC;
    pl_char_set(wk, ANIM_KIND_SP, 0x38);
    CpSnd_pl_vo_Req(wk, 6);
    CpSnd_cm_vo_Req(wk, 0x3D);
}

void pl0a_sp0c1();
void pl0a_sp0c1(PLW *wk) {
    s16 temp_a0;

    pl_char_move(wk);
    if ((wk->frm_03 != 0) && ((pl_rate_add_x(wk), temp_a0 = wk->timer, wk->timer = (s16) (temp_a0 - 1), (temp_a0 == 0)) || (wk->target_dist < 0x38))) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
        wk->vel_x = -0x40000;
        wk->acc_x = 0x1000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl0a_sp0c2();
void pl0a_sp0c2(PLW *wk) {
    pl_char_move(wk);
    if ((wk->vel_x * wk->acc_x) < 0) {
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x3A);
    }
}

void pl0a_sp0c3();
void pl0a_sp0c3(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 != 0) {
        if ((s8) temp_a0 & 2) {
            wk->frm_03 = temp_a0 & ~2;
            if (wk->dir == 0) {
                wk->pos_x -= 0x20;
            } else {
                wk->pos_x += 0x20;
            }
        } else if ((wk->vel_x * wk->acc_x) < 0) {
            pl_rate_add_x(wk);
        }
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl0a_sp0e_tbl__1137[])();
void pl0a_sp0e();
void pl0a_sp0e(PLW *wk) {
    pl0a_sp0e_tbl__1137[wk->step]();
}

void pl0a_sp0e0();
void pl0a_sp0e0(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    wk->air_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x3D);
    combo_calc(wk);
}

void pl0a_sp0e1();
void pl0a_sp0e1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x15, 0x3D);
    }
}

void pl0a_sp0e2();
void pl0a_sp0e2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl0a_sp0e3();
void pl0a_sp0e3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->unk_190[3] = 1;
        wk->unk_19B[0] = 0;
        wk->vel_x = -0x90000;
        wk->acc_x = 0;
        wk->timer = 0x60;
        wk->timer2 = 9;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl0a_sp0e4();
void pl0a_sp0e4(PLW *wk) {
    s16 temp_a0;
    s16 temp_v1;

    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        temp_v1 = wk->timer2 - 1;
        wk->timer2 = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->no_atk_flag = 1;
        }
    }
    if ((((u8) wk->wall_edge - wk->dir) == 1) || (temp_a0 = wk->timer, wk->timer = (s16) (temp_a0 - 1), (temp_a0 == 0))) {
        wk->step += 1;
        wk->unk_19B[0] = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x3E);
    }
}

void pl0a_sp0e5();
void pl0a_sp0e5(PLW *wk) {
    s8 temp_a0;

    pl_rate_add_x();
    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_rate_clr(wk);
        pl_land_sd(wk);
        land_pos_set(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl0a_nage_tbl__1189[2])();
void pl0a_nage();
void pl0a_nage(PLW *wk) {
    pl0a_nage_tbl__1189[wk->step](wk);
    catch_hosei0(wk);
}

void pl0a_nage_int();
void pl0a_nage_int(PLW *wk) {

    wk->step += 1;
    wk->unk_3C9 = 0;
    if (wk->unk_1DA[2] == 0) {
        wk->unk_020 = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x36);
        wk->dir = wk->dir ^ 1;
    } else {
        wk->unk_020 = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x37);
        wk->dir = wk->dir ^ 1;
    }
}

extern void (*pl0a_nage_mov_tbl__1201[2])();
void pl0a_nage_mov();
void pl0a_nage_mov(PLW *wk) {
    pl0a_nage_mov_tbl__1201[wk->unk_020]();
}

extern void (*nage_dead_tbl__1206[2])();
void nage_dead();
void nage_dead(PLW *wk) {
    nage_dead_tbl__1206[(u8) wk->unk_3C9]();
}

void dead_mv00();
void dead_mv00(PLW *wk) {
    s8 temp_v1;
    s8 temp_v1_2;

    temp_v1 = wk->frm_03;
    if (temp_v1 & 1) {
        wk->frm_03 = temp_v1 & ~1;
        catch_out(wk, 0x16);
    }
    temp_v1_2 = wk->frm_03;
    if (temp_v1_2 & 2) {
        wk->frm_03 = temp_v1_2 & ~2;
        wk->dir ^= 1;
    }
    pl_suki_move(wk);
}

extern void (*nage_death_tbl__1219[2])();
void nage_death();
void nage_death(PLW *wk) {
    nage_death_tbl__1219[(u8) wk->unk_3C9]();
}

void death_mv00();
void death_mv00(PLW *wk) {
    s8 temp_a0;
    s8 temp_a0_2;
    s8 temp_a0_3;
    s8 temp_a0_4;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        catch_out(wk, 0x17);
    }
    temp_a0_2 = wk->frm_03;
    if (temp_a0_2 & 2) {
        wk->frm_03 = temp_a0_2 & ~2;
        wk->dir ^= 1;
    }
    temp_a0_3 = wk->frm_03;
    if (temp_a0_3 & 4) {
        wk->frm_03 = temp_a0_3 & ~4;
        ef_phit_set(wk, -0x57, 0x17);
        catch_dm_calc(wk, 0x49);
    }
    temp_a0_4 = wk->frm_03;
    if (temp_a0_4 & 8) {
        wk->frm_03 = temp_a0_4 & ~8;
        ef_phit_set(wk, -0x3D, 0x7A);
        catch_dm_calc(wk, 0x4A);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}
