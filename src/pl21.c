#include "common.h"
#include "plw.h"
void vs22_appear0();
void vs1c_appear0();
#include "m2c.h"
void pl21_special();
void vs09_appear0_002333E0();
void pl21_win0();
extern void (*pl21_sp0_tbl__474[])();
void pl21_sp0();
void pl21_sit_p01();
void pl21_sit_k01();
void pl21_nml_p01();
s32 pl_atck_move();
void pl21_nml_k01();
void pl21_init();
void em21_special();

void pl21_init(PLW *wk) {

}

extern void (*pl21_win_tbl__42[])();
void pl21_win();
void pl21_win(PLW *wk) {
    pl21_win_tbl__42[wk->step]();
}

void pl21_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl21_win1();
void pl21_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_00390240[];
extern u8 win_chr_time__58[];
void pl21_win2();
void pl21_win2(PLW *wk) {
    u8 temp_s1;
    PLW *hp_opp = wk->opp;

    wk->step += 1;
    if (hp_opp->char_id == CHAR_SAG) {
        wk->win_pose = 3;
    } else if (wk->win_pose == 3) {
        wk->win_pose = 0;
    }
    temp_s1 = *((u8 *)win_chr_tbl__57_00390240 + wk->win_pose);
    pl_char_set(wk, ANIM_KIND_SYS, temp_s1 + 0x2C);
    wk->wait_timer = (((s16 *)win_chr_time__58)[(temp_s1 & 0xFF)]);
}

void pl21_win3();
void pl21_win3(PLW *wk) {
    struct { s8 p[0x1fc]; s16 v; } *fa_wk_1FC;
    s16 temp_v0;

    fa_wk_1FC = (void *)wk;
    temp_v0 = fa_wk_1FC->v;
    if (temp_v0 != 0) {
        fa_wk_1FC->v = (s16) (temp_v0 - 1);
    }
    if (fa_wk_1FC->v == 0) {
        score_wait_wait(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl21_appear_tbl__77[])();
extern void (*vs09_appear_tbl__78[])();
extern void (*vs1c_appear_tbl__79[])();
extern void (*vs22_appear_tbl__80[])();
void pl21_appear(PLW *wk);
void pl21_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if (temp_v1 == 9) {
        vs09_appear_tbl__78[wk->step]();
    } else if (temp_v1 == 28) {
        vs1c_appear_tbl__79[wk->step]();
    } else if (temp_v1 == 34) {
        vs22_appear_tbl__80[wk->step]();
    } else {
        pl21_appear_tbl__77[wk->step]();
    }
}

void pl21_appear0();
void pl21_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl21_appear1();
void pl21_appear1(PLW *wk) {

    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        if (Rnd() & 1) {
            CpSnd_pl_vo_Req(wk, 0x3A);
            wk->timer = 0x66;
        } else {
            CpSnd_pl_vo_Req(wk, 0x10);
            wk->timer = 0x48;
        }
        pl_char_move(wk);
    }
}

void pl21_appear2();
void pl21_appear2(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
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

void vs09_appear0_002333E0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void vs09_appear1_00233400();
void vs09_appear1_00233400(PLW *wk) {

    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        if (Rnd() & 1) {
            CpSnd_pl_vo_Req(wk, 0x38);
            wk->timer = 0x60;
        } else {
            CpSnd_pl_vo_Req(wk, 0x39);
            wk->timer = 0x5A;
        }
        pl_char_move(wk);
    }
}

