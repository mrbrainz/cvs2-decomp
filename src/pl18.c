#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl18_K_nage1();
extern void (*pl18_emsp_tbl__434[])();
void em18_special();
void pl18_win0();
void pl18_spe0();
void pl18_sp60();
void pl18_nage0();
void pl18_win3();
s32 efct18_set();
void pl18_init();

void pl18_init(PLW *wk) {
    efct18_set();
}

extern void (*pl18_win_tbl__42[])();
void pl18_win();
void pl18_win(PLW *wk) {
    pl18_win_tbl__42[wk->step]();
}

void pl18_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl18_win1();
void pl18_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038F0D0[];
void pl18_win2();
void pl18_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038F0D0 + wk->win_pose) + 0x2C);
}

void pl18_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl18_appear_tbl__66[2])();
extern void (*vs04_appear_tbl__67[])();
void pl18_appear();
void pl18_appear(PLW *wk) {
    if (wk->opp->char_id == CHAR_ZAN) {
        vs04_appear_tbl__67[wk->step]();
        catch_hosei0(wk);
        return;
    }
    pl18_appear_tbl__66[wk->step]();
}

void pl18_appear0();
void pl18_appear0(PLW *wk) {
    s32 temp_a0;

    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
    temp_a0 = Rnd() & 1;
    switch (temp_a0) {                              /* irregular */
    case 0:
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        break;
    case 1:
        pl_char_set(wk, ANIM_KIND_SYS, 0x50);
        break;
    }
}

void pl18_appear1();
void pl18_appear1(PLW *wk) {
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

void vs04_appear0(PLW *wk);
void vs04_appear0(PLW *wk) {
    wk->step += 1;
    wk->unk_1B1[1] = 1;
    wk->unk_1EE[7] = -1;
    wk->unk_3C0[1] = 0x9C;
    wk->pos_x += (s16)((wk->slot == 0) ? 0x25 : -0x25);
    wk->timer = 0;
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

void vs04_appear1(PLW *wk);
void vs04_appear1(PLW *wk) {
    s8 temp_a2;
    u8 temp_v0;

    if (Sys->unk_13F[3] == 0) {
        temp_v0 = --wk->unk_3C0[1];
        if ((temp_v0 & 0xFF) <= 0) {
            temp_a2 = wk->step + 1;
            wk->step = temp_a2;
            wk->air_flag = 1;
            wk->vel_x = -0x20000;
            wk->acc_x = 0;
            wk->vel_y = 0x48000;
            wk->acc_y = -0x8000;
            rate_x_dir(wk);
            pl_char_set(wk, ANIM_KIND_SYS, 0x21);
            return;
        }
        Vib_req((s32) wk->slot, 3);
        pl_char_move(wk);
    }
}

M2C_UNK pl_rate_add();
struct sample_vec3 { f32 x,y,z; };
extern f32 pl_init_pos_tbl[];
void vs04_appear2(PLW *wk);
void vs04_appear2(PLW *wk) {
    f32 *temp_v1;

    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_bstepe_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x23);
        temp_v1 = (f32 *)((u8 *)pl_init_pos_tbl + (wk->slot * 0xC));
        *(struct sample_vec3 *)((u8 *)wk + 0x3C) = *(struct sample_vec3 *)temp_v1;
        wk->unk_1EE[7] = 0;
        return;
    }
    pl_char_move(wk);
}

void vs04_appear3();
void vs04_appear3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B1[1] = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl18_nk_tbl__124[])();
extern void (*pl18_np_tbl__123[2])();
extern void (*pl18_sk_tbl__126[2])();
extern void (*pl18_sp_tbl__125[2])();
void pl18_atck();
void pl18_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl18_np_tbl__123[wk->step]();
            return;
        }
        pl18_nk_tbl__124[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl18_sp_tbl__125[wk->step]();
        return;
    }
    pl18_sk_tbl__126[wk->step]();
}

