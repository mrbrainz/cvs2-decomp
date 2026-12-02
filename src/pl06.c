#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl06_special();
extern void (*pl06_sp0_tbl__360[])();
void pl06_sp0();
void pl06_win2();
void pl06_win0();
void pl06_sp70();
void pl06_sp50();
void pl06_sp13();
void pl06_win3();
s32 efct06_set();
void pl06_init();
void em06_special();

void pl06_init(PLW *wk) {
    efct06_set();
}

extern void (*pl06_win_tbl__42[])();
void pl06_win();
void pl06_win(PLW *wk) {
    pl06_win_tbl__42[wk->step]();
}

void pl06_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl06_win1();
void pl06_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl06_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, wk->win_pose + 0x2C);
}

void pl06_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl06_appear_tbl__65[2])();
void pl06_appear();
void pl06_appear(PLW *wk) {
    pl06_appear_tbl__65[wk->step]();
}

void pl06_app_int();
void pl06_app_int(PLW *wk) {
    wk->step += 1;
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl06_app_mov();
void pl06_app_mov(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pl_char_move(wk);
        if (wk->frm_02 != 0) {
            wk->frm_02 = 0;
            if (Rnd() & 1) {
                pl_chou1_vc(wk);
            } else {
                pl_chou2_vc(wk);
            }
        }
        if (wk->frm_03 != 0) {
            wk->frm_03 = 0;
            pls06_set(wk, 0, 0);
        }
        if ((s8) wk->frm_flags < 0) {
            pl_to_normal(wk);
        }
    }
}

extern void (*pl06_jatck_tbl__95[2])();
extern void (*pl06_nk_tbl__92[2])();
extern void (*pl06_np_tbl__91[2])();
extern void (*pl06_sk_tbl__94[2])();
extern void (*pl06_sp_tbl__93[2])();
void pl06_atck(PLW *wk);
void pl06_atck(PLW *wk) {
    u8 temp_a1;

    temp_a1 = (u8) wk->unk_1F8[0];
    if (temp_a1 == 0) {
        wk->crouch = 0;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl06_np_tbl__91[wk->step](wk);
            return;
        }
        pl06_nk_tbl__92[wk->step](wk);
    } else if (temp_a1 == 1) {
        wk->crouch = 1;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl06_sp_tbl__93[wk->step](wk);
            return;
        }
        pl06_sk_tbl__94[wk->step](wk);
    } else if (temp_a1 == 2) {
        pl06_jatck_tbl__95[wk->step](wk);
    }
}

void pl06_nml_p00();
void pl06_nml_p00(void *arg0, s32 arg1) {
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

void pl06_nml_k00(void *arg0, M2C_UNK arg1);
void pl06_nml_k00(void *arg0, M2C_UNK arg1) {
    M2C_UNK var_a1;
    u8 var_s0;
    u8 temp_v1;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v1 = M2C_FIELD(arg0, u8 *, 0x142);
    var_s0 = 0;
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
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1E;
            var_s0 = 1;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
                var_a1 = 0xA;
            } else {
                var_a1 = 0xB;
            }
        }
        break;
    }
    pl_atck_nml(arg0, var_a1);
    M2C_FIELD(arg0, s8 *, 0x198) = var_s0;
}

