#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl0e_appear2();
extern void (*pl0e_appear_tbl__92[])();
void pl0e_appear();
void pl0e_win0();
void pl0e_sp040();
void pl0e_nage10();
void pl0e_nage00();
void pl0e_appear1();
static s32 cmd_thoron_ck();
static s32 cmd_shell_ck();
void rate0e_run4();
static void pl0e_win_char_move();
void em0e_special();

void pl0e_bat_set(PLW *, u8);
void pl0e_init(PLW *wk);
void pl0e_init(PLW *wk) {
    u8 i;

    wk->unk_196[0] = 1;
    for (i = 0; i < 4; i++) {
        pl0e_bat_set(wk, i);
    }
}

extern void (*pl0e_win_tbl__47[])();
void pl0e_win();
void pl0e_win(PLW *wk) {
    pl0e_win_tbl__47[wk->step]();
}

void pl0e_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl0e_win1();
void pl0e_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__62[];
void pl0e_win2(PLW *wk);
void pl0e_win2(PLW *wk) {
    u8 i;

    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, win_chr_tbl__62[wk->win_pose] + 0x2C);
    wk->acc_x = 0;
    wk->vel_x = 0;
    wk->acc_y = 0;
    wk->vel_y = 0;
    wk->unk_3CA[4] = 0;
    for (i = 4; i < 8; i++) {
        pl0e_bat_set(wk, i);
    }
}

static void pl0e_win_char_move(PLW *wk) {
    score_wait_wait(wk);
}

M2C_UNK pl_jump_sub();
void pl0e_win3(void *arg0);
void pl0e_win3(void *arg0) {
    s8 temp_a0;
    u8 var_a1;
    s8 *temp_a2;
    u8 *temp_v1;

    var_a1 = M2C_FIELD(arg0, u8 *, 0x1D9);
    if (var_a1 != 3) {
        pl0e_win_char_move(arg0);
        return;
    }
    temp_v1 = (void *)((PLW *)arg0)->unk_3C0;
    temp_a0 = M2C_FIELD(arg0, s8 *, 0x3CE);
    temp_a2 = (s8 *)(&((u8 *)temp_v1)[0xE]);
    switch (temp_a0) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s8 *, 0xB3) != 0) {
            *temp_a2 = *temp_a2 + 1;
            M2C_FIELD(arg0, s16 *, 0x1E) = 0x30;
            M2C_FIELD(arg0, s32 *, 0x98) = 0;
            M2C_FIELD(arg0, s32 *, 0x90) = 0;
            M2C_FIELD(arg0, s32 *, 0x94) = 0x14000;
            M2C_FIELD(arg0, s32 *, 0x9C) = -0x600;
        }
        pl_jump_sub(arg0);
        pl0e_win_char_move(arg0);
        break;
    case 1:
        M2C_FIELD(arg0, s16 *, 0x1E) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E) - 1);
        if (M2C_FIELD(arg0, s16 *, 0x1E) <= 0) {
            *temp_a2 = *temp_a2 + 1;
        }
        pl_jump_sub(arg0);
        /* fallthrough */
    case 2:
        pl0e_win_char_move(arg0);
        break;
    }
}

void pl0e_appear(PLW *wk) {
    pl0e_appear_tbl__92[wk->step]();
}

void pl0e_appear0(PLW *wk);
void pl0e_appear0(PLW *wk) {
    u8 var_s1;

    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    var_s1 = 4;
    wk->step += 1;
    for (; var_s1 < 8; var_s1++) {
        pl0e_bat_set(wk, var_s1);
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
    wk->timer = 0x1E;
}

void pl0e_appear1(PLW *wk) {
    wk->step += 1;
    wk->disp_on = 1;
    pl0e_appear2(wk);
}

void pl0e_appear2(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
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
        if (wk->frm_03 != 0) {
            wk->frm_03 = 0;
            if (Rnd() & 1) {
                pl_speech(wk, 0);
                return;
            }
            pl_speech(wk, 1);
        }
    }
}

extern void (*pl0e_jatck_tbl__130[])();
extern void (*pl0e_nk_tbl__127[2])();
extern void (*pl0e_np_tbl__126[2])();
extern void (*pl0e_sk_tbl__129[2])();
extern void (*pl0e_sp_tbl__128[2])();
void pl0e_atck(PLW *wk);
void pl0e_atck(PLW *wk) {
    switch ((u8) wk->unk_1F8[0]) {
    case 0:
        wk->crouch = 0;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl0e_np_tbl__126[wk->step]();
            break;
        }
        pl0e_nk_tbl__127[wk->step]();
        break;
    case 1:
        wk->crouch = 1;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl0e_sp_tbl__128[wk->step]();
            break;
        }
        pl0e_sk_tbl__129[wk->step]();
        break;
    case 2:
        pl0e_jatck_tbl__130[wk->step]();
        break;
    }
}

void pl0e_nml_p00();
void pl0e_nml_p00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v0;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v0 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v0) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x24) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x38) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl0e_nml_k00();
void pl0e_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x36) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl0e_sit_p00();
void pl0e_sit_p00(PLW *wk) {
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

void pl0e_sit_k00();
void pl0e_sit_k00(PLW *wk) {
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

void pl0e_jatck00();
void pl0e_jatck00(PLW *wk) {
    s32 temp_v1;
    s32 var_a1;

    wk->step += 1;
    wk->unk_196[2] = 1;
    wk->unk_3C0[1] = 0;
    wk->acc_y = -0x6800;
    wk->vel_y = wk->vel_y / 2;
    wk->vel_x = wk->vel_x / 2;
    temp_v1 = wk->vel_x;
    var_a1 = 0xFFFF0000;
    if (temp_v1 >= 0) {
        if (temp_v1 != 0) {
            var_a1 = 0x10000;
            goto block_8;
        }
        if (wk->dir == 0) {
            var_a1 = 0x10000;
block_8:;
        }
    }
    wk->vel_x += var_a1;
}

void pl0e_jatck01();
void pl0e_jatck01(PLW *wk) {
    if (pl0e_land_sub(wk) != 0) {
        wk->step = 3;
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
        pl_char_set(wk, ANIM_KIND_SP, 0x2A);
        return;
    }
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        wk->unk_3C0[1] = (s8) wk->unk_3C0[1] + 1;
        if ((s8) wk->unk_3C0[1] >= 3) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x29);
        }
    } else {
        pl_char_move(wk);
    }
}

void pl0e_jatck02();
void pl0e_jatck02(PLW *wk) {
    if (pl0e_land_sub(wk) != 0) {
        wk->step = 3;
        wk->crouch = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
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
        pl_char_set(wk, ANIM_KIND_SP, 0x2A);
        return;
    }
    pl_char_move(wk);
}

