#include "common.h"
#include "plw.h"
#include "m2c.h"
static void kabe_jmp_set_0023DEE0(void *arg0, s32 arg1);
void pl24_special();
void pl24_nage11();
void vs28_appear0();
void vs17_appear0();
void pl24_win2();
void pl24_win0();
void pl24_sp20();
extern void (*pl24_sp0_tbl__544[])();
void pl24_sp0();
void pl24_nage00();
void kabe_jmp_set_R_0023DEA0();
extern s32 scroll_work[];
void kabe_jmp_set_L_0023DEC0();
void pl24_sit_p01();
void pl24_sit_k01();
void pl24_nml_p01();
s32 pl_atck_move();
void pl24_nml_k01();
s32 efct24_set();
void pl24_init();
void em24_special();

void pl24_init(PLW *wk) {
    efct24_set();
}

extern void (*pl24_win_tbl__42[])();
void pl24_win();
void pl24_win(PLW *wk) {
    pl24_win_tbl__42[wk->step]();
}

void pl24_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl24_win1();
void pl24_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl24_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, wk->win_pose + 0x2C);
}

s16 pl_speech(PLW *, M2C_UNK);
void pl24_win3(PLW *wk) {
    wk->step += 1;
    pl_char_move(wk);
    switch (wk->win_pose) {
    case 0:
    case 2:
    case 4:
        switch (Rnd() & 1) {
        case 0:
            pl_speech(wk, 3);
            break;
        case 1:
            pl_speech(wk, 6);
            break;
        }
        wk->timer = 0x4E;
        break;
    case 1:
    case 3:
    case 5:
        switch (Rnd() & 1) {
        case 0:
            pl_speech(wk, 4);
            wk->timer = 0x4E;
            break;
        case 1:
            pl_speech(wk, 5);
            wk->timer = 0x3C;
            break;
        }
        break;
    }
}

void pl24_win4();
void pl24_win4(PLW *wk) {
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

extern void (*pl24_appear_tbl__86[])();
extern void (*vs17_appear_tbl__87[2])();
extern void (*vs28_appear_tbl__88[])();
void pl24_appear();
void pl24_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if (temp_v1 == 0x28) {
        vs28_appear_tbl__88[wk->step]();
        return;
    }
    if (temp_v1 == 0x17) {
        vs17_appear_tbl__87[wk->step]();
        return;
    }
    pl24_appear_tbl__86[wk->step]();
}

void pl24_appear0();
void pl24_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

s16 pl_speech();
void pl24_appear1();
void pl24_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_speech(wk, 2);
        pl_char_move(wk);
    }
}

void pl24_appear2();
void pl24_appear2(PLW *wk) {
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

void vs17_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x52);
}

void vs17_appear1();
void vs17_appear1(PLW *wk) {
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

void vs28_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void vs28_appear1();
void vs28_appear1(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->opp;
    if ((temp_a1->step > 1) && (temp_a1->timer == 0)) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

s16 pl_speech(PLW *, M2C_UNK);
void vs28_appear2();
void vs28_appear2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->timer = pl_speech(wk, 1);
    }
}

void vs28_appear3();
void vs28_appear3(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
    }
}

extern void (*pl24_nk_tbl__156[])();
extern void (*pl24_np_tbl__155[])();
extern void (*pl24_sk_tbl__158[2])();
extern void (*pl24_sp_tbl__157[2])();
void pl24_atck();
void pl24_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl24_np_tbl__155[wk->step]();
            return;
        }
        pl24_nk_tbl__156[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl24_sp_tbl__157[wk->step]();
        return;
    }
    pl24_sk_tbl__158[wk->step]();
}

void pl24_nml_p00();
void pl24_nml_p00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v0;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v0 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v0) {                              /* irregular */
    case 0:
        ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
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

void pl24_nml_p01(PLW *wk) {
    pl_atck_move();
}

s32 pl_rensya();
void pl24_nml_p02();
void pl24_nml_p02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        goto block_10;
    }
    if ((wk->frm_03 < 0) && (pl_rensya() == 1)) {
        wk->step = 0;
        wk->chain_flag = 0;
        return;
    }
    if ((wk->is_cpu == 0) && (wk->hit_flag != 0) && ((wk->lever_trg & 0x700) == 0x200) && !(wk->lever & 0xF)) {
        wk->step += 1;
        wk->hit_flag = 0;
        wk->strength = 1;
        wk->vel_x = 0x100000;
        wk->acc_x = 0;
        pl_rate_dir_x(wk);
        pl_char_set(wk, ANIM_KIND_NML, 0x1F);
        return;
    }
block_10:
    pl_char_move(wk);
}

void pl24_nml_p03();
void pl24_nml_p03(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((wk->is_cpu == 0) && (wk->hit_flag != 0) && ((wk->lever_trg & 0x700) == 0x400) && !(wk->lever & 0xF)) {
        wk->step += 1;
        wk->hit_flag = 0;
        wk->strength = 2;
        wk->vel_x = 0x100000;
        wk->acc_x = 0;
        pl_rate_dir_x(wk);
        pl_char_set(wk, ANIM_KIND_NML, 0x20);
    }
}

s32 dm_catch_check(PLW *, M2C_UNK);
void pl24_nml_p04();
void pl24_nml_p04(PLW *wk) {
    u16 temp_a1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((wk->is_cpu == 0) && (wk->hit_flag != 0)) {
        temp_a1 = wk->lever_trg;
        if ((temp_a1 & 0x70) == 0x40) {
            if (!(wk->lever & 0xF)) {
                wk->step = 2;
                wk->hit_flag = 0;
                wk->is_kick = 1;
                wk->vel_x = 0x80000;
                wk->acc_x = 0;
                if (wk->dir == 0) {
                    wk->vel_x = -wk->vel_x;
                }
                pl_rate_add_x(wk, temp_a1);
                pl_char_set(wk, ANIM_KIND_NML, 0x21);
                return;
            }
            goto block_10;
        }
block_10:
        if (((temp_a1 & 0x700) == 0x400) && ((wk->lever & 0xF) == 2)) {
            if (dm_catch_check(wk, 0x28) == 1) {
                if (wk->hit_flag == 1) {
                    wk->step += 1;
                    ok_catch(wk);
                    pl_catch_sd(wk);
                    pl_char_set(wk, ANIM_KIND_SP, 1);
                    catch_hosei1(wk);
                } else {
                    goto block_16;
                }
            } else {
block_16:
                wk->step = 6;
                pl_char_set(wk, ANIM_KIND_SYS, 0x38);
            }
            wk->hit_flag = 0;
        }
    }
}