void vs09_appear2();
void vs09_appear2(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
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

void vs1c_appear0(PLW *wk) {
    wk->step += 1;
    wk->timer = 0x8C;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void vs1c_appear1();
void vs1c_appear1(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    if (Sys->unk_13F[3] == 0) {
        temp_v0 = fa_wk_1C->v - 1;
        fa_wk_1C->v = temp_v0;
        if ((s16) temp_v0 <= 0) {
            wk->step += 1;
            fa_wk_1C->v = 0x60;
            CpSnd_pl_vo_Req(wk, 0x13);
            pl_char_set(wk, ANIM_KIND_SYS, 0x24);
            return;
        }
        pl_char_move(wk);
    }
}

void vs1c_appear2();
void vs1c_appear2(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step += 1;
        fa_wk_1C->v = 0x5A;
        pl_char_set(wk, ANIM_KIND_SYS, 0x2E);
        return;
    }
    pl_char_move(wk);
}

void vs22_appear0(PLW *wk) {
    wk->step += 1;
    wk->timer = 0xE0;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void vs22_appear1();
void vs22_appear1(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    if (Sys->unk_13F[3] == 0) {
        temp_v0 = fa_wk_1C->v - 1;
        fa_wk_1C->v = temp_v0;
        if ((s16) temp_v0 <= 0) {
            wk->step += 1;
            fa_wk_1C->v = 0x48;
            CpSnd_pl_vo_Req(wk, 0x10);
            pl_char_set(wk, ANIM_KIND_SYS, 0x24);
            return;
        }
        pl_char_move(wk);
    }
}

extern void (*pl21_nk_tbl__171[2])();
extern void (*pl21_np_tbl__170[2])();
extern void (*pl21_sk_tbl__173[2])();
extern void (*pl21_sp_tbl__172[2])();
void pl21_atck();
void pl21_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl21_np_tbl__170[wk->step]();
            return;
        }
        pl21_nk_tbl__171[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl21_sp_tbl__172[wk->step]();
        return;
    }
    pl21_sk_tbl__173[wk->step]();
}

void pl_atck_nml();
void pl21_nml_p00();
void pl21_nml_p00(PLW *wk) {
    s32 var_a1;
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    if (temp_v1 == 0) {
        if (wk->target_dist < 0x20) {
            var_a1 = 0;
        } else {
            var_a1 = 1;
        }
    } else if (temp_v1 == 1) {
        if (wk->target_dist < 0x2C) {
            var_a1 = 2;
        } else {
            var_a1 = 3;
        }
    } else {
        if (wk->target_dist < 0x3A) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
    }
    pl_atck_nml((s32) wk, var_a1);
}

void pl21_nml_p01(PLW *wk) {
    pl_atck_move();
}

void pl_atck_nml();
void pl21_nml_k00();
void pl21_nml_k00(PLW *wk) {
    s32 var_a1;
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    if (temp_v1 == 0) {
        if (wk->target_dist < 0x30) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
    } else if (temp_v1 == 1) {
        if (wk->target_dist < 0x30) {
            var_a1 = 8;
        } else {
            var_a1 = 9;
        }
    } else {
        if (wk->target_dist < 0x34) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
    }
    pl_atck_nml((s32) wk, var_a1);
}

void pl21_nml_k01(PLW *wk) {
    pl_atck_move();
}

void pl_atck_nml(s32, s32);
void pl21_sit_p00();
void pl21_sit_p00(s32 a0) {
    u8 temp_v1;

    M2C_FIELD(a0, s8 *, 7) = (s8) (M2C_FIELD(a0, s8 *, 7) + 1);
    temp_v1 = M2C_FIELD(a0, u8 *, 0x142);
    if (temp_v1 == 0) {
        pl_atck_nml(a0, NML_ANIM_CROUCH_LP);
        return;
    }
    if (temp_v1 == 1) {
        pl_atck_nml(a0, NML_ANIM_CROUCH_MP);
        return;
    }
    pl_atck_nml(a0, NML_ANIM_CROUCH_HP);
}

void pl21_sit_p01(PLW *wk) {
    pl_atck_move();
}

void pl_atck_nml(s32, s32);
void pl21_sit_k00();
void pl21_sit_k00(s32 a0) {
    u8 temp_v1;

    M2C_FIELD(a0, s8 *, 7) = (s8) (M2C_FIELD(a0, s8 *, 7) + 1);
    temp_v1 = M2C_FIELD(a0, u8 *, 0x142);
    if (temp_v1 == 0) {
        pl_atck_nml(a0, NML_ANIM_CROUCH_LK);
        return;
    }
    if (temp_v1 == 1) {
        pl_atck_nml(a0, NML_ANIM_CROUCH_MK);
        return;
    }
    pl_atck_nml(a0, NML_ANIM_CROUCH_HK);
}

