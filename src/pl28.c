#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl28_special();
void pl28_win0();
void pl28_sp70();
void pl28_sp30();
extern void (*pl28_appear_tbl__87[])();
void pl28_appear();
void pl28_sit_p01();
void pl28_sit_k01();
void pl28_nml_p01();
s32 pl_atck_move();
void pl28_nml_k01();
s32 efct28_set();
void pl28_init();
void em28_special();

void pl28_init(PLW *wk) {
    efct28_set();
}

extern void (*pl28_win_tbl__42[])();
void pl28_win();
void pl28_win(PLW *wk) {
    pl28_win_tbl__42[wk->step]();
}

void pl28_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl28_win1();
void pl28_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

M2C_UNK pls28_set(PLW *, M2C_UNK);
void pl28_win2();
void pl28_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, wk->win_pose + 0x2C);
    if (wk->win_pose == 2) {
        pls28_set(wk, 1);
    }
}

void pl28_win3(PLW *wk);
void pl28_win3(PLW *wk) {
    s32 temp_a0;
    u8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->win_pose;
    switch (temp_v1) {
    case 2:
        if (wk->frm_03 != 0) {
            wk->step += 1;
            temp_a0 = Rnd() & 1;
            switch (temp_a0) {
            case 0:
                wk->timer = pl_speech(wk, 7);
                break;
            case 1:
                wk->timer = pl_speech(wk, 8);
                break;
            }
        }
        break;
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
        wk->step += 1;
        wk->timer = 0;
        break;
    }
}

void pl28_win4();
void pl28_win4(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        score_wait_wait(wk);
        return;
    }
    pl_char_move(wk);
}

void pl28_appear(PLW *wk) {
    pl28_appear_tbl__87[wk->step]();
}

void pl28_appear0();
void pl28_appear0(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if ((wk->slot == Sys->unk_03B[0xD6]) && (temp_a1->char_id != CHAR_MAK)) {
        pl_to_normal(wk);
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
    pls28_set(wk, 0);
}

void pl28_appear1();
void pl28_appear1(PLW *wk) {
    s32 temp_v0;
    PLW *hp_opp = wk->opp;

    if (Sys->unk_13F[3] == 0) {
        if (wk->frm_03 != 0) {
            wk->step += 1;
            wk->frm_03 = 0;
            if (hp_opp->char_id == CHAR_MAK) {
                wk->timer = pl_speech(wk, 3);
                goto block_11;
            }
            temp_v0 = Rnd() & 1;
            switch (temp_v0) {                      /* irregular */
            case 0:
                wk->timer = pl_speech(wk, 0);
block_11:
                break;
            case 1:
                wk->timer = pl_speech(wk, 1);
                goto block_11;
            }
        }
        pl_char_move(wk);
    }
}

void pl28_appear2();
void pl28_appear2(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v;
    if (temp_v0 != 0) {
        fa_wk_1C->v = (s16) (temp_v0 - 1);
    }
    if ((fa_wk_1C->v == 0) && ((s8) wk->frm_flags < 0)) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x50);
        return;
    }
    pl_char_move(wk);
}

void pl28_appear3();
void pl28_appear3(PLW *wk) {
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

extern void (*pl28_nk_tbl__131[])();
extern void (*pl28_np_tbl__130[])();
extern void (*pl28_sk_tbl__133[2])();
extern void (*pl28_sp_tbl__132[])();
void pl28_atck();
void pl28_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl28_np_tbl__130[wk->step]();
            return;
        }
        pl28_nk_tbl__131[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl28_sp_tbl__132[wk->step]();
        return;
    }
    pl28_sk_tbl__133[wk->step]();
}

void pl28_nml_p00();
void pl28_nml_p00(void *arg0, s32 arg1) {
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
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            var_a1 = 5;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = 0;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl28_nml_p01(PLW *wk) {
    pl_atck_move();
}

extern u8 pl28_p02_tbl__168[];
void pl28_nml_p02();
void pl28_nml_p02(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    wk->vel_x = (((s32 *)pl28_p02_tbl__168)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
}

void pl28_nml_k00();
void pl28_nml_k00(PLW *wk) {
    u8 temp_a2;

    wk->step += 1;
    temp_a2 = wk->strength;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (wk->target_dist < 0x30) {
            pl_atck_nml((s32) wk, NML_ANIM_CLOSE_LK);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_FAR_LK);
        break;
    case 1:
        if (wk->lever_act & 4) {
            wk->step = 2;
            pl_atck_nml((s32) wk, 0x1E);
            wk->unk_196[2] = 1;
            break;
        }
        if (wk->target_dist < 0x32) {
            pl_atck_nml((s32) wk, NML_ANIM_CLOSE_MK);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_FAR_MK);
        break;
    case 2:
        if (wk->target_dist < 0x36) {
            pl_atck_nml((s32) wk, NML_ANIM_CLOSE_HK);
            break;
        }
        wk->step = 2;
        wk->acc_x = 0;
        pl_atck_nml((s32) wk, NML_ANIM_FAR_HK);
        break;
    }
}

void pl28_nml_k01(PLW *wk) {
    pl_atck_move();
}

extern u8 pl28_k02_tbl__202[];
void pl28_nml_k02();
void pl28_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    wk->vel_x = (((s32 *)pl28_k02_tbl__202)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
}

void pl28_sit_p00();
void pl28_sit_p00(PLW *wk) {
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
        wk->step = 2;
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HP);
        break;
    }
}

