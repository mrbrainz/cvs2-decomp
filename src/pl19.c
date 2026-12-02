#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl19_special();
extern void (*pl19_sp0_tbl__438[])();
void pl19_sp1();
void vs1a_appear0();
void pl19_win0();
void pl19_win3();
s32 efct19_set();
void pl19_init();
void em19_special();

void pl19_init(PLW *wk) {
    wk->unk_196[0] = 1;
    efct19_set();
}

extern void (*pl19_win_tbl__42[])();
void pl19_win();
void pl19_win(PLW *wk) {
    pl19_win_tbl__42[wk->step]();
}

void pl19_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl19_win1();
void pl19_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038F380[];
void pl19_win2();
void pl19_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038F380 + wk->win_pose) + 0x2C);
}

void pl19_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern s8 stage_type;
extern void (*pl19_appear_tbl__66[2])();
extern void (*vs03_appear_tbl__67[2])();
extern void (*vs0a_appear_tbl__68[2])();
extern void (*vs1a_appear_tbl__69[2])();
void pl19_appear();
void pl19_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    switch (temp_v1) {                              /* irregular */
    case 10:
        vs0a_appear_tbl__68[wk->step]();
        return;
    case 26:
        vs1a_appear_tbl__69[wk->step]();
        return;
    case 3:
        if (stage_type != 8) {
            vs03_appear_tbl__67[wk->step]();
            return;
        }
    default:
        if (wk->slot == Sys->unk_03B[0xD6]) {
            pl_to_normal();
            return;
        }
        pl19_appear_tbl__66[wk->step]();
        return;
    }
}

void pl19_appear0();
void pl19_appear0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    wk->step += 1;
    pls19_set(wk, 2);
    if ((Rnd() & 1) == 1) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        return;
    }
    if ((u8) temp_s0->unk_1E1[0] == 1) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

void pl19_appear1();
void pl19_appear1(PLW *wk) {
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

void vs03_appear0();
void vs03_appear0(PLW *wk) {
    wk->step += 1;
    pls19_set(wk, 0);
    pl_char_set(wk, ANIM_KIND_SYS, 0x52);
}

M2C_UNK ef_pguard_sp_set(PLW *, M2C_UNK, M2C_UNK);
void vs03_appear1();
void vs03_appear1(PLW *wk) {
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
        if (wk->frm_03 == 1) {
            wk->frm_03 = 0;
        }
        if (wk->frm_03 == 2) {
            ef_bomb_set(wk, -0x60, 0);
            ef_bomb_set(wk, -0x50, 0x50);
            wk->frm_03 = 0;
        }
        if (wk->frm_03 == 3) {
            ef_bomb_set(wk, -0x60, 0x30);
            ef_bomb_set(wk, -0x70, 0x20);
            wk->frm_03 = 0;
        }
        if (wk->frm_03 == 4) {
            ef_bomb_set(wk, -0x60, 0x50);
            ef_bomb_set(wk, -0x50, 0x20);
            wk->frm_03 = 0;
        }
        if (wk->frm_03 == 5) {
            ef_pguard_sp_set(wk, -8, 0x40);
            wk->frm_03 = 0;
            pl_guard_sd(wk);
        }
    }
}

void vs0a_appear0_00218CE0();
void vs0a_appear0_00218CE0(PLW *wk) {
    wk->step += 1;
    pls19_set(wk, 3);
    pl_char_set(wk, ANIM_KIND_SYS, 0x53);
    wk->timer2 = 0;
}

void vs0a_appear1_00218D30();
void vs0a_appear1_00218D30(PLW *wk) {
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
            wk->timer2 = 1;
        }
    }
}

void vs1a_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void vs1a_appear1();
void vs1a_appear1(PLW *wk) {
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

extern void (*pl19_nk_tbl__155[2])();
extern void (*pl19_np_tbl__154[2])();
extern void (*pl19_sk_tbl__157[2])();
extern void (*pl19_sp_tbl__156[2])();
void pl19_atck();
void pl19_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl19_np_tbl__154[wk->step]();
            return;
        }
        pl19_nk_tbl__155[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl19_sp_tbl__156[wk->step]();
        return;
    }
    pl19_sk_tbl__157[wk->step]();
}

