#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pl15_sp_tbl__381[])();
void em15_special();
void pl15_win0();
void pl15_spb0();
void pl15_nage10();
void pl15_win3();
void pl15_init();

void pl15_init(PLW *wk) {

}

extern void (*pl15_win_tbl__42[])();
void pl15_win();
void pl15_win(PLW *wk) {
    pl15_win_tbl__42[wk->step]();
}

void pl15_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl15_win1();
void pl15_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038EA70[];
void pl15_win2();
void pl15_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038EA70 + wk->win_pose) + 0x2C);
}

void pl15_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl15_appear_tbl__66[2])();
void pl15_appear();
void pl15_appear(PLW *wk) {
    pl15_appear_tbl__66[wk->step]();
}

void pl15_appear0(PLW *wk);
void pl15_appear0(PLW *wk) {
    PLW *temp_a1;
    s8 temp_v1;

    temp_a1 = wk->opp;
    wk->step += 1;
    temp_v1 = temp_a1->char_id;
    switch (temp_v1) {
    case 21:
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
        return;
    case 39:
        pl_char_set(wk, ANIM_KIND_SYS, 0x52);
        return;
    case 10:
    case 32:
    case 8:
    case 13:
    case 15:
    case 17:
    case 22:
    case 24:
    case 23:
    case 25:
    case 26:
    case 31:
    case 46:
    case 45:
    case 47:
        pl_char_set(wk, ANIM_KIND_SYS, 0x50);
        return;
    default:
        if (wk->slot == Sys->unk_03B[0xD6]) {
            pl_to_normal();
            return;
        }
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        return;
    }
}

void pl15_appear1(PLW *wk);
void pl15_appear1(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_s0 = wk->opp;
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
        temp_a1 = wk->frm_03;
        if (temp_a1 == 1) {
            if (temp_s0->char_id == CHAR_KIM) {
                pl_speech(wk, (wk->slot == 0) ? 0 : 6);
                goto block_10;
            }
            goto block_7;
        }
block_7:
        if ((temp_a1 == 2) && (temp_s0->char_id == CHAR_CHA)) {
            CpSnd_pl_vo_Req(wk, 0x10);
block_10:
            wk->frm_03 = 0;
        }
    }
}

extern void (*pl15_nk_tbl__117[])();
extern void (*pl15_np_tbl__116[2])();
extern void (*pl15_sk_tbl__119[2])();
extern void (*pl15_sp_tbl__118[2])();
void pl15_atck();
void pl15_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl15_np_tbl__116[wk->step]();
            return;
        }
        pl15_nk_tbl__117[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl15_sp_tbl__118[wk->step]();
        return;
    }
    pl15_sk_tbl__119[wk->step]();
}

void pl15_nml_p00();
void pl15_nml_p00(void *arg0, s32 arg1) {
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

void pl15_nml_k00(void *arg0, M2C_UNK arg1);
void pl15_nml_k00(void *arg0, M2C_UNK arg1) {
    M2C_UNK var_a1;
    u8 temp_v1;

    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v1 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x2A) {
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
        ((PLW *)arg0)->step = 2;
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            M2C_FIELD(arg0, s8 *, 0x3C0) = 8;
            M2C_FIELD(arg0, s8 *, 0x3C1) = 0x40;
            var_a1 = 0x1E;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
                var_a1 = 0xA;
            } else {
                var_a1 = 0xB;
            }
            M2C_FIELD(arg0, s8 *, 0x3C0) = 9;
            M2C_FIELD(arg0, s8 *, 0x3C1) = 0x40;
        }
        break;
    default:
        var_a1 = arg1;
        break;
    }
    pl_atck_nml(arg0, var_a1);
}

static void pl15_to_ura();
void pl15_nml_k02();
void pl15_nml_k02(PLW *wk) {
    u8 temp_v1;

    if (wk->frm_03 != 0) {
        temp_v1 = wk->unk_3C0[1];
        if (temp_v1 == (temp_v1 & wk->lever_act)) {
            pl15_to_ura(wk);
        }
    }
    pl_atck_move(wk);
}