void pl28_sit_p01(PLW *wk) {
    pl_atck_move();
}

void pl28_sit_p02();
void pl28_sit_p02(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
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

void pl28_sit_k00();
void pl28_sit_k00(PLW *wk) {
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

void pl28_sit_k01(PLW *wk) {
    pl_atck_move();
}

void pl28_jatck_set(PLW *wk);
void pl28_jatck_set(PLW *wk) {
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

s32 cmd_gc28_ck();
s32 cmd_provoke_ck_0024A500(s32);
static s32 cmd_sp_ate_ck(s32);
static s32 cmd_sp_singan_ck(PLW *arg0);
static s32 cmd_vsa_ate_ck(s32 arg0);
static s32 cmd_yoroke_ck(s32 arg0);
static s32 cms_nml_ate_ck(s32 arg0);
void pl28_special_ck();
void pl28_special_ck(s32 arg0) {
    if ((cmd_sp_singan_ck((PLW *) arg0) == 0) && (cmd_sp_ate_ck(arg0) == 0) && (cmd_vsa_ate_ck(arg0) == 0) && (cms_nml_ate_ck(arg0) == 0) && (cmd_yoroke_ck(arg0) == 0) && (cmd_provoke_ck_0024A500(arg0) == 0)) {
        cmd_gc28_ck(arg0);
    }
}

static s32 cmd_sp_ate_ck(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) (arg0 + 0x2E0);
    if (cmd_236236p_check((PLW *) arg0, temp_s1) == 1) {
        if ((M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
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

static s32 cmd_sp_singan_ck(PLW *arg0) {
    s8 *temp_s0;

    temp_s0 = (s8 *) ((u8 *) arg0 + 0x2E8);
    if (cmd_2363214p_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_TOD_MIND_S_EYE_SLINGSHOT;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 0;
            combo_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cms_nml_ate_ck(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x2C0;
    if (cmd_236p_check(arg0, temp_s1) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
                if (pl_sp_ok_ck(arg0) == 1) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 0;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    pl_sp_punch(arg0, temp_s1);
                    return 1;
                }
                goto block_8;
            }
            if (pl_sp_ok_ck2(arg0) == 1) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 2;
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

static s32 cmd_vsa_ate_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C8);
    if (cmd_623p_check((PLW *)arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((PLW *)arg0) == 1)) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_yoroke_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_63214p_check((PLW *)arg0, temp_s0) == 1 &&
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

s32 cmd_start_check();
s32 cmd_provoke_ck_0024A500(s32 arg0) {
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

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc28_ck(s32 arg0) {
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

s32 em28_special_ck(void *arg0);
s32 em28_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 6:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 3:
        return 1;
    case 2:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            return 0;
        }
    case 0:
    case 1:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return 1;
        }
        break;
    case 5:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) != 0) {
            return 0;
        }
    case 4:
        return em_super_ck();
    }
    return 0;
}

void em28_special(PLW *wk) {
    pl28_special(wk);
}

extern void (*pl28_sp_tbl__390[])();
void pl28_special(PLW *wk) {
    pl28_sp_tbl__390[(u16) wk->sp_id]();
}

extern void (*pl28_sp0_tbl__395[])();
void pl28_sp0();
void pl28_sp0(PLW *wk) {
    pl28_sp0_tbl__395[wk->step]();
}

void pl28_sp00();
void pl28_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
}

M2C_UNK pshl28_set(PLW *, M2C_UNK, M2C_UNK);
void pl28_sp01();
void pl28_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl28_set(wk, 0, 0);
        pshl28_set(wk, 0, 1);
        pshl28_set(wk, 0, 2);
    }
}

extern void (*pl28_sp1_tbl__410[])();
void pl28_sp1();
void pl28_sp1(PLW *wk) {
    pl28_sp1_tbl__410[wk->step]();
}

void pl28_sp10();
void pl28_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

void pl28_sp11();
void pl28_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl28_set(wk, 1, 0);
        pshl28_set(wk, 1, 1);
        pshl28_set(wk, 1, 2);
    }
}

