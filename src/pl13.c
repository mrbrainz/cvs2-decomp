#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl13_sp13();
extern void (*pl13_sp0_tbl__405[])();
void pl13_sp0();
void pl13_win0();
void pl13_win3();
void pl13_spa2();
void pl13_spa1();
s32 pl_to_normal();
void pl13_spa0();
s32 efct13_set();
void pl13_init();
void em13_special();

void pl13_init(PLW *wk) {
    efct13_set();
}

extern void (*pl13_win_tbl__42[])();
void pl13_win();
void pl13_win(PLW *wk) {
    pl13_win_tbl__42[wk->step]();
}

void pl13_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl13_win1();
void pl13_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038E730[];
void pl13_win2();
void pl13_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038E730 + wk->win_pose) + 0x2C);
}

void pl13_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl13_appear_tbl__66[2])();
extern void (*vs00_appear_tbl__67[])();
void pl13_appear();
void pl13_appear(PLW *wk) {
    if (wk->opp->char_id == CHAR_RYU) {
        vs00_appear_tbl__67[wk->step]();
        return;
    }
    pl13_appear_tbl__66[wk->step]();
}

void pl13_appear0();
void pl13_appear0(PLW *wk) {
    if (wk->opp->char_id == CHAR_YUR) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x50);
        return;
    }
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl13_appear1();
void pl13_appear1(PLW *wk) {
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
    }
}

void vs00_appear0_002048B0(PLW *wk);
void vs00_appear0_002048B0(PLW *wk) {
    wk->step += 1;
    wk->wait_timer = 0xA;
    if (wk->slot == 0) {
        wk->pos_x = -0x12;
    } else {
        wk->pos_x = 0x12;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void vs00_appear1_002048F0();
void vs00_appear1_002048F0(PLW *wk) {
    s16 temp_v1;

    if (Sys->unk_13F[3] == 0) {
        temp_v1 = wk->wait_timer;
        wk->wait_timer = (s16) (temp_v1 - 1);
        if (temp_v1 < 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SYS, 0x10);
            return;
        }
        pl_char_move(wk);
    }
}

void vs00_appear2_00204950();
void vs00_appear2_00204950(PLW *wk) {
    s8 temp_a2;

    if ((s8) wk->frm_flags < 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->air_flag = 1;
        wk->vel_x = -0x20000;
        wk->vel_y = 0x74000;
        wk->acc_x = 0x500;
        wk->acc_y = -0x5000;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0x14);
        pl_jump_sd(wk);
        return;
    }
    pl_char_move(wk);
}

typedef struct { f32 x, y, z; } V3q;
extern u8 pl_init_pos_tbl[];
void vs00_appear3_002049E0(PLW *wk);
void vs00_appear3_002049E0(PLW *wk) {
    u8 *temp_v0;
    f32 fa, fb, fc;

    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        temp_v0 = pl_init_pos_tbl + (wk->slot * 0xC);
        *(V3q *)((u8 *)wk + 0x3C) = *(V3q *)temp_v0;
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

void vs00_appear4_00204AA0();
void vs00_appear4_00204AA0(PLW *wk) {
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

extern void (*pl13_nk_tbl__132[2])();
extern void (*pl13_np_tbl__131[2])();
extern void (*pl13_sk_tbl__134[2])();
extern void (*pl13_sp_tbl__133[2])();
void pl13_atck();
void pl13_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl13_np_tbl__131[wk->step]();
            return;
        }
        pl13_nk_tbl__132[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl13_sp_tbl__133[wk->step]();
        return;
    }
    pl13_sk_tbl__134[wk->step]();
}