void pl24_nml_p05();
void pl24_nml_p05(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x28);
        return;
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

void pl24_nml_p06();
void pl24_nml_p06(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl24_nml_k00(PLW *wk, s32 arg1);
void pl24_nml_k00(PLW *wk, s32 arg1) {
    s32 var_a1;

    var_a1 = arg1;
    wk->step += 1;
    switch (wk->strength) {
    case 0:
        if (wk->target_dist < 0x30) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
        break;
    case 1:
        if (wk->target_dist < 0x30) {
            var_a1 = 8;
        } else {
            var_a1 = 9;
        }
        break;
    case 2:
        if (wk->target_dist < 0x2A) {
            var_a1 = 0xA;
        } else {
            wk->step = 2;
            wk->vel_x = 0x80000;
            wk->acc_x = 0;
            if (wk->dir == 0) {
                wk->vel_x = -wk->vel_x;
            }
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml(wk, var_a1);
}

void pl24_nml_k01(PLW *wk) {
    pl_atck_move();
}

void pl24_nml_k02();
void pl24_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl24_sit_p00();
void pl24_sit_p00(PLW *wk) {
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

void pl24_sit_p01(PLW *wk) {
    pl_atck_move();
}

void pl24_sit_k00();
void pl24_sit_k00(PLW *wk) {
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

void pl24_sit_k01(PLW *wk) {
    pl_atck_move();
}

void pl24_jatck_set(PLW *wk);
void pl24_jatck_set(PLW *wk) {
    wk->step = 3;
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            switch (wk->strength) {
            case 0: pl_atck_nml(wk, NML_ANIM_NJUMP_LP); break;
            case 1:
                if (wk->lever_act & 2) {
                    pl_atck_nml(wk, 0x1E);
                    break;
                }
                pl_atck_nml(wk, NML_ANIM_NJUMP_MP);
                break;
            case 2: pl_atck_nml(wk, NML_ANIM_NJUMP_HP); break;
            }
        } else {
            switch (wk->strength) {
            case 0: pl_atck_nml(wk, NML_ANIM_NJUMP_LK); break;
            case 1: pl_atck_nml(wk, NML_ANIM_NJUMP_MK); break;
            case 2: pl_atck_nml(wk, NML_ANIM_NJUMP_HK); break;
            }
        }
    } else if ((u8) wk->is_kick == 0) {
        switch (wk->strength) {
        case 0: pl_atck_nml(wk, NML_ANIM_DJUMP_LP); break;
        case 1:
            if (wk->lever_act & 2) {
                wk->vel_x = wk->vel_x / 2;
                pl_atck_nml(wk, 0x1E);
                break;
            }
            pl_atck_nml(wk, NML_ANIM_DJUMP_MP);
            break;
        case 2: pl_atck_nml(wk, NML_ANIM_DJUMP_HP); break;
        }
    } else {
        switch (wk->strength) {
        case 0: pl_atck_nml(wk, NML_ANIM_DJUMP_LK); break;
        case 1: pl_atck_nml(wk, NML_ANIM_DJUMP_MK); break;
        case 2: pl_atck_nml(wk, NML_ANIM_DJUMP_HK); break;
        }
    }
}

static s32 cmd_delta2_ck(s32 arg0);
static s32 cmd_delta_ck(PLW *wk);
s32 cmd_gc24_ck();
static s32 cmd_hayagake_ck(s32 arg0);
static s32 cmd_izuna_ck(s32 arg0);
s32 cmd_provoke_ck_0023CA10(s32);
s32 cmd_reppu_ck_0023C990(s32);
static s32 cmd_sp_izuna_ck(PLW *arg0);
static s32 cmd_sp_kick_ck(s32 arg0);
s32 cmd_sp_ranbu_ck_0023C320(s32);
static s32 cmd_tonfa_ck(s32 arg0);
void pl24_special_ck();
void pl24_special_ck(s32 arg0) {
    if ((cmd_sp_izuna_ck((PLW *) arg0) == 0) && (cmd_sp_ranbu_ck_0023C320(arg0) == 0) && (cmd_sp_kick_ck(arg0) == 0) && (cmd_hayagake_ck(arg0) == 0) && (cmd_tonfa_ck(arg0) == 0) && (cmd_delta2_ck(arg0) == 0) && (cmd_izuna_ck(arg0) == 0) && (cmd_delta_ck((PLW *) arg0) == 0) && (cmd_reppu_ck_0023C990(arg0) == 0) && (cmd_provoke_ck_0023CA10(arg0) == 0)) {
        cmd_gc24_ck(arg0);
    }
}

s32 cmd_sp_ranbu_ck_0023C320(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x2E8);
    if (cmd_236236p_check((PLW *) arg0, temp_s0) == 1) {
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

M2C_UNK combo_kick(s32, s32);
static s32 cmd_sp_kick_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F8;
    if (cmd_236236k_check(arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 round2_p_check();
static s32 cmd_sp_izuna_ck(PLW *arg0) {
    s32 temp_v0;
    s8 *temp_s1;

    temp_s1 = (void *) ((u8 *)arg0 + 0x2F0);
    temp_v0 = round2_p_check(arg0, temp_s1);
    if (temp_v0 == 1) {
        if (arg0->air_flag == 1) {
            if ((super_ck(arg0) == 1) && (super_ok_ck2(arg0) == 1)) {
                pl_super_set(arg0);
                arg0->sp_id = SP_MAK_AJARATENGU;
                arg0->atck_flag = 1;
                combo_punch(arg0, temp_s1);
                return 1;
            }
            goto fail;
        }
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_MAK_AJARATENGU;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s1);
            return 1;
        }

    }
fail:
    return 0;
}

static s32 cmd_hayagake_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C8;
    if (cmd_236k_check(arg0, temp_s0) == 1) {
        if ((*(s8 *)(arg0 + 4) == 1) && (*(s8 *)(arg0 + 5) == 0) && (*(s8 *)(arg0 + 6) == 7) && (*(s8 *)(arg0 + 7) == 1) && (*(u16 *)(arg0 + 0x200) == 0xA)) {
            pl_special_set((PLW *) arg0);
            *(u16 *)(arg0 + 0x200) = 1U;
            *(s8 *)(arg0 + 0x1AF) = 1;
            *(s8 *)(arg0 + 0x22) = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            *(u16 *)(arg0 + 0x200) = 1U;
            *(u8 *)(arg0 + 0xA4) = *(u8 *)(arg0 + 0x1B6);
            *(s8 *)(arg0 + 0x1AF) = 1;
            *(s8 *)(arg0 + 0x22) = 0;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_tonfa_ck(s32 arg0) {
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

static s32 cmd_izuna_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D0;
    if (cmd_41236p_check(arg0, temp_s0) == 1 && pl_sp_ok_ck2(arg0) == 1) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 2;
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch(arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_delta_ck(PLW *wk) {
    u8 *temp_s0;

    temp_s0 = (u8 *)wk + 0x2D8;
    if (cmd_214k_check(wk, temp_s0) == 1) {
        if ((wk->routine_0 == 1) && (wk->routine_1 == 0) && (wk->routine_2 == 7) && (wk->step == 1) && ((u16)wk->sp_id == SP_MAK_HAYAGAKE)) {
            pl_special_set(wk);
            wk->sp_id = SP_MAK_SAKA_HAYAGAKE;
            wk->atck_flag = 0;
            wk->unk_022 = 1;
            pl_sp_kick(wk, temp_s0);
            return 1;
        }
        if ((u8)wk->wall_edge != 0) {
            if (pl_sp_ok_ck2(wk) == 1) {
                pl_special_set(wk);
                wk->sp_id = SP_MAK_SAKA_HAYAGAKE_2;
                wk->atck_flag = 1;
                wk->is_kick = 1;
                pl_sp_kick(wk, temp_s0);
                return 1;
            }
        }
        if (pl_sp_ok_ck(wk) == 1) {
            pl_special_set(wk);
            wk->sp_id = SP_MAK_SAKA_HAYAGAKE;
            wk->dir = wk->opp_dir;
            wk->atck_flag = 0;
            wk->unk_022 = 0;
            pl_sp_kick(wk, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_delta2_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x318;
    if (cmd_214p_check(arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1E0) != 0) && (pl_sp_ok_ck2(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_reppu_ck_0023C990(s32 arg0) {
    if (cmd_KKK_check() == 1) {
        if ((M2C_FIELD(arg0, s16 *, 0x144) > 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_0023CA10(s32 arg0) {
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
s32 cmd_gc24_ck(s32 arg0) {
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

s32 em24_special_ck(void *arg0);
s32 em24_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 1:
        M2C_FIELD(arg0, s8 *, 0x22) = 0;
        /* fallthrough */
    case 8:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
        return 1;
    case 4:
        if (M2C_FIELD(arg0, s16 *, 0x144) > 0) {
            return 1;
        }
        break;
    case 3:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            return 0;
        }
        if (M2C_FIELD(arg0, u8 *, 0x1E0) != 0) {
            M2C_FIELD(arg0, s8 *, 0x1F9) = 1;
            return 1;
        }
        break;
    case 11:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            return 0;
        }
        if (M2C_FIELD(arg0, u8 *, 0x1E0) != 0) {
            M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
            return 1;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return 1;
        }
        break;
    case 6:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return em_super_ck();
        }
        break;
    case 5:
        return em_super_ck();
    }
    return 0;
}

void em24_special(PLW *wk) {
    pl24_special(wk);
}

extern void (*pl24_sp_tbl__539[])();
void pl24_special(PLW *wk) {
    pl24_sp_tbl__539[(u16) wk->sp_id]();
}

void pl24_sp0(PLW *wk) {
    pl24_sp0_tbl__544[wk->step]();
}

void pl24_sp00();
void pl24_sp00(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x40000;
        wk->acc_x = -0x4000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x60000;
        wk->acc_x = -0x6000;
        goto block_9;
    case 2:
        wk->vel_x = 0x80000;
        wk->acc_x = -0x8000;
        goto block_9;
    }
    wk->timer = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 5);
}

M2C_UNK ef_smoke_dash_set(PLW *, u8);
void pl24_sp01(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
        temp_v1 = fa_wk_1C->v;
        if (temp_v1 == 0) {
            fa_wk_1C->v = (s16) (temp_v1 + 1);
            ef_smoke_dash_set(wk, (u8) wk->dir);
        }
    }
}

extern void (*pl24_sp1_tbl__568[])();
void pl24_sp1();
void pl24_sp1(PLW *wk) {
    pl24_sp1_tbl__568[wk->step]();
}

void pl24_sp10();
void pl24_sp10(PLW *wk) {
    if (wk->unk_022 != 0) {
        wk->step = 0xE;
        wk->acc_x = 0x8000;
        if (wk->dir == 0) {
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x3E);
        return;
    }
    wk->step += 1;
    super_add(wk, 4);
    wk->timer = 0x3C;
    wk->vel_x = 0x80000;
    wk->acc_x = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0xB);
    pl_fstep_sd(wk);
}

static void pl24_sp1_set0();
static void pl24_sp1_set1();
static void pl24_sp1_set2();
void pl24_sp11(PLW *wk);
void pl24_sp11(PLW *wk) {
    PLW *temp_a2;
    s16 temp_v0;
    s16 temp_v0_2;
    s8 temp_a3;
    u16 temp_v1;
    u32 temp_v1_2;

    temp_a3 = wk->is_cpu;
    temp_a2 = wk->opp;
    if (temp_a3 == 0) {
        temp_v1 = wk->lever_trg;
        if (temp_v1 & 0x10) {
            pl24_sp1_set0(wk);
            return;
        }
        if (temp_v1 & 0x20) {
            pl24_sp1_set1(wk);
            return;
        }
        if (temp_v1 & 0x40) {
            pl24_sp1_set2(wk);
            return;
        }
    } else {
        temp_v1_2 = (u16) wk->em_arg0 & 0xF;
        switch (temp_v1_2) {
        case 0:
        case 1:
            if (wk->target_dist < 0x30) {
                pl24_sp1_set0(wk);
                return;
            }
            break;
        case 2:
            if (wk->target_dist < 0x70) {
                pl24_sp1_set1(wk);
                return;
            }
            break;
        case 3:
            if (wk->target_dist < 0x60) {
                pl24_sp1_set2(wk);
                return;
            }
            break;
        case 4:
        case 5:
        case 6:
            if (wk->target_dist < 0x40) {
                wk->sp_id = SP_MAK_SAKA_HAYAGAKE;
                wk->atck_flag = 0;
                wk->unk_022 = 1;
                wk->step = 0;
                *(u16 *)&wk->em_arg0 -= 3;
                return;
            }
            break;
        }
    }
    if (temp_a3 == 0) {
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            pl24_sp1_set0(wk);
            return;
        }
        pl_rate_add_x(wk);
        pl_char_move(wk);
        return;
    }
    temp_v0_2 = wk->timer - 1;
    wk->timer = temp_v0_2;
    if (((s16) temp_v0_2 == 0) || ((wk->dir == temp_a2->dir) && (wk->target_dist >= 0x80))) {
        pl24_sp1_set0(wk);
    } else {
        pl_rate_add_x(wk);
        pl_char_move(wk);
    }
}

void pl24_sp12();
void pl24_sp12(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl24_sp13();
void pl24_sp13(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->hit_flag == 1) {
        wk->step = 5;
        pl_char_set(wk, ANIM_KIND_SP, 0x13);
        ok_catch(wk);
        pl_catch_sd(wk);
        catch_hosei1(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl24_sp14();
void pl24_sp14(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 0xD;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0xF);
    }
    if (wk->hit_flag == 1) {
        wk->step = 9;
        pl_char_set(wk, ANIM_KIND_SP, 0x10);
        ok_catch(wk);
        pl_catch_sd(wk);
        catch_hosei1(wk);
    }
}

void pl24_sp15();
void pl24_sp15(PLW *wk) {
    s8 temp_a2;

    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->air_flag = 1;
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x6000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        catch_hosei0(wk);
        return;
    }
    catch_hosei1(wk);
}

M2C_UNK pl_kick2_sd(PLW *);
void pl24_sp16();
void pl24_sp16(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x14);
        ef_gr_set(wk, 0, 0);
        ef_sp_gr_hit_set(wk, -0x1C, 0);
        pl_down3_sd(wk);
        pl_kick2_sd(temp_s0);
    }
    catch_hosei0(wk);
}

void pl24_sp17();
void pl24_sp17(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x2A);
    }
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x6000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
    catch_hosei0(wk);
}

void pl24_sp18();
void pl24_sp18(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 0xD;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x15);
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl24_sp19();
void pl24_sp19(PLW *wk) {
    s8 temp_a2;

    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->air_flag = 1;
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x6000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        catch_hosei0(wk);
        return;
    }
    catch_hosei1(wk);
}

void pl24_sp1a();
void pl24_sp1a(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x11);
        catch_hosei0(wk);
        ef_gr_set(wk, 0, 0);
        ef_sp_gr_hit_set(wk, -0x2E, 0);
        pl_down3_sd(wk);
        pl_kick2_sd(temp_s0);
        catch_dm_calc(wk, 0x29);
    }
    catch_hosei0(wk);
}

void pl24_sp1b();
void pl24_sp1b(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x53);
    }
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x6000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
    catch_hosei0(wk);
}

void pl24_sp1c();
void pl24_sp1c(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x12);
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl24_sp1e();
void pl24_sp1e(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->frm_03 == 0) {
        wk->step = 1;
        super_add(wk, 4);
        wk->timer = 0x3C;
        wk->vel_x = 0x80000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_fstep_sd(wk);
    }
}