void pl15_sit_p00();
void pl15_sit_p00(PLW *wk) {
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

void pl15_sit_k00();
void pl15_sit_k00(PLW *wk) {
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

void pl15_jatck_set(PLW *wk);
void pl15_jatck_set(PLW *wk) {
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

s32 cmd_gc15_ck();
static s32 cmd_haki_ck(s32 arg0);
static s32 cmd_hangetu_ck(s32 arg0);
static s32 cmd_hien_ck(s32 arg0);
static s32 cmd_hisyo_ck(s32 arg0);
static s32 cmd_hiten_ck(s32 arg0);
static s32 cmd_houou_ck(s32 arg0);
static s32 cmd_kuusa_ck(s32 arg0);
s32 cmd_provoke_ck_0020B570(s32);
static s32 cmd_ryusei_ck(s32 arg0);
static s32 cmd_tenbu_ck(PLW *arg0);
void pl15_special_ck();
void pl15_special_ck(s32 arg0) {
    if ((cmd_tenbu_ck((PLW *) arg0) == 0) && (cmd_houou_ck(arg0) == 0) && (cmd_hiten_ck(arg0) == 0) && (cmd_hangetu_ck(arg0) == 0) && (cmd_hisyo_ck(arg0) == 0) && (cmd_ryusei_ck(arg0) == 0) && (cmd_hien_ck(arg0) == 0) && (cmd_kuusa_ck(arg0) == 0) && (cmd_haki_ck(arg0) == 0) && (cmd_provoke_ck_0020B570(arg0) == 0)) {
        cmd_gc15_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc15_ck(s32 arg0) {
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

s32 em15_special_ck();
s32 em15_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 7:
    case 10:
        return em_super_ck();
    case 8:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return em_super_ck();
        }
        break;
    case 4:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return 1;
        }
        break;
    case 5:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
    case 1:
    case 2:
    case 3:
        return 1;
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_tenbu_ck(PLW *arg0) {
    s32 temp_v0;
    s32 temp_s0;

    temp_s0 = (s32) arg0 + 0x300;
    temp_v0 = cmd_2363214k_check(arg0, temp_s0);
    if (temp_v0 == 1) {
        if (arg0->air_flag != 0) {
            if (land_pos_ck2(arg0, -0x18) == 0) {
                if (super_ck(arg0) == 1) {
                    if (super_ok_ck2(arg0) == 1) {
                        pl_super_set(arg0);
                        arg0->sp_id = SP_KIM_HEAVENLY_PHOENIX_KICK;
                        arg0->atck_flag = 1;
                        combo_kick((s32) arg0, temp_s0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

static s32 cmd_hiten_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x310;
    if (cmd_236236k_check(arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xA;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_houou_ck(s32 arg0) {
    PLW *wk = (PLW *)arg0;
    s8 *base;
    u8 *p;
    u8 save;
    s32 cmd;

    save = wk->strength;
    cmd = arg0 + 0x2F8;
    if (cmd_21416k_check(arg0, cmd) == 1) {
        if (super_ck(wk) == 1) {
            if (super_ok_ck(wk) == 1) {
                pl_super_set(wk);
                wk->sp_id = SP_KIM_PHOENIX_FLATTENER;
                M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
                wk->atck_flag = 1;
                combo_kick(arg0, cmd);
                return 1;
            }
            if (wk->routine_0 == 1 && wk->routine_1 == 0 && wk->routine_2 == 7 && (u16)wk->sp_id == SP_KIM_SPIRIT_OF_CONQUEST_KICK) {
                base = (s8 *)wk->unk_3C0;
                p = (u8 *)(base + 3);
                if (*(u8 *)&wk->unk_3C2[1] == 0) {
                    *p = 1;
                    combo_kick(arg0, cmd);
                    wk->unk_3C4 = wk->strength;
                    wk->strength = save;
                }
            }
        }
    }
    return 0;
}

M2C_UNK pl_special_set(PLW *);
static s32 cmd_kuusa_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2F0);
    if (chg_28p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x6;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

void pl_sp_kick();
static s32 cmd_hisyo_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2E0;
    if (cmd_236k_check(arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, s8 *, 0x157) != 0) && (land_pos_ck2((PLW *) arg0, -0x18) == 0) && (pl_sp_ok_ck2(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_214k_check();
static s32 cmd_hangetu_ck(s32 arg0) {
    void *temp_s0 = (void *)(arg0 + 0x2C8);

    if ((cmd_214k_check(arg0, temp_s0) == 1) && (pl_sp_ok_ck(arg0) == 1)) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 1;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick(arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_hien_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (chg_28k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x2;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_ryusei_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x320);
    if (chg_46k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0xC;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_haki_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_22k_check((PLW *)arg0, temp_s0) == 1 &&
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

s32 cmd_start_check();
s32 cmd_provoke_ck_0020B570(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

void em15_special(PLW *wk) {
    pl15_sp_tbl__381[(u16) wk->sp_id]();
}

extern void (*pl15_sp_tbl__386[])();
void pl15_special();
void pl15_special(PLW *wk) {
    pl15_sp_tbl__386[(u16) wk->sp_id]();
}

extern void (*pl15_sp0_tbl__391[])();
void pl15_sp0();
void pl15_sp0(PLW *wk) {
    pl15_sp0_tbl__391[wk->step]();
}

void pl15_sp00();
void pl15_sp00(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0);
        return;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
}

M2C_UNK pl_mv05(PLW *);
void pl15_sp01(PLW *wk);
void pl15_sp01(PLW *wk) {
    u16 temp_a0;
    u16 temp_a1;
    u8 temp_v1;

    temp_v1 = wk->unk_3C0[1];
    if (temp_v1 != (temp_v1 & wk->lever_act)) {
        wk->step = 2;
        pl_char_set(wk, ANIM_KIND_SP, 1);
        return;
    }
    temp_a1 = wk->lever_trg;
    if ((temp_a1 & 0x200) == 0x200) {
        wk->step = 2;
        wk->atck_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 2);
        wk->acc_x = 0;
        wk->vel_x = 0;
        temp_a0 = wk->lever_act;
        if (temp_a0 & 4) {
            wk->vel_x = 0x30000;
            wk->acc_x = -0x1800;
            goto block_8;
        }
        if (temp_a0 & 8) {
            wk->vel_x = -0x28000;
            wk->acc_x = 0x1800;
block_8:;
        }
        wk->acc_y = 0;
        wk->vel_y = 0;
        return;
    }
    if ((temp_a1 & 0x100) == 0x100) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 1;
        wk->hit_flag = 0;
        wk->shl_hit = 0;
        wk->atck_flag = 1;
        wk->unk_1DE[0] = 0;
        wk->dir = (s8) wk->opp_dir;
        wk->unk_196[2] = 0;
        wk->no_atemi = 0;
        wk->unk_190[0] = 0;
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->acc_y = 0;
        wk->vel_y = 0;
        wk->atck_flag = 1;
        wk->disp_flags = 0;
        wk->alpha = 1.0f;
        wk->unk_1AA[1] = 0xB;
        wk->unk_1DA[0] = 0xB;
        pl_char_set(wk, ANIM_KIND_SP, 3);
        pl_mv05(wk);
        return;
    }
    if ((temp_a1 & 0x20) == 0x20) {
        wk->step = 2;
        wk->atck_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 4);
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->acc_y = 0;
        wk->vel_y = 0;
        return;
    }
    if ((temp_a1 & 0x400) == 0x400) {
        wk->step = 2;
        wk->atck_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 5);
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->acc_y = 0;
        wk->vel_y = 0;
        return;
    }
    if ((temp_a1 & 0x10) == 0x10) {
        wk->step = 2;
        wk->atck_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 6);
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->acc_y = 0;
        wk->vel_y = 0;
        return;
    }
    if (wk->dir != wk->opp_dir) {
        wk->dir = (s8) wk->opp_dir;
        pl_char_set(wk, ANIM_KIND_SP, 7);
    }
    pl_char_move(wk);
}

void pl15_sp02();
void pl15_sp02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir(wk);
    }
}

extern void (*pl15_sp0_tbl__445[])();
void pl15_sp0_em();
void pl15_sp0_em(PLW *wk) {
    pl15_sp0_tbl__445[wk->step]();
}

void pl15_sp00_em(PLW *wk);
void pl15_sp00_em(PLW *wk) {
    s32 var_a1;

    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    wk->atck_flag = 1;
    if (wk->lever_act & 4) {
        wk->unk_3C0[0] = 8;
        var_a1 = 0x1E;
        wk->unk_3C0[1] = 0x40;
    } else {
        var_a1 = (wk->target_dist < 0x30) ? 0xA : 0xB;
        wk->unk_3C0[0] = 9;
        wk->unk_3C0[1] = 0x40;
    }
    pl_atck_nml((s32) wk, var_a1);
}

void pl15_sp01_em();
void pl15_sp01_em(PLW *wk) {
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if (wk->frm_03 != 0) {
        pl_char_set(wk, ANIM_KIND_SP, (s32) wk->unk_3C0[0]);
        wk->step += 1;
        wk->atck_flag = 0;
        wk->crouch = 0;
    }
}

void pl15_sp02_em();
void pl15_sp02_em(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0);
        wk->timer = 2;
        return;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
}

void pl15_sp03_em(PLW *wk);
void pl15_sp03_em(PLW *wk) {
    s32 temp_v0_2;
    u16 temp_a0;

    if (wk->dir != wk->opp_dir) {
        wk->dir = (s8) wk->opp_dir;
        pl_char_set(wk, ANIM_KIND_SP, 7);
    }
    pl_char_move(wk);
    wk->acc_x = 0;
    wk->vel_x = 0;
    wk->acc_y = 0;
    wk->vel_y = 0;
    wk->timer -= 1;
    if (wk->timer <= 0) {
        wk->step = 4;
        wk->atck_flag = 1;
        temp_v0_2 = (u16) wk->em_arg0 & 0xF;
        switch (temp_v0_2) {                        /* irregular */
        case 1:
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 5;
            wk->step = 1;
            wk->hit_flag = 0;
            wk->shl_hit = 0;
            wk->atck_flag = 1;
            wk->unk_1DE[0] = 0;
            wk->dir = (s8) wk->opp_dir;
            wk->unk_196[2] = 0;
            wk->no_atemi = 0;
            wk->unk_190[0] = 0;
            wk->acc_x = 0;
            wk->vel_x = 0;
            wk->acc_y = 0;
            wk->vel_y = 0;
            wk->atck_flag = 1;
            wk->disp_flags = 0;
            wk->alpha = 1.0f;
            wk->unk_1AA[1] = 5;
            wk->unk_1DA[0] = 8;
            pl_char_set(wk, ANIM_KIND_SP, 3);
            pl_mv05(wk);
            return;
        case 2:
            wk->atck_flag = 1;
            pl_char_set(wk, ANIM_KIND_SP, 2);
            wk->acc_x = 0;
            wk->vel_x = 0;
            temp_a0 = wk->lever_act;
            if (temp_a0 & 4) {
                wk->vel_x = 0x30000;
                wk->acc_x = -0x1800;
                goto block_15;
            }
            if (temp_a0 & 8) {
                wk->vel_x = -0x28000;
                wk->acc_x = 0x1800;
block_15:;
            }
            wk->acc_y = 0;
            wk->vel_y = 0;
            return;
        case 3:
            wk->atck_flag = 1;
            pl_char_set(wk, ANIM_KIND_SP, 5);
            wk->acc_x = 0;
            wk->vel_x = 0;
            wk->acc_y = 0;
            wk->vel_y = 0;
            return;
        case 4:
            wk->atck_flag = 1;
            pl_char_set(wk, ANIM_KIND_SP, 6);
            wk->acc_x = 0;
            wk->vel_x = 0;
            wk->acc_y = 0;
            wk->vel_y = 0;
            return;
        case 5:
            wk->atck_flag = 1;
            pl_char_set(wk, ANIM_KIND_SP, 4);
            wk->acc_x = 0;
            wk->vel_x = 0;
            wk->acc_y = 0;
            wk->vel_y = 0;
            return;
        default:
            if (Rnd() & 1) {
                if (wk->dir != wk->opp_dir) {
                    wk->dir = (s8) wk->opp_dir;
                    pl_char_set(wk, ANIM_KIND_SP, 7);
                    return;
                }
            } else {
                pl_char_set(wk, ANIM_KIND_SP, 1);
                wk->atck_flag = 0;
            }
            break;
        }
    }
}

extern void (*pl15_sp1_tbl__501[])();
void pl15_sp1();
void pl15_sp1(PLW *wk) {
    pl15_sp1_tbl__501[wk->step]();
}

void pl15_sp10(PLW *wk);
void pl15_sp10(PLW *wk) {
    wk->step++;
    switch (wk->strength) {
    case 0:
        wk->vel_x = 0x36000;
        wk->vel_y = 0x30000;
        break;
    case 1:
        wk->vel_x = 0x51000;
        wk->vel_y = 0x38000;
        break;
    case 2:
        wk->vel_x = 0x6C000;
        wk->vel_y = 0x40000;
        break;
    }
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 10);
}

M2C_UNK ef_jmp_set(PLW *);
void pl15_sp11();
void pl15_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
    }
}

M2C_UNK ef_gr_hit_set(PLW *, M2C_UNK, M2C_UNK);
void pl15_sp12();
void pl15_sp12(PLW *wk) {
    pl_jump_sub();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xD);
        CpSnd_cm_vo_Req(wk, 0x32);
        ef_gr_hit_set(wk, 0, 0);
    }
}

extern void (*pl15_sp2_tbl__526[])();
void pl15_sp2();
void pl15_sp2(PLW *wk) {
    pl15_sp2_tbl__526[wk->step]();
}

void pl15_sp20();
void pl15_sp20(PLW *wk) {
    wk->step += 1;
    wk->unk_3C2[0] = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x10);
}

void pl15_sp21();
void pl15_sp21(PLW *wk) {

    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        CpSnd_cm_vo_Req(wk, 0x3C);
        switch (wk->strength) {
        case 0:
            wk->vel_y = 0x60000;
            break;
        case 1:
            wk->vel_y = 0x70000;
            break;
        case 2:
            wk->vel_y = 0x80000;
            break;
        }
        wk->vel_x = 0x18000;
        wk->acc_x = 0;
        wk->acc_y = -0x5000;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

static s32 pl15_sp2_sub(s32 arg0);
static s32 pl15_sp2_sub(s32 arg0) {
    pl_jump_sub();
    if (land_pos_ck(arg0) == 1) {
        M2C_FIELD(arg0, s8 *, 7) = 5;
        land_pos_set((PLW *) arg0);
        M2C_FIELD(arg0, s8 *, 0x157) = 0;
        pl_land_sd(arg0);
        ef_gr_set(arg0, 0, 0);
        pl_char_set((PLW *) arg0, ANIM_KIND_SP, M2C_FIELD(arg0, u8 *, 0x142) + 0x13);
        return 0;
    }
    return 1;
}

void pl15_sp22();
void pl15_sp22(PLW *wk) {
    if (pl15_sp2_sub((s32) wk) != 0) {
        pl_char_move(wk);
        if (wk->frm_02 != 0) {
            if (wk->strength == 2) {
                if (wk->is_cpu == 0) {
                    if ((wk->lever_act & 2) && ((wk->lever2_trg & 0x40) == 0x40)) {
                        wk->unk_3C2[0] = 1;
                        goto block_9;
                    }
                } else if ((s32) wk->em_level > 0x18) {
                    wk->unk_3C2[0] = 1;
block_9:;
                }
                if (((u8) wk->unk_3C2[0] != 0) && (wk->hit_flag != 0)) {
                    wk->step += 1;
                    wk->hit_flag = 0;
                }
            }
        } else {
            wk->step = 4;
        }
    }
}

void pl15_sp23();
void pl15_sp23(PLW *wk) {
    if (pl15_sp2_sub((s32) wk) != 0) {
        pl_char_move(wk);
        if (wk->frm_02 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x16);
            wk->acc_y = -0x8000;
        }
    }
}

static s32 pl15_sp2_sub(s32 arg0);
void pl15_sp24();
void pl15_sp24(PLW *arg0) {
    if (pl15_sp2_sub((s32) arg0) != 0) {
        pl_char_move(arg0);
    }
}

extern void (*pl15_sp3_tbl__588[2])();
void pl15_sp3();
void pl15_sp3(PLW *wk) {
    pl15_sp3_tbl__588[wk->step]();
}

void pl15_sp30();
void pl15_sp30(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->unk_196[2] = 1;
    wk->unk_3C2[1] = 0;
    super_add(wk, 4);
    wk->unk_3C0[0] = 0x1D;
    wk->unk_3C0[1] = 0x40;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1A);
}

static void pl15_to_ura();
void pl15_sp31(PLW *wk);
void pl15_sp31(PLW *wk) {
    s8 temp_a0;
    u8 temp_a0_2;

    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - (s8) temp_a0;
        } else {
            wk->pos_x += (s8)temp_a0;
        }
        wk->frm_02 = 0;
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        ef_gr_set(wk, -0x20, 0);
        pshl15_set(wk);
        wk->unk_1B1[1] = 0;
        cam_shake_set(0U);
        CpSnd_cm_vo_Req(wk, 0x34);
    }
    if ((wk->frm_03 == 3) && ((u8) wk->unk_3C2[1] != 0) && (wk->hit_flag != 0) && (super_ck(wk) == 1)) {
        pl_super_set(wk);
        wk->sp_id = SP_KIM_PHOENIX_FLATTENER;
        wk->atck_flag = 1;
        wk->strength = wk->unk_3C4;
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((wk->strength == 2) && (wk->frm_03 == 1)) {
        temp_a0_2 = wk->unk_3C0[1];
        if (temp_a0_2 == (temp_a0_2 & wk->lever_act)) {
            pl15_to_ura(wk);
        }
    }
}

extern void (*pl15_sp4_tbl__626[])();
void pl15_sp4();
void pl15_sp4(PLW *wk) {
    pl15_sp4_tbl__626[wk->step]();
}

void pl15_sp40();
void pl15_sp40(PLW *wk) {

    wk->step += 1;
    super_add(wk, 4);
    switch (wk->strength) {
    case 0:
        wk->vel_x = 0x30000;
        break;
    case 1:
        wk->vel_x = 0x40000;
        break;
    case 2:
        wk->vel_x = 0x50000;
        break;
    }
    wk->acc_x = 0;
    wk->vel_y = -0x36000;
    wk->acc_y = 0;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
}

void pl15_sp41();
void pl15_sp41(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        return;
    }
    pl_char_move(wk);
}

void pl15_sp42();
void pl15_sp42(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
        return;
    }
    if (wk->hit_flag != 0) {
        pl_char_move(wk);
    }
}