void pl19_nml_p00();
void pl19_nml_p00(void *arg0, s32 arg1) {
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

void pl19_nml_k00();
void pl19_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x2E) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl19_sit_p00();
void pl19_sit_p00(PLW *wk) {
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

void pl19_sit_k00();
void pl19_sit_k00(PLW *wk) {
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

void pl19_jatck_set(PLW *wk);
void pl19_jatck_set(PLW *wk) {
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

static s32 cmd_darkb_ck(s32 arg0);
s32 cmd_gc19_ck();
static s32 cmd_gigpress_ck(s32 arg0);
static s32 cmd_gpress_ck(s32 arg0);
static s32 cmd_jcut_ck(s32 arg0);
static s32 cmd_jdsmash_ck(s32 arg0);
static s32 cmd_jheaven_ck(s32 arg0);
static s32 cmd_kwave_ck(PLW *arg0);
s32 cmd_provoke_ck_00219970(s32);
static s32 cmd_reppu_ck(s32 arg0);
void pl19_special_ck();
void pl19_special_ck(s32 arg0) {
    if ((cmd_kwave_ck((PLW *) arg0) == 0) && (cmd_gigpress_ck(arg0) == 0) && (cmd_jheaven_ck(arg0) == 0) && (cmd_jcut_ck(arg0) == 0) && (cmd_darkb_ck(arg0) == 0) && (cmd_gpress_ck(arg0) == 0) && (cmd_jdsmash_ck(arg0) == 0) && (cmd_reppu_ck(arg0) == 0) && (cmd_provoke_ck_00219970(arg0) == 0)) {
        cmd_gc19_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc19_ck(s32 arg0) {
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

static s32 cmd_kwave_ck(PLW *arg0) {
    PLW *temp_s2;
    void *temp_s1;
    void *temp_s0;
    s32 temp_v1;

    temp_s2 = arg0;
    temp_s1 = (u8 *) temp_s2 + 0x2C8;
    temp_s0 = (u8 *) temp_s2 + 0x3C0;
    if (cmd_641236p_check(temp_s2, temp_s1) == 1) {
        if ((*((u8 *) temp_s2 + 0x1D6) == 0) && (pl_sp_ok_ck(temp_s2) == 1)) {
            pl_special_set(temp_s2);
            *((s16 *) ((u8 *) temp_s2 + 0x200)) = 1;
            *((u8 *) temp_s2 + 0xA4) = *((u8 *) temp_s2 + 0x1B6);
            *((u8 *) temp_s2 + 0x1AF) = 1;
            pl_sp_punch(temp_s2, temp_s1);
            temp_v1 = *((s8 *) temp_s1 + 6);
            temp_v1 &= 0x700;
            *((s8 *) temp_s0 + 6) = (s8) temp_v1;
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_jheaven_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x308;
    if (cmd_236236k_check(arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_gigpress_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x2F8);
    if (cmd_2363214p_check((PLW *) arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_jcut_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_623k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_darkb_ck(s32 arg0) {
    s32 uninit_v0;
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D0;
    uninit_v0 = cmd_41236k_check(arg0, temp_s0);
    if (uninit_v0 == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_jdsmash_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F0;
    if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
        if (cmd_236p_check((PLW *) arg0, temp_s0) == 1) {
            if ((land_pos_ck2((PLW *) arg0, -0x18) == 0) && (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck2((PLW *) arg0) == 1)) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 6;
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                pl_sp_punch((PLW *) arg0, temp_s0);
                return 1;
            }
        }
    }
    return 0;
}

static s32 cmd_gpress_ck(s32 arg0) {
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

static s32 cmd_reppu_ck(s32 arg0) {
    s32 *temp_s0;

    temp_s0 = (s32 *)(arg0 + 0x2C0);
    if (cmd_236p_check((PLW *)arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck((PLW *)arg0) == 1)) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8)M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_00219970(s32 arg0) {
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

s32 em19_special_ck();
s32 em19_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 10:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 3:
    case 4:
        return 1;
    case 0:
    case 1:
    case 2:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return 1;
        }
        break;
    case 6:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return 1;
        }
        break;
    case 7:
    case 9:
        return em_super_ck();
    }
    return 0;
}

void em19_special(PLW *wk) {
    pl19_special(wk);
}

extern void (*pl19_sp_tbl__415[])();
void pl19_special(PLW *wk) {
    pl19_sp_tbl__415[(u16) wk->sp_id]();
}

extern void (*pl19_sp0_tbl__420[2])();
void pl19_sp0();
void pl19_sp0(PLW *wk) {
    pl19_sp0_tbl__420[wk->step]();
}

void pl19_sp00();
void pl19_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

void pl19_sp01();
void pl19_sp01(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        pshl19_set(wk, 0);
    }
    pl_char_move(wk);
}

void pl19_sp1(PLW *wk) {
    pl19_sp0_tbl__438[wk->step]();
}

void pl19_sp10();
void pl19_sp10(PLW *wk) {
    wk->step += 1;
    wk->unk_1B4[1] = 1;
    wk->unk_3C0[0] = 0;
    wk->unk_3C0[1] = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 3);
}

void pl19_sp11();
void pl19_sp11(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 4);
        return;
    }
    pl_char_move(wk);
}

void pl19_sp12(PLW *arg0);
void pl19_sp12(PLW *arg0) {
    u8 *s0;
    s32 var_s1;
    u8 temp_a0;

    s0 = (u8 *)arg0 + 0x3C0;
    var_s1 = 0;
    if (arg0->is_cpu != 0) {
        var_s1 = 1;
    } else {
        s0[0] += 1;
        if (s0[0] == 0x32) {
            s0[1] += 1;
            s0[0] = 0;
            if (s0[1] >= 3) {
                var_s1 = 1;
                s0[1] = 2;
            }
            pl_char_set(arg0, ANIM_KIND_SP, s0[1] + 4);
        }
        temp_a0 = arg0->strength;
        switch (temp_a0) {
        case 0:
            if (!(arg0->lever2 & 0x100)) {
                var_s1 = 1;
            }
            break;
        case 1:
            if (!(arg0->lever2 & 0x200)) {
                var_s1 = 1;
            }
            break;
        case 2:
            if (!(arg0->lever2 & 0x400)) {
                var_s1 = 1;
            }
            break;
        }
    }
    if (var_s1 != 0) {
        arg0->step += 1;
        arg0->strength = s0[1];
        arg0->unk_1B4[1] = 0;
        arg0->atck_flag = 1;
        pl_char_set(arg0, ANIM_KIND_SP, 7);
    }
    pl_char_move(arg0);
}

M2C_UNK pshl19_set(PLW *, M2C_UNK);
void pl19_sp13();
void pl19_sp13(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        pshl19_set(wk, 1);
    }
}

extern void (*pl19_sp2_tbl__486[])();
void pl19_sp2();
void pl19_sp2(PLW *wk) {
    pl19_sp2_tbl__486[wk->step]();
}

void pl19_sp20();
void pl19_sp20(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 8);
}

void pl19_sp21();
void pl19_sp21(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->frm_03 = 0;
        pshl19_set(wk, 2);
    }
    pl_char_move(wk);
}

void pl19_sp22();
void pl19_sp22(PLW *wk) {
    pl_char_move(wk);
    if (wk->link == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xB);
    }
}

extern void (*pl19_sp3_tbl__507[])();
void pl19_sp3();
void pl19_sp3(PLW *wk) {
    pl19_sp3_tbl__507[wk->step]();
}

void pl19_sp30();
void pl19_sp30(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    super_add(wk, 4);
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x8000;
        wk->vel_y = 0x50000;
block_10:
        break;
    case 1:
        wk->vel_x = 0xC000;
        wk->vel_y = 0x70000;
        goto block_10;
    case 2:
        wk->vel_x = 0x10000;
        wk->vel_y = 0x90000;
        goto block_10;
    }
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
}

