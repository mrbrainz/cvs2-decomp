#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl2e_spe2(PLW *wk);
void pl2e_special();
void pl2e_win0();
extern void (*pl2e_appear_tbl__84[])();
void pl2e_appear();
void em2e_special();

void pl2e_init();
void pl2e_init(PLW *wk) {
    PLW *hp_opp = wk->opp;
    wk->unk_196[0] = 1;
    wk->unk_3C7 = (u8) hp_opp->unk_518[0x16];
    efct2e_set();
}

extern void (*pl2e_win_tbl__42[])();
void pl2e_win();
void pl2e_win(PLW *wk) {
    pl2e_win_tbl__42[wk->step]();
}

void pl2e_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
}

void pl2e_win1();
void pl2e_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2e_win2(PLW *wk);
void pl2e_win2(PLW *wk) {
    s8 *p = (s8 *)((u8 *)wk + 0x3C0);
    PLW *opp = wk->opp;
    s32 var_a3;

    wk->step += 1;
    var_a3 = Sys->unk_03B[0xD9];
    if (var_a3 == 0) {
        if (Sys->unk_03B[0xB] != 1) {
            if (Sys->unk_03B[0x13] == 1) {
                if (wk->unk_518[0x24] == Sys->unk_126[4]) {
                    var_a3 = 1;
                    goto block_7;
                }
            } else if (opp->unk_518[0x16] == p[7]) {
                var_a3 = 1;
                goto block_7;
            }
        } else {
            var_a3 = 1;
block_7:;
        }
    }
    if (var_a3 != 0) {
        wk->timer = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0x2C);
        return;
    }
    wk->timer = 0x6C;
    pl_char_set(wk, ANIM_KIND_SYS, 0x2F);
}

void pl2e_win3();
void pl2e_win3(PLW *wk) {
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

void pl2e_appear(PLW *wk) {
    pl2e_appear_tbl__84[wk->step]();
}

void pl2e_appear0();
void pl2e_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    if (wk->is_cpu == 0) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        return;
    }
    wk->step = 3;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void pl2e_appear1();
void pl2e_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

void pl2e_appear2();
void pl2e_appear2(PLW *wk) {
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

void pl2e_cpu_appear3();
void pl2e_cpu_appear3(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        wk->timer = 0x1E;
    }
    pl_char_move(wk);
}

void pl2e_cpu_appear4();
void pl2e_cpu_appear4(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step = 2;
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
    }
}

void pl2e_cpu_appear5();
void pl2e_cpu_appear5(PLW *wk) {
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

extern void (*pl2e_nk_tbl__131[2])();
extern void (*pl2e_np_tbl__130[2])();
extern void (*pl2e_sk_tbl__133[2])();
extern void (*pl2e_sp_tbl__132[2])();
void pl2e_atck();
void pl2e_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl2e_np_tbl__130[wk->step]();
            return;
        }
        pl2e_nk_tbl__131[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl2e_sp_tbl__132[wk->step]();
        return;
    }
    pl2e_sk_tbl__133[wk->step]();
}

