#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl0f_sp0f_e();
void pl0f_sp03_e();
void pl0f_special();
extern void (*pl0f_appear_tbl__68[])();
void pl0f_appear();
void pl0f_win0();
void pl0f_sp0d0();
void pl0f_sp080();
void pl0f_win3();
s32 efct0f_set();
void pl0f_init();
void em0f_special();

void pl0f_init(PLW *wk) {
    efct0f_set();
}

extern void (*pl0f_win_tbl__42[])();
void pl0f_win();
void pl0f_win(PLW *wk) {
    pl0f_win_tbl__42[wk->step]();
}

void pl0f_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl0f_win1();
void pl0f_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038DFA0[];
void pl0f_win2(PLW *wk);
void pl0f_win2(PLW *wk) {
    wk->step += 1;
    switch (Rnd() & 1) { case 0: CpSnd_pl_vo_Req(wk, 0x13); break; default: break; }
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038DFA0 + wk->win_pose) + 0x2C);
}

void pl0f_win3(PLW *wk) {
    score_wait_wait(wk);
}

void pl0f_appear(PLW *wk) {
    pl0f_appear_tbl__68[wk->step]();
}

void pl0f_appear0();
void pl0f_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl0f_appear1();
void pl0f_appear1(PLW *wk) {
    u32 temp_hi;

    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        temp_hi = Rnd() % 3U;
        switch (temp_hi) {                          /* irregular */
        case 0:
            wk->timer = pl_speech(wk, 0);
block_11:
            break;
        case 1:
            wk->timer = pl_speech(wk, 1);
            goto block_11;
        case 2:
            wk->timer = pl_speech(wk, 2);
            goto block_11;
        }
        pl_char_move(wk);
    }
}

void pl0f_appear2();
void pl0f_appear2(PLW *wk) {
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

void pl0f_appear3();
void pl0f_appear3(PLW *wk) {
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

extern void (*pl0f_jatck_tbl__108[2])();
extern void (*pl0f_nk_tbl__105[])();
extern void (*pl0f_np_tbl__104[])();
extern void (*pl0f_sk_tbl__107[2])();
extern void (*pl0f_sp_tbl__106[2])();
void pl0f_atck(PLW *wk);
void pl0f_atck(PLW *wk) {
    u8 temp_a1;

    temp_a1 = (u8) wk->unk_1F8[0];
    if (temp_a1 == 0) {
        wk->crouch = 0;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl0f_np_tbl__104[wk->step](wk);
            return;
        }
        pl0f_nk_tbl__105[wk->step](wk);
    } else if (temp_a1 == 1) {
        wk->crouch = 1;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl0f_sp_tbl__106[wk->step](wk);
            return;
        }
        pl0f_sk_tbl__107[wk->step](wk);
    } else if (temp_a1 == 2) {
        pl0f_jatck_tbl__108[wk->step](wk);
    }
}

void pl0f_nml_p00(void *arg0, s32 arg1);
void pl0f_nml_p00(void *arg0, s32 arg1) {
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

void pl0f_nml_p02();
void pl0f_nml_p02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_02 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl0f_nml_p03(PLW *wk);
void pl0f_nml_p03(PLW *wk) {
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
                pl_char_set(wk, ANIM_KIND_NML, 0x23);
                return;
            }
        }
        return;
    }
}

void pl0f_nml_k00();
void pl0f_nml_k00(PLW *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_a2;

    var_a1 = arg1;
    arg0->step += 1;
    temp_a2 = arg0->strength;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (arg0->target_dist < 0x30) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
        break;
    case 1:
        if (arg0->lever_act & 4) {
            arg0->step = 2;
            arg0->vel_x = 0x36000;
            arg0->vel_y = 0x40000;
            arg0->acc_x = 0;
            arg0->acc_y = -0x6000;
            ef_jmp_set(arg0);
            rate_x_dir(arg0);
            var_a1 = 0x1F;
        } else {
            if (arg0->target_dist < 0x32) {
                var_a1 = 8;
            } else {
                var_a1 = 9;
            }
        }
        break;
    case 2:
        if (arg0->target_dist < 0x34) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl0f_nml_k02();
void pl0f_nml_k02(PLW *wk) {
    if (wk->frm_03 == 1) {
        pl_char_move(wk);
        return;
    }
    wk->air_flag = 1;
    pl_jump_sub();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_NML, 0x20);
        return;
    }
    pl_char_move(wk);
}

