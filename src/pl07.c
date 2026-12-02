#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl07_K_nage1(PLW *wk);
void pl07_sp15();
extern void (*pl07_sp0_tbl__339[])();
void pl07_sp0();
void pl07_win2();
void pl07_win0();
void pl07_spa0();
void pl07_sp90();
void pl07_sp80();
void pl07_win3();
s32 efct07_set();
void pl07_init();
void em07_special();

void pl07_init(PLW *wk) {
    efct07_set();
}

extern void (*pl07_win_tbl__42[])();
void pl07_win();
void pl07_win(PLW *wk) {
    pl07_win_tbl__42[wk->step]();
}

void pl07_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl07_win1();
void pl07_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl07_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, wk->win_pose + 0x2C);
}

void pl07_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl07_appear_tbl__65[2])();
void pl07_appear();
void pl07_appear(PLW *wk) {
    pl07_appear_tbl__65[wk->step]();
}

void pl07_appear0();
void pl07_appear0(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if (wk->slot == Sys->unk_03B[0xD6]) {
            pl_to_normal();
            return;
        }
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        return;
    }
    pl_char_move(wk);
}

void pl07_appear1();
void pl07_appear1(PLW *wk) {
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

extern void (*pl07_nk_tbl__88[2])();
extern void (*pl07_np_tbl__87[2])();
extern void (*pl07_sk_tbl__90[2])();
extern void (*pl07_sp_tbl__89[2])();
void pl07_atck();
void pl07_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl07_np_tbl__87[wk->step]();
            return;
        }
        pl07_nk_tbl__88[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl07_sp_tbl__89[wk->step]();
        return;
    }
    pl07_sk_tbl__90[wk->step]();
}

void pl07_nml_p00();
void pl07_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = !(M2C_FIELD(arg0, u16 *, 0x206) & 0xC) ? 2 : 0x1F;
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

void pl07_nml_k00();
void pl07_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

M2C_UNK rate_x_dir();
void pl07_sit_p00();
void pl07_sit_p00(PLW *wk) {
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
            wk->vel_x = 0x90000;
            wk->acc_x = -0x9000;
            rate_x_dir(wk);
            pl_rate_add_x(wk);
            pl_atck_nml((s32) wk, 0x1E);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HP);
        break;
    }
}

void pl07_sit_p01();
void pl07_sit_p01(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_rate_add_x();
    }
    pl_atck_move(wk);
}