void pl06_sit_p00();
void pl06_sit_p00(PLW *wk) {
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

void pl06_sit_k00();
void pl06_sit_k00(PLW *wk) {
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

void pl06_jatck_set(PLW *wk);
void pl06_jatck_set(PLW *wk) {
    s8 temp_a2;

    wk->step = 3;
    temp_a2 = wk->unk_022;
    if ((temp_a2 == 0) && ((u8) wk->is_kick == 0) && (wk->strength == 2)) {
        wk->unk_1F8[0] = 2;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 0;
        pl_atck_nml(wk, NML_ANIM_NJUMP_HP);
        return;
    }
    if (temp_a2 == 0) {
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

void pl06_jatck00(PLW *wk);
void pl06_jatck00(PLW *wk) {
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

s32 cmd_gc06_ck();
static s32 com_cyouhatu(s32);
static s32 com_f_icyou(s32 arg0);
static s32 com_f_zutuki(s32 arg0);
static s32 com_o_icyou(s32 arg0);
static s32 com_o_musou(PLW *arg0);
static s32 com_s_harite(s32 arg0);
static s32 com_s_hyaku(PLW *arg0);
void pl06_special_ck();
void pl06_special_ck(s32 arg0) {
    if ((com_o_musou((PLW *) arg0) == 0) && (com_f_icyou(arg0) == 0) && (com_o_icyou(arg0) == 0) && (com_f_zutuki(arg0) == 0) && (com_s_hyaku((PLW *) arg0) == 0) && (com_s_harite(arg0) == 0) && (com_cyouhatu(arg0) == 0)) {
        cmd_gc06_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc06_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 7;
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

s32 super3_ck(s32);
void pl_com_all_clr(s32);
static s32 com_f_icyou(s32 arg0) {
    u8 temp_a1;

    if (round2_p_check(arg0, arg0 + 0x2F0) == 1) {
        if ((super3_ck(arg0) == 1) &&
            (super_ok_ck((PLW *)arg0) == 1)) {
            pl_super_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 2;
            pl_com_all_clr(arg0);
            return 1;
        }
    }
    return 0;
}

static s32 com_o_musou(PLW *arg0) {
    if (chg_4646p_check(arg0, (s8 *)arg0 + 0x2E0) == 1 && 
        super_ck(arg0) == 1 && 
        super_ok_ck(arg0) == 1) {
        pl_super_set(arg0);
        arg0->sp_id = SP_HON_ONIMUSOU;
        arg0->dir = (s8) arg0->opp_dir;
        arg0->atck_flag = 1;
        combo_punch(arg0, (s8 *)arg0 + 0x2E0);
        return 1;
    }
    return 0;
}

static s32 com_o_icyou(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2E8;
    if (round1_p_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_f_zutuki(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C0);
    if ((chg_46p_check((PLW *)arg0, temp_s0) == 1) &&
        (pl_sp_ok_ck((PLW *)arg0) == 1)) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_s_hyaku(PLW *arg0) {
    s32 temp_s0;

    temp_s0 = (s32) arg0 + 0x2C8;
    if (chg_28k_check(arg0, (PLW *) temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set(arg0);
            arg0->sp_id = SP_HON_SUPER_HYAKKAN_OTOSHI;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) arg0->opp_dir;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, (PLW *) temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_s_harite(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D8;
    if (rapid_p_check((void *) arg0, (void *) temp_s0) == 1) {
        if (pl_sp_ok_ck((void *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, (s32 *) temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
static s32 com_cyouhatu(s32 arg0) {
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

s32 em06_special_ck(PLW *wk);
s32 em06_special_ck(PLW *wk) {
    switch ((u16)wk->sp_id) {
    case SP_HON_PROVOKE:
    case SP_HON_OOICHOU_NAGE:
        wk->atck_flag = 0;
    case SP_HON_SUPER_ZUTSUKI:
    case SP_HON_SUPER_HYAKKAN_OTOSHI:
    case SP_HON_HYAKURETSU_HARITE:
        if (wk->air_flag != 0) goto ret0;
        return 1;
    case SP_HON_ONIMUSOU:
        if (wk->air_flag != 0) goto ret0;
        return em_super_ck(wk);
    case SP_HON_OROCHI_KUDAKI:
        if (wk->air_flag != 0) goto ret0;
        wk->atck_flag = 0;
        return em_super3_ck(wk);
    }
ret0:
    return 0;
}

void em06_special(PLW *wk) {
    pl06_special(wk);
}

extern void (*pl06_sp_tbl__355[])();
void pl06_special(PLW *wk) {
    pl06_sp_tbl__355[(u16) wk->sp_id]();
}

void pl06_sp0(PLW *wk) {
    pl06_sp0_tbl__360[wk->step]();
}

void pl06_sp00(PLW *wk);
void pl06_sp00(PLW *wk) {
    wk->step += 1;
    switch (wk->strength) {
    case 0:
        wk->vel_x = 0x60000;
        break;
    case 1:
        wk->vel_x = 0x80000;
        break;
    case 2:
        wk->vel_x = 0xA0000;
        break;
    }
    wk->acc_x = 0;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 8);
}

void pl06_sp01();
void pl06_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->hit_flag != 0) {
        wk->step = 4;
        return;
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->timer = 0xA;
        wk->air_flag = 1;
        CpSnd_cm_vo_Req(wk, 0x3A);
    }
}

void pl06_sp02(PLW *wk);
void pl06_sp02(PLW *wk) {
    s16 temp_a0;
    s16 var_v1;
    u8 temp_a0_2;

    pl_rate_add_x();
    if (((u8) wk->unk_1DE[2] - wk->dir) == 1) {
        wk->step = 5;
        wk->vel_x = 0;
        return;
    }
    if (wk->hit_flag != 0) {
        wk->step = 4;
        return;
    }
    temp_a0 = wk->timer;
    wk->timer = temp_a0 - 1;
    if (temp_a0 != 0) {
        wk->step += 1;
        wk->hit_flag = 0;
        temp_a0_2 = wk->strength;
        switch (temp_a0_2) {
        case 0: wk->timer = 9; break;
        case 1: wk->timer = 12; break;
        case 2: wk->timer = 40; break;
        }
    }
}

void pl06_sp03();
void pl06_sp03(PLW *wk) {
    s16 temp_a0;

    pl_rate_add_x();
    if (wk->hit_flag != 0) {
        wk->step = 4;
        return;
    }
    if (((u8) wk->wall_edge - wk->dir) == 1) {
        wk->step = 5;
        wk->vel_x = 0;
        goto block_8;
    }
    if ((u8) wk->unk_19B[0] != 0) {
        wk->step = 6;
        return;
    }
    temp_a0 = wk->timer;
    wk->timer = temp_a0 - 1;
    if (temp_a0 == 0) {
        wk->step = 5;
        wk->vel_x = 0;
block_8:;
    }
}

void pl06_sp04();
void pl06_sp04(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->vel_x = -0x40000;
    wk->acc_x = 0x2000;
    rate_x_dir(wk);
}

void pl06_sp05();
void pl06_sp05(PLW *wk) {
    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
    }
}

extern void (*pl06_sp1_tbl__420[])();
void pl06_sp1();
void pl06_sp1(PLW *wk) {
    pl06_sp1_tbl__420[wk->step]();
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp1_rate_t[];
void pl06_sp10();
void pl06_sp10(PLW *wk) {
    wk->step += 1;
    wk->vel_x = sp1_rate_t[wk->strength].f0;
    wk->acc_x = sp1_rate_t[wk->strength].f1;
    wk->vel_y = sp1_rate_t[wk->strength].f2;
    wk->acc_y = sp1_rate_t[wk->strength].f3;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x29);
}

M2C_UNK CpSnd_cm_vo_Req(PLW *, M2C_UNK);
void pl06_sp11();
void pl06_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        CpSnd_cm_vo_Req(wk, 0x3A);
    }
}

void pl06_sp12();
void pl06_sp12(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_x > 0) {
        if (wk->frm_03 == 0) {
            pl_char_move(wk);
        }
    } else {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = -0x40000;
        wk->acc_y = -0x4C00;
        pl_char_move(wk);
    }
}

void pl06_sp13(PLW *wk) {
    if (wk->frm_03 >= 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl06_sp14();
void pl06_sp14(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x2E);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl06_sp2_tbl__458[])();
void pl06_sp2();
void pl06_sp2(PLW *wk) {
    pl06_sp2_tbl__458[wk->step]();
}

void pl06_sp20();
void pl06_sp20(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0xE);
    provoke_gauge_up(wk);
    if (Rnd() & 1) {
        pl_chou1_vc(wk);
        return;
    }
    pl_chou2_vc(wk);
}

M2C_UNK pls06_set(PLW *, M2C_UNK, M2C_UNK);
void pl06_sp21();
void pl06_sp21(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pls06_set(wk, 0, 0);
    }
}

extern void (*pl06_sp3_tbl__476[])();
void pl06_sp3();
void pl06_sp3(PLW *wk) {
    pl06_sp3_tbl__476[wk->step]();
}

void pl06_sp30();
void pl06_sp30(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x10);
}

extern struct { s32 a; s32 b; } sp31_rate_t[];
void pl06_sp31();
void pl06_sp31(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = sp31_rate_t[wk->strength].a;
        wk->acc_x = sp31_rate_t[wk->strength].b;
        M2C_FIELD(wk, s16 *, 0x3C4) = 0;
        wk->unk_3C5[1] = 0;
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->timer = 0x10;
            M2C_FIELD(wk, s16 *, 0x3C2) = 0x100;
block_11:
            break;
        case 1:
            wk->timer = 0xE;
            M2C_FIELD(wk, s16 *, 0x3C2) = 0x200;
            goto block_11;
        case 2:
            wk->timer = 0xC;
            M2C_FIELD(wk, s16 *, 0x3C2) = 0x400;
            goto block_11;
        }
    }
}

void pl06_sp32(PLW *wk);
void pl06_sp32(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;
    u16 temp_a0;
    u16 temp_a0_2;
    u16 temp_a0_3;

    temp_s1 = wk->opp;
    if (wk->vel_x > 0) {
        pl_rate_dir_x(wk);
    } else {
        pl_rate_clr_x();
    }
    pl_char_move(wk);
    if (wk->is_cpu == 0) {
        M2C_FIELD(wk, u16 *, 0x3C4) = (u16) ((s16) wk->lever2_trg & 0x700);
    }
    if ((temp_s1->vital < 0) || (wk->is_cpu != 0) || (Sys->unk_13E != 0) || (Sys->unk_13B != 0) || (Sys->unk_032 != 0)) {
        M2C_FIELD(wk, u16 *, 0x3C4) = 0U;
    }
    if (wk->is_cpu != 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            temp_a0 = M2C_FIELD(wk, u16 *, 0x3C2);
            switch (temp_a0) {
            case 0x100:
                pl_char_set(wk, ANIM_KIND_SP, 0x16);
                return;
            case 0x200:
                pl_char_set(wk, ANIM_KIND_SP, 0x17);
                return;
            case 0x400:
                pl_char_set(wk, ANIM_KIND_SP, 0x18);
                return;
            }
        }
    } else {
        if (M2C_FIELD(wk->unk_3C0, u16 *, 4) == 0) {
            temp_v1 = wk->timer - 1;
            wk->timer = temp_v1;
            if ((s16) temp_v1 <= 0) {
                wk->step += 1;
                temp_a0_2 = M2C_FIELD(wk, u16 *, 0x3C2);
                switch (temp_a0_2) {
                case 0x100:
                    pl_char_set(wk, ANIM_KIND_SP, 0x16);
                    break;
                case 0x200:
                    pl_char_set(wk, ANIM_KIND_SP, 0x17);
                    break;
                case 0x400:
                    pl_char_set(wk, ANIM_KIND_SP, 0x18);
                    break;
                }
            }
        } else {
            wk->unk_1B4[1] = 1;
            wk->unk_3C5[1] = 1;
            if ((M2C_FIELD(wk->unk_3C0, u16 *, 4) & 0x100) == 0x100) {
                wk->timer = 0x10;
                M2C_FIELD(wk, u16 *, 0x3C2) = 0x100U;
            }
            if ((M2C_FIELD(wk->unk_3C0, u16 *, 4) & 0x200) == 0x200) {
                wk->timer = 0xE;
                M2C_FIELD(wk, u16 *, 0x3C2) = 0x200U;
            }
            if ((M2C_FIELD(wk->unk_3C0, u16 *, 4) & 0x400) == 0x400) {
                wk->timer = 0xC;
                M2C_FIELD(wk, u16 *, 0x3C2) = 0x400U;
            }
        }
        if (((s8) wk->frm_flags < 0) && (M2C_FIELD(wk->unk_3C0, u8 *, 6) != 0)) {
            M2C_FIELD(wk->unk_3C0, u8 *, 6) = 0;
            temp_a0_3 = M2C_FIELD(wk, u16 *, 0x3C2);
            switch (temp_a0_3) {
            case 0x100:
                pl_char_set(wk, ANIM_KIND_SP, 0x13);
                return;
            case 0x200:
                pl_char_set(wk, ANIM_KIND_SP, 0x14);
                return;
            case 0x400:
                pl_char_set(wk, ANIM_KIND_SP, 0x15);
                break;
            }
        }
    }
}

M2C_UNK pl_to_sit(PLW *);
void pl06_sp33();
void pl06_sp33(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

extern void (*pl06_sp4_tbl__551[])();
void pl06_sp4();
void pl06_sp4(PLW *wk) {
    pl06_sp4_tbl__551[wk->step]();
}

void pl06_sp40();
void pl06_sp40(PLW *wk) {

    wk->step += 1;
    pl_rate_clr();
    switch (wk->strength) {
    case 0:
        wk->vel_x = 0x80000;
        break;
    case 1:
        wk->vel_x = 0xA0000;
        break;
    case 2:
        wk->vel_x = 0xA0000;
        break;
    }
    wk->acc_x = 0;
    rate_x_dir(wk);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
    CpSnd_pl_vo_Req(wk, 0x1C);
}

void pl06_sp41();
void pl06_sp41(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0xD, 0x5A);
    }
    pl_char_move(wk);
}

void pl06_sp42();
void pl06_sp42(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        CpSnd_pl_vo_Req(wk, 0x1D);
    }
}

M2C_UNK pshl06_set(PLW *);
void pl06_sp43(PLW *wk);
void pl06_sp43(PLW *wk) {
    u8 temp_a0;
    u8 var_v1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl06_set(wk);
        temp_a0 = wk->strength;
        switch (temp_a0) {
        case 0: wk->unk_3C0[0] = 20; break;
        case 1: wk->unk_3C0[0] = 40; break;
        case 2: wk->unk_3C0[0] = 40; break;
        }
    }
}

void pl06_sp44();
void pl06_sp44(PLW *wk) {
    pl_rate_add_x();
    if (wk->hit_flag == 0) {
        if (((u8) wk->wall_edge - wk->dir) == 1) {
            wk->step += 1;
            return;
        }
        if ((u8) wk->unk_19B[0] != 0) {
            wk->step += 1;
            return;
        }
        wk->unk_3C0[0] -= 1;
        if (wk->unk_3C0[0] == 0) {
            wk->step += 1;
        }
    } else {
        wk->step += 1;
        wk->hit_flag = 0;
    }
}

extern u8 sp4_rate_t[];
void pl06_sp45();
void pl06_sp45(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 == 1) {
        pl_rate_add_x(wk);
        return;
    }
    if (temp_a0 == 2) {
        wk->frm_03 = 0;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x10;
        } else {
            wk->pos_x = wk->pos_x - 0x10;
        }
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->hit_flag = 0;
        wk->vel_x = (((s32 *)sp4_rate_t)[wk->strength]);
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
    }
}

