#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl04_special();
static void sp6_pos_sub(PLW *wk);
extern void (*app_move_tbl__84[])();
void pl04_app_mov();
void pl04_win0();
void pl04_sp90();
void pl04_sp60();
void pl04_win3();
s32 efct04_set();
void pl04_init();
void em04_special();

void pl04_init(PLW *wk) {
    efct04_set();
}

extern void (*pl04_win_tbl__42[])();
void pl04_win();
void pl04_win(PLW *wk) {
    pl04_win_tbl__42[wk->step]();
}

void pl04_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl04_win1();
void pl04_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_003F0570[6];
void pl04_win2(PLW *wk);
void pl04_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, win_chr_tbl__57_003F0570[wk->win_pose] + 0x2C);
}

void pl04_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl04_appear_tbl__66[2])();
void pl04_appear();
void pl04_appear(PLW *wk) {
    pl04_appear_tbl__66[wk->step]();
}

void pl04_app_int();
void pl04_app_int(PLW *wk) {
    s8 temp_v1;
    PLW *hp_opp = wk->opp;

    wk->unk_3C5[0] = 0;
    wk->unk_020 = 0;
    temp_v1 = hp_opp->char_id;
    if (temp_v1 == 0x18) {
        wk->unk_020 = 1;
        goto block_7;
    }
    if (temp_v1 == 0x23) {
        wk->unk_020 = 2;
        goto block_7;
    }
    if (Sys->unk_03B[0xD6] == wk->slot) {
        pl_to_normal();
        return;
    }
block_7:
    wk->step += 1;
    pl04_app_mov();
}

void pl04_app_mov(PLW *wk) {
    app_move_tbl__84[wk->unk_020]();
}

void type00_app_001CD710(PLW *wk);
void type00_app_001CD710(PLW *wk) {
    if (M2C_FIELD(wk->unk_3C0, u8 *, 5) == 0) {
        M2C_FIELD(wk->unk_3C0, u8 *, 5) += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        return;
    }
    if (Sys->unk_13F[3] == 0) {
        pl_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            pl_to_normal(wk);
        }
    }
}

extern void (*type01_app_tbl__101[])();
void type01_app_001CD790();
void type01_app_001CD790(PLW *wk) {
    type01_app_tbl__101[(u8) wk->unk_3C5[0]]();
}

void ty01_app00(PLW *wk);
void ty01_app00(PLW *wk) {
    *(u8 *)&wk->unk_3C5[0] += 1;
    wk->unk_1B1[1] = 1;
    wk->timer = 0x9C;
    wk->timer2 = 1;
    wk->pos_x += (s16)((wk->slot == 0) ? 0x25 : -0x25);
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void ty01_app01(PLW *wk);
void ty01_app01(PLW *wk) {
    s16 temp_v0;
    u8 temp_a2;

    if (Sys->unk_13F[3] == 0) {
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 <= 0) {
            (*(u8 *)&wk->unk_3C5[0]) += 1;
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
        if ((wk->frm_03 == 1) && (wk->timer2 == 1)) {
            wk->timer2 = 0;
            wk->frm_03 = 1;
            pl_speech(wk, 1);
        }
    }
}

extern u8 pl_init_pos_tbl[];
void ty01_app02(PLW *wk);
void ty01_app02(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    u8 *tbl;
    f32 f_a;
    f32 f_b;
    f32 f_c;

    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        *(u8 *)((u8 *)wk + 0x3C5) += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_bstepe_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x23);
        tbl = pl_init_pos_tbl + (*(s8 *)((u8 *)wk + 0x548)) * 12;
        *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)tbl + 0);
        return;
    }
    pl_char_move(wk);
}

void ty01_app03();
void ty01_app03(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->unk_1B1[1] = 0;
        pl_to_normal(wk);
    }
}

extern void (*type01_app_tbl__138[])();
void type02_app_001CD9F0();
void type02_app_001CD9F0(PLW *wk) {
    type01_app_tbl__138[(u8) wk->unk_3C5[0]]();
}