void pl2e_nml_p00();
void pl2e_nml_p00(void *arg0, s32 arg1) {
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

void pl2e_nml_k00();
void pl2e_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x2E) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl2e_sit_p00();
void pl2e_sit_p00(PLW *wk) {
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

void pl2e_sit_k00();
void pl2e_sit_k00(PLW *wk) {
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

void pl2e_jatck_set(PLW *wk);
void pl2e_jatck_set(PLW *wk) {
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

static s32 cmd_ashura_b_ck_0025D9E0(s32 arg0);
static s32 cmd_ashura_bf_ck_0025DAA0(s32 arg0);
static s32 cmd_ashura_f_ck_0025D860(s32 arg0);
static s32 cmd_ashura_ff_ck_0025D920(s32 arg0);
static s32 cmd_darkb_ck_0025DF90(s32 arg0);
static s32 cmd_excut_ck(s32 arg0);
s32 cmd_gc2e_ck();
static s32 cmd_gigpress_ck_0025DE60(s32 arg0);
static s32 cmd_gouki_ck(s32 arg0);
static s32 cmd_gpress_ck_0025E180(s32 arg0);
static s32 cmd_jcut_ck_0025DF00(s32 arg0);
static s32 cmd_jdsmash_ck_0025E0C0(PLW *arg0);
static s32 cmd_jheaven_ck_0025DDC0(s32 arg0);
static s32 cmd_kwave_ck_0025DD10(s32 arg0);
s32 cmd_provoke_ck_0025E2B0(s32);
static s32 cmd_reppu_ck_0025E210(s32 arg0);
static s32 cmd_syungoku_ck_0025DBE0(s32 arg0);
void pl2e_special_ck();
void pl2e_special_ck(s32 arg0) {
    if ((cmd_syungoku_ck_0025DBE0(arg0) == 0) && (cmd_gouki_ck(arg0) == 0) && (cmd_kwave_ck_0025DD10(arg0) == 0) && (cmd_gigpress_ck_0025DE60(arg0) == 0) && (cmd_jheaven_ck_0025DDC0(arg0) == 0) && (cmd_ashura_f_ck_0025D860(arg0) == 0) && (cmd_ashura_ff_ck_0025D920(arg0) == 0) && (cmd_ashura_b_ck_0025D9E0(arg0) == 0) && (cmd_ashura_bf_ck_0025DAA0(arg0) == 0) && (cmd_jcut_ck_0025DF00(arg0) == 0) && (cmd_darkb_ck_0025DF90(arg0) == 0) && (cmd_gpress_ck_0025E180(arg0) == 0) && (cmd_jdsmash_ck_0025E0C0((PLW *) arg0) == 0) && (cmd_reppu_ck_0025E210(arg0) == 0) && (cmd_provoke_ck_0025E2B0(arg0) == 0) && (cmd_excut_ck(arg0) == 0)) {
        cmd_gc2e_ck(arg0);
    }
}

static s32 cmd_ashura_f_ck_0025D860(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x330);
    if (cmd_623p_check((PLW *)arg0, temp_s0) == 1) {
        if (cmd_PP_check((PLW *)arg0) != 1) {
            return 0;
        }
        if (pl_sp_ok_ck((PLW *)arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 14;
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

static s32 cmd_ashura_ff_ck_0025D920(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x340;
    if (cmd_623k_check(arg0, temp_s0) == 1) {
        if (cmd_KK_check(arg0) == 1) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xE;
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

static s32 cmd_ashura_b_ck_0025D9E0(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x338;
    if (cmd_421p_check(arg0, temp_s1) == 1) {
        if (cmd_PP_check(arg0) != 1) {
            return 0;
        }
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xE;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((s8) M2C_FIELD(arg0, u8 *, 0xA4) ^ 1);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_punch(arg0, temp_s1);
            M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_ashura_bf_ck_0025DAA0(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x348;
    if (cmd_421k_check(arg0, temp_s1) == 1) {
        if (cmd_KK_check(arg0) == 1) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xE;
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

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc2e_ck(s32 arg0) {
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

static s32 cmd_syungoku_ck_0025DBE0(s32 arg0) {
    s32 uninit_v0;
    u8 temp_a1;

    if (btn_aa6cd_check(arg0, arg0 + 0x320) == 1) {
        if (super3_ck(arg0) == 1) {
            if (pl_btn_ck((PLW *) arg0) == 1) {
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

static s32 cmd_gouki_ck(s32 arg0) {
    if (cmd_6321463214p_check(arg0, arg0 + 0x328) == 1) {
        if ((super3_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 13;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 2;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_kwave_ck_0025DD10(s32 arg0) {
    void *temp_s1;
    void *temp_s0;

    temp_s1 = (void *) (arg0 + 0x2C8);
    temp_s0 = (void *) (arg0 + 0x3C0);
    if (cmd_641236p_check(arg0, temp_s1) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s1);
            M2C_FIELD(temp_s0, s8 *, 6) = (s8) (M2C_FIELD(temp_s1, s8 *, 6) & 0x700);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
s32 cmd_236236k_check(PLW *, s8 *);
static s32 cmd_jheaven_ck_0025DDC0(s32 arg0) {
    s32 input_result;
    s32 temp_s0;

    temp_s0 = (s32)arg0 + 0x308;
    input_result = cmd_236236k_check((PLW *)arg0, (s8 *)temp_s0);
    if (input_result == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_2363214p_check(PLW *, s8 *);
static s32 cmd_gigpress_ck_0025DE60(s32 arg0) {
    s32 input_result;
    s8 *temp_s0;

    temp_s0 = (void *) ((s32)arg0 + 0x2F8);
    input_result = cmd_2363214p_check((PLW *)arg0, temp_s0);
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

static s32 cmd_jcut_ck_0025DF00(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_623k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_darkb_ck_0025DF90(s32 arg0) {
    s32 uninit_v0;
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D0;
    uninit_v0 = cmd_41236k_check(arg0, temp_s0);
    if (uninit_v0 == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_excut_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x300);
    if (cmd_63214k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_jdsmash_ck_0025E0C0(PLW *arg0) {
    s32 temp_s1;

    temp_s1 = (s32) arg0 + 0x2F0;
    if (arg0->air_flag != 0) {
        if (cmd_236p_check(arg0, temp_s1) == 1) {
            if ((land_pos_ck2(arg0, -0x18) == 0) && (arg0->shell_cnt == 0) && (pl_sp_ok_ck2(arg0) == 1)) {
                pl_special_set(arg0);
                arg0->sp_id = SP_GOD_DARK_SMASH;
                M2C_FIELD(arg0, u8 *, 0xA4) = arg0->opp_dir;
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                pl_sp_punch(arg0, temp_s1);
                return 1;
            }
        }
    }
    return 0;
}

static s32 cmd_gpress_ck_0025E180(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (cmd_63214p_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_reppu_ck_0025E210(s32 arg0) {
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

s32 cmd_start_check();
s32 cmd_provoke_ck_0025E2B0(s32 arg0) {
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

s32 em2e_special_ck(PLW *wk);
s32 em2e_special_ck(PLW *wk) {
    switch ((u16)wk->sp_id) {
    case SP_GOD_ULTIMATE_LANE:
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
    case SP_GOD_RUGAL_EXECUTION:
    case SP_GOD_PROVOKE:
        wk->atck_flag = 0;
    case SP_GOD_DESTROYER_CUTTER:
    case SP_GOD_GOD_PRESS:
        return 1;
    case SP_GOD_WIND_SLICE:
    case SP_GOD_KAISER_WAVE:
    case SP_GOD_DARK_BARRIER:
        if (wk->shell_cnt != 0) goto ret0;
        return 1;
    case 5:
        return 0;
    case SP_GOD_DARK_SMASH:
        if (wk->air_flag == 0) goto ret0;
        return 1;
    case SP_GOD_GIGANTIC_PRESSURE:
    case SP_GOD_TOTAL_ANNIHILATION:
        return em_super_ck(wk);
    case SP_GOD_LAST_JUDGEMENT:
    case SP_GOD_G_END:
        return em_super3_ck(wk);
    }
ret0:
    return 0;
}

void em2e_special(PLW *wk) {
    pl2e_special(wk);
}

extern void (*pl2e_sp_tbl__474[])();
void pl2e_special(PLW *wk) {
    pl2e_sp_tbl__474[(u16) wk->sp_id]();
}

extern void (*pl2e_sp0_tbl__479[2])();
void pl2e_sp0();
void pl2e_sp0(PLW *wk) {
    pl2e_sp0_tbl__479[wk->step]();
}

void pl2e_sp00();
void pl2e_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

void pl2e_sp01();
void pl2e_sp01(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        pshl2e_set(wk, 0);
    }
    pl_char_move(wk);
}

extern void (*pl2e_sp0_tbl__497[])();
void pl2e_sp1();
void pl2e_sp1(PLW *wk) {
    pl2e_sp0_tbl__497[wk->step]();
}

void pl2e_sp10();
void pl2e_sp10(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->unk_3C0[0] = 0;
    wk->unk_3C0[1] = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 3);
}

void pl2e_sp11();
void pl2e_sp11(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 4);
        return;
    }
    pl_char_move(wk);
}

void pl2e_sp12(PLW *arg0);
void pl2e_sp12(PLW *arg0) {
    u8 *fa_temp_s0_1;
    s32 var_s1;
    u8 temp_a0;

    fa_temp_s0_1 = (u8 *)(u8 *)arg0 + 0x3C0;
    var_s1 = 0;
    if (arg0->is_cpu != 0) {
        var_s1 = 1;
        goto finish;
    }
    fa_temp_s0_1[0] += 1;
    if (fa_temp_s0_1[0] == 0x19) {
        fa_temp_s0_1[1] += 1;
        fa_temp_s0_1[0] = 0;
        if ((s32) fa_temp_s0_1[1] >= 3) {
            var_s1 = 1;
            fa_temp_s0_1[1] = 2U;
        }
        pl_char_set(arg0, ANIM_KIND_SP, fa_temp_s0_1[1] + 4);
    }
    temp_a0 = arg0->strength;
    switch (temp_a0) {                              /* irregular */
    case 0:
        if (!(arg0->lever2 & 0x100)) {
            var_s1 = 1;
        }
        break;
    case 1:
        if (!(arg0->lever2 & 0x200)) {
            var_s1 = 1;
        }
        break;
    case 2:
        if (!(arg0->lever2 & 0x400)) {
            var_s1 = 1;
        }
        break;
    }
finish:
    if (var_s1 != 0) {
        arg0->step += 1;
        arg0->strength = fa_temp_s0_1[1];
        arg0->atck_flag = 1;
        pl_char_set(arg0, ANIM_KIND_SP, 7);
    }
    pl_char_move(arg0);
}

M2C_UNK pshl2e_set(PLW *, M2C_UNK);
void pl2e_sp13();
void pl2e_sp13(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        pshl2e_set(wk, 1);
    }
}

extern void (*pl2e_sp2_tbl__545[])();
void pl2e_sp2();
void pl2e_sp2(PLW *wk) {
    pl2e_sp2_tbl__545[wk->step]();
}

void pl2e_sp20();
void pl2e_sp20(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 8);
}

void pl2e_sp21();
void pl2e_sp21(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->frm_03 = 0;
        pshl2e_set(wk, 2);
    }
    pl_char_move(wk);
}

void pl2e_sp22();
void pl2e_sp22(PLW *wk) {
    pl_char_move(wk);
    if (wk->link == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xB);
    }
}

extern void (*pl2e_sp3_tbl__566[])();
void pl2e_sp3();
void pl2e_sp3(PLW *wk) {
    pl2e_sp3_tbl__566[wk->step]();
}

void pl2e_sp30();
void pl2e_sp30(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    super_add(wk, 4);
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x8000;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x6000;
block_10:
        break;
    case 1:
        wk->vel_x = 0xC000;
        wk->vel_y = 0x70000;
        wk->acc_y = -0x6000;
        goto block_10;
    case 2:
        wk->vel_x = 0x10000;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x4000;
        goto block_10;
    }
    wk->acc_x = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
}

void pl2e_sp31();
void pl2e_sp31(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->air_flag = 1;
        pl_rate_dir();
        if (wk->vel_y <= 0) {
            if (wk->strength == 2) {
                wk->step = 4;
                wk->vel_x = 0x38000;
                wk->vel_y = 0x48000;
                wk->acc_x = 0;
                wk->acc_y = -0x4000;
                pl_char_set(wk, ANIM_KIND_SP, 0x4D);
            } else {
                wk->step += 1;
                wk->vel_x = 0x8000;
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x11);
            }
        }
    }
    pl_char_move(wk);
}

void pl2e_sp32();
void pl2e_sp32(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x14);
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

M2C_UNK pl_rate_dir();
void pl2e_sp34();
void pl2e_sp34(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_y <= 0) {
        wk->step = 2;
        wk->vel_x = 0x10000;
        wk->acc_x = 0;
    }
    pl_char_move(wk);
}

extern void (*pl2e_sp4_tbl__602[])();
void pl2e_sp4();
void pl2e_sp4(PLW *wk) {
    pl2e_sp4_tbl__602[wk->step](wk);
    catch_hosei0(wk);
}

void pl2e_sp40(PLW *wk);
void pl2e_sp40(PLW *wk) {
    u8 temp_v1;
    u8 *p = (u8 *)wk->unk_3C0;

    wk->step += 1;
    super_add(wk, 4);
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x60000;
        p[0] = 0x1E;
block_10:
        break;
    case 1:
        wk->vel_x = 0x70000;
        p[0] = 0x2D;
        goto block_10;
    case 2:
        wk->vel_x = 0x80000;
        p[0] = 0x3C;
        goto block_10;
    }
    wk->acc_x = 0;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x17);
}

void pl2e_sp41();
void pl2e_sp41(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x18);
        pl_rate_add_x(wk);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK ok_catch(PLW *);
M2C_UNK pl_catch_sd(PLW *);
void pl2e_sp42(PLW *wk);
void pl2e_sp42(PLW *wk) {
    u8 *timer = (u8 *)wk + 0x3C0;
    pl_rate_add_x(wk);
    timer[0] = (s8) timer[0] - 1;
    if (((s32) timer[0] <= 0) || ((u8) wk->unk_1DE[2] != 0) || ((u8) wk->unk_19B[0] != 0)) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x19);
    }
    if (wk->hit_flag == 1) {
        ok_catch(wk);
        wk->unk_1B1[1] = 0;
        timer[0] = 0x78;
        wk->air_flag = 1;
        wk->vel_x = 0xA0000;
        wk->vel_y = 0x18000;
        wk->acc_y = -0x3000;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x1A);
        wk->step = 5;
        pl_catch_sd(wk);
    }
    if (wk->hit_flag < 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x1B);
        wk->step = 6;
    }
    pl_char_move(wk);
    if ((wk->vel_y == 0) && (wk->frm_03 == 1)) {
        wk->frm_03 = 0;
    }
}

void pl2e_sp45(PLW *wk);
void pl2e_sp45(PLW *wk) {
    u8 *timer = (u8 *)wk + 0x3C0;
    PLW *opp = wk->opp;
    s32 var_s1;

    wk->unk_1B1[1] = 0;
    opp->unk_1B1[1] = 0;
    var_s1 = 0;
    if (wk->frm_03 == 0) {
        pl_rate_add(wk);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->vel_y = 0;
        wk->acc_y = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x1D);
        ef_smoke_attack_set(wk, 0x10);
        ef_smoke_dash_set(wk, (u8) wk->dir);
    }
    if (wk->dir == 0) {
        if (((wk->pos_x + 0x180) & 0xFFFF) < 0x71) {
            var_s1 = 1;
            goto block_8;
        }
    } else if (((wk->pos_x + 0x180) & 0xFFFF) >= 0x290) {
        var_s1 = 1;
block_8:;
    }
    if (var_s1 != 0) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        ef_sp_wall_hit_set(wk, -0x70, 0x48);
    }
    timer[0] = (s8) timer[0] - 1;
    if ((s32) timer[0] <= 0) {
        wk->step = 6;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
    }
    pl_char_move(wk);
}

void pl2e_sp46();
void pl2e_sp46(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        catch_out(wk, wk->strength + 0x19);
        ef_bomb_set(wk, -0x70, 0x50);
        cam_shake_set(3U);
    }
}

extern void (*pl2e_sp5_tbl__666[])();
void pl2e_sp5();
void pl2e_sp5(PLW *wk) {
    pl2e_sp5_tbl__666[wk->step]();
}

void pl2e_sp50();
void pl2e_sp50(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2D);
    if (wk->strength == 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
        return;
    }
    wk->vel_x = 0x54000;
    wk->acc_x = -0x4000;
}

void pl2e_sp51();
void pl2e_sp51(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2F);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
    }
}

void pl2e_sp52();
void pl2e_sp52(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x31);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 1;
        pshl2e_set(wk, 3);
    }
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
        if (wk->vel_x <= 0) {
            wk->vel_x = 0;
            wk->acc_x = 0;
        }
    }
}

M2C_UNK pl_rate_dir_x();
void pl2e_sp53();
void pl2e_sp53(PLW *wk) {
    pl_rate_dir_x();
    if (wk->vel_x <= 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
    pl_suki_move(wk);
}

extern void (*pl2e_sp6_tbl__706[])();
void pl2e_sp6();
void pl2e_sp6(PLW *wk) {
    pl2e_sp6_tbl__706[wk->step]();
}

void pl2e_sp60();
void pl2e_sp60(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
    pshl2e_set(wk, 4);
}

void pl2e_sp61();
void pl2e_sp61(PLW *wk) {
    s8 temp_a2;
    s8 temp_v1;

    temp_v1 = wk->frm_03;
    if (temp_v1 == 2) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->vel_x = 0x70000;
        wk->acc_x = 0;
        wk->vel_y = -0x30000;
        wk->acc_y = -0x1000;
        rate_x_dir(wk);
        return;
    }
    if (temp_v1 == 1) {
        wk->frm_03 = 0;
    }
    pl_char_move(wk);
}

void pl2e_sp62();
void pl2e_sp62(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x21);
    }
}

extern void (*pl2e_sp7_tbl__731[])();
void pl2e_sp7();
void pl2e_sp7(PLW *wk) {
    pl2e_sp7_tbl__731[wk->step](wk);
    catch_hosei0(wk);
}

M2C_UNK combo_calc();
void pl2e_sp70(PLW *wk);
void pl2e_sp70(PLW *wk) {
    u8 temp_v1;
    u8 *p;

    wk->step += 1;
    p = wk->unk_3C0;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x60000;
        p[0] = 0x1E;
        break;
    case 1:
        wk->vel_x = 0x70000;
        p[0] = 0x2D;
        break;
    case 2:
        wk->vel_x = 0x80000;
        p[0] = 0x3C;
        break;
    }
    wk->acc_x = 0;
    rate_x_dir(wk, p);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x22);
}

void pl2e_sp71();
void pl2e_sp71(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x30, 0x58);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl2e_sp72();
void pl2e_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl2e_sp73();
void pl2e_sp73(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x23);
        pl_rate_add_x(wk);
        wk->wall_edge = 0;
        return;
    }
    pl_char_move(wk);
}