void pl18_nml_p00();
void pl18_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x32) {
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

void pl18_nml_k00();
void pl18_nml_k00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_a2;

    var_a1 = arg1;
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
            var_a1 = 8;
        } else {
            var_a1 = 9;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = 0;
            ((struct { s8 p[0x94]; s32 v; } *)arg0)->v = 0;
            var_a1 = 0xA;
            M2C_FIELD(arg0, s32 *, 0x9C) = M2C_FIELD(M2C_FIELD(arg0, void **, 0x384), s32 *, 0xC);
        } else {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = 0;
            ((struct { s8 p[0x94]; s32 v; } *)arg0)->v = 0;
            var_a1 = 0xB;
            M2C_FIELD(arg0, s32 *, 0x9C) = M2C_FIELD(M2C_FIELD(arg0, void **, 0x384), s32 *, 0xC);
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl18_nml_k02();
void pl18_nml_k02(PLW *wk) {
    pl_atck_move();
    wk->air_flag = wk->frm_03;
}

void pl18_sit_p00();
void pl18_sit_p00(PLW *wk) {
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

void pl18_sit_k00();
void pl18_sit_k00(PLW *wk) {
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
        if (wk->lever_act & 4) {
            pl_atck_nml((s32) wk, 0x1F);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

void pl18_jatck_set(PLW *wk);
void pl18_jatck_set(PLW *wk) {
    wk->step = 3;
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            switch (wk->strength) {
            case 0: pl_atck_nml(wk, NML_ANIM_NJUMP_LP); break;
            case 1: pl_atck_nml(wk, NML_ANIM_NJUMP_MP); break;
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
        case 1: pl_atck_nml(wk, NML_ANIM_DJUMP_MP); break;
        case 2:
            if (wk->lever_act & 2) {
                pl_atck_nml(wk, 0x1E);
                break;
            }
            pl_atck_nml(wk, NML_ANIM_DJUMP_HP);
            break;
        }
    } else {
        switch (wk->strength) {
        case 0: pl_atck_nml(wk, NML_ANIM_DJUMP_LK); break;
        case 1: pl_atck_nml(wk, NML_ANIM_DJUMP_MK); break;
        case 2: pl_atck_nml(wk, NML_ANIM_DJUMP_HK); break;
        }
    }
}

static s32 cmd_combi_ck(s32 arg0);
static s32 cmd_combi_ck1(s8 *arg0);
static s32 cmd_combi_ck2(void *arg0);
static s32 cmd_crazy_ck(s32);
static s32 cmd_death_dp_ck(PLW *arg0);
static s32 cmd_dr_bomb_ck(s32 arg0);
static s32 cmd_f_breath_ck(s32 arg0);
static s32 cmd_g_bomb_ck(s32 arg0);
s32 cmd_gc18_ck();
static s32 cmd_poison_ck(s32 arg0);
static s32 cmd_provoke_ck_002160C0(s32 arg0);
static s32 cmd_rally_ck(s32 arg0);
static s32 cmd_sdrop_k_ck(s32 arg0);
void pl18_special_ck();
void pl18_special_ck(s32 arg0) {
    if ((cmd_death_dp_ck((PLW *) arg0) == 0) && (cmd_f_breath_ck(arg0) == 0) && (cmd_crazy_ck(arg0) == 0) && (cmd_dr_bomb_ck(arg0) == 0) && (cmd_poison_ck(arg0) == 0) && (cmd_rally_ck(arg0) == 0) && (cmd_combi_ck(arg0) == 0) && (cmd_combi_ck1((s8 *) arg0) == 0) && (cmd_combi_ck2((void *) arg0) == 0) && (cmd_g_bomb_ck(arg0) == 0) && (cmd_sdrop_k_ck(arg0) == 0) && (cmd_provoke_ck_002160C0(arg0) == 0)) {
        cmd_gc18_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc18_ck(s32 arg0) {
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

s32 em18_special_ck();
s32 em18_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 2:
    case 5:
    case 6:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 11:
    case 13:
    case 15:
    case 16:
    case 17:
        return 1;
    case 0:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return 1;
        }
        break;
    case 10:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 1:
    case 12:
        return em_super_ck();
    }
    return 0;
}

static s32 cmd_crazy_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x320);
    if (cmd_236236p_check((PLW *) arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xC;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_f_breath_ck(s32 arg0) {
    s32 temp_v0;
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x2C8);
    temp_v0 = cmd_632163214p_check((PLW *) arg0, temp_s0);
    if (temp_v0 == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            if (super_ck((PLW *) arg0) == 1) {
                if (super_ok_ck((PLW *) arg0) == 1) {
                    pl_super_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 1;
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

M2C_UNK combo_kick(PLW *, s32);
static s32 cmd_death_dp_ck(PLW *arg0) {
    s32 temp_s0;

    temp_s0 = (s32) ((u8 *) arg0 + 0x310);
    if (round2_k_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_RAI_DESTRUCTION_DROP;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_dr_bomb_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2F0);
    if (round1_k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x6;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_g_bomb_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (chg_46p_check((PLW *)arg0, temp_s0) == 1 &&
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

s32 schg_LHK_check(s32, s32);
s32 schg_LMK_check(s32, s32);
s32 schg_MHK_check(s32, s32);
static s32 sdropK_lv_ck(u32 arg0);
static s32 cmd_sdrop_k_ck(s32 arg0) {
    s32 temp_v0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s4;

    temp_s4 = arg0 + 0x328;
    temp_s2 = arg0 + 0x2E0;
    temp_s3 = arg0 + 0x318;
    temp_v0 = schg_MHK_check(arg0, temp_s4);
    temp_s1 = temp_v0;
    if (temp_s1 != 0) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xD;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x142) = sdropK_lv_ck(temp_s1);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_com_clr(temp_s4);
            return 1;
        }
        goto block_4;
    }
block_4:
    temp_v0 = schg_LHK_check(arg0, temp_s3);
    temp_s1_2 = temp_v0;
    if (temp_s1_2 != 0) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xB;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x142) = sdropK_lv_ck(temp_s1_2);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_com_clr(temp_s3);
            return 1;
        }
        goto block_8;
    }
block_8:
    temp_v0 = schg_LMK_check(arg0, temp_s2);
    temp_s1_3 = temp_v0;
    if (temp_s1_3 != 0) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x142) = sdropK_lv_ck(temp_s1_3);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_com_clr(temp_s2);
            return 1;
        }
    }
    return 0;
}

static s32 sdropK_lv_ck(u32 arg0) {
    switch (arg0) {
    case 1:
    case 2:
        return 0;
    case 3:
    case 4:
        return 1;
    case 5:
    case 6:
    case 7:
    case 8:
        return 2;
    case 9:
    case 10:
        return 3;
    case 0:
    default:
        break;
    }
    return 0;
}

static s32 cmd_poison_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C0;
    if (cmd_63214p_check(arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, (s32 *) temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_rally_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E8);
    if (cmd_623p_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_combi_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2F8);
    if (cmd_421p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x7;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_combi_ck1(s8 *arg0) {
    s8 *temp_s0;

    temp_s0 = arg0 + 0x300;
    if ((arg0[4] == 1) && (arg0[5] == 0) && (arg0[6] == 7) && (*(u16 *)(arg0 + 0x200) == 7) && (arg0[0xB0] != 0)) {
        temp_s0[4] = 1;
        if (cmd_214p_check(arg0, temp_s0) == 1) {
            arg0[0x3C0] = 1;
            pl_sp_punch(arg0, temp_s0);
            pl_com_clr(temp_s0);
        }
    }
    return 0;
}

extern s32 cmd_214k_check(void *, void *);
static s32 cmd_combi_ck2(void *arg0) {
    s8 *base = (s8 *) arg0;
    void *temp_s0 = (void *) (base + 0x308);

    if ((base[4] == 1) && (base[5] == 0) && (base[6] == 7) && (*(u16 *) (base + 0x200) == 7) && (base[0xB0] != 0)) {
        *((s8 *) temp_s0 + 4) = 1;
        if (cmd_214k_check(arg0, temp_s0) == 1) {
            base[0x3C0] = 2;
            pl_sp_kick(arg0, temp_s0);
            pl_com_clr(temp_s0);
        }
    }
    return 0;
}

s32 cmd_start_check();
static s32 cmd_provoke_ck_002160C0(s32 arg0) {
    if (cmd_start_check(arg0) == 1) {
        if (pl_sp_ok_ck((PLW *)arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        }
        return 1;
    }
    return 0;
}

void em18_special(PLW *wk) {
    pl18_emsp_tbl__434[(u16) wk->sp_id]();
}

extern void (*pl18_sp_tbl__439[])();
void pl18_special();
void pl18_special(PLW *wk) {
    pl18_sp_tbl__439[(u16) wk->sp_id]();
}

extern void (*pl18_sp0_tbl__444[])();
void pl18_sp0();
void pl18_sp0(PLW *wk) {
    pl18_sp0_tbl__444[wk->step]();
}

void pl18_sp00();
void pl18_sp00(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

M2C_UNK pshl18_00_set(PLW *, M2C_UNK);
void pl18_sp01();
void pl18_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pshl18_00_set(wk, 0);
        wk->step += 1;
    }
}

void pl18_sp02();
void pl18_sp02(PLW *wk) {
    pl_char_move(wk);
    if (wk->link == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3B);
    }
}

extern void (*pl18_sp1_tbl__465[])();
void pl18_sp1();
void pl18_sp1(PLW *wk) {
    pl18_sp1_tbl__465[wk->step]();
}

M2C_UNK combo_calc();
void pl18_sp10();
void pl18_sp10(PLW *wk) {
    wk->step += 1;
    wk->no_atemi = 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
}

void pl18_sp11();
void pl18_sp11(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0, 0x60);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl18_sp12();
void pl18_sp12(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl18_sp13();
void pl18_sp13(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pshl18_00_set(wk, 1);
        wk->step += 1;
        wk->unk_190[3] = 1;
    }
}

void pl18_sp14();
void pl18_sp14(PLW *wk) {
    pl_char_move(wk);
    if (wk->link == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x38);
    }
}

extern void (*pl18_sp2_tbl__498[2])();
void pl18_sp2();
void pl18_sp2(PLW *wk) {
    pl18_sp2_tbl__498[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl18_sp20();
void pl18_sp20(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 6);
}

extern void (*pl18_sp3_tbl__507[])();
void pl18_sp3();
void pl18_sp3(PLW *wk) {
    pl18_sp3_tbl__507[wk->step]();
}

void pl18_sp30();
void pl18_sp30(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0xC8000;
block_9:
        break;
    case 1:
        wk->vel_x = 0xD8000;
        goto block_9;
    case 2:
        wk->vel_x = 0xE8000;
        goto block_9;
    }
    wk->acc_x = -0x8000;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 7);
}