void pl21_sit_k01(PLW *wk) {
    pl_atck_move();
}

void pl21_jatck_set();
void pl21_jatck_set(PLW *wk) {
    u8 temp_v1;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 temp_v1_4;

    wk->step = 3;
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            temp_v1 = wk->strength;
            if (temp_v1 == 0) {
                pl_atck_nml((s32) wk, NML_ANIM_NJUMP_LP);
                return;
            }
            if (temp_v1 == 1) {
                pl_atck_nml((s32) wk, NML_ANIM_NJUMP_MP);
                return;
            }
            pl_atck_nml((s32) wk, NML_ANIM_NJUMP_HP);
            return;
        }
        temp_v1_2 = wk->strength;
        if (temp_v1_2 == 0) {
            pl_atck_nml((s32) wk, NML_ANIM_NJUMP_LK);
            return;
        }
        if (temp_v1_2 == 1) {
            pl_atck_nml((s32) wk, NML_ANIM_NJUMP_MK);
            return;
        }
        pl_atck_nml((s32) wk, NML_ANIM_NJUMP_HK);
        return;
    }
    if ((u8) wk->is_kick == 0) {
        temp_v1_3 = wk->strength;
        if (temp_v1_3 == 0) {
            pl_atck_nml((s32) wk, NML_ANIM_DJUMP_LP);
            return;
        }
        if (temp_v1_3 == 1) {
            pl_atck_nml((s32) wk, NML_ANIM_DJUMP_MP);
            return;
        }
        pl_atck_nml((s32) wk, NML_ANIM_DJUMP_HP);
        return;
    }
    temp_v1_4 = wk->strength;
    if (temp_v1_4 == 0) {
        pl_atck_nml((s32) wk, NML_ANIM_DJUMP_LK);
        return;
    }
    if (temp_v1_4 == 1) {
        pl_atck_nml((s32) wk, NML_ANIM_DJUMP_MK);
        return;
    }
    pl_atck_nml((s32) wk, NML_ANIM_DJUMP_HK);
}

static s32 cmd_bgoro_ck(s32 arg0);
static s32 cmd_burai_ck(s32 arg0);
static s32 cmd_densetu_ck(PLW *arg0);
static s32 cmd_fgoro_ck(s32 arg0);
s32 cmd_gc21_ck();
static s32 cmd_hadou_ck_00233EF0(s32 arg0);
static s32 cmd_provoke_ck_00234150(s32 arg0);
static s32 cmd_senpu_ck_00233F90(s32 arg0);
s32 cmd_sp_hadou_ck_00233BF0(s32);
static s32 cmd_sp_syoryu_ck_00233CA0(s32 arg0);
static s32 cmd_syoryu_ck_00233E60(s32 arg0);
void pl21_special_ck();
void pl21_special_ck(s32 arg0) {
    if ((cmd_densetu_ck((PLW *) arg0) == 0) && (cmd_fgoro_ck(arg0) == 0) && (cmd_bgoro_ck(arg0) == 0) && (cmd_sp_hadou_ck_00233BF0(arg0) == 0) && (cmd_sp_syoryu_ck_00233CA0(arg0) == 0) && (cmd_burai_ck(arg0) == 0) && (cmd_syoryu_ck_00233E60(arg0) == 0) && (cmd_hadou_ck_00233EF0(arg0) == 0) && (cmd_senpu_ck_00233F90(arg0) == 0) && (cmd_provoke_ck_00234150(arg0) == 0)) {
        cmd_gc21_ck(arg0);
    }
}