extern void (*pl15_sp5_tbl__655[2])();
void pl15_sp5();
void pl15_sp5(PLW *wk) {
    pl15_sp5_tbl__655[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl15_sp50();
void pl15_sp50(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x24);
}

extern void (*pl15_sp6_tbl__664[])();
void pl15_sp6();
void pl15_sp6(PLW *wk) {
    pl15_sp6_tbl__664[wk->step]();
}

void pl15_sp60();
void pl15_sp60(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x25);
}

extern struct { s32 a; s32 b; } pl15_sp61_tbl[];
void pl15_sp61();
void pl15_sp61(PLW *wk) {
    s32 temp_a1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        wk->vel_x = pl15_sp61_tbl[wk->strength].a;
        temp_a1 = wk->strength * 8;
        wk->vel_y = pl15_sp61_tbl[wk->strength].b;
        wk->acc_x = 0;
        wk->acc_y = -0x2000;
        rate_x_dir(wk, temp_a1);
        wk->pos_y -= 0x10;
    }
}

void pl15_sp62();
void pl15_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 9) {
        wk->frm_03 = 0;
        wk->acc_y = -0x8000;
    }
    pl_jump_sub(wk);
    if ((wk->vel_y < 0) && (land_pos_ck((s32) wk) == 1)) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x28);
    }
}