void pl18_sp31();
void pl18_sp31(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        CpSnd_cm_vo_Req(wk, 0x3D);
        ef_smoke_attack_set(wk, 0x10);
    }
    pl_char_move(wk);
}

void pl18_sp32();
void pl18_sp32(PLW *wk) {
    pl_rate_dir_x(wk);
    if (wk->vel_x < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xA);
    }
    pl_char_move(wk);
}

extern void (*pl18_sp4_tbl__532[])();
void pl18_sp4();
void pl18_sp4(PLW *wk) {
    pl18_sp4_tbl__532[wk->step]();
}

void pl18_sp40();
void pl18_sp40(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x80000;
        wk->vel_y = 0x18000;
        wk->unk_3C0[1] = 8;
block_12:
        break;
    case 1:
        wk->vel_x = 0xA0000;
        wk->vel_y = 0x16000;
        wk->unk_3C0[1] = 0xA;
        goto block_12;
    case 2:
        wk->vel_x = 0xC0000;
        wk->vel_y = 0x14000;
        wk->unk_3C0[1] = 0xC;
        goto block_12;
    case 3:
        wk->vel_x = 0xE0000;
        wk->vel_y = 0x12000;
        wk->unk_3C0[1] = 0xE;
        goto block_12;
    }
    wk->acc_x = -0x6000;
    wk->acc_y = -0x1000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0xD);
    super_add(wk, 4);
}

