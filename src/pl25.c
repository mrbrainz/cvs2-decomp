#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl25_special();
void pl25_win0();
void pl25_spa0();
extern void (*pl25_appear_tbl__72[])();
void pl25_appear();
void pl25_sit_p01();
void pl25_sit_k01();
void pl25_nml_p01();
s32 pl_atck_move();
void pl25_nml_k01();
s32 efct25_set();
void pl25_init();
void em25_special();

void pl25_init(PLW *wk) {
    efct25_set();
}

extern void (*pl25_win_tbl__42[])();
void pl25_win();
void pl25_win(PLW *wk) {
    pl25_win_tbl__42[wk->step]();
}

void pl25_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl25_win1();
void pl25_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_003909F0[];
void pl25_win2();
void pl25_win2(PLW *wk) {

    if (Rnd() & 1) {
        pl_speech(wk, 1);
        wk->timer = 0xBA;
    } else {
        pl_speech(wk, 2);
        wk->timer = 0xA2;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_003909F0 + wk->win_pose) + 0x2C);
}

void pl25_win3();
void pl25_win3(PLW *wk) {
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

void pl25_appear(PLW *wk) {
    pl25_appear_tbl__72[wk->step]();
}

void pl25_appear0();
void pl25_appear0(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if ((wk->slot == Sys->unk_03B[0xD6]) && (temp_a1->char_id != CHAR_BEN)) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl25_appear1();
void pl25_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_speech(wk, 0);
        pl_char_move(wk);
    }
}

void pl25_appear2();
void pl25_appear2(PLW *wk) {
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

extern void (*pl25_nk_tbl__98[])();
extern void (*pl25_np_tbl__97[2])();
extern void (*pl25_sk_tbl__100[])();
extern void (*pl25_sp_tbl__99[2])();
void pl25_atck();
void pl25_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl25_np_tbl__97[wk->step]();
            return;
        }
        pl25_nk_tbl__98[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl25_sp_tbl__99[wk->step]();
        return;
    }
    pl25_sk_tbl__100[wk->step]();
}

