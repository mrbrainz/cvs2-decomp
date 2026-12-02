#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl1d_special();
void pl1d_win0();
void pl1d_spb0();
extern void (*pl1d_sp0_tbl__397[])();
void pl1d_sp0();
void pl1d_sliding1();
s32 pl_suki_move();
void pl1d_sp_exit();
s32 efct1d_set();
void pl1d_init();
void em1d_special();

void pl1d_init(PLW *wk) {
    efct1d_set();
}

extern void (*pl1d_win_tbl__42[])();
void pl1d_win();
void pl1d_win(PLW *wk) {
    pl1d_win_tbl__42[wk->step]();
}

void pl1d_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl1d_win1();
void pl1d_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

M2C_UNK pls1d_set(PLW *, M2C_UNK);
extern u8 win_chr_tbl__57_0038FAE0[];
void pl1d_win2();
void pl1d_win2(PLW *wk) {
    u8 temp_a0;

    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038FAE0 + wk->win_pose) + 0x2C);
    temp_a0 = *((u8 *)win_chr_tbl__57_0038FAE0 + wk->win_pose);
    if ((temp_a0 == 1) || (temp_a0 == 3) || (temp_a0 == 5)) {
        pls1d_set(wk, 0);
    }
}

void pl1d_win3();
void pl1d_win3(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        temp_v1 = wk->win_pose;
        switch (temp_v1) {
        case 0:
        case 2:
        case 4:
            wk->wait_timer = 0x60;
block_5:
            break;
        case 1:
        case 3:
        case 5:
            wk->wait_timer = 0x46;
            goto block_5;
        }
    }
}

void pl1d_win4();
void pl1d_win4(PLW *wk) {
    struct { s8 p[0x1fc]; s16 v; } *fa_wk_1FC;
    s16 temp_v0;

    fa_wk_1FC = (void *)wk;
    temp_v0 = fa_wk_1FC->v;
    if (temp_v0 == 0) {
        score_wait_wait(wk);
    } else {
        fa_wk_1FC->v = (s16) (temp_v0 - 1);
    }
    pl_char_move(wk);
}

extern void (*pl1d_appear_tbl__88[2])();
void pl1d_appear();
void pl1d_appear(PLW *wk) {
    pl1d_appear_tbl__88[wk->step]();
}

void pl1d_appear0();
void pl1d_appear0(PLW *wk) {
    PLW *temp_a1;
    s8 temp_v1;

    temp_a1 = wk->opp;
    wk->step += 1;
    temp_v1 = temp_a1->char_id;
    if ((temp_v1 == 9) || (temp_v1 == 0x22)) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        return;
    }
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
    pls1d_set(wk, 1);
}

void pl1d_appear1();
void pl1d_appear1(PLW *wk) {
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

extern void (*pl1d_nk_tbl__113[2])();
extern void (*pl1d_np_tbl__112[2])();
extern void (*pl1d_sk_tbl__115[])();
extern void (*pl1d_sp_tbl__114[2])();
void pl1d_atck();
void pl1d_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl1d_np_tbl__112[wk->step]();
            return;
        }
        pl1d_nk_tbl__113[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl1d_sp_tbl__114[wk->step]();
        return;
    }
    pl1d_sk_tbl__115[wk->step]();
}