extern void (*pl15_sp6_tbl__689[])();
void pl15_sp7();
void pl15_sp7(PLW *wk) {
    pl15_sp6_tbl__689[wk->step](wk);
    catch_hosei0(wk);
}

M2C_UNK combo_calc();
void pl15_sp70();
void pl15_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2B);
}

void pl15_sp71();
void pl15_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -8, 0x58);
    }
}

M2C_UNK super_time_set(PLW *);
void pl15_sp72();
void pl15_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

extern M2C_UNK pl15_sp73_tbl;
void pl15_sp73(PLW *wk);
void pl15_sp73(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {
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
        rate_x_dir(wk);
        wk->timer = ((s16 *)&pl15_sp73_tbl)[wk->strength];
        wk->vel_y = 0;
        wk->acc_y = -0x1800;
        ef_smoke_attack_set(wk, 0x10);
    }
}

void pl15_sp74(PLW *wk);
void pl15_sp74(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v1;
    u8 *p;

    temp_s0 = wk->opp;
    p = (u8 *)wk + 0x3C0;
    pl_char_move(wk);
    pl_rate_add_x(wk);
    temp_v1 = wk->hit_flag;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 == -1) {
            wk->step = 9;
            p[5] = 0x1E;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2E);
            wk->vel_y = 0x10000;
            wk->acc_y = -0x1800;
            wk->air_flag = 1;
            return;
        }
        wk->step += 1;
        land_pos_set(temp_s0);
        if (wk->hit_flag != -2) {
            ok_catch(wk);
        }
        temp_s0->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        temp_s0->down_flag = 0;
        temp_s0->crouch = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x31);
        return;
    }
    wk->timer -= 1;
    if (wk->timer <= 0) {
        wk->step = 9;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2E);
    }
}