void ty02_app00_001CDA10(PLW *wk);
void ty02_app00_001CDA10(PLW *wk) {
    ((u8 *) wk->unk_3C5)[0] += 1;
    wk->unk_1B1[1] = 1;
    wk->vel_x = 0x18000;
    wk->acc_x = 0;
    wk->timer = 0x16;
    wk->timer2 = 0;
    rate_x_dir(wk, 1);
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

void pls04_set(void *arg0, s32 arg1);
M2C_UNK ef_phit_spe_ctr_set(PLW *, M2C_UNK, M2C_UNK);
void ty02_app01_001CDA80(PLW *wk);
void ty02_app01_001CDA80(PLW *wk) {
    PLW *temp_s0;
    s16 temp_a1;
    s32 temp_a0;
    s32 var_v1;
    s8 temp_a0_2;

    temp_s0 = wk->opp;
    if (Sys->unk_13F[3] == 0) {
        if (wk->timer <= 0) {
            temp_a1 = wk->timer2;
            switch (temp_a1) {                      /* irregular */
            case 0:
                wk->vel_x *= -4;
                wk->timer = 5;
                wk->timer2 += 1;
                ef_phit_spe_ctr_set(wk, -0x43, 0x58);
                Vib_req((s32) temp_s0->slot, 4);
                CpSnd_cm_vo_Req(wk, 0x2A);
                return;
            case 1:
                wk->vel_x = -(wk->vel_x / 4);
                wk->timer = 0x14;
                wk->timer2 += 1;
                return;
            case 2:
                *(u8 *)&wk->unk_3C5[0] += 1;
                pl_char_set(wk, ANIM_KIND_DM, 2);
                wk->vel_x = (wk->dir == 0) ? 0x30000 : -0x30000;
                wk->timer = 7;
                ef_phit_spe_ctr_set(wk, -0x43, 0x58);
                Vib_req((s32) temp_s0->slot, 4);
                CpSnd_cm_vo_Req(wk, 0x2A);
                return;
            }
        } else {
            pl_char_move(wk);
            if (wk->frm_02 != 0) {
                wk->timer -= 1;
                pl_rate_add_x(wk);
            }
            temp_a0_2 = wk->frm_03;
            if (temp_a0_2 & 1) {
                wk->frm_03 = temp_a0_2 & ~1;
                pls04_set(wk, 0);
            }
        }
    }
}

extern u8 pl_init_pos_tbl[];
void ty02_app02_001CDC30();
void ty02_app02_001CDC30(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x3c]; s32 v; } *fa_wk_3C;
    s16 temp_v1;

    fa_wk_3C = (void *)wk;
    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1C->v;
    if (temp_v1 > 0) {
        fa_wk_1C->v = (s16) (temp_v1 - 1);
        pl_rate_add_x(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        (*(u8 *)&wk->unk_3C5[0]) += 1;
        fa_wk_3C->v = *(s32 *)(pl_init_pos_tbl + (wk->slot * 0xC));
        wk->unk_1B1[1] = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0);
        CpSnd_pl_vo_Req(wk, 0x10);
        fa_wk_1C->v = 0x31;
    }
}

void ty02_app03_001CDCE0();
void ty02_app03_001CDCE0(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        (*(u8 *)&wk->unk_3C5[0]) += 1;
        pl_char_set(wk, ANIM_KIND_SP, 1);
    }
}

void ty02_app04_001CDD40();
void ty02_app04_001CDD40(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl04_nk_tbl__189[2])();
extern void (*pl04_np_tbl__188[2])();
extern void (*pl04_sk_tbl__191[2])();
extern void (*pl04_sp_tbl__190[2])();
void pl04_atck();
void pl04_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl04_np_tbl__188[wk->step]();
            return;
        }
        pl04_nk_tbl__189[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl04_sp_tbl__190[wk->step]();
        return;
    }
    pl04_sk_tbl__191[wk->step]();
}