void pl1d_nml_p00();
void pl1d_nml_p00(void *arg0, s32 arg1) {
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

void pl1d_nml_k00();
void pl1d_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
            var_a1 = 8;
        } else {
            var_a1 = 9;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl1d_sit_p00();
void pl1d_sit_p00(PLW *wk) {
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

void pl1d_sit_k00();
void pl1d_sit_k00(PLW *wk) {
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
            wk->step = 2;
            pl_atck_nml((s32) wk, 0x1E);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

void pl1d_sliding0();
void pl1d_sliding0(PLW *wk) {

    wk->step += 1;
    if (wk->dir == 0) {
        wk->vel_x = -0xC0000;
        wk->acc_x = 0x10000;
    } else {
        wk->vel_x = 0xC0000;
        wk->acc_x = -0x10000;
    }
    ef_smoke_dash_set(wk, (u8) wk->dir);
    pl_char_move(wk);
}

void pl1d_sliding1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl1d_sliding2();
void pl1d_sliding2(PLW *wk) {
    pl_rate_add_x();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

M2C_UNK pl_to_sit();
void pl1d_sliding3();
void pl1d_sliding3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

void pl1d_jatck_set(PLW *wk);
void pl1d_jatck_set(PLW *wk) {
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

s32 cmd_gc1d_ck();
static s32 com_sp_dance_ck(s32 arg0);
static s32 com_sp_flash_ck(PLW *arg0);
static s32 com_sp_mousyuu_ck(s32 arg0);
s32 com_sp_provoke_ck_00227FF0(s32);
static s32 com_sp_rose_ck(s32 arg0);
static s32 com_sp_strike_ck(PLW *arg0);
static s32 com_sp_tr_kick_ck(s32 arg0);
static s32 com_sp_trap_ck(s32 arg0);
static s32 com_sp_wstrike_ck(s32 arg0);
void pl1d_special_ck();
void pl1d_special_ck(s32 arg0) {
    if ((com_sp_flash_ck((PLW *) arg0) == 0) && (com_sp_dance_ck(arg0) == 0) && (com_sp_wstrike_ck(arg0) == 0) && (com_sp_tr_kick_ck(arg0) == 0) && (com_sp_rose_ck(arg0) == 0) && (com_sp_trap_ck(arg0) == 0) && (com_sp_mousyuu_ck(arg0) == 0) && (com_sp_strike_ck((PLW *) arg0) == 0) && (com_sp_provoke_ck_00227FF0(arg0) == 0)) {
        cmd_gc1d_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc1d_ck(s32 arg0) {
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

static s32 com_sp_wstrike_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2E8;
    if (cmd_236236k_check(arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 com_sp_dance_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x300;
    if (cmd_2363214k_check(arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_tr_kick_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x2C8;
    if (cmd_63214k_check((PLW *)arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *)arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_rose_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F0;
    if (cmd_623k_check((PLW *) arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_flash_ck(PLW *arg0) {
    s32 temp_s0;

    temp_s0 = (s32) ((u8 *) arg0 + 0x2F8);
    if (cmd_214214k_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_KIN_SILENT_FLASH;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_kick((s32) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_trap_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (cmd_421k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 com_sp_strike_ck(PLW *arg0) {
    if ((cmd_236k_check(arg0, (void *) ((u8 *) arg0 + 0x2C0)) == 1) &&
        (arg0->shell_cnt == 0) &&
        (pl_sp_ok_ck(arg0) == 1)) {
        pl_special_set(arg0);
        arg0->sp_id = SP_KIN_VENOM_STRIKE;
        M2C_FIELD(arg0, u8 *, 0xA4) = (u8) arg0->opp_dir;
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick(arg0, (void *) ((u8 *) arg0 + 0x2C0));
        return 1;
    }
    return 0;
}

static s32 com_sp_mousyuu_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_214p_check((PLW *)arg0, temp_s0) == 1 &&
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
s32 com_sp_provoke_ck_00227FF0(s32 arg0) {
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

s32 em1d_special_ck();
s32 em1d_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 10:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 1:
    case 3:
    case 4:
    case 6:
        return 1;
    case 0:
    case 5:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return 1;
        }
        break;
    case 7:
    case 8:
        return em_super_ck();
    }
    return 0;
}

void em1d_special(PLW *wk) {
    pl1d_special(wk);
}

extern void (*pl1d_sp_tbl__392[])();
void pl1d_special(PLW *wk) {
    pl1d_sp_tbl__392[(u16) wk->sp_id]();
}

void pl1d_sp0(PLW *wk) {
    pl1d_sp0_tbl__397[wk->step]();
}

void pl1d_sp00();
void pl1d_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

M2C_UNK pshl1d_set(PLW *, M2C_UNK);
void pl1d_sp01(PLW *wk);
void pl1d_sp01(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl1d_set(wk, 0);
    }
    pl_char_move(wk);
}

void pl1d_sp02(PLW *wk);
void pl1d_sp02(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_gr_set(wk, 0, 0);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
    pl_char_move(wk);
}

extern void (*pl1d_sp1_tbl__420[])();
void pl1d_sp1();
void pl1d_sp1(PLW *wk) {
    pl1d_sp1_tbl__420[wk->step]();
}

void pl1d_sp10();
void pl1d_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
}

void pl1d_sp11();
void pl1d_sp11(PLW *wk) {
    u8 temp_v1;

    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x28000;
            wk->acc_x = 0x200;
block_11:
            break;
        case 1:
            wk->vel_x = 0x36000;
            wk->acc_x = 0x220;
            goto block_11;
        case 2:
            wk->vel_x = 0x44000;
            wk->acc_x = 0x240;
            goto block_11;
        }
        rate_x_dir(wk);
        wk->vel_y = 0x48000;
        wk->acc_y = -0x4000;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
        wk->air_flag = 1;
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl1d_sp12();
void pl1d_sp12(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->vel_y = 0;
        wk->acc_y = -0x28000;
    }
    pl_char_move(wk);
    pl_rate_add(wk);
}

void pl1d_sp13();
void pl1d_sp13(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck2(wk, -0x18) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        CpSnd_cm_vo_Req(wk, 0x40);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
    }
    pl_char_move(wk);
}

void pl1d_sp14();
void pl1d_sp14(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
    }
    pl_char_move(wk);
}

extern void (*pl1d_sp2_tbl__457[])();
void pl1d_sp2();
void pl1d_sp2(PLW *wk) {
    pl1d_sp2_tbl__457[wk->step]();
}

void pl1d_sp20(PLW *wk);
void pl1d_sp20(PLW *wk) {
    s32 temp_s0;

    wk->step += 1;
    temp_s0 = (wk->strength == 0) ? 0xF : 0x10;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, temp_s0);
}

void pl1d_sp21(PLW *wk);
void pl1d_sp21(PLW *wk) {
    s32 var_s0;

    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->strength == 0) {
            var_s0 = 0x11;
            wk->vel_x = 0x24000;
            wk->acc_x = 0;
            wk->vel_y = 0x78000;
        } else {
            var_s0 = 0x12;
            wk->vel_x = 0x3A000;
            wk->acc_x = 0;
            wk->vel_y = 0x80000;
        }
        rate_x_dir(wk);
        wk->acc_y = -0x5800;
        pl_char_set(wk, ANIM_KIND_SP, var_s0);
        wk->air_flag = 1;
        CpSnd_pl_vo_Req(wk, 0x1F);
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl1d_sp22(PLW *wk);
void pl1d_sp22(PLW *wk) {
    s32 var_a2;

    pl_rate_add();
    if ((s8) wk->frm_flags < 0) {
        if (wk->hit_flag == 1) {
            wk->step = 5;
            wk->hit_flag = 0;
            wk->vel_x = 0x20000;
            rate_x_dir(wk);
            pl_char_set(wk, ANIM_KIND_SP, (wk->strength == 0) ? 0x13 : 0x14);
            CpSnd_cm_vo_Req(wk, 0x25);
        }
    } else {
        pl_char_move(wk);
    }
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->vel_y = -0x10000;
        if ((s8) wk->frm_flags >= 0) {
            if (wk->strength < 1U) {
                var_a2 = 0x15;
            } else {
                var_a2 = 0x16;
            }
            pl_char_set(wk, ANIM_KIND_SP, var_a2);
        }
    }
}

void pl1d_sp23(PLW *wk);
void pl1d_sp23(PLW *wk) {
    pl_rate_add();
    if (wk->hit_flag == 1) {
        wk->hit_flag = 0;
        wk->vel_x = 0x4000;
        rate_x_dir(wk);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        CpSnd_cm_vo_Req(wk, 0x40);
        ef_gr_set(wk, 0, 0);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_char_set(wk, ANIM_KIND_SP, (wk->strength == 0) ? 0x15 : 0x16);
    }
    pl_char_move(wk);
}

void pl1d_sp25(PLW *wk);
void pl1d_sp25(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y < 0) {
        wk->step = 3;
        wk->vel_y = -0x10000;
        pl_char_set(wk, ANIM_KIND_SP, (wk->strength == 0) ? 0x15 : 0x16);
    }
    pl_char_move(wk);
}

extern void (*pl1d_sp3_tbl__521[])();
void pl1d_sp3();
void pl1d_sp3(PLW *wk) {
    pl1d_sp3_tbl__521[wk->step]();
}

void pl1d_sp30(PLW *wk);
void pl1d_sp30(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = (wk->dir != 0) ? 0x40000 : -0x40000;
        wk->acc_x = 0;
block_7:;
        break;
    case 1:
        wk->vel_x = (wk->dir != 0) ? 0x50000 : -0x50000;
        wk->acc_x = 0;
        goto block_7;
    case 2:
        wk->vel_x = (wk->dir != 0) ? 0x60000 : -0x60000;
        wk->acc_x = 0;
        goto block_7;
    }
    wk->unk_240[5] = 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
}

void pl1d_sp31();
void pl1d_sp31(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
}

extern void (*pl1d_sp4_tbl__551[])();
void pl1d_sp4();
void pl1d_sp4(PLW *wk) {
    pl1d_sp4_tbl__551[wk->step]();
}

void pl1d_sp40(PLW *wk);
void pl1d_sp40(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = (wk->dir != 0) ? 0 : 0;
        break;
    case 1:
        wk->vel_x = (wk->dir != 0) ? 0x24000 : -0x24000;
block_7:
        break;
    case 2:
        wk->vel_x = (wk->dir != 0) ? 0x48000 : -0x48000;
        goto block_7;
    }
    wk->acc_x = 0;
    wk->unk_240[5] = 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
}

void pl1d_sp41(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_gr_set(wk, 0, 0);
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    if (wk->hit_flag == 1) {
        wk->step += 1;
        ok_catch(wk);
        catch_hosei0(wk);
        temp_s1->air_flag = 0;
        temp_s1->down_flag = 0;
        temp_s1->crouch = 0;
        wk->invuln_flag = 1;
        wk->unk_1EE[8] = 1;
    }
    pl_suki_move(wk);
}

void pl1d_sp42(PLW *wk);
void pl1d_sp42(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_gr_set(wk, 0, 0);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        catch_out(wk, 0x58);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
    }
    pl_char_move(wk);
}

extern void (*pl1d_sp5_tbl__591[])();
void pl1d_sp5();
void pl1d_sp5(PLW *wk) {
    pl1d_sp5_tbl__591[wk->step]();
}

void pl1d_sp50();
void pl1d_sp50(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
}

void pl1d_sp51(PLW *wk);
void pl1d_sp51(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl1d_set(wk, 1);
    }
    pl_char_move(wk);
}

void pl1d_sp52(PLW *wk);
void pl1d_sp52(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        wk->step += 1;
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

void pl1d_sp53(PLW *wk);
void pl1d_sp53(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl1d_set(wk, 2);
    }
    pl_char_move(wk);
}

extern void (*pl1d_sp6_tbl__618[])();
void pl1d_sp6();
void pl1d_sp6(PLW *wk) {
    pl1d_sp6_tbl__618[wk->step]();
}

void pl1d_sp60();
void pl1d_sp60(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
}

void pl1d_sp61();
void pl1d_sp61(PLW *wk) {
    u8 temp_v1;

    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x30000;
            wk->acc_x = 0;
            wk->vel_y = 0xB0000;
            wk->acc_y = -0x8000;
block_11:;
            break;
        case 1:
            wk->vel_x = 0x30000;
            wk->acc_x = 0;
            wk->vel_y = 0xB8000;
            wk->acc_y = -0x8000;
            goto block_11;
        case 2:
            wk->vel_x = 0x30000;
            wk->acc_x = 0;
            wk->vel_y = 0xC0000;
            wk->acc_y = -0x8000;
            goto block_11;
        }
        rate_x_dir(wk);
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl1d_sp62(PLW *wk);
void pl1d_sp62(PLW *wk) {
    s32 var_v0;
    u8 temp_v1;

    pl_rate_add();
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->hit_flag = 0;
        temp_v1 = wk->strength;
        switch (temp_v1) {
        case 0:
            wk->vel_x = 0x30000;
block_10:
            break;
        case 1:
            wk->vel_x = 0x48000;
            goto block_10;
        case 2:
            wk->vel_x = 0x60000;
            goto block_10;
        }
        wk->acc_x = 0;
        wk->vel_y = -0x50000;
        wk->acc_y = -0x4700;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1B);
        return;
    }
    pl_char_move(wk);
}

void pl1d_sp63();
void pl1d_sp63(PLW *wk) {
    if (wk->hit_flag != 0) {
        wk->step = 5;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->frm_03 = 0;
        return;
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
        ef_gr_set(wk, 0, 0);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_rate_add(wk);
}

void pl1d_sp65();
void pl1d_sp65(PLW *wk) {
    s8 temp_v0;

    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = -0x32000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x6000;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
        rate_x_dir(wk);
        pl_rate_add_y(wk);
        return;
    }
    temp_v0 = wk->hit_flag;
    if ((temp_v0 < 0) || (temp_v0 == 0)) {
        wk->step += 1;
        wk->vel_x = -0x12000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x6000;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
        rate_x_dir(wk);
        pl_rate_add_y(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1d_sp66();
void pl1d_sp66(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl1d_sp7_tbl__677[])();
void pl1d_sp7();
void pl1d_sp7(PLW *wk) {
    pl1d_sp7_tbl__677[wk->step]();
}

M2C_UNK combo_calc();
void pl1d_sp70(PLW *wk);
void pl1d_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    wk->vel_x = (wk->dir != 0) ? -0x34000 : 0x34000;
    wk->acc_x = 0;
    wk->hit_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
    wk->air_flag = 1;
}

void pl1d_sp71();
void pl1d_sp71(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x17, 0x4D);
    }
    pl_char_move(wk);
}

extern u8 pl1d_sp72_spy__695[];
void pl1d_sp72(PLW *wk);
void pl1d_sp72(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        CpSnd_cm_vo_Req(wk, 0x40);
    }
    if (wk->frm_02 == 1) {
        wk->frm_02 = 0;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
    wk->vel_x += wk->acc_x;
    if ((s8) wk->frm_flags < 0) {
        if (wk->hit_flag != 1) {
            wk->step = 5;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x27);
            return;
        }
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_y = *(s32 *)(pl1d_sp72_spy__695 + (wk->strength * 8));
        wk->acc_y = ((s32 *)&pl1d_sp72_spy__695[4])[wk->strength * 2];
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2A);
        return;
    }
    pl_char_move(wk);
}

void pl1d_sp73();
void pl1d_sp73(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pls1d_set(wk, 2);
        ef_jmp_set(wk);
        CpSnd_cm_vo_Req(wk, 0x54);
    }
    pl_char_move(wk);
}