s32 cmd_sp_hadou_ck_00233BF0(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) (arg0 + 0x2E0);
    if (cmd_236236p_check((PLW *) arg0, temp_s1) == 1) {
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

M2C_UNK combo_kick(s32, s32);
s32 cmd_236236k_check(PLW *, s8 *);
static s32 cmd_sp_syoryu_ck_00233CA0(s32 arg0) {
    s32 input_result;
    s32 temp_s0;

    temp_s0 = (s32)arg0 + 0x2E8;
    input_result = cmd_236236k_check((PLW *)arg0, (s8 *)temp_s0);
    if (input_result == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc21_ck(s32 arg0) {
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

static s32 cmd_burai_ck(s32 arg0) {
    s32 temp_s0 = arg0 + 0x2F8;

    if (cmd_214214k_check(arg0, temp_s0) == 1) {
        if (super_ck((PLW *) arg0) == 1) {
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
    return 0;
}

static s32 cmd_syoryu_ck_00233E60(s32 arg0) {
    s32 temp_s0 = arg0 + 0x2C0;

    if (cmd_623p_check((PLW *) arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_hadou_ck_00233EF0(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C8);
    if (cmd_236p_check((PLW *)arg0, temp_s0) == 1) {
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

static s32 cmd_senpu_ck_00233F90(s32 arg0) {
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
            M2C_FIELD(arg0, s16 *, 0x200) = 10;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_fgoro_ck(s32 arg0) {
    if (cmd_236s_check(arg0, arg0 + 0x300) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_bgoro_ck(s32 arg0) {
    if (cmd_214s_check(arg0, arg0 + 0x308) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_provoke_ck_00234150(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            if (pl_sp_ok_ck(arg0) == 1) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 6;
                M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
                M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                return 1;
            }
        } else if (pl_sp_ok_ck2(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_densetu_ck(PLW *arg0) {
    if (cmd_236236s_check(arg0, (u8 *)arg0 + 0x318) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_DAN_CHOHATSU_DENSETSU;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            arg0->strength = 0;
            return 1;
        }
    }
    return 0;
}

s32 em21_special_ck();
s32 em21_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 6:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
    case 2:
        return 1;
    case 1:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return 1;
        }
        break;
    case 3:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return 1;
        }
        break;
    case 5:
    case 7:
    case 11:
        return em_super_ck();
    case 4:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return em_super_ck();
        }
        break;
    }
    return 0;
}

void em21_special(PLW *wk) {
    pl21_special(wk);
}

extern void (*pl21_sp_tbl__469[])();
void pl21_special(PLW *wk) {
    pl21_sp_tbl__469[(u16) wk->sp_id]();
}

void pl21_sp0(PLW *wk) {
    pl21_sp0_tbl__474[wk->step]();
}

void pl21_sp00();
void pl21_sp00(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x30000;
        wk->vel_y = 0x50000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x50000;
        wk->vel_y = 0x70000;
        goto block_9;
    case 2:
        wk->vel_x = 0x70000;
        wk->vel_y = 0x90000;
        goto block_9;
    }
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    wk->unk_022 = 1;
    wk->timer = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 4);
    if ((Rnd() & 7) == 3) {
        wk->invuln_flag = 1;
        wk->unk_189[1] = 6;
        wk->timer = 3;
    }
    wk->unk_190[0] = 0x10;
}

void pl21_sp01();
void pl21_sp01(PLW *wk) {
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = wk->timer;
    if (temp_v0 > 0) {
        temp_v0_2 = temp_v0 - 1;
        wk->timer = temp_v0_2;
        if ((s16) temp_v0_2 > 0) {
            wk->unk_189[1] = 6;
        }
    } else {
        wk->unk_189[1] = 0;
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->invuln_flag = 0;
        wk->unk_190[0] = 0;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl21_sp02();
void pl21_sp02(PLW *wk) {
    pl_rate_add();
    if (wk->acc_x > 0) {
        if (wk->vel_x >= 0) {
            wk->step += 1;
            wk->vel_x = 0;
            wk->acc_x = 0;
            goto block_5;
        }
    } else if (wk->vel_x <= 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
block_5:;
    }
    pl_char_move(wk);
}

void pl21_sp03();
void pl21_sp03(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl21_sp1_tbl__520[])();
void pl21_sp1();
void pl21_sp1(PLW *wk) {
    pl21_sp1_tbl__520[wk->step]();
}

void pl21_sp10();
void pl21_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 7);
}

M2C_UNK pshl21_set(PLW *, M2C_UNK);
void pl21_sp11();
void pl21_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl21_set(wk, 0);
        wk->shell_cnt += 1;
    }
}

extern void (*pl21_sp2_tbl__535[])();
void pl21_sp2();
void pl21_sp2(PLW *wk) {
    pl21_sp2_tbl__535[wk->step]();
}

void pl21_sp20();
void pl21_sp20(PLW *wk) {
    wk->step += 1;
    wk->air_flag = 1;
    wk->unk_196[2] = 1;
    wk->unk_022 = 1;
    pl_jump_sd();
    ef_jmp_set(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xA);
}

void pl21_sp21();
void pl21_sp21(PLW *wk) {
    u8 temp_v1;

    if (wk->frm_03 == 0) {
        wk->step += 1;
        temp_v1 = wk->strength;
        if (temp_v1 == 0) {
            wk->vel_x = 0x48000;
            wk->acc_x = -0x600;
            wk->vel_y = 0x78000;
            wk->acc_y = -0x8800;
        } else if (temp_v1 == 1) {
            wk->vel_x = 0x50000;
            wk->acc_x = -0x600;
            wk->vel_y = 0x56000;
            wk->acc_y = -0x5400;
        } else {
            wk->vel_x = 0x58000;
            wk->acc_x = -0x600;
            wk->vel_y = 0x34000;
            wk->acc_y = -0x2000;
        }
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl21_sp22();
void pl21_sp22(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x10);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl21_sp3_tbl__564[])();
void pl21_sp3();
void pl21_sp3(PLW *wk) {
    pl21_sp3_tbl__564[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl21_sp30();
void pl21_sp30(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    provoke_gauge_up();
    wk->acc_x = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x1D);
}

void pl21_sp31();
void pl21_sp31(PLW *wk) {
    pl_char_move(wk);
    if (pl_jump_sub(wk) == 1) {
        wk->step += 1;
        pl_land_sd(wk);
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x18);
    }
}

extern void (*pl21_sp4_tbl__579[])();
void pl21_sp4();
void pl21_sp4(PLW *wk) {
    pl21_sp4_tbl__579[wk->step]();
}

M2C_UNK combo_calc();
void pl21_sp40();
void pl21_sp40(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x11);
}

void pl21_sp41();
void pl21_sp41(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x1F, 0x58);
    }
    pl_char_move(wk);
}

M2C_UNK shl_super_time_set(PLW *);
void pl21_sp42();
void pl21_sp42(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
    }
}

void pl21_sp43();
void pl21_sp43(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = (s8) wk->frm_flags;
    if (temp_v1 < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((temp_v1 == 0) && (wk->frm_03 != 0)) {
        wk->frm_03 = 0;
        pshl21_set(wk, (wk->strength + 1) & 0xFF);
        wk->shell_cnt += 1;
    }
}

extern void (*pl21_sp5_tbl__612[])();
void pl21_sp5();
void pl21_sp5(PLW *wk) {
    pl21_sp5_tbl__612[wk->step]();
}

extern u8 sp50_rate__617[];
void pl21_sp50(PLW *wk);
void pl21_sp50(PLW *wk) {
    s32 temp_a1;

    wk->step += 1;
    wk->unk_022 = 0;
    temp_a1 = wk->strength * 4;
    wk->vel_x = *(s32 *)(sp50_rate__617 + temp_a1);
    wk->acc_x = -0x8000;
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xD);
}

void pl21_sp51();
void pl21_sp51(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x11, 0x30);
    }
    pl_char_move(wk);
}

void pl21_sp52();
void pl21_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        if ((u8) wk->super_freeze != 0) {
            wk->super_freeze = 0;
            pl_fstep_sd(wk);
            super_time_set(wk);
        }
        pl_rate_dir_x(wk);
        if (wk->vel_x < 0) {
            wk->step += 1;
            pl_rate_clr_x(wk);
        }
    }
}

