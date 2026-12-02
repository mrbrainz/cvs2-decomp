#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void pl2d_sp082(PLW *wk);
void pl2d_sp09_land_set();
void pl2d_special();
void pl2d_sp0e();
void pl2d_win0();
extern void (*pl2d_sp00_tbl__534[])();
void pl2d_sp00();
void pl2d_sp0d();
void em2d_special();

M2C_UNK pls2d_set(PLW *, M2C_UNK);
void pl2d_init(PLW *wk);
void pl2d_init(PLW *wk) {
    u8 *p = wk->unk_3C0;

    if (wk->is_cpu != 0) {
        wk->em_level = 0x1F;
    }
    p[1] = 0;
    efct2d_set(wk);
    pls2d_set(wk, 0);
}

extern void (*pl2d_win_tbl__44[])();
void pl2d_win();
void pl2d_win(PLW *wk) {
    pl2d_win_tbl__44[wk->step]();
}

void pl2d_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl2d_win1();
void pl2d_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2d_win2();
void pl2d_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, wk->dir + 0x2C);
    wk->dir = 0;
}

void pl2d_win3();
void pl2d_win3(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->wait_timer = 0x3C;
        if (Rnd() & 1) {
            CpSnd_pl_vo_Req(wk, 0x13);
        } else {
            CpSnd_pl_vo_Req(wk, 0x12);
        }
    }
    pl_char_move(wk);
}

void pl2d_win4();
void pl2d_win4(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2d_win5();
void pl2d_win5(PLW *wk) {
    score_wait_wait(wk);
    pl_char_move(wk);
}

extern void (*pl2d_appear_tbl__82[2])();
void pl2d_appear();
void pl2d_appear(PLW *wk) {
    pl2d_appear_tbl__82[wk->step]();
}

void pl2d_appear0();
void pl2d_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    if (wk->is_cpu != 0) {
        pl_char_set(wk, ANIM_KIND_SYS, wk->slot + 0x52);
        pls2d_set(wk, 3);
    } else {
        pl_char_set(wk, ANIM_KIND_SYS, wk->slot + 0x50);
    }
    if (wk->slot == 0) {
        wk->dir ^= 1;
    }
}

void pl2d_appear1();
void pl2d_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            wk->unk_1B4[0] = 0;
            wk->dir = (s8) wk->opp_dir;
            pl_char_set(wk, ANIM_KIND_SYS, 0);
            return;
        }
        pl_char_move(wk);
        if (wk->frm_03 != 0) {
            wk->frm_03 = 0;
            wk->dir = (s8) wk->opp_dir;
        }
    }
}

extern void (*pl2d_jatck_tbl__113[2])();
extern void (*pl2d_nk_tbl__110[2])();
extern void (*pl2d_np_tbl__109[])();
extern void (*pl2d_sk_tbl__112[2])();
extern void (*pl2d_sp_tbl__111[2])();
void pl2d_atck(PLW *wk);
void pl2d_atck(PLW *wk) {
    u8 temp_a1;

    temp_a1 = (u8) wk->unk_1F8[0];
    if (temp_a1 == 0) {
        wk->crouch = 0;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl2d_np_tbl__109[wk->step](wk);
            return;
        }
        pl2d_nk_tbl__110[wk->step](wk);
    } else if (temp_a1 == 1) {
        wk->crouch = 1;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl2d_sp_tbl__111[wk->step](wk);
            return;
        }
        pl2d_sk_tbl__112[wk->step](wk);
    } else if (temp_a1 == 2) {
        pl2d_jatck_tbl__113[wk->step](wk);
    }
}

void pl2d_nml_p00(void *arg0, s32 arg1);
void pl2d_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0x20000;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = 0;
            rate_x_dir((s32) arg0, var_a1, 2);
            var_a1 = 0x1E;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
                var_a1 = 2;
                ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 3;
            } else {
                var_a1 = 3;
            }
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

void pl2d_nml_p02();
void pl2d_nml_p02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_02 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl2d_nml_p03(PLW *wk);
void pl2d_nml_p03(PLW *wk) {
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
                wk->step = 1;
                wk->hit_flag = 0;
                pl_char_set(wk, ANIM_KIND_NML, 0x20);
                return;
            }
        }
        return;
    }
}