void pl1d_sp74(PLW *wk);
void pl1d_sp74(PLW *wk) {
    pl_rate_add_y();
    if (wk->frm_02 == 1) {
        wk->frm_02 = 0;
        wk->pos_x += (s16) ((wk->dir != 0) ? 0xC0000 : -0xC0000);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        ef_gr_set(wk, 0, 0);
        CpSnd_cm_vo_Req(wk, 0x40);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl1d_sp8_tbl__727[])();
void pl1d_sp8();
void pl1d_sp8(PLW *wk) {
    pl1d_sp8_tbl__727[wk->step]();
}

M2C_UNK combo_calc();
void pl1d_sp80();
void pl1d_sp80(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x2D);
}

void pl1d_sp81();
void pl1d_sp81(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->frm_02 = 0;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x17, 0x4D);
    }
    pl_char_move(wk);
}

void pl1d_sp82(PLW *wk);
void pl1d_sp82(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->frm_02 = 0;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->hit_flag = 0;
        wk->vel_x = (wk->dir != 0) ? -0x60000 : 0x60000;
        wk->acc_x = 0;
    }
    pl_char_move(wk);
}

typedef struct { s32 v[6]; } Tbl6;
extern Tbl6 anon_751;
void pl1d_sp83(PLW *wk);
void pl1d_sp83(PLW *wk) {
    Tbl6 t;
    s32 var_v0;

    t = anon_751;
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_gr_set(wk, 0, 0);
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->air_flag = 1;
        if (wk->dir != 0) {
            var_v0 = t.v[wk->strength * 2];
        } else {
            var_v0 = -t.v[wk->strength * 2];
        }
        wk->vel_x = var_v0;
        wk->vel_y = 0x49249;
        wk->acc_y = -0x5397;
        CpSnd_pl_vo_Req(wk, 0xA);
        ef_jmp_set(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1d_sp84(PLW *wk);
void pl1d_sp84(PLW *wk) {
    PLW *temp_s1;

    if (wk->frm_03 != 0) {
        pl_rate_add();
    }
    if (wk->hit_flag == 1) {
        temp_s1 = wk->opp;
        wk->step += 1;
        ok_catch(wk);
        temp_s1->air_flag = 0;
        temp_s1->down_flag = 0;
        temp_s1->crouch = 0;
        land_pos_set(temp_s1);
        wk->invuln_flag = 1;
        wk->timer = 0;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x2E);
        ef_gr_set(wk, 0, 0);
        catch_hosei0(wk);
        catch_out(wk, 0x6C);
        return;
    }
    if (land_pos_ck((s32) wk) == 1 || (wk->dir == 0 && (u8) wk->unk_1DE[2] == 1) || (wk->dir == 1 && (u8) wk->unk_1DE[2] == 2)) {
        wk->step = 8;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2F);
        ef_gr_set(wk, 0, 0);
    } else {
        pl_char_move(wk);
    }
}