static void pl24_sp1_set0(PLW *wk) {
    wk->step = 2;
    wk->acc_x = -0x8000;
    if (wk->dir == 0) {
        wk->acc_x = -wk->acc_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0xC);
    pl_rune_sd(wk);
}

static void pl24_sp1_set1(PLW *wk) {
    wk->step = 3;
    wk->unk_196[2] = 1;
    wk->vel_x = 0x80000;
    wk->acc_x = -0x4000;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0xD);
}

static void pl24_sp1_set2(PLW *wk) {
    wk->step = 4;
    wk->air_flag = 1;
    wk->vel_x = 0x40000;
    wk->acc_x = -0x1000;
    wk->vel_y = 0x78000;
    wk->acc_y = -0x8000;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0xE);
}

extern void (*pl24_sp2_tbl__744[])();
void pl24_sp2();
void pl24_sp2(PLW *wk) {
    pl24_sp2_tbl__744[wk->step]();
}

void pl24_sp20(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 4);
}

s32 jp_catch_check(PLW *, s32);
void pl24_sp21();
void pl24_sp21(PLW *wk) {
    s32 saved_reg_s0;
    s32 var_s0;
    u8 temp_v1;

    var_s0 = saved_reg_s0;
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            var_s0 = 4;
            break;
        case 1:
            var_s0 = 8;
            break;
        case 2:
            var_s0 = 0xC;
            break;
        }
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + var_s0;
        } else {
            wk->pos_x = wk->pos_x - var_s0;
        }
        if (jp_catch_check(wk, wk->strength + 0x4D) == 1) {
            wk->step += 1;
            super_add(wk, 4);
            pl_char_set(wk, ANIM_KIND_SP, 0x16);
            ok_catch(wk);
            pl_catch_sd(wk);
            catch_hosei0(wk);
        }
    }
}