void pl13_nml_p00();
void pl13_nml_p00(void *arg0, s32 arg1) {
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
            var_a1 = 0x1E;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x2C) {
                var_a1 = 2;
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

void pl13_nml_k00();
void pl13_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x38) {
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

void pl13_sit_p00();
void pl13_sit_p00(PLW *wk) {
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

void pl13_sit_k00();
void pl13_sit_k00(PLW *wk) {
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

void pl13_jatck_set(PLW *wk);
void pl13_jatck_set(PLW *wk) {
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

s32 em13_special_ck(PLW *wk);
s32 em13_special_ck(PLW *wk) {
    u16 state = wk->sp_id;
    switch (state) {
    case 0:
        if (wk->shell_cnt != 0) goto zero;
        return em_super_ck();
    case 7:
        return em_super_ck();
    case 8:
        return em_super3_ck();
    case 1:
        if (wk->shell_cnt != 0) goto zero;
        return 1;
    case 6:
        wk->atck_flag = 0;
    case 2: case 3: case 4: case 5: case 9:
        return 1;
    default:
    zero:
        return 0;
    }
}

s32 cmd_gc13_ck();
static s32 com_hien_ck(s32 arg0);
static s32 com_kohou_ck(s32 arg0);
static s32 com_koou_ck2(s32 arg0);
static s32 com_kyoku_ck(s32 arg0);
static s32 com_provoke_ck(s32);
static s32 com_raijin_ck(s32 arg0);
static s32 com_sp_haou_ck(s32 arg0);
static s32 com_sp_ryuko_ck(PLW *arg0);
static s32 com_sp_tenchi_ck(s32 arg0);
static s32 com_zanretu_ck(s32 arg0);
void pl13_special_ck();
void pl13_special_ck(s32 arg0) {
    if ((com_sp_ryuko_ck((PLW *) arg0) == 0) && (com_sp_tenchi_ck(arg0) == 0) && (com_sp_haou_ck(arg0) == 0) && (com_kohou_ck(arg0) == 0) && (com_zanretu_ck(arg0) == 0) && (com_kyoku_ck(arg0) == 0) && (com_hien_ck(arg0) == 0) && (com_raijin_ck(arg0) == 0) && (com_koou_ck2(arg0) == 0) && (com_provoke_ck(arg0) == 0)) {
        cmd_gc13_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc13_ck(s32 arg0) {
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

static s32 com_sp_haou_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x2C0);
    if (cmd_641236p_check((PLW *) arg0, temp_s0) == 1) {
        if ((M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_ryuko_ck(PLW *arg0) {
    s8 *temp_s0 = (s8 *) arg0 + 0x2F8;
    
    if ((cmd_2363214p_check(arg0, temp_s0) == 1) &&
        (super_ck(arg0) == 1) &&
        (super_ok_ck(arg0) == 1)) {
        pl_super_set(arg0);
        arg0->sp_id = SP_RYO_RYUKO_RANBU;
        arg0->dir = (s8) arg0->opp_dir;
        arg0->atck_flag = 1;
        combo_punch(arg0, temp_s0);
        return 1;
    }
    return 0;
}

s32 super3_ck(s32);
static s32 com_sp_tenchi_ck(s32 arg0) {
    u8 temp_a1;

    if ((cmd_236236p_check((PLW *) arg0, (s8 *) (arg0 + 0x300)) == 1) &&
        (super3_ck(arg0) == 1) &&
        (super_ok_ck((PLW *) arg0) == 1)) {
        pl_super_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 8;
        temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        M2C_FIELD(arg0, s8 *, 0x142) = 2;
        pl_com_all_clr(arg0, temp_a1);
        return 1;
    }
    return 0;
}

static s32 com_kyoku_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x308);
    if (cmd_63214p_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 com_raijin_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E8);
    if (cmd_421p_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 com_kohou_ck(s32 arg0) {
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

static s32 com_zanretu_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_646p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x2;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_hien_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (chg_16k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 com_koou_ck2(s32 arg0) {
    s32 temp_a0;
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C8;
    if (cmd_236p_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
                temp_a0 = M2C_FIELD(arg0, s32 *, 0x94);
                if ((((temp_a0 < 0) && ((M2C_FIELD(arg0, s16 *, 0x42) - M2C_FIELD(arg0, s16 *, 0x20E)) >= 0x21)) || !((f32) temp_a0 < 0.0f)) && (pl_sp_ok_ck2(arg0) == 1)) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 1;
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    pl_sp_punch(arg0, temp_s0);
                    return 1;
                }
            } else if (pl_sp_ok_ck(arg0) == 1) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 1;
                M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                pl_sp_punch(arg0, temp_s0);
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_start_check();
static s32 com_provoke_ck(s32 arg0) {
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

extern void (*pl13_sp_tbl__396[])();
void pl13_special();
void pl13_special(PLW *wk) {
    pl13_sp_tbl__396[(u16) wk->sp_id]();
}

void em13_special(PLW *wk) {
    pl13_special(wk);
}

void pl13_sp0(PLW *wk) {
    pl13_sp0_tbl__405[wk->step]();
}

M2C_UNK combo_calc();
void pl13_sp00();
void pl13_sp00(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x3C0) = 0;
    M2C_FIELD(wk, s16 *, 0x3C2) = 0;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

void pl13_sp01();
void pl13_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0, 0x44);
        wk->timer = 0x32;
    }
}

void pl13_sp02();
void pl13_sp02(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
    if (wk->timer <= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 1);
        CpSnd_pl_vo_Req(wk, 0x1E);
        CpSnd_pl_vo_Req(wk, 0x29);
        return;
    }
    pl_char_move(wk);
}

void pl13_sp03();
void pl13_sp03(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pshl13_00_set(wk, 2);
    }
    pl_suki_move(wk);
}

extern void (*pl13_sp1_tbl__433[])();
void pl13_sp1();
void pl13_sp1(PLW *wk) {
    pl13_sp1_tbl__433[wk->step]();
}

void pl13_sp10();
void pl13_sp10(PLW *wk) {
    if (wk->air_flag != 0) {
        wk->step = 3;
        pl13_sp13(wk);
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 4);
    super_add(wk, 4);
}

M2C_UNK pshl13_00_set(PLW *, M2C_UNK);
void pl13_sp11();
void pl13_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl13_00_set(wk, 0);
    }
}

void pl13_sp13(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 7);
}

void pl13_sp14();
void pl13_sp14(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->timer = 8;
        pshl13_00_set(wk, 1);
        wk->acc_x = 0;
    }
}

void pl13_sp15();
void pl13_sp15(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v;
    if (temp_v0 != 0) {
        fa_wk_1C->v = (s16) (temp_v0 - 1);
    } else {
        pl_jump_sub();
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            wk->air_flag = 0;
            land_pos_set(wk);
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            pl_char_set(wk, ANIM_KIND_SP, 0xA);
        }
    }
    pl_char_move(wk);
}

extern void (*pl13_sp2_tbl__470[])();
void pl13_sp2();
void pl13_sp2(PLW *wk) {
    pl13_sp2_tbl__470[wk->step](wk);
    catch_hosei0(wk);
}

void pl13_sp20();
void pl13_sp20(PLW *wk) {
    wk->step += 1;
    wk->hit_flag = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xB);
}

M2C_UNK char_move();
void pl13_sp21();
void pl13_sp21(PLW *wk) {
    PLW *temp_s1;

    if (wk->hit_flag == 1) {
        temp_s1 = wk->opp;
        wk->step = 3;
        ok_catch(wk);
        temp_s1->air_flag = 0;
        temp_s1->down_flag = 0;
        temp_s1->crouch = 0;
        wk->unk_240[5] = 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x11);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
        return;
    }
    char_move();
}