void pl18_sp41();
void pl18_sp41(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
        return;
    }
    pl_char_move(wk);
}

void pl18_sp42();
void pl18_sp42(PLW *wk) {
    wk->unk_3C0[1] -= 1;
    if ((s32) wk->unk_3C0[1] <= 0) {
        wk->acc_y = -0x8000;
    }
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->pos_y += 0x20;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
        cam_shake_set(0U);
    }
    pl_char_move(wk);
}

M2C_UNK ef_gr_hit_set(PLW *, M2C_UNK, M2C_UNK);
void pl18_sp43();
void pl18_sp43(PLW *wk) {
    if (wk->frm_03 == 1) {
        pl_rate_add();
        if (land_pos_ck((s32) wk) == 1) {
            land_pos_set(wk);
            wk->air_flag = 0;
            ef_gr_hit_set(wk, 0, 0);
        }
    } else if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
    }
    pl_suki_move(wk);
}

extern void (*pl18_sp4_em_tbl__573[])();
void pl18_sp4_em();
void pl18_sp4_em(PLW *wk) {
    pl18_sp4_em_tbl__573[wk->step]();
}

void pl18_sp40_em();
void pl18_sp40_em(PLW *wk) {
    s32 temp_v1;

    wk->step += 1;
    temp_v1 = M2C_FIELD(wk, u16 *, 0x49A) & 0xF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x80000;
        wk->vel_y = 0x18000;
        wk->unk_3C0[1] = 8;
block_12:
        break;
    case 1:
        wk->vel_x = 0xA0000;
        wk->vel_y = 0x16000;
        wk->unk_3C0[1] = 0xA;
        goto block_12;
    case 2:
        wk->vel_x = 0xC0000;
        wk->vel_y = 0x14000;
        wk->unk_3C0[1] = 0xC;
        goto block_12;
    case 3:
        wk->vel_x = 0xE0000;
        wk->vel_y = 0x12000;
        wk->unk_3C0[1] = 0xE;
        goto block_12;
    }
    wk->acc_x = -0x6000;
    wk->acc_y = -0x1000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0xD);
    super_add(wk, 4);
}

extern void (*pl18_sp5_tbl__587[])();
void pl18_sp5();
void pl18_sp5(PLW *wk) {
    pl18_sp5_tbl__587[wk->step](wk);
    catch_hosei0(wk);
}

void pl18_sp50();
void pl18_sp50(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->atck_flag = 0;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x48000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x68000;
        goto block_9;
    case 2:
        wk->vel_x = 0x90000;
        goto block_9;
    }
    wk->acc_x = 0;
    wk->vel_y = 0x60000;
    wk->acc_y = -0x8000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x16);
}

void pl18_sp51();
void pl18_sp51(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x18);
        CpSnd_cm_vo_Req(wk, 0x3D);
        return;
    }
    pl_char_move(wk);
}