void pl24_sp22();
void pl24_sp22(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->unk_1B1[1] = 1;
        if (wk->dir == 0) {
            kabe_jmp_set_L_0023DEC0(wk);
        } else {
            kabe_jmp_set_R_0023DEA0(wk);
        }
        CpSnd_pl_vo_Req(wk, 8);
        CpSnd_cm_vo_Req(wk, 0x54);
    }
    catch_hosei0(wk);
}

void pl24_sp23(PLW *wk);
void pl24_sp23(PLW *wk) {
    PLW *temp_s0;
    s32 temp_a0;

    temp_s0 = wk->opp;
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_jump_sub(wk);
    if (((u8) wk->unk_1DE[2] == wk->dir + 1) || ((u8) temp_s0->unk_1DE[2] == wk->dir + 1)) {
        wk->step += 1;
        catch_dm_calc(wk, wk->strength + 0x47);
        ef_sp_wall_hit_set(wk, -0x20, 0x3E);
        CpSnd_cm_vo_Req(wk, 0x34);
        pl_kick2_sd(temp_s0);
    }
    catch_hosei0(wk);
}

void pl24_sp24();
void pl24_sp24(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x8000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_trijump_sd(wk);
        CpSnd_pl_vo_Req(wk, 0x19);
    }
    catch_hosei0(wk);
}