void pl25_nml_p00();
void pl25_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x2E) {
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

void pl25_nml_p01(PLW *wk) {
    pl_atck_move();
}

void pl25_nml_k00();
void pl25_nml_k00(void *arg0, s32 arg1) {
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
        var_a1 = 0xB;
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl25_nml_k01(PLW *wk) {
    pl_atck_move();
}

void pl25_nml_k02();
void pl25_nml_k02(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_atck_move();
    if ((wk->hit_flag == 1) && ((wk->jump_type == 1) || (wk->lever_act & 1))) {
        temp_s0->juggle_cnt = 0;
        wk->air_flag = 1;
        wk->jump_type = 1;
        wk->unk_17C[1] = 1;
        pl_jump_set(wk);
    }
}

void pl25_sit_p00();
void pl25_sit_p00(PLW *wk) {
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

void pl25_sit_p01(PLW *wk) {
    pl_atck_move();
}

void pl25_sit_k00();
void pl25_sit_k00(PLW *wk) {
    u8 temp_a1;
    PLW *hp_opp = wk->opp;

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
            wk->hit_flag = 0;
            wk->jump_type = 0;
            hp_opp->juggle_timer = 0;
            pl_atck_nml((s32) wk, NML_ANIM_CLOSE_HK);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

void pl25_sit_k01(PLW *wk) {
    pl_atck_move();
}

void pl25_jatck_set(PLW *wk);
void pl25_jatck_set(PLW *wk) {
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

static s32 cmd_break_ck(s32 arg0);
static s32 cmd_cross_ck(s32 arg0);
s32 cmd_gc25_ck();
static s32 cmd_kick_ck(s32 arg0);
s32 cmd_provoke_ck_002414D0(s32);
static s32 cmd_sp_cross_ck(s32);
static s32 cmd_sp_kick_ck_00240D90(s32 arg0);
static s32 cmd_sp_three_ck(s32 arg0);
static s32 cmd_sp_upper_ck_00240E80(s32 arg0);
static s32 cmd_upper_ck_00240FE0(PLW *arg0);
void pl25_special_ck();
void pl25_special_ck(s32 arg0) {
    if ((cmd_sp_three_ck(arg0) == 0) && (cmd_sp_upper_ck_00240E80(arg0) == 0) && (cmd_sp_kick_ck_00240D90(arg0) == 0) && (cmd_sp_cross_ck(arg0) == 0) && (cmd_upper_ck_00240FE0((PLW *) arg0) == 0) && (cmd_cross_ck(arg0) == 0) && (cmd_break_ck(arg0) == 0) && (cmd_kick_ck(arg0) == 0) && (cmd_provoke_ck_002414D0(arg0) == 0)) {
        cmd_gc25_ck(arg0);
    }
}

s32 cmd_6321463214k_check(s32, s32);
s32 super3_ck(s32);
void pl_com_all_clr(s32, s32);
static s32 cmd_sp_three_ck(s32 arg0) {
    u8 temp_a1;

    if (cmd_6321463214k_check(arg0, arg0 + 0x2F8) == 1) {
        if (super3_ck(arg0) == 1) {
            if (super_ok_ck((PLW *) arg0) == 1) {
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
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_sp_kick_ck_00240D90(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x2F0;
    if (cmd_236236k_check(arg0, temp_s1) == 1) {
        if (super_ck((PLW *) arg0) == 1) {
            if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
                if (super_ok_ck2(arg0) == 1) {
                    pl_super_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 0xB;
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    combo_kick(arg0, temp_s1);
                    return 1;
                }
            } else if (super_ok_ck((PLW *) arg0) == 1) {
                pl_super_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 6;
                M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                combo_kick(arg0, temp_s1);
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_214214p_check(PLW *, s8 *);
static s32 cmd_sp_upper_ck_00240E80(s32 arg0) {
    s32 input_result;
    s8 *temp_s1;

    temp_s1 = (void *) ((s32)arg0 + 0x308);
    input_result = cmd_214214p_check((PLW *)arg0, temp_s1);
    if (input_result == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_sp_cross_ck(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) (arg0 + 0x2E8);
    if (cmd_236236p_check((PLW *) arg0, temp_s1) == 1) {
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

static s32 cmd_upper_ck_00240FE0(PLW *arg0) {
    s32 temp_s0;

    temp_s0 = (s32)arg0 + 0x2C8;
    if (cmd_623p_check(arg0, temp_s0) == 1) {
        if ((arg0->shell_cnt == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set(arg0);
            arg0->sp_id = SP_KSK_LIGHTNING_UPPER;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) arg0->opp_dir;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            arg0->shl_hit = 0;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_cross_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C0;
    if (cmd_236p_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
                if (pl_sp_ok_ck(arg0) == 1) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 0;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    pl_sp_punch(arg0, temp_s0);
                    return 1;
                }
            } else if ((M2C_FIELD(arg0, s16 *, 0x42) > (M2C_FIELD(arg0, s16 *, 0x20E) + 0x30)) && (pl_sp_ok_ck2(arg0) == 1)) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 2;
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                pl_sp_punch(arg0, temp_s0);
                return 1;
            }
        }
    }
    return 0;
}

static s32 cmd_break_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_214p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x3;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

s32 cmd_236k_check(s32, s32);
static s32 cmd_kick_ck(s32 arg0) {
    PLW *w = (PLW *)arg0;
    s32 c;
    PLW *o;
    s8 a;

    c = arg0 + 0x2E0;
    o = w->opp;
    if (cmd_236k_check(arg0, c) == 1) {
        a = w->routine_0;
        if (a == 1) {
            if (w->routine_1 == 0 && w->routine_2 == 7 && w->shl_hit != 0 && w->frm_02 != 0 && (u16)w->sp_id == SP_KSK_LIGHTNING_UPPER) {
                pl_special_set(w);
                w->sp_id = SP_KSK_SHADOW_CUT_KICK;
                w->atck_flag = 1;
                o->juggle_cnt = 0;
                w->timer = 1;
                pl_sp_kick(w, c);
                return 1;
            }
        }
        if (a == 1) {
            if (w->routine_1 == 0 && w->routine_2 == 8 && w->shl_hit != 0 && w->air_flag != 0 && w->frm_02 != 0 && (u16)w->sp_id == SP_KSK_SUPER_SHADOW_CUT_KICK) {
                pl_special_set(w);
                w->sp_id = SP_KSK_SHADOW_CUT_KICK;
                w->atck_flag = 1;
                o->juggle_cnt = 0;
                w->timer = 2;
                pl_sp_kick(w, c);
                return 1;
            }
        }
        if (a == 1 && w->routine_1 == 0 && w->routine_2 == 8 && w->shl_hit != 0 && w->air_flag != 0 && w->frm_02 != 0 && (u16)w->sp_id == SP_KSK_SUPER_SHADOW_CUT_KICK_AIR) {
            pl_special_set(w);
            w->sp_id = SP_KSK_SHADOW_CUT_KICK;
            w->atck_flag = 1;
            o->juggle_cnt = 0;
            w->timer = 2;
            pl_sp_kick(w, c);
            return 1;
        }
        if (w->air_flag != 0) {
            if (w->pos_y > w->ground_y + 0x30 && pl_sp_ok_ck2(arg0) == 1) {
                pl_special_set(w);
                w->sp_id = SP_KSK_SHADOW_CUT_KICK;
                w->atck_flag = 1;
                w->timer = 3;
                pl_sp_kick(w, c);
                return 1;
            }
        } else if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set(w);
            w->sp_id = SP_KSK_SHADOW_CUT_KICK;
            w->atck_flag = 1;
            w->dir = w->opp_dir;
            w->timer = 0;
            pl_sp_kick(w, c);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_002414D0(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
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
s32 cmd_gc25_ck(s32 arg0) {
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

s32 em_super_ck();
s32 em_super3_ck();
s32 em25_special_ck(PLW *wk);
s32 em25_special_ck(PLW *wk) {
    u16 temp_v0;

    temp_v0 = (u16) wk->sp_id;
    switch (temp_v0) {
    case 8:
        wk->atck_flag = 0;
    case 4:
        wk->timer = 0;
    case 3:
        return 1;
    case 0:
    case 1:
    case 2:
        if (wk->shell_cnt != 0) {
            break;
        }
        return 1;
    case 5:
    case 9:
        if (wk->shell_cnt != 0) {
            break;
        }
        return em_super_ck();
    case 6:
        return em_super_ck();
    case 7:
        return em_super3_ck();
    }
    return 0;
}

void em25_special(PLW *wk) {
    pl25_special(wk);
}

extern void (*pl25_sp_tbl__407[])();
void pl25_special(PLW *wk) {
    pl25_sp_tbl__407[(u16) wk->sp_id]();
}

extern void (*pl25_sp0_tbl__412[])();
void pl25_sp0();
void pl25_sp0(PLW *wk) {
    pl25_sp0_tbl__412[wk->step]();
}

void pl25_sp00();
void pl25_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
}

M2C_UNK pshl25_set(PLW *, M2C_UNK, M2C_UNK);
void pl25_sp01();
void pl25_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl25_set(wk, 0, 0);
    }
}

extern void (*pl25_sp1_tbl__427[])();
void pl25_sp1();
void pl25_sp1(PLW *wk) {
    pl25_sp1_tbl__427[wk->step]();
}

void pl25_sp10();
void pl25_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
}

void pl25_sp11();
void pl25_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl25_set(wk, 1, 0);
    }
}

void pl25_sp12(PLW *wk);
void pl25_sp12(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) { pl_to_normal(wk); return; }
}

extern void (*pl25_sp2_tbl__448[])();
void pl25_sp2();
void pl25_sp2(PLW *wk) {
    pl25_sp2_tbl__448[wk->step]();
}

void pl25_sp20();
void pl25_sp20(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

void pl25_sp21();
void pl25_sp21(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        pshl25_set(wk, 2, 0);
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x5000;
    }
}

void pl25_sp22();
void pl25_sp22(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
    }
}

extern void (*pl25_sp3_tbl__471[])();
void pl25_sp3();
void pl25_sp3(PLW *wk) {
    pl25_sp3_tbl__471[wk->step]();
}

void pl25_sp30();
void pl25_sp30(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
}

M2C_UNK pls25_set(PLW *, M2C_UNK, M2C_UNK);
M2C_UNK pls25_set(PLW *, M2C_UNK, M2C_UNK);
void pl25_sp31(PLW *wk);
void pl25_sp31(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->hit_flag = 0;
        wk->air_flag = 1;
        pls25_set(wk, 2, 0);
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x5800;

        switch (wk->strength) {
        case 0:
            wk->vel_x = 0x20000;
            break;
        case 1:
            wk->vel_x = 0x30000;
            break;
        case 2:
            wk->vel_x = 0x40000;
            break;
        default:
            break;
        }
    }
}

void pl25_sp32();
void pl25_sp32(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir_x(wk);
    if (wk->vel_x < 0) {
        wk->acc_x = 0;
        wk->vel_x = 0;
    }
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
    }
}

extern void (*pl25_sp4_tbl__498[])();
void pl25_sp4();
void pl25_sp4(PLW *wk) {
    pl25_sp4_tbl__498[wk->step]();
}

void pl25_sp40();
void pl25_sp40(PLW *wk) {
    s16 temp_a0;

    wk->step += 1;
    super_add(wk, 4);
    temp_a0 = wk->timer;
    switch (temp_a0) {                              /* irregular */
    case 0:
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
        break;
    case 1:
        pl_char_set(wk, ANIM_KIND_SP, 0x2B);
        break;
    case 2:
        pl_char_set(wk, ANIM_KIND_SP, 0x2C);
        break;
    case 3:
        wk->step = 4;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2D);
        break;
    }
}

void pl25_sp41(PLW *wk) {
    s32 timer;
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        wk->vel_x = 0x280000;
        wk->acc_x = 0;
        pl_rate_dir_x(wk);
    }
    if (wk->frm_03 == 0) {
        wk->step++;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        wk->acc_x = 0;
        timer = wk->timer;
        if (timer == 0) {
            temp_a0 = wk->strength;
            switch (temp_a0) {
            case 0:
                wk->vel_x = 0;
                wk->vel_y = 0x60000;
                wk->acc_y = -0x6000;
                break;
            case 1:
                wk->vel_x = 0x8000;
                wk->vel_y = 0x70000;
                wk->acc_y = -0x6000;
                break;
            case 2:
                wk->vel_x = 0x10000;
                wk->vel_y = 0x80000;
                wk->acc_y = -0x6000;
                break;
            }
        } else {
            if ((s16)timer == 1) {
                wk->vel_x = 0x8000;
                wk->vel_y = 0x70000;
                wk->acc_y = -0x6000;
            } else if ((s16)timer == 2) {
                wk->vel_x = 0x8000;
                wk->vel_y = 0x20000;
                wk->acc_y = -0x6000;
            }
        }
    }
}

void pl25_sp42();
void pl25_sp42(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir_x(wk);
    pl_rate_add_y(wk);
    if (wk->vel_y < 0) {
        wk->acc_x = 0;
        wk->vel_x = 0;
    }
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        pls25_set(wk, 1, 0x14);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
    }
}

void pl25_sp44();
void pl25_sp44(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 3;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
        return;
    }
    if (wk->frm_03 == 0) {
        wk->step = 2;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        wk->acc_x = 0;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0;
            wk->vel_y = 0x40000;
            wk->acc_y = -0x6000;
block_10:;
            break;
        case 1:
            wk->vel_x = 0;
            wk->vel_y = 0x58000;
            wk->acc_y = -0x6000;
            goto block_10;
        case 2:
            wk->vel_x = 0;
            wk->vel_y = 0x70000;
            wk->acc_y = -0x6000;
            goto block_10;
        }
    }
}

extern void (*pl25_sp5_tbl__556[])();
void pl25_sp5();
void pl25_sp5(PLW *wk) {
    pl25_sp5_tbl__556[wk->step]();
}

M2C_UNK combo_calc();
void pl25_sp50();
void pl25_sp50(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x1B);
}

void pl25_sp51();
void pl25_sp51(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x22, 0x36);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl25_sp52();
void pl25_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl25_sp53();
void pl25_sp53(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            pshl25_set(wk, 7, 0);
            pshl25_set(wk, 7, 1);
            pshl25_set(wk, 7, 2);
            pshl25_set(wk, 7, 3);
            return;
        case 1:
            pshl25_set(wk, 7, 0);
            pshl25_set(wk, 7, 1);
            pshl25_set(wk, 7, 2);
            pshl25_set(wk, 7, 3);
            pshl25_set(wk, 7, 4);
            return;
        case 2:
            pshl25_set(wk, 7, 0);
            pshl25_set(wk, 7, 1);
            pshl25_set(wk, 7, 2);
            pshl25_set(wk, 7, 3);
            pshl25_set(wk, 7, 4);
            pshl25_set(wk, 7, 5);
            break;
        }
    }
}