void pl0e_jatck03();
void pl0e_jatck03(PLW *wk) {
    struct { s8 p[0x1fc]; s16 v; } *fa_wk_1FC;
    s16 temp_v1;

    fa_wk_1FC = (void *)wk;
    temp_v1 = fa_wk_1FC->v;
    if (temp_v1 != 0) {
        fa_wk_1FC->v = (s16) (temp_v1 - 1);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        if (pl_sit_ck() == 1) {
            pl_to_sit(wk);
            return;
        }
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

void pl0e_jatck_set(PLW *wk);
void pl0e_jatck_set(PLW *wk) {
    u16 temp_a1;
    u8 temp_a1_3;

    if (wk->is_cpu != 0) {
        temp_a1 = (u16) wk->em_arg0;
        if (temp_a1 & 0x800) {
            switch (temp_a1 & 0xFF) {
            case 0x20:
                wk->sp_id = SP_MOR_SOUL_FIST_AIR;
                wk->routine_0 = 1;
                wk->routine_1 = 0;
                wk->routine_2 = 7;
                wk->step = 0;
                em0e_special(wk);
                return;
            }
        }
    }
    wk->step = 3;
    temp_a1_3 = wk->strength;
    if ((temp_a1_3 == 2) && ((u8) wk->is_kick != 0) && (wk->lever_act & 2) && ((wk->ground_y + 0x20) < wk->pos_y)) {
        pl_atck_nml(wk, 0x1E);
        wk->unk_1F8[0] = 2;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 0;
        return;
    }
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            switch (temp_a1_3) {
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
            switch (temp_a1_3) {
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
        switch (temp_a1_3) {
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

static s32 cmd_blade_ck(s32 arg0);
static s32 cmd_dark_ck(PLW *arg0);
static s32 cmd_esblade_ck(s32 arg0);
static s32 cmd_esfist_ck(s32 arg0);
static s32 cmd_fist_ck(s32 arg0);
s32 cmd_gc0e_ck();
s32 cmd_provoke_ck_001F35D0(s32);
static s32 cmd_val_ck(s32 arg0);
static s32 cmd_vector_ck(s32 arg0);
void pl0e_special_ck();
void pl0e_special_ck(s32 arg0) {
    if ((cmd_dark_ck((PLW *) arg0) == 0) && (cmd_thoron_ck(arg0) == 0) && (cmd_esfist_ck(arg0) == 0) && (cmd_esblade_ck(arg0) == 0) && (cmd_val_ck(arg0) == 0) && (cmd_vector_ck(arg0) == 0) && (cmd_blade_ck(arg0) == 0) && (cmd_fist_ck(arg0) == 0) && (cmd_shell_ck(arg0) == 0) && (cmd_provoke_ck_001F35D0(arg0) == 0)) {
        cmd_gc0e_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc0e_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 0xE;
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

static s32 cmd_esfist_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x2C0);
    if (cmd_23623p_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
                if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck2(arg0) == 1)) {
                    if (M2C_FIELD(arg0, s8 *, 6) == 0x10) {
                        M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    }
                    pl_super_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 9;
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    combo_punch((PLW *) arg0, temp_s0);
                    return 1;
                }
            } else {
                if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
                    pl_super_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 0;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    combo_punch((PLW *) arg0, temp_s0);
                    return 1;
                }
            }
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_esblade_ck(s32 arg0) {
    s32 temp_s0;
    s32 temp_v0;

    temp_s0 = arg0 + 0x328;
    temp_v0 = cmd_23623k_check(arg0, temp_s0);
    if (temp_v0 == 1) {
        if ((super_ck((PLW *)arg0) == 1) && (super_ok_ck((PLW *)arg0) == 1)) {
            pl_super_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xD;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8)M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_vector_ck(s32 arg0) {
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

static s32 cmd_val_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F8;
    if (cmd_63214k_check(arg0, temp_s0) == 1) {
        if (super_ck((PLW *) arg0) == 1) {
            if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
                if (super_ok_ck2(arg0) == 1) {
                    if (M2C_FIELD(arg0, s8 *, 6) == 0x10) {
                        M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    }
                    pl_super_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 7;
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    combo_kick(arg0, temp_s0);
                    return 1;
                }
            } else {
                if (super_ok_ck((PLW *) arg0) == 1) {
                    pl_super_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 7;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    combo_kick(arg0, temp_s0);
                    return 1;
                }
            }
        }
    }
    return 0;
}

static s32 cmd_blade_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_623p_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_fist_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C8;
    if (cmd_236p_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
                if (pl_sp_ok_ck2(arg0) == 1) {
                    if (M2C_FIELD(arg0, s8 *, 6) == 0x10) {
                        M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    }
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 2;
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    pl_sp_punch(arg0, temp_s0);
                    return 1;
                }
            } else {
                if (pl_sp_ok_ck(arg0) == 1) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 1;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    pl_sp_punch(arg0, temp_s0);
                    return 1;
                }
            }
        }
    }
    return 0;
}

static s32 cmd_thoron_ck(void) {
    return 0;
}

s32 pl_btn_ck(PLW *);
s32 pl_btn_ck2(PLW *);
s32 super3_ck(PLW *);
static s32 cmd_dark_ck(PLW *arg0) {
    if (btn_aa6cd_check(arg0, (u8 *)arg0 + 0x2F0) == 1) {
        if (super3_ck(arg0) == 1) {
            if (arg0->air_flag == 0) {
                if (pl_btn_ck(arg0) == 1) {
                    pl_super_set(arg0);
                    arg0->sp_id = SP_MOR_DARKNESS_ILLUSION;
                    arg0->atck_flag = 1;
                    arg0->strength = 2;
                    arg0->dir = (s8) arg0->opp_dir;
                    pl_com_all_clr(arg0);
                    return 1;
                }
            } else if (pl_btn_ck2(arg0) == 1) {
                if (arg0->routine_2 == 0x10) {
                    arg0->dir = (s8) arg0->opp_dir;
                }
                pl_super_set(arg0);
                arg0->sp_id = SP_MOR_DARKNESS_ILLUSION;
                arg0->atck_flag = 1;
                arg0->strength = 2;
                pl_com_all_clr(arg0);
                return 1;
            }
        }
    }
    return 0;
}

static s32 cmd_shell_ck(void) {
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_001F35D0(s32 arg0) {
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

s32 em0e_special_ck(PLW *arg0);
s32 em0e_special_ck(PLW *arg0) {
    u16 temp_v1;

    temp_v1 = arg0->sp_id;
    switch (temp_v1) {
    case 4:
        if (catch_check(arg0, 0x17) == 1) {
            return 1;
        }
        break;
    case 7:
        if (em_super_ck(arg0) != 0) {
            arg0->sp_id = 0xC;
            return 1;
        }
        break;
    case 10:
        arg0->atck_flag = 0;
        /* fallthrough */
    case 3:
        return 1;
    case 1:
        if (arg0->shell_cnt == 0) {
            return 1;
        }
        break;
    case 6:
        if (em_super3_ck(arg0) == 1) {
            return 1;
        }
        break;
    case 5:
        if ((arg0->air_flag != 0) && ((arg0->pos_y - arg0->ground_y) >= 0x18)) {
            return 1;
        }
        break;
    }
    return 0;
}

extern void (*pl0e_sp_tbl__483[])();
void pl0e_special();
void pl0e_special(PLW *wk) {
    pl0e_sp_tbl__483[(u16) wk->sp_id]();
}

void em0e_special(PLW *wk) {
    pl0e_special(wk);
}

extern void (*pl0e_sp0_tbl__498[])();
void pl0e_sp00();
void pl0e_sp00(PLW *wk) {
    pl0e_sp0_tbl__498[wk->step]();
}

M2C_UNK combo_calc();
void pl0e_sp000();
void pl0e_sp000(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x33);
}

void pl0e_sp001();
void pl0e_sp001(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x2A, 0x4E);
    }
    pl_char_move(wk);
}