void pl19_sp31();
void pl19_sp31(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->air_flag = 1;
        pl_rate_dir();
        if (wk->vel_y <= 0) {
            wk->step += 1;
            wk->vel_x = 0x8000;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x11);
        }
    }
    pl_char_move(wk);
}

void pl19_sp32();
void pl19_sp32(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x14);
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

extern void (*pl19_sp4_tbl__534[])();
void pl19_sp4();
void pl19_sp4(PLW *wk) {
    pl19_sp4_tbl__534[wk->step](wk);
    catch_hosei0(wk);
}

void pl19_sp40(PLW *wk);
void pl19_sp40(PLW *wk) {
    u8 temp_v1;
    u8 *p = &wk->unk_3C0[0];

    wk->step += 1;
    super_add(wk, 4);
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x60000;
        *p = 0x1E;
block_10:
        break;
    case 1:
        wk->vel_x = 0x70000;
        *p = 0x2D;
        goto block_10;
    case 2:
        wk->vel_x = 0x80000;
        *p = 0x3C;
        goto block_10;
    }
    wk->acc_x = 0;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x17);
}

void pl19_sp41();
void pl19_sp41(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x18);
        pl_rate_add_x(wk);
        return;
    }
    pl_char_move(wk);
}

void pl19_sp42(PLW *wk);
void pl19_sp42(PLW *wk) {
    u8 *timer = (u8 *)wk + 0x3C0;
    pl_rate_add_x(wk);
    timer[0] = (s8) timer[0] - 1;
    if (((s32) timer[0] <= 0) || ((u8) wk->unk_1DE[2] != 0) || ((u8) wk->unk_19B[0] != 0)) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x19);
    }
    if (wk->hit_flag == 1) {
        ok_catch(wk);
        wk->unk_1B1[1] = 0;
        timer[0] = 0x78;
        wk->air_flag = 1;
        wk->vel_x = 0xA0000;
        wk->vel_y = 0x18000;
        wk->acc_y = -0x3000;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x1A);
        wk->step = 5;
        pl_catch_sd(wk);
    }
    if (wk->hit_flag < 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x1B);
        wk->step = 6;
    }
    pl_char_move(wk);
    if ((wk->vel_y == 0) && (wk->frm_03 == 1)) {
        wk->frm_03 = 0;
    }
}