void pl21_sp53();
void pl21_sp53(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 < 0) {
        wk->step += 1;
        wk->vel_y = 0x90000;
        wk->acc_y = -0x6000;
    }
    pl_rate_dir_x(wk);
    if (wk->vel_x < 0) {
        pl_rate_clr_x(wk);
    }
}

void pl21_sp54();
void pl21_sp54(PLW *wk) {
    if (wk->frm_03 == 0) {
        if (wk->air_flag == 0) {
            wk->air_flag = 1;
            wk->jump_type = 1;
            pl_jump_sd(wk);
            wk->jump_type = 0;
            ef_jmp_set(wk);
        }
        pl_rate_add_y(wk);
        if (wk->vel_y < 0) {
            wk->step += 1;
        }
    }
    pl_char_move(wk);
}

void pl21_sp55();
void pl21_sp55(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->atck_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_move(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl21_sp6_tbl__665[2])();
void pl21_sp6();
void pl21_sp6(PLW *wk) {
    pl21_sp6_tbl__665[wk->step]();
}

void pl21_sp60();
void pl21_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    provoke_gauge_up();
    if (wk->is_cpu == 0) {
        if (!(wk->lever_act & 2)) {
            wk->crouch = 0;
            wk->wait_timer = 0x40;
            pl_char_set(wk, ANIM_KIND_SP, 0x1B);
            return;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        wk->wait_timer = 0x50;
        wk->crouch = 1;
        return;
    }
    if (wk->crouch == 0) {
        wk->wait_timer = 0x40;
        pl_char_set(wk, ANIM_KIND_SP, 0x1B);
        return;
    }
    wk->wait_timer = 0x50;
    pl_char_set(wk, ANIM_KIND_SP, 0x1C);
}

void pl21_sp61();
void pl21_sp61(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->wait_timer - 1;
    wk->wait_timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        if (wk->crouch == 0) {
            pl_to_normal(wk);
            return;
        }
        pl_to_sit(wk);
    }
}

