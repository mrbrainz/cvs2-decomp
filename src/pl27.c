#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl27_special();
void vs23_appear0();
void vs15_appear0();
void pl27_win0();
void pl27_sp20();
extern void (*pl27_sp0_tbl__474[])();
void pl27_sp0();
void pl27_win3();
void pl27_sit_p01();
void pl27_sit_k01();
void pl27_nml_p01();
s32 pl_atck_move();
void pl27_nml_k01();
void em27_special();

M2C_UNK pshl27_set();
void pl27_init(s32 a0) {
    M2C_FIELD(a0, s8 *, 0x196) = 1;
    pshl27_set(a0, 0);
}

extern void (*pl27_win_tbl__42[])();
void pl27_win();
void pl27_win(PLW *wk) {
    pl27_win_tbl__42[wk->step]();
}

void pl27_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl27_win1();
void pl27_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_00390D50[];
void pl27_win2();
void pl27_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_00390D50 + wk->win_pose) + 0x2C);
}

void pl27_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl27_appear_tbl__66[])();
extern void (*vs15_appear_tbl__67[])();
extern void (*vs23_appear_tbl__68[])();
void pl27_appear();
void pl27_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if (temp_v1 == 0x15) {
        vs15_appear_tbl__67[wk->step]();
        return;
    }
    if (temp_v1 == 0x23) {
        vs23_appear_tbl__68[wk->step]();
        return;
    }
    pl27_appear_tbl__66[wk->step]();
}

void pl27_appear0();
void pl27_appear0(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    if ((u8) temp_a1->unk_1E1[0] != 1) {
        wk->step = 4;
        wk->timer = 0x48;
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl27_appear1();
void pl27_appear1(PLW *wk) {
    s32 temp_v0;

    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        temp_v0 = Rnd() & 1;
        switch (temp_v0) {                          /* irregular */
        case 0:
            pl_speech(wk, 0);
            break;
        case 1:
            pl_speech(wk, 1);
            break;
        }
        pl_char_move(wk);
    }
}

void pl27_appear2();
void pl27_appear2(PLW *wk) {
    s32 temp_a0;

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
        wk->wait_timer = 0x5A;
        temp_a0 = Rnd() & 1;
        switch (temp_a0) {                          /* irregular */
        case 0:
            pl_speech(wk, 5);
            return;
        case 1:
            pl_speech(wk, 6);
            break;
        }
    }
}

void pl27_appear3();
void pl27_appear3(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
    }
}

void pl27_appear4();
void pl27_appear4(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x52);
    }
}

void pl27_appear5();
void pl27_appear5(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
    }
}

void vs15_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void vs15_appear1();
void vs15_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

void vs15_appear2();
void vs15_appear2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pl_speech(wk, 4);
    }
    pl_char_move(wk);
}

void vs23_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x53);
}

void vs23_appear1();
void vs23_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_speech(wk, 0);
        pl_char_move(wk);
    }
}

void vs23_appear2();
void vs23_appear2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->timer = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    pl_char_move(wk);
}

void vs23_appear3();
void vs23_appear3(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0);
    }
}

extern void (*pl27_nk_tbl__172[])();
extern void (*pl27_np_tbl__171[])();
extern void (*pl27_sk_tbl__174[2])();
extern void (*pl27_sp_tbl__173[])();
void pl27_atck();
void pl27_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl27_np_tbl__171[wk->step]();
            return;
        }
        pl27_nk_tbl__172[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl27_sp_tbl__173[wk->step]();
        return;
    }
    pl27_sk_tbl__174[wk->step]();
}

void pl27_nml_p00(void *arg0, M2C_UNK arg1);
void pl27_nml_p00(void *arg0, M2C_UNK arg1) {
    M2C_UNK var_a1;
    u8 temp_a2;

    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_a2 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_a2) {
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x26) {
            var_a1 = 0;
        } else {
            var_a1 = 1;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x2C) {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0x60000;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = -0x6000;
            if (M2C_FIELD(arg0, s8 *, 0xA4) == 0) {
                M2C_FIELD(arg0, s32 *, 0x90) = (s32) -M2C_FIELD(arg0, s32 *, 0x90);
                M2C_FIELD(arg0, s32 *, 0x98) = (s32) -M2C_FIELD(arg0, s32 *, 0x98);
            }
            var_a1 = 2;
        } else {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0x60000;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = -0x6000;
            if (M2C_FIELD(arg0, s8 *, 0xA4) == 0) {
                M2C_FIELD(arg0, s32 *, 0x90) = (s32) -M2C_FIELD(arg0, s32 *, 0x90);
                M2C_FIELD(arg0, s32 *, 0x98) = (s32) -M2C_FIELD(arg0, s32 *, 0x98);
            }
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
    default:
        var_a1 = arg1;
        break;
    }
    pl_atck_nml(arg0, var_a1);
}