M2C_UNK catch_out(PLW *, M2C_UNK);
void pl13_sp23();
void pl13_sp23(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, 0x15);
    }
}

void pl13_sp24();
void pl13_sp24(PLW *wk) {
    PLW *temp_a0;
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 == 2) {
            wk->step += 1;
            wk->unk_240[5] = 0;
            return;
        }
        temp_a0 = wk->opp;
        temp_a0->pos_y += 3;
        wk->frm_03 = 0;
    }
}

extern void (*pl13_sp3_tbl__505[])();
void pl13_sp3();
void pl13_sp3(PLW *wk) {
    pl13_sp3_tbl__505[wk->step]();
}

void pl13_sp30();
void pl13_sp30(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x18000;
        wk->vel_y = 0x50000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x20000;
        wk->vel_y = 0x68000;
        goto block_9;
    case 2:
        wk->vel_x = 0x28000;
        wk->vel_y = 0x80000;
        goto block_9;
    }
    wk->acc_x = -0x1000;
    wk->acc_y = -0x6000;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x14);
}

void pl13_sp31();
void pl13_sp31(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x17);
        CpSnd_cm_vo_Req(wk, 0x3A);
    }
    pl_char_move(wk);
}

void pl13_sp32();
void pl13_sp32(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_y <= 0) {
        wk->step += 1;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1A);
    }
    pl_char_move(wk);
}

void pl13_sp33();
void pl13_sp33(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x1D);
    }
    pl_char_move(wk);
}

extern void (*pl13_sp4_tbl__536[])();
void pl13_sp4();
void pl13_sp4(PLW *wk) {
    pl13_sp4_tbl__536[wk->step]();
}