extern void (*pl21_sp7_tbl__692[])();
void pl21_sp7();
void pl21_sp7(PLW *wk) {
    pl21_sp7_tbl__692[wk->step]();
}

void pl21_sp70();
void pl21_sp70(PLW *wk) {
    wk->step += 1;
    wk->unk_022 = 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
}

void pl21_sp71();
void pl21_sp71(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 6, 0x55);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl21_sp72();
void pl21_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl21_sp73();
void pl21_sp73(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
    }
}

extern u8 sp74_rate__719[];
void pl21_sp74();
void pl21_sp74(PLW *wk) {
    s32 temp_a2;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
        temp_a2 = (((s32 *)sp74_rate__719)[wk->strength]);
        wk->vel_x = temp_a2;
        wk->acc_x = -0x8000;
        wk->vel_y = 0x90000;
        wk->acc_y = -0x6000;
        rate_x_dir(wk, -0x8000, temp_a2);
    }
}

void pl21_sp75();
void pl21_sp75(PLW *wk) {

    pl_rate_add();
    if (wk->acc_x < 0) {
        if (wk->vel_x < 0) {
            wk->step = wk->step + 1;
            goto block_5;
        }
    } else if (wk->vel_x > 0) {
        wk->step = wk->step + 1;
block_5:;
    }
    pl_char_move(wk);
}

void pl21_sp76();
void pl21_sp76(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->atck_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl21_sp8_tbl__746[])();
void pl21_sp8();
void pl21_sp8(PLW *wk) {
    pl21_sp8_tbl__746[wk->step]();
}

void pl21_sp80();
void pl21_sp80(PLW *wk) {
    wk->step += 1;
    wk->air_flag = 0;
    wk->atck_flag = 0;
    wk->crouch = 0;
    pl_fstep_sd();
    if ((u16) wk->sp_id == SP_DAN_FORWARD_TAUNT) {
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x12);
    } else {
        wk->vel_x = -0x30000;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x13);
    }
    rate_x_dir(wk);
}

void pl21_sp81();
void pl21_sp81(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->timer = 0x48;
        wk->dir = (s8) wk->opp_dir;
        provoke_gauge_up();
        if ((u16) wk->sp_id == SP_DAN_FORWARD_TAUNT) {
            pl_char_set(wk, ANIM_KIND_SP, 0x14);
            return;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x31);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
}