void pl07_sit_k00();
void pl07_sit_k00(PLW *wk) {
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

void pl07_jatck_set(PLW *wk);
void pl07_jatck_set(PLW *wk) {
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

static s32 cmd_bsroll_ck(s32 arg0);
static s32 cmd_elcsnd_ck(s32 arg0);
s32 cmd_gc07_ck();
static s32 cmd_grdshape_ck(s32 arg0);
static s32 cmd_proboke_ck(s32);
static s32 cmd_roll_ck(s32 arg0);
static s32 cmd_rollsdr_ck(PLW *arg0);
static s32 cmd_sh_of_a_ck(s32 arg0);
static s32 cmd_spr_fb_ck(s32 arg0);
static s32 cmd_vroll_ck(s32 arg0);
void pl07_special_ck();
void pl07_special_ck(s32 arg0) {
    if ((cmd_rollsdr_ck((PLW *) arg0) == 0) && (cmd_grdshape_ck(arg0) == 0) && (cmd_sh_of_a_ck(arg0) == 0) && (cmd_spr_fb_ck(arg0) == 0) && (cmd_vroll_ck(arg0) == 0) && (cmd_roll_ck(arg0) == 0) && (cmd_bsroll_ck(arg0) == 0) && (cmd_elcsnd_ck(arg0) == 0) && (cmd_proboke_ck(arg0) == 0)) {
        cmd_gc07_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc07_ck(s32 arg0) {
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

static s32 cmd_spr_fb_ck(s32 arg0) {
    if (cmd_KKK_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            if (M2C_FIELD(arg0, u16 *, 0x206) & 8) {
                M2C_FIELD(arg0, s16 *, 0x200) = 9;
            } else {
                M2C_FIELD(arg0, s16 *, 0x200) = 8;
            }
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_sh_of_a_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2F8);

    if (chg_1318p_check((PLW *)arg0, temp_s0) == 1) {
        if ((super_ck((PLW *)arg0) == 1) && (super_ok_ck((PLW *)arg0) == 1)) {
            pl_super_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, s8 *, 0xA4) = (s8)M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *)arg0, temp_s0);
            return 1;
        }
    }

    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_grdshape_ck(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x2E0;
    if (chg_4646k_check((PLW *) arg0, temp_s1) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s1);
            M2C_FIELD(arg0, s16 *, 0x3CA) = (s16) (M2C_FIELD(arg0, s16 *, 0x4FE) & 0x70);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_rollsdr_ck(PLW *arg0) {
    s8 *temp_s0;

    temp_s0 = (s8 *)arg0 + 0x2F0;
    if (chg_4646p_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_BLA_DIRECT_LIGHTNING;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

extern void pl_sp_kick();
static s32 cmd_vroll_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D8;
    if (chg_28k_check((PLW *) arg0, (void *) temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick((PLW *) arg0, (void *) temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_roll_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C0;
    if ((chg_46p_check(arg0, temp_s0) == 1) && (pl_sp_ok_ck(arg0) == 1)) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch(arg0, temp_s0);
        return 1;
    }
    return 0;
}

extern s32 chg_46k_check();
static s32 cmd_bsroll_ck(s32 arg0) {
    void *command = (void *)(arg0 + 0x2C8);

    if ((chg_46k_check((void *)arg0, command) == 1) &&
        (pl_sp_ok_ck((void *)arg0) == 1)) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 1;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, u8 *, 0x1AF) = 1;
        pl_sp_kick((void *)arg0, command);
        return 1;
    }
    return 0;
}

static s32 cmd_elcsnd_ck(s32 arg0) {
    s32 *temp_s0 = (s32 *) (arg0 + 0x2E8);

    if (rapid_p_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
static s32 cmd_proboke_ck(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em07_special_ck();
s32 em07_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 4:
    case 6:
    case 7:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            return em_super_ck();
        }
        break;
    case 2:
    case 8:
    case 9:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
    case 1:
    case 3:
    case 5:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            return 1;
        }
        break;
    }
    return 0;
}

extern void (*pl07_sp_tbl__330[])();
void pl07_special();
void pl07_special(PLW *wk) {
    pl07_sp_tbl__330[(u16) wk->sp_id]();
}

void em07_special(PLW *wk) {
    pl07_special(wk);
}

void pl07_sp0(PLW *wk) {
    pl07_sp0_tbl__339[wk->step]();
}

void pl07_sp00();
void pl07_sp00(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->air_flag = 1;
    super_add(wk, 4);
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x60000;
        wk->unk_3C0[0] = 0x19;
block_10:
        break;
    case 1:
        wk->vel_x = 0x80000;
        wk->unk_3C0[0] = 0x20;
        goto block_10;
    case 2:
        wk->vel_x = 0xA0000;
        wk->unk_3C0[0] = 0x28;
        goto block_10;
    }
    wk->acc_x = 0;
    rate_x_dir(wk);
    pl_rate_add_x(wk);
    pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 6);
}

void pl07_sp01();
void pl07_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

static void pl07_bound_rate();
void pl07_sp02();
void pl07_sp02(PLW *wk) {
    u8 temp_a1;

    if (wk->hit_flag != 0) {
        wk->step = 3;
        pl07_bound_rate();
        return;
    }
    temp_a1 = (u8) wk->wall_edge;
    if (!(temp_a1 & (1 << wk->dir))) {
        if ((u8) wk->unk_19B[0] == 0) {
            wk->unk_3C0[0] -= 1;
            if ((s32) wk->unk_3C0[0] > 0) {
                pl_rate_add_x(wk);
                pl_char_move(wk);
                return;
            }
        }
        goto block_7;
    }
block_7:
    wk->step = 4;
    land_pos_set(wk);
    wk->air_flag = 0;
    pl_land_sd(wk);
    ef_gr_set(wk, 0, 0);
    pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 7);
}

void pl07_sp03();
void pl07_sp03(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 7);
            return;
        }
        pl_char_move(wk);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_to_sit();
void pl07_sp04();
void pl07_sp04(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl07_sp1_tbl__388[])();
void pl07_sp1();
void pl07_sp1(PLW *wk) {
    pl07_sp1_tbl__388[wk->step]();
}