void pl0f_sit_p00();
void pl0f_sit_p00(PLW *wk) {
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

void pl0f_sit_k00();
void pl0f_sit_k00(PLW *wk) {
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

void pl0f_jatck01();
void pl0f_jatck00(void *arg0);
void pl0f_jatck00(void *arg0) {
    s32 temp_a1;

    temp_a1 = M2C_FIELD(arg0, s8 *, 7) + 1;
    M2C_FIELD(arg0, s8 *, 7) = temp_a1;
    M2C_FIELD(arg0, s32 *, 0x94) = 0xFFFB4000;
    M2C_FIELD(arg0, s32 *, 0x90) = 0x40000;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0;
    rate_x_dir((s32) arg0, temp_a1);
    pl0f_jatck01(arg0);
}

void pl0f_jatck01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        pl_rate_add(wk);
    }
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        pl_land_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl0f_jatck_set(PLW *wk);
void pl0f_jatck_set(PLW *wk) {
    u8 temp_t0;

    wk->step = 3;
    temp_t0 = wk->strength;
    if ((temp_t0 == 1) && ((u8) wk->is_kick != 0) && (wk->unk_022 == 1) && (wk->lever_act & 2) && ((wk->ground_y + 0x50) < wk->pos_y)) {
        wk->unk_1F8[0] = 2;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 0;
        pl_char_set(wk, ANIM_KIND_NML, 0x21);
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

s32 cmd_gc0f_ck();
static s32 com_ashura0(s32 arg0);
static s32 com_ashura0_n(s32 arg0);
static s32 com_ashura1(s32 arg0);
static s32 com_ashura1_n(s32 arg0);
static s32 com_ex_hadou(s32 arg0);
static s32 com_fire_hadou(s32 arg0);
static s32 com_hadou(s32 arg0);
static s32 com_jp_senpu(s32 arg0);
static s32 com_pleasure(s32 arg0);
s32 com_provoke_001F82A0(s32);
static s32 com_senpu(s32 arg0);
static s32 com_sp_hadou(s32 arg0);
static s32 com_sp_syoryu(s32 arg0);
static s32 com_syoryu(s32 arg0);
void pl0f_special_ck();
void pl0f_special_ck(s32 arg0) {
    if ((com_pleasure(arg0) == 0) && (com_ex_hadou(arg0) == 0) && (com_sp_syoryu(arg0) == 0) && (com_sp_hadou(arg0) == 0) && (com_ashura0(arg0) == 0) && (com_ashura0_n(arg0) == 0) && (com_ashura1(arg0) == 0) && (com_ashura1_n(arg0) == 0) && (com_syoryu(arg0) == 0) && (com_fire_hadou(arg0) == 0) && (com_hadou(arg0) == 0) && (com_jp_senpu(arg0) == 0) && (com_senpu(arg0) == 0) && (com_provoke_001F82A0(arg0) == 0)) {
        cmd_gc0f_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc0f_ck(s32 arg0) {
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

s32 super3_ck(s32);
void pl_com_all_clr();
s32 pl_btn_ck(s32);
s32 btn_aa6cd_check();
static s32 com_pleasure(s32 arg0) {
    u8 temp_a1;

    if (btn_aa6cd_check(arg0, arg0 + 0x2F8) == 1) {
        if ((super3_ck(arg0) == 1) && (pl_btn_ck(arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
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

static s32 com_sp_syoryu(s32 arg0) {
    s32 base;
    s8 *temp_s0;
    s32 v0;

    base = arg0;
    temp_s0 = (s8 *) (arg0 + 0x318);
    v0 = cmd_23623p_check((PLW *) base, temp_s0);
    if (v0 == 1) {
        if ((super_ck((PLW *) base) == 1) && (super_ok_ck((PLW *) base) == 1)) {
            pl_super_set((PLW *) base);
            M2C_FIELD(base, s16 *, 0x200) = 0xB;
            M2C_FIELD(base, u8 *, 0xA4) = (u8) M2C_FIELD(base, u8 *, 0x1B6);
            M2C_FIELD(base, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) base, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_hadou(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) (arg0 + 0x2E0);
    if (cmd_632163214p_check((PLW *) arg0, temp_s1) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 com_ex_hadou(s32 arg0) {
    PLW *wk = (PLW *)arg0;
    if (cmd_632163214k_check(arg0, arg0 + 0x330) == 1) {
        if ((super3_ck(arg0) == 1) && (wk->shell_cnt == 0) && (super_ok_ck(wk) == 1)) {
            pl_super_set(wk);
            wk->sp_id = SP_RY2_METSU_HADOUKEN;
            wk->dir = wk->opp_dir;
            wk->atck_flag = 1;
            pl_com_all_clr(arg0);
            return 1;
        }
    }
    return 0;
}

static s32 com_syoryu(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C0;
    if (cmd_623p_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_ashura0(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x320);
    if (cmd_623p_check((PLW *)arg0, temp_s0) == 1) {
        if (cmd_PP_check((PLW *)arg0) != 1) {
            return 0;
        }
        if (pl_sp_ok_ck((PLW *)arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 12;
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

static s32 com_ashura0_n(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x340;
    if (cmd_623k_check(arg0, temp_s0) == 1) {
        if (cmd_KK_check(arg0) == 1) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xC;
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

static s32 com_ashura1(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x348;
    if (cmd_421p_check(arg0, temp_s1) == 1) {
        if (cmd_PP_check(arg0) == 1) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xC;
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

static s32 com_ashura1_n(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x350;
    if (cmd_421k_check(arg0, temp_s1) == 1) {
        if (cmd_KK_check(arg0) == 1) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xC;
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

static s32 com_fire_hadou(s32 arg0) {
    s32 uninit_v0;
    s32 temp_s0;

    temp_s0 = arg0 + 0x308;
    uninit_v0 = cmd_41236p_check(arg0, temp_s0);
    if (uninit_v0 == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_hadou(s32 arg0) {
    s32 *temp_s0;

    temp_s0 = (s32 *) (arg0 + 0x2C8);
    if (cmd_236p_check((PLW *) arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((void *) arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_jp_senpu(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x338;
    if (cmd_63214k_check(arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, s8 *, 0x157) == 1) && (pl_sp_ok_ck2(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xF;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_senpu(s32 arg0) {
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

s32 cmd_start_check();
s32 com_provoke_001F82A0(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em0f_special_ck(PLW *wk);
s32 em0f_special_ck(PLW *wk) {
    switch ((u16)wk->sp_id) {
    case SP_RY2_ASHURA_SENKU:
    case 16:
    case 17:
    case 18:
        wk->unk_022 = wk->dir ^ wk->unk_49C[5];
        if (wk->strength == 0) {
            wk->unk_1F8[1] = 1;
        } else {
            wk->unk_1F8[1] = 0;
        }
        wk->atck_flag = 0;
        return 1;
    case SP_RY2_PROVOKE:
        wk->atck_flag = 0;
    case SP_RY2_SHOURYUKEN:
    case SP_RY2_TATSUMAKI:
        return 1;
    case SP_RY2_TATSUMAKI_AIR:
        if (Rnd() & 1) {
            wk->sp_id = SP_RY2_AIR_TATSUMAKI;
        }
        return 1;
    case SP_RY2_HADOUKEN:
    case SP_RY2_SHAKUNETSU_HADOUKEN:
        if (wk->shell_cnt != 0) goto ret0;
        return 1;
    case SP_RY2_SHINKU_HADOUKEN:
        if (wk->shell_cnt != 0) goto ret0;
        return em_super_ck(wk);
    case SP_RY2_METSU_HADOUKEN:
        if (wk->shell_cnt != 0) goto ret0;
        return em_super3_ck(wk);
    case SP_RY2_SHUNGOKUSATSU:
        wk->atck_flag = 0;
        return em_super3_ck(wk);
    case SP_RY2_MESSATSU_GOUSHOURYU:
        return em_super_ck(wk);
    case 5:
        return 0;
    }
ret0:
    return 0;
}

void em0f_special(PLW *wk) {
    pl0f_special(wk);
}

extern void (*pl0f_sp_tbl__502[])();
void pl0f_special(PLW *wk) {
    pl0f_sp_tbl__502[(u16) wk->sp_id]();
}

extern void (*pl0f_sp00_tbl__507[])();
void pl0f_sp00();
void pl0f_sp00(PLW *wk) {
    pl0f_sp00_tbl__507[wk->step]();
}

void pl0f_sp000();
void pl0f_sp000(PLW *wk) {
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
void pl0f_sp001();
void pl0f_sp001(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

M2C_UNK pl_jump_sub();
void pl0f_sp002();
void pl0f_sp002(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl0f_sp003();
void pl0f_sp003(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
    }
    pl_char_move(wk);
}

extern void (*pl0f_sp01_tbl__538[])();
void pl0f_sp01();
void pl0f_sp01(PLW *wk) {
    pl0f_sp01_tbl__538[wk->step]();
}

void pl0f_sp010();
void pl0f_sp010(PLW *wk) {
    s32 var_s0;

    wk->step += 1;
    if ((u16) wk->sp_id == SP_RY2_HADOUKEN) {
        var_s0 = 6;
    } else {
        var_s0 = 9;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, var_s0 + wk->strength);
}

void pl0f_sp011();
void pl0f_sp011(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if ((u16) wk->sp_id == SP_RY2_HADOUKEN) {
            pshl0f_set(wk, 0);
        } else {
            pshl0f_set(wk, 1);
        }
        wk->shell_cnt += 1;
    }
}

extern void (*pl0f_sp02_tbl__563[])();
void pl0f_sp02();
void pl0f_sp02(PLW *wk) {
    pl0f_sp02_tbl__563[wk->step]();
}

void pl0f_sp020();
void pl0f_sp020(PLW *wk) {
    s8 temp_a2;
    u8 temp_v1;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->unk_196[2] = 1;
    wk->air_flag = 1;
    wk->vel_y = 0x40000;
    wk->acc_y = -0x6000;
    wk->acc_x = 0;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x28000;
        wk->timer = 0;
        break;
    case 1:
        wk->vel_x = 0x32000;
        wk->timer = 3;
block_9:
        break;
    case 2:
        wk->vel_x = 0x3C000;
        wk->timer = 4;
        goto block_9;
    }
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0xC);
}

void pl0f_sp021();
void pl0f_sp021(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xD);
        return;
    }
    pl_char_move(wk);
}

void pl0f_sp022();
void pl0f_sp022(PLW *wk) {
    s16 temp_v0;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 < 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x10);
            return;
        }
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
}

void pl0f_sp023();
void pl0f_sp023(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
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

extern void (*pl0f_sp03_tbl__598[])();
void pl0f_sp03();
void pl0f_sp03(PLW *wk) {
    pl0f_sp03_tbl__598[wk->step]();
}

void pl0f_sp030(PLW *wk);
void pl0f_sp030(PLW *wk) {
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
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x11);
}

void pl0f_sp031();
void pl0f_sp031(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        pl0f_sp03_e(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x10);
        }
    }
}

void pl0f_sp032();
void pl0f_sp032(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        pl0f_sp03_e(wk);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->acc_y = -0x5000;
        pl_char_set(wk, ANIM_KIND_SYS, 0x33);
    }
}

s32 land_pos_ck(PLW *);
M2C_UNK pl_rate_add(PLW *);
void pl0f_sp033();
void pl0f_sp033(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck(wk) == 1) {
        pl0f_sp03_e(wk);
    }
}

void pl0f_sp03_e(PLW *wk) {
    wk->step = 4;
    land_pos_set(wk);
    pl_land_sd(wk);
    ef_gr_set(wk, 0, 0);
    wk->air_flag = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x14);
}

extern void (*pl0f_sp04_tbl__655[])();
void pl0f_sp04();
void pl0f_sp04(PLW *wk) {
    pl0f_sp04_tbl__655[wk->step]();
}

M2C_UNK combo_calc();
void pl0f_sp040();
void pl0f_sp040(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x1D);
}

void pl0f_sp041();
void pl0f_sp041(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0xA, 0x47);
    }
    pl_char_move(wk);
}

M2C_UNK shl_super_time_set(PLW *);
void pl0f_sp042();
void pl0f_sp042(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
    }
}

void pl0f_sp043();
void pl0f_sp043(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = (s8) wk->frm_flags;
    if (temp_v1 < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((temp_v1 == 0) && (wk->frm_03 != 0)) {
        wk->frm_03 = 0;
        pshl0f_set(wk, (wk->strength + 2) & 0xFF);
        wk->shell_cnt += 1;
    }
}

extern void (*pl0f_sp05_tbl__688[])();
void pl0f_sp05();
void pl0f_sp05(PLW *wk) {
    pl0f_sp05_tbl__688[wk->step]();
}

void pl0f_sp050();
void pl0f_sp050(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->vel_x = 0;
    wk->acc_x = 0;
    wk->vel_y = 0x40000;
    wk->acc_y = -0x6000;
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x15);
}

void pl0f_sp051();
void pl0f_sp051(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x26, 0x1D);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl0f_sp052();
void pl0f_sp052(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl0f_sp053();
void pl0f_sp053(PLW *wk) {
    if (wk->frm_03 == 0) {
        if (wk->air_flag == 0) {
            ef_jmp_set(wk);
        }
        wk->air_flag = 1;
        pl_rate_add_y(wk);
        if (wk->vel_y < 0) {
            wk->step += 1;
            wk->wait_timer = (s16) ((wk->strength * 2) + 1);
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x16);
        }
    }
    pl_char_move(wk);
}

void pl0f_sp054();
void pl0f_sp054(PLW *wk) {
    s16 temp_v0;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->wait_timer - 1;
        wk->wait_timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
            return;
        }
    }
    wk->pos_fx_y = (s32) (wk->pos_fx_y + 0x2000);
    pl_char_move(wk);
}


#include "common.h"
#include "plw.h"
void pl0f_sp055(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        land_pos_set(wk);
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0f_sp06_tbl__734[2])();
void pl0f_sp06();
void pl0f_sp06(PLW *wk) {
    pl0f_sp06_tbl__734[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl0f_sp060();
void pl0f_sp060(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x1E);
}

void pl0f_sp061();
void pl0f_sp061(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        cam_shake_set(0U);
    }
    pl_char_move(wk);
}

extern void (*pl0f_sp07_tbl__752[])();
void pl0f_sp07();
void pl0f_sp07(PLW *wk) {
    pl0f_sp07_tbl__752[wk->step](wk);
    catch_hosei0(wk);
}

void pl0f_sp070();
void pl0f_sp070(PLW *wk) {
    wk->step += 1;
    wk->unk_022 = wk->dir;
    wk->atck_flag = 0;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x2B);
}

void pl0f_sp071();
void pl0f_sp071(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xD, 0x65);
        wk->vel_x = 0x48000;
        wk->acc_x = 0;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl0f_sp072();
void pl0f_sp072(PLW *wk) {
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

void pl0f_sp073_ng();
void pl0f_sp073_ok();
void pl0f_sp073();
void pl0f_sp073(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;
    s8 temp_a0;

    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        pl0f_sp073_ng();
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
                pl0f_sp073_ng(wk);
                return;
            }
            goto block_10;
        }
block_10:
        if (catch_check(wk, 0x53) == 1) {
            pl0f_sp073_ok(wk);
            return;
        }
        pl_char_move(wk);
        return;
    }
    wk->wait_timer = temp_v1_2 - 1;
}

M2C_UNK ok_catch(PLW *);
M2C_UNK pl_catch_sd(PLW *);
void pl0f_sp073_ok();
void pl0f_sp073_ok(PLW *wk) {
    wk->step += 1;
    wk->timer2 = 0x10;
    pl_char_set(wk, ANIM_KIND_SP, 0x2C);
    ok_catch(wk);
    pl_catch_sd(wk);
}

M2C_UNK pl_land_sd();
void pl0f_sp073_ng();
void pl0f_sp073_ng(PLW *wk) {
    wk->step = 7;
    wk->wait_timer = 8;
    pl_land_sd();
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl0f_sp074();
void pl0f_sp074(PLW *wk) {
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    s16 temp_v1;

    fa_wk_1E = (void *)wk;
    temp_v1 = fa_wk_1E->v - 1;
    fa_wk_1E->v = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        fa_wk_1E->v = 0x3C;
        gouki_mp_on();
        pl_char_move(wk);
    }
}

M2C_UNK catch_out2(PLW *, M2C_UNK);
M2C_UNK pls0f_set(PLW *, M2C_UNK);
void pl0f_sp075(PLW *wk);
void pl0f_sp075(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;
    s32 temp_s2;
    s32 temp_s0_2;

    temp_s0 = wk->opp;
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if (temp_v1 == 0) {
        wk->step += 1;
        pl_char_move(wk);
        temp_s0->down_flag = 1;
        temp_s2 = (s16)(-0x30 - (Rnd() & 0x1F));
        ef_phit_set(wk, temp_s2, (s16) ((Rnd() & 0x1F) + 0x20));
        catch_out2(wk, 0x53);
        gouki_mp_off(temp_s0);
        if (temp_s0->vital < 0) {
            wk->routine_0 = 1;
            wk->routine_1 = 4;
            wk->routine_2 = 2;
            wk->step = 3;
            pl_char_set(wk, ANIM_KIND_SP, 0x2D);
            pl_char_move(wk);
            pls0f_set(wk, 0);
            return;
        }
        CpSnd_pl_vo_Req(wk, 0x11);
        return;
    }
    wk->wait_timer += 1;
    if (!(wk->wait_timer & 3)) {
        temp_s0_2 = (s16)(-0x30 - (Rnd() & 0x1F));
        ef_phit_set(wk, temp_s0_2, (s16) ((Rnd() & 0x1F) + 0x20));
        catch_dm_calc(wk, (Rnd() & 1) + 0x56);
    }
}

void pl0f_sp077();
void pl0f_sp077(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0f_sp08_tbl__828[2])();
void pl0f_sp08();
void pl0f_sp08(PLW *wk) {
    pl0f_sp08_tbl__828[wk->step]();
}

void pl0f_sp080(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x30);
}

extern void (*pl0f_sp0a_tbl__837[])();
void pl0f_sp0a();
void pl0f_sp0a(PLW *wk) {
    pl0f_sp0a_tbl__837[wk->step]();
}

void pl0f_sp0a0();
void pl0f_sp0a0(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x20);
}

void pl0f_sp0a1();
void pl0f_sp0a1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x1B, 0x38);
    }
}

void pl0f_sp0a2();
void pl0f_sp0a2(PLW *wk) {
    s8 temp_a2;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->super_freeze = 0;
        wk->hit_flag = 0;
        wk->vel_x = -0x80000;
        wk->acc_x = 0x8000;
        wk->vel_y = 0xA0000;
        wk->acc_y = -0x6000;
        rate_x_dir(wk);
        super_time_set(wk);
        wk->invuln_flag = 0xA;
    }
}

void pl0f_sp0a3();
void pl0f_sp0a3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        if (wk->hit_flag == 0) {
            wk->step = 6;
            wk->air_flag = 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x22);
        }
    } else if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
    }
}


#include "common.h"
#include "plw.h"
void pl0f_sp0a4(PLW *wk) {
    pl_rate_add(wk);
    if (wk->vel_x <= 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x21);
    }
    pl_char_move(wk);
}

void pl0f_sp0a6();
void pl0f_sp0a6(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}


#include "common.h"
#include "plw.h"
void pl0f_sp0a7(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x23);
    }
    pl_char_move(wk);
}

extern void (*pl0f_sp0b_tbl__889[])();
void pl0f_sp0b();
void pl0f_sp0b(PLW *wk) {
    pl0f_sp0b_tbl__889[wk->step]();
}

void pl0f_sp0b0();
void pl0f_sp0b0(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->unk_022 = 1;
    wk->vel_x = 0x80000;
    wk->acc_x = -0x8000;
    rate_x_dir(wk);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
}

void pl0f_sp0b1();
void pl0f_sp0b1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xF, 0x36);
    }
    pl_char_move(wk);
}

extern s32 pl0f_sp0b2_tbl__904[];
void pl0f_sp0b2(PLW *wk);
void pl0f_sp0b2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 < 0) {
        wk->step += 1;
        wk->acc_x = -0x8000;
        wk->acc_y = -0x6000;
        wk->vel_x = pl0f_sp0b2_tbl__904[wk->strength * 2];
        wk->vel_y = pl0f_sp0b2_tbl__904[wk->strength * 2 + 1];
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

void pl0f_sp0b3();
void pl0f_sp0b3(PLW *wk) {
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
void pl0f_sp0b4();
void pl0f_sp0b4(PLW *wk) {
    pl_rate_add_y();
    if (wk->vel_y < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}


#include "common.h"
#include "plw.h"
void pl0f_sp0c2(PLW *wk);
void pl0f_sp0b5(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x27);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl0f_sp0c_tbl__947[])();
void pl0f_sp0c();
void pl0f_sp0c(PLW *wk) {
    pl0f_sp0c_tbl__947[wk->step]();
}

void pl0f_sp0c0();
void pl0f_sp0c0(PLW *wk) {

    wk->step += 1;
    wk->unk_3C0[0] = 1;
    wk->unk_240[5] = 1;
    wk->atck_flag = 0;
    wk->acc_x = -0x3000;
    if ((u8) wk->is_kick == 0) {
        wk->vel_x = 0xB8000;
    } else {
        wk->vel_x = 0x80000;
    }
    ef_zanzo_set((s32) wk, 3);
    pl_char_set(wk, ANIM_KIND_SP, 0x2A);
}

void pl0f_sp0c1();
void pl0f_sp0c1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl0f_sp0c2(wk);
        return;
    }
    wk->pos_x += wk->frm_03;
    pl_char_move(wk);
}

void pl0f_sp0c2(PLW *wk) {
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
        wk->step += 1;
        wk->wait_timer = 0xA;
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    temp_a1 = wk->vel_x;
    if (!(temp_a1 > (((u8) wk->unk_1F8[1] == 0) ? 0x30000 : 0x24000))) {
        wk->step += 1;
        wk->wait_timer = 0xA;
        pl_land_sd(wk, temp_a1);
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    pl_char_move(wk);
}

void pl0f_sp0c3();
void pl0f_sp0c3(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->dir = (s8) wk->opp_dir;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0f_sp0d_tbl__993[2])();
void pl0f_sp0d();
void pl0f_sp0d(PLW *wk) {
    pl0f_sp0d_tbl__993[wk->step]();
}

void pl0f_sp0d0(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x1F);
}

extern void (*pl0f_sp0e_tbl__1002[])();
void pl0f_sp0e();
void pl0f_sp0e(PLW *wk) {
    pl0f_sp0e_tbl__1002[wk->step]();
}

void pl0f_sp0e0();
void pl0f_sp0e0(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x31);
}