void pl2d_nml_k00();
void pl2d_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x32) {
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

void pl2d_sit_p00();
void pl2d_sit_p00(PLW *wk) {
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

void pl2d_sit_k00();
void pl2d_sit_k00(PLW *wk) {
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

void pl2d_jatck01();
void pl2d_jatck00(PLW *wk);
void pl2d_jatck00(PLW *wk) {
    wk->step++;
    wk->vel_y = -0x4C000;
    if (wk->dir != 0) {
        wk->vel_x = 0x40000;
    } else {
        wk->vel_x = -0x40000;
    }
    wk->acc_x = 0;
    wk->acc_y = 0;
    pl2d_jatck01();
}

void pl2d_jatck01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        pl_rate_add(wk);
    }
    if (land_pos_ck((s32) wk) == 1) {
        pl_land_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl2d_jatck_set(PLW *wk);
void pl2d_jatck_set(PLW *wk) {
    u8 temp_t0;

    wk->step = 3;
    temp_t0 = wk->strength;
    if ((temp_t0 == 1) && ((u8) wk->is_kick != 0) && (wk->unk_022 == 1) && (wk->lever_act & 2) && ((wk->ground_y + 0x40) < wk->pos_y)) {
        wk->unk_1F8[0] = 2;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 0;
        pl_char_set(wk, ANIM_KIND_NML, 0x1F);
        return;
    }
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            switch (temp_t0) {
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
            switch (temp_t0) {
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
        switch (temp_t0) {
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
        switch (temp_t0) {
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

static s32 cmd_ashura_b_ck_0025A000(s32 arg0);
static s32 cmd_ashura_bf_ck_0025A0C0(s32 arg0);
static s32 cmd_ashura_f_ck_00259E80(s32 arg0);
static s32 cmd_ashura_ff_ck_00259F40(s32 arg0);
static s32 cmd_f_hadou_ck_0025A210(s32 arg0);
s32 cmd_gc2d_ck();
static s32 cmd_hadou_ck_0025A2B0(s32 arg0);
static s32 cmd_kaireki_ck(s32 arg0);
s32 cmd_provoke_ck_0025A5A0(s32);
static s32 cmd_reppa_ck_00259DE0(s32 arg0);
static s32 cmd_senpu_ck_0025A3A0(s32 arg0);
static s32 cmd_sp_hadou_ck_00259D30(s32 arg0);
s32 cmd_sp_zanku_ck_00259C80(s32);
static s32 cmd_syoryu_ck_0025A180(s32 arg0);
static s32 cmd_syungoku_ck_00259BE0(s32 arg0);
static s32 cmd_utusemi_d_ck(s32 arg0);
static s32 cmd_utusemi_u_ck(s32 arg0);
void pl2d_special_ck();
void pl2d_special_ck(s32 arg0) {
    if ((cmd_syungoku_ck_00259BE0(arg0) == 0) && (cmd_kaireki_ck(arg0) == 0) && (cmd_sp_zanku_ck_00259C80(arg0) == 0) && (cmd_sp_hadou_ck_00259D30(arg0) == 0) && (cmd_reppa_ck_00259DE0(arg0) == 0) && (cmd_ashura_f_ck_00259E80(arg0) == 0) && (cmd_ashura_ff_ck_00259F40(arg0) == 0) && (cmd_ashura_b_ck_0025A000(arg0) == 0) && (cmd_ashura_bf_ck_0025A0C0(arg0) == 0) && (cmd_syoryu_ck_0025A180(arg0) == 0) && (cmd_f_hadou_ck_0025A210(arg0) == 0) && (cmd_hadou_ck_0025A2B0(arg0) == 0) && (cmd_senpu_ck_0025A3A0(arg0) == 0) && (cmd_utusemi_u_ck(arg0) == 0) && (cmd_utusemi_d_ck(arg0) == 0) && (cmd_provoke_ck_0025A5A0(arg0) == 0)) {
        cmd_gc2d_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc2d_ck(s32 arg0) {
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

static s32 cmd_kaireki_ck(s32 arg0) {
    s32 uninit_v0;
    u8 temp_a1;

    if (cmd_6321463214k_check(arg0, arg0 + 0x320) == 1) {
        if (super3_ck(arg0) == 1) {
            if (super_ok_ck((PLW *) arg0) == 1) {
                pl_super_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 0xC;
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

static s32 cmd_syungoku_ck_00259BE0(s32 arg0) {
    s32 uninit_v0;
    u8 temp_a1;

    if (btn_aa6cd_check(arg0, arg0 + 0x318) == 1) {
        if (super3_ck(arg0) == 1) {
            if (pl_btn_ck((PLW *) arg0) == 1) {
                pl_super_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 0xB;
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

s32 cmd_sp_zanku_ck_00259C80(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x308);
    if (cmd_236236p_check((PLW *) arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (super_ok_ck2(arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_632163214p_check(PLW *, s8 *);
static s32 cmd_sp_hadou_ck_00259D30(s32 arg0) {
    s32 input_result;
    s8 *temp_s1;

    temp_s1 = (void *) ((s32)arg0 + 0x2E8);
    input_result = cmd_632163214p_check((PLW *)arg0, temp_s1);
    if (input_result == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ok_ck((PLW *) arg0) == 1)) {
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

s32 cmd_23623p_check(PLW *, s8 *);
static s32 cmd_reppa_ck_00259DE0(s32 arg0) {
    s32 input_result;
    s8 *temp_s0;

    temp_s0 = (void *) ((s32)arg0 + 0x2F8);
    input_result = cmd_23623p_check((PLW *)arg0, temp_s0);
    if (input_result == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_ashura_f_ck_00259E80(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x300);
    if (cmd_623p_check((PLW *)arg0, temp_s0) == 1) {
        if (cmd_PP_check((PLW *)arg0) != 1) {
            return 0;
        }
        if (pl_sp_ok_ck((PLW *)arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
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

static s32 cmd_ashura_ff_ck_00259F40(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x340;
    if (cmd_623k_check(arg0, temp_s0) == 1) {
        if (cmd_KK_check(arg0) == 1) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            ((PLW *)arg0)->dir = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((PLW *)arg0)->dir;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_kick(arg0, temp_s0);
            M2C_FIELD(arg0, s8 *, 0x1F9) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }

    }
    return 0;
}

static s32 cmd_ashura_b_ck_0025A000(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x338;
    if (cmd_421p_check(arg0, temp_s1) == 1) {
        if (cmd_PP_check(arg0) == 1) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            ((PLW *)arg0)->dir = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((s8) ((PLW *)arg0)->dir ^ 1);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_punch(arg0, temp_s1);
            M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }

    }
    return 0;
}

static s32 cmd_ashura_bf_ck_0025A0C0(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x348;
    if (cmd_421k_check(arg0, temp_s1) == 1) {
        if (cmd_KK_check(arg0) == 1) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            ((PLW *)arg0)->dir = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((s8) ((PLW *)arg0)->dir ^ 1);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_kick(arg0, temp_s1);
            M2C_FIELD(arg0, s8 *, 0x1F9) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }

    }
    return 0;
}

static s32 cmd_syoryu_ck_0025A180(s32 arg0) {
    s32 temp_s0 = (s32) (PLW *) arg0 + 0x2C0;

    if (cmd_623p_check(((PLW *) arg0), temp_s0) == 1) {
        if (pl_sp_ok_ck(((PLW *) arg0)) == 1) {
            pl_special_set(((PLW *) arg0));
            M2C_FIELD(((PLW *) arg0), s16 *, 0x200) = 0;
            M2C_FIELD(((PLW *) arg0), u8 *, 0xA4) = (u8) M2C_FIELD(((PLW *) arg0), u8 *, 0x1B6);
            M2C_FIELD(((PLW *) arg0), s8 *, 0x1AF) = 1;
            pl_sp_punch(((PLW *) arg0), temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_f_hadou_ck_0025A210(s32 arg0) {
    s32 uninit_v0;
    s32 temp_s0;

    temp_s0 = arg0 + 0x310;
    uninit_v0 = cmd_63214p_check(arg0, temp_s0);
    if (uninit_v0 == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 10;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_hadou_ck_0025A2B0(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x2C8;
    if (cmd_236p_check(arg0, temp_s1) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
                if (pl_sp_ok_ck(arg0) == 1) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 1;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    pl_sp_punch(arg0, temp_s1);
                    return 1;
                }
                goto block_8;
            }
            if (pl_sp_ok_ck2(arg0) == 1) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 4;
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                pl_sp_punch(arg0, temp_s1);
                return 1;
            }
            goto block_8;
        }
    }
block_8:
    return 0;
}

static s32 cmd_senpu_ck_0025A3A0(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x2D0;
    if (cmd_214k_check(arg0, temp_s1) == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            if (pl_sp_ok_ck(arg0) == 1) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 2;
                M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                pl_sp_kick(arg0, temp_s1);
                return 1;
            }
        } else if (pl_sp_ok_ck2(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_utusemi_u_ck(s32 arg0) {
    if (cmd_22p_check(arg0, arg0 + 0x328) == 1) {
        if ((cmd_PPP_check(arg0) == 1) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xD;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_utusemi_d_ck(s32 arg0) {
    if (cmd_22k_check(arg0, arg0 + 0x330) == 1) {
        if ((cmd_KKK_check(arg0) == 1) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xE;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_0025A5A0(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0x12;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em2d_special_ck(PLW *wk);
s32 em2d_special_ck(PLW *wk) {
    switch ((u16)wk->sp_id) {
    case SP_SGK_ASHURA_SENKU:
    case 15:
    case 16:
    case 17:
        wk->unk_022 = wk->dir ^ wk->unk_49C[5];
        if (wk->strength == 0) {
            wk->unk_1F8[1] = 1;
        } else {
            wk->unk_1F8[1] = 0;
        }
        wk->atck_flag = 0;
        return 1;
    case SP_SGK_TENMA_SHURETTOU_U:
    case SP_SGK_TENMA_SHURETTOU_D:
    case SP_SGK_PROVOKE:
        wk->atck_flag = 0;
    case SP_SGK_GOUSHOURYUKEN:
    case SP_SGK_TATSUMAKI:
        return 1;
    case SP_SGK_GOUHADOUKEN:
    case SP_SGK_SHAKUNETSU_HADOUKEN:
        if (wk->shell_cnt != 0) goto ret0;
        return 1;
    case SP_SGK_ZANKU_HADOUKEN:
        if (wk->shell_cnt != 0) goto ret0;
        if (wk->air_flag == 0) goto ret0;
        return 1;
    case SP_SGK_TATSUMAKI_AIR:
        if (wk->air_flag == 0) goto ret0;
        return 1;
    case SP_SGK_MESSATSU_GOUHADOU:
        if (wk->shell_cnt != 0) goto ret0;
        return em_super_ck(wk);
    case SP_SGK_MESSATSU_GOUSHOURYU:
        return em_super_ck(wk);
    case SP_SGK_TENMA_GOUZANKU:
        if (wk->shell_cnt != 0) goto ret0;
        if (wk->air_flag == 0) goto ret0;
        return em_super_ck(wk);
    case SP_SGK_SHUNGOKUSATSU:
        wk->atck_flag = 0;
    case SP_SGK_MISOGI:
        return em_super3_ck(wk);
    }
ret0:
    return 0;
}

void em2d_special(PLW *wk) {
    pl2d_special(wk);
}

extern void (*pl2d_sp_tbl__529[])();
void pl2d_special(PLW *wk) {
    pl2d_sp_tbl__529[(u16) wk->sp_id]();
}

void pl2d_sp00(PLW *wk) {
    pl2d_sp00_tbl__534[wk->step]();
}

void pl2d_sp000();
void pl2d_sp000(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x40000;
        wk->vel_y = 0x50000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x60000;
        wk->vel_y = 0x70000;
        goto block_9;
    case 2:
        wk->vel_x = 0x80000;
        wk->vel_y = 0x90000;
        goto block_9;
    }
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

M2C_UNK ef_jmp_set(PLW *);
M2C_UNK pl_jump_sd();
void pl2d_sp001();
void pl2d_sp001(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

M2C_UNK pl_jump_sub();
void pl2d_sp002();
void pl2d_sp002(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2d_sp003();
void pl2d_sp003(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
    }
    pl_char_move(wk);
}

extern void (*pl2d_sp01_tbl__565[])();
void pl2d_sp01();
void pl2d_sp01(PLW *wk) {
    pl2d_sp01_tbl__565[wk->step]();
}

void pl2d_sp010();
void pl2d_sp010(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

M2C_UNK pshl2d_set(PLW *, M2C_UNK);
void pl2d_sp011();
void pl2d_sp011(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl2d_set(wk, 0);
        wk->shell_cnt += 1;
    }
}

extern void (*pl2d_sp02_tbl__580[])();
void pl2d_sp02();
void pl2d_sp02(PLW *wk) {
    pl2d_sp02_tbl__580[wk->step]();
}

void pl2d_sp020();
void pl2d_sp020(PLW *wk) {
    u8 temp_a0;

    wk->step += 1;
    wk->air_flag = 1;
    wk->unk_196[2] = 1;
    ef_jmp_set(wk);
    wk->timer2 = 8;
    wk->vel_y = 0x2EC00;
    wk->acc_y = -0x6000;
    wk->acc_x = 0;
    temp_a0 = wk->strength;
    switch (temp_a0) {                              /* irregular */
    case 0:
        wk->vel_x = 0x28000;
        wk->timer = 0;
        break;
    case 1:
        wk->vel_x = 0x32000;
        wk->timer = 2;
        break;
    case 2:
        wk->vel_x = 0x3C000;
        wk->timer = 3;
        break;
    }
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 9);
}

void pl2d_sp021();
void pl2d_sp021(PLW *wk) {
    s16 temp_v0;

    pl_rate_add_x();
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
    temp_v0 = wk->timer2 - 1;
    wk->timer2 = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xA);
        return;
    }
    pl_char_move(wk);
}

void pl2d_sp022();
void pl2d_sp022(PLW *wk) {
    s16 temp_v0;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 < 0) {
            wk->step += 1;
            wk->vel_y = -0x2000;
            wk->acc_y = -0x6000;
            pl_char_set(wk, ANIM_KIND_SP, 0xD);
            return;
        }
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
}

void pl2d_sp023();
void pl2d_sp023(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl2d_sp03_tbl__615[])();
void pl2d_sp03();
void pl2d_sp03(PLW *wk) {
    pl2d_sp03_tbl__615[wk->step]();
}

void pl2d_sp030(PLW *wk);
void pl2d_sp030(PLW *wk) {
    s32 temp_v0;
    s32 var_a2;
    u8 temp_v1;

    wk->step += 1;
    wk->unk_196[2] = 1;
    var_a2 = 0;
    if ((wk->vel_y >= 0) && ((wk->pos_y - wk->ground_y) > 0x28)) {
        wk->acc_y = -0x2000;
    }
    if (wk->vel_y >= 0) {
        temp_v1 = wk->strength;
        switch (temp_v1) {
        case 0:
            var_a2 = 0x10000;
            break;
        case 1:
            var_a2 = 0x18000;
            break;
        case 2:
            var_a2 = 0x20000;
            break;
        }
    }
    temp_v0 = wk->vel_x;
    if (temp_v0 == 0) {
        if (wk->dir == 0) {
            var_a2 = -var_a2;
            goto block_16;
        }
    } else if (temp_v0 < 0) {
        var_a2 = -var_a2;
block_16:;
    }
    wk->vel_x += var_a2;
    wk->acc_x = 0;
    super_add(wk, 4);
    wk->timer = 2;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
}

void pl2d_sp03_e();
void pl2d_sp031();
void pl2d_sp031(PLW *wk) {
    s16 temp_v0;

    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        pl2d_sp03_e(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0xD);
            return;
        }
        goto block_6;
    }
block_6:
    pl_char_move(wk);
}

void pl2d_sp03_e();
void pl2d_sp032();
void pl2d_sp032(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        pl2d_sp03_e(wk);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->acc_y = -0x5000;
        pl_char_set(wk, ANIM_KIND_SYS, 0x33);
        return;
    }
    pl_char_move(wk);
}

void pl2d_sp03_e();
void pl2d_sp033();
void pl2d_sp033(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl2d_sp03_e(wk);
        return;
    }
    pl_char_move(wk);
}

void pl2d_sp03_e();
void pl2d_sp03_e(PLW *wk) {
    wk->step = 4;
    land_pos_set(wk);
    ef_gr_set(wk, 0, 0);
    wk->air_flag = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x11);
}

extern void (*pl2d_sp04_tbl__671[])();
void pl2d_sp04();
void pl2d_sp04(PLW *wk) {
    pl2d_sp04_tbl__671[wk->step]();
}

void pl2d_sp040();
void pl2d_sp040(PLW *wk) {
    wk->step += 1;
    wk->acc_x = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
}

void pl2d_sp4_land_set();
void pl2d_sp041();
void pl2d_sp041(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        pl2d_sp4_land_set(wk);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        CpSnd_pl_vo_Req(wk, 8);
        CpSnd_pl_vo_Req(wk, 0x28);
        pshl2d_set(wk, 1);
        wk->shell_cnt += 1;
    }
    if (wk->frm_03 == 1) {
        wk->step += 1;
        pshl2d_set(wk, 1);
        wk->shell_cnt += 1;
    }
}

void pl2d_sp4_land_set();
void pl2d_sp042();
void pl2d_sp042(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        pl2d_sp4_land_set(wk);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0x33);
        return;
    }
    pl_char_move(wk);
}

void pl2d_sp4_land_set();
void pl2d_sp043();
void pl2d_sp043(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        pl2d_sp4_land_set(wk);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_to_sit(PLW *);
void pl2d_sp4_land_set();
void pl2d_sp4_land_set(PLW *wk) {
    land_pos_set(wk);
    ef_gr_set(wk, 0, 0);
    wk->air_flag = 0;
    wk->atck_flag = 0;
    pl_to_sit(wk);
}

extern void (*pl2d_sp05_tbl__712[])();
void pl2d_sp05();
void pl2d_sp05(PLW *wk) {
    pl2d_sp05_tbl__712[wk->step]();
}

M2C_UNK combo_calc();
void pl2d_sp050();
void pl2d_sp050(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x18);
}

void pl2d_sp051();
void pl2d_sp051(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->wait_timer = 0x32;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x1E, 0x30);
    }
    pl_char_move(wk);
}

void pl2d_sp052();
void pl2d_sp052(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
        return;
    }
    pl_char_move(wk);
}

void pl2d_sp053();
void pl2d_sp053(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pshl2d_set(wk, (wk->strength + 5) & 0xFF);
        wk->shell_cnt += 1;
    }
}

extern void (*pl2d_sp06_tbl__743[])();
void pl2d_sp06();
void pl2d_sp06(PLW *wk) {
    pl2d_sp06_tbl__743[wk->step]();
}

void pl2d_sp060();
void pl2d_sp060(PLW *wk) {
    s8 temp_a3;

    temp_a3 = wk->step + 1;
    wk->step = temp_a3;
    wk->vel_x = 0x60000;
    wk->vel_y = 0x70000;
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x2F);
}

void pl2d_sp061();
void pl2d_sp061(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl2d_sp062();
void pl2d_sp062(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2d_sp063();
void pl2d_sp063(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x30);
    }
    pl_char_move(wk);
}

extern void (*pl2d_sp07_tbl__770[])();
void pl2d_sp07();
void pl2d_sp07(PLW *wk) {
    pl2d_sp07_tbl__770[wk->step]();
}

void pl2d_sp070();
void pl2d_sp070(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->unk_022 = 1;
    wk->vel_x = 0x80000;
    wk->acc_x = -0x8000;
    rate_x_dir(wk);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1C);
}

void pl2d_sp071();
void pl2d_sp071(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xF, 0x36);
    }
    pl_char_move(wk);
}

extern s32 pl2d_sp072_tbl__785[];
void pl2d_sp072(PLW *wk);
void pl2d_sp072(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 < 0) {
        wk->step += 1;
        wk->acc_x = -0x8000;
        wk->acc_y = -0x6000;
        wk->vel_x = pl2d_sp072_tbl__785[wk->strength * 2];
        wk->vel_y = pl2d_sp072_tbl__785[wk->strength * 2 + 1];
        rate_x_dir(wk);
        wk->jump_type = 1;
        pl_jump_sd(wk);
        wk->jump_type = 0;
        ef_jmp_set(wk);
        return;
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->vel_x = 0x80000;
        wk->acc_x = -0x8000;
        rate_x_dir(wk);
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    }
    if (wk->frm_03 == 0) {
        if ((u8) wk->unk_1A3[1] != 0) {
            wk->unk_1A3[1] = 0;
            super_time_set(wk);
        }
        pl_rate_add_x(wk);
        if (wk->vel_x == 0) {
            wk->vel_x = 0;
            wk->acc_x = 0;
        }
    }
}

void pl2d_sp073();
void pl2d_sp073(PLW *wk) {
    if (wk->vel_x == 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
    } else if (wk->frm_03 == 0) {
        if (wk->air_flag == 0) {
            wk->air_flag = 1;
            ef_jmp_set(wk);
        }
        pl_rate_add_y(wk);
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
}

M2C_UNK pl_rate_add_y();
void pl2d_sp074();
void pl2d_sp074(PLW *wk) {
    pl_rate_add_y();
    if (wk->vel_y < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2d_sp075();
void pl2d_sp075(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1F);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl2d_sp08_tbl__828[])();
void pl2d_sp08();
void pl2d_sp08(PLW *wk) {
    pl2d_sp08_tbl__828[wk->step]();
}

void pl2d_sp080();
void pl2d_sp080(PLW *wk) {

    wk->step += 1;
    wk->unk_240[5] = 1;
    wk->unk_3C0[0] = 1;
    wk->atck_flag = 0;
    if ((u8) wk->is_kick == 0) {
        wk->vel_x = 0xB8000;
    } else {
        wk->vel_x = 0x80000;
    }
    wk->acc_x = -0x3000;
    ef_zanzo_set((s32) wk, 3);
    pl_char_set(wk, ANIM_KIND_SP, 0x22);
}

void pl2d_sp081();
void pl2d_sp081(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl2d_sp082(wk);
        return;
    }
    wk->pos_x += wk->frm_03;
    pl_char_move(wk);
}

M2C_UNK pl_land_sd();
void pl2d_sp082(PLW *wk) {
    s32 temp_a1;
    s8 temp_a0;

    if (wk->unk_022 == 0) {
        wk->pos_fx_x -= wk->vel_x;
    } else {
        wk->pos_fx_x += wk->vel_x;
    }
    wk->vel_x += wk->acc_x;
    wk->dir = (s8) wk->opp_dir;
    temp_a0 = wk->unk_022;
    if (temp_a0 == 0) {
        if ((u8) wk->unk_1DE[2] != 1) {
            goto block_6;
        }
        goto block_9;
    }
block_6:
    if ((temp_a0 == 1) && ((u8) wk->unk_1DE[2] == 2)) {
block_9:
        wk->unk_19B[1] = 1;
        pl_land_sd(wk);
        pl_to_normal(wk);
        return;
    }
    temp_a1 = wk->vel_x;
    if (temp_a1 <= ((((u8) wk->unk_1F8[1]) == 0) ? 0x30000 : 0x24000)) {
        pl_land_sd(wk);
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl2d_sp09_tbl__867[])();
void pl2d_sp09();
void pl2d_sp09(PLW *wk) {
    pl2d_sp09_tbl__867[wk->step]();
}

void pl2d_sp090();
void pl2d_sp090(PLW *wk) {
    wk->step += 1;
    wk->unk_196[1] = 1;
    wk->acc_x = 0;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x23);
}

void pl2d_sp091(PLW *wk);
void pl2d_sp091(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        shl_super_time_set(wk);
    } else if (temp_v1 == 1) {
        if ((u8) wk->unk_1A3[1] == 0) {
            wk->unk_1A3[1] = 1;
            pl_spcom_ef(wk, -0x34, 0x2C);
        }
    }
}

void pl2d_sp092();
void pl2d_sp092(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->wait_timer = 8;
        pshl2d_set(wk, (wk->strength + 8) & 0xFF);
        wk->shell_cnt += 1;
    }
}

void pl2d_sp093();
void pl2d_sp093(PLW *wk) {
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = wk->wait_timer;
    if (temp_v0 != 0) {
        temp_v0_2 = temp_v0 - 1;
        wk->wait_timer = temp_v0_2;
        if ((s16) temp_v0_2 == 0) {
            if (wk->dir == 0) {
                wk->vel_x = 0x10000;
                wk->acc_x = -0x500;
            } else {
                wk->vel_x = -0x10000;
                wk->acc_x = 0x500;
            }
            wk->vel_y = 0x74000;
            wk->acc_y = -0x5000;
        }
        pl_char_move(wk);
        return;
    }
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        pl2d_sp09_land_set(wk);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0x33);
        return;
    }
    pl_char_move(wk);
}

s32 land_pos_ck(PLW *);
M2C_UNK pl_jump_sub();
void pl2d_sp094();
void pl2d_sp094(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck(wk) == 1) {
        pl2d_sp09_land_set(wk);
    }
}

void pl2d_sp09_land_set(PLW *wk) {
    land_pos_set(wk);
    wk->air_flag = 0;
    ef_gr_set(wk, 0, 0);
    pl_to_sit(wk);
}

extern void (*pl2d_sp0a_tbl__922[])();
void pl2d_sp0a();
void pl2d_sp0a(PLW *wk) {
    pl2d_sp0a_tbl__922[wk->step]();
}

void pl2d_sp0a0();
void pl2d_sp0a0(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x25);
}

void pl2d_sp0a1();
void pl2d_sp0a1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x26);
    }
    pl_char_move(wk);
}

void pl2d_sp0a2();
void pl2d_sp0a2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl2d_set(wk, (wk->strength + 2) & 0xFF);
        wk->shell_cnt += 1;
    }
}

extern void (*pl2d_sp0b_tbl__943[])();
void pl2d_sp0b();
void pl2d_sp0b(PLW *wk) {
    pl2d_sp0b_tbl__943[wk->step](wk);
    catch_hosei0(wk);
}

void pl2d_sp0b0();
void pl2d_sp0b0(PLW *wk) {
    wk->step += 1;
    wk->unk_022 = wk->dir;
    wk->atck_flag = 0;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x29);
}

void pl2d_sp0b1();
void pl2d_sp0b1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xD, 0x65);
        wk->vel_x = 0x80000;
        wk->acc_x = 0;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl2d_sp0b2();
void pl2d_sp0b2(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->timer2 = 0x30;
        wk->wait_timer = 4;
        wk->unk_1B4[1] = 1;
    }
    pl_char_move(wk);
}

void pl2d_sp0b3_ng();
void pl2d_sp0b3_ok();
void pl2d_sp0b3();
void pl2d_sp0b3(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;
    s8 temp_a0;

    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        pl2d_sp0b3_ng();
        return;
    }
    temp_v1_2 = wk->wait_timer;
    if (temp_v1_2 == 0) {
        pl_rate_add_x();
        temp_a0 = wk->unk_022;
        if (temp_a0 == 0) {
            if ((u8) wk->wall_edge != 1) {
                goto block_6;
            }
            goto block_8;
        }
block_6:
        if (temp_a0 == 1) {
            if ((u8) wk->wall_edge == 2) {
block_8:
                pl2d_sp0b3_ng(wk);
                return;
            }
            goto block_10;
        }
block_10:
        if (catch_check(wk, 0x53) == 1) {
            pl2d_sp0b3_ok(wk);
            return;
        }
        pl_char_move(wk);
        return;
    }
    wk->wait_timer = temp_v1_2 - 1;
}

M2C_UNK ok_catch(PLW *);
M2C_UNK pl_catch_sd(PLW *);
void pl2d_sp0b3_ok();
void pl2d_sp0b3_ok(PLW *wk) {
    wk->step += 1;
    wk->timer2 = 0x1E;
    pl_char_set(wk, ANIM_KIND_SP, 0x2A);
    ok_catch(wk);
    pl_catch_sd(wk);
}

void pl2d_sp0b3_ng();
void pl2d_sp0b3_ng(PLW *wk) {
    wk->step = 7;
    wk->wait_timer = 8;
    pl_land_sd();
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl2d_sp0b4(PLW *wk) {
    s16 temp_v1;
    PLW *temp_s0;
    s8 temp_a0;

    temp_s0 = wk->opp;
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        temp_a0 = wk->step + 1;
        wk->step = temp_a0;
        wk->timer2 = 0x20;
        wk->timer = 0xC;
        gouki_mp_on();
        pl_char_move(wk);
        CpSnd_pl_vo_Req(temp_s0, 0x17);
    }
}


M2C_UNK catch_out2(PLW *, M2C_UNK);
extern u8 sp0b_cnt_tbl__999[];
extern u8 sp0b_time_tbl__998[];
void pl2d_sp0b5(PLW *wk);
void pl2d_sp0b5(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;
    s16 temp_v1_2;
    s32 temp_s0_2;
    s32 temp_s3;
    u8 *p3c0;

    temp_s0 = wk->opp;
    p3c0 = wk->unk_3C0;
    if (wk->timer2 == 0) {
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 <= 0) {
            wk->step += 1;
            pl_char_move(wk);
            temp_s0->down_flag = 1;
            temp_s3 = (s16) (-0x30 - (Rnd() & 0x1F));
            ef_phit_set(wk, (s32) temp_s3, (s16) ((Rnd() & 0x1F) + 0x20));
            catch_out2(wk, 0x53);
            gouki_mp_off(temp_s0);
            if (temp_s0->vital < 0) {
                wk->dir = 0;
                wk->routine_0 = 1;
                wk->routine_1 = 4;
                wk->routine_2 = 2;
                wk->step = 4;
                wk->wait_timer = 0x3C;
                pl_char_set(wk, ANIM_KIND_SP, wk->opp_dir + 0x32);
                CpSnd_pl_vo_Req(wk, 0x38);
                p3c0[1] = 1;
                pls2d_set(wk, 7);
                return;
            }
            pls2d_set(wk, 8);
            CpSnd_pl_vo_Req(wk, 0x12);
        }
    } else {
        temp_v1_2 = wk->timer - 1;
        wk->timer = temp_v1_2;
        if ((s16) temp_v1_2 == 0) {
            wk->timer2 -= 1;
            wk->timer = (s16) *((s8 *)sp0b_time_tbl__998 + wk->timer2);
            temp_s0_2 = (s16) (-0x30 - (Rnd() & 0x1F));
            ef_phit_set(wk, (s32) temp_s0_2, (s16) ((Rnd() & 0x1F) + 0x20));
            catch_dm_calc(wk, (s16) (*((s8 *)sp0b_cnt_tbl__999 + wk->timer2) + 0x59));
        }
    }
}

void pl2d_sp0b7();
void pl2d_sp0b7(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl2d_sp0c_tbl__1023[2])();
void pl2d_sp0c();
void pl2d_sp0c(PLW *wk) {
    pl2d_sp0c_tbl__1023[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl2d_sp0c0();
void pl2d_sp0c0(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x2C);
}

void pl2d_sp0c1();
void pl2d_sp0c1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        cam_shake_set(1U);
    }
    pl_char_move(wk);
}

void pl2d_sp0d(PLW *wk) {
    pl2d_sp0e(wk);
}

extern void (*pl2d_sp0e_tbl__1045[])();
void pl2d_sp0e(PLW *wk) {
    pl2d_sp0e_tbl__1045[wk->step]();
}

void pl2d_sp0e0();
void pl2d_sp0e0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    if ((u16) wk->sp_id == SP_SGK_TENMA_SHURETTOU_U) {
        pl_char_set(wk, ANIM_KIND_SP, 0x34);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x35);
}