void pl07_sp10();
void pl07_sp10(PLW *wk) {
    wk->step += 1;
    wk->unk_1B4[1] = 0;
    wk->air_flag = 1;
    super_add(wk, 4);
    wk->vel_x = -0x50000;
    wk->acc_x = 0x3000;
    wk->vel_y = 0x30000;
    wk->acc_y = -0x7000;
    rate_x_dir(wk);
    pl_rate_add_x(wk);
    pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 0x15);
}

M2C_UNK ef_jmp_set(PLW *);
void pl07_sp11();
void pl07_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->frm_03 = 0;
        ef_jmp_set(wk);
    }
}

void pl07_sp12();
void pl07_sp12(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_rate_add(wk);
    if ((wk->vel_y < 0) && (land_pos_ck((s32) wk) == 1)) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->frm_time = 1;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl07_sp13();
void pl07_sp13(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        wk->frm_03 = 0;
        wk->pos_y = 0x28;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x58000;
            wk->acc_x = -0x1C00;
            wk->vel_y = 0x60000;
            wk->acc_y = -0x6800;
block_11:
            break;
        case 1:
            wk->vel_x = 0x74000;
            wk->acc_x = -0x2600;
            wk->vel_y = 0x80000;
            wk->acc_y = -0x7E00;
            goto block_11;
        case 2:
            wk->vel_x = 0x90000;
            wk->acc_x = -0x3000;
            wk->vel_y = 0xA0000;
            wk->acc_y = -0x9400;
            goto block_11;
        }
        rate_x_dir(wk);
    }
}

void pl07_sp14();
void pl07_sp14(PLW *wk) {
    if (wk->hit_flag != 0) {
        wk->step = 5;
        wk->vel_x = -0x20000;
        wk->acc_x = 0x400;
        wk->vel_y = 0x48000;
        wk->acc_y = -0x5000;
        rate_x_dir();
        return;
    }
    pl07_sp15(wk);
}

void pl07_sp15(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if ((wk->vel_y < 0) && (land_pos_ck((s32) wk) == 1)) {
        wk->step = 6;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->frm_time = 1;
        wk->unk_3C0[0] = 0;
        pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 7);
    }
}

void pl07_sp16();
void pl07_sp16(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl07_sp2_tbl__445[2])();
void pl07_sp2();
void pl07_sp2(PLW *wk) {
    pl07_sp2_tbl__445[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl07_sp20();
void pl07_sp20(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    provoke_gauge_up();
    wk->unk_3C0[0] = 2;
    pl_char_set(wk, ANIM_KIND_SP, 0x32);
}

void pl07_sp21();
void pl07_sp21(PLW *wk) {
    u8 temp_v1;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v1 = wk->unk_3C0[0];
        wk->unk_3C0[0] = temp_v1 - 1;
        if (temp_v1 == 0) {
            pl_to_normal();
        }
    }
    pl_char_move(wk);
}

extern void (*pl07_sp3_tbl__462[])();
void pl07_sp3();
void pl07_sp3(PLW *wk) {
    pl07_sp3_tbl__462[wk->step]();
}

void pl07_sp30(PLW *wk);
void pl07_sp30(PLW *wk) {
    s32 var_v0;
    u8 temp_v1;

    wk->step += 1;
    wk->air_flag = 1;
    ef_jmp_set(wk);
    super_add(wk, 4);
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x40000;
        wk->acc_x = -0x4000;
        wk->vel_y = 0x88000;
        var_v0 = -0x8000;
        wk->acc_y = var_v0;
block_10:;
        break;
    case 1:
        wk->vel_x = 0xC0000;
        wk->acc_x = -0xA000;
        var_v0 = -0xB400;
        wk->vel_y = 0xB4000;
        wk->acc_y = var_v0;
        goto block_10;
    case 2:
        wk->vel_x = 0x140000;
        wk->acc_x = -0x10000;
        var_v0 = -0xE800;
        wk->vel_y = 0xE0000;
        wk->acc_y = var_v0;
        goto block_10;
    }
    rate_x_dir(wk);
    pl_rate_add_x(wk);
    CpSnd_pl_vo_Req(wk, 0x19);
    pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 0x1B);
}

static void pl07_bound2_rate();
void pl07_sp31();
void pl07_sp31(PLW *wk) {
    if (wk->hit_flag != 0) {
        wk->step = 2;
        pl07_bound2_rate();
        return;
    }
    pl_rate_add();
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x7000;
        rate_x_dir(wk);
        pl_rate_add_x(wk);
        pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 0x1C);
        return;
    }
    pl_char_move(wk);
}