void pl06_sp46();
void pl06_sp46(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_3C0[0] = 8;
        pshl06_set(wk);
    }
}

void pl06_sp47();
void pl06_sp47(PLW *wk) {

    pl_rate_add_x();
    if (wk->hit_flag != 0) {
        wk->step = wk->step + 1;
        goto block_8;
    }
    if (((u8) wk->wall_edge - wk->dir) == 1) {
        wk->step = wk->step + 1;
        goto block_8;
    }
    if ((u8) wk->unk_19B[0] != 0) {
        wk->step = wk->step + 1;
        goto block_8;
    }
    wk->unk_3C0[0] -= 1;
    if (wk->unk_3C0[0] == 0) {
        wk->step = wk->step + 1;
block_8:;
    }
}

void pl06_sp48();
void pl06_sp48(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        pl_rate_add_x(wk);
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x10;
        } else {
            wk->pos_x = wk->pos_x - 0x10;
        }
    }
    if ((s8) wk->frm_flags < 0) {
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            pl_to_sit(wk);
            return;
        case 1:
            wk->step += 1;
            wk->step += 1;
            wk->hit_flag = 0;
            wk->vel_x = 0x90000;
            wk->acc_x = 0;
            pl_char_set(wk, ANIM_KIND_SP, 0x27);
            return;
        default:
            wk->step += 1;
            wk->hit_flag = 0;
            wk->vel_x = 0xA0000;
            wk->acc_x = -0x8000;
            pl_char_set(wk, ANIM_KIND_SP, 0x28);
            break;
        }
    }
}