void pl21_sp82();
void pl21_sp82(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl21_spa_tbl__776[])();
void pl21_spa();
void pl21_spa(PLW *wk) {
    pl21_spa_tbl__776[wk->step]();
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } spa0_rate__781[];
void pl21_spa0();
void pl21_spa0(PLW *wk) {
    s32 temp_a0;
    s32 var_v1;

    wk->step += 1;
    super_add(wk, 4);
    wk->vel_y = spa0_rate__781[wk->strength].f2;
    wk->acc_y = spa0_rate__781[wk->strength].f3;
    temp_a0 = wk->strength * 0x10;
    var_v1 = spa0_rate__781[wk->strength].f0;
    wk->acc_x = spa0_rate__781[wk->strength].f1;
    if (wk->unk_022 < 0) {
        var_v1 = -var_v1;
        wk->vel_x = (s32) wk->vel_x >> 1;
    }
    if (wk->dir == 0) {
        var_v1 = -var_v1;
    }
    wk->vel_x += var_v1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x27);
}

void pl21_spa1();
void pl21_spa1(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->crouch = 1;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x10);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl21_spb_tbl__798[])();
void pl21_spb();
void pl21_spb(PLW *wk) {
    pl21_spb_tbl__798[wk->step]();
}

void pl21_spb0();
void pl21_spb0(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    wk->strength = 2;
    wk->unk_240[5] = 1;
    wk->unk_022 = 1;
    combo_calc(wk);
    wk->sp_gauge = 0;
    pl_char_set(wk, ANIM_KIND_SP, 3);
}

void pl21_spb1();
void pl21_spb1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        wk->wait_timer = 0x32;
        pl_spcom_ef(wk, -0x26, 0x3E);
    }
    pl_char_move(wk);
}

void pl21_spb2();
void pl21_spb2(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    struct { s8 p[0x1fc]; s16 v; } *fa_wk_1FC;
    s16 temp_v1;

    fa_wk_1FC = (void *)wk;
    fa_wk_1E = (void *)wk;
    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1FC->v - 1;
    fa_wk_1FC->v = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        fa_wk_1FC->v = 0;
        fa_wk_1C->v = 0;
        fa_wk_1E->v = 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl21_spb3();
void pl21_spb3(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer2 - 1;
    wk->timer2 = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step += 1;
        wk->vel_x = 0x48000;
        wk->acc_x = 0;
        rate_x_dir();
        pl_char_set(wk, ANIM_KIND_SP, 0x21);
        pl_fstep_sd(wk);
    }
    pl_char_move(wk);
}