extern s32 dancing_tbl_003CF870[][10];
void pl1d_sp85(PLW *wk);
void pl1d_sp85(PLW *wk) {
    s32 v;
    u8 t;

    if ((s8) wk->frm_flags < 0) {
        v = dancing_tbl_003CF870[wk->strength][wk->timer];
        if (v == 0x3D) {
            wk->step += 1;
            wk->vel_x = (wk->dir != 0) ? 0x38000 : -0x38000;
            wk->acc_x = (wk->dir != 0) ? -0x240 : 0x240;
            wk->vel_y = 0x48000;
            wk->acc_y = -0x4000;
            wk->air_flag = 1;
            ef_jmp_set(wk);
            wk->timer += 1;
            t = wk->strength;
            if (t != 0) {
                pl_char_set(wk, ANIM_KIND_SP, (t & 0xFF) + 0x48);
            } else {
                pl_char_set(wk, ANIM_KIND_SP, v);
            }
        } else {
            wk->timer += 1;
            pl_char_set(wk, ANIM_KIND_SP, v);
        }
    }
    pl_char_move(wk);
}

void pl1d_sp86();
void pl1d_sp86(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->vel_y = 0;
        wk->acc_y = -0x28000;
    }
    pl_char_move(wk);
    pl_rate_add(wk);
}

