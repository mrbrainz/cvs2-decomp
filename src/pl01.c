#include "common.h"
#include "plw.h"
#include "m2c.h"
void hosei_x(PLW *wk);
s32 pl01_sp42_1(PLW *wk);
void pl01_sp3_e();
void pl01_special();
extern void (*pl01_sp0_tbl__454[])();
void pl01_sp0();
void vs12_appear0();
void pl01_win0();
void pl01_spb2();
void pl01_win3();
s32 pl_to_normal();
void pl01_sp83();
s32 efct01_set();
void pl01_init();
void em01_special();

void pl01_init(PLW *wk) {
    efct01_set();
}

extern void (*pl01_win_tbl__42[])();
void pl01_win();
void pl01_win(PLW *wk) {
    pl01_win_tbl__42[wk->step]();
}

void pl01_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl01_win1();
void pl01_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl01_win2(PLW *wk);
void pl01_win2(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->win_pose;
    switch (temp_v1) {                              /* irregular */
    case 0:
    case 3:
        pl_speech(wk, 4);
        break;
    case 2:
    case 5:
        pl_speech(wk, 5);
        break;
    }
    pl_char_set(wk, ANIM_KIND_SYS, wk->win_pose + 0x2C);
}

void pl01_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl01_appear_tbl__70[])();
extern void (*vs00_appear_tbl__71[])();
extern void (*vs12_appear_tbl__72[2])();
void pl01_appear();
void pl01_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if (temp_v1 == 0) {
        vs00_appear_tbl__71[wk->step]();
        return;
    }
    if (temp_v1 == 0x12) {
        vs12_appear_tbl__72[wk->step]();
        return;
    }
    pl01_appear_tbl__70[wk->step]();
}

