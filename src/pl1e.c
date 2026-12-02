#include "common.h"
#include "plw.h"
void pl1e_win0();
void pl1e_spc0();
void pl1e_sp24();
#include "m2c.h"
void pl1e_special();
extern void (*nage_ruten_tbl__1018[])();
void nage_ruten();
void pl1e_win3();
void em1e_special();

extern void (*pl1e_win_tbl__38[])();
void pl1e_win();
void pl1e_win(PLW *wk) {
    pl1e_win_tbl__38[wk->step]();
}

void pl1e_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl1e_win1();
void pl1e_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
}

M2C_UNK pls1e_set(PLW *, M2C_UNK);
M2C_UNK pls1e_set(PLW *, M2C_UNK);
extern s16 scroll_work[16];
extern u8 win_chr_tbl__53[4];
void pl1e_win2(PLW *wk);
void pl1e_win2(PLW *wk) {
    s8 var_a1;
    u8 var_v0;
    PLW *opp = wk->opp;

    wk->step += 1;
    var_a1 = Sys->unk_03B[0xD9];
    if ((var_a1 == 0) && (Sys->unk_03B[0xB] != 1)) {
        if (Sys->unk_03B[0x13] == 1) {
            if (wk->unk_518[0x24] == Sys->unk_126[4]) {
                var_a1 = 1;
                goto block_6;
            }
        } else if (opp->unk_518[0x16] == wk->unk_3D7[7]) {
            var_a1 = 1;
block_6:;
        }
    }
    if ((wk->unk_550[4] == 1) && ((s8) var_a1 != 0)) {
        var_v0 = 3;
        wk->win_pose = var_v0;
        goto block_12;
    }
    if (wk->win_pose == 3) {
        var_v0 = 1;
        wk->win_pose = var_v0;
block_12:;
    }
    if ((wk->win_pose == 0) && ((s8) wk->unk_3C9 == 0)) {
        wk->win_pose = 1;
    }
    pl_char_set(wk, ANIM_KIND_SYS, win_chr_tbl__53[wk->win_pose] + 0x2C);
    if (wk->win_pose == 0) {
        wk->unk_3C0[0] = 6;
    }
    if (wk->win_pose == 3) {
        wk->step += 1;
        wk->dir = 0;
        if (wk->pos_x > scroll_work[3]) {
            wk->dir ^= 1;
        }
        wk->unk_3C0[0] = 0xA;
        wk->unk_3D7[6] = 0;
        M2C_FIELD(wk, s32 *, 0x3D8) = pls1e_set(wk, 5);
    }
}

void pl1e_win3(PLW *wk) {
    score_wait_wait(wk);
}

void pl1e_win4();
void pl1e_win4(PLW *wk) {
    if (wk->unk_3D7[6] == 0) {
        wk->frm_time = 1;
        return;
    }
    score_wait_wait(wk);
}

void pl1e_init();
void pl1e_init(PLW *wk) {
    PLW *temp_s1;
    s8 temp_a0;

    temp_s1 = wk->opp;
    wk->unk_196[0] = 1;
    pet1e_set();
    efct1e_set(wk);
    M2C_FIELD(wk, s32 *, 0x3D4) = 0;
    wk->unk_3D7[7] = temp_s1->unk_518[0x16];
    temp_a0 = temp_s1->char_id;
    if (((temp_a0 == 0x2D) || (temp_a0 == 0x2E)) && (temp_s1->is_cpu != 0)) {
        wk->unk_550[4] = 0;
    }
    if (Sys->unk_03B[0xB] == 1) {
        wk->unk_550[4] = 0;
    }
}

extern void (*pl1e_appear_tbl__108[])();
void pl1e_appear();
void pl1e_appear(PLW *wk) {
    pl1e_appear_tbl__108[wk->step]();
}

void pl1e_app_mov00();
void pl1e_app_int();
void pl1e_app_int(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    if (Rnd() & 1) {
        wk->step += 1;
        wk->unk_3C0[0] = 7;
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        pl1e_app_mov00(wk);
        wk->unk_550[4] = 0;
        return;
    }
    wk->step += 2;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
    pls1e_set(wk, 4);
    wk->unk_550[4] = 1;
}

void pl1e_app_mov00();
void pl1e_app_mov00(PLW *wk) {
    wk->unk_3C0[0] = 7;
    if (Sys->unk_13F[3] == 0) {
        pl_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            pl_to_normal(wk);
        }
    }
}

void pl1e_app_mov10();
void pl1e_app_mov10(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pl_char_move(wk);
        if (wk->frm_03 == 1) {
            wk->frm_03 = 0;
        }
        if ((s8) wk->frm_flags < 0) {
            pl_to_normal(wk);
        }
    }
}

extern void (*pl1e_nk_tbl__141[])();
extern void (*pl1e_np_tbl__140[2])();
extern void (*pl1e_sk_tbl__143[2])();
extern void (*pl1e_sp_tbl__142[])();
void pl1e_atck();
void pl1e_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl1e_np_tbl__140[wk->step]();
            return;
        }
        pl1e_nk_tbl__141[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl1e_sp_tbl__142[wk->step]();
        return;
    }
    pl1e_sk_tbl__143[wk->step]();
}