s32 jp_catch_check2(PLW *, M2C_UNK);
void pl18_sp52();
void pl18_sp52(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (wk->vel_y <= 0) {
        if (jp_catch_check2(wk, 0x19) == 1) {
            wk->step += 1;
            ok_catch(wk);
            pl_catch_sd(wk);
            CpSnd_pl_vo_Req(wk, 0x1F);
            pl_char_set(wk, ANIM_KIND_SP, 0x19);
            return;
        }
        wk->step = 5;
    }
}

void pl18_sp53();
void pl18_sp53(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->step += 1;
        wk->air_flag = 0;
        wk->frm_time = 1;
        pl_char_move(wk);
        ef_sp_gr_hit_set(wk, 0, -0xA);
        wk->unk_1B1[1] = 0;
        cam_shake_set(0U);
    }
}

void pl18_sp54();
void pl18_sp54(PLW *wk) {
    if (wk->frm_03 == 2) {
        catch_out(wk, wk->strength + 0x55);
        wk->frm_03 = 0;
    }
    pl_suki_move(wk);
}

void pl18_sp55();
void pl18_sp55(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x17);
        CpSnd_cm_vo_Req(wk, 0x33);
    }
}

extern void (*pl18_sp6_tbl__634[])();
void pl18_sp6();
void pl18_sp6(PLW *wk) {
    pl18_sp6_tbl__634[wk->step]();
}

void pl18_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x1A);
}

void pl18_sp61();
void pl18_sp61(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (catch_check(wk, wk->strength + 0x2B) == 1) {
            super_add(wk, 4);
            ok_catch(wk);
            pl_catch_sd(wk);
            wk->step = 3;
            pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        } else {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x28);
        }
    } else {
        pl_char_move(wk);
    }
    catch_hosei0(wk);
}

M2C_UNK catch_dm_calc();
void pl18_sp63();
void pl18_sp63(PLW *wk) {
    u8 temp_v1;

    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_sp_gr_hit_set(wk, -0x40, -8);
        wk->unk_1B1[1] = 0;
        cam_shake_set(0U);
        catch_dm_calc(wk, wk->strength + 0x43);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        CpSnd_cm_vo_Req(wk, 0x3D);
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x20000;
            wk->acc_x = 0;
            wk->vel_y = 0x80000;
            wk->acc_y = -0x8000;
block_13:;
            break;
        case 1:
            wk->vel_x = 0x20000;
            wk->acc_x = 0;
            wk->vel_y = 0x90000;
            wk->acc_y = -0x8000;
            goto block_13;
        case 2:
            wk->vel_x = 0x20000;
            wk->acc_x = 0;
            wk->vel_y = 0xA0000;
            wk->acc_y = -0x8000;
            goto block_13;
        }
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x1D);
    } else {
        pl_char_move(wk);
    }
    catch_hosei0(wk);
}

void pl18_sp64();
void pl18_sp64(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y <= 0) {
        wk->step += 1;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    catch_hosei0(wk);
}

void pl18_sp65();
void pl18_sp65(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 == 2) {
        wk->step += 1;
        catch_out(wk, 0x59);
        wk->vel_x = -0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x4000;
        wk->unk_3C9 = 0;
        if (wk->dir != 0) {
            temp_s0->vel_x = 0x50000;
        } else {
            temp_s0->vel_x = -0x50000;
        }
        temp_s0->acc_x = 0;
        temp_s0->vel_y = -0x20000;
        temp_s0->acc_y = -0x8000;
        return;
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

static void pl18_sp66_em(PLW *wk);
static void pl18_sp66_em(PLW *wk) {
    PLW *temp_s1;
    u8 temp_a0;
    u8 *p;

    temp_s1 = wk->opp;
    p = (u8 *)((u8 *)wk + 0x3C0) + 9;
    temp_a0 = wk->unk_3C9;
    switch (temp_a0) {                              /* irregular */
    case 0:
        pl_jump_sub(temp_s1);
        if (land_pos_ck((s32) temp_s1) == 1) {
            *p += 1;
            catch_out(wk, wk->strength + 0x2B);
        }
        break;
    case 1:
        break;
    }
}

void pl18_sp66();
void pl18_sp66(PLW *wk) {
    pl_rate_dir();
    pl18_sp66_em(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        return;
    }
    pl_char_move(wk);
}

void pl18_sp67();
void pl18_sp67(PLW *wk) {
    pl18_sp66_em(wk);
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_3C9 != 0) {
            pl_to_normal(wk);
            return;
        }
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    pl_char_move(wk);
}

void pl18_sp68();
void pl18_sp68(PLW *wk) {
    pl_char_move(wk);
    if ((u8) wk->unk_3C9 != 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl18_sp7_tbl__717[])();
void pl18_sp7();
void pl18_sp7(PLW *wk) {
    pl18_sp7_tbl__717[wk->step]();
}

M2C_UNK super_add(PLW *, M2C_UNK);
void pl18_sp70();
void pl18_sp70(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
    super_add(wk, 4);
}

void pl18_sp71(PLW *wk);
void pl18_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        switch (wk->strength) {
        case 0:
            wk->vel_x = 0x300000;
            break;
        case 1:
            wk->vel_x = 0x380000;
            break;
        case 2:
            wk->vel_x = 0x400000;
            break;
        }
        wk->acc_x = 0;
        rate_x_dir(wk);
        wk->vel_x = wk->vel_x / 9;
        pl_rate_add_x(wk);
    }
}