M2C_UNK shl_super_time_set(PLW *);
void pl0e_sp002();
void pl0e_sp002(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
    }
}

s32 pshl0e_es_set(PLW *);
void pl0e_sp003();
void pl0e_sp003(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (pshl0e_es_set(wk) != 0) {
            wk->shell_cnt += 1;
        }
    }
}

extern void (*pl0e_sp09_tbl__527[])();
void pl0e_sp09();
void pl0e_sp09(PLW *wk) {
    pl0e_sp09_tbl__527[wk->step]();
}

void pl0e_sp090();
void pl0e_sp090(PLW *wk) {

    wk->step += 1;
    wk->vel_x = wk->vel_x / 8;
    wk->acc_x = wk->acc_x / 8;
    wk->vel_y = wk->vel_y / 8;
    wk->acc_y = wk->acc_y / 8;
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x36);
}

void pl0e_sp091();
void pl0e_sp091(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 9, 0x69);
    }
    pl_char_move(wk);
}

void pl0e_sp092();
void pl0e_sp092(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
    }
}

s32 pshl0e_esj_set();
void pl0e_sp093();
void pl0e_sp093(PLW *wk) {

    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        if (pshl0e_esj_set() != 0) {
            wk->shell_cnt += 1;
        }
        if (wk->dir != 0) {
            wk->vel_x = -0x10000;
            wk->acc_x = 0x400;
        } else {
            wk->vel_x = 0x10000;
            wk->acc_x = -0x400;
        }
        wk->vel_y = 0x38000;
        wk->acc_y = -0x3000;
        return;
    }
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        pl_rate_clr(wk);
    }
}

void pl0e_sp094();
void pl0e_sp094(PLW *wk) {
    if (pl0e_land_sub(wk) != 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x3A);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0e_sp0_tbl__573[])();
void pl0e_sp01();
void pl0e_sp01(PLW *wk) {
    pl0e_sp0_tbl__573[wk->step]();
}

void pl0e_sp010();
void pl0e_sp010(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
}

s32 pshl0e_00_set(PLW *);
void pl0e_sp011();
void pl0e_sp011(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (pshl0e_00_set(wk) != 0) {
            wk->shell_cnt += 1;
        }
    }
}

extern void (*pl0e_sp020_tbl__590[])();
void pl0e_sp02();
void pl0e_sp02(PLW *wk) {
    pl0e_sp020_tbl__590[wk->step]();
}

void pl0e_sp020();
void pl0e_sp020(PLW *wk) {
    s32 temp_s0;

    temp_s0 = wk->strength + 6;
    wk->step += 1;
    wk->vel_x = wk->vel_x / 8;
    wk->acc_x = wk->acc_x / 8;
    wk->vel_y = wk->vel_y / 8;
    wk->acc_y = wk->acc_y / 8;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, temp_s0);
}

s32 pshl0e_01_set();
void pl0e_sp021();
void pl0e_sp021(PLW *wk) {

    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        if (pshl0e_01_set() != 0) {
            wk->shell_cnt += 1;
        }
        if (wk->dir != 0) {
            wk->vel_x = -0x10000;
            wk->acc_x = 0x400;
        } else {
            wk->vel_x = 0x10000;
            wk->acc_x = -0x400;
        }
        wk->vel_y = 0x38000;
        wk->acc_y = -0x3000;
        return;
    }
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        pl_rate_clr(wk);
    }
}

static s32 pl0e_land_sub(PLW *wk);
void pl0e_sp022();
void pl0e_sp022(PLW *arg0) {
    if (pl0e_land_sub(arg0) != 0) {
        arg0->step = 3;
        return;
    }
    pl_char_move(arg0);
}

extern void (*pl0e_sp03_tbl__624[])();
void pl0e_sp03();
void pl0e_sp03(PLW *wk) {
    pl0e_sp03_tbl__624[wk->step]();
}

extern u8 blade_rate_tbl__629[];
void pl0e_sp030();
void pl0e_sp030(PLW *wk) {
    void *temp_v1;

    wk->step += 1;
    temp_v1 = (u8 *)blade_rate_tbl__629 + (wk->strength * 0x10);
    wk->vel_x = M2C_FIELD(temp_v1, s32 *, 0);
    wk->acc_x = M2C_FIELD(temp_v1, s32 *, 4);
    wk->vel_y = M2C_FIELD(temp_v1, s32 *, 8);
    wk->acc_y = M2C_FIELD(temp_v1, s32 *, 0xC);
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
    CpSnd_cm_vo_Req(wk, 0x3D);
}

void pl0e_sp031();
void pl0e_sp031(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 < 0) {
            wk->step += 1;
            wk->air_flag = 1;
            ef_jmp_set(wk);
            if (wk->dir != 0) {
                wk->pos_x += 0x1D;
                return;
            }
            wk->pos_x -= 0x1D;
            return;
        }
        wk->frm_03 = 0;
    }
}

void pl0e_sp032();
void pl0e_sp032(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
    pl_jump_sub(wk);
    if (wk->vel_y <= 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
    pl_char_move(wk);
}

void pl0e_sp033();
void pl0e_sp033(PLW *wk) {

    pl_jump_sub();
    if (wk->vel_y <= 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = wk->vel_x / 64;
        wk->acc_x = -wk->vel_x;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
        return;
    }
    pl_char_move(wk);
}

void pl0e_sp034();
void pl0e_sp034(PLW *wk) {
    if (pl0e_land_sub(wk) != 0) {
        wk->step += 1;
        wk->timer = 6;
        wk->atck_flag = 0;
        return;
    }
    pl_char_move(wk);
    if (wk->vel_y <= 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
}

void pl0e_sp035();
void pl0e_sp035(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
    if (wk->timer == 0) {
        pl_to_normal();
    }
}

extern void (*pl0e_sp040_tbl__682[])();
void pl0e_sp04();
void pl0e_sp04(PLW *wk) {
    pl0e_sp040_tbl__682[wk->step](wk);
    catch_hosei0(wk);
}

void pl0e_sp040(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SYS, 0x36);
}

void pl0e_sp041();
void pl0e_sp041(PLW *wk) {
    if ((s8) wk->frm_flags >= 0) {
        pl_char_move(wk);
        return;
    }
    if (catch_check(wk, 0x17) == 1) {
        wk->step = 3;
        super_add(wk, 4);
        ok_catch(wk);
        pl_catch_sd(wk);
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x38);
    pl_suka_vc(wk);
}

void pl0e_sp042();
void pl0e_sp042(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step = 0xC;
        wk->timer = 0xA;
        return;
    }
    pl_char_move(wk);
}

void pl0e_sp04c();
void pl0e_sp04c(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
    if (wk->timer <= 0) {
        pl_to_normal();
    }
}