void pl1e_nml_p00();
void pl1e_nml_p00(void *arg0, s32 arg1) {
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

void pl1e_nml_k00();
void pl1e_nml_k00(void *arg0, s32 arg1) {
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
        ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl1e_nml_k02(PLW *wk);
void pl1e_nml_k02(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->frm_03;
    if (temp_v1 & 1) {
        wk->frm_03 = temp_v1 & ~1;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
    pl_atck_move(wk);
}

void pl1e_sit_p00();
void pl1e_sit_p00(PLW *wk) {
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
            wk->vel_x = -0x40000;
            wk->acc_x = 0;
            if (wk->dir != 0) {
                wk->vel_x = -wk->vel_x;
            }
            pl_atck_nml((s32) wk, 0x1E);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HP);
        break;
    }
}

void pl1e_sit_p02();
void pl1e_sit_p02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl1e_sit_k00();
void pl1e_sit_k00(PLW *wk) {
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

void pl1e_jatck_set(PLW *wk);
void pl1e_jatck_set(PLW *wk) {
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

s32 cmd_gc1e_ck();
static s32 com_amube(s32 arg0);
static s32 com_annu(s32 arg0);
static s32 com_ererusi(PLW *arg0);
static s32 com_eye(PLW *arg0);
static s32 com_heal(s32 arg0);
static s32 com_iru(PLW *arg0);
static s32 com_kamui(PLW *arg0);
M2C_UNK com_provoke_0022B620(s32);
static s32 com_rera(s32 arg0);
static s32 com_rimuse(s32 arg0);
static s32 com_tukamaru(s32 arg0);
void pl1e_special_ck();
void pl1e_special_ck(s32 arg0) {
    if ((com_iru((PLW *) arg0) == 0) && (com_ererusi((PLW *) arg0) == 0) && (com_heal(arg0) == 0) && (com_amube(arg0) == 0) && (com_rimuse(arg0) == 0) && (com_annu(arg0) == 0) && (com_rera(arg0) == 0) && (com_tukamaru(arg0) == 0) && (com_kamui((PLW *) arg0) == 0) && (com_eye((PLW *) arg0) == 0) && (cmd_gc1e_ck(arg0) == 0)) {
        com_provoke_0022B620(arg0);
    }
}

s32 super3_ck(s32);
s32 cmd_236236k_check(s32, s32);
static s32 com_heal(s32 arg0) {
    u8 temp_a1;

    if (cmd_236236k_check(arg0, arg0 + 0x2D0) == 1) {
        if ((super3_ck(arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 2;
            M2C_FIELD(arg0, s8 *, 0x3C0) = 5;
            pl_com_all_clr(arg0, temp_a1, 2);
            return 1;
        }
    }
    return 0;
}

static s32 com_iru(PLW *arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) ((u8 *)arg0 + 0x308);
    if (cmd_632163214p_check(arg0, temp_s1) == 1) {
        if (*(s8 *)((u8 *)arg0 + 0x3C9) == 0) {
            return 0;
        }
        if (super_ck(arg0) == 1) {
            if (super_ok_ck(arg0) == 1) {
                pl_super_set(arg0);
                arg0->sp_id = SP_NAK_SHICHIKAPU_KAMUI_IRUSHIKA;
                arg0->dir = (s8) arg0->opp_dir;
                arg0->atck_flag = 1;
                combo_punch(arg0, temp_s1);
                return 1;
            }
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32, u8);
static s32 com_ererusi(PLW *arg0) {
    s32 *cmd = (s32 *)((u8 *)arg0 + 0x318);

    if (cmd_6321463214k_check(arg0, cmd) == 1) {
        if (*((s8 *)arg0 + 0x3C9) == 0) {
            return 0;
        }
        if (super_ck(arg0) == 1 && super_ok_ck(arg0) == 1) {
            u8 v;
            pl_super_set(arg0);
            *(s16 *)((u8 *)arg0 + 0x200) = 0xB;
            v = *((u8 *)arg0 + 0x1B6);
            *((u8 *)arg0 + 0xA4) = v;
            *((s8 *)arg0 + 0x1AF) = 1;
            *((s8 *)arg0 + 0x3C8) = 0;
            *((s8 *)arg0 + 0x3C0) = 3;
            combo_kick((s32)arg0, (s32)cmd, v);
            return 1;
        }
    }
    return 0;
}

static s32 com_amube(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x2D8;
    if (cmd_63214p_check(arg0, temp_s1) == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x3C9) != 0) goto block_pass;
        return 0;
block_pass:
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 com_annu(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C8;
    if (cmd_412p_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_rimuse(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x310);
    if (cmd_421p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0xA;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_rera(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (cmd_236p_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 com_tukamaru(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F0;
    if (cmd_214k_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x3C9) != 0) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, s8 *, 0x3C8) = 0;
            M2C_FIELD(arg0, s8 *, 0x3C0) = 3;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_kamui(PLW *arg0) {
    s32 uninit_v0;
    s32 temp_s0;

    temp_s0 = (s32)arg0 + 0x2F8;
    if (cmd_214p_check((PLW *)arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x3C8) == 0) {
            return 0;
        }
        if ((arg0->routine_0 == 1) && (arg0->routine_1 == 0) && (arg0->routine_2 == 7) && (M2C_FIELD(arg0, u16 *, 0x200) == 6)) {
            pl_special_set((PLW *) arg0);
            arg0->sp_id = 7U;
            arg0->dir = (u8) arg0->opp_dir;
            arg0->atck_flag = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
fail:
block_8:
        /* Duplicate return node #9. Try simplifying control flow for better match */
        goto end;
    }
end:
    return 0;
}

static s32 com_eye(PLW *arg0) {
    s32 uninit_v0;
    s32 temp_s0;

    temp_s0 = (s32)arg0 + 0x300;
    if (cmd_236p_check((PLW *)arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x3C8) == 0) {
            return 0;
        }
        if ((arg0->routine_0 == 1) && (arg0->routine_1 == 0) && (arg0->routine_2 == 7) && (M2C_FIELD(arg0, u16 *, 0x200) == 6)) {
            pl_special_set((PLW *) arg0);
            arg0->sp_id = 8U;
            arg0->dir = (u8) arg0->opp_dir;
            arg0->atck_flag = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
fail:
block_8:
        /* Duplicate return node #9. Try simplifying control flow for better match */
        goto end;
    }
end:
    return 0;
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc1e_ck(s32 arg0) {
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

s32 cmd_start_check();
s32 com_provoke_0022B620(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em1e_special_ck(PLW *wk);
s32 em1e_special_ck(PLW *wk) {
    switch ((u16)wk->sp_id) {
    case SP_NAK_PROVOKE:
        wk->atck_flag = 0;
    case SP_NAK_ANNU_MUTSUBE:
    case SP_NAK_LELA_MUTSUBE:
    case SP_NAK_KAMUI_RISSE:
        return 1;
    case SP_NAK_KAMUI_MUTSUBE:
    case SP_NAK_SHICHIKAPU_AI:
        if (wk->unk_3C8[0] == 0) goto ret0;
        return 1;
    case SP_NAK_AMUBE_YATORO:
    case 5:
        if (*(s8 *)&wk->unk_3C9 == 0) goto ret0;
        if (wk->shell_cnt != 0) goto ret0;
        return 1;
    case SP_NAK_MAMAHAHA_GRAB_MG:
        if (*(s8 *)&wk->unk_3C9 != 0) return 1;
        wk->atck_flag = 0;
        goto ret0;
    case SP_NAK_SHICHIKAPU_KAMUI_IRUSHIKA:
    case SP_NAK_ELELYU_KMAUI_RISSE:
        if (*(s8 *)&wk->unk_3C9 == 0) goto ret0;
        if (wk->shell_cnt != 0) goto ret0;
        return em_super_ck(wk);
    case SP_NAK_SHIRIKORO_KAMUINOMI:
        return em_super3_ck(wk);
    }
ret0:
    return 0;
}

void em1e_special(PLW *wk) {
    pl1e_special(wk);
}

extern void (*pl1e_sp_tbl__454[])();
void pl1e_special(PLW *wk) {
    pl1e_sp_tbl__454[(u16) wk->sp_id]();
}

extern void (*pl1e_sp0_tbl__459[2])();
void pl1e_sp0();
void pl1e_sp0(PLW *wk) {
    pl1e_sp0_tbl__459[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl1e_sp00();
void pl1e_sp00(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 2);
}

extern void (*pl1e_sp1_tbl__468[])();
void pl1e_sp1();
void pl1e_sp1(PLW *wk) {
    pl1e_sp1_tbl__468[wk->step]();
}

void pl1e_sp10();
void pl1e_sp10(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    super_add(wk, 4);
    pl_rate_clr(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 4);
}

extern u8 sp11_rate_t[];
extern u8 sp11_time_t[];
void pl1e_sp11();
void pl1e_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = (((s32 *)sp11_rate_t)[wk->strength]);
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
        wk->timer = (s16) *((u8 *)sp11_time_t + wk->strength);
        pls1e_set(wk, 2);
    }
}

void pl1e_sp12(PLW *wk);
void pl1e_sp12(PLW *wk) {
    s32 t;

    pl_char_move(wk);
    pl_rate_add_x(wk);
    t = sp11_time_t[wk->strength];
    if (wk->timer == t / 2) {
        pl_sliding_sd(wk);
    }
    if (wk->timer-- == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 7);
        wk->acc_x = 0x8000;
        if (wk->dir != 0) {
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl1e_sp13();
void pl1e_sp13(PLW *wk) {
    if ((wk->vel_x * wk->acc_x) < 0) {
        pl_rate_add_x();
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

extern void (*pl1e_sp2_tbl__504[])();
void pl1e_sp2();
void pl1e_sp2(PLW *wk) {
    pl1e_sp2_tbl__504[wk->step]();
}

M2C_UNK combo_calc();
void pl1e_sp20();
void pl1e_sp20(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->atck_flag = 0;
    M2C_FIELD(wk, s16 *, 0x3C2) = 0x28;
    wk->unk_3C4 = 0;
    wk->strength = 2;
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0xA);
    wk->unk_3C0[0] = 5;
}

void pl1e_sp21(PLW *wk);
void pl1e_sp21(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef2(wk, -1, 0x43);
        wk->unk_3C0[0] = 0;
    }
    pl_char_move(wk);
}

void pl1e_sp22();
void pl1e_sp22(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->timer2 = 0x82;
        wk->timer = 1;
        pls1e_set(wk, 0);
        pls1e_set(wk, 1);
        CpSnd_pl_vo_Req(wk, 0x2C);
    }
}

void pl1e_sp23(PLW *wk);
void pl1e_sp23(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;
    s16 var_v1;
    s8 temp_a0;

    pl_char_move(wk);
    if (cmd_KKK_check(wk) != 1) {
        if ((Sys->unk_13E != 0) || (Sys->unk_13B != 0) || (Sys->unk_032 != 0)) {
            goto block_5;
        }
    } else {
block_5:
        wk->timer2 = 1;
    }
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        return;
    }
    temp_v1_2 = wk->timer - 1;
    wk->timer = temp_v1_2;
    if ((s16) temp_v1_2 == 0) {
        wk->timer = 0xA;
        wk->vital += 0x12C;
        temp_a0 = Sys->unk_03B[0xB];
        if ((temp_a0 == 2) || (temp_a0 == 7)) {
            if (wk->vital > ((s16 *)wk)[0x28C]) {
                wk->vital = (wk->step += 1, *(s16 *)wk->unk_518);
            }
        } else if (wk->vital > wk->vital_max) {
            wk->step += 1;
            wk->vital = wk->vital_max;
        }
    }
}

void pl1e_sp24(PLW *wk) {
    wk->step += 1;
    M2C_FIELD(wk, s16 *, 0x3C2) = 0x28;
    wk->unk_3C4 = 1;
}

void pl1e_sp25();
void pl1e_sp25(PLW *wk) {
    s16 temp_a0;

    pl_char_move(wk);
    temp_a0 = M2C_FIELD(wk, s16 *, 0x3C2);
    M2C_FIELD(wk, s16 *, 0x3C2) = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0xB);
    }
}

extern void (*pl1e_sp3_tbl__559[])();
void pl1e_sp3();
void pl1e_sp3(PLW *wk) {
    pl1e_sp3_tbl__559[wk->step]();
}

void pl1e_sp30();
void pl1e_sp30(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
}

void pl1e_sp31();
void pl1e_sp31(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_3C0[0] = 1;
    }
}

extern void (*pl1e_sp4_tbl__574[])();
void pl1e_sp4();
void pl1e_sp4(PLW *wk) {
    pl1e_sp4_tbl__574[wk->step]();
}

void pl1e_sp40();
void pl1e_sp40(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_rate_clr(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
}

extern struct { s32 a; s32 b; } sp41_rate_t_003CF990[];
extern u8 sp41_time_t_003CF9A8[];
void pl1e_sp41();
void pl1e_sp41(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = sp41_rate_t_003CF990[wk->strength].a;
        wk->vel_y = sp41_rate_t_003CF990[wk->strength].b;
        wk->timer = (s16) *(sp41_time_t_003CF9A8 + wk->strength);
        pls1e_set(wk, 3);
    }
}

void pl1e_sp42();
void pl1e_sp42(PLW *wk) {
    s16 temp_a0;

    pl_char_move(wk);
    pl_rate_dir(wk);
    temp_a0 = wk->timer;
    wk->timer = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x12);
        wk->acc_x = -0x3000;
        wk->acc_y = -0x6000;
    }
}

void pl1e_sp43();
void pl1e_sp43(PLW *wk) {
    pl_char_move(wk);
    if (wk->vel_x > 0) {
        pl_rate_dir_x(wk);
    }
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x13);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
}

M2C_UNK pl_to_sit(PLW *);
void pl1e_sp44();
void pl1e_sp44(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

extern void (*pl1e_sp5_tbl__609[])();
void pl1e_sp5();
void pl1e_sp5(PLW *wk) {
    pl1e_sp5_tbl__609[wk->step]();
}

void pl1e_sp50();
void pl1e_sp50(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
}

void pl1e_sp51();
void pl1e_sp51(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_3C0[0] = 2;
    }
}

extern void (*pl1e_sp6_tbl__624[])();
void pl1e_sp6();
void pl1e_sp6(PLW *wk) {
    pl1e_sp6_tbl__624[wk->step]();
}

void pl1e_sp60();
void pl1e_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->unk_3C0[0] = 3;
    wk->unk_3C8[0] = 0;
    pl_rate_clr();
    wk->vel_y = 0x80000;
    wk->acc_y = -0x5000;
    wk->air_flag = 1;
    wk->timer = 0x168;
    pl_jump_sd(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x18);
    if (wk->is_cpu != 0) {
        wk->timer2 = 0x1E;
    }
}

void pl1e_sp61();
void pl1e_sp61(PLW *wk) {
    pl_rate_add_y();
    pl_char_move(wk);
    if (land_pos_ck2(wk, -0x50) == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x19);
        wk->unk_3C8[0] = 1;
        wk->pos_y -= 0x20;
        CpSnd_pl_vo_Req(wk, 0x2E);
    }
}

void pl1e_sp62();
void pl1e_sp62(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x1A);
    }
}

void pl1e_rate_sub(void *arg0, s32 arg1);
extern s8 lever_dir_t[];
extern s16 yurayura_t[];
void pl1e_sp63(PLW *wk);
void pl1e_sp63(PLW *wk) {
    PLW *lk;
    PLW *opp;
    s32 lv;
    u16 trg;
    u16 act;

    lk = wk->link;
    opp = wk->opp;
    lv = (s16) wk->lever_act & 0xF;
    pl_char_move(wk);
    wk->dir = wk->opp_dir;
    wk->unk_022 = lever_dir_t[(s16) lv & 0xF];
    if (wk->unk_022 != -1) {
        if (wk->dir != 0) {
            wk->unk_022 = 0x20 - wk->unk_022;
            wk->unk_022 &= 0x1F;
        }
        pl1e_rate_sub(wk, 0x82);
        if (land_pos_ck((s32) wk) == 1) {
            land_pos_set(wk);
        }
        if (land_pos_ck2(wk, -0x80) == 0) {
            land_pos_set(wk);
            wk->pos_y += 0x80;
        }
    }
    wk->pos_y += yurayura_t[lk->frm_02];
    lk->frm_02 = 0;
    if (wk->is_cpu != 0) {
        if ((Sys->unk_13B != 0) || (Sys->unk_13E != 0) || (Sys->unk_032 != 0) || (wk->unk_17C[4] != 0)) {
            wk->step += 1;
            if (!(Rnd() & 1)) {
                wk->vel_x = 0;
                wk->acc_x = 0;
                pl_char_set(wk, ANIM_KIND_SP, 0x18);
            } else {
                wk->atck_flag = 1;
                wk->vel_x = 0;
                wk->acc_x = 0;
                pl_char_set(wk, ANIM_KIND_SP, 0x1E);
            }
            wk->unk_3C8[0] = 0;
            pl_rate_clr(wk);
            wk->acc_y = -0x5000;
            return;
        }
        if (wk->timer2-- == 0) {
            switch ((u16) wk->em_arg0 & 0xF) {
            case 1:
                wk->sp_id = SP_NAK_KAMUI_MUTSUBE;
                wk->step = 0;
                wk->atck_flag = 1;
                wk->strength = (u16) wk->em_arg0 >> 13;
                break;
            case 2:
                wk->sp_id = SP_NAK_SHICHIKAPU_AI;
                wk->step = 0;
                wk->atck_flag = 1;
                wk->strength = (u16) wk->em_arg0 >> 13;
                break;
            }
        }
        return;
    }
    if (opp->vital < 0) {
        wk->timer = 1;
    }
    trg = wk->lever_trg;
    if ((trg & 0x40) || (trg & 0x400) || (--wk->timer <= 0) || (Sys->unk_13B != 0) || (Sys->unk_13E != 0) || (Sys->unk_032 != 0) || (wk->unk_17C[4] != 0)) {
        wk->step += 1;
        pl_rate_clr(wk);
        wk->acc_y = -0x5000;
        if (wk->lever_trg & 0x400) {
            wk->atck_flag = 1;
            act = wk->lever_act;
            if (act & 4) {
                wk->vel_x = 0x30000;
            } else if (act & 8) {
                wk->vel_x = -0x30000;
            }
            wk->pos_y += 0x18;
            pl_char_set(wk, ANIM_KIND_SP, 0x1E);
            wk->unk_3C8[0] = 0;
        } else {
            pl_char_set(wk, ANIM_KIND_SP, 0x18);
            wk->unk_3C8[0] = 0;
        }
        return;
    }
    trg = wk->lever_trg;
    if (trg & 0x100) {
        wk->step = 6;
        wk->atck_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        return;
    }
    if (trg & 0x200) {
        wk->step = 6;
        wk->atck_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x1D);
        return;
    }
    if (trg & 0x10) {
        wk->step = 6;
        wk->atck_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x1F);
        return;
    }
    if (trg & 0x20) {
        wk->step = 6;
        wk->atck_flag = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x20);
    }
}