extern void (*pl25_sp6_tbl__587[])();
void pl25_sp6();
void pl25_sp6(PLW *wk) {
    pl25_sp6_tbl__587[wk->step]();
}

void pl25_sp60();
void pl25_sp60(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
}

void pl25_sp61();
void pl25_sp61(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->shl_hit = 0;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x18, 0xE);
    }
    pl_char_move(wk);
}

void pl25_sp62();
void pl25_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl25_sp63();
void pl25_sp63(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->frm_03 = 0;
        wk->shl_hit = 0;
        wk->vel_x = 0x20000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x8000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pls25_set(wk, 1, 0x1B);
    }
}

void pl25_sp64();
void pl25_sp64(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->frm_03 = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_move(wk);
    }
}

void pl25_sp65();
void pl25_sp65(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->frm_03 = 0;
        wk->vel_x = 0x280000;
        wk->acc_x = 0;
        pl_rate_dir_x(wk);
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x4000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pls25_set(wk, 1, 0x24);
    }
}

void pl25_sp66();
void pl25_sp66(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pshl25_set(wk, 6, 0);
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x5000;
    }
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
    }
}

extern void (*pl25_sp7_tbl__640[])();
void pl25_sp7();
void pl25_sp7(PLW *wk) {
    pl25_sp7_tbl__640[wk->step]();
}