void pl06_sp49();
void pl06_sp49(PLW *wk) {
    pl_char_move(wk);
    if (wk->vel_x > 0) {
        pl_rate_dir_x(wk);
    } else {
        pl_rate_clr_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

void pl06_sp4a();
void pl06_sp4a(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_3C0[0] = 8;
        pshl06_set(wk);
    }
}

void pl06_sp4b();
void pl06_sp4b(PLW *wk) {

    pl_rate_dir_x(wk);
    if (wk->hit_flag != 0) {
        wk->step = wk->step + 1;
        goto block_8;
    }
    if (((u8) wk->wall_edge - wk->dir) == 1) {
        wk->step = wk->step + 1;
        goto block_8;
    }
    if ((u8) wk->unk_19B[0] != 0) {
        wk->step = wk->step + 1;
        goto block_8;
    }
    wk->unk_3C0[0] -= 1;
    if (wk->unk_3C0[0] == 0) {
        wk->step = wk->step + 1;
block_8:;
    }
}

void pl06_sp4c();
void pl06_sp4c(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x10;
        } else {
            wk->pos_x = wk->pos_x - 0x10;
        }
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

extern void (*pl06_sp5_tbl__697[])();
void pl06_sp5();
void pl06_sp5(PLW *wk) {
    pl06_sp5_tbl__697[wk->step]();
}

void pl06_sp50(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 3);
}