void pl27_nml_p01(PLW *wk) {
    pl_atck_move();
}

void pl27_nml_p02();
void pl27_nml_p02(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        pl_rate_add_x(wk);
    }
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x10;
        } else {
            wk->pos_x = wk->pos_x - 0x10;
        }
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
        pl_to_normal(wk);
    }
}

void pl27_nml_k00(void *arg0, M2C_UNK arg1);
void pl27_nml_k00(void *arg0, M2C_UNK arg1) {
    M2C_UNK var_a1;
    u8 temp_a2;

    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_a2 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0x60000;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = -0x6000;
            if (M2C_FIELD(arg0, s8 *, 0xA4) == 0) {
                M2C_FIELD(arg0, s32 *, 0x90) = (s32) -M2C_FIELD(arg0, s32 *, 0x90);
                M2C_FIELD(arg0, s32 *, 0x98) = (s32) -M2C_FIELD(arg0, s32 *, 0x98);
            }
            var_a1 = 8;
        } else {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0x60000;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = -0x6000;
            if (M2C_FIELD(arg0, s8 *, 0xA4) == 0) {
                M2C_FIELD(arg0, s32 *, 0x90) = (s32) -M2C_FIELD(arg0, s32 *, 0x90);
                M2C_FIELD(arg0, s32 *, 0x98) = (s32) -M2C_FIELD(arg0, s32 *, 0x98);
            }
            var_a1 = 9;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x38) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    default:
        var_a1 = arg1;
        break;
    }
    pl_atck_nml(arg0, var_a1);
}

void pl27_nml_k01(PLW *wk) {
    pl_atck_move();
}

void pl27_nml_k02();
void pl27_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl27_sit_p00();
void pl27_sit_p00(PLW *wk) {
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
        if (wk->lever_act & 4) {
            wk->step = 2;
            wk->vel_x = 0xB0000;
            wk->acc_x = -0x10000;
            ef_smoke_dash_set(wk, (u8) wk->dir);
            pl_atck_nml((s32) wk, 0x1E);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HP);
        break;
    }
}

void pl27_sit_p01(PLW *wk) {
    pl_atck_move();
}

M2C_UNK pl_rate_dir_x(PLW *);
M2C_UNK pl_to_sit(PLW *);
void pl27_sit_p02();
void pl27_sit_p02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