void pl25_sp70();
void pl25_sp70(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    wk->step += 1;
    wk->strength = 2;
    if (temp_a1->juggle_timer != 0) {
        temp_a1->juggle_timer = 0;
        temp_a1->juggle_cnt = 1;
    }
    combo_calc(wk, temp_a1);
    pl_char_set(wk, ANIM_KIND_SP, 0x27);
}

void pl25_sp71();
void pl25_sp71(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x20, 0x58);
    }
    pl_char_move(wk);
}

void pl25_sp72();
void pl25_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl25_sp73();
void pl25_sp73(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((wk->frm_03 != 0) && (wk->hit_flag == 1)) {
        wk->step += 1;
        ok_catch(wk);
        wk->unk_1B1[1] = 1;
        temp_s0->air_flag = 0;
        temp_s0->down_flag = 0;
        temp_s0->crouch = 0;
        temp_s0->juggle_cnt = 0;
        land_pos_set(temp_s0);
        pl_char_set(wk, ANIM_KIND_SP, 0x28);
        wk->vel_x = 0x20000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

extern s32 scroll_work[];
void pl25_sp74(PLW *wk);
void pl25_sp74(PLW *wk) {
    PLW *temp_s0;
    s32 temp_v1;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->dir == 0) {
            temp_v1 = (scroll_work[1] + 0x800000) - wk->pos_fx_x;
            wk->vel_x = temp_v1 / 32;
        } else {
            temp_v1 = (scroll_work[1] + 0xFF800000) - wk->pos_fx_x;
            wk->vel_x = temp_v1 / 32;
        }
        wk->acc_x = 0;
        wk->vel_y = 0xA0000;
        wk->acc_y = -0xA000;
        ef_phit_sup_set(wk, -0x68, 0x6E);
        pl_kick0_sd(temp_s0);
        catch_out(wk, 0x1F);
    }
}