void pl07_sp32();
void pl07_sp32(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
        return;
    }
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
        return;
    }
    pl_char_move(wk);
}

void pl07_sp33();
void pl07_sp33(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl07_sp4_tbl__502[])();
void pl07_sp4();
void pl07_sp4(PLW *wk) {
    pl07_sp4_tbl__502[wk->step]();
}

M2C_UNK combo_calc();
void pl07_sp40();
void pl07_sp40(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 0x33);
}

void pl07_sp41();
void pl07_sp41(PLW *wk) {
    if (wk->frm_03 < 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x20, 0x28);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl07_sp42();
void pl07_sp42(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 >= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl07_sp43();
void pl07_sp43(PLW *wk) {
    u8 temp_v1;

    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0;
            wk->vel_y = 0x60000;
block_10:
            break;
        case 1:
            wk->vel_x = 0x8000;
            wk->vel_y = 0x80000;
            goto block_10;
        case 2:
            wk->vel_x = 0x10000;
            wk->vel_y = 0xA0000;
            goto block_10;
        }
        wk->acc_x = 0;
        wk->acc_y = -0xA800;
        rate_x_dir(wk);
        pl_rate_add_x(wk);
        CpSnd_cm_vo_Req(wk, 0x3D);
        CpSnd_pl_vo_Req(wk, 0x1B);
    }
    pl_char_move(wk);
}

void pl07_sp44();
void pl07_sp44(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->timer = 0x5A;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

M2C_UNK rate_x_dir();
M2C_UNK rate_x_dir();
void pl07_sp45(PLW *wk);
void pl07_sp45(PLW *wk) {
    s8 time;
    s8 frm;

    pl_char_move(wk);
    if ((u8)wk->unk_19B[0] != 0 || wk->is_cpu != 0 || !(wk->lever2 & (u16)M2C_FIELD(wk, s16 *, 0x3CA)) || (wk->timer -= 1, wk->timer <= 0)) {
        wk->step += 1;
        CpSnd_cm_vo_Req(wk, 0x30);
        CpSnd_pl_vo_Req(wk, 0x18);
        wk->dir = wk->opp_dir;
        wk->hit_flag = 0;
        wk->acc_y = 0;
        wk->vel_y = 0;
        time = wk->frm_time;
        frm = wk->frm_03;
        pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 0x34);
        wk->frame += frm;
        wk->frm_time = time;
        wk->timer2 = wk->strength + 1;
        if (wk->timer > 0x3C) {
            switch (wk->strength) {
            case 0:
                wk->vel_x = 0x70000;
                break;
            case 1:
                wk->vel_x = 0x90000;
                break;
            case 2:
                wk->vel_x = 0xC0000;
                break;
            }
        } else if (wk->timer > 0x1E) {
            switch (wk->strength) {
            case 0:
                wk->vel_x = 0x80000;
                break;
            case 1:
                wk->vel_x = 0xA0000;
                break;
            case 2:
                wk->vel_x = 0xD0000;
                break;
            }
        } else {
            switch (wk->strength) {
            case 0:
                wk->vel_x = 0x90000;
                break;
            case 1:
                wk->vel_x = 0xB0000;
                break;
            case 2:
                wk->vel_x = 0xE0000;
                break;
            }
        }
        wk->acc_x = -0x1000;
        rate_x_dir(wk);
        pl_rate_add_x(wk);
        wk->timer = 0x1E;
    }
}

static void pl07_bound_rate();
void pl07_sp46();
void pl07_sp46(PLW *wk) {
    s32 var_s0;
    u8 temp_a2;

    temp_a2 = (u8) wk->wall_edge;
    var_s0 = 0;
    if (temp_a2 & (1 << wk->dir)) {
        var_s0 = 1;
        goto block_8;
    }
    wk->timer = (s16) (wk->timer - 1);
    if (wk->timer <= 0) {
        var_s0 = 1;
        goto block_8;
    }
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        wk->timer2 = (s16) (wk->timer2 - 1);
        if (wk->timer2 < 0) {
            wk->step = 7;
            wk->no_atk_flag = 1;
            wk->air_flag = 1;
            pl07_bound_rate(wk);
            pl_char_move(wk);
            return;
        }
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
block_8:
    if (var_s0 != 0) {
        wk->step = 8;
        wk->timer = 0xE;
        pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 7);
    }
}