extern u8 spb_gp__827[];
extern u8 spb_time__826[];
extern u8 spb_voice__825[];
M2C_UNK pl_gp_calc();
void pl21_spb4();
void pl21_spb4(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if ((Sys->unk_13E == 0) || (Sys->unk_13B == 0) || (Sys->unk_032 == 0)) {
            wk->step += 1;
            CpSnd_pl_vo_Req(wk, (s32) *((u8 *)spb_voice__825 + wk->wait_timer));
            wk->timer2 = (s16) *((u8 *)spb_time__826 + wk->wait_timer);
            pl_gp_calc(wk, (((s32 *)spb_gp__827)[wk->wait_timer]), -1);
            wk->wait_timer += 1;
            wk->timer += 1;
            wk->dir = (s8) wk->opp_dir;
            provoke_gauge_up(wk);
            pl_char_set(wk, ANIM_KIND_SP, 0x1E);
            return;
        }
        pl_to_sit(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl21_spb_f0();
void pl21_spb_f0(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->timer2 = 0x30;
        pl_char_set(wk, ANIM_KIND_SP, 0x1F);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

M2C_UNK pl_gp_calc(PLW *, M2C_UNK, M2C_UNK);
void pl21_spb_f1();
void pl21_spb_f1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->jump_type = 1;
        pl_jump_sd(wk);
        wk->jump_type = 0;
        ef_jmp_set(wk);
        wk->vel_x = 0x1C000;
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x5000;
        rate_x_dir(wk);
        pl_gp_calc(wk, 0x186A0, -1);
    }
}

void pl21_spb_f2(PLW *wk);
void pl21_spb_f2(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v0;
    s8 temp_v0_2;

    temp_s0 = wk->opp;
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        if ((Sys->unk_13E == 0) || (Sys->unk_13B == 0) || (Sys->unk_032 == 0)) {
            wk->timer = 0x70;
            wk->dir = (s8) wk->opp_dir;
            pl_gp_calc(wk, 0x186A0, -1);
            temp_v0 = wk->groove;
            switch (temp_v0) {                      /* switch 1 */
            case -1:
                break;
            case 0:                                 /* switch 1 */
                super_calc(wk, 0xA8);
                break;
            case 1:                                 /* switch 1 */
                super_calc(wk, 0x90);
                break;
            case 2:                                 /* switch 1 */
                super_calc(wk, 0xC0);
                break;
            case 3:                                 /* switch 1 */
                super_calc(wk, 0x64);
                break;
            case 4:                                 /* switch 1 */
                super_calc(wk, 0xD8);
                break;
            case 5:                                 /* switch 1 */
                super_calc(wk, 0x48);
                break;
            }
            sp_gauge_up_sub(wk);
            temp_v0_2 = temp_s0->groove;
            switch (temp_v0_2) {                    /* switch 2 */
            case -1:
                break;
            case 0:                                 /* switch 2 */
                super_calc(temp_s0, 0x40);
                break;
            case 1:                                 /* switch 2 */
                super_calc(temp_s0, 0x37);
                break;
            case 2:                                 /* switch 2 */
                super_calc(temp_s0, 0x49);
                break;
            case 3:                                 /* switch 2 */
                super_calc(temp_s0, 0x25);
                break;
            case 4:                                 /* switch 2 */
                super_calc(temp_s0, 0x52);
                break;
            case 5:                                 /* switch 2 */
                super_calc(temp_s0, 0x1C);
                break;
            }
            sp_gauge_up_sub(temp_s0);
            pl_char_set(wk, ANIM_KIND_SP, 0x20);
        } else {
            pl_to_normal(wk);
        }
    }
}

void pl21_spb_f3();
void pl21_spb_f3(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        CpSnd_pl_vo_Req(wk, 0x15);
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl21_spc_tbl__895[])();
void pl21_spc();
void pl21_spc(PLW *wk) {
    pl21_spc_tbl__895[wk->step]();
}

void pl21_spc0();
void pl21_spc0(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0x50000;
    wk->vel_y = 0x70000;
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    pl_char_set(wk, ANIM_KIND_SP, 0x32);
}

M2C_UNK ef_jmp_set(PLW *);
M2C_UNK pl_jump_sd();
void pl21_spc1();
void pl21_spc1(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

M2C_UNK pl_rate_dir();
void pl21_spc2();
void pl21_spc2(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_x < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl21_spc3();
void pl21_spc3(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl21_nage_tbl__929[])();
void pl21_nage();
void pl21_nage(PLW *wk) {
    pl21_nage_tbl__929[wk->step](wk);
    catch_hosei0(wk);
}

void pl21_nage0();
void pl21_nage0(PLW *wk) {
    wk->step += 1;
    wk->dir ^= 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

void pl21_nage1();
void pl21_nage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x57);
            return;
        }
        catch_out(wk, 0x58);
        return;
    }
    pl_char_move(wk);
}

void pl21_nage2();
void pl21_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->dir ^= 1;
        wk->wait_timer = 0x20;
        if (wk->unk_1DA[2] == 0) {
            wk->crouch = 0;
            pl_char_set(wk, ANIM_KIND_SP, 0x1B);
            return;
        }
        wk->crouch = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        return;
    }
    pl_char_move(wk);
}

void pl21_nage3();
void pl21_nage3(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->wait_timer - 1;
    wk->wait_timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        if (wk->crouch == 0) {
            pl_to_normal(wk);
            return;
        }
        pl_to_sit(wk);
    }
}