void pl1d_sp87();
void pl1d_sp87(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck2(wk, 0x18) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        CpSnd_cm_vo_Req(wk, 0x40);
        ef_gr_set(wk, 0, 0);
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x32);
    }
    pl_char_move(wk);
}

extern void (*pl1d_sp9_tbl__818[])();
void pl1d_sp9();
void pl1d_sp9(PLW *wk) {
    pl1d_sp9_tbl__818[wk->step]();
}

void pl1d_sp90();
void pl1d_sp90(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x32);
}

void pl1d_sp91();
void pl1d_sp91(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x13, 0x2B);
    }
    pl_char_move(wk);
}

M2C_UNK shl_super_time_set();
void pl1d_sp92();
void pl1d_sp92(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set();
    }
    pl_char_move(wk);
}

void pl1d_sp93(PLW *wk);
void pl1d_sp93(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl1d_set(wk, 3);
    }
    pl_char_move(wk);
}

void pl1d_sp94(PLW *wk);
void pl1d_sp94(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        wk->step += 1;
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

void pl1d_sp95(PLW *wk);
void pl1d_sp95(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl1d_set(wk, 4);
    }
    pl_char_move(wk);
}

extern void (*pl1d_spa_tbl__857[2])();
void pl1d_spa();
void pl1d_spa(PLW *wk) {
    pl1d_spa_tbl__857[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl1d_spa0();
void pl1d_spa0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x4B);
}