void pl27_sit_k00();
void pl27_sit_k00(PLW *wk) {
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

void pl27_sit_k01(PLW *wk) {
    pl_atck_move();
}

void pl27_jatck_set(PLW *wk);
void pl27_jatck_set(PLW *wk) {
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

static s32 cmd_funsai_ck(s32 arg0);
s32 cmd_gc27_ck();
static s32 cmd_hakai_ck(s32 arg0);
static s32 cmd_hisyo_ck_00247F40(s32 arg0);
static s32 cmd_kaiten_ck_00247CE0(s32 arg0);
static s32 cmd_kuretu_ck(s32 arg0);
s32 cmd_provoke_ck_00248090(s32);
static s32 cmd_sippu_ck_00247E90(s32 arg0);
static s32 cmd_sp_bousou_ck(s32 arg0);
static s32 cmd_sp_sinku_ck(PLW *arg0);
void pl27_special_ck();
void pl27_special_ck(s32 arg0) {
    if ((cmd_sp_sinku_ck((PLW *) arg0) == 0) && (cmd_sp_bousou_ck(arg0) == 0) && (cmd_hakai_ck(arg0) == 0) && (cmd_funsai_ck(arg0) == 0) && (cmd_sippu_ck_00247E90(arg0) == 0) && (cmd_hisyo_ck_00247F40(arg0) == 0) && (cmd_kuretu_ck(arg0) == 0) && (cmd_kaiten_ck_00247CE0(arg0) == 0) && (cmd_provoke_ck_00248090(arg0) == 0)) {
        cmd_gc27_ck(arg0);
    }
}

M2C_UNK combo_kick(PLW *, void *);
static s32 cmd_sp_sinku_ck(PLW *arg0) {
    void *temp_s1;
    PLW *temp_s2;

    temp_s2 = arg0->shell;
    temp_s1 = (u8 *)arg0 + 0x2F8;
    if (cmd_6321463214k_check(arg0, temp_s1) == 1) {
        if ((super_ck(arg0) == 1) && (temp_s2->unk_022 < 2) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_CHA_TORNADO_RIPPER;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_kick(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_sp_bousou_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x2F0);
    if (cmd_2363214p_check((PLW *) arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_kaiten_ck_00247CE0(s32 arg0) {
    s32 temp_s0 = (s32) (PLW *) arg0 + 0x2C0;

    if (rapid_p_check(((PLW *) arg0), temp_s0) == 1) {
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

static s32 cmd_funsai_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C8;
    if (chg_46p_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_hakai_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_632146p_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_sippu_ck_00247E90(s32 arg0) {
    s32 temp_s1;
    void *temp_s2;

    temp_s2 = M2C_FIELD(arg0, void **, 0x3AC);
    temp_s1 = arg0 + 0x2D8;
    if (cmd_63214k_check(arg0, temp_s1) == 1) {
        if ((M2C_FIELD(temp_s2, s8 *, 0x22) < 2) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_hisyo_ck_00247F40(s32 arg0) {
    s32 temp_s0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x3AC);
    temp_s0 = arg0 + 0x2E0;
    if (cmd_623k_check(arg0, temp_s0) == 1) {
        if ((M2C_FIELD(temp_s1, s8 *, 0x22) < 2) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_kuretu_ck(s32 arg0) {
    s32 temp_s1;
    void *temp_s2;

    temp_s2 = M2C_FIELD(arg0, void **, 0x3AC);
    temp_s1 = arg0 + 0x2E8;
    if (cmd_41236k_check(arg0, temp_s1) == 1) {
        if ((M2C_FIELD(temp_s2, s8 *, 0x22) < 2) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_00248090(s32 arg0) {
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
s32 cmd_gc27_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 9;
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

s32 em27_special_ck(void *arg0);
s32 em27_special_ck(void *arg0) {
    u16 temp_v0;
    void *temp_a1;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    temp_a1 = M2C_FIELD(arg0, void **, 0x3AC);
    switch (temp_v0) {
    case 8:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
    case 1:
    case 2:
    yes:
        return 1;
    case 3:
    case 4:
    case 5:
        if (M2C_FIELD(temp_a1, s8 *, 0x22) >= 2) goto zero;
        return 1;
    case 6:
        return em_super_ck();
    case 7:
        if (M2C_FIELD(temp_a1, s8 *, 0x22) < 2) {
            return em_super_ck();
        }
    default:
    zero:
        return 0;
    }
}

void em27_special(PLW *wk) {
    pl27_special(wk);
}

extern void (*pl27_sp_tbl__469[])();
void pl27_special(PLW *wk) {
    pl27_sp_tbl__469[(u16) wk->sp_id]();
}

void pl27_sp0(PLW *wk) {
    pl27_sp0_tbl__474[wk->step]();
}

void pl27_sp00();
void pl27_sp00(PLW *wk) {
    wk->step += 1;
    wk->timer = (s16) ((wk->strength * 2) + 4);
    wk->timer2 = 0x1F;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
}

M2C_UNK pshl27_set(PLW *, M2C_UNK);
void pl27_sp01();
void pl27_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = 0x8000;
        pshl27_set(wk, 1);
    }
}

void pl27_sp02(PLW *wk);
void pl27_sp02(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;

    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        temp_v1_2 = wk->timer - 1;
        wk->timer = temp_v1_2;
        if ((s16) temp_v1_2 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
            return;
        }
        wk->timer2 = 0x1F;
        return;
    }
    if (wk->is_cpu != 0) goto block_12;
    {
        if (cmd_PPP_check(wk) == 1) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
            CpSnd_pl_vo_Req(wk, 0x34);
            return;
        }
        if (wk->raw_lever & 4) {
            wk->pos_fx_x -= wk->vel_x;
        }
        if (wk->raw_lever & 8) {
            wk->pos_fx_x += wk->vel_x;
        }
    }
block_12:
    pl_char_move(wk);
}

extern void (*pl27_sp1_tbl__507[2])();
void pl27_sp1();
void pl27_sp1(PLW *wk) {
    pl27_sp1_tbl__507[wk->step]();
}

void pl27_sp10();
void pl27_sp10(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0;
        wk->acc_x = 0;
        break;
    case 1:
        wk->vel_x = 0x80000;
        wk->acc_x = -0x10000;
block_8:
        break;
    case 2:
        wk->vel_x = 0x100000;
        wk->acc_x = -0x20000;
        goto block_8;
    }
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
}

void pl27_sp11();
void pl27_sp11(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
}

extern void (*pl27_sp2_tbl__530[])();
void pl27_sp2();
void pl27_sp2(PLW *wk) {
    pl27_sp2_tbl__530[wk->step]();
}

void pl27_sp20(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0xB);
}

void pl27_sp21();
void pl27_sp21(PLW *wk) {
    if (wk->frm_03 != 0) {
        if (catch_check(wk, wk->strength + 0x22) == 1) {
            wk->step += 1;
            wk->frm_03 = 0;
            super_add(wk, 4);
            wk->timer = 8;
            ok_catch(wk);
            pl_catch_sd(wk);
            CpSnd_pl_vo_Req(wk, 8);
            pl_char_set(wk, ANIM_KIND_SP, 9);
            catch_hosei0(wk);
            return;
        }
        wk->step = 4;
        pl_char_move(wk);
        return;
    }
    pl_char_move(wk);
}

void pl27_sp22();
void pl27_sp22(PLW *wk) {
    s16 temp_v0;

    pl_char_move(wk);
    catch_hosei0(wk);
    if (wk->frm_03 != 0) {
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 != 0) {
            if (wk->frm_03 == 2) {
                ef_sp_gr_hit_set(wk, -0x30, 0);
            } else {
                ef_sp_gr_hit_set(wk, 0x30, 0);
            }
            wk->frm_03 = 0;
            catch_dm_calc(wk, wk->strength + 0x22);
            CpSnd_cm_vo_Req(wk, 0x35);
            CpSnd_cm_vo_Req(wk, 5);
            return;
        }
        wk->step += 1;
        CpSnd_cm_vo_Req(wk, 0x35);
        CpSnd_cm_vo_Req(wk, 5);
        ef_sp_gr_hit_set(wk, -0x30, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0xA);
        catch_out(wk, wk->strength + 0x25);
    }
}

M2C_UNK pl_to_sit();
void pl27_sp23();
void pl27_sp23(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl27_sp3_tbl__568[2])();
void pl27_sp3();
void pl27_sp3(PLW *wk) {
    pl27_sp3_tbl__568[wk->step]();
}

void pl27_sp30();
void pl27_sp30(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x13);
}

extern void (*pl27_sp4_tbl__577[2])();
void pl27_sp4();
void pl27_sp4(PLW *wk) {
    pl27_sp4_tbl__577[wk->step]();
}

void pl27_sp40();
void pl27_sp40(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x11);
}

extern void (*pl27_sp5_tbl__586[2])();
void pl27_sp5();
void pl27_sp5(PLW *wk) {
    pl27_sp5_tbl__586[wk->step]();
}

void pl27_sp50();
void pl27_sp50(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x12);
}

extern void (*pl27_sp6_tbl__595[])();
void pl27_sp6();
void pl27_sp6(PLW *wk) {
    pl27_sp6_tbl__595[wk->step]();
}

M2C_UNK combo_calc();
void pl27_sp60();
void pl27_sp60(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x14);
}

void pl27_sp61();
void pl27_sp61(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0, 0x92);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set();
void pl27_sp62();
void pl27_sp62(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        switch (wk->strength) {
        case 0:
            wk->timer = 0xA;
            break;
        case 1:
            wk->timer = 0x14;
            break;
        case 2:
            wk->timer = 0x1E;
            break;
        }
        wk->vel_x = 0x60000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl27_sp63();
void pl27_sp63(PLW *wk) {
    s16 temp_v0;
    s8 temp_v1;

    temp_v1 = wk->hit_flag;
    if (temp_v1 == 1) {
        wk->step = 6;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
        ok_catch(wk);
        catch_hosei0(wk);
        return;
    }
    if ((temp_v1 < 0) || (temp_v0 = wk->timer - 1, wk->timer = temp_v0, ((s16) temp_v0 == 0))) {
        wk->step += 1;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x6000;
        wk->vel_x = 0x20000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        wk->air_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x15);
        return;
    }
    pl_rate_add_x();
    pl_char_move(wk);
}

void pl27_sp64();
void pl27_sp64(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x16);
    }
}

void pl27_sp65();
void pl27_sp65(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl27_sp66(PLW *wk);
void pl27_sp66(PLW *wk) {
    PLW *temp_s1;
    s32 temp_a0;

    temp_s1 = wk->opp;
    if (wk->catch_state != 0) {
        catch_out(wk, 0x4C);
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->timer2 = 0;
        pls27_set(wk, 4, 0);
    }
    if ((s8) wk->frm_flags < 0) {
        if (wk->strength != 2) {
            temp_a0 = Rnd() & 3;
            switch (temp_a0) {
            case 0:
                wk->step = 7;
                wk->vel_x = 0xB0000;
                wk->acc_x = -0x10000;
                ef_smoke_dash_set(wk, (u8) wk->dir);
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1B);
                return;
            case 1:
                wk->step = 8;
                wk->vel_y = 0x80000;
                wk->acc_y = -0x6000;
                wk->vel_x = 0x40000;
                wk->acc_x = 0;
                if (wk->dir == 0) {
                    wk->vel_x = -wk->vel_x;
                }
                wk->air_flag = 1;
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1D);
                return;
            case 2:
                wk->step = 9;
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1F);
                return;
            case 3:
                wk->step = 0xA;
                wk->vel_x = 0x80000;
                wk->acc_x = 0;
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
                return;
            }
        } else if (temp_s1->vital < 0) {
            wk->step = 9;
            pl_char_set(wk, ANIM_KIND_SP, 0x26);
            return;
        } else {
            if (dm_catch_check(wk, 0x4E) == 1) {
                wk->step = 0xB;
                wk->timer = 4;
                ok_catch(wk);
                pl_char_set(wk, ANIM_KIND_SP, 0x23);
                catch_hosei0(wk);
                return;
            }
            wk->step = 9;
            pl_char_set(wk, ANIM_KIND_SP, 0x26);
            return;
        }
    }
}

void pl27_sp67();
void pl27_sp67(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl27_sp68();
void pl27_sp68(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 5;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x17);
    }
}

void pl27_sp69();
void pl27_sp69(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl27_sp6a();
void pl27_sp6a(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl27_sp6b();
void pl27_sp6b(PLW *wk) {
    s16 temp_v0;

    pl_char_move(wk);
    catch_hosei0(wk);
    if (wk->frm_03 != 0) {
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 != 0) {
            if (wk->frm_03 == 2) {
                ef_sp_gr_hit_set(wk, -0x30, 0);
            } else {
                ef_sp_gr_hit_set(wk, 0x30, 0);
            }
            wk->frm_03 = 0;
            catch_dm_calc(wk, 0x49);
            CpSnd_cm_vo_Req(wk, 0x35);
            CpSnd_cm_vo_Req(wk, 5);
            return;
        }
        wk->step += 1;
        CpSnd_cm_vo_Req(wk, 0x35);
        CpSnd_cm_vo_Req(wk, 5);
        ef_sp_gr_hit_set(wk, -0x30, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x24);
        catch_out(wk, 0x4A);
    }
}

void pl27_sp6c();
void pl27_sp6c(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl27_sp7_tbl__719[])();
void pl27_sp7();
void pl27_sp7(PLW *wk) {
    pl27_sp7_tbl__719[wk->step]();
}

void pl27_sp70();
void pl27_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0xF);
}

void pl27_sp71();
void pl27_sp71(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0, 0x40);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl27_sp72();
void pl27_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->timer = 0x78;
    }
}