void pl01_appear0();
void pl01_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl01_appear1();
void pl01_appear1(PLW *wk) {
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

void pl01_appear2();
void pl01_appear2(PLW *wk) {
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

void vs00_appear0(PLW *wk);
void vs00_appear0(PLW *wk) {
    wk->step += 1;
    wk->unk_1B1[1] = 1;
    if (wk->slot == 0) {
        wk->pos_x = -0x1E;
    } else {
        wk->pos_x = 0x1E;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void vs00_appear1();
void vs00_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            CpSnd_pl_vo_Req(wk, 0x3B);
            pl_char_set(wk, ANIM_KIND_SYS, 0x21);
            return;
        }
        pl_char_move(wk);
    }
}

void vs00_appear2();
void vs00_appear2(PLW *wk) {
    s8 temp_a2;

    if (wk->frm_03 == 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->air_flag = 1;
        wk->vel_x = 0x58000;
        wk->vel_y = 0x68000;
        wk->acc_x = -0x1000;
        wk->acc_y = -0x8000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_bstep_sd();
        return;
    }
    pl_char_move(wk);
}

void vs00_appear3(PLW *wk);
void vs00_appear3(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_x(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->unk_1B1[1] = 0;
        if (wk->slot == 0) {
            wk->pos_fx_x = -0x640000;
        } else {
            wk->pos_fx_x = 0x640000;
        }
        land_pos_set(wk);
        pl_bstepe_sd(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0x23);
    }
}

void vs00_appear4();
void vs00_appear4(PLW *wk) {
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

void vs12_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

void vs12_appear1();
void vs12_appear1(PLW *wk) {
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

extern void (*pl01_nk_tbl__161[2])();
extern void (*pl01_np_tbl__160[2])();
extern void (*pl01_sk_tbl__163[2])();
extern void (*pl01_sp_tbl__162[2])();
void pl01_atck();
void pl01_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl01_np_tbl__160[wk->step]();
            return;
        }
        pl01_nk_tbl__161[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl01_sp_tbl__162[wk->step]();
        return;
    }
    pl01_sk_tbl__163[wk->step]();
}

void pl01_nml_p00();
void pl01_nml_p00(void *arg0, s32 arg1) {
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

void pl01_nml_k00();
void pl01_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1E;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
                var_a1 = 8;
            } else {
                var_a1 = 9;
            }
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1F;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x38) {
                var_a1 = 0xA;
            } else {
                var_a1 = 0xB;
            }
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl01_sit_p00();
void pl01_sit_p00(PLW *wk) {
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

void pl01_sit_k00();
void pl01_sit_k00(PLW *wk) {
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

void pl01_jatck_set(PLW *wk);
void pl01_jatck_set(PLW *wk) {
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

static s32 cmd_abise_ck(s32 arg0);
s32 cmd_gc01_ck();
static s32 cmd_hadou_ck_001C6490(PLW *arg0);
s32 cmd_provoke_ck_001C66A0(s32);
static s32 cmd_reppa_ck(s32 arg0);
static s32 cmd_senpu_ck_001C6530(s32 arg0);
static s32 cmd_sinryu_ck(s32 arg0);
static s32 cmd_sippu_ck(s32 arg0);
static s32 cmd_soto_ck(s32 arg0);
static s32 cmd_syoryu_ck_001C62E0(PLW *arg0);
static s32 cmd_zenten_ck(PLW *pl);
void pl01_special_ck();
void pl01_special_ck(s32 arg0) {
    if ((cmd_sippu_ck(arg0) == 0) && (cmd_sinryu_ck(arg0) == 0) && (cmd_reppa_ck(arg0) == 0) && (cmd_syoryu_ck_001C62E0((PLW *) arg0) == 0) && (cmd_abise_ck(arg0) == 0) && (cmd_soto_ck(arg0) == 0) && (cmd_zenten_ck((PLW *) arg0) == 0) && (cmd_hadou_ck_001C6490((PLW *) arg0) == 0) && (cmd_senpu_ck_001C6530(arg0) == 0) && (cmd_provoke_ck_001C66A0(arg0) == 0)) {
        cmd_gc01_ck(arg0);
    }
}

s32 em01_special_ck(PLW *wk);
s32 em01_special_ck(PLW *wk) {
    switch ((u16)wk->sp_id) {
    case SP_KEN_SHINRYUKEN:
    case SP_KEN_SHOURYU_REPPA:
        if (wk->air_flag != 0) goto ret0;
        return em_super_ck(wk);
    case SP_KEN_SHIPPU_JINRAIKYAKU:
        if (wk->air_flag != 0) goto ret0;
        return em_super3_ck(wk);
    case SP_KEN_ZENPOU_TENSHIN:
    case SP_KEN_PROVOKE:
        wk->atck_flag = 0;
    case SP_KEN_SHOURYUKEN:
    case SP_KEN_TATSUMAKI:
    case SP_KEN_RYUSENKYAKU:
        if (wk->air_flag != 0) goto ret0;
        return 1;
    case 13:
        if (wk->air_flag != 0) goto ret0;
        wk->strength = 0;
        return 1;
    case 12:
        if (wk->air_flag != 0) goto ret0;
        wk->strength = 1;
        return 1;
    case SP_KEN_NATAOTOSHI_KICK:
        if (wk->air_flag != 0) goto ret0;
        wk->strength = 2;
        return 1;
    case 8:
        return 0;
    case SP_KEN_HADOUKEN:
        if (wk->air_flag != 0) goto ret0;
        if (wk->shell_cnt != 0) goto ret0;
        return 1;
    case SP_KEN_TATSUMAKI_AIR:
        if (wk->air_flag == 0) goto ret0;
        return 1;
    }
ret0:
    return 0;
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc01_ck(s32 arg0) {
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

s32 super3_ck(s32);
void pl_com_all_clr(s32, s32);
static s32 cmd_sippu_ck(s32 arg0) {
    u8 temp_a1;

    if (cmd_214214k_check(arg0, arg0 + 0x308) == 1) {
        if ((super3_ck(arg0) == 1) && (super_ok_ck((PLW *)arg0) == 1)) {
            pl_super_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 2;
            pl_com_all_clr(arg0, (s32)temp_a1);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_sinryu_ck(s32 arg0) {
    s32 temp_s0;
    s32 v0;

    temp_s0 = arg0 + 0x2E0;
    v0 = cmd_23623k_check(arg0, temp_s0);
    if (v0 == 1) {
        v0 = super_ck((PLW *) arg0);
        if (v0 == 1) {
            v0 = super_ok_ck((PLW *) arg0);
            if (v0 == 1) {
                pl_super_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 4;
                M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                combo_kick(arg0, temp_s0);
                return 1;
            }
        }
    }
    return 0;
}

static s32 cmd_reppa_ck(s32 arg0) {
    s32 uninit_v0;
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x2E8);
    uninit_v0 = cmd_23623p_check((PLW *)arg0, temp_s0);
    if (uninit_v0 == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

extern s32 pl_sp_punch(PLW *, s32 *);
static s32 cmd_syoryu_ck_001C62E0(PLW *arg0) {
    PLW *s1 = arg0;
    s32 s0 = (s32) s1 + 0x2C0;

    if (cmd_623p_check(s1, (void *) s0) == 1) {
        if (pl_sp_ok_ck(s1) == 1) {
            pl_special_set(s1);
            M2C_FIELD((s32) s1, s16 *, 0x200) = 0;
            M2C_FIELD((s32) s1, u8 *, 0xA4) = (u8) M2C_FIELD((s32) s1, u8 *, 0x1B6);
            M2C_FIELD((s32) s1, s8 *, 0x1AF) = 1;
            pl_sp_punch(s1, (void *) s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_abise_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x310);
    if (cmd_421k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0xA;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

extern s32 cmd_214p_check(PLW *pl, s32 arg1);
static s32 cmd_zenten_ck(PLW *pl) {
    s32 temp_s0;

    temp_s0 = (s32) pl + 0x2F0;
    if (cmd_214p_check(pl, temp_s0) == 1) {
        if (pl_sp_ok_ck(pl) == 1) {
            pl_special_set(pl);
            pl->sp_id = SP_KEN_ZENPOU_TENSHIN;
            M2C_FIELD(pl, u8 *, 0xA4) = (u8) pl->opp_dir;
            M2C_FIELD(pl, s8 *, 0x1AF) = 1;
            pl_sp_punch(pl, (s32 *) temp_s0);
            return 1;
        }
    }
    return 0;
}

extern s32 cmd_236p_check(PLW *, s32 *);
static s32 cmd_hadou_ck_001C6490(PLW *arg0) {
    s32 s0;

    s0 = (s32) arg0 + 0x2C8;
    if (cmd_236p_check(arg0, (s32 *) s0) == 1) {
        if ((arg0->shell_cnt == 0) &&
            (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set(arg0);
            arg0->sp_id = SP_KEN_HADOUKEN;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) arg0->opp_dir;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, (s32 *) s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_senpu_ck_001C6530(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x2D0;
    if (cmd_214k_check(arg0, temp_s1) == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            if (pl_sp_ok_ck(arg0) == 1) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 2;
                M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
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

static s32 cmd_soto_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x318;
    if (cmd_41236k_check((PLW *)arg0, (void *)temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *)arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xB;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick((PLW *)arg0, (void *)temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_001C66A0(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

void em01_special(PLW *wk) {
    pl01_special(wk);
}

extern void (*pl01_sp_tbl__449[])();
void pl01_special(PLW *wk) {
    pl01_sp_tbl__449[(u16) wk->sp_id]();
}

void pl01_sp0(PLW *wk) {
    pl01_sp0_tbl__454[wk->step]();
}

void pl01_sp00();
void pl01_sp00(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x40000;
        wk->vel_y = 0x50000;
        break;
    case 1:
        wk->vel_x = 0x78000;
        wk->vel_y = 0x78000;
        break;
    case 2:
        wk->vel_x = 0xB0000;
        wk->vel_y = 0xA0000;
        pls01_set(wk, 0);
        break;
    }
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

M2C_UNK ef_jmp_set(PLW *);
M2C_UNK pl_jump_sd();
void pl01_sp01();
void pl01_sp01(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

M2C_UNK pls01_set(PLW *, M2C_UNK);
void pl01_sp02();
void pl01_sp02(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
        if (wk->strength == 2) {
            pls01_set(wk, 1);
        }
    }
    pl_char_move(wk);
}

void pl01_sp03();
void pl01_sp03(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
    }
    pl_char_move(wk);
}

extern void (*pl01_sp1_tbl__489[])();
void pl01_sp1();
void pl01_sp1(PLW *wk) {
    pl01_sp1_tbl__489[wk->step]();
}

void pl01_sp10();
void pl01_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

M2C_UNK pshl01_set(PLW *, M2C_UNK);
void pl01_sp11();
void pl01_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl01_set(wk, 0);
        wk->shell_cnt += 1;
    }
}

extern void (*pl01_sp2_tbl__504[])();
void pl01_sp2();
void pl01_sp2(PLW *wk) {
    pl01_sp2_tbl__504[wk->step]();
}

void pl01_sp20();
void pl01_sp20(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->unk_196[2] = 1;
    wk->air_flag = 1;
    ef_jmp_set(wk);
    wk->vel_y = 0x40000;
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x28000;
        wk->timer = 0;
        break;
    case 1:
        wk->vel_x = 0x32000;
        wk->timer = 3;
block_10:
        break;
    case 2:
        wk->vel_x = 0x3C000;
        wk->timer = 4;
        goto block_10;
    }
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 9);
}

void pl01_sp21();
void pl01_sp21(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xA);
        return;
    }
    pl_char_move(wk);
}

void pl01_sp22();
void pl01_sp22(PLW *wk) {
    s16 temp_v0;

    if ((s8) wk->frm_flags < 0) {
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 < 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0xD);
            return;
        }
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
}

void pl01_sp23();
void pl01_sp23(PLW *wk) {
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

extern void (*pl01_sp3_tbl__539[])();
void pl01_sp3();
void pl01_sp3(PLW *wk) {
    pl01_sp3_tbl__539[wk->step]();
}

void pl01_sp30(PLW *wk);
void pl01_sp30(PLW *wk) {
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
        switch (temp_v1) {                          /* irregular */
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

void pl01_sp31();
void pl01_sp31(PLW *wk) {
    s16 temp_v0;

    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        pl01_sp3_e(wk);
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

void pl01_sp32();
void pl01_sp32(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        pl01_sp3_e(wk);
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

void pl01_sp33();
void pl01_sp33(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        pl01_sp3_e(wk);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_to_sit();
void pl01_sp34();
void pl01_sp34(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

void pl01_sp3_e(PLW *wk) {
    wk->step = 4;
    land_pos_set(wk);
    wk->air_flag = 0;
    wk->atck_flag = 0;
    pl_land_sd(wk);
    ef_gr_set(wk, 0, 0);
    pl_char_set(wk, ANIM_KIND_SP, 0x11);
}

extern void (*pl01_sp4_tbl__605[])();
void pl01_sp4();
void pl01_sp4(PLW *wk) {
    pl01_sp4_tbl__605[wk->step]();
}

M2C_UNK combo_calc();
M2C_UNK combo_calc();
extern u8 pl01_sp40_tbl__610[];
void pl01_sp40(PLW *wk);
void pl01_sp40(PLW *wk) {
    s32 temp_a1;

    wk->step += 1;
    temp_a1 = wk->strength * 4;
    wk->vel_y = *(s32 *)((u8 *)pl01_sp40_tbl__610 + temp_a1);
    wk->acc_y = -0x6000;
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x12);
}

void pl01_sp41();
void pl01_sp41(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->timer = 9;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xE, 0x1A);
        pl01_sp42_1(wk);
    }
}

void pl01_sp42();
void pl01_sp42(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x13);
        return;
    }
    pl01_sp42_1(wk);
}

extern s16 pl01_sp42_1_tbl__628[4];
s32 pl01_sp42_1(PLW *wk) {
    wk->pos_y = wk->ground_y - pl01_sp42_1_tbl__628[wk->frm_03];
}

void pl01_sp43();
void pl01_sp43(PLW *wk) {
    s16 temp_v0;

    if ((wk->oricom_timer != 0) && (wk->strength == 0) && (wk->hit_flag != 0)) {
        wk->hit_flag = 0;
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->no_atk_flag = 1;
        }
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl01_sp44();
void pl01_sp44(PLW *wk) {
    s16 temp_v0;

    if (wk->oricom_timer != 0) {
        if (wk->strength == 0) {
            if (wk->hit_flag != 0) {
                wk->hit_flag = 0;
                temp_v0 = wk->timer - 1;
                wk->timer = temp_v0;
                if ((s16) temp_v0 == 0) {
                    wk->no_atk_flag = 1;
                }
            }
        }
    }
    pl_rate_add_y(wk);
    if (wk->vel_y < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x16);
    } else if (wk->is_cpu != 0) {
        if ((u32) (Rnd() & 0x1F) < (u8) wk->em_level) {
            wk->frm_time = 1;
            goto block_13;
        }
    } else if (wk->lever_chg != 0) {
        wk->frm_time = 1;
block_13:;
    }
    pl_char_move(wk);
}

void pl01_sp45();
void pl01_sp45(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x17);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl01_sp5_tbl__676[])();
void pl01_sp5();
void pl01_sp5(PLW *wk) {
    pl01_sp5_tbl__676[wk->step]();
}

void pl01_sp50();
void pl01_sp50(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->unk_022 = 1;
    wk->vel_x = 0x80000;
    wk->acc_x = -0x8000;
    rate_x_dir(wk);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1A);
}

void pl01_sp51();
void pl01_sp51(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xE, 0x1A);
    }
    pl_char_move(wk);
}

M2C_UNK ef_smoke_attack_set(PLW *, M2C_UNK);
M2C_UNK super_time_set(PLW *);
extern u8 pl01_sp52_tbl__691[];
void pl01_sp52(PLW *wk);
void pl01_sp52(PLW *wk) {
    s32 temp_a1;
    s8 temp_a0;
    u8 *tbl2;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 < 0) {
        wk->step += 1;
        wk->acc_x = -0x8000;
        wk->acc_y = -0x6000;
        temp_a1 = wk->strength * 8;
        wk->vel_x = *(s32 *)(pl01_sp52_tbl__691 + temp_a1);
        tbl2 = pl01_sp52_tbl__691 + 4;
        wk->vel_y = *(s32 *)(tbl2 + (wk->strength * 8));
        rate_x_dir(wk);
        return;
    }
    if (temp_a0 == 2) {
        wk->frm_03 = 0;
        wk->vel_x = 0x80000;
        wk->acc_x = -0x8000;
        rate_x_dir(wk);
    }
    if (wk->frm_03 == 0) {
        if ((u8) wk->unk_1A3[1] != 0) {
            wk->unk_1A3[1] = 0;
            super_time_set(wk);
            ef_smoke_attack_set(wk, 0x10);
        }
        pl_rate_add_x(wk);
        if (wk->vel_x == 0) {
            wk->vel_x = 0;
            wk->acc_x = 0;
        }
    }
}

void pl01_sp53();
void pl01_sp53(PLW *wk) {
    if (wk->vel_x == 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
    } else {
        if (wk->frm_03 == 0) {
            if (wk->air_flag == 0) {
                wk->air_flag = 1;
                ef_jmp_set(wk);
            }
            pl_rate_add_y(wk);
        }
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

M2C_UNK pl_rate_add_y();
void pl01_sp54();
void pl01_sp54(PLW *wk) {
    pl_rate_add_y();
    if (wk->vel_y < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl01_sp55();
void pl01_sp55(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1D);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl01_sp6_tbl__734[2])();
void pl01_sp6();
void pl01_sp6(PLW *wk) {
    pl01_sp6_tbl__734[wk->step]();
}

void pl01_sp60(PLW *wk);
void pl01_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->unk_240[5] = 1;
    if (wk->dir == 0) {
        wk->vel_x = -0x40000;
    } else {
        wk->vel_x = 0x40000;
    }
    wk->acc_x = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x20);
}

void pl01_sp61();
void pl01_sp61(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

extern void (*pl01_sp7_tbl__755[2])();
void pl01_sp7();
void pl01_sp7(PLW *wk) {
    pl01_sp7_tbl__755[wk->step]();
}

void pl01_sp70();
void pl01_sp70(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    if (!(Rnd() & 1)) {
        CpSnd_pl_vo_Req(wk, 0x10);
    } else {
        CpSnd_pl_vo_Req(wk, 0x11);
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x23);
}

extern void (*pl01_sp8_tbl__767[])();
void pl01_sp8();
void pl01_sp8(PLW *wk) {
    pl01_sp8_tbl__767[wk->step]();
}

void pl01_sp80();
void pl01_sp80(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->air_flag = 1;
    ef_jmp_set(wk);
    wk->vel_x = 0;
    wk->acc_x = 0;
    wk->vel_y = 0x40000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x24);
}

void pl01_sp81();
void pl01_sp81(PLW *wk) {
    pl_rate_add_y();
    if (wk->vel_y <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0xD);
        return;
    }
    pl_char_move(wk);
}

void pl01_sp82();
void pl01_sp82(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 6);
        return;
    }
    pl_char_move(wk);
}

void pl01_sp83(PLW *wk) {
    pl_to_normal();
}

extern void (*pl01_sp9_tbl__794[])();
void pl01_sp9();
void pl01_sp9(PLW *wk) {
    pl01_sp9_tbl__794[wk->step]();
}

void pl01_sp90();
void pl01_sp90(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x25);
}

void pl01_sp91();
void pl01_sp91(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 1, 0x19);
        ef_smoke_attack_set(wk, 0x10);
    }
}

void pl01_sp92();
void pl01_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        wk->wait_timer = 0;
        super_time_set(wk);
    }
}

void pl01_sp93();
void pl01_sp93(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 != 0) {
        if (temp_v1 < 0) {
            wk->step += 1;
        }
        wk->frm_03 = 0;
        hosei_x(wk);
    }
}

void pl01_sp94();
void pl01_sp94(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->air_flag = 1;
    wk->vel_x = 0x60000;
    wk->acc_x = -0x5000;
    wk->vel_y = 0x78000;
    wk->acc_y = -0x3000;
    pl_jump_sd(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x26);
}

void pl01_sp95();
void pl01_sp95(PLW *wk) {
    hosei_x(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_rate_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x27);
        return;
    }
    pl_char_move(wk);
}

void pl01_sp96();
void pl01_sp96(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_x < 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->acc_y = -0x3800;
        pl_char_set(wk, ANIM_KIND_SP, 0x28);
        return;
    }
    pl_char_move(wk);
}