void pl25_sp75(PLW *wk);
void pl25_sp75(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        if (wk->dir != 0) {
            temp_s0->vel_x = (scroll_work[1] + 0x500000 - temp_s0->pos_fx_x) / 64;
        } else {
            temp_s0->vel_x = (scroll_work[1] + (s32)0xFFB00000 - temp_s0->pos_fx_x) / 64;
        }
        temp_s0->vel_y = 0xC0000;
        temp_s0->acc_y = -0x5000;
        temp_s0->acc_x = 0;
    }
    if (wk->frm_03 != 0) {
        pl_jump_sub(wk);
        return;
    }
    wk->step += 1;
    land_pos_set(wk);
    land_pos_set(temp_s0);
    temp_s0->pos_fx_y += 0xD00000;
    temp_s0->pos_fx_x = scroll_work[1];
    if (wk->dir != 0) {
        temp_s0->pos_fx_x += 0x500000;
    } else {
        temp_s0->pos_fx_x += (s32)0xFFB00000;
    }
    temp_s0->vel_y = 0;
    temp_s0->acc_y = -0x6000;
    temp_s0->vel_x = 0;
    temp_s0->acc_x = 0;
    pshl25_set(wk, 3, 0);
}

void pl25_sp76();
void pl25_sp76(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        pshl25_set(wk, 4, 0);
    }
}