void pl24_sp25();
void pl24_sp25(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->unk_1B1[1] = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x17);
        catch_dm_calc(wk, wk->strength + 0x4D);
        ef_sp_gr_hit_set(wk, -0x18, 0);
        pl_down3_sd(wk);
        pl_kick2_sd(temp_s0);
    }
    catch_hosei0(wk);
}

void pl24_sp26();
void pl24_sp26(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = -1;
        catch_out(wk, 0x2D);
    }
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x6000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
    catch_hosei0(wk);
}

void pl24_sp27();
void pl24_sp27(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x18);
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl24_sp28();
void pl24_sp28(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal(wk);
    }
}

void kabe_jmp_set_R_0023DEA0(void *a0) {
    kabe_jmp_set_0023DEE0(a0, scroll_work[1] + 0x03400000);
}

void kabe_jmp_set_L_0023DEC0(void *a0) {
    kabe_jmp_set_0023DEE0(a0, scroll_work[1] + 0x01C00000);
}

static void kabe_jmp_set_0023DEE0(void *arg0, s32 arg1) {
    arg1 = arg1 - (M2C_FIELD(arg0, s32 *, 0x3C) + 0x02800000);
    M2C_FIELD(arg0, s32 *, 0x90) = (arg1 / 256) * 0xC;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0x30000;
    M2C_FIELD(arg0, s32 *, 0x9C) = -0x2000;
}

extern void (*pl24_sp3_tbl__838[])();
void pl24_sp3();
void pl24_sp3(PLW *wk) {
    pl24_sp3_tbl__838[wk->step]();
}

void pl24_sp30(PLW *wk);
void pl24_sp30(PLW *wk) {
    u8 temp_a0;
    u8 temp_a0_2;

    if ((u8)wk->unk_1DE[2] != 1) {
        wk->dir = 0;
    } else {
        wk->dir = 1;
    }

    if ((u8)wk->unk_1F8[1] != 0) {
        temp_a0 = wk->strength;
        switch (temp_a0) {
        case 0:
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x1D);
            break;
        case 1:
            wk->step = 4;
            super_add(wk, 4);
            pl_char_set(wk, ANIM_KIND_SP, 0x19);
            break;
        case 2:
            wk->step = 4;
            super_add(wk, 4);
            pl_char_set(wk, ANIM_KIND_SP, 0x19);
            break;
        }
    } else {
        temp_a0_2 = wk->strength;
        switch (temp_a0_2) {
        case 0:
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x1D);
            break;
        case 1:
            wk->step = 6;
            super_add(wk, 4);
            pl_char_set(wk, ANIM_KIND_SP, 0x1B);
            break;
        case 2:
            wk->step = 6;
            super_add(wk, 4);
            pl_char_set(wk, ANIM_KIND_SP, 0x1B);
            break;
        }
    }
}

void pl24_sp31();
void pl24_sp31(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x6000;
    }
    if (((u8) wk->is_kick == 0) && (wk->frm_02 != 0)) {
        wk->air_flag = 1;
        wk->jump_type = 0;
        pl_jump_set(wk);
        wk->unk_022 = 1;
        wk->step = 1;
        wk->vel_x = -0x78000;
        wk->vel_y = (s32) M2C_FIELD(wk->rate_tbl, s32 *, 0x14) >> 1;
        wk->acc_x = M2C_FIELD(wk->rate_tbl, s32 *, 0x18);
        wk->acc_y = M2C_FIELD(wk->rate_tbl, s32 *, 0x1C);
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SYS, 0x13);
        pl_trijump_sd(wk);
    }
}