void pl06_sp51();
void pl06_sp51(PLW *wk) {
    if ((s8) wk->frm_flags >= 0) {
        pl_char_move(wk);
        return;
    }
    if (catch_check(wk, wk->strength + 0x55) == 1) {
        super_add(wk, 4);
        ok_catch(wk);
        pl_catch_sd(wk);
        wk->step = 3;
        pl_char_set(wk, ANIM_KIND_SP, 7);
        catch_hosei0(wk);
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 4);
}

void pl06_sp53(PLW *wk);
void pl06_sp53(PLW *wk) {
    PLW *temp_s0;
    int temp_a2;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    catch_hosei0(wk);
    if (wk->frm_03 < 0) {
        wk->frm_03 = 0;
        catch_dm_calc(wk, wk->strength + 0x61);
        CpSnd_cm_vo_Req(wk, 0x32);
        pl_down3_sd(wk);
        ef_sp_gr_hit_set(wk, -0x50, 0);
        temp_s0->vel_x = 0x40000;
        temp_s0->acc_x = -0x6000;
        temp_s0->vel_y = 0x20000;
        temp_s0->acc_y = -0xC000;
        rate_x_dir(temp_s0);
    }
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->vel_x = 0x20000;
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk, 0x20000, temp_a2);
    }
}