void pl25_sp77(PLW *wk);
void pl25_sp77(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->frm_03 = 0;
        if (wk->dir != 0) {
            wk->vel_x = (s32)((f32) (temp_s1->pos_fx_x - wk->pos_fx_x) - (4194304.0f * wk->scale_x)) / 34;
        } else {
            wk->vel_x = (s32)((4194304.0f * wk->scale_x) + (f32) (temp_s1->pos_fx_x - wk->pos_fx_x)) / 34;
        }
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x6000;
    }
}

void pl25_sp78();
void pl25_sp78(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_move(wk);
    }
}

extern void (*pl25_sp8_tbl__727[2])();
void pl25_sp8();
void pl25_sp8(PLW *wk) {
    pl25_sp8_tbl__727[wk->step]();
}

void pl25_sp80();
void pl25_sp80(PLW *wk) {

    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    if (!(Rnd() & 1)) {
        CpSnd_pl_vo_Req(wk, 0x10);
        wk->timer = 0x60;
    } else {
        CpSnd_pl_vo_Req(wk, 0x11);
        wk->timer = 0x4E;
    }
    provoke_gauge_up(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

void pl25_sp81();
void pl25_sp81(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1C->v;
    if (temp_v1 <= 0) {
        if ((s8) wk->frm_flags < 0) {
            pl_to_normal(wk);
        }
    } else {
        fa_wk_1C->v = (s16) (temp_v1 - 1);
    }
}

extern void (*pl25_sp9_tbl__748[])();
void pl25_sp9();
void pl25_sp9(PLW *wk) {
    pl25_sp9_tbl__748[wk->step]();
}

void pl25_sp90();
void pl25_sp90(PLW *wk) {
    wk->step += 1;
    wk->shl_hit = 0;
    wk->jump_type = 0;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x1E);
}

void pl25_sp91();
void pl25_sp91(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xA, 0x3A);
    }
    pl_char_move(wk);
}