void pl13_sp40();
void pl13_sp40(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->hit_flag = 0;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x48000;
        wk->acc_x = 0;
        wk->vel_y = 0x1D000;
        wk->acc_y = -0x1F00;
block_9:
        break;
    case 1:
        wk->vel_x = 0x64000;
        wk->acc_x = 0;
        wk->vel_y = 0x1E800;
        wk->acc_y = -0x1F80;
        goto block_9;
    case 2:
        wk->vel_x = 0x80000;
        wk->acc_x = 0;
        wk->vel_y = 0x20000;
        wk->acc_y = -0x2000;
        goto block_9;
    }
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
}

void pl13_sp41();
void pl13_sp41(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
        CpSnd_cm_vo_Req(wk, 0x54);
    }
}

void pl13_sp42();
void pl13_sp42(PLW *wk) {

    pl_rate_add();
    if (wk->hit_flag != 0) {
        wk->step = 4;
        wk->vel_x = wk->vel_x / 2;
        if (wk->hit_flag == 1) {
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
        }
    } else {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2A);
        }
        pl_char_move(wk);
    }
}

void pl13_sp43();
void pl13_sp43(PLW *wk) {
    pl_rate_add_x();
    pl_suki_move(wk);
}

void pl13_sp44();
void pl13_sp44(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        pl_rate_add(wk);
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            pl_rate_clr(wk);
            wk->air_flag = 0;
            land_pos_set(wk);
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            pl_char_set(wk, ANIM_KIND_SP, 0x2D);
        }
    } else {
        pl_rate_add_x(wk);
    }
}

void pl13_sp45();
void pl13_sp45(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->air_flag = 0;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl13_sp5_tbl__587[])();
void pl13_sp5();
void pl13_sp5(PLW *wk) {
    pl13_sp5_tbl__587[wk->step]();
}

void pl13_sp50();
void pl13_sp50(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->air_flag = 1;
    ef_jmp_set(wk);
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x68000;
        wk->acc_y = -0x8000;
block_10:
        break;
    case 1:
        wk->vel_x = 0x3E000;
        wk->acc_x = 0;
        wk->vel_y = 0x6C000;
        wk->acc_y = -0x7800;
        goto block_10;
    case 2:
        wk->vel_x = 0x4C000;
        wk->acc_x = 0;
        wk->vel_y = 0x70000;
        wk->acc_y = -0x7000;
        goto block_10;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2E);
}

void pl13_sp51();
void pl13_sp51(PLW *arg0) {
    s8 temp_a1;

    temp_a1 = arg0->frm_03;
    if (temp_a1 != 1) {
        pl_rate_dir((s32) arg0, (s32) temp_a1);
    }
    if (arg0->vel_y <= 0) {
        arg0->step += 1;
        return;
    }
    if (arg0->frm_03 != 2) {
        pl_char_move(arg0);
    }
}

void pl13_sp52();
void pl13_sp52(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x31);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_to_sit();
void pl13_sp53();
void pl13_sp53(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl13_sp6_tbl__625[2])();
void pl13_sp6();
void pl13_sp6(PLW *wk) {
    pl13_sp6_tbl__625[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl13_sp60();
void pl13_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x34);
}

void pl13_sp61();
void pl13_sp61(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        if (Rnd() & 1) {
            CpSnd_pl_vo_Req(wk, 0x10);
        } else {
            CpSnd_pl_vo_Req(wk, 0x11);
        }
    }
    pl_suki_move(wk);
}

extern void (*pl13_sp7_jp__643[])();
void pl13_sp7();
void pl13_sp7(PLW *wk) {
    pl13_sp7_jp__643[wk->step](wk);
    catch_hosei0(wk);
}

M2C_UNK combo_calc();
void pl13_sp70();
void pl13_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x35);
}

void pl13_sp71();
void pl13_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -8, 0x4C);
    }
}

M2C_UNK super_time_set(PLW *);
void pl13_sp72();
void pl13_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

extern struct { s32 vel; s32 acc; } pl13_sp73_sp[];
extern s16 pl13_sp73_tbl[3];
void pl13_sp73(PLW *wk);
void pl13_sp73(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x36);
        switch (wk->strength) {
        case 0:
            wk->vel_x = 0x80000;
            break;
        case 1:
            wk->vel_x = 0x9C000;
            break;
        case 2:
            wk->vel_x = 0xB8000;
            break;
        }
        wk->acc_x = -0x3000;
        wk->vel_y = pl13_sp73_sp[wk->strength].vel;
        wk->acc_y = pl13_sp73_sp[wk->strength].acc;
        rate_x_dir(wk);
        wk->timer = pl13_sp73_tbl[wk->strength];
        ef_jmp_set(wk);
        CpSnd_cm_vo_Req(wk, 0x54);
    }
}