void pl04_nml_p00();
void pl04_nml_p00(void *arg0, s32 arg1) {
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

void pl04_nml_k00();
void pl04_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl04_sit_p00();
void pl04_sit_p00(PLW *wk) {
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

void pl04_sit_k00();
void pl04_sit_k00(PLW *wk) {
    u8 temp_a1;

    wk->step += 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {                              /* irregular */
    case 0:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_LK);
        break;
    case 1:
        if (wk->lever_act & 8) {
            pl_atck_nml((s32) wk, 0x22);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_MK);
        break;
    case 2:
        if (wk->lever_act & 8) {
            pl_atck_nml((s32) wk, 0x23);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

void pl04_jatck_set(PLW *wk);
void pl04_jatck_set(PLW *wk) {
    u8 temp_a2;

    wk->step = 3;
    temp_a2 = (u8) wk->is_kick;
    if ((temp_a2 == 1) && (wk->lever_act & 2)) {
        switch (wk->strength) {
        case 0: pl_atck_nml(wk, 0x20); return;
        case 1: pl_atck_nml(wk, 0x21); return;
        }
    }
    if (wk->unk_022 == 0) {
        if (temp_a2 == 0) {
            switch (wk->strength) {
            case 0: pl_atck_nml(wk, NML_ANIM_NJUMP_LP); break;
            case 1:
                if (wk->lever_act & 1) {
                    pl_atck_nml(wk, 0x24);
                    break;
                }
                pl_atck_nml(wk, NML_ANIM_NJUMP_MP);
                break;
            case 2:
                if (wk->lever_act & 1) {
                    pl_atck_nml(wk, 0x1E);
                    break;
                }
                pl_atck_nml(wk, NML_ANIM_NJUMP_HP);
                break;
            }
        } else {
            switch (wk->strength) {
            case 0: pl_atck_nml(wk, NML_ANIM_NJUMP_LK); break;
            case 1: pl_atck_nml(wk, NML_ANIM_NJUMP_MK); break;
            case 2: pl_atck_nml(wk, NML_ANIM_NJUMP_HK); break;
            }
        }
    } else if (temp_a2 == 0) {
        switch (wk->strength) {
        case 0: pl_atck_nml(wk, NML_ANIM_DJUMP_LP); break;
        case 1: pl_atck_nml(wk, NML_ANIM_DJUMP_MP); break;
        case 2:
            if (wk->lever_act & 2) {
                pl_atck_nml(wk, 0x1F);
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

s32 cmd_gc04_ck();
static s32 com_aerial(s32 arg0);
static s32 com_atmic(s32 arg0);
static s32 com_f_atmic(PLW *arg0);
static s32 com_flat(s32 arg0);
s32 com_provoke_001CE870(s32);
static s32 com_qrally(s32);
static s32 com_rally(s32);
static s32 com_screw(s32 arg0);
void pl04_special_ck();
void pl04_special_ck(s32 arg0) {
    if ((com_f_atmic((PLW *) arg0) == 0) && (com_aerial(arg0) == 0) && (com_atmic(arg0) == 0) && (com_screw(arg0) == 0) && (com_flat(arg0) == 0) && (com_rally(arg0) == 0) && (com_qrally(arg0) == 0) && (com_provoke_001CE870(arg0) == 0)) {
        cmd_gc04_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc04_ck(s32 arg0) {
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

static s32 com_f_atmic(PLW *arg0) {
    s8 *temp_s0;
    s32 v0;

    temp_s0 = (s8 *)arg0 + 0x2E8;
    v0 = round2_p_check(arg0, temp_s0);
    if (v0 == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_ZAN_FINAL_ATOMIC_BUSTER;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_atmic(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F8;
    if ((round1_k_check((void *) arg0, (void *) temp_s0) == 1) &&
        (pl_sp_ok_ck((void *) arg0) == 1)) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 7;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((void *) arg0, (void *) temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_screw(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C8);
    if (round1_p_check((PLW *)arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *)arg0) == 1) {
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

static s32 com_flat(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D0;
    if (cmd_623p_check((PLW *) arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *) arg0) == 1) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 2;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *) arg0, (s32 *) temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_rally(s32 arg0) {
    if (cmd_PPP_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

static s32 com_qrally(s32 arg0) {
    if (cmd_KKK_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
M2C_UNK cmd_23623k_check(s32, s32);
static s32 com_aerial(s32 arg0) {
    s32 temp_s0 = arg0 + 0x300;
    
    if (cmd_23623k_check(arg0, temp_s0) == 1) {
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

s32 cmd_start_check();
s32 com_provoke_001CE870(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em04_special_ck();
s32 em04_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 0:
    case 1:
    case 6:
    case 7:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 2:
    case 3:
    case 4:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            return 1;
        }
        break;
    case 5:
    case 8:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            return em_super_ck();
        }
        break;
    }
    return 0;
}

void em04_special(PLW *wk) {
    pl04_special(wk);
}

extern void (*pl04_sp_tbl__431[])();
void pl04_special(PLW *wk) {
    pl04_sp_tbl__431[(u16) wk->sp_id]();
}

extern void (*pl04_sp0_tbl__436[])();
void pl04_sp0();
void pl04_sp0(PLW *wk) {
    pl04_sp0_tbl__436[wk->step]();
}

void pl04_sp00();
void pl04_sp00(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0);
    CpSnd_pl_vo_Req(wk, 0x10);
    wk->timer = 0x31;
}

void pl04_sp01();
void pl04_sp01(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 1);
    }
}

extern void (*pl04_sp1_tbl__451[])();
void pl04_sp1();
void pl04_sp1(PLW *wk) {
    pl04_sp1_tbl__451[wk->step]();
}

s32 catch_check(PLW *, s32);
void pl04_sp10();
void pl04_sp10(PLW *wk) {
    s32 var_a1;

    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 2);
    var_a1 = wk->strength + 0x4A;
    if ((u8) wk->unk_190[0] != 0) {
        var_a1 += 3;
    }
    if (catch_check(wk, var_a1) == 1) {
        super_add(wk, 4);
        ok_catch(wk);
        pl_catch_sd(wk);
        CpSnd_pl_vo_Req(wk, 8);
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 5);
        catch_hosei0(wk);
        return;
    }
    wk->step = 6;
}

void pl04_sp11();
void pl04_sp11(PLW *wk) {
    u8 temp_v1;

    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->frm_03 = 0;
        CpSnd_pl_vo_Req(wk, 0x1B);
        pl_jump_sd(wk);
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x11000;
            wk->acc_x = 0x2000;
            wk->vel_y = 0x98000;
            wk->acc_y = -0x8000;
block_11:
            break;
        case 1:
            wk->vel_x = 0x12800;
            wk->acc_x = 0x1800;
            wk->vel_y = 0xA0000;
            wk->acc_y = -0x6000;
            goto block_11;
        case 2:
            wk->vel_x = 0x14000;
            wk->acc_x = 0x1000;
            wk->vel_y = 0xA8000;
            wk->acc_y = -0x4000;
            goto block_11;
        }
        wk->vel_x = 0;
        wk->acc_x = 0;
        catch_hosei0(wk);
        return;
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

void pl04_sp12();
void pl04_sp12(PLW *wk) {
    u8 temp_v1;

    pl_jump_sub();
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->acc_x = 0;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->acc_y = -0x9000;
block_11:
            break;
        case 1:
            wk->acc_y = -0xA800;
            goto block_11;
        case 2:
            wk->acc_y = -0xC000;
            goto block_11;
        }
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

M2C_UNK catch_dm_calc(PLW *, s32);
void pl04_sp13();
void pl04_sp13(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 6);
        catch_hosei0(wk);
        catch_dm_calc(wk, wk->strength + 0x4A);
        CpSnd_cm_vo_Req(wk, 0x35);
        CpSnd_cm_vo_Req(wk, 5);
        ef_sp_gr_hit_set(wk, -0x20, 0);
        return;
    }
    pl_char_move(wk);
    catch_hosei0(wk);
}

void pl04_sp14();
void pl04_sp14(PLW *wk) {
    s8 temp_v0;
    u8 temp_v1;

    temp_v0 = wk->frm_03;
    if (temp_v0 == 0) {
        pl_char_move(wk);
        catch_hosei0(wk);
        return;
    }
    if ((s8) temp_v0 == 0xF) {
        wk->frm_03 = 0;
        pl_char_move(wk);
        catch_hosei0(wk);
        return;
    }
    wk->step += 1;
    wk->frm_03 = 0;
    wk->air_flag = 1;
    catch_out(wk, 0x39);
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = -0x38000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x8000;
block_14:
        break;
    case 1:
        wk->vel_x = -0x40000;
        wk->acc_x = 0;
        wk->vel_y = 0x70000;
        wk->acc_y = -0x8400;
        goto block_14;
    case 2:
        wk->vel_x = -0x48000;
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x8800;
        goto block_14;
    }
    rate_x_dir(wk);
    catch_hosei0(wk);
}

void pl04_sp15();
void pl04_sp15(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 7);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        catch_hosei0(wk);
        return;
    }
    pl_char_move(wk);
}

void pl04_sp16();
void pl04_sp16(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
    }
    pl_char_move(wk);
}

extern void (*pl04_sp2_tbl__521[])();
void pl04_sp2();
void pl04_sp2(PLW *wk) {
    pl04_sp2_tbl__521[wk->step]();
}

void pl04_sp20();
void pl04_sp20(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 8);
}

M2C_UNK pshl04_set(PLW *, M2C_UNK, M2C_UNK);
void pl04_sp21();
void pl04_sp21(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        pshl04_set(wk, 0, 0);
    }
    sp6_pos_sub(wk);
}

void pl04_sp22();
void pl04_sp22(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 4) {
        wk->step += 1;
    }
    sp6_pos_sub(wk);
}

extern u8 sp6_pos_t[];
static void sp6_pos_sub(PLW *wk) {
    s16 var_a1;

    var_a1 = (((s16 *)sp6_pos_t)[(wk->frm_03 + (wk->strength * 5))]);
    if (wk->dir != 0) {
        var_a1 = (s16) (s16) -var_a1;
    }
    wk->pos_x += var_a1;
    wk->frm_03 = 0;
}

extern void (*pl04_sp3_tbl__548[])();
void pl04_sp3();
void pl04_sp3(PLW *wk) {
    pl04_sp3_tbl__548[wk->step]();
}

void pl04_sp30();
void pl04_sp30(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    super_add(wk, 4);
    wk->vel_x = -0x18000;
    pl_char_set(wk, ANIM_KIND_SP, 0xB);
}

void pl04_sp31(PLW *wk);
void pl04_sp31(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        pls04_set(wk, 0);
        if (wk->is_cpu != 0) {
            wk->timer = Rnd() & 1;
        }
    } else {
        pl_char_move(wk);
    }
}

void pl04_sp32(PLW *wk);
void pl04_sp32(PLW *wk) {
    s32 var_a1;
    s32 var_v0;
    u16 temp_v1;

    var_a1 = 0;
    if (wk->frm_03 == 0) {
        if (wk->is_cpu == 0) {
            temp_v1 = wk->raw_lever;
            if (temp_v1 & 4) {
                var_a1 = wk->vel_x;
            }
            if (temp_v1 & 8) {
                var_a1 = -wk->vel_x;
                goto block_9;
            }
        } else if (wk->timer != 0) {
            var_a1 = wk->vel_x;
        } else {
            var_a1 = -wk->vel_x;
block_9:;
        }
        wk->pos_fx_x += var_a1;
        pl_char_move(wk);
        return;
    }
    wk->step += 1;
}

extern void (*pl04_sp4_tbl__584[])();
void pl04_sp4();
void pl04_sp4(PLW *wk) {
    pl04_sp4_tbl__584[wk->step]();
}

void pl04_sp40();
void pl04_sp40(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    super_add(wk, 4);
    wk->vel_x = -0x10000;
    pl_char_set(wk, ANIM_KIND_SP, 0xC);
}

extern void (*pl04_sp5_tbl__593[])();
void pl04_sp5();
void pl04_sp5(PLW *wk) {
    pl04_sp5_tbl__593[wk->step](wk);
    catch_hosei0(wk);
}

M2C_UNK combo_calc(PLW *);
M2C_UNK pl_rate_clr();
void pl04_sp50();
void pl04_sp50(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    pl_rate_clr();
    pl_char_set(wk, ANIM_KIND_SP, 0xD);
    combo_calc(wk);
    wk->unk_3C5[1] = 0;
}

void pl04_sp51();
void pl04_sp51(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x13, 0x5A);
        if (wk->strength == 0) {
            CpSnd_pl_vo_Req(wk, 0x1E);
        } else {
            CpSnd_pl_vo_Req(wk, 0x1D);
        }
    }
    pl_char_move(wk);
}