void pl1e_sp64();
void pl1e_sp64(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x1B);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
}

void pl1e_sp65();
void pl1e_sp65(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
    pl_char_move(wk);
}

void pl1e_sp66();
void pl1e_sp66(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x1A);
        wk->step = 3;
        wk->atck_flag = 0;
    }
}

extern void (*pl1e_sp7_tbl__726[])();
void pl1e_sp7();
void pl1e_sp7(PLW *wk) {
    pl1e_sp7_tbl__726[wk->step]();
}

extern struct { s32 a; s32 b; } kamui_rate_t[];
void pl1e_sp70();
void pl1e_sp70(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
    wk->unk_3C8[0] = 0;
    super_add(wk, 4);
    pl_rate_clr(wk);
    wk->vel_x = kamui_rate_t[wk->strength].a;
    wk->vel_y = kamui_rate_t[wk->strength].b;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
    }
    wk->pos_y += 0x30;
    CpSnd_pl_vo_Req(wk, 0x18);
    CpSnd_pl_vo_Req(wk, 0x28);
}

void pl1e_sp71();
void pl1e_sp71(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
        pl_rate_clr_y(wk);
        wk->acc_x = 0x8000;
        if (wk->dir != 0) {
            wk->acc_x = -wk->acc_x;
        }
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
}