void pl2e_sp74(PLW *wk);
void pl2e_sp74(PLW *wk) {
    u8 *timer = (u8 *)wk + 0x3C0;
    pl_rate_add_x(wk);
    timer[0] = (s8) timer[0] - 1;
    if (((s32) timer[0] <= 0) || ((u8) wk->unk_1DE[2] != 0) || ((u8) wk->unk_19B[0] != 0)) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x24);
    }
    if (wk->hit_flag == 1) {
        ok_catch(wk);
        wk->unk_1B1[1] = 0;
        timer[0] = 0x78;
        M2C_FIELD(timer, s16 *, 4) = 4;
        wk->air_flag = 1;
        wk->vel_x = 0xA0000;
        wk->acc_x = 0;
        wk->vel_y = 0x18000;
        wk->acc_y = -0x3000;
        rate_x_dir(wk);
        if (wk->strength == 0) {
            wk->step = 0xA;
            pl_char_set(wk, ANIM_KIND_SP, 0x25);
        } else {
            wk->step = 7;
            pl_char_set(wk, ANIM_KIND_SP, 0x26);
        }
        pl_catch_sd(wk);
    }
    if (wk->hit_flag < 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x27);
        wk->step = 6;
    }
    pl_char_move(wk);
}

void pl2e_sp77(PLW *arg0);
void pl2e_sp77(PLW *arg0) {
    struct { u8 timer; u8 pad[3]; u16 flag; } *temp_s0;
    s32 var_s1;

    temp_s0 = (void *)((u8 *)arg0 + 0x3C0);
    var_s1 = 0;
    if (arg0->frm_03 == 0) {
        pl_rate_add(arg0);
        if (arg0->vel_y == 0) {
            if (temp_s0->flag != 0) {
                temp_s0->flag = 0U;
                land_pos_set(arg0);
                arg0->pos_y += 2;
            } else {
                temp_s0->flag = 1U;
                land_pos_set(arg0);
            }
        }
    }
    if (land_pos_ck((s32) arg0) == 1) {
        arg0->air_flag = 0;
        land_pos_set(arg0);
        arg0->vel_y = 0;
        arg0->acc_y = 0;
        pl_char_set(arg0, ANIM_KIND_SP, 0x28);
        ef_smoke_attack_set(arg0, 8);
        ef_smoke_dash_set(arg0, (u8) arg0->dir);
    }
    if (arg0->dir == 0) {
        if (((arg0->pos_x + 0x180) & 0xFFFF) < 0x71) {
            var_s1 = 1;
            goto block_13;
        }
    } else if (((arg0->pos_x + 0x180) & 0xFFFF) >= 0x290) {
        var_s1 = 1;
block_13:;
    }
    if (var_s1 != 0) {
        arg0->step += 1;
        temp_s0->timer = 0x78;
        arg0->wall_edge = 0;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        arg0->vel_x = -0xA0000;
        arg0->acc_x = 0;
        arg0->vel_y = 0x18000;
        arg0->acc_y = -0x2000;
        rate_x_dir(arg0);
        pl_char_set(arg0, ANIM_KIND_SP, 0x29);
        cam_shake_set(2U);
        ef_sp_wall_hit_set(arg0, -0x70, 0x48);
        ef_bomb_set(arg0, -0x70, 0x50);
    }
    temp_s0->timer = (s8) temp_s0->timer - 1;
    if ((s32) temp_s0->timer <= 0) {
        temp_s0->timer = 0x78;
        arg0->step = 8;
        arg0->wall_edge = 0;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        arg0->vel_x = 0xA0000;
        arg0->acc_x = 0;
        arg0->vel_y = 0x18000;
        arg0->acc_y = -0x2000;
        rate_x_dir(arg0);
        pl_char_set(arg0, ANIM_KIND_SP, 0x29);
    }
    pl_char_move(arg0);
    if ((arg0->vel_y == 0) && (arg0->frm_03 == 1)) {
        arg0->frm_03 = 0;
    }
}