s32 catch_check(PLW *, M2C_UNK);
void pl04_sp52();
void pl04_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->super_freeze = 0;
        super_time_set(wk);
        if (catch_check(wk, 0x44) == 1) {
            ok_catch(wk);
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0xE);
            pl_catch_sd(wk);
            return;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x15);
        wk->step = 0xB;
    }
}

extern u8 sp5_hit_dt_t[];

extern struct { s32 a; s32 b; } sp5_rate_t[];
void pl04_sp53(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x58;
        } else {
            wk->pos_x = wk->pos_x - 0x58;
        }
    }
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        catch_dm_calc(wk, (s32) *(sp5_hit_dt_t + (wk->strength * 4)));
        CpSnd_cm_vo_Req(wk, 0x34);
        CpSnd_cm_vo_Req(wk, 5);
        ef_sp_gr_hit_set(wk, -0x50, 0);
        if (wk->strength == 0) {
            CpSnd_pl_vo_Req(wk, 0x1F);
        } else {
            CpSnd_pl_vo_Req(wk, 0x1E);
        }
    }
    if ((s8) wk->frm_flags < 0) {
        wk->vel_y = sp5_rate_t[wk->strength].a;
        wk->acc_y = sp5_rate_t[wk->strength].b;
        rate_x_dir(wk);
        if (wk->strength == 0) {
            wk->step = 5;
            pl_char_set(wk, ANIM_KIND_SP, 0x10);
            return;
        }
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0xF);
    }
}