void pl2d_sp0e2(PLW *wk);
void pl2d_sp0e2(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    wk->step += 1;
    if ((u16) wk->sp_id == SP_SGK_TENMA_SHURETTOU_U) {
        pls2d_set(wk, 1);
    } else {
        pls2d_set(wk, 2);
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x36);
    wk->invuln_flag = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->pos_y = wk->ground_y + 0xC0;
    wk->dir = (s8) wk->opp_dir;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - 0x10;
    } else {
        wk->pos_x = wk->pos_x + 0x10;
    }
    wk->dir = (s8) wk->opp_dir;
    wk->air_flag = 1;
    wk->vel_x = 0;
    wk->vel_y = -0x4C000;
    wk->acc_x = 0;
    wk->acc_y = -0x5000;
}


#include "common.h"
#include "plw.h"
void pl2d_sp0e3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        pl_rate_add(wk);
    }
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x37);
    }
}

extern void (*pl2d_sp12_tbl__1075[])();
void pl2d_sp12();
void pl2d_sp12(PLW *wk) {
    pl2d_sp12_tbl__1075[wk->step]();
}

void pl2d_sp120();
void pl2d_sp120(PLW *wk) {
    wk->step += 1;
    wk->invuln_flag = 0;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x3A);
}

void pl2d_sp121();
void pl2d_sp121(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 5, 0x3B);
        wk->timer = 0x32;
    }
}