void pl0f_sp0e1();
void pl0f_sp0e1(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0xA, 0x47);
    }
    pl_char_move(wk);
}

void pl0f_sp0e2();
void pl0f_sp0e2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
        wk->unk_1B4[1] = 1;
    }
}

M2C_UNK pshl0f_set(PLW *, M2C_UNK);
void pl0f_sp0e3();
void pl0f_sp0e3(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = (s8) wk->frm_flags;
    if (temp_v1 < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((temp_v1 == 0) && (wk->frm_03 != 0)) {
        wk->frm_03 = 0;
        pshl0f_set(wk, 5);
        wk->shell_cnt += 1;
    }
}

extern void (*pl0f_sp0f_tbl__1035[])();
void pl0f_sp0f();
void pl0f_sp0f(PLW *wk) {
    pl0f_sp0f_tbl__1035[wk->step]();
}

void pl0f_sp0f0(PLW *wk);
void pl0f_sp0f0(PLW *wk) {
    s32 temp_v0;
    s32 var_a0;
    u8 temp_v1;

    wk->step += 1;
    wk->unk_196[2] = 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {
    case 0:
        wk->timer = 0;
        var_a0 = 0x50000;
        break;
    case 1:
        wk->timer = 2;
        var_a0 = 0x50000;
        break;
    case 2:
        wk->timer = 3;
        var_a0 = 0x50000;
        break;
    }
    temp_v0 = wk->vel_x;
    if (temp_v0 == 0) {
        if (wk->dir == 0) {
            var_a0 = -var_a0;
        }
    } else if (temp_v0 < 0) {
        var_a0 = -var_a0;
    }
    wk->vel_x = var_a0;
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x11);
}

void pl0f_sp0f1();
void pl0f_sp0f1(PLW *wk) {
    s16 temp_v1;

    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 <= 0) {
            wk->step += 1;
        }
    }
}

void pl0f_sp0f2();
void pl0f_sp0f2(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_x(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->acc_y = -0x6000;
    }
}

void pl0f_sp0f3();
void pl0f_sp0f3(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck(wk) == 1) {
        pl0f_sp0f_e(wk);
    }
}

M2C_UNK pl_to_sit(PLW *);
void pl0f_sp0f4();
void pl0f_sp0f4(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

void pl0f_sp0f_e(PLW *wk) {
    wk->step = 4;
    land_pos_set(wk);
    pl_land_sd(wk);
    ef_gr_set(wk, 0, 0);
    wk->air_flag = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x14);
}

extern void (*pl0f_nage_tbl__1090[])();
void pl0f_nage();
void pl0f_nage(PLW *wk) {
    pl0f_nage_tbl__1090[wk->step](wk);
    catch_hosei0(wk);
}

void pl0f_nage0();
void pl0f_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x2E);
        return;
    }
    wk->dir ^= 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x2F);
}

void pl0f_nage1();
void pl0f_nage1(PLW *wk) {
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

void pl0f_nage2();
void pl0f_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