void pl18_sp72();
void pl18_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        return;
    }
    pl_rate_add_x(wk);
}

void pl18_sp73(PLW *wk);
void pl18_sp73(PLW *wk) {
    if ((s8)wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x21);
        return;
    }
    if ((wk->frm_03 == 2) && (wk->unk_3C0[0] != 0)) {
        pl_special_set(wk);
        if (wk->unk_3C0[0] == 1) {
            wk->sp_id = SP_RAI_HEAD_BUTT;
        } else {
            wk->sp_id = SP_RAI_FRONT_SUPLEX;
        }
        wk->unk_3C0[0] = 0;
    }
    pl_char_move(wk);
}

extern void (*pl18_sp8_tbl__757[])();
void pl18_sp8();
void pl18_sp8(PLW *wk) {
    pl18_sp8_tbl__757[wk->step]();
}

void pl18_sp80(PLW *wk);
void pl18_sp80(PLW *wk) {
    wk->step += 1;
    wk->unk_3C0[0] = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x22);
    if (wk->dir != 0) {
        wk->vel_x = 0x480000;
    } else {
        wk->vel_x = -0x480000;
    }
    wk->acc_x = 0;
    wk->vel_x = wk->vel_x / 6;
}

void pl18_sp81();
void pl18_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        pl_rate_add_x(wk);
    }
}

void pl18_sp82();
void pl18_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        return;
    }
    pl_rate_add_x(wk);
}

extern void (*pl18_sp8_em_tbl__782[])();
void pl18_sp8_em();
void pl18_sp8_em(PLW *wk) {
    pl18_sp8_em_tbl__782[wk->step]();
}

void pl18_sp73_em();
void pl18_sp73_em(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        return;
    }
    pl_char_move(wk);
}

extern void (*pl18_sp9_tbl__794[])();
void pl18_sp9();
void pl18_sp9(PLW *wk) {
    pl18_sp9_tbl__794[wk->step](wk);
    catch_hosei0(wk);
}

void pl18_sp90();
void pl18_sp90(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->unk_3C0[0] = 0;
    wk->timer = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x25);
}

void pl18_sp91(PLW *wk);
void pl18_sp91(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        if (wk->dir != 0) {
            wk->vel_x = 0x400000;
        } else {
            wk->vel_x = -0x400000;
        }
        wk->acc_x = 0;
        wk->vel_x = wk->vel_x / 14;
    }
    pl_char_move(wk);
}

void pl18_sp92();
void pl18_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        return;
    }
    pl_rate_add_x(wk);
}

void pl18_sp93();
void pl18_sp93(PLW *wk) {
    if (catch_check(wk, 0x28) == 1) {
        if (wk->timer == 0) {
            ok_catch(wk);
            pl_catch_sd(wk);
            pl_char_set(wk, ANIM_KIND_SP, 0x26);
            wk->step += 2;
            return;
        }
        goto block_4;
    }
block_4:
    wk->unk_3C0[0] = 0;
    wk->timer = 1;
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x1B);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK ef_sp_gr_hit_set(PLW *, M2C_UNK, M2C_UNK);
void pl18_sp95();
void pl18_sp95(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        catch_out(wk, 0x1D);
        ef_sp_gr_hit_set(wk, 0xA0, -0x10);
        wk->unk_1B1[1] = 0;
        cam_shake_set(0U);
    }
}

void pl18_sp96();
void pl18_sp96(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->dir ^= 1;
        wk->opp_dir ^= 1;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->unk_3C0[0] = 0;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl18_sp9_em_tbl__845[])();
void pl18_sp9_em();
void pl18_sp9_em(PLW *wk) {
    pl18_sp9_em_tbl__845[wk->step](wk);
    catch_hosei0(wk);
}

extern void (*pl18_spa_tbl__850[])();
void pl18_spa();
void pl18_spa(PLW *wk) {
    pl18_spa_tbl__850[wk->step](wk);
    catch_hosei0(wk);
}

void pl18_spa0();
void pl18_spa0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x27);
}

void pl18_spa1();
void pl18_spa1(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x10, 0x5A);
    }
    pl_char_move(wk);
}