void pl1e_sp72();
void pl1e_sp72(PLW *wk) {
    if ((wk->vel_x * wk->acc_x) < 0) {
        pl_rate_add_x();
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

extern void (*pl1e_sp8_tbl__753[])();
void pl1e_sp8();
void pl1e_sp8(PLW *wk) {
    pl1e_sp8_tbl__753[wk->step]();
}

void pl1e_sp80();
void pl1e_sp80(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x27);
    wk->unk_3C8[0] = 0;
    wk->unk_3C0[0] = 1;
    pl_rate_clr(wk);
    wk->vel_x = 0x10000;
    wk->acc_x = -0x400;
    wk->vel_y = 0x50000;
    wk->acc_y = -0x5000;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    CpSnd_pl_vo_Req(wk, 0x1E);
}

void pl1e_sp81();
void pl1e_sp81(PLW *wk) {
    pl_char_move(wk);
    if ((wk->vel_x * wk->acc_x) < 0) {
        pl_rate_add_x(wk);
    }
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x28);
        pl_rate_clr(wk);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
}

void pl1e_sp82();
void pl1e_sp82(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

extern void (*pl1e_sp9_tbl__778[])();
void pl1e_sp9();
void pl1e_sp9(PLW *wk) {
    pl1e_sp9_tbl__778[wk->step]();
}

M2C_UNK combo_calc();
void pl1e_sp90();
void pl1e_sp90(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x29);
}