M2C_UNK catch_dm_calc(PLW *, M2C_UNK);
void pl2e_sp78();
void pl2e_sp78(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x2A);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        if (wk->strength == 2) {
            pshl2e_set(wk, 5);
            catch_dm_calc(wk, 0x46);
            return;
        }
        catch_dm_calc(wk, 0x45);
    }
}

void pl2e_sp79();
void pl2e_sp79(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
        wk->dir = (s8) wk->opp_dir;
        pl_char_set(wk, ANIM_KIND_SP, 0x2B);
        return;
    }
    pl_char_move(wk);
}

void pl2e_sp7a(PLW *arg0);
void pl2e_sp7a(PLW *arg0) {
    struct { u8 timer; u8 pad[3]; u16 flag; } *temp_s0;
    s32 var_s1;

    temp_s0 = (void *)((u8 *)arg0 + 0x3C0);
    var_s1 = 0;
    if (arg0->frm_03 == 0) {
        pl_rate_add(arg0);
        if (arg0->vel_y == 0) {
            if (temp_s0->flag != 0) {
                temp_s0->flag = 0U;
                land_pos_set(arg0);
                arg0->pos_y += 2;
            } else {
                temp_s0->flag = 1U;
                land_pos_set(arg0);
            }
        }
    }
    if (land_pos_ck((s32) arg0) == 1) {
        arg0->air_flag = 0;
        land_pos_set(arg0);
        arg0->vel_y = 0;
        arg0->acc_y = 0;
        pl_char_set(arg0, ANIM_KIND_SP, 0x28);
        ef_smoke_attack_set(arg0, 8);
        ef_smoke_dash_set(arg0, (u8) arg0->dir);
    }
    if (arg0->dir == 0) {
        if (((arg0->pos_x + 0x180) & 0xFFFF) < 0x71) {
            var_s1 = 1;
            goto block_13;
        }
    } else if (((arg0->pos_x + 0x180) & 0xFFFF) >= 0x290) {
        var_s1 = 1;
block_13:;
    }
    if (var_s1 != 0) {
        arg0->step += 1;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        pl_char_set(arg0, ANIM_KIND_SP, 0x2C);
        cam_shake_set(2U);
        ef_sp_wall_hit_set(arg0, -0x70, 0x48);
        ef_bomb_set(arg0, -0x70, 0x50);
    }
    temp_s0->timer = (s8) temp_s0->timer - 1;
    if ((s32) temp_s0->timer <= 0) {
        arg0->step = 0xB;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        pl_char_set(arg0, ANIM_KIND_SP, 0x2C);
    }
    pl_char_move(arg0);
    if ((arg0->vel_y == 0) && (arg0->frm_03 == 1)) {
        arg0->frm_03 = 0;
    }
}