void pl07_sp47();
void pl07_sp47(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->timer = 4;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 7);
        return;
    }
    pl_char_move(wk);
}

void pl07_sp48();
void pl07_sp48(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->timer = (s16) (wk->timer - 1);
        if (wk->timer <= 0) {
            pl_to_sit(wk);
        }
    }
}

extern void (*pl07_sp5_tbl__603[])();
void pl07_sp5();
void pl07_sp5(PLW *wk) {
    pl07_sp5_tbl__603[wk->step]();
}

void pl07_sp50();
void pl07_sp50(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
}

void pl07_sp51();
void pl07_sp51(PLW *wk) {

    if (wk->frm_03 == 0) {
        pl_char_move(wk);
        return;
    }
    wk->step += 1;
    wk->timer = 0xF;
    wk->unk_3C5[0] = 0;
    switch (wk->strength) {
    case 0:
        M2C_FIELD(wk, s16 *, 0x3C6) = 0x100;
        break;
    case 1:
        M2C_FIELD(wk, s16 *, 0x3C6) = 0x200;
        break;
    case 2:
        M2C_FIELD(wk, s16 *, 0x3C6) = 0x400;
        break;
    }
}

void pl07_sp52(PLW *wk);
void pl07_sp52(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;
    u16 temp_a0;
    u16 temp_a0_2;
    u16 temp_a0_3;
    u8 *work;
    u16 *input;
    u8 *flag;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->is_cpu == 0) {
        M2C_FIELD(wk, u16 *, 0x3C8) = (u16) ((s16) wk->lever2_trg & 0x700);
    }
    if ((temp_s1->vital < 0) || (wk->is_cpu != 0) || (Sys->unk_13E != 0) || (Sys->unk_13B != 0) || (Sys->unk_032 != 0)) {
        M2C_FIELD(wk, u16 *, 0x3C8) = 0U;
    }
    if (wk->is_cpu != 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            pl_sd_stop(wk);
            temp_a0 = M2C_FIELD(wk, u16 *, 0x3C6);
            switch (temp_a0) {
            case 0x100:
                pl_char_set(wk, ANIM_KIND_SP, 0x12);
                return;
            case 0x200:
                pl_char_set(wk, ANIM_KIND_SP, 0x13);
                return;
            case 0x400:
                pl_char_set(wk, ANIM_KIND_SP, 0x14);
                return;
            }
        }
    } else {
        work = (u8 *) wk->unk_3C0;
        input = (u16 *) (work + 8);
        if (*input == 0) {
            temp_v1 = wk->timer - 1;
            wk->timer = temp_v1;
            if ((s16) temp_v1 <= 0) {
                wk->step += 1;
                pl_sd_stop(wk, work + 8);
                temp_a0_2 = M2C_FIELD(wk, u16 *, 0x3C6);
                switch (temp_a0_2) {
                case 0x100:
                    pl_char_set(wk, ANIM_KIND_SP, 0x12);
                    break;
                case 0x200:
                    pl_char_set(wk, ANIM_KIND_SP, 0x13);
                    break;
                case 0x400:
                    pl_char_set(wk, ANIM_KIND_SP, 0x14);
                    break;
                }
            }
        } else {
            wk->unk_1B4[1] = 1;
            wk->unk_3C5[0] = 1;
            if ((*input & 0x100) == 0x100) {
                wk->timer = 0x10;
                M2C_FIELD(wk, u16 *, 0x3C6) = 0x100U;
            }
            if ((*input & 0x200) == 0x200) {
                wk->timer = 0xE;
                M2C_FIELD(wk, u16 *, 0x3C6) = 0x200U;
            }
            if ((*input & 0x400) == 0x400) {
                wk->timer = 0xC;
                M2C_FIELD(wk, u16 *, 0x3C6) = 0x400U;
            }
        }
        if ((s8) wk->frm_flags < 0) {
            flag = (u8 *) wk->unk_3C0 + 5;
            if ((u8) *flag != 0) {
                *flag = 0;
                temp_a0_3 = M2C_FIELD(wk, u16 *, 0x3C6);
                switch (temp_a0_3) {
                case 0x100:
                    pl_char_set(wk, ANIM_KIND_SP, 0xF);
                    return;
                case 0x200:
                    pl_char_set(wk, ANIM_KIND_SP, 0x10);
                    return;
                case 0x400:
                    pl_char_set(wk, ANIM_KIND_SP, 0x11);
                    break;
                }
            }
        }
    }
}