void pl1e_sp91(PLW *wk);
void pl1e_sp91(PLW *wk) {
    PLW *temp_a2;
    s32 var_v0;

    temp_a2 = wk->link;
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        if (wk->dir == 0) {
            var_v0 = (s16)(temp_a2->pos_x - wk->pos_x);
        } else {
            var_v0 = (s16)(wk->pos_x - temp_a2->pos_x);
        }
        pl_spcom_ef(wk, var_v0 - 5, (s16)((temp_a2->pos_y + 0x22) - wk->pos_y));
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl1e_sp92();
void pl1e_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 1) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl1e_sp93();
void pl1e_sp93(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->unk_3C0[0] = 4;
    }
}

extern void (*pl1e_spa_tbl__812[])();
void pl1e_spa();
void pl1e_spa(PLW *wk) {
    pl1e_spa_tbl__812[wk->step]();
}

void pl1e_spa0();
void pl1e_spa0(PLW *wk) {
    wk->step += 1;
    wk->hit_flag = 0;
    M2C_FIELD(wk, s32 *, 0x3D4) = 0;
    wk->unk_3CA[6] = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2A);
}

static void pl1e_rate_move(PLW *wk);
void pl1e_spa1(PLW *wk);
void pl1e_spa1(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 & 1) {
        wk->frm_03 = temp_v1 & ~1;
        pshl1e_set2(wk, 3, 0);
    }
    if (wk->frm_03 & 2) {
        s8 *p = &((s8 *)&wk->unk_3C0)[0x10];
        if (wk->unk_3CA[6] == 0 && (wk->lever_trg & 0x700)) *p = 1;
    }
    if (wk->frm_03 & 4) {
        wk->step += 1;
        if ((wk->unk_3CA[6] == 1) && (wk->hit_flag != 0)) {
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2D);
        }
    }
    pl1e_rate_move(wk);
}