void pl19_sp45(PLW *wk);
void pl19_sp45(PLW *wk) {
    u8 *timer = (u8 *)wk + 0x3C0;
    PLW *opp = wk->opp;
    s32 var_s1;

    wk->unk_1B1[1] = 0;
    opp->unk_1B1[1] = 0;
    var_s1 = 0;
    if (wk->frm_03 == 0) {
        pl_rate_add(wk);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->vel_y = 0;
        wk->acc_y = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x1D);
        ef_smoke_attack_set(wk, 0x10);
        ef_smoke_dash_set(wk, (u8) wk->dir);
    }
    if (wk->dir == 0) {
        if (((wk->pos_x + 0x180) & 0xFFFF) < 0x71) {
            var_s1 = 1;
            goto block_8;
        }
    } else if (((wk->pos_x + 0x180) & 0xFFFF) >= 0x290) {
        var_s1 = 1;
block_8:;
    }
    if (var_s1 != 0) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        ef_sp_wall_hit_set(wk, -0x70, 0x48);
    }
    timer[0] = (s8) timer[0] - 1;
    if ((s32) timer[0] <= 0) {
        wk->step = 6;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
    }
    pl_char_move(wk);
}

void pl19_sp46();
void pl19_sp46(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        catch_out(wk, wk->strength + 0x19);
        ef_bomb_set(wk, -0x70, 0x50);
        cam_shake_set(3U);
    }
}