void pl0e_sp043();
void pl0e_sp043(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl0e_eff_set(wk, 6, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0xF);
        return;
    }
    pl_char_move(wk);
}

void pl0e_sp044();
void pl0e_sp044(PLW *wk) {

    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        if (wk->dir != 0) {
            wk->vel_x = 0x40000;
            wk->acc_x = -0x1000;
        } else {
            wk->vel_x = -0x40000;
            wk->acc_x = 0x1000;
        }
        wk->vel_y = 0x34000;
        wk->acc_y = -0x1000;
        pl_jump_sub();
        return;
    }
    pl_char_move(wk);
}

void pl0e_sp045(PLW *wk);
void pl0e_sp045(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        if (wk->dir != 0) {
            wk->vel_x = 0x8000;
        } else {
            wk->vel_x = -0x8000;
        }
        wk->vel_y = 0x4000;
        wk->acc_y = 0;
        wk->acc_x = 0;
    }
    pl_jump_sub(wk);
    pl_char_move(wk);
}

void pl0e_sp046(PLW *wk);
void pl0e_sp046(PLW *wk) {
    if ((s8)wk->frm_03 < 0) {
        wk->step += 1;
        if (wk->dir != 0) {
            wk->acc_x = -0x4000;
        } else {
            wk->acc_x = 0x4000;
        }
        wk->vel_x = 0;
        wk->vel_y = 0x1F000;
        wk->acc_y = -0x1000;
        CpSnd_pl_vo_Req(wk, 0x1B);
    }
    pl_jump_sub(wk);
    pl_char_move(wk);
}

void pl0e_sp047();
void pl0e_sp047(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->vel_y = -0x28000;
        wk->acc_y = -0x4000;
    }
    pl_jump_sub(wk);
    pl_char_move(wk);
}

void pl0e_sp048(PLW *wk) {
    pl_jump_sub(wk);
    if (wk->pos_y <= wk->ground_y - 0x20) {
        wk->step += 1;
        wk->pos_y = wk->ground_y - 0x20;
        ef_sp_gr_hit_set(wk, 0, 0x20);
        ef_gr_hit_set(wk, 0, 0x20);
        wk->frm_time = 1;
        catch_dm_calc(wk, 0x41);
        pl_char_set(wk, ANIM_KIND_SP, 0x10);
        wk->unk_3C0[0] = 0xE;
        CpSnd_cm_vo_Req(wk, 0x34);
        CpSnd_cm_vo_Req(wk->opp, 5);
        return;
    }
    pl_char_move(wk);
}


void pl0e_sp049();
void pl0e_sp049(PLW *wk) {
    PLW *temp_s1;

    wk->unk_3C0[0] = (s8) wk->unk_3C0[0] - 1;
    if ((s8) wk->unk_3C0[0] == 0) {
        temp_s1 = wk->opp;
        wk->step += 1;
        catch_out(wk, 0x42);
        land_pos_set(wk);
        land_pos_set(temp_s1);
        pl_char_set(wk, ANIM_KIND_SP, 0x11);
        if (wk->dir != 0) {
            wk->vel_x = -0x28000;
        } else {
            wk->vel_x = 0x28000;
        }
        wk->acc_x = 0;
        wk->vel_y = 0x5F000;
        wk->acc_y = -0x5000;
    }
}

void pl0e_sp04a();
void pl0e_sp04a(PLW *arg0) {
    if (pl0e_land_sub(arg0) != 0) {
        arg0->step += 1;
        arg0->atck_flag = 0;
    }
    pl_char_move(arg0);
}

extern void (*pl0e_sp050_tbl__777[])();
void pl0e_sp05();
void pl0e_sp05(PLW *wk) {
    pl0e_sp050_tbl__777[wk->step]();
}

void pl0e_sp050();
void pl0e_sp050(PLW *wk) {
    s32 temp_v0;
    s32 var_a3;

    var_a3 = 0xFFFF0000;
    wk->step += 1;
    wk->unk_196[2] = 1;
    wk->unk_3C0[1] = 0;
    wk->acc_y = -0x6800;
    wk->vel_y = wk->vel_y / 2;
    wk->vel_x = wk->vel_x / 2;
    temp_v0 = wk->vel_x;
    if (temp_v0 >= 0) {
        if (temp_v0 != 0) {
            var_a3 = 0x10000;
            goto block_8;
        }
        if (wk->dir == 0) {
            var_a3 = 0x10000;
block_8:;
        }
    }
    wk->vel_x += var_a3;
    pl_char_set(wk, ANIM_KIND_SP, 0x28);
}

void pl0e_sp051();
void pl0e_sp051(PLW *wk) {
    if (pl0e_land_sub(wk) != 0) {
        wk->step = 3;
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x2A);
        return;
    }
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        wk->unk_3C0[1] = (s8) wk->unk_3C0[1] + 1;
        if ((s8) wk->unk_3C0[1] >= 3) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x29);
        }
    } else {
        pl_char_move(wk);
    }
}

void pl0e_sp052();
void pl0e_sp052(PLW *wk) {
    if (pl0e_land_sub(wk) != 0) {
        wk->step += 1;
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x2A);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0e_sp060_tbl__816[])();
void pl0e_sp06();
void pl0e_sp06(PLW *wk) {
    pl0e_sp060_tbl__816[wk->step]();
}

void pl0e_sp060();
void pl0e_sp060(PLW *wk) {

    wk->step += 1;
    wk->strength = 2;
    wk->hit_flag = 0;
    if (wk->air_flag != 0) {
        wk->unk_3CA[2] = 0x22;
    } else {
        wk->unk_3CA[2] = 0x1D;
    }
    wk->air_flag = 1;
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->unk_3CA[2]);
}