void pl1e_spa2(PLW *wk);
void pl1e_spa2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        s8 *base;
        s8 *p;
        pl_to_normal();
        base = (s8 *)((u8 *)wk + 0x3C0);
        p = base + 0x10;
        if (*p == 0) {
            wk->step += 1;
            wk->frm_time = 1;
            pl_char_move(wk);
        }
        *p = 0;
        return;
    }
    pl_char_move(wk);
    pl1e_rate_move(wk);
}

static void pl1e_rate_move(PLW *wk) {
    s8 temp_a1 = wk->frm_02;

    if (temp_a1 != 0) {
        if (wk->dir == 0) {
            wk->pos_x -= (s8)temp_a1;
        } else {
            wk->pos_x += temp_a1;
        }
        wk->frm_02 = 0;
    }
}

extern void (*pl1e_spb_tbl__859[])();
void pl1e_spb();
void pl1e_spb(PLW *wk) {
    pl1e_spb_tbl__859[wk->step]();
}

void pl1e_spb0();
void pl1e_spb0(PLW *wk) {
    wk->step += 1;
    wk->unk_3C0[0] = 3;
    wk->unk_3C8[0] = 0;
    pl_rate_clr();
    wk->vel_y = 0x80000;
    wk->acc_y = -0x5000;
    wk->air_flag = 1;
    wk->timer = 0x168;
    pl_jump_sd(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x18);
    if (wk->is_cpu != 0) {
        wk->timer2 = 0x1E;
    }
}