void pl01_sp97();
void pl01_sp97(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        return;
    }
    pl_char_move(wk);
}

void hosei_x(PLW *wk) {
    if (wk->dir == 0) {
        wk->pos_x -= (s8)wk->frm_02;
    } else {
        wk->pos_x += (s8)wk->frm_02;
    }
}

extern void (*pl01_spa_tbl__856[])();
void pl01_spa();
void pl01_spa(PLW *wk) {
    pl01_spa_tbl__856[wk->step]();
}

M2C_UNK ef_smoke_dash_set(PLW *, u8);
void pl01_spa0();
void pl01_spa0(PLW *wk) {
    wk->step += 1;
    wk->air_flag = 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x29);
    ef_smoke_dash_set(wk, (u8) wk->dir);
    pl_jump_sd(wk);
}

void pl01_spa1();
void pl01_spa1(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->acc_x = 0;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x28000;
            wk->vel_y = 0x80000;
            wk->acc_y = -0x8000;
block_11:;
            break;
        case 1:
            wk->vel_x = 0x30000;
            wk->vel_y = 0x88000;
            wk->acc_y = -0x8000;
            goto block_11;
        case 2:
            wk->vel_x = 0x38000;
            wk->vel_y = 0x90000;
            wk->acc_y = -0x8000;
            goto block_11;
        }
        rate_x_dir(wk);
    }
}