void pl07_sp53();
void pl07_sp53(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl07_sp6_tbl__676[])();
void pl07_sp6();
void pl07_sp6(PLW *wk) {
    pl07_sp6_tbl__676[wk->step]();
}

void pl07_sp60(PLW *wk);
void pl07_sp60(PLW *wk) {
    s8 temp_a2;
    u8 temp_v1;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->air_flag = 1;
    wk->timer = 0x1E;
    temp_v1 = wk->strength;

    switch (temp_v1) {
    case 0:
        wk->vel_x = 0x80000;
        break;
    case 1:
        wk->vel_x = 0xA0000;
        break;
    case 2:
        wk->vel_x = 0xC0000;
        break;
    }

    wk->acc_x = 0;
    rate_x_dir(wk);
    pl_rate_add_x(wk);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x45);
}

void pl07_sp601();
void pl07_sp601(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x10, 0x30);
    }
}

void pl07_sp602();
void pl07_sp602(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

M2C_UNK pls07_set(PLW *, M2C_UNK);
void pl07_sp61();
void pl07_sp61(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_time = 1;
        pls07_set(wk, 0);
        CpSnd_pl_vo_Req(wk, 0x18);
        CpSnd_pl_vo_Req(wk, 0x29);
        ef_smoke_dash_set(wk, (u8) wk->dir);
    }
}

static void pl07_bound_rate();
void pl07_sp62();
void pl07_sp62(PLW *wk) {
    s16 temp_v1;
    u8 temp_a1;

    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        pls07_set(wk, 1);
    }
    if (wk->frm_03 == 3) {
        wk->frm_03 = 0;
        pls07_set(wk, 2);
    }
    if (wk->frm_03 == 4) {
        wk->frm_03 = 0;
        pls07_set(wk, 3);
    }
    temp_a1 = (u8) wk->wall_edge;
    if (temp_a1 & (1 << wk->dir)) {
        wk->step = 6;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        return;
    }
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step = 6;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        return;
    }
    if (wk->hit_flag != 0) {
        wk->step = 5;
        pl07_bound_rate(wk, temp_a1);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4B);
    }
}

void pl07_sp63();
void pl07_sp63(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4E);
    }
    pl_char_move(wk);
}

extern void (*pl07_sp7_tbl__730[])();
void pl07_sp7();
void pl07_sp7(PLW *wk) {
    pl07_sp7_tbl__730[wk->step]();
}

void pl07_sp70();
void pl07_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3F);
}

void pl07_sp71();
void pl07_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef2(wk, 8, 0x68);
    }
}

void pl07_sp72();
void pl07_sp72(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->timer = 0x32;
        switch (wk->strength) {
        case 0:
            wk->timer2 = 6;
            break;
        case 1:
            wk->timer2 = 0xA;
            break;
        case 2:
            wk->timer2 = 0xE;
            break;
        }
        wk->super_freeze = 0;
        super_time_set(wk);
        CpSnd_pl_vo_Req(wk, 0x39);
    }
}

void pl07_sp73();
void pl07_sp73(PLW *wk) {
    pl_char_move(wk);
    if ((wk->is_cpu == 0) && (wk->lever_chg & 0x770)) {
        wk->frm_time = 1;
        pl_char_move(wk);
    }
    if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        wk->timer2 = (s16) (wk->timer2 - 1);
    }
    wk->timer = (s16) (wk->timer - 1);
    if ((wk->timer <= 0) || (wk->timer2 == 0)) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x42);
        pl_sd_stop(wk);
    }
}

extern void (*pl07_sp8_tbl__769[])();
void pl07_sp8();
void pl07_sp8(PLW *wk) {
    pl07_sp8_tbl__769[wk->step]();
}

void pl07_sp80(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 2);
}

void pl07_sp81();
void pl07_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        CpSnd_cm_vo_Req(wk, 0x3B);
        wk->vel_x = 0x70000;
        wk->acc_x = -0x1000;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x7000;
        rate_x_dir(wk);
        pl_rate_add_x(wk);
    }
}

M2C_UNK pl_rate_add();
void pl07_sp82();
void pl07_sp82(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 3);
    }
}