void pl06_sp54();
void pl06_sp54(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    pl_rate_add(wk);
    pl_rate_add(temp_s1);
    if ((temp_s1->vel_y < 0) && (land_pos_ck((s32) temp_s1) == 1)) {
        pl_rate_clr(temp_s1);
    }
    if ((wk->vel_y < 0) && ((wk->ground_y + 8) >= wk->pos_y)) {
        wk->step += 1;
        land_pos_set(wk);
        wk->pos_y += 8;
        pl_char_set(wk, ANIM_KIND_SP, 0x2D);
        catch_dm_calc(wk, wk->strength + 0x89);
        pl_down4_sd(wk);
        ef_sp_gr_hit_set(wk, -0x50, 0);
    }
}

void pl06_sp55();
void pl06_sp55(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        temp_s1->unk_1D4[0] = 1;
        wk->frm_03 = 0;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x50;
        } else {
            wk->pos_x = wk->pos_x - 0x50;
        }
        wk->vel_x = 0x20000;
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
        catch_out(wk, wk->strength + 0x55);
    }
}

void pl06_sp56();
void pl06_sp56(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl06_sp6_tbl__753[])();
void pl06_sp6();
void pl06_sp6(PLW *wk) {
    pl06_sp6_tbl__753[wk->step]();
}

void pl06_sp60();
void pl06_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->strength = 2;
    wk->timer2 = (s16) (Rnd() & 3);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x1D);
    CpSnd_pl_vo_Req(wk, 0x1B);
}

void pl06_sp61();
void pl06_sp61(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x47, 0x42);
    }
}

void pl06_sp62();
void pl06_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 3);
    }
}

s32 catch_check(PLW *, M2C_UNK);
void pl06_sp63();
void pl06_sp63(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        if (catch_check(wk, 0x46) == 1) {
            ok_catch(wk);
            pl_catch_sd(wk);
            wk->step = 5;
            pl_char_set(wk, ANIM_KIND_SP, 0x1E);
            catch_hosei0(wk);
            return;
        }
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 4);
    }
}

void pl06_sp65(PLW *wk);
void pl06_sp65(PLW *wk) {
    s16 temp_v1;
    s32 temp_a2;

    pl_char_move(wk);
    catch_hosei0(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        catch_dm_calc(wk, 0x47);
        temp_v1 = wk->timer2;
        switch (temp_v1) {
        case 0:
            CpSnd_pl_vo_Req(wk, 0x1E);
            break;
        case 1:
            CpSnd_pl_vo_Req(wk, 0x1F);
            break;
        default:
            CpSnd_pl_vo_Req(wk, 0x21);
            break;
        }
        pl_down3_sd(wk);
        ef_sp_gr_hit_set(wk, -0x50, 0);
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->air_flag = 1;
        wk->vel_x = 0x10000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x4000;
        rate_x_dir(wk, 1, temp_a2);
    }
}