void pl0e_sp061(PLW *wk);
void pl0e_sp061(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, -0x18, 0x48);
        if (wk->dir != 0) {
            wk->vel_x = 0x70000;
        } else {
            wk->vel_x = -0x70000;
        }
        wk->acc_y = 0;
        wk->vel_y = 0;
        wk->acc_x = 0;
        wk->unk_3C0[0] = 0x30;
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl0e_sp06105();
void pl0e_sp06105(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl0e_sp062(PLW *wk);
void pl0e_sp062(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;
    s32 var_v0_2;
    s8 var_s1;

    temp_s0 = wk->opp;
    var_s1 = 0x22;
    if (wk->hit_flag != 0) {
        pl_sd_stop();
        if (wk->hit_flag == -1) {
            wk->step = 6;
            wk->acc_x = 0;
            if (wk->dir != 0) {
                var_v0 = -0x18000;
                wk->vel_x = var_v0;
            } else {
                var_v0 = 0x18000;
                wk->vel_x = var_v0;
            }
            wk->vel_y = 0x70000;
            wk->acc_y = -0x5000;
            pl_char_set(wk, ANIM_KIND_SP, wk->unk_3CA[2] + 3);
            return;
        }
        wk->step += 1;
        wk->hitstop = 0x3C;
        temp_s0->hitstop = 0x3C;
        wk->invuln_flag = 1;
        wk->dir = (s8) wk->opp_dir;
        wk->wall_edge = 0;
        wk->unk_3C0[0] = 0xA;
        if (wk->dir != 0) {
            M2C_FIELD(wk, s32 *, 0x3C4) = 0x400000;
        } else {
            M2C_FIELD(wk, s32 *, 0x3C4) = 0xFFC00000;
        }
        var_v0_2 = *(volatile s32 *)((u8 *)wk + 0x3C4);
        wk->pos_fx_x = temp_s0->pos_fx_x - var_v0_2;
        wk->pos_fx_y = temp_s0->pos_fx_y;
        if ((temp_s0->ground_y == temp_s0->pos_y) && (wk->unk_3CA[2] == 0x1D)) {
            var_s1 = 0x1D;
        }
        wk->unk_3CA[2] = var_s1;
        pl_char_set(wk, ANIM_KIND_SP, wk->unk_3CA[2] + 1);
        wk->unk_3CA[3] = 1;
        darkness_set(wk);
        return;
    }
    wk->unk_3C0[0] = (s8) wk->unk_3C0[0] - 1;
    if ((s8) wk->unk_3C0[0] <= 0) {
        wk->step = 6;
        pl_sd_stop();
        if (land_pos_ck((s32) wk) == 1) {
            wk->step = 7;
            pl_land_sd(wk);
            wk->air_flag = 0;
            ef_gr_set(wk, 0, 0);
            land_pos_set(wk);
            pl_char_set(wk, ANIM_KIND_SYS, 0x11);
            return;
        }
        wk->vel_y = 0;
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->acc_y = -0x5000;
        pl_char_set(wk, ANIM_KIND_SP, wk->unk_3CA[2] + 4);
        return;
    }
    pl_jump_sub(wk);
    pl_char_move(wk);
}

void pl0e_sp063(PLW *wk);
void pl0e_sp063(PLW *wk) {
    PLW *temp_s0;
    s32 offset;

    temp_s0 = wk->opp;
    wk->unk_3C0[0] = (s8) wk->unk_3C0[0] - 1;
    if ((s8) wk->unk_3C0[0] <= 0) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->unk_3CA[2] + 2);
    }
    offset = M2C_FIELD(wk, s32 *, 0x3C4);
    offset = temp_s0->pos_fx_x - offset;
    wk->pos_fx_x = offset;
    temp_s0->pos_fx_y = wk->pos_fx_y;
    pl_char_move(wk);
}

M2C_UNK darkness_eff_set(PLW *, PLW *, M2C_UNK);
void pl0e_sp064(PLW *wk);
void pl0e_sp064(PLW *wk) {
    s8 temp_a0;
    s8 temp_a1;

    pl_char_move(wk);
    if (wk->frm_03 < 0) {
        wk->step += 1;
        wk->unk_3CA[3] = 0;
        wk->air_flag = 1;
        if (wk->unk_3CA[2] == 0x1D) {
            wk->vel_x = 0x42000;
            wk->acc_x = -0x500;
            wk->vel_y = 0x78000;
            darkness_eff_set(wk, wk, 0);
        } else {
            wk->vel_x = -0x38000;
            wk->acc_x = 0x500;
            wk->vel_y = 0x78000;
            darkness_eff_set(wk, wk, 1);
        }
        wk->acc_y = -0x5800;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
    temp_a1 = wk->frm_03 & 3;
    if (temp_a1 != 0) {
        wk->frm_03 &= ~0x73;
        wk->dir ^= temp_a1;
    }
}

void pl0e_sp065();
void pl0e_sp065(PLW *arg0) {
    if (pl0e_land_sub(arg0) != 0) {
        arg0->step += 1;
        return;
    }
    pl_char_move(arg0);
}

extern void (*pl0e_sp070_tbl__897[])();
void pl0e_sp07();
void pl0e_sp07(PLW *wk) {
    pl0e_sp070_tbl__897[wk->step]();
}

void pl0e_sp070();
void pl0e_sp070(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    wk->unk_022 = 0;
    wk->timer2 = 0;
    wk->pos_y += 0x20;
    wk->unk_1B1[1] = 1;
    wk->unk_240[5] = 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x12);
    wk->air_flag = 1;
    combo_calc(wk);
}

void pl0e_sp07005();
void pl0e_sp07005(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x10, 0x3A);
    }
}

void pl0e_sp07006();
void pl0e_sp07006(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

extern s32 scroll_work[];
void pl0e_sp071(PLW *wk);
void pl0e_sp071(PLW *wk) {
    s32 var_v1;
    s16 var_v1_s;

    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->timer = 8;
        wk->unk_1B1[0] = 1;
        var_v1 = scroll_work[1];
        if (wk->dir != 0) {
            var_v1 += (s32)0xFF800000;
        } else {
            var_v1 += 0x800000;
        }
        wk->vel_x = (var_v1 - wk->pos_fx_x) / 8;
        wk->acc_y = 0;
        wk->acc_x = 0;
        var_v1_s = (s16)(wk->ground_y + 0x20) - wk->pos_y;
        wk->vel_y = (s16)(var_v1_s / 8) << 16;
    }
    pl_char_move(wk);
}

M2C_UNK pl0e_eff_set(PLW *, M2C_UNK, M2C_UNK);
void pl0e_sp072(PLW *wk);
void pl0e_sp072(PLW *wk) {
    wk->timer -= 1;
    if (wk->timer <= 0) {
        wk->step += 1;
        pl0e_eff_set(wk, 0, 0);
        wk->timer = 8;
        wk->unk_1DE[2] = 0;
        if (wk->dir != 0) {
        wk->vel_x = 0x100000;
    } else {
        wk->vel_x = -0x100000;
    }
        wk->vel_y = 0;
        CpSnd_pl_vo_Req(wk, 0x28);
        CpSnd_pl_vo_Req(wk, 0x1A);
    }
    pl_jump_sub(wk);
    pl_char_move(wk);
}