void pl24_sp32();
void pl24_sp32(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x1E);
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl24_sp33();
void pl24_sp33(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl24_sp34();
void pl24_sp34(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        if (wk->strength == 1) {
            wk->vel_x = 0x20000;
            wk->acc_x = 0;
            wk->vel_y = -0x20000;
            wk->acc_y = -0x8000;
        } else {
            wk->vel_x = 0x80000;
            wk->acc_x = 0;
            wk->vel_y = -0x10000;
            wk->acc_y = -0x8000;
        }
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl24_sp35();
void pl24_sp35(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 3;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x1A);
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl24_sp36();
void pl24_sp36(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        if (wk->strength == 1) {
            wk->vel_x = 0x40000;
            wk->acc_x = 0;
            wk->vel_y = 0;
            wk->acc_y = -0x6000;
        } else {
            wk->vel_x = 0x80000;
            wk->acc_x = 0;
            wk->vel_y = 0;
            wk->acc_y = -0x6000;
        }
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

s32 jp_catch_check3(PLW *, M2C_UNK);
void pl24_sp37();
void pl24_sp37(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->vel_x = 0x60000;
        wk->acc_x = -0x6000;
        wk->vel_y = 0;
        wk->acc_y = -0x6000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    if ((wk->frm_02 != 0) && (jp_catch_check3(wk, 0x2F) == 1)) {
        wk->sp_id = SP_MAK_HAYAGAKE;
        wk->step = 9;
        pl_char_set(wk, ANIM_KIND_SP, 0x10);
        ok_catch(wk);
        pl_catch_sd(wk);
        CpSnd_pl_vo_Req(wk, 0x26);
        catch_hosei1(wk);
    }
}

void pl24_sp38();
void pl24_sp38(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl24_sp4_tbl__933[])();
void pl24_sp4();
void pl24_sp4(PLW *wk) {
    pl24_sp4_tbl__933[wk->step]();
}

void pl24_sp40(PLW *wk);
void pl24_sp40(PLW *wk) {
    SYS *sys;
    s32 idx;
    wk->step += 1;
    wk->timer = 3;
    wk->unk_021 = 1;
    wk->hit_flag = 0;
    sys = Sys;
    idx = wk->slot;
    if (sys->unk_132[idx] != 3) {
        wk->vital -= 0x258;
        if (wk->vital < 0) {
            wk->vital = 0;
        }
    }
    pl_char_set(wk, ANIM_KIND_SP, 8);
}

M2C_UNK pls24_set(PLW *, M2C_UNK);
void pl24_sp41();
void pl24_sp41(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 9);
        }
        if ((u8) wk->unk_021 == 1) {
            wk->unk_021 = 0;
            pls24_set(wk, 1);
        }
    }
}

void pl24_sp42();
void pl24_sp42(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x6000;
        wk->air_flag = 1;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl24_sp43();
void pl24_sp43(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0xA);
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
    }
}

extern void (*pl24_sp5_tbl__970[])();
void pl24_sp5();
void pl24_sp5(PLW *wk) {
    pl24_sp5_tbl__970[wk->step]();
}

M2C_UNK combo_calc();
void pl24_sp50();
void pl24_sp50(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x31);
}

void pl24_sp51();
void pl24_sp51(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x20, 0x50);
    }
    pl_char_move(wk);
}

void pl24_sp52();
void pl24_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        wk->acc_x = 0;
        wk->vel_x = 0x100000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        super_time_set(wk);
    }
}

void pl24_sp53();
void pl24_sp53(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        pl_rate_add_x(wk);
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->vel_y = 0x40000;
            wk->acc_y = -0x6000;
block_13:;
            break;
        case 1:
            wk->vel_y = 0x60000;
            wk->acc_y = -0x6000;
            goto block_13;
        case 2:
            wk->vel_y = 0x80000;
            wk->acc_y = -0x6000;
            goto block_13;
        }
        wk->air_flag = 1;
    }
}

void pl24_sp54();
void pl24_sp54(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x34);
    }
}

extern void (*pl24_sp6_tbl__1011[])();
void pl24_sp6();
void pl24_sp6(PLW *wk) {
    pl24_sp6_tbl__1011[wk->step]();
}

void pl24_sp60();
void pl24_sp60(PLW *wk) {
    wk->step += 1;
    wk->timer2 = 1;
    wk->unk_021 = 0;
    combo_calc();
    if (wk->air_flag == 0) {
        wk->unk_08F = 0;
        pl_char_set(wk, ANIM_KIND_SP, 3);
        return;
    }
    wk->unk_08F = 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x26);
}

void pl24_sp61();
void pl24_sp61(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        if (wk->air_flag == 0) {
            pl_spcom_ef(wk, 0x20, 0x30);
        } else {
            pl_rate_clr();
            wk->acc_y = -0x6000;
            pl_spcom_ef(wk, 0x1E, 0x40);
        }
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl24_sp62();
void pl24_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl24_sp63(PLW *wk);
void pl24_sp63(PLW *wk) {
    s32 saved_reg_s0;
    s32 var_s0;
    u8 temp_v1;

    var_s0 = saved_reg_s0;
    pl_char_move(wk);
    if (((s8) wk->frm_flags < 0) && (wk->air_flag == 0)) {
        pl_to_normal(wk);
        return;
    }
    if ((wk->air_flag != 0) && (wk->frm_03 != 0)) {
        pl_jump_sub(wk);
        if (land_pos_ck((s32) wk) == 1) {
            wk->air_flag = 0;
            pl_land_sd(wk);
            land_pos_set(wk);
            ef_gr_set(wk, 0, 0);
            pl_to_normal(wk);
            return;
        }
    }
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        if (wk->air_flag == 0) {
            if (catch_check(wk, wk->strength + 0x4A) == 1) {
                wk->step += 1;
                ok_catch(wk);
                pl_char_set(wk, ANIM_KIND_SP, 0x1F);
                pl_catch_sd(wk);
                catch_hosei1(wk);
            }
        } else {
            temp_v1 = wk->strength;
            switch (temp_v1) {                      /* irregular */
            case 0:
                var_s0 = 4;
                break;
            case 1:
                var_s0 = 8;
                break;
            case 2:
                var_s0 = 0xC;
                break;
            }
            if (wk->dir != 0) {
                wk->pos_x = wk->pos_x + var_s0;
            } else {
                wk->pos_x = wk->pos_x - var_s0;
            }
            if (jp_catch_check(wk, wk->strength + 0x30) == 1) {
                wk->step += 1;
                ok_catch(wk);
                pl_char_set(wk, ANIM_KIND_SP, 0x27);
                pl_catch_sd(wk);
                catch_hosei0(wk);
            }
        }
    }
}

void pl24_sp64();
void pl24_sp64(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->unk_1B1[1] = 1;
        if (wk->timer2 != 0) {
            if (wk->dir == 0) {
                wk->unk_022 = 1;
                kabe_jmp_set_L_0023DEC0(wk);
            } else {
                wk->unk_022 = 2;
                kabe_jmp_set_R_0023DEA0(wk);
            }
            wk->vel_y = 0x60000;
            wk->acc_y = -0x6000;
        } else {
            wk->vel_x = 0xC0000;
            wk->acc_x = 0;
            wk->vel_y = 0x40000;
            wk->acc_y = -0x4000;
            wk->unk_022 = 2;
            if (wk->dir == 0) {
                wk->unk_022 = 1;
                wk->vel_x = -wk->vel_x;
                wk->acc_x = -wk->acc_x;
            }
            CpSnd_pl_vo_Req(wk, 0x23);
            CpSnd_cm_vo_Req(wk, 0x54);
        }
    }
    if (wk->frm_02 == 0) {
        catch_hosei0(wk);
        return;
    }
    catch_hosei1(wk);
}