extern void (*pl28_sp2_tbl__425[])();
void pl28_sp2();
void pl28_sp2(PLW *wk) {
    pl28_sp2_tbl__425[wk->step]();
}

void pl28_sp20();
void pl28_sp20(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
}

void pl28_sp21();
void pl28_sp21(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl28_set(wk, 2, 0);
        pshl28_set(wk, 2, 1);
        pshl28_set(wk, 2, 2);
    }
}

void pl28_sp22();
void pl28_sp22(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0x20000;
        wk->acc_y = -0x6000;
    }
}

void pl28_sp23();
void pl28_sp23(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0xC);
    }
}

extern void (*pl28_sp3_tbl__454[])();
void pl28_sp3();
void pl28_sp3(PLW *wk) {
    pl28_sp3_tbl__454[wk->step]();
}

void pl28_sp30(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xD);
}

s32 catch_check(PLW *, s32);
void pl28_sp31();
void pl28_sp31(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        if (catch_check(wk, wk->strength + 0x22) == 1) {
            wk->step += 1;
            super_add(wk, 4);
            ok_catch(wk);
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x10);
            pl_catch_sd(wk);
            catch_hosei0(wk);
        }
    }
}

void pl28_sp32();
void pl28_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        catch_out(wk, wk->strength + 0x22);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x13);
    }
    catch_hosei0(wk);
}

extern void (*pl28_sp4_tbl__479[])();
void pl28_sp4();
void pl28_sp4(PLW *wk) {
    pl28_sp4_tbl__479[wk->step]();
}

M2C_UNK combo_calc();
void pl28_sp40();
void pl28_sp40(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x16);
}

void pl28_sp41();
void pl28_sp41(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x18, 0x7E);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl28_sp42();
void pl28_sp42(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl28_sp43();
void pl28_sp43(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl28_set(wk, 3, 0);
        pshl28_set(wk, 3, 1);
        pshl28_set(wk, 3, 2);
        pshl28_set(wk, 3, 3);
        pshl28_set(wk, 3, 4);
        pshl28_set(wk, 3, 5);
    }
}

extern void (*pl28_sp5_tbl__506[])();
void pl28_sp5();
void pl28_sp5(PLW *wk) {
    pl28_sp5_tbl__506[wk->step]();
}

void pl28_sp50();
void pl28_sp50(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x1F);
}

void pl28_sp51();
void pl28_sp51(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x20, 0x50);
    }
    pl_char_move(wk);
}

void pl28_sp52(PLW *wk);
void pl28_sp52(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
        wk->invuln_timer = 0;
        temp_a0 = wk->strength;
        switch (temp_a0) {
        case 0:
            wk->frm_time = 0x14;
            break;
        case 1:
            wk->frm_time = 0x1E;
            break;
        case 2:
            wk->frm_time = 0x28;
            break;
        }
    }
}

void pl28_sp53();
void pl28_sp53(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl28_sp54();
void pl28_sp54(PLW *wk) {
    PLW *hp_opp = wk->opp;
    wk->step += 1;
    hp_opp->hitstop = 0xA;
    ok_catch(wk);
    pl_catch_sd(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
    ef_pgcancel_set(wk, -0x2A, 0x44);
}

M2C_UNK catch_hosei0(PLW *);
void pl28_sp55();
void pl28_sp55(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_hosei0(wk);
    }
}

M2C_UNK catch_dm_calc(PLW *, M2C_UNK);
void pl28_sp56();
void pl28_sp56(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_sp_gr_hit_set(wk, -0x60, 0);
        catch_dm_calc(wk, 0x2E);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        catch_out(wk, 0x28);
        wk->ignore_def_attr = 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1C);
        return;
    }
    catch_hosei0(wk);
}

extern void (*pl28_sp6_tbl__555[2])();
void pl28_sp6();
void pl28_sp6(PLW *wk) {
    pl28_sp6_tbl__555[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl28_sp60();
void pl28_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

extern void (*pl28_sp7_tbl__564[2])();
void pl28_sp7();
void pl28_sp7(PLW *wk) {
    pl28_sp7_tbl__564[wk->step]();
}

void pl28_sp70(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x20);
}

extern void (*pl28_nage_tbl__577[])();
void pl28_nage();
void pl28_nage(PLW *wk) {
    pl28_nage_tbl__577[wk->step](wk);
    catch_hosei0(wk);
}

void pl28_nage0();
void pl28_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 1);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 2);
}

void pl28_nage1();
void pl28_nage1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x20);
            ef_sp_gr_hit_set(temp_s0, 0, 0);
            return;
        }
        ef_phit_set(wk, -0x38, 0x60);
        catch_out(wk, 0x21);
        return;
    }
    pl_char_move(wk);
}

void pl28_nage2();
void pl28_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] == 0) {
            wk->dir ^= 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