void pl27_sp73();
void pl27_sp73(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x10);
    }
}

extern void (*pl27_sp8_tbl__746[2])();
void pl27_sp8();
void pl27_sp8(PLW *wk) {
    pl27_sp8_tbl__746[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl27_sp80();
void pl27_sp80(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

extern void (*pl27_sp9_tbl__755[2])();
void pl27_sp9();
void pl27_sp9(PLW *wk) {
    pl27_sp9_tbl__755[wk->step]();
}

void pl27_sp90();
void pl27_sp90(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0xB0000;
    wk->acc_x = -0x10000;
    ef_smoke_dash_set(wk, (u8) wk->dir);
    pl_char_set(wk, ANIM_KIND_SP, 0x25);
}

void pl27_sp91();
void pl27_sp91(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

extern void (*pl27_nage_tbl__776[])();
void pl27_nage();
void pl27_nage(PLW *wk) {
    pl27_nage_tbl__776[wk->step](wk);
    catch_hosei0(wk);
}

void pl27_nage0();
void pl27_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 1);
        return;
    }
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SP, 2);
}

void pl27_nage1();
void pl27_nage1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x20);
            ef_phit_set(wk, -0x50, 0x4C);
            return;
        }
        wk->unk_1F2[3] = -1;
        catch_out(wk, 0x21);
        temp_s0->unk_240[9] = 0;
        return;
    }
    pl_char_move(wk);
}

void pl27_nage2();
void pl27_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