void pl24_sp65(PLW *wk);
void pl24_sp65(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (((u8) wk->unk_1DE[2] == wk->unk_022) ||
        ((u8) temp_s0->unk_1DE[2] == wk->unk_022)) {
        wk->step += 1;
        catch_dm_calc(wk, wk->strength + 0x50);
        ef_sp_wall_hit_set(wk, -0x20, 0x3E);
        CpSnd_cm_vo_Req(wk, 0x34);
        pl_kick2_sd(temp_s0);
        pl_char_set(wk, ANIM_KIND_SP, 0x20);
    }
    catch_hosei0(wk);
}

void pl24_sp66();
void pl24_sp66(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->vel_x = 0xC0000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x4000;
        wk->unk_022 = 2;
        if (wk->dir != 0) {
            wk->unk_022 = 1;
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        if (wk->strength == 2) {
            if (wk->timer2 == 0) {
                CpSnd_pl_vo_Req(wk, 0x24);
            } else {
                goto block_7;
            }
        } else {
block_7:
            CpSnd_pl_vo_Req(wk, 0x22);
        }
        CpSnd_cm_vo_Req(wk, 0x54);
    }
    catch_hosei0(wk);
}

void pl24_sp67(PLW *wk);
void pl24_sp67(PLW *wk) {
    PLW *temp_s0;
    u8 temp_v1_2;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (((u8) wk->unk_1DE[2] == wk->unk_022) ||
        ((u8) temp_s0->unk_1DE[2] == wk->unk_022)) {
        wk->dir ^= 1;
        ef_sp_wall_hit_set(wk, -0x20, 0x3E);
        wk->dir ^= 1;
        catch_dm_calc(wk, wk->strength + 0x50);
        CpSnd_cm_vo_Req(wk, 0x34);
        pl_kick2_sd(temp_s0);
        temp_v1_2 = wk->strength;
        switch (temp_v1_2) {
        case 0:
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x21);
            break;
        case 1:
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x24);
            break;
        case 2:
            if (wk->timer2 != 0) {
                wk->step = 4;
                wk->timer2 -= 1;
                pl_char_set(wk, ANIM_KIND_SP, 0x25);
            } else {
                wk->step += 1;
                pl_char_set(wk, ANIM_KIND_SP, 0x24);
            }
            break;
        }
    }
    catch_hosei0(wk);
}

void pl24_sp68();
void pl24_sp68(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->vel_x = 0x60000;
        wk->acc_x = 0;
        wk->vel_y = 0xA0000;
        wk->acc_y = 0;
        wk->timer = 0x18;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        CpSnd_cm_vo_Req(wk, 0x54);
    }
    catch_hosei0(wk);
}

void pl24_sp69(PLW *wk);
void pl24_sp69(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v0;
    u8 temp_v1;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_jump_sub(wk);
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = -0x10000;
        wk->acc_y = -0x8000;
        wk->unk_1B1[1] = 0;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            CpSnd_pl_vo_Req(wk, 0x25);
            break;
        case 1:
            CpSnd_pl_vo_Req(wk, 0x25);
            wk->unk_021 = 1;
block_11:;
            break;
        case 2:
            CpSnd_pl_vo_Req(wk, 0x27);
            wk->unk_021 = 1;
            goto block_11;
        }
    }
    if (wk->vel_y < 0) {
        if (((u8) wk->unk_021 == 1) && (wk->pos_y < 0x60)) {
            pls24_set(wk, 0);
            wk->unk_021 = 0;
        }
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x22);
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        ef_sp_gr_hit_set(wk, -0x1C, 0);
        pl_kick2_sd(temp_s0);
    }
    catch_hosei0(wk);
}

void pl24_sp6a();
void pl24_sp6a(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        if ((u8) wk->unk_08F == 0) {
            catch_out(wk, wk->strength + 0x4A);
        } else {
            catch_out(wk, wk->strength + 0x30);
        }
    }
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x6000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
    catch_hosei0(wk);
}

void pl24_sp6b();
void pl24_sp6b(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x23);
        pl_land_sd(wk);
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
    }
}

extern void (*pl24_sp7_tbl__1162[])();
void pl24_sp7();
void pl24_sp7(PLW *wk) {
    pl24_sp7_tbl__1162[wk->step]();
}

void pl24_sp70();
void pl24_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x28);
}

void pl24_sp71();
void pl24_sp71(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0xA, 0x35);
    }
    pl_char_move(wk);
}

void pl24_sp72();
void pl24_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

M2C_UNK ef_smoke_dash_set(PLW *, u8);
void pl24_sp73(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->timer = 0x3C;
        wk->vel_x = 0x60000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        ef_smoke_dash_set(wk, (u8) wk->dir);
    }
}

void pl24_sp74();
void pl24_sp74(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step = 6;
        wk->acc_x = -0x4000;
        if (wk->dir == 0) {
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x41);
        return;
    }
    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->lever_trg & 0x70) {
        wk->step += 1;
        fa_wk_1C->v = 0x18;
        wk->vel_x = 0x80000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2B);
    }
}

void pl24_sp75();
void pl24_sp75(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->step += 1;
            wk->acc_x = -0x4000;
            if (wk->dir == 0) {
                wk->acc_x = -wk->acc_x;
            }
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2E);
        }
    }
}

M2C_UNK ef_smoke_dash_set(PLW *, u8);
void pl24_sp76();
void pl24_sp76(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_smoke_dash_set(wk, (u8) wk->dir);
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl24_sp8_tbl__1224[])();
void pl24_sp8();
void pl24_sp8(PLW *wk) {
    pl24_sp8_tbl__1224[wk->step]();
}