void pl0e_sp073();
void pl0e_sp073(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
    if (wk->timer <= 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern s32 scroll_work[];
void pl0e_sp074();
void pl0e_sp074(PLW *wk) {
    s32 var_v1;

    pl_jump_sub();
    var_v1 = wk->pos_fx_x - scroll_work[0x1];
    if (var_v1 < 0) {
        var_v1 = -var_v1;
    }
    if (var_v1 > 0xA00000) {
        wk->unk_022 = 1;
        if (var_v1 > 0x1800000) {
            wk->step += 1;
            wk->unk_022 = 0;
            wk->timer = 4;
        }
    }
    pl_char_move(wk);
}

M2C_UNK pl_jump_sub();
void pl0e_sp075(PLW *wk);
void pl0e_sp075(PLW *wk) {
    u16 temp_v1;

    wk->timer -= 1;
    if (wk->timer <= 0) {
        wk->step += 1;
        wk->timer = 0xC;
        wk->acc_y = 0;
        wk->vel_y = 0;
        land_pos_set(wk);
        if (wk->is_cpu == 0) {
            temp_v1 = wk->lever_act;
            if (!(temp_v1 & 3)) {
                wk->pos_y += 0x50;
                wk->acc_y = -0x800;
            } else if (temp_v1 & 1) {
                wk->pos_y += 0x80;
                wk->acc_y = -0x800;
            } else {
                wk->pos_y += 0x21;
                wk->acc_y = -0xD80;
            }
        } else {
            wk->pos_y += 0x50;
            wk->acc_y = -0x800;
        }
        wk->dir ^= 1;
        if (wk->dir != 0) {
            wk->vel_x = 0x80000;
            wk->acc_x = -0x1000;
        } else {
            wk->vel_x = -0x80000;
            wk->acc_x = 0x1000;
        }
        pl_jump_sub(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
    }
    pl_char_move(wk);
}

void pl0e_sp076();
void pl0e_sp076(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v;
    if (temp_v0 != 0) {
        fa_wk_1C->v = (s16) (temp_v0 - 1);
        if (fa_wk_1C->v <= 0) {
            wk->unk_196[2] = 1;
            wk->hit_flag = 0;
            wk->unk_240[5] = 0;
            wk->unk_022 = 1;
        }
    }
    if (wk->is_cpu == 0) {
        if (wk->lever2_trg & 0x70) {
            wk->step += 1;
            wk->hit_flag = 0;
            wk->unk_022 = 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
        } else if (pl0e_land_sub(wk) != 0) {
            wk->step = 0xA;
            wk->unk_1B1[1] = 0;
            pl_sd_stop(wk);
        } else {
            pl_char_move(wk);
        }
    } else {
        wk->step += 1;
        wk->hit_flag = 0;
        wk->unk_022 = 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
    }
    if (wk->unk_022 != 0) {
        wk->invuln_flag = 0;
    }
}

void pl0e_sp077();
void pl0e_sp077(PLW *wk) {
    if (pl0e_land_sub(wk) != 0) {
        wk->step += 1;
        wk->atck_flag = 0;
        pl_sd_stop(wk);
        wk->unk_1B1[1] = 0;
    }
    pl_char_move(wk);
}

extern void (*pl0e_sp0a0_tbl__1005[])();
void pl0e_sp0a();
void pl0e_sp0a(PLW *wk) {
    pl0e_sp0a0_tbl__1005[wk->step]();
}

void pl0e_sp0a0();
void pl0e_sp0a0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x1B);
    CpSnd_pl_vo_Req(wk, 0x11);
}

void pl0e_sp0a1();
void pl0e_sp0a1(PLW *wk) {
    if ((s8) wk->frm_flags != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->timer = 0x48;
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->vel_y = 0x14000;
        wk->acc_y = -0x600;
    }
    pl_char_move(wk);
}

void pl0e_sp0a2();
void pl0e_sp0a2(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
    if (wk->timer <= 0) {
        wk->step += 1;
        wk->vel_y = 0;
        wk->acc_y = -0x6800;
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
    }
    pl_jump_sub(wk);
    pl_char_move(wk);
}

void pl0e_sp0a3();
void pl0e_sp0a3(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        pl_land_sd(wk);
        land_pos_set(wk);
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0e_sp0c0_tbl__1033[])();
void pl0e_sp0c();
void pl0e_sp0c(PLW *wk) {
    pl0e_sp0c0_tbl__1033[wk->step]();
}

M2C_UNK pl_jump_sub(PLW *);
void pl0e_sp0c5(PLW *wk);
void pl0e_sp0c5(PLW *wk) {

    wk->timer -= 1;
    if (wk->timer <= 0) {
        wk->step += 1;
        wk->timer = 0xC;
        wk->acc_y = 0;
        wk->vel_y = 0;
        land_pos_set(wk);
        if (wk->strength != 0) {
            wk->pos_y += 0x30;
            wk->acc_y = -0xD80;
        } else {
            wk->pos_y += 0x18;
            wk->acc_y = -0x800;
        }
        wk->dir ^= 1;
        if (wk->dir != 0) {
            wk->vel_x = 0x80000;
            wk->acc_x = -0x1000;
        } else {
            wk->vel_x = -0x80000;
            wk->acc_x = 0x1000;
        }
        pl_jump_sub(wk);
        if (wk->unk_022 == 0) {
            if ((wk->is_cpu == 0) && (wk->lever2_trg & 0x70)) {
                wk->unk_022 = 1;
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
            }
        }
    }
    pl_char_move(wk);
}

extern void (*pl0e_sp03_tbl__1056[])();
void pl0e_sp0d();
void pl0e_sp0d(PLW *wk) {
    pl0e_sp03_tbl__1056[wk->step]();
}

void pl0e_sp0d0();
void pl0e_sp0d0(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x70000;
        wk->acc_x = -0x5000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x90000;
        wk->acc_x = -0x6000;
        goto block_9;
    case 2:
        wk->vel_x = 0xB0000;
        wk->acc_x = -0x7000;
        goto block_9;
    }
    wk->vel_y = 0xA0000;
    wk->acc_y = -0x7000;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2C);
    CpSnd_cm_vo_Req(wk, 0x3D);
}

void pl0e_sp0d1();
void pl0e_sp0d1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x18, 0x48);
    }
}

void pl0e_sp0d2();
void pl0e_sp0d2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl0e_sp0d3();
void pl0e_sp0d3(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 < 0) {
            wk->step += 1;
            wk->air_flag = 1;
            ef_jmp_set(wk);
            return;
        }
        wk->frm_03 = 0;
    }
}

void pl0e_sp0d4();
void pl0e_sp0d4(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
    pl_jump_sub(wk);
    pl_char_move(wk);
}

void pl0e_sp0d5();
void pl0e_sp0d5(PLW *wk) {

    pl_jump_sub(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = wk->vel_x / 64;
        wk->acc_x = -wk->vel_x;
        pl_char_set(wk, ANIM_KIND_SP, 0xC);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0e_sp0e_tbl__1107[])();
void pl0e_sp0e();
void pl0e_sp0e(PLW *wk) {
    pl0e_sp0e_tbl__1107[wk->step]();
}

void pl0e_sp0e0();
void pl0e_sp0e0(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0x7C000;
    wk->acc_x = -0x6C00;
    wk->vel_y = 0x78000;
    wk->acc_y = -0x6400;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x31);
    CpSnd_cm_vo_Req(wk, 0x3D);
}

void pl0e_sp0e1();
void pl0e_sp0e1(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 < 0) {
            wk->step += 1;
            wk->air_flag = 1;
            ef_jmp_set(wk);
            if (wk->dir != 0) {
                wk->pos_x += 0x1D;
                return;
            }
            wk->pos_x -= 0x1D;
            return;
        }
        wk->frm_03 = 0;
    }
}