void pl2e_sp7b();
void pl2e_sp7b(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        catch_out(wk, wk->strength + 0x1F);
        pshl2e_set(wk, 5);
        cam_shake_set(3U);
    }
}

extern void (*pl2e_sp8_tbl__862[])();
void pl2e_sp8();
void pl2e_sp8(PLW *wk) {
    pl2e_sp8_tbl__862[wk->step](wk);
    catch_hosei0(wk);
}

void pl2e_sp80();
void pl2e_sp80(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x44);
}

M2C_UNK pls2e_set(PLW *, M2C_UNK);
void pl2e_sp81(PLW *wk);
void pl2e_sp81(PLW *wk) {
    PLW *temp_s0;
    u8 *p;
    u8 temp_v1;

    temp_s0 = wk->opp;
    p = wk->unk_3C0;
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            p[0] = 0xA;
            wk->vel_x = 0x70000;
            wk->vel_y = 0;
            wk->acc_x = 0;
            wk->acc_y = 0;
            break;
        case 1:
            p[0] = 0x1E;
            wk->vel_x = 0x88000;
            wk->vel_y = 0;
            wk->acc_x = 0;
            wk->acc_y = 0;
            break;
        case 2:
            p[0] = 0x1E;
            wk->vel_x = 0xA0000;
            wk->vel_y = 0;
            wk->acc_x = 0;
            wk->acc_y = 0;
            break;
        }
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x47);
        if ((temp_s0->air_flag != 0) || (wk->target_dist >= 0x40)) {
            if (wk->dir == 0) {
                wk->pos_x = wk->pos_x - 0x3F;
            } else {
                wk->pos_x = wk->pos_x + 0x3F;
            }
        }
        pls2e_set(wk, 5);
        return;
    }
    pl_char_move(wk);
}