extern u8 sp5_hit_dt_t[];
void pl04_sp54();
void pl04_sp54(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x58;
        } else {
            wk->pos_x = wk->pos_x - 0x58;
        }
    }
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        catch_dm_calc(wk, (s32) *(sp5_hit_dt_t + 1 + (wk->strength * 4)));
        CpSnd_cm_vo_Req(wk, 0x34);
        CpSnd_cm_vo_Req(wk, 5);
        CpSnd_pl_vo_Req(wk, 0x1F);
        ef_sp_gr_hit_set(wk, -0x50, 0);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x10);
        wk->vel_y = sp5_rate_t[wk->strength].a;
        wk->acc_y = sp5_rate_t[wk->strength].b;
        rate_x_dir(wk);
        pl_jump_sd(wk);
    }
}

M2C_UNK catch_dm_calc(PLW *, s32);
void pl04_sp55(PLW *wk);
void pl04_sp55(PLW *wk) {
    u8 *base;
    u8 *p;
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (wk->strength != 2) {
        base = (u8 *)(u8 *)wk + 0x3C0;
        p = base + 6;
        if ((base[6] == 0) && (wk->vel_y < 0)) {
            CpSnd_pl_vo_Req(wk, 0x21);
            *p = 1;
        }
    }
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        ef_sp_gr_hit_set(wk, -0x20, 0);
        if (wk->strength != 2) {
            wk->step = 8;
            pl_char_set(wk, ANIM_KIND_SP, 0x12);
            catch_dm_calc(wk, (s32) *(sp5_hit_dt_t + 3 + (wk->strength * 4)));
            CpSnd_cm_vo_Req(wk, 0x35);
            CpSnd_cm_vo_Req(wk, 5);
            return;
        }
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x11);
        catch_dm_calc(wk, (s32) *(sp5_hit_dt_t + 2 + (wk->strength * 4)));
        CpSnd_cm_vo_Req(wk, 0x35);
        CpSnd_cm_vo_Req(wk, 5);
        CpSnd_pl_vo_Req(wk, 0x20);
    }
}