void pl18_spa2();
void pl18_spa2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl18_spa3();
void pl18_spa3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (catch_check(wk, wk->strength + 0x37) == 1) {
            pl_catch_sd(wk);
            ok_catch(wk);
            wk->step = 5;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x29);
            return;
        }
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x28);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK catch_dm_calc();
void pl18_spa5();
void pl18_spa5(PLW *wk) {
    u8 temp_v1;

    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        CpSnd_cm_vo_Req(wk, 0x3D);
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x20000;
            wk->acc_x = 0;
            wk->vel_y = 0x80000;
            wk->acc_y = -0x8000;
block_11:;
            break;
        case 1:
            wk->vel_x = 0x20000;
            wk->acc_x = 0;
            wk->vel_y = 0x90000;
            wk->acc_y = -0x8000;
            goto block_11;
        case 2:
            wk->vel_x = 0x20000;
            wk->acc_x = 0;
            wk->vel_y = 0xA0000;
            wk->acc_y = -0x8000;
            goto block_11;
        }
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x1D);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_sp_gr_hit_set(wk, -0x40, 0);
        catch_dm_calc(wk, wk->strength + 0x3A);
        wk->unk_1B1[1] = 0;
        cam_shake_set(1U);
    }
}

void pl18_spa6();
void pl18_spa6(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y <= 0) {
        wk->step += 1;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

void pl18_spa7();
void pl18_spa7(PLW *wk) {
    s8 temp_a2;

    if (wk->frm_03 == 2) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->vel_x = 0x58000;
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x2C);
        return;
    }
    pl_char_move(wk);
}

void pl18_spa8();
void pl18_spa8(PLW *wk) {
    if (wk->frm_03 != 3) {
        pl_rate_add();
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->pos_y += 0x18;
        pl_char_set(wk, ANIM_KIND_SP, 0x2D);
        wk->unk_1B1[1] = 0;
        cam_shake_set(1U);
        return;
    }
    pl_char_move(wk);
}

void pl18_spa9();
void pl18_spa9(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_sp_gr_hit_set(wk, 0x20, 0);
        wk->unk_1B1[1] = 0;
        cam_shake_set(1U);
    }
}

void pl18_spaa();
void pl18_spaa(PLW *wk) {
    if (wk->frm_03 == 2) {
        catch_out(wk, wk->strength + 0x37);
        wk->frm_03 = 0;
    }
    pl_suki_move(wk);
}

extern void (*pl18_spc_tbl__930[])();
void pl18_spc();
void pl18_spc(PLW *wk) {
    pl18_spc_tbl__930[wk->step](wk);
    catch_hosei0(wk);
}

void pl18_spc0();
void pl18_spc0(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2E);
}

void pl18_spc1();
void pl18_spc1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x18, 0x7A);
    }
    pl_char_move(wk);
}

void pl18_spc2();
void pl18_spc2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

M2C_UNK pl_at_mv_x(PLW *);
void pl18_spc3();
void pl18_spc3(PLW *wk) {
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if (wk->frm_03 == 9) {
        wk->step += 1;
        wk->unk_3C7 = 0;
        wk->frm_03 = 0;
    }
}

extern void (*pl18_spc_each_tbl__957[])();
void pl18_spc4();
void pl18_spc4(PLW *wk) {
    pl18_spc_each_tbl__957[wk->strength]();
}

void spc_level0(PLW *arg0);
void spc_level0(PLW *arg0) {
    u8 temp_a1;
    u8 *temp_v1;

    temp_v1 = (u8 *)((s32)arg0 + 0x3C0) + 7;
    temp_a1 = arg0->unk_3C7;
    switch (temp_a1) {                              /* irregular */
    case 0:
        *temp_v1 += 1;
        arg0->vel_x = 0x100000;
        arg0->acc_x = -0x10000;
        arg0->acc_y = 0;
        arg0->vel_y = 0;
        break;
    case 1:
        if (arg0->frm_03 != 0) {
            *temp_v1 += 1;
            CpSnd_cm_vo_Req(arg0, 0x3D);
            ef_smoke_attack_set(arg0, 0x10);
        }
        pl_char_move(arg0);
        break;
    case 2:
        pl_rate_dir(arg0);
        if (arg0->vel_x < 0) {
            *temp_v1 += 1;
            pl_char_set(arg0, ANIM_KIND_SP, 0x31);
        }
        pl_char_move(arg0);
        break;
    case 3:
        pl_suki_move(arg0);
        break;
    }
}

void spc_level1(PLW *arg0);
void spc_level1(PLW *arg0) {
    u8 temp_a1;
    u8 *temp_v1;

    temp_v1 = (u8 *)((s32)arg0 + 0x3C0) + 7;
    temp_a1 = arg0->unk_3C7;
    switch (temp_a1) {                              /* irregular */
    case 0:
        *temp_v1 += 1;
        arg0->vel_x = 0x100000;
        arg0->acc_x = -0x10000;
        arg0->acc_y = 0;
        arg0->vel_y = 0;
        break;
    case 1:
        if (arg0->frm_03 != 0) {
            *temp_v1 += 1;
            CpSnd_cm_vo_Req(arg0, 0x3D);
            ef_smoke_attack_set(arg0, 0x10);
        }
        pl_char_move(arg0);
        break;
    case 2:
        pl_rate_dir(arg0);
        if (arg0->vel_x < 0) {
            *temp_v1 += 1;
            pl_char_set(arg0, ANIM_KIND_SP, 0x31);
        }
        pl_char_move(arg0);
        break;
    case 3:
        pl_suki_move(arg0);
        break;
    }
}