extern void (*pl19_sp5_tbl__598[])();
void pl19_sp5();
void pl19_sp5(PLW *wk) {
    pl19_sp5_tbl__598[wk->step]();
}

void pl19_sp50();
void pl19_sp50(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2D);
    if (wk->strength == 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
        return;
    }
    wk->vel_x = 0x54000;
    wk->acc_x = -0x4000;
}

void pl19_sp51();
void pl19_sp51(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2F);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
    }
}

void pl19_sp52();
void pl19_sp52(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x31);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 1;
        pshl19_set(wk, 3);
    }
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
        if (wk->vel_x <= 0) {
            wk->vel_x = 0;
            wk->acc_x = 0;
        }
    }
}

M2C_UNK pl_rate_dir_x();
void pl19_sp53();
void pl19_sp53(PLW *wk) {
    pl_rate_dir_x();
    if (wk->vel_x <= 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
    pl_suki_move(wk);
}

extern void (*pl19_sp6_tbl__638[])();
void pl19_sp6();
void pl19_sp6(PLW *wk) {
    pl19_sp6_tbl__638[wk->step]();
}

void pl19_sp60();
void pl19_sp60(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
}

void pl19_sp61();
void pl19_sp61(PLW *wk) {
    s8 temp_a2;
    s8 temp_v1;

    temp_v1 = wk->frm_03;
    if (temp_v1 == 2) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->vel_x = 0x70000;
        wk->acc_x = 0;
        wk->vel_y = -0x30000;
        wk->acc_y = -0x1000;
        rate_x_dir(wk);
        return;
    }
    if (temp_v1 == 1) {
        wk->frm_03 = 0;
    }
    pl_char_move(wk);
}

void pl19_sp62();
void pl19_sp62(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 1;
        pshl19_set(wk, 4);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x21);
    }
}

extern void (*pl19_sp7_tbl__665[])();
void pl19_sp7();
void pl19_sp7(PLW *wk) {
    pl19_sp7_tbl__665[wk->step](wk);
    catch_hosei0(wk);
}

M2C_UNK combo_calc();
void pl19_sp70(PLW *wk);
void pl19_sp70(PLW *wk) {
    u8 temp_v1;
    u8 *p;

    wk->step += 1;
    p = wk->unk_3C0;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x60000;
        p[0] = 0x1E;
        break;
    case 1:
        wk->vel_x = 0x70000;
        p[0] = 0x2D;
        break;
    case 2:
        wk->vel_x = 0x80000;
        p[0] = 0x3C;
        break;
    }
    wk->acc_x = 0;
    rate_x_dir(wk, p);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x22);
}

void pl19_sp71();
void pl19_sp71(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x30, 0x58);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl19_sp72();
void pl19_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl19_sp73();
void pl19_sp73(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x23);
        pl_rate_add_x(wk);
        wk->wall_edge = 0;
        return;
    }
    pl_char_move(wk);
}

void pl19_sp74(PLW *wk);
void pl19_sp74(PLW *wk) {
    u8 *timer = (u8 *)wk + 0x3C0;
    pl_rate_add_x(wk);
    timer[0] = (s8) timer[0] - 1;
    if (((s32) timer[0] <= 0) || ((u8) wk->unk_1DE[2] != 0) || ((u8) wk->unk_19B[0] != 0)) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x24);
    }
    if (wk->hit_flag == 1) {
        ok_catch(wk);
        wk->unk_1B1[1] = 0;
        timer[0] = 0x78;
        M2C_FIELD(timer, s16 *, 4) = 4;
        wk->air_flag = 1;
        wk->vel_x = 0xA0000;
        wk->acc_x = 0;
        wk->vel_y = 0x18000;
        wk->acc_y = -0x3000;
        rate_x_dir(wk);
        if (wk->strength == 0) {
            wk->step = 0xA;
            pl_char_set(wk, ANIM_KIND_SP, 0x25);
        } else {
            wk->step = 7;
            pl_char_set(wk, ANIM_KIND_SP, 0x26);
        }
        pl_catch_sd(wk);
    }
    if (wk->hit_flag < 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x27);
        wk->step = 6;
    }
    pl_char_move(wk);
}