void pl01_spa2();
void pl01_spa2(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2C);
        return;
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
}

void pl01_spa3();
void pl01_spa3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl01_spb_tbl__889[])();
void pl01_spb();
void pl01_spb(PLW *wk) {
    pl01_spb_tbl__889[wk->step]();
}

void pl01_spb0();
void pl01_spb0(PLW *wk) {
    u8 temp_a0;

    wk->step += 1;
    wk->crouch = 0;
    super_add(wk, 4);
    temp_a0 = wk->strength;
    switch (temp_a0) {                              /* irregular */
    case 0:
        pl_char_set(wk, ANIM_KIND_SP, 0x2F);
        break;
    case 1:
        pl_char_set(wk, ANIM_KIND_SP, 0x32);
        break;
    case 2:
        pl_char_set(wk, ANIM_KIND_SP, 0x35);
        break;
    }
    if (wk->dir == 0) {
        wk->pos_x = wk->pos_x - 8;
    } else {
        wk->pos_x = wk->pos_x + 8;
    }
}

void pl01_spb1();
void pl01_spb1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        if (wk->lever_act & 0x70) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x38);
        }
    }
}

void pl01_spb2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern void (*pl01_spe_tbl__922[])();
void pl01_spe();
void pl01_spe(PLW *wk) {
    pl01_spe_tbl__922[wk->step]();
}