void spc_level2(PLW *arg0);
void spc_level2(PLW *arg0) {
    u8 temp_a1;
    u8 *temp_v1;

    temp_v1 = (u8 *)((s32)arg0 + 0x3C0) + 7;
    temp_a1 = arg0->unk_3C7;
    switch (temp_a1) {                              /* irregular */
    case 0:
        *temp_v1 += 1;
        arg0->vel_x = 0x100000;
        arg0->acc_x = -0x10000;
        arg0->acc_y = 0;
        arg0->vel_y = 0;
        break;
    case 1:
        if (arg0->frm_03 != 0) {
            *temp_v1 += 1;
            CpSnd_cm_vo_Req(arg0, 0x3D);
            ef_smoke_attack_set(arg0, 0x10);
        }
        pl_char_move(arg0);
        break;
    case 2:
        pl_rate_dir(arg0);
        if (arg0->vel_x < 0) {
            *temp_v1 += 1;
            pl_char_set(arg0, ANIM_KIND_SP, 0x31);
        }
        pl_char_move(arg0);
        break;
    case 3:
        pl_suki_move(arg0);
        break;
    }
}

extern void (*pl18_spe_tbl__1004[2])();
void pl18_spe();
void pl18_spe(PLW *wk) {
    pl18_spe_tbl__1004[wk->step]();
}

void pl18_spe0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x36);
}

extern void (*pl18_Knage_tbl__1018[])();
extern void (*pl18_Pnage_tbl__1017[])();
void pl18_nage();
void pl18_nage(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        pl18_Pnage_tbl__1017[wk->step]();
    } else {
        pl18_Knage_tbl__1018[wk->step]();
    }
    catch_hosei0(wk);
}

void pl18_nage0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x32);
}

M2C_UNK catch_dm_calc(PLW *, M2C_UNK);
void pl18_nage1();
void pl18_nage1(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_sp_gr_hit_set(wk, -0x28, -0xA);
        catch_dm_calc(wk, 0x4A);
        wk->unk_1B1[1] = 0;
        cam_shake_set(0U);
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x18);
        pl_char_set(wk, ANIM_KIND_SP, 0x33);
        return;
    }
    pl_char_move(wk);
}

void pl18_K_nage0();
void pl18_K_nage0(PLW *wk) {
    wk->step += 1;
    wk->wait_timer = 0x78;
    wk->timer = 0;
    wk->timer2 = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x34);
    pl18_K_nage1(wk);
}

void pl18_K_nage1(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v0;

    temp_s1 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        ef_phit_set(wk, -0x37, 0x6C);
        pl_tight_sd(temp_s1);
        temp_v0 = wk->timer;
        if (temp_v0 == 0) {
            wk->timer = temp_v0 + 1;
            catch_dm_calc3(wk, 0x21);
        } else {
            catch_dm_calc3(wk, 0x22);
        }
        if ((temp_s1->vital <= 0) || (wk->timer2 != 0)) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x35);
            return;
        }
        goto block_9;
    }
block_9:
    pl_furi_check(wk);
    if (wk->timer != 0) {
        if (pl_nige_check(wk, temp_s1) == 1) {
            wk->timer2 = 1;
        }
    }
    pl_char_move(wk);
}

M2C_UNK pl_tight_sd(PLW *);
void pl18_K_nage2();
void pl18_K_nage2(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        ef_phit_set(wk, -0x37, 0x6C);
        pl_tight_sd(temp_s0);
        catch_out(wk, 0x6C);
    }
}

void pl18_command_clr();
void pl18_command_clr(PLW *wk) {
    pl_com_clr(&wk->unk_258[0x68]);
    pl_com_clr(&wk->unk_258[0x70]);
    pl_com_clr(&wk->unk_258[0x78]);
    pl_com_clr(wk->unk_2D8);
    pl_com_clr(&wk->unk_2DC[0xC]);
    pl_com_clr(&wk->unk_2DC[0x14]);
    pl_com_clr(&wk->unk_2DC[0x1C]);
    pl_com_clr(&wk->unk_2DC[0x24]);
    pl_com_clr(&wk->unk_2DC[0x2C]);
    pl_com_clr(&wk->unk_2DC[0x34]);
    pl_com_clr(&wk->unk_2DC[0x44]);
    pl_com_clr(&wk->unk_2DC[0x54]);
}