void pl07_sp83();
void pl07_sp83(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

void pl07_sp84();
void pl07_sp84(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir = (s8) wk->opp_dir;
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl07_sp9_tbl__803[])();
void pl07_sp9();
void pl07_sp9(PLW *wk) {
    pl07_sp9_tbl__803[wk->step]();
}

void pl07_sp90(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 4);
}

void pl07_sp91();
void pl07_sp91(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        CpSnd_cm_vo_Req(wk, 0x3B);
        wk->vel_x = -0x90000;
        wk->acc_x = 0x2000;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x7000;
        rate_x_dir(wk);
        pl_rate_add_x(wk);
    }
}

void pl07_sp92();
void pl07_sp92(PLW *wk) {
    s8 temp_a1;

    pl_rate_add();
    if (wk->vel_y < 0) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->vel_x = -0x10000;
        wk->acc_x = 0x1000;
        rate_x_dir(wk);
        pl_rate_add_x(wk);
        pl_char_set(wk, ANIM_KIND_SP, 5);
    }
}

void pl07_sp93();
void pl07_sp93(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

static void pl07_bound_rate();
static void pl07_bound_rate(PLW *wk) {
    wk->unk_19E[2] = 1;
    wk->vel_x = -0x28000;
    wk->acc_x = 0;
    wk->vel_y = 0x90000;
    wk->acc_y = -0x8000;
    rate_x_dir();
}

static void pl07_bound2_rate();
static void pl07_bound2_rate(PLW *wk) {
    wk->unk_19E[2] = 1;
    wk->vel_x = -0x20000;
    wk->acc_x = 0;
    wk->vel_y = 0x90000;
    wk->acc_y = -0x8000;
    rate_x_dir();
}

extern void (*pl07_spa_tbl__838[2])();
void pl07_spa();
void pl07_spa(PLW *wk) {
    pl07_spa_tbl__838[wk->step]();
}

void pl07_spa0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x52);
}

extern void (*pl07_nage_tbl1__848[])();
extern void (*pl07_nage_tbl__847[])();
void pl07_nage();
void pl07_nage(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        pl07_nage_tbl1__848[wk->step]();
        catch_hosei1(wk);
        return;
    }
    pl07_nage_tbl__847[wk->step]();
    if (wk->frm_03 == 2) {
        catch_hosei1(wk);
        return;
    }
    catch_hosei0(wk);
}

void pl07_nage00();
void pl07_nage00(PLW *wk) {
    wk->step += 1;
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x51);
    wk->vel_x = -0x40000;
    wk->acc_x = 0;
    rate_x_dir(wk);
    pl_rate_add_x(wk);
    wk->wait_timer = 0x78;
}

void pl07_nage01();
void pl07_nage01(PLW *wk) {
    if (wk->frm_03 != 2) {
        pl_rate_add_x();
        land_pos_set(wk);
    }
    if (wk->frm_03 == 1) {
        wk->step += 1;
        catch_out(wk, 0x5D);
        CpSnd_pl_vo_Req(wk, 9);
        return;
    }
    pl_char_move(wk);
}

void pl07_K_nage0();
void pl07_K_nage0(PLW *wk) {
    wk->step += 1;
    wk->wait_timer = 0xB4;
    wk->timer = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0);
    pl07_K_nage1(wk);
}

void pl07_K_nage1(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->timer;
        if (temp_v0 == 0) {
            wk->timer = temp_v0 + 1;
            ef_phit_set(wk, -0x30, 0x48);
            if ((catch_dm_calc3(wk, 0x5B) == 1) || (temp_s0->vital <= 0)) {
                wk->step += 1;
                pl_char_set(wk, ANIM_KIND_SP, 1);
                return;
            }
            goto block_8;
        }
        ef_phit_set(wk, -0x30, 0x48);
        if ((catch_dm_calc3(wk, 0x5C) == 1) || (temp_s0->vital <= 0)) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 1);
            return;
        }
block_8:
        goto block_9;
    }
block_9:
    pl_furi_check(wk);
    if ((wk->timer != 0) && (pl_nige_check(wk, temp_s0) == 1)) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 1);
        return;
    }
}


M2C_UNK ef_phit_set(PLW *, M2C_UNK, M2C_UNK);
void pl07_K_nage2();
void pl07_K_nage2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        catch_out(wk, 0x27);
        ef_phit_set(wk, -0x30, 0x48);
    }
}

void pl07_K_nage3();
void pl07_K_nage3(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        land_pos_set(wk);
    }
}