void pl0e_sp0e2();
void pl0e_sp0e2(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
    pl_jump_sub(wk);
    if (wk->vel_y <= 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
    pl_char_move(wk);
}

void pl0e_sp0e3();
void pl0e_sp0e3(PLW *wk) {

    pl_jump_sub(wk);
    if (wk->vel_y <= 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = wk->vel_x / 64;
        wk->acc_x = -wk->vel_x;
        pl_char_set(wk, ANIM_KIND_SP, 0x32);
        return;
    }
    pl_char_move(wk);
}

void pl0e_sp0e4();
void pl0e_sp0e4(PLW *wk) {
    if (pl0e_land_sub(wk) != 0) {
        wk->step += 1;
        wk->timer = 6;
        wk->atck_flag = 0;
        return;
    }
    pl_char_move(wk);
    if (wk->vel_y <= 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
}

void pl0e_sp0e5();
void pl0e_sp0e5(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
    if (wk->timer == 0) {
        pl_to_normal();
    }
}

static s32 pl0e_land_sub(PLW *wk) {
    pl_jump_sub(wk);
    if (land_pos_ck((s32)wk) == 1) {
        wk->air_flag = 0;
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        return 1;
    }
    return 0;
}

extern void (*rate_run_tbl__1171[])();
void rate0e_run();
void rate0e_run(PLW *wk) {
    rate_run_tbl__1171[wk->step]();
}

void rate0e_run0();
void rate0e_run0(PLW *wk) {
    s32 temp_a3;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->crouch = 0;
        wk->air_flag = 1;
        wk->step += 1;
        temp_a3 = *wk->run_rate;
        wk->vel_x = temp_a3;
        wk->acc_x = 0;
        wk->vel_y = 0x20000;
        wk->acc_y = -0x5000;
        wk->timer = 0xC;
        wk->timer2 = 0x7F;
        rate_x_dir(wk, -0x5000, 0x20000, temp_a3);
        pl_char_set(wk, ANIM_KIND_SYS, 0x25);
    }
}

static void rate0e_fall_set(PLW *wk);
s32 pl_nage_ck(PLW *);
M2C_UNK pl_nage_set(PLW *);
void rate0e_run1(PLW *wk);
void rate0e_run1(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_3;
    s32 var_v0;
    s32 var_v0_2;
    s32 temp_a0;

    pl_rate_add_x();
    wk->pos_fx_y += wk->vel_y;
    temp_a0 = wk->ground_y + 0x80;
    if (wk->pos_y > (s16) temp_a0) {
        wk->pos_y = (s16) temp_a0;
        wk->timer2 = 0;
    }
    pl_char_move(wk);
    temp_v1 = wk->timer;
    if (temp_v1 == 0) {
        if (wk->is_cpu == 0) {
            if (pl_nage_ck(wk) == 1) {
                pl_sd_stop(wk);
                wk->dir = (s8) wk->opp_dir;
                wk->acc_y = -0x5000;
                if (wk->vel_y > 0) {
                    wk->vel_y = 0;
                }
                pl_nage_set(wk);
                return;
            }
            if (pl_atck_ck(wk) == 1) {
                pl_sd_stop(wk);
                wk->dir = (s8) wk->opp_dir;
                var_v0 = wk->vel_x / 2;
                wk->vel_x = var_v0;
                wk->acc_y = -0x5000;
                if (wk->vel_y > 0) {
                    wk->vel_y = 0;
                }
                pl_jatck_set(wk);
                return;
            }
            if (!(wk->lever & 5)) {
                rate0e_fall_set(wk);
                pl_char_set(wk, ANIM_KIND_SYS, 0x33);
                return;
            }
            temp_v1_3 = wk->timer2 - 1;
            wk->timer2 = temp_v1_3;
            if ((s16) temp_v1_3 <= 0) {
                rate0e_fall_set(wk);
                pl_char_set(wk, ANIM_KIND_SYS, 0x33);
                return;
            }
            if (wk->lever & 1) {
                wk->step += 1;
                var_v0_2 = wk->vel_x / 2;
                wk->vel_x = var_v0_2;
                wk->vel_y = 0x58000;
                pl_char_set(wk, ANIM_KIND_SYS, 0x20);
            }
        }
    } else {
        wk->timer = temp_v1 - 1;
    }
}

static void rate0e_plus_fall_set();
static void rate0e_land_set();
void rate0e_run2(PLW *wk);
void rate0e_run2(PLW *wk) {
    s16 temp_v1;
    s32 var_v0;
    s32 temp_a0;

    pl_char_move(wk);
    pl_rate_add_x(wk);
    wk->pos_fx_y += wk->vel_y;
    temp_a0 = wk->ground_y + 0x80;
    if (wk->pos_y > (s16) temp_a0) {
        wk->pos_y = (s16) temp_a0;
        wk->timer2 = 0;
    }
    if ((land_pos_ck((s32) wk) == 1) && (wk->vel_y < 0)) {
        wk->atck_flag = 0;
        wk->atck_btn = 0;
        wk->unk_1DE[1] = 0;
        rate0e_land_set(wk);
    }
    temp_v1 = wk->timer2;
    if (temp_v1 != 0) {
        wk->timer2 = temp_v1 - 1;
    }
    if (wk->is_cpu == 0) {
        if (pl_nage_ck(wk) == 1) {
            pl_sd_stop(wk);
            wk->dir = (s8) wk->opp_dir;
            wk->acc_y = -0x5000;
            if (wk->vel_y > 0) {
                wk->vel_y = 0;
            }
            pl_nage_set(wk);
            return;
        }
        if (pl_atck_ck(wk) == 1) {
            pl_sd_stop(wk);
            wk->dir = (s8) wk->opp_dir;
            wk->acc_y = -0x5000;
            if (wk->vel_y > 0) {
                wk->vel_y = 0;
            }
            var_v0 = wk->vel_x / 2;
            wk->vel_x = var_v0;
            pl_jatck_set(wk);
            return;
        }
        if (wk->lever & 5) {
            if (wk->timer2 <= 0) {
                goto block_22;
            }
        } else {
block_22:
            rate0e_plus_fall_set(wk);
        }
    }
}

void rate0e_run3(PLW *wk);
void rate0e_run3(PLW *wk) {
    s16 temp_v1;
    s32 temp_a0;

    pl_jump_sub(wk);
    temp_a0 = wk->ground_y + 0x80;
    if (wk->pos_y > (s16) temp_a0) {
        wk->pos_y = (s16) temp_a0;
        wk->timer2 = 0;
    }
    if (land_pos_ck((s32) wk) == 1) {
        if (wk->vel_y < 0) {
            pl_sd_stop(wk);
            wk->atck_flag = 0;
            wk->atck_btn = 0;
            wk->unk_1DE[1] = 0;
            rate0e_land_set(wk);
        }
    }
    pl_char_move(wk);
    temp_v1 = wk->timer;
    if (temp_v1 == 0) {
        if (wk->is_cpu == 0) {
            if (pl_nage_ck(wk) == 1) {
                pl_sd_stop(wk);
                wk->dir = (s8) wk->opp_dir;
                if (wk->vel_y > 0) {
                    wk->vel_y = 0;
                }
                wk->acc_y = -0x5000;
                pl_nage_set(wk);
                return;
            }
            if (pl_atck_ck(wk) == 1) {
                pl_sd_stop(wk);
                wk->dir = (s8) wk->opp_dir;
                if (wk->vel_y > 0) {
                    wk->vel_y = 0;
                }
                wk->acc_y = -0x5000;
                pl_jatck_set(wk);
            }
        }
    } else {
        wk->timer = temp_v1 - 1;
    }
}

void rate0e_run4(PLW *wk) {
    rate0e_run3(wk);
}

s32 pl_sit_ck();
void rate0e_run5();
void rate0e_run5(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (pl_sit_ck() == 1) {
            pl_to_sit(wk);
        } else {
            pl_to_normal(wk);
        }
    }
    pl_char_move(wk);
}