void pl04_sp56();
void pl04_sp56(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x10);
        wk->vel_y = 0xA8000;
        wk->acc_y = -0x4000;
        pl_jump_sd(wk);
    }
}

void pl04_sp57(PLW *wk);
void pl04_sp57(PLW *wk) {
    s16 *base;
    u8 *flag;
    pl_char_move(wk);
    pl_jump_sub(wk);
    base = (s16 *)((u8 *)wk + 0x3C0);
    flag = (u8 *)(base + 3);
    if ((u8) wk->unk_3C5[1] == 0) {
        if (wk->vel_y < 0) {
            CpSnd_pl_vo_Req(wk, 0x21);
            *flag = 1;
        }
    }
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->step += 1;
        catch_dm_calc(wk, (s32) *(sp5_hit_dt_t + 3 + (wk->strength * 4)));
        CpSnd_cm_vo_Req(wk, 0x35);
        CpSnd_cm_vo_Req(wk, 5);
        ef_sp_gr_hit_set(wk, -0x20, 0);
        if (wk->strength == 2) {
            cam_shake_set(1U);
            pl_char_set(wk, ANIM_KIND_SP, 0x14);
            return;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x12);
    }
}

void pl04_sp58();
void pl04_sp58(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->air_flag = 1;
        catch_out(wk, 0x62);
        wk->vel_x = 0x48000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
    }
}

void pl04_sp59();
void pl04_sp59(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x13);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl04_sp5a();
void pl04_sp5a(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal(wk);
    }
}

extern void (*pl04_sp6_tbl__706[])();
void pl04_sp6();
void pl04_sp6(PLW *wk) {
    pl04_sp6_tbl__706[wk->step](wk);
    catch_hosei0(wk);
}

void pl04_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x16);
}

extern struct { s32 a; s32 b; } sp61_rate_t[];
extern u8 sp6_time_t[3];
void pl04_sp61(PLW *wk);
void pl04_sp61(PLW *wk) {
    s32 temp_a1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        temp_a1 = wk->strength * 8;
        wk->vel_x = sp61_rate_t[wk->strength].a;
        wk->acc_x = sp61_rate_t[wk->strength].b;
        rate_x_dir(wk, temp_a1);
        wk->timer = (s16) sp6_time_t[wk->strength];
    }
}

void pl04_sp62();
void pl04_sp62(PLW *wk) {
    s16 temp_a0;

    pl_rate_add_x();
    pl_char_move(wk);
    if (catch_check(wk, 0x58) == 1) {
        wk->step += 1;
        ok_catch(wk);
        pl_catch_sd(wk);
        CpSnd_pl_vo_Req(wk, 8);
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        return;
    }
    temp_a0 = wk->timer;
    wk->timer = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->step = 8;
        pl_rate_clr_x(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
    }
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp63_rate_t[];
void pl04_sp63();
void pl04_sp63(PLW *wk) {
    s32 temp_a1;
    s32 temp_a2;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->air_flag = 1;
        CpSnd_pl_vo_Req(wk, 0x1D);
        pl_jump_sd(wk);
        wk->vel_x = sp63_rate_t[wk->strength].f0;
        temp_a2 = wk->strength * 0x10;
        wk->acc_x = sp63_rate_t[wk->strength].f1;
        temp_a1 = wk->strength * 0x10;
        wk->vel_y = sp63_rate_t[wk->strength].f2;
        wk->acc_y = sp63_rate_t[wk->strength].f3;
        rate_x_dir(wk, temp_a1, temp_a2);
    }
}

extern u8 sp64_rate_t[];
void pl04_sp64();
void pl04_sp64(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->acc_y = (((s32 *)sp64_rate_t)[wk->strength]);
    }
}

void pl04_sp65();
void pl04_sp65(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x1D);
        catch_dm_calc(wk, wk->strength + 0x59);
        ef_sp_gr_hit_set(wk, -0x50, 0);
        pl_down3_sd(wk);
    }
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp66_rate_t[];
void pl04_sp66();
void pl04_sp66(PLW *wk) {
    s32 temp_a1;
    s32 temp_a2;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->air_flag = 1;
        catch_out(wk, 0x58);
        wk->vel_x = sp66_rate_t[wk->strength].f0;
        temp_a2 = wk->strength * 0x10;
        wk->acc_x = sp66_rate_t[wk->strength].f1;
        temp_a1 = wk->strength * 0x10;
        wk->vel_y = sp66_rate_t[wk->strength].f2;
        wk->acc_y = sp66_rate_t[wk->strength].f3;
        rate_x_dir(wk, temp_a1, temp_a2);
    }
}

void pl04_sp67();
void pl04_sp67(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x1E);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl04_sp68();
void pl04_sp68(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl04_sp7_tbl__765[])();
void pl04_sp7();
void pl04_sp7(PLW *wk) {
    pl04_sp7_tbl__765[wk->step](wk);
    catch_hosei0(wk);
}