void pl01_spe0();
void pl01_spe0(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->vel_x = 0x78000;
    wk->vel_y = 0x78000;
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x40);
}

void pl01_spe1();
void pl01_spe1(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

M2C_UNK pl_jump_sub();
void pl01_spe2();
void pl01_spe2(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl01_spe3();
void pl01_spe3(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x41);
    }
    pl_char_move(wk);
}

extern void (*pl01_jnage_tbl__957[])();
extern void (*pl01_nage_tbl1__956[])();
extern void (*pl01_nage_tbl__955[])();
void pl01_nage();
void pl01_nage(PLW *wk) {
    if ((u8) wk->unk_1F8[0] != 0) {
        pl01_jnage_tbl__957[wk->step]();
        catch_hosei0(wk);
        return;
    }
    if (wk->unk_1DA[2] == 0) {
        pl01_nage_tbl__955[wk->step]();
        catch_hosei0(wk);
        return;
    }
    pl01_nage_tbl1__956[wk->step]();
    catch_hosei0(wk);
}

void pl01_nage00();
void pl01_nage00(PLW *wk) {
    wk->step += 1;
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x39);
}

void pl01_nage01();
void pl01_nage01(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x30);
        return;
    }
    pl_char_move(wk);
}

void pl01_nage02();
void pl01_nage02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl01_nage10(PLW *wk);
void pl01_nage10(PLW *wk) {
    wk->step += 1;
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    if (wk->dir != 0) {
        wk->vel_x = -0x30000;
    } else {
        wk->vel_x = 0x30000;
    }
    wk->acc_x = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x3A);
}