static void rate0e_plus_fall_set(PLW *wk) {
    wk->step = 3;
    pl_sd_stop();
    if (wk->vel_y > 0) {
        wk->vel_y = 0;
    }
    wk->acc_y = -0x5000;
    pl_char_set(wk, ANIM_KIND_SYS, 0x33);
}

static void rate0e_fall_set(PLW *wk) {
    wk->step = 4;
    pl_sd_stop();

    if (wk->vel_x < 0) {
        wk->vel_x = -wk->vel_x;
        wk->vel_x /= 2;
        wk->vel_x = -wk->vel_x;
    } else {
        wk->vel_x /= 2;
    }

    if (wk->vel_y > 0) {
        wk->vel_y = 0;
    }
    wk->acc_y = -0x5000;
}

static void rate0e_land_set(PLW *wk) {
    wk->step = 5;
    wk->air_flag = 0;
    pl_land_sd();
    ef_gr_set(wk, 0, 0);
    land_pos_set(wk);
    pl_char_set(wk, ANIM_KIND_SYS, 0x26);
}

extern void (*pl0e_jnage_tbl__1309[])();
extern void (*pl0e_nage_tbl1__1308[])();
extern void (*pl0e_nage_tbl__1307[])();
void pl0e_nage();
void pl0e_nage(PLW *wk) {
    if ((u8) wk->unk_1F8[0] != 0) {
        pl0e_jnage_tbl__1309[wk->step]();
        catch_hosei0(wk);
        return;
    }
    if (wk->unk_1DA[2] != 0) {
        pl0e_nage_tbl1__1308[wk->step]();
        return;
    }
    pl0e_nage_tbl__1307[wk->step]();
    catch_hosei0(wk);
}

void pl0e_nage00(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

void pl0e_nage01();
void pl0e_nage01(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_dm_calc(wk, 0x43);
        wk->frm_time = 2;
        wk->timer2 = 0xE;
        wk->unk_1B1[1] = 0;
        cam_shake_set(0U);
        ef_sp_gr_hit_set(wk, -0x30, 0);
        CpSnd_cm_vo_Req(wk->opp, 5);
    }
    pl_char_move(wk);
}

void pl0e_nage02();
void pl0e_nage02(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1E) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E) - 1);
    if (M2C_FIELD(arg0, s16 *, 0x1E) <= 0) {
        M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
        catch_out(arg0, (void *)0x15);
        land_pos_set(M2C_FIELD(arg0, PLW **, 0x3B0));
    }
}

void pl0e_nage10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 1);
}

void pl0e_nage11();
void pl0e_nage11(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    temp_v0 = wk->frm_03;
    if (temp_v0 != 0) {
        if ((s8) temp_v0 < 0) {
            wk->step += 1;
            temp_s0->air_flag = 1;
            temp_s0->acc_y = 0;
            temp_s0->vel_y = 0;
            if (wk->dir != 0) {
                temp_s0->vel_x = 0x20000;
                temp_s0->acc_x = 0x10000;
                temp_s0->pos_x = wk->pos_x + 0x60;
            } else {
                temp_s0->vel_x = -0x20000;
                temp_s0->acc_x = -0x10000;
                temp_s0->pos_x = wk->pos_x - 0x60;
            }
        } else {
            wk->frm_03 = 0;
            pl0e_eff_set(wk, 8, 0);
        }
    }
    catch_hosei0(wk);
}

void pl0e_nage12();
void pl0e_nage12(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    pl_jump_sub(temp_s1);
    if (wk->dir == 0) {
        if ((u8) temp_s1->wall_edge == 1) {
            wk->step += 1;
            wk->unk_1B1[1] = 1;
            wk->timer2 = 0xA;
            CpSnd_cm_vo_Req(wk, 0x34);
            CpSnd_cm_vo_Req(wk->opp, 5);
            catch_out(wk, 0x16);
        }
    } else if ((u8) temp_s1->wall_edge == 2) {
        wk->step += 1;
        wk->unk_1B1[1] = 1;
        wk->timer2 = 0xA;
        CpSnd_cm_vo_Req(wk, 0x34);
        CpSnd_cm_vo_Req(wk->opp, 5);
        catch_out(wk, 0x16);
    }
}

void pl0e_nage13();
void pl0e_nage13(PLW *wk) {
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    s16 temp_v0;

    fa_wk_1E = (void *)wk;
    temp_v0 = fa_wk_1E->v;
    if (temp_v0 != 0) {
        fa_wk_1E->v = (s16) (temp_v0 - 1);
        if (fa_wk_1E->v <= 0) {
            wk->step += 1;
            fa_wk_1E->v = 0x20;
            wk->unk_1B1[1] = 0;
        }
    }
    pl_char_move(wk);
}

void pl0e_nage14();
void pl0e_nage14(PLW *wk) {
    wk->timer2 = (s16) (wk->timer2 - 1);
    if (wk->timer2 <= 0) {
        wk->step += 1;
        wk->unk_022 = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x27);
    }
}

void pl0e_jnage0();
void pl0e_jnage0(PLW *wk) {

    wk->step += 1;
    CpSnd_pl_vo_Req(wk, 0x28);
    pl_char_set(wk, ANIM_KIND_SP, 0x2B);
    if (wk->dir != 0) {
        wk->vel_x = 0x40000;
        wk->acc_x = -0x1000;
    } else {
        wk->vel_x = -0x40000;
        wk->acc_x = 0x1000;
    }
    wk->vel_y = 0x20000;
    wk->acc_y = -0x1000;
    pl_jump_sub(wk);
}

void pl0e_jnage4(PLW *wk);
void pl0e_jnage4(PLW *wk) {
    pl_jump_sub(wk);
    if (wk->pos_y <= (wk->ground_y - 0x20)) {
        wk->step += 1;
        ef_sp_gr_hit_set(wk, 0, 0x20);
        ef_gr_hit_set(wk, 0, 0x20);
        wk->frm_time = 1;
        catch_dm_calc(wk, 0x68);
        pl_char_set(wk, ANIM_KIND_SP, 0x10);
        wk->unk_3C0[0] = 0xE;
        CpSnd_cm_vo_Req(wk, 0x34);
        CpSnd_cm_vo_Req(wk->opp, 5);
        return;
    }
    pl_char_move(wk);
}

void pl0e_jnage5();
void pl0e_jnage5(PLW *wk) {
    PLW *temp_s1;

    wk->unk_3C0[0] = (s8) wk->unk_3C0[0] - 1;
    if ((s8) wk->unk_3C0[0] == 0) {
        temp_s1 = wk->opp;
        wk->step += 1;
        catch_out(wk, 0x4A);
        land_pos_set(wk);
        land_pos_set(temp_s1);
        pl_char_set(wk, ANIM_KIND_SP, 0x11);
        if (wk->dir != 0) {
            wk->vel_x = -0x28000;
        } else {
            wk->vel_x = 0x28000;
        }
        wk->acc_x = 0;
        wk->vel_y = 0x5F000;
        wk->acc_y = -0x5000;
    }
}