void pl04_sp70();
void pl04_sp70(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x16);
}

s32 catch_check(PLW *, M2C_UNK);
void pl04_sp71();
void pl04_sp71(PLW *wk) {
    M2C_UNK var_a1;

    var_a1 = 0x50;
    if ((u8) wk->unk_190[0] != 0) {
        var_a1 = 0x51;
    }
    if (catch_check(wk, var_a1) == 1) {
        wk->step += 1;
        ok_catch(wk);
        pl_catch_sd(wk);
        CpSnd_pl_vo_Req(wk, 8);
        pl_char_set(wk, ANIM_KIND_SP, 0x1F);
        return;
    }
    wk->step = 0;
    wk->sp_id = 6;
}

void pl04_sp72();
void pl04_sp72(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        catch_dm_calc(wk, wk->strength + 0x52);
        pl_down3_sd(wk);
        ef_sp_gr_hit_set(wk, -0x50, 0);
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->step += 1;
        if (wk->opp_dir == 0) {
            wk->pos_x = wk->pos_x - 0x60;
        } else {
            wk->pos_x = wk->pos_x + 0x60;
        }
    }
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp73_rate_t[];
void pl04_sp73();
void pl04_sp73(PLW *wk) {
    s32 temp_a1;
    s32 temp_a2;

    pl_char_move(wk);
    if (wk->frm_03 == 3) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        CpSnd_pl_vo_Req(wk, 0x1C);
        wk->vel_x = sp73_rate_t[wk->strength].f0;
        temp_a2 = wk->strength * 0x10;
        wk->acc_x = sp73_rate_t[wk->strength].f1;
        temp_a1 = wk->strength * 0x10;
        wk->vel_y = sp73_rate_t[wk->strength].f2;
        wk->acc_y = sp73_rate_t[wk->strength].f3;
        rate_x_dir(wk, temp_a1, temp_a2);
    }
}

extern u8 sp74_rate_t[];
void pl04_sp74();
void pl04_sp74(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->acc_y = (((s32 *)sp74_rate_t)[wk->strength]);
        pl_char_set(wk, ANIM_KIND_SP, 0x20);
    }
}

void pl04_sp75();
void pl04_sp75(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x21);
        catch_dm_calc(wk, wk->strength + 0x55);
        pl_down4_sd(wk);
        ef_sp_gr_hit_set(wk, -0x30, 0);
    }
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp76_rate_t[];
void pl04_sp76();
void pl04_sp76(PLW *wk) {
    s32 temp_a1;
    s32 temp_a2;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->air_flag = 1;
        catch_out(wk, 0x50);
        wk->vel_x = sp76_rate_t[wk->strength].f0;
        temp_a2 = wk->strength * 0x10;
        wk->acc_x = sp76_rate_t[wk->strength].f1;
        temp_a1 = wk->strength * 0x10;
        wk->vel_y = sp76_rate_t[wk->strength].f2;
        wk->acc_y = sp76_rate_t[wk->strength].f3;
        rate_x_dir(wk, temp_a1, temp_a2);
    }
}

void pl04_sp77();
void pl04_sp77(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->step += 1;
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x22);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl04_sp78();
void pl04_sp78(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal(wk);
    }
}

extern void (*pl04_sp8_tbl__830[])();
void pl04_sp8();
void pl04_sp8(PLW *wk) {
    pl04_sp8_tbl__830[wk->step](wk);
    catch_hosei0(wk);
}

void pl04_sp80();
void pl04_sp80(PLW *wk) {
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x23);
    combo_calc(wk);
    wk->step += 1;
}

M2C_UNK pl_spcom_ef(PLW *, M2C_UNK, M2C_UNK);
void pl04_sp81();
void pl04_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 1) {
        wk->step = 0xF;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x47, 0x3B);
    }
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp8_rate_t[];
void pl04_sp8f();
void pl04_sp8f(PLW *wk) {
    s32 temp_a1;
    s32 temp_a2;

    pl_char_move(wk);
    if (((u8) wk->super_freeze == 1) && (wk->frm_02 == 0)) {
        wk->super_freeze = 0;
        super_time_set(wk);
    }
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->step = 2;
        wk->air_flag = 1;
        CpSnd_pl_vo_Req(wk, 0x22);
        pl_jump_sd(wk);
        ef_jmp_set(wk);
        wk->vel_x = sp8_rate_t[wk->strength].f0;
        temp_a2 = wk->strength * 0x10;
        wk->acc_x = sp8_rate_t[wk->strength].f1;
        temp_a1 = wk->strength * 0x10;
        wk->vel_y = sp8_rate_t[wk->strength].f2;
        wk->acc_y = sp8_rate_t[wk->strength].f3;
        rate_x_dir(wk, temp_a1, temp_a2);
    }
}