void pl13_sp74(PLW *wk);
void pl13_sp74(PLW *wk) {
    PLW *temp_s1;
    s8 temp_v1;

    temp_v1 = wk->hit_flag;
    if ((temp_v1 == 1) || (temp_v1 == -2)) {
        temp_s1 = wk->opp;
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
        temp_s1->air_flag = 0;
        temp_s1->down_flag = 0;
        temp_s1->crouch = 0;
        land_pos_set(wk);
        if (wk->hit_flag != -2) {
            ok_catch(wk);
            return;
        }
        land_pos_set(temp_s1);
        return;
    }
    wk->timer -= 1;
    if ((wk->timer <= 0) || (((u8) wk->unk_1DE[2] - wk->dir) == 1)) {
        wk->step = 0xD;
        pl_char_set(wk, ANIM_KIND_SP, 0x5C);
        wk->air_flag = 0;
        land_pos_set(wk);
        CpSnd_cm_vo_Req(wk, 0x36);
    } else {
        pl_rate_add(wk);
        if (land_pos_ck((s32) wk) == 1) {
            wk->air_flag = 0;
            land_pos_set(wk);
            pl_char_set(wk, ANIM_KIND_SP, 0x3A);
        }
        pl_char_move(wk);
    }
}

void pl13_sp75();
void pl13_sp75(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->hit_flag != -2) {
            catch_out(wk, 0x32);
        }
    }
}

void pl13_sp76();
void pl13_sp76(PLW *wk) {
    s8 temp_a1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->vel_x = 0x18000;
        wk->acc_x = 0;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x6000;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3B);
    }
}

void pl13_sp77();
void pl13_sp77(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        CpSnd_cm_vo_Req(wk, 0x3C);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3E);
        if (wk->strength == 0) {
            CpSnd_pl_vo_Req(wk, 0x21);
            CpSnd_pl_vo_Req(wk, 0x2A);
        }
    }
    pl_char_move(wk);
}

void pl13_sp78();
void pl13_sp78(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y <= 0) {
        wk->step += 1;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x1A);
    }
    pl_char_move(wk);
}

void pl13_sp79();
void pl13_sp79(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        if (wk->strength == 0) {
            wk->step = 0xD;
            pl_char_set(wk, ANIM_KIND_SP, 0x41);
        } else {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        }
    }
    pl_char_move(wk);
}

void pl13_sp7a();
void pl13_sp7a(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        CpSnd_cm_vo_Req(wk, 0x3C);
        CpSnd_cm_vo_Req(wk, 0x11);
        wk->vel_x = 0x28000;
        wk->acc_x = 0;
        rate_x_dir(wk);
        if (wk->strength == 1) {
            wk->vel_y = 0x80000;
            pl_char_set(wk, ANIM_KIND_SP, 0x44);
        } else {
            wk->vel_y = 0xA0000;
            pl_char_set(wk, ANIM_KIND_SP, 0x45);
        }
        CpSnd_pl_vo_Req(wk, 0x2A);
    }
}

void pl13_sp7b();
void pl13_sp7b(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y <= 0) {
        wk->step += 1;
        wk->acc_x = 0;
        if (wk->strength == 1) {
            pl_char_set(wk, ANIM_KIND_SP, 0x1A);
        } else {
            pl_char_set(wk, ANIM_KIND_SP, 0x46);
        }
    }
    pl_char_move(wk);
}

void pl13_sp7c();
void pl13_sp7c(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->step += 1;
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x41);
    }
    pl_char_move(wk);
}

extern void (*pl13_sp8_jp__753[])();
void pl13_sp8();
void pl13_sp8(PLW *wk) {
    pl13_sp8_jp__753[wk->step]();
}

void pl13_sp80();
void pl13_sp80(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x47);
}

void pl13_sp81();
void pl13_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x10, 0x40);
    }
}