void pl06_sp66(PLW *wk);
void pl06_sp66(PLW *wk) {
    s16 temp_a0;

    pl_rate_add();
    catch_hosei0(wk);
    if (wk->frm_02 == 0) {
        pl_char_move(wk);
    }
    if (wk->frm_03 != 0) {
        wk->frm_02 = 0;
    }
    if ((land_pos_ck((s32) wk) == 1) && (wk->step += 1, wk->air_flag = 0, land_pos_set(wk), catch_dm_calc(wk, 0x7D), pl_down3_sd(wk), ef_sp_gr_hit_set(wk, -0x50, 0), temp_a0 = wk->timer2, (temp_a0 != 1))) {
        switch (temp_a0) {
        case 0: CpSnd_pl_vo_Req(wk, 0x19); break;
        default: CpSnd_pl_vo_Req(wk, 0x22); break;
        }
    }
}

void pl06_sp67();
void pl06_sp67(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a2;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    catch_hosei0(wk);
    if (wk->frm_03 == 4) {
        wk->frm_03 = 0;
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->air_flag = 1;
        wk->vel_x = 0x20000;
        wk->acc_x = 0;
        wk->vel_y = 0xC0000;
        wk->acc_y = -0xC000;
        rate_x_dir(wk);
        temp_s0->vel_x = 0x40000;
        temp_s0->acc_x = -0x6000;
        temp_s0->vel_y = 0x20000;
        temp_s0->acc_y = -0xC000;
        if (wk->dir != 0) {
            temp_s0->vel_x = -temp_s0->vel_x;
            temp_s0->acc_x = -temp_s0->acc_x;
        }
    }
}

void pl06_sp68();
void pl06_sp68(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;

    temp_s0 = wk->opp;
    pl_rate_add();
    pl_rate_add(temp_s0);
    pl_char_move(wk);
    if (temp_s0->pos_y < (temp_s0->ground_y + 0x28)) {
        pl_rate_clr(temp_s0);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->pos_y += 8;
        pl_char_set(wk, ANIM_KIND_SP, 0x2D);
        catch_dm_calc(wk, 0x48);
        temp_v1 = wk->timer2;
        switch (temp_v1) {                          /* irregular */
        case 0:
            CpSnd_pl_vo_Req(wk, 0x1A);
            break;
        case 1:
            CpSnd_pl_vo_Req(wk, 0x20);
            break;
        }
        pl_kick1_sd(temp_s0);
        pl_down4_sd(wk);
        ef_sp_gr_hit_set(wk, -0x40, 0);
    }
}

void pl06_sp69();
void pl06_sp69(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        temp_s1->unk_1D4[0] = 1;
        catch_out(wk, 0x46);
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - 0x50;
        } else {
            wk->pos_x = wk->pos_x + 0x50;
        }
        wk->vel_x = -0x20000;
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x8000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl06_sp6a();
void pl06_sp6a(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        pl_to_normal(wk);
    }
}

extern void (*pl06_sp7_tbl__851[2])();
void pl06_sp7();
void pl06_sp7(PLW *wk) {
    pl06_sp7_tbl__851[wk->step]();
}

void pl06_sp70(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x1F);
}

extern void (*pl06_nage_tbl__864[2])();
void pl06_nage();
void pl06_nage(PLW *wk) {
    pl06_nage_tbl__864[wk->step](wk);
    catch_hosei0(wk);
}

void pl06_nage_int();
void pl06_nage_int(PLW *wk) {
    wk->step += 1;
    wk->unk_3C0[1] = 0;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        wk->opp_dir ^= 1;
        wk->unk_020 = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0);
        return;
    }
    wk->unk_020 = 1;
    pl_char_set(wk, ANIM_KIND_SP, 1);
    wk->wait_timer = 0xB4;
    wk->timer = 0;
    wk->timer2 = 0;
}

extern void (*pl06_nage_mov_tbl__876[2])(PLW *, void *);
void pl06_nage_mov(PLW *wk);
void pl06_nage_mov(PLW *wk) {
    pl06_nage_mov_tbl__876[wk->unk_020](wk, wk->unk_3C0);
}