void pl1e_spb1();
void pl1e_spb1(PLW *wk) {
    if (wk->frm_03 != 2) {
        pl_rate_add_y();
        pl_char_move(wk);
        if (land_pos_ck2(wk, -0x50) == 0) {
            pl_char_set(wk, ANIM_KIND_SP, 0x30);
            wk->unk_3C8[0] = 1;
            wk->pos_y -= 0x20;
            CpSnd_pl_vo_Req(wk, 0x2E);
            combo_calc(wk);
        }
    } else {
        pl_char_move(wk);
        if (wk->frm_03 != 2) {
            wk->step += 1;
            wk->super_freeze = 1;
            pl_spcom_ef(wk, 0x10, 0x4C);
        }
    }
}

extern struct { s32 a; s32 b; } spb2_rate_tbl__881[];
void pl1e_spb2();
void pl1e_spb2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->super_freeze = 0;
        super_time_set(wk);
    }
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->hit_flag = 0;
        wk->unk_3C8[0] = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x31);
        pl_rate_clr(wk);
        wk->vel_x = spb2_rate_tbl__881[wk->strength].a;
        wk->vel_y = spb2_rate_tbl__881[wk->strength].b;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
        wk->pos_y += 0x30;
        CpSnd_pl_vo_Req(wk, 0x28);
        CpSnd_pl_vo_Req(wk, 0x1E);
    }
}

void pl1e_spb3(PLW *wk);
void pl1e_spb3(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_rate_add(wk);
    if (wk->hit_flag != 0) {
        wk->step = 5;
        wk->vel_x = (wk->dir != 0) ? -0x3000 : 0x3000;
        wk->acc_x = 0;
        wk->vel_y = 0x48000;
        wk->acc_y = -0x9000;
        pl_char_set(wk, ANIM_KIND_SYS, 0x14);
        if ((wk->hit_flag == 1) && (temp_s0->air_flag == 0) && (temp_s0->vital >= 0)) {
            ok_catch(wk);
        }
    } else if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
        pl_rate_clr_y(wk);
        wk->acc_x = 0x8000;
        if (wk->dir != 0) {
            wk->acc_x = -wk->acc_x;
        }
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
}

void pl1e_spb4();
void pl1e_spb4(PLW *wk) {
    if ((wk->vel_x * wk->acc_x) < 0) {
        pl_rate_add_x();
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit(wk);
    }
}

void pl1e_spb5();
void pl1e_spb5(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        pl_rate_clr_y(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
    }
}

void pl1e_spb6(PLW *wk);
void pl1e_spb6(PLW *wk) {
    s8 tbl[3] = {2, 2, 4};
    PLW *em = wk->opp;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        if (wk->hit_flag < 0 || em->vital < 0) {
            pl_to_normal(wk);
            return;
        }
        wk->step += 1;
        wk->timer = tbl[wk->strength];
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x34);
        if (wk->catch_state != 0) {
            catch_out(wk, 0x4E);
        }
    }
}

void pl1e_spb7(PLW *wk);
void pl1e_spb7(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        if ((s16)(--wk->timer) == 0) {
            if (wk->strength == 0) {
                wk->step = wk->step + 1;
            } else {
                wk->step = 9;
            }
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x37);
        }
    }
    pl1e_rate_move(wk);
}

void pl1e_spb8();
void pl1e_spb8(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    pl1e_rate_move(wk);
}

void pl1e_spb9();
void pl1e_spb9(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3A);
        return;
    }
    pl_char_move(wk);
    pl1e_rate_move(wk);
}

void pl1e_spba();
void pl1e_spba(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->unk_3C0[0] = 9;
    }
}

extern void (*pl1e_spc_tbl__969[])();
void pl1e_spc();
void pl1e_spc(PLW *wk) {
    pl1e_spc_tbl__969[wk->step]();
}

void pl1e_spc0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x3D);
}

void pl1e_spc1(PLW *wk);
void pl1e_spc1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 & 1) {
        wk->step += 1;
        wk->frm_03 &= ~1;
        pshl1e_set2(wk, 3, 1);
    }
    pl1e_rate_move(wk);
}

void pl1e_spc2();
void pl1e_spc2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        wk->step += 1;
        wk->frm_time = 1;
        pl_char_move(wk);
        return;
    }
    pl_char_move(wk);
    pl1e_rate_move(wk);
}

extern void (*pl1e_nage_tbl__995[2])();
void pl1e_nage();
void pl1e_nage(PLW *wk) {
    pl1e_nage_tbl__995[wk->step](wk);
    if (wk->unk_1DA[2] == 0) {
        if (wk->frm_02 == 0) {
            catch_hosei0(wk);
            return;
        }
        catch_hosei1(wk);
        return;
    }
    catch_hosei1(wk);
}

void pl1e_nage_int();
void pl1e_nage_int(PLW *wk) {
    wk->step += 1;
    wk->unk_3CA[3] = 0;
    if (wk->unk_1DA[2] == 0) {
        wk->unk_020 = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0);
        return;
    }
    wk->unk_020 = 1;
    pl_char_set(wk, ANIM_KIND_SP, 1);
}