void pl19_sp77(PLW *arg0);
void pl19_sp77(PLW *arg0) {
    struct { u8 timer; u8 pad[3]; u16 flag; } *temp_s0;
    s32 var_s1;

    temp_s0 = (void *)((u8 *)arg0 + 0x3C0);
    var_s1 = 0;
    if (arg0->frm_03 == 0) {
        pl_rate_add(arg0);
        if (arg0->vel_y == 0) {
            if (temp_s0->flag != 0) {
                temp_s0->flag = 0U;
                land_pos_set(arg0);
                arg0->pos_y += 2;
            } else {
                temp_s0->flag = 1U;
                land_pos_set(arg0);
            }
        }
    }
    if (land_pos_ck((s32) arg0) == 1) {
        arg0->air_flag = 0;
        land_pos_set(arg0);
        arg0->vel_y = 0;
        arg0->acc_y = 0;
        pl_char_set(arg0, ANIM_KIND_SP, 0x28);
        ef_smoke_attack_set(arg0, 8);
        ef_smoke_dash_set(arg0, (u8) arg0->dir);
    }
    if (arg0->dir == 0) {
        if (((arg0->pos_x + 0x180) & 0xFFFF) < 0x71) {
            var_s1 = 1;
            goto block_13;
        }
    } else if (((arg0->pos_x + 0x180) & 0xFFFF) >= 0x290) {
        var_s1 = 1;
block_13:;
    }
    if (var_s1 != 0) {
        arg0->step += 1;
        temp_s0->timer = 0x78;
        arg0->wall_edge = 0;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        arg0->vel_x = -0xA0000;
        arg0->acc_x = 0;
        arg0->vel_y = 0x18000;
        arg0->acc_y = -0x2000;
        rate_x_dir(arg0);
        pl_char_set(arg0, ANIM_KIND_SP, 0x29);
        cam_shake_set(2U);
        ef_sp_wall_hit_set(arg0, -0x70, 0x48);
        ef_bomb_set(arg0, -0x70, 0x50);
    }
    temp_s0->timer = (s8) temp_s0->timer - 1;
    if ((s32) temp_s0->timer <= 0) {
        temp_s0->timer = 0x78;
        arg0->step = 8;
        arg0->wall_edge = 0;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        arg0->vel_x = 0xA0000;
        arg0->acc_x = 0;
        arg0->vel_y = 0x18000;
        arg0->acc_y = -0x2000;
        rate_x_dir(arg0);
        pl_char_set(arg0, ANIM_KIND_SP, 0x29);
    }
    pl_char_move(arg0);
    if ((arg0->vel_y == 0) && (arg0->frm_03 == 1)) {
        arg0->frm_03 = 0;
    }
}

M2C_UNK catch_dm_calc(PLW *, M2C_UNK);
void pl19_sp78();
void pl19_sp78(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x2A);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        if (wk->strength == 2) {
            pshl19_set(wk, 5);
            catch_dm_calc(wk, 0x46);
            return;
        }
        catch_dm_calc(wk, 0x45);
    }
}

void pl19_sp79();
void pl19_sp79(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
        wk->dir = (s8) wk->opp_dir;
        pl_char_set(wk, ANIM_KIND_SP, 0x2B);
        return;
    }
    pl_char_move(wk);
}