void pl2e_sp82(PLW *wk);
void pl2e_sp82(PLW *wk) {
    u8 *p = &wk->unk_3C0[0];
    pl_rate_add_x();
    *p -= 1;
    if (*p == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x4B);
        return;
    }
    if (catch_check(wk, 0x26) == 1) {
        ok_catch(wk);
        pl_catch_sd(wk);
        wk->step = 4;
        pl_char_set(wk, ANIM_KIND_SP, 0x4A);
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        pls2e_set(wk, 6);
    }
}

void pl2e_sp84();
void pl2e_sp84(PLW *wk) {
    u8 temp_v1;

    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        pls2e_set(wk, 4);
    }
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            catch_out(wk, 0x43);
            break;
        case 1:
            catch_out(wk, 0x62);
            break;
        case 2:
            catch_out(wk, 0x44);
            break;
        }
        ef_bomb_set(wk, -0x42, 0x83);
    }
}

extern void (*pl2e_sp9_tbl__914[])();
void pl2e_sp9();
void pl2e_sp9(PLW *wk) {
    pl2e_sp9_tbl__914[wk->step]();
}

void pl2e_sp90();
void pl2e_sp90(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2D);
}

void pl2e_sp91();
void pl2e_sp91(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x2A, 0x76);
    }
    pl_char_move(wk);
}