void pl15_sp75();
void pl15_sp75(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->hit_flag != -2) {
            catch_out(wk, 0x9C);
        }
    }
}

extern u8 pl15_sp76_tbl[];
void pl15_sp76();
void pl15_sp76(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x32);
        wk->vel_y = (((s32 *)pl15_sp76_tbl)[wk->strength]);
        wk->air_flag = 1;
        wk->acc_y = 0;
        if (wk->strength == 2) {
            wk->vel_x = 0x20000;
        } else {
            wk->vel_x = 0;
        }
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl15_sp77(PLW *wk);
void pl15_sp77(PLW *wk) {
    s32 result;
    pl_jump_sub();
    if (wk->frm_03 == 3) {
        wk->frm_03 = 0;
        wk->vel_y = 0x20000;
    }
    {
        s32 pl_char_move();
        result = pl_char_move(wk);
    }
    if ((s8) result < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x33);
        wk->acc_y = -0x8000;
    }
}

void pl15_sp78();
void pl15_sp78(PLW *wk) {
    pl_jump_sub();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 0xA;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4F);
    }
}

void pl15_sp79();
void pl15_sp79(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
    }
}

extern void (*pl15_sp6_tbl__774[])();
void pl15_sp8();
void pl15_sp8(PLW *wk) {
    pl15_sp6_tbl__774[wk->step]();
}