void pl24_sp80();
void pl24_sp80(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    CpSnd_pl_vo_Req(wk, 0x11);
    wk->timer = 0x54;
    provoke_gauge_up(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

void pl24_sp81();
void pl24_sp81(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1C->v;
    if (temp_v1 <= 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x3A);
        }
    } else {
        fa_wk_1C->v = (s16) (temp_v1 - 1);
    }
}

extern void (*pl24_sp9_tbl__1242[])();
void pl24_sp9();
void pl24_sp9(PLW *wk) {
    pl24_sp9_tbl__1242[wk->step]();
}

void pl24_sp90();
void pl24_sp90(PLW *wk) {
    wk->step += 1;
    wk->timer = 3;
    wk->unk_021 = 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x37);
}

void pl24_sp91();
void pl24_sp91(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x38);
        }
        if ((u8) wk->unk_021 == 1) {
            pls24_set(wk, 1);
            wk->unk_021 = 0;
        }
    }
}

void pl24_sp92();
void pl24_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x6000;
        wk->air_flag = 1;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl24_sp93();
void pl24_sp93(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

extern void (*pl24_spa_tbl__1275[])();
void pl24_spa();
void pl24_spa(PLW *wk) {
    pl24_spa_tbl__1275[wk->step]();
}

void pl24_spa0();
void pl24_spa0(PLW *wk) {
    if (wk->unk_022 != 0) {
        wk->step = 6;
        wk->acc_x = -0x8000;
        if (wk->dir == 0) {
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x3D);
        return;
    }
    wk->step += 1;
    wk->timer = 0x3C;
    wk->vel_x = -0x80000;
    wk->acc_x = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x3D);
}

static void pl24_spa_set0();
static void pl24_spa_set1();
static void pl24_spa_set2();
void pl24_spa1(PLW *wk);
void pl24_spa1(PLW *wk) {
    s16 temp_v0;
    s32 temp_v1_2;
    u16 temp_v1;

    if (wk->is_cpu == 0) {
        temp_v1 = wk->lever_trg;
        if (temp_v1 & 0x10) {
            pl24_spa_set0();
            return;
        }
        if (temp_v1 & 0x20) {
            pl24_spa_set1();
            return;
        }
        if (temp_v1 & 0x40) {
            pl24_spa_set2();
            return;
        }
    } else {
        temp_v1_2 = (u16) wk->em_arg0 & 0xF;
        switch (temp_v1_2) {
        case 0:
            if (wk->timer < 0x14) {
                pl24_spa_set0();
                return;
            }
            break;
        case 1:
            if (wk->timer < 0x14) {
                pl24_spa_set1();
                return;
            }
            break;
        case 2:
            if (wk->timer < 0x14) {
                pl24_spa_set2();
                return;
            }
            break;
        }
    }
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        pl24_spa_set0(wk);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
    }
}

void pl24_spa2();
void pl24_spa2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

M2C_UNK pl_jump_rate(PLW *);
void pl24_spa3();
void pl24_spa3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->jump_type = 1;
        wk->air_flag = 1;
        pl_jump_set(wk);
        wk->unk_022 = 1;
        pl_jump_rate(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl24_spa4();
void pl24_spa4(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->jump_type = 1;
        wk->air_flag = 1;
        pl_jump_set(wk);
        wk->unk_022 = -1;
        pl_jump_rate(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl24_spa6();
void pl24_spa6(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->frm_03 == 0) {
        wk->step = 1;
        wk->timer = 0x3C;
        wk->vel_x = -0x80000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        pl_fstep_sd(wk);
    }
}

static void pl24_spa_set0(PLW *wk) {
    wk->step = 2;
    wk->acc_x = 0x8000;
    if (wk->dir == 0) {
        wk->acc_x = -wk->acc_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x3C);
    pl_rune_sd(wk);
}

static void pl24_spa_set1(PLW *wk) {
    wk->step = 3;
    wk->acc_x = 0x8000;
    if (wk->dir == 0) {
        wk->acc_x = -wk->acc_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x3F);
    pl_rune_sd(wk);
}

static void pl24_spa_set2(PLW *wk) {
    wk->step = 4;
    wk->acc_x = 0x8000;
    if (wk->dir == 0) {
        wk->acc_x = -wk->acc_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x40);
    pl_rune_sd(wk);
}

extern void (*pl24_nage_tbl00__1377[])();
extern void (*pl24_nage_tbl10__1378[])();
void pl24_nage();
void pl24_nage(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        pl24_nage_tbl00__1377[wk->step]();
    } else {
        pl24_nage_tbl10__1378[wk->step]();
    }
    catch_hosei0(wk);
}

void pl24_nage00(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 2);
}

void pl24_nage01();
void pl24_nage01(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x27);
        temp_s0->unk_240[9] = 0;
        return;
    }
    pl_char_move(wk);
}

void pl24_nage10();
void pl24_nage10(PLW *wk) {
    wk->step += 1;
    wk->wait_timer = 0xB4;
    wk->timer = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x35);
    pl24_nage11(wk);
}

void pl24_nage12();
void pl24_nage11(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v0;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        ef_phit_set(wk, -0x38, 0x44);
        temp_v0 = wk->timer;
        if (temp_v0 == 0) {
            wk->timer = temp_v0 + 1;
            catch_dm_calc3(wk, 0x45);
        } else {
            catch_dm_calc3(wk, 0x46);
        }
        if (temp_s1->vital <= 0) {
            wk->step += 1;
            pl24_nage12(wk);
            return;
        }
        goto block_8;
    }
block_8:
    pl_furi_check(wk);
    if ((wk->timer != 0) && (pl_nige_check(wk, temp_s1) == 1)) {
        wk->step += 1;
        pl24_nage12(wk);
    }
}

void pl24_nage12();
void pl24_nage12(PLW *wk) {
    if (wk->frm_02 == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x36);
        return;
    }
    pl_char_move(wk);
}

void pl24_nage13();
void pl24_nage13(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x44);
        ef_phit_set(wk, -0x48, 0x50);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}