void pl19_sp7a(PLW *arg0);
void pl19_sp7a(PLW *arg0) {
    struct { u8 timer; u8 pad[3]; u16 flag; } *temp_s0;
    s32 var_s1;

    temp_s0 = (void *)((u8 *)arg0 + 0x3C0);
    var_s1 = 0;
    if (arg0->frm_03 == 0) {
        pl_rate_add(arg0);
        if (arg0->vel_y == 0) {
            if (temp_s0->flag != 0) {
                temp_s0->flag = 0U;
                land_pos_set(arg0);
                arg0->pos_y += 2;
            } else {
                temp_s0->flag = 1U;
                land_pos_set(arg0);
            }
        }
    }
    if (land_pos_ck((s32) arg0) == 1) {
        arg0->air_flag = 0;
        land_pos_set(arg0);
        arg0->vel_y = 0;
        arg0->acc_y = 0;
        pl_char_set(arg0, ANIM_KIND_SP, 0x28);
        ef_smoke_attack_set(arg0, 8);
        ef_smoke_dash_set(arg0, (u8) arg0->dir);
    }
    if (arg0->dir == 0) {
        if (((arg0->pos_x + 0x180) & 0xFFFF) < 0x71) {
            var_s1 = 1;
            goto block_13;
        }
    } else if (((arg0->pos_x + 0x180) & 0xFFFF) >= 0x290) {
        var_s1 = 1;
block_13:;
    }
    if (var_s1 != 0) {
        arg0->step += 1;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        pl_char_set(arg0, ANIM_KIND_SP, 0x2C);
        cam_shake_set(2U);
        ef_sp_wall_hit_set(arg0, -0x70, 0x48);
        ef_bomb_set(arg0, -0x70, 0x50);
    }
    temp_s0->timer = (s8) temp_s0->timer - 1;
    if ((s32) temp_s0->timer <= 0) {
        arg0->step = 0xB;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        pl_char_set(arg0, ANIM_KIND_SP, 0x2C);
    }
    pl_char_move(arg0);
    if ((arg0->vel_y == 0) && (arg0->frm_03 == 1)) {
        arg0->frm_03 = 0;
    }
}

void pl19_sp7b();
void pl19_sp7b(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        catch_out(wk, wk->strength + 0x1F);
        pshl19_set(wk, 5);
        cam_shake_set(3U);
    }
}

extern void (*pl19_sp8_tbl__796[])();
void pl19_sp8();
void pl19_sp8(PLW *wk) {
    pl19_sp8_tbl__796[wk->step](wk);
    catch_hosei0(wk);
}

void pl19_sp80();
void pl19_sp80(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x35);
}

M2C_UNK pls19_set(PLW *, M2C_UNK);
void pl19_sp81(PLW *wk);
void pl19_sp81(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->opp;
    temp_v1 = &wk->unk_3C0[0];
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->strength == 0) {
            *temp_v1 = 0xA;
            wk->vel_x = 0x70000;
            wk->vel_y = 0;
            wk->acc_x = 0;
            wk->acc_y = 0;
        } else {
            *temp_v1 = 0x1E;
            wk->vel_x = 0xA0000;
            wk->vel_y = 0;
            wk->acc_x = 0;
            wk->acc_y = 0;
        }
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x37);
        if ((temp_s0->air_flag != 0) || (wk->target_dist >= 0x40)) {
            if (wk->dir == 0) {
                wk->pos_x -= 0x3F;
            } else {
                wk->pos_x += 0x3F;
            }
        }
        pls19_set(wk, 5);
        return;
    }
    pl_char_move(wk);
}

void pl19_sp82(PLW *wk);
void pl19_sp82(PLW *wk) {
    s8 temp_v1;
    u8 *p = &wk->unk_3C0[0];

    pl_rate_add_x();
    *p -= 1;
    if (*p == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x3A);
        return;
    }
    temp_v1 = wk->hit_flag;
    if (temp_v1 == 1) {
        ok_catch(wk);
        pl_catch_sd(wk);
        wk->step = 4;
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
    } else if (temp_v1 != 0) {
        wk->step = 3;
        pl_char_set(wk, ANIM_KIND_SP, 0x3A);
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        pls19_set(wk, 6);
    }
}

void pl19_sp84();
void pl19_sp84(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        pls19_set(wk, 4);
    }
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        catch_out(wk, wk->strength + 0x43);
        ef_bomb_set(wk, -0x42, 0x83);
    }
}