void pl13_sp82();
void pl13_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl13_sp83(PLW *wk);
void pl13_sp83(PLW *wk) {
    s16 dx;

    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->hit_flag == 1) {
            pl_char_set(wk, ANIM_KIND_SP, 0x4A);
            return;
        }
        dx = (wk->dir != 0) ? 0x10 : -0x10;
        wk->pos_x += dx;
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
    if ((wk->frm_03 != 0) && (wk->hit_flag == 1)) {
        wk->frm_03 = 0;
        pl_down4_sd(wk);
    }
}

void pl13_sp84();
void pl13_sp84(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl13_sp9_jp__798[])();
void pl13_sp9();
void pl13_sp9(PLW *wk) {
    pl13_sp9_jp__798[wk->step]();
}

void pl13_sp90();
void pl13_sp90(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4B);
}

void pl13_sp91(PLW *wk);
void pl13_sp91(PLW *wk) {
    s32 add;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        if (wk->dir != 0) {
            add = 0x28000;
        } else {
            add = -0x28000;
        }
        wk->pos_fx_x += add;
    }
    if ((s8)wk->frm_flags < 0) {
        if (wk->hit_flag == 1) {
            wk->step = 6;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x51);
            return;
        }
        wk->step = 6;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4E);
    }
}

void pl13_sp92();
void pl13_sp92(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x18000;
            wk->vel_y = 0x50000;
block_11:
            break;
        case 1:
            wk->vel_x = 0x20000;
            wk->vel_y = 0x68000;
            goto block_11;
        case 2:
            wk->vel_x = 0x28000;
            wk->vel_y = 0x80000;
            goto block_11;
        }
        wk->acc_x = -0x1000;
        wk->acc_y = -0x6000;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x54);
    }
}

void pl13_sp93();
void pl13_sp93(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x57);
        CpSnd_cm_vo_Req(wk, 0x3A);
    }
    pl_char_move(wk);
}

void pl13_sp94();
void pl13_sp94(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_y <= 0) {
        wk->step += 1;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1A);
    }
    pl_char_move(wk);
}

void pl13_sp95();
void pl13_sp95(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x1D);
    }
    pl_char_move(wk);
}

void pl13_sp96();
void pl13_sp96(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_02 == 1) {
        wk->frm_02 = 0;
        wk->hit_flag = 0;
        wk->jump_type = 0;
        pl_com_clr(&wk->unk_258[0x10]);
    }
    if ((wk->frm_03 == 1) && (wk->hit_flag != 0) && (wk->jump_type == 1)) {
        temp_s0->juggle_cnt = 0;
        wk->air_flag = 1;
        pl_jump_set(wk);
    }
}

extern void (*pl13_spa_tbl__863[])();
void pl13_spa();
void pl13_spa(PLW *wk) {
    pl13_spa_tbl__863[wk->step]();
}

void pl13_spa0(PLW *wk) {
    pl_to_normal();
}

void pl13_spa1(PLW *wk) {
    pl_to_normal();
}

void pl13_spa2(PLW *wk) {
    pl_to_normal();
}

extern void (*pl13_spb_tbl__880[])();
void pl13_spb();
void pl13_spb(PLW *wk) {
    pl13_spb_tbl__880[wk->step]();
}

void pl13_spb0();
void pl13_spb0(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0x20000;
    wk->vel_y = 0x68000;
    wk->acc_x = -0x1000;
    wk->acc_y = -0x6000;
    pl_char_set(wk, ANIM_KIND_SP, 0x5D);
}

void pl13_spb1();
void pl13_spb1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x5E);
        CpSnd_cm_vo_Req(wk, 0x3A);
    }
    pl_char_move(wk);
}

void pl13_spb2();
void pl13_spb2(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_y <= 0) {
        wk->step += 1;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x5F);
    }
    pl_char_move(wk);
}

void pl13_spb3();
void pl13_spb3(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x60);
    }
    pl_char_move(wk);
}

extern void (*pl13_nage_tbl__911[])();
void pl13_nage();
void pl13_nage(PLW *wk) {
    pl13_nage_tbl__911[wk->step](wk);
    catch_hosei0(wk);
}

void pl13_nage0();
void pl13_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x5A);
        return;
    }
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x5B);
}

void pl13_nage1();
void pl13_nage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            ef_phit_set(wk, -0x40, 0x40);
            catch_out(wk, 0x27);
            return;
        }
        catch_out(wk, 0x28);
        return;
    }
    pl_char_move(wk);
}

void pl13_nage2();
void pl13_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] != 0) {
            wk->dir ^= 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