extern void (*pl1e_nage_mov_tbl__1013[2])();
void pl1e_nage_mov();
void pl1e_nage_mov(PLW *wk) {
    pl1e_nage_mov_tbl__1013[wk->unk_020]();
}

void nage_ruten(PLW *wk) {
    nage_ruten_tbl__1018[wk->unk_3CA[3]]();
}

M2C_UNK ef_phit_blade_set(PLW *, M2C_UNK, M2C_UNK);
void ruten_mv00();
void ruten_mv00(PLW *wk) {
    PLW *temp_s1;
    s8 temp_v1;
    s8 temp_v1_2;

    temp_v1 = wk->frm_03;
    temp_s1 = wk->opp;
    if (temp_v1 & 2) {
        wk->frm_03 = temp_v1 & ~2;
        catch_dm_calc(wk, 0x28);
        ef_phit_blade_set(temp_s1, -0x10, 0x16);
    }
    temp_v1_2 = wk->frm_03;
    if (temp_v1_2 & 1) {
        wk->frm_03 = temp_v1_2 & ~1;
        wk->unk_3CA[3] += 1;
        catch_out(wk, 0x29);
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x5000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
    pl_char_move(wk);
}

void ruten_mv01();
void ruten_mv01(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if ((wk->vel_y < 0) && (land_pos_ck2(wk, -0x2C) == 1)) {
        wk->unk_3CA[3] += 1;
        pl_char_set(wk, ANIM_KIND_SP, 3);
    }
}

void ruten_mv02();
void ruten_mv02(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        pl_to_normal(wk);
    }
}

extern void (*nage_chiten_tbl__1047[2])();
void nage_chiten();
void nage_chiten(PLW *wk) {
    nage_chiten_tbl__1047[wk->unk_3CA[3]]();
}

void chiten_mv00(PLW *wk);
void chiten_mv00(PLW *wk) {
    s64 temp_v1;
    s8 temp_v0;
    s8 temp_v1_2;

    temp_v0 = wk->frm_02;
    if (temp_v0 != 0) {
        temp_v1 = temp_v0;
        switch (temp_v1) {
        case 42:
            ef_phit_set(wk, -0x47, 0x37);
            break;
        case 43:
            ef_phit_set(wk, -0x66, 0x38);
            break;
        case 44:
            ef_phit_set(wk, -0x12, 2);
            break;
        }
        catch_dm_calc(wk, (s32) wk->frm_02);
        wk->frm_02 = 0;
    }
    temp_v1_2 = wk->frm_03;
    if (temp_v1_2 & 1) {
        wk->frm_03 = temp_v1_2 & ~1;
        wk->unk_3CA[3] += 1;
        catch_out(wk, 0x2D);
        wk->vel_x = 0x18000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x5000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
    pl_char_move(wk);
}

void chiten_mv01();
void chiten_mv01(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        pl_rate_clr(wk);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        pl_to_normal(wk);
    }
}

extern s32 aaSin_tbl[];
void pl1e_rate_sub(void *arg0, s32 arg1) {
    s32 idx;
    s32 a;
    s32 b;
    s32 *tbl = aaSin_tbl;

    idx = (s16)((M2C_FIELD(arg0, s8 *, 0x22) * 8) & 0xFF);
    a = arg1 * tbl[(u8)(idx + 0x40)];
    M2C_FIELD(arg0, s32 *, 0x40) += a / 100;
    b = arg1 * aaSin_tbl[idx];
    M2C_FIELD(arg0, s32 *, 0x3C) += b / 100;
}

u8 pl1e_get_dir(s32 *arg0, s32 *arg1) {
    u8 tbl[64] = {
        0x18, 0x19, 0x1A, 0x1B, 0x1C, 0, 0, 0,
        0x00, 0x1F, 0x1E, 0x1D, 0x1C, 0, 0, 0,
        0x08, 0x07, 0x06, 0x05, 0x04, 0, 0, 0,
        0x00, 0x01, 0x02, 0x03, 0x04, 0, 0, 0,
        0x18, 0x17, 0x16, 0x15, 0x14, 0, 0, 0,
        0x10, 0x11, 0x12, 0x13, 0x14, 0, 0, 0,
        0x08, 0x09, 0x0A, 0x0B, 0x0C, 0, 0, 0,
        0x10, 0x0F, 0x0E, 0x0D, 0x0C, 0, 0, 0,
    };
    s32 dy;
    s32 dx;
    s32 big;
    s32 dir;
    s32 unit;
    s32 t;

    dy = arg1[1] - arg0[1];
    dir = 0;
    if (dy < 0) {
        dir += 4;
        dy = -dy;
    }
    dx = arg1[0] - arg0[0];
    if (dx < 0) {
        dx = -dx;
    } else {
        dir += 2;
    }
    big = dx;
    if (dx < dy) {
        big = dy;
        dir += 1;
        dy = dx;
    }
    dir *= 8;
    t = big / 8 * 2;
    unit = t;
    if (t < dy) {
        dir += 1;
        t += unit;
        if (t < dy) {
            dir += 1;
            t += unit;
            if (t < dy) {
                dir += 1;
                t += unit;
                if (t < dy) {
                    dir += 1;
                }
            }
        }
    }
    return tbl[dir];
}