void pl25_sp92();
void pl25_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl25_sp93();
void pl25_sp93(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl25_set(wk, 5, 0);
    }
}

void pl25_sp94();
void pl25_sp94(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((wk->shl_hit == 2) && ((wk->jump_type == 1) || (wk->lever_act & 1))) {
        temp_s0->juggle_cnt = 0;
        wk->air_flag = 1;
        wk->jump_type = 1;
        wk->unk_17C[1] = 1;
        pl_jump_set(wk);
    }
}

extern void (*pl25_spa_tbl__786[])();
void pl25_spa();
void pl25_spa(PLW *wk) {
    pl25_spa_tbl__786[wk->step]();
}

void pl25_spa0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x29);
}

void pl25_spa1();
void pl25_spa1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        wk->vel_x = 0x280000;
        wk->acc_x = 0;
        pl_rate_dir_x(wk);
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        wk->vel_x = 0x8000;
        wk->acc_x = 0;
        wk->vel_y = 0x70000;
        wk->acc_y = -0x6000;
    }
}

void pl25_spa2();
void pl25_spa2(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir_x(wk);
    pl_rate_add_y(wk);
    if (wk->vel_y < 0) {
        wk->acc_x = 0;
        wk->vel_x = 0;
    }
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        pls25_set(wk, 1, 0x14);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x2A);
    }
}

extern void (*pl25_spb_tbl__813[])();
void pl25_spb();
void pl25_spb(PLW *wk) {
    pl25_spb_tbl__813[wk->step]();
}

void pl25_spb0();
void pl25_spb0(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x30);
}

void pl25_spb1();
void pl25_spb1(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->shl_hit = 0;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x18, 0x50);
    }
    pl_char_move(wk);
}

void pl25_spb2();
void pl25_spb2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl25_spb3();
void pl25_spb3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->shl_hit = 0;
        wk->vel_x = 0x10000;
        wk->acc_x = 0;
        wk->vel_y = 0x30000;
        wk->acc_y = -0x3000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pls25_set(wk, 1, 0x1B);
    }
}

void pl25_spb4();
void pl25_spb4(PLW *wk) {
    u8 temp_v1;

    pl_jump_sub();
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x10000;
            wk->acc_x = 0;
            wk->vel_y = 0x50000;
            wk->acc_y = -0x3000;
block_11:;
            break;
        case 1:
            wk->vel_x = 0x10000;
            wk->acc_x = 0;
            wk->vel_y = 0x58000;
            wk->acc_y = -0x3000;
            goto block_11;
        case 2:
            wk->vel_x = 0x10000;
            wk->acc_x = 0;
            wk->vel_y = 0x60000;
            wk->acc_y = -0x3000;
            goto block_11;
        }
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pls25_set(wk, 1, 0x24);
    }
}

void pl25_spb5();
void pl25_spb5(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pshl25_set(wk, 6, 0);
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x5000;
    }
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
    }
}

extern void (*pl25_nage_tbl__866[])();
void pl25_nage();
void pl25_nage(PLW *wk) {
    pl25_nage_tbl__866[wk->step](wk);
    if (wk->frm_02 == 0) {
        catch_hosei0(wk);
        return;
    }
    catch_hosei1(wk);
}

void pl25_nage0();
void pl25_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 1);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 2);
}

void pl25_nage1();
void pl25_nage1(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->frm_02 = 0;
        ef_phit_set(wk, -0x5E, 0x4E);
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x22);
            return;
        }
        catch_out(wk, 0x23);
        return;
    }
    pl_char_move(wk);
}

void pl25_nage2();
void pl25_nage2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        land_pos_set(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}