s32 jp_catch_check(PLW *, M2C_UNK);
void pl04_sp82();
void pl04_sp82(PLW *wk) {
    s32 saved_reg_s0;
    s32 var_s0;
    u8 temp_v1;

    var_s0 = saved_reg_s0;
    pl_jump_sub();
    if (jp_catch_check(wk, 0x20) != 0) {
        ok_catch(wk);
        pl_catch_sd(wk);
        wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
        wk->dir = ((s8) wk->opp_dir + 1) & 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            var_s0 = 0x24;
            wk->step = 5;
            break;
        case 1:
            var_s0 = 0x27;
            wk->step = 7;
            break;
        case 2:
            wk->step = 0xC;
            pl_kiai_vc(wk);
            var_s0 = 0x2A;
            break;
        }
        pl_char_set(wk, ANIM_KIND_SP, var_s0);
        return;
    }
    if (wk->vel_y < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x25);
        wk->acc_x = 0;
    }
}

void pl04_sp83();
void pl04_sp83(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x31);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl04_sp84();
void pl04_sp84(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl04_sp85();
void pl04_sp85(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, 0x5D);
        CpSnd_pl_vo_Req(wk, 0x23);
    }
}

void pl04_sp86();
void pl04_sp86(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step = 3;
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x25);
        pl_rate_clr(wk);
        wk->vel_y = 0;
        wk->acc_y = -0x5000;
    }
}

void pl04_sp87();
void pl04_sp87(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_rate_clr(wk);
        wk->vel_y = 0;
        wk->acc_y = -0x5000;
    }
}

void pl04_sp88();
void pl04_sp88(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x28);
        catch_dm_calc(wk, 0x5E);
        CpSnd_cm_vo_Req(wk, 0x34);
        CpSnd_cm_vo_Req(wk, 5);
        CpSnd_pl_vo_Req(wk, 0x23);
        ef_sp_gr_hit_set(wk, 0, 0);
    }
}

void pl04_sp89();
void pl04_sp89(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, 0x5F);
        wk->vel_x = 0x40000;
        wk->acc_x = 0x1000;
        wk->vel_y = 0x48000;
        wk->acc_y = -0x5000;
        rate_x_dir(wk);
    }
}

void pl04_sp8a();
void pl04_sp8a(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x29);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl04_sp8b();
void pl04_sp8b(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        wk->opp_dir ^= 1;
        pl_to_normal(wk);
    }
}

void pl04_sp8c();
void pl04_sp8c(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
    }
}

void pl04_sp8d();
void pl04_sp8d(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x2B);
        catch_dm_calc(wk, 0x60);
        CpSnd_cm_vo_Req(wk, 0x35);
        CpSnd_cm_vo_Req(wk, 5);
        CpSnd_pl_vo_Req(wk, 0x23);
        ef_sp_gr_hit_set(wk, -0x40, 0);
    }
}

void pl04_sp8e();
void pl04_sp8e(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 3) {
        wk->frm_03 = 0;
        wk->step = 3;
        catch_out(wk, 0x61);
        wk->vel_x = -0x40000;
        wk->acc_x = 0x1000;
        wk->vel_y = 0x48000;
        wk->acc_y = -0x5000;
        rate_x_dir(wk);
    }
}

extern void (*pl04_sp9_tbl__938[])();
void pl04_sp9();
void pl04_sp9(PLW *wk) {
    pl04_sp9_tbl__938[wk->step]();
}

void pl04_sp90(PLW *wk) {
    wk->step += 1;
    wk->strength = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x30);
}

void pl04_sp91(PLW *wk);
void pl04_sp91(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        pshl04_set(wk, 0, 0);
    }
    sp6_pos_sub(wk);
}


void pl04_sp92(PLW *wk);
void pl04_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 4) {
        wk->step += 1;
    }
    sp6_pos_sub(wk);
}


extern void (*pl04_nage_tbl__963[2])();
void pl04_nage();
void pl04_nage(PLW *wk) {
    pl04_nage_tbl__963[wk->step](wk);
    catch_hosei0(wk);
}

void pl04_nage_int();
void pl04_nage_int(PLW *wk) {
    wk->step += 1;
    wk->unk_3C5[0] = 0;
    CpSnd_pl_vo_Req(wk, 8);
    if (wk->unk_1DA[2] == 0) {
        wk->dir = (s8) wk->opp_dir;
        if (wk->lever_act & 4) {
            wk->unk_020 = 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x2C);
            return;
        }
        wk->dir ^= 1;
        wk->unk_020 = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x2D);
        return;
    }
    wk->unk_020 = 2;
    pl_char_set(wk, ANIM_KIND_SP, 0x2E);
    wk->wait_timer = 0xB4;
    wk->timer = 0;
    wk->timer2 = 0;
}

extern void (*pl04_nage_mov_tbl__978[])();
void pl04_nage_mov();
void pl04_nage_mov(PLW *wk) {
    pl04_nage_mov_tbl__978[wk->unk_020]();
}