M2C_UNK combo_calc();
void pl15_sp80();
void pl15_sp80(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x35);
}

void pl15_sp81();
void pl15_sp81(PLW *wk) {
    pl_jump_sub();
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x10, 0x40);
    }
}

void pl15_sp82(PLW *wk);
void pl15_sp82(PLW *wk) {
    s32 var_v1;

    pl_char_move(wk);
    if (wk->frm_03 != 2) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
        wk->vel_y = -0x36000;
        wk->acc_x = 0;
        if (wk->strength != 0) {
            wk->vel_x = 0x58000;
        } else {
            wk->vel_x = 0x50000;
        }
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        wk->timer = 3;
    }
}


#include "common.h"
#include "plw.h"
s32 sp8_rate_sub(arg0) PLW *arg0; {
    if (arg0->frm_03 == 0) {
        pl_jump_sub();
        if (land_pos_ck((s32) arg0) == 1) {
            arg0->step = 7;
            land_pos_set(arg0);
            pl_land_sd(arg0);
            ef_gr_set(arg0, 0, 0);
            arg0->air_flag = 0;
            pl_char_set(arg0, ANIM_KIND_SP, 0x36);
            return 0;
        }
    }
    return 1;
}

void pl15_sp83();
void pl15_sp83(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v1;

    temp_v1 = wk->hit_flag;
    temp_s0 = wk->opp;
    if (temp_v1 == 1) {
        wk->step += 1;
        wk->hit_flag = 0;
        wk->vel_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        wk->vel_y = 0x22000;
        wk->acc_y = -0xC00;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x37);
        CpSnd_pl_vo_Req(wk, 0x23);
        ok_catch(wk);
        temp_s0->juggle_cnt = 0;
        return;
    }
    if (temp_v1 != 0) {
        wk->hit_flag = 0;
        wk->step = 8;
        wk->vel_x = -0x28000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        wk->vel_y = 0x54000;
        wk->acc_y = -0x4800;
        pl_char_set(wk, ANIM_KIND_SP, 0x3A);
        return;
    }
    pl_char_move(wk);
    sp8_rate_sub(wk);
}