extern void (*pl19_sp9_tbl__847[])();
void pl19_sp9();
void pl19_sp9(PLW *wk) {
    pl19_sp9_tbl__847[wk->step]();
}

void pl19_sp90();
void pl19_sp90(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2D);
}

void pl19_sp91();
void pl19_sp91(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x2A, 0x76);
    }
    pl_char_move(wk);
}

void pl19_sp92();
void pl19_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
    if (wk->frm_03 == 3) {
        wk->frm_03 = 2;
    }
}

void pl19_sp93();
void pl19_sp93(PLW *wk) {
    s8 temp_a2;

    if ((s8) wk->frm_flags < 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->vel_x = 0x10000;
        wk->vel_y = 0x60000;
        wk->acc_x = 0;
        wk->acc_y = -0x4000;
        if (wk->strength == 2) {
            wk->vel_y = 0x50000;
        }
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x30);
        return;
    }
    pl_char_move(wk);
}

void pl19_sp94();
void pl19_sp94(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->air_flag = 1;
        pl_rate_add();
        if (wk->vel_y <= 0) {
            if (wk->strength == 2) {
                wk->step = 7;
                pl_char_set(wk, ANIM_KIND_SP, 0x35);
                wk->vel_x = 0x38000;
                wk->vel_y = 0x48000;
                wk->acc_x = 0;
                wk->acc_y = -0x4000;
            } else {
                wk->step += 1;
                wk->vel_x = 0x10000;
                wk->acc_x = 0;
                pl_char_set(wk, ANIM_KIND_SP, 0x33);
            }
            rate_x_dir(wk);
        }
    }
    pl_char_move(wk);
}

void pl19_sp95();
void pl19_sp95(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x34);
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

void pl19_sp97();
void pl19_sp97(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y <= 0) {
        wk->step = 5;
        wk->vel_x = 0x10000;
        wk->acc_x = 0;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

extern void (*pl19_spa_tbl__902[2])();
void pl19_spa();
void pl19_spa(PLW *wk) {
    pl19_spa_tbl__902[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl19_spa0();
void pl19_spa0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x36);
}

extern void (*pl19_spb_tbl__911[])();
void pl19_spb();
void pl19_spb(PLW *wk) {
    pl19_spb_tbl__911[wk->step]();
}

void pl19_spb0();
void pl19_spb0(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0xC000;
    wk->vel_y = 0x70000;
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    pl_char_set(wk, ANIM_KIND_SP, 0x39);
}

void pl19_spb1();
void pl19_spb1(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->air_flag = 1;
        pl_rate_dir();
        if (wk->vel_y <= 0) {
            wk->step += 1;
            wk->vel_x = 0x8000;
            pl_char_set(wk, ANIM_KIND_SP, 0x3A);
        }
    }
    pl_char_move(wk);
}

void pl19_spb2();
void pl19_spb2(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x3B);
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

extern void (*pl19_jnage_tbl__939[2])();
extern void (*pl19_nage_tbl__938[])();
void pl19_nage();
void pl19_nage(PLW *wk) {
    if (wk->unk_1DA[2] != 2) {
        pl19_nage_tbl__938[wk->step]();
        catch_hosei0(wk);
        return;
    }
    pl19_jnage_tbl__939[wk->step]();
    catch_hosei0(wk);
}

void pl19_nage0();
void pl19_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x37);
        return;
    }
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x38);
}

M2C_UNK pl_bone_sd(PLW *);
void pl19_nage1();
void pl19_nage1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        pl_tight_sd(temp_s0);
        pl_bone_sd(temp_s0);
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x41);
            return;
        }
        catch_out(wk, 0x42);
        return;
    }
    pl_char_move(wk);
}

void pl19_nage2();
void pl19_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] != 0) {
            wk->dir = (wk->dir + 1) & 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl19_jnage0();
void pl19_jnage0(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 4);
    }
    pl_char_move(wk);
}

void pl19_jnage1();
void pl19_jnage1(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}