void pl2d_sp122(PLW *wk);
void pl2d_sp122(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (--wk->timer > 0) {
        return;
    }
    wk->step += 1;
    wk->unk_1A3[1] = 0;
    super_time_set(wk);
    wk->timer2 = 8;
    wk->wait_timer = 4;
    pls2d_set(wk, 6);
    CpSnd_pl_vo_Req(wk, 0x2A);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->pos_y = wk->ground_y + 0xC0;
    wk->dir = (s8) wk->opp_dir;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - 0x10;
    } else {
        wk->pos_x = wk->pos_x + 0x10;
    }
    wk->dir = (s8) wk->opp_dir;
    wk->air_flag = 1;
    wk->vel_x = 0;
    wk->vel_y = -0xE4000;
    wk->acc_x = 0;
    wk->acc_y = -0x5000;
    pl_char_set(wk, ANIM_KIND_SP, 0x38);
}

void pl2d_sp123(PLW *wk);
void pl2d_sp123(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;

    temp_s1 = wk->opp;
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->pos_y = wk->ground_y + 0xC0;
    wk->dir = (s8) wk->opp_dir;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x - 0x10;
    } else {
        wk->pos_x = wk->pos_x + 0x10;
    }
    wk->dir = (s8) wk->opp_dir;
}


void pl2d_sp124(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->timer = 7;
        cam_shake_set(1U);
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
    }
}