void pl2e_sp92();
void pl2e_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
    if (wk->frm_03 == 3) {
        wk->frm_03 = 2;
    }
}

void pl2e_sp93();
void pl2e_sp93(PLW *wk) {
    s8 temp_a2;

    if ((s8) wk->frm_flags < 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->vel_x = 0x10000;
        wk->vel_y = 0x60000;
        wk->acc_x = 0;
        wk->acc_y = -0x4000;
        if (wk->strength == 2) {
            wk->vel_y = 0x50000;
        }
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x30);
        return;
    }
    pl_char_move(wk);
}

void pl2e_sp94();
void pl2e_sp94(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->air_flag = 1;
        pl_rate_add();
        if (wk->vel_y <= 0) {
            if (wk->strength == 2) {
                wk->step = 7;
                pl_char_set(wk, ANIM_KIND_SP, 0x35);
                wk->vel_x = 0x38000;
                wk->vel_y = 0x48000;
                wk->acc_x = 0;
                wk->acc_y = -0x4000;
            } else {
                wk->step += 1;
                wk->vel_x = 0x10000;
                wk->acc_x = 0;
                pl_char_set(wk, ANIM_KIND_SP, 0x33);
            }
            rate_x_dir(wk);
        }
    }
    pl_char_move(wk);
}

void pl2e_sp95();
void pl2e_sp95(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x34);
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

void pl2e_sp97();
void pl2e_sp97(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y <= 0) {
        wk->step = 5;
        wk->vel_x = 0x10000;
        wk->acc_x = 0;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

extern void (*pl2e_spa_tbl__969[2])();
void pl2e_spa();
void pl2e_spa(PLW *wk) {
    pl2e_spa_tbl__969[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl2e_spa0();
void pl2e_spa0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x36);
}

extern void (*pl2e_spb_tbl__978[])();
void pl2e_spb();
void pl2e_spb(PLW *wk) {
    pl2e_spb_tbl__978[wk->step]();
}

void pl2e_spb0();
void pl2e_spb0(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0xC000;
    wk->vel_y = 0x70000;
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    pl_char_set(wk, ANIM_KIND_SP, 0x39);
}

void pl2e_spb1();
void pl2e_spb1(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->air_flag = 1;
        pl_rate_dir();
        if (wk->vel_y <= 0) {
            wk->step += 1;
            wk->vel_x = 0x8000;
            pl_char_set(wk, ANIM_KIND_SP, 0x3A);
        }
    }
    pl_char_move(wk);
}

void pl2e_spb2();
void pl2e_spb2(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x3B);
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

extern void (*pl2e_spc_tbl__1001[])();
void pl2e_spc();
void pl2e_spc(PLW *wk) {
    pl2e_spc_tbl__1001[wk->step](wk);
    catch_hosei0(wk);
}

void pl2e_spc0();
void pl2e_spc0(PLW *wk) {
    wk->step += 1;
    wk->unk_022 = wk->dir;
    wk->atck_flag = 0;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x3D);
}

void pl2e_spc1();
void pl2e_spc1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xE, 0x6A);
        wk->vel_x = 0x48000;
        wk->acc_x = 0;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl2e_spc2();
void pl2e_spc2(PLW *wk) {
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

static void pl2e_spc3_ng();
static void pl2e_spc3_ok();
void pl2e_spc3();
void pl2e_spc3(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;
    s8 temp_a0;

    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        pl2e_spc3_ng();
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
                pl2e_spc3_ng(wk);
                return;
            }
            goto block_10;
        }
block_10:
        if (catch_check(wk, 0x57) == 1) {
            pl2e_spc3_ok(wk);
            return;
        }
        pl_char_move(wk);
        return;
    }
    wk->wait_timer = temp_v1_2 - 1;
}

static void pl2e_spc3_ok();
static void pl2e_spc3_ok(PLW *wk) {
    wk->step += 1;
    wk->timer2 = 0x1E;
    pl_char_set(wk, ANIM_KIND_SP, 0x3E);
    ok_catch(wk);
    pl_catch_sd(wk);
}