extern void (*pl1d_spb_tbl__866[])();
void pl1d_spb();
void pl1d_spb(PLW *wk) {
    pl1d_spb_tbl__866[wk->step]();
}

void pl1d_spb0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x4E);
}

void pl1d_spb1();
void pl1d_spb1(PLW *wk) {
    s8 temp_a1;

    if ((s8) wk->frm_flags < 0) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->hit_flag = 0;
        wk->vel_x = 0x24000;
        wk->acc_x = 0;
        wk->vel_y = 0x78000;
        rate_x_dir(wk);
        wk->acc_y = -0x5800;
        pl_char_set(wk, ANIM_KIND_SP, 0x4F);
        wk->air_flag = 1;
        CpSnd_pl_vo_Req(wk, 0x1F);
        ef_jmp_set(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1d_spb2();
void pl1d_spb2(PLW *wk) {
    pl_rate_add();
    if ((s8) wk->frm_flags < 0) {
        if (wk->hit_flag == 1) {
            wk->step = 5;
            wk->hit_flag = 0;
            wk->vel_x = 0x20000;
            rate_x_dir(wk);
            pl_char_set(wk, ANIM_KIND_SP, 0x50);
            CpSnd_cm_vo_Req(wk, 0x25);
        }
    } else {
        pl_char_move(wk);
    }
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->vel_y = -0x10000;
        if ((s8) wk->frm_flags >= 0) {
            pl_char_set(wk, ANIM_KIND_SP, 0x51);
        }
    }
}

void pl1d_spb3();
void pl1d_spb3(PLW *wk) {
    pl_rate_add();
    if (wk->hit_flag == 1) {
        wk->hit_flag = 0;
        wk->vel_x = 0x4000;
        rate_x_dir(wk);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        CpSnd_cm_vo_Req(wk, 0x40);
        ef_gr_set(wk, 0, 0);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x51);
    }
    pl_char_move(wk);
}