void pl2d_sp125();
void pl2d_sp125(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v0;
    if ((s16) temp_v0 == 0) {
        fa_wk_1C->v = 7;
        cam_shake_set(1U);
    }
    pl_char_move(wk);
    wk->step += 1;
    if (wk->hit_flag == 1) {
        CpSnd_pl_vo_Req(wk, 0x2C);
        pls2d_set(wk, 4);
        return;
    }
    pls2d_set(wk, 5);
}

void pl2d_sp126();
void pl2d_sp126(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        if (wk->hit_flag != 1) {
            pl_char_set(wk, ANIM_KIND_SP, 0x3B);
        }
    }
}

extern void (*pl2d_nage_tbl__1138[])();
void pl2d_nage();
void pl2d_nage(PLW *wk) {
    pl2d_nage_tbl__1138[wk->step](wk);
    catch_hosei0(wk);
}

void pl2d_nage0();
void pl2d_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x2D);
        return;
    }
    wk->dir ^= 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x2E);
}

void pl2d_nage1();
void pl2d_nage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x3E);
            return;
        }
        catch_out(wk, 0x3F);
        return;
    }
    pl_char_move(wk);
}

void pl2d_nage2();
void pl2d_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_to_sit();
void pl2d_suki_sit();
void pl2d_suki_sit(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}