void pl01_nage11();
void pl01_nage11(PLW *wk) {
    if (wk->frm_02 != 0) {
        pl_rate_add_x();
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x31);
        return;
    }
    pl_char_move(wk);
}

void pl01_jnage0();
void pl01_jnage0(PLW *wk) {
    s32 temp_a0;

    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x3B);
    wk->unk_1B1[1] = 1;
    temp_a0 = wk->vel_x;
    if (temp_a0 != 0) {
        if (temp_a0 < 0) {
            wk->dir = 1;
        } else {
            wk->dir = 0;
        }
    }
    wk->timer = 0xA;
}

void pl01_jnage1();
void pl01_jnage1(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
    if (wk->timer <= 0) {
        wk->step += 1;
    }
    wk->acc_x = 0;
    pl_char_move(wk);
}

void pl01_jnage2(PLW *wk);
void pl01_jnage2(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32)wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->unk_1B1[1] = 0;
        pl_down1_sd(wk);
        if (wk->dir != 0) {
            wk->vel_x = -0x60000;
        } else {
            wk->vel_x = 0x60000;
        }
        wk->acc_y = 0;
        wk->vel_y = 0;
    }
    pl_char_move(wk);
}

void pl01_jnage3();
void pl01_jnage3(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x3C);
    }
}

M2C_UNK catch_out(PLW *, M2C_UNK);
void pl01_jnage4();
void pl01_jnage4(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x71);
    }
}