void pl1d_spb5();
void pl1d_spb5(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y < 0) {
        wk->step = 3;
        wk->vel_y = -0x10000;
        pl_char_set(wk, ANIM_KIND_SP, 0x51);
    }
    pl_char_move(wk);
}

extern void (*pl1d_jnage_tbl__917[2])();
extern void (*pl1d_nage_tbl__916[])();
void pl1d_nage();
void pl1d_nage(PLW *wk) {
    if ((u8) wk->unk_1F8[0] != 0) {
        if (wk->unk_1DA[2] == 0) {
            pl1d_jnage_tbl__917[wk->step](wk);
        }
        catch_hosei0(wk);
        return;
    }
    pl1d_nage_tbl__916[wk->step](wk);
    catch_hosei0(wk);
}

void pl1d_nage0();
void pl1d_nage0(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x4C);
        return;
    }
    wk->step = 2;
    wk->dir ^= 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x4D);
}

void pl1d_nage1(PLW *wk);
void pl1d_nage1(PLW *wk) {
    PLW *temp_s1;
    s8 temp_v1;
    s8 temp_a0_2;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 != 0) {
        s32 temp_a0 = ((s32) temp_v1 << 0x18) >> 0x18;
        if (temp_a0 < 0) {
            catch_out(wk, 0x44);
        } else if (temp_a0 == 3) {
            temp_s1->invuln_flag = 1;
        } else {
            ef_phit_set(wk, -0x2D, 0x51);
            if (wk->frm_03 == 1) {
                catch_dm_calc(wk, 0x6D);
            }
        }
        wk->frm_03 = 0;
    }
    temp_a0_2 = wk->frm_02;
    if (temp_a0_2 != 0) {
        s32 var_v1;
        if (wk->dir != 0) {
            var_v1 = ((s32) temp_a0_2 << 0x18) >> 0x18;
        } else {
            var_v1 = -(((s32) temp_a0_2 << 0x18) >> 0x18);
        }
        wk->pos_x += var_v1;
        wk->frm_02 = 0;
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl1d_nage2(PLW *wk);
void pl1d_nage2(PLW *wk) {
    s32 var_v1;
    s8 temp_a0;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x48);
    }
    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir != 0) {
            var_v1 = -(s8) temp_a0;
        } else {
            var_v1 = (s8) temp_a0;
        }
        wk->pos_x += (s16) var_v1;
        if (wk->frm_02 == 0x18) {
            ef_gr_set(wk, 0, 0);
        }
        wk->frm_02 = 0;
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl1d_jnage0();
void pl1d_jnage0(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 4);
    }
    pl_char_move(wk);
}

void pl1d_jnage1();
void pl1d_jnage1(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_to_normal(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

void pl1d_sp_exit(PLW *wk) {
    pl_suki_move();
}