M2C_UNK pl_land_sd();
static void pl2e_spc3_ng();
static void pl2e_spc3_ng(PLW *wk) {
    wk->step = 7;
    wk->wait_timer = 8;
    pl_land_sd();
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl2e_spc4();
void pl2e_spc4(PLW *wk) {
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
void pl2e_spc5(PLW *wk);
void pl2e_spc5(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;
    s32 temp_s0_2;
    s32 temp_s2;

    temp_s0 = wk->opp;
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        pl_char_move(wk);
        temp_s0->down_flag = 1;
        land_pos_set(temp_s0);
        temp_s2 = (s16) (-0x30 - (Rnd() & 0x1F));
        ef_phit_set(wk, (s32) temp_s2, (s16) ((Rnd() & 0x1F) + 0x20));
        catch_out2(wk, 0x57);
        gouki_mp_off(temp_s0);
        CpSnd_pl_vo_Req(wk, 0x19);
        if (temp_s0->vital < 0) {
            wk->routine_0 = 1;
            wk->routine_1 = 4;
            wk->routine_2 = 2;
            wk->step = 3;
            pls2e_set(wk, 0);
        }
    } else {
        wk->wait_timer += 1;
        if (!(wk->wait_timer & 3)) {
            temp_s0_2 = (s16) (-0x30 - (Rnd() & 0x1F));
            ef_phit_set(wk, (s32) temp_s0_2, (s16) ((Rnd() & 0x1F) + 0x20));
            catch_dm_calc(wk, (s16) ((Rnd() & 1) + 0x55));
        }
    }
}

void pl2e_spc7();
void pl2e_spc7(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl2e_spd_tbl__1076[])();
void pl2e_spd();
void pl2e_spd(PLW *wk) {
    pl2e_spd_tbl__1076[wk->step](wk);
    catch_hosei0(wk);
}

void pl2e_spd0();
void pl2e_spd0(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3F);
}

void pl2e_spd1();
void pl2e_spd1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x14, 0x6C);
    }
    pl_char_move(wk);
}

void pl2e_spd2();
void pl2e_spd2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl2e_spd3();
void pl2e_spd3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        if (wk->hit_flag > 0) {
            wk->step = 5;
            wk->timer = 0;
            wk->timer2 = (s16) (((wk->strength + 1) * 2) + 6);
            ok_catch(wk);
            CpSnd_pl_vo_Req(wk, 0x39);
            pl_char_set(wk, ANIM_KIND_SP, 0x42);
            return;
        }
        wk->step += 1;
    }
}

void pl2e_spd5();
void pl2e_spd5(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    s16 temp_v0;

    fa_wk_1E = (void *)wk;
    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        temp_v0 = fa_wk_1E->v - 1;
        fa_wk_1E->v = temp_v0;
        if ((s16) temp_v0 <= 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x43);
            return;
        }
        wk->frm_03 = 0;
        if (fa_wk_1C->v != 0) {
            fa_wk_1C->v = 0;
        } else {
            fa_wk_1C->v = 1;
        }
        pshl2e_set(wk, 6);
        catch_dm_calc(wk, wk->strength + 0x5B);
    }
}

void pl2e_spd6();
void pl2e_spd6(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl2e_set(wk, 6);
        wk->timer = (s16) (wk->timer ^ 1);
        catch_out(wk, wk->strength + 0x5E);
    }
}

extern void (*pl2e_spe_tbl__1124[])();
void pl2e_spe();
void pl2e_spe(PLW *wk) {
    pl2e_spe_tbl__1124[wk->step]();
}

void pl2e_spe0();
void pl2e_spe0(PLW *wk) {

    wk->step += 1;
    wk->unk_240[5] = 1;
    wk->atck_flag = 0;
    if ((u8) wk->is_kick == 0) {
        wk->vel_x = 0xB8000;
    } else {
        wk->vel_x = 0x80000;
    }
    wk->acc_x = -0x3000;
    ef_zanzo_set((s32) wk, 3);
    pl_char_set(wk, ANIM_KIND_SP, 0x4C);
}

void pl2e_spe1();
void pl2e_spe1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pl2e_spe2(wk);
        return;
    }
    pl_char_move(wk);
}

void pl2e_spe2(PLW *wk) {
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

extern void (*pl2e_jnage_tbl__1168[2])();
extern void (*pl2e_nage_tbl__1167[])();
void pl2e_nage();
void pl2e_nage(PLW *wk) {
    if (wk->unk_1DA[2] != 2) {
        pl2e_nage_tbl__1167[wk->step]();
        catch_hosei0(wk);
        return;
    }
    pl2e_jnage_tbl__1168[wk->step]();
    catch_hosei0(wk);
}

void pl2e_nage0();
void pl2e_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x37);
        return;
    }
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x38);
}

M2C_UNK pl_bone_sd(PLW *);
void pl2e_nage1();
void pl2e_nage1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        pl_tight_sd(temp_s0);
        pl_bone_sd(temp_s0);
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x41);
            return;
        }
        catch_out(wk, 0x42);
        return;
    }
    pl_char_move(wk);
}

void pl2e_nage2();
void pl2e_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] != 0) {
            wk->dir = (wk->dir + 1) & 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl2e_jnage0();
void pl2e_jnage0(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 4);
    }
    pl_char_move(wk);
}

void pl2e_jnage1();
void pl2e_jnage1(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}