M2C_UNK catch_hosei1();
M2C_UNK catch_out(PLW *, M2C_UNK);
void pl15_sp832();
void pl15_sp832(PLW *wk) {
    wk->step += 1;
    catch_hosei1();
    catch_out(wk, 0x6A);
}

void pl15_sp84();
void pl15_sp84(PLW *wk) {
    if (sp8_rate_sub() != 0) {
        pl_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            wk->vel_x = 0x20000;
            wk->vel_y = 0xC000;
            wk->acc_y = 0;
            if (wk->strength == 2) {
                wk->vel_x = 0x30000;
                wk->vel_y = 0x6000;
                wk->acc_y = 0;
            }
            if (wk->dir == 0) {
                wk->vel_x = -wk->vel_x;
            }
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3B);
        }
    }
}

s32 sp8_rate_sub();
void pl15_sp85();
void pl15_sp85(PLW *arg0) {
    if (sp8_rate_sub() != 0) {
        pl_char_move(arg0);
        if (arg0->frm_03 != 0) {
            arg0->frm_03 = 0;
            arg0->vel_x = 0;
            arg0->acc_y = -0x8000;
        }
    }
}

void pl15_sp8_g();
void pl15_sp8_g(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 7;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x36);
    }
}

extern void (*pl15_spa_tbl__853[])();
void pl15_spa();
void pl15_spa(PLW *wk) {
    pl15_spa_tbl__853[wk->step]();
}

void pl15_spa0();
void pl15_spa0(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3E);
}

void pl15_spa1();
void pl15_spa1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -8, 0x58);
    }
}

void pl15_spa2();
void pl15_spa2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl15_spa3(PLW *wk);
void pl15_spa3(PLW *wk) {
    PLW *temp_s0;
    u8 temp_a0;
    u8 temp_v1;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->hit_flag == 1) {
        wk->step += 1;
        temp_a0 = wk->strength;
        switch (temp_a0) {
        case 0:
            break;
        case 1:
            temp_s0->juggle_cnt -= 1;
            break;
        case 2:
            temp_v1 = temp_s0->juggle_cnt;
            if ((s32) temp_v1 < 2) {
                temp_s0->juggle_cnt = 0;
            } else {
                temp_s0->juggle_cnt = temp_v1 - 2;
            }
            break;
        }
    }
}

extern void (*pl15_spb_tbl__890[])();
void pl15_spb();
void pl15_spb(PLW *wk) {
    pl15_spb_tbl__890[wk->step]();
}

void pl15_spb0(PLW *wk) {
    wk->step += 1;
    wk->unk_3C2[0] = 0;
    wk->strength = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x41);
}

void pl15_spb1();
void pl15_spb1(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        CpSnd_cm_vo_Req(wk, 0x3C);
        wk->vel_y = 0x60000;
        wk->vel_x = 0x18000;
        wk->acc_x = 0;
        wk->acc_y = -0x5000;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl15_spb2();
void pl15_spb2(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x42);
    }
}

static void pl15_to_ura(PLW *wk) {
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->unk_3C0[0]);
    pl_special_set(wk);
    wk->sp_id = 0;
    wk->atck_flag = 0;
    wk->crouch = 0;
}

extern void (*pl15_spc_tbl__915[])();
void pl15_spc();
void pl15_spc(PLW *wk) {
    pl15_spc_tbl__915[wk->step]();
}

void pl15_spc0();
void pl15_spc0(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    wk->crouch = 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x43);
}

void pl15_spc1();
void pl15_spc1(PLW *wk) {
    u8 temp_v1;

    if (wk->frm_03 != 0) {
        wk->step += 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x30000;
            wk->timer = 9;
block_11:
            break;
        case 1:
            wk->vel_x = 0x48000;
            wk->timer = 0xE;
            goto block_11;
        case 2:
            wk->vel_x = 0x60000;
            wk->timer = 0x12;
            goto block_11;
        }
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
}

void pl15_spc2();
void pl15_spc2(PLW *wk) {
    s16 temp_v1;
    u8 temp_a0;

    pl_rate_dir_x(wk);
    pl_char_move(wk);
    pl_at_mv_x(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if (((s16) temp_v1 <= 0) || (wk->hit_flag != 0)) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x46);
        ef_jmp_set(wk);
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->vel_x = 0x28000;
            wk->vel_y = 0x40000;
            wk->acc_x = -0x500;
            wk->acc_y = -0x4800;
block_12:;
            break;
        case 1:
            wk->vel_x = 0x30000;
            wk->vel_y = 0x48000;
            wk->acc_x = -0x500;
            wk->acc_y = -0x4800;
            goto block_12;
        case 2:
            wk->vel_x = 0x38000;
            wk->vel_y = 0x50000;
            wk->acc_x = -0x500;
            wk->acc_y = -0x4800;
            goto block_12;
        }
    }
}

void pl15_spc3();
void pl15_spc3(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_rate_dir();
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if (wk->vel_y <= 0) {
        wk->step += 1;
        wk->acc_y = -0x20000;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x49);
    }
}

void pl15_spc4();
void pl15_spc4(PLW *wk) {
    pl_rate_dir();
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4C);
    }
}

M2C_UNK pl_at_mv_x(PLW *);
void pl15_spc5();
void pl15_spc5(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
}

extern void (*pl15_nage_tbl2__971[])();
extern void (*pl15_nage_tbl__970[])();
void pl15_nage();
void pl15_nage(PLW *wk) {
    if (wk->unk_1DA[2] != 0) {
        pl15_nage_tbl2__971[wk->step]();
    } else {
        pl15_nage_tbl__970[wk->step]();
    }
    catch_hosei0(wk);
}

void pl15_nage00();
void pl15_nage00(PLW *wk) {
    wk->step += 1;
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x18);
}

void pl15_nage01();
void pl15_nage01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x2C);
    }
}

void pl15_nage02();
void pl15_nage02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl15_nage10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x19);
}

void pl15_nage11();
void pl15_nage11(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        ef_phit_set(wk, -0x40, 0x40);
        catch_dm_calc(wk, 0x4D);
        wk->frm_02 = 0;
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x10;
        } else {
            wk->pos_x = wk->pos_x - 0x10;
        }
        ef_phit_set(wk, -0x40, 0x40);
        catch_out(wk, 0x2D);
    }
}
