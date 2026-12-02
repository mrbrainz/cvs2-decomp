#include "common.h"
#include "plw.h"
void pl1c_win0();
void pl1c_sp12();
#include "m2c.h"
void pl1c_special();
extern void (*pl1c_appear_tbl__81[])();
void pl1c_appear();
void pl1c_win5();
s32 efct1c_set();
void pl1c_init();
void em1c_special();

void pl1c_init(PLW *wk) {
    efct1c_set();
}

extern void (*pl1c_win_tbl__42[])();
void pl1c_win();
void pl1c_win(PLW *wk) {
    pl1c_win_tbl__42[wk->step]();
}

void pl1c_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl1c_win1();
void pl1c_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038F8E0[];
void pl1c_win2();
void pl1c_win2(PLW *wk) {
    wk->step += 1;
    wk->wait_timer = 0x4B0;
    if (Sys->unk_03B[0xE0] == 1) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x2E);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038F8E0 + wk->win_pose) + 0x2C);
}

s16 pl_speech(PLW *, s8);
void pl1c_win3();
void pl1c_win3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->wait_timer = pl_speech(wk, wk->frm_03);
        wk->frm_03 = 0;
    }
}

void pl1c_win4();
void pl1c_win4(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->wait_timer - 1;
    wk->wait_timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
    }
}

void pl1c_win5(PLW *wk) {
    score_wait_wait(wk);
}

void pl1c_appear(PLW *wk) {
    pl1c_appear_tbl__81[wk->step]();
}

void pl1c_appear0(PLW *wk);
void pl1c_appear0(PLW *wk) {
    PLW *temp_a1;
    s8 temp_v1;

    temp_a1 = wk->opp;
    wk->step += 1;
    temp_v1 = temp_a1->char_id;
    if (temp_v1 == 11) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x50);
    } else if (temp_v1 == 19) {
        wk->step = 2;
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
    } else if (temp_v1 == 33) {
        wk->step = 5;
        wk->wait_timer = 0x8C;
        pl_char_set(wk, ANIM_KIND_SYS, 0x2F);
    } else {
        if (wk->slot == Sys->unk_03B[0xD6]) {
            pl_to_normal();
        } else if (Rnd() & 1) {
            pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        } else {
            pl_char_set(wk, ANIM_KIND_SYS, 0x52);
        }
    }
}

void pl1c_appear1();
void pl1c_appear1(PLW *wk) {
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

void pl1c_appear2();
void pl1c_appear2(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if (wk->frm_02 != 0) {
            pl_rate_add_y();
            if (wk->frm_02 == 1) {
                wk->frm_02 = 2;
                wk->air_flag = 1;
                ef_jmp_set(wk);
                wk->vel_y = 0x66666;
                wk->acc_y = -0xA3D7;
            }
            if (wk->frm_02 == 3) {
                wk->frm_02 = 2;
                land_pos_set(wk);
                wk->air_flag = 0;
                ef_gr_set(wk, 0, 0);
                CpSnd_cm_vo_Req(wk, 0x40);
            }
        }
        if (wk->frm_03 != 0) {
            wk->step += 1;
            wk->wait_timer = pl_speech(wk, wk->frm_03);
            wk->frm_03 = 0;
        }
        pl_char_move(wk);
    }
}

void pl1c_appear3();
void pl1c_appear3(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl1c_appear4();
void pl1c_appear4(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step = 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x53);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl1c_nk_tbl__139[])();
extern void (*pl1c_np_tbl__138[2])();
extern void (*pl1c_sk_tbl__141[2])();
extern void (*pl1c_sp_tbl__140[2])();
void pl1c_atck();
void pl1c_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl1c_np_tbl__138[wk->step]();
            return;
        }
        pl1c_nk_tbl__139[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl1c_sp_tbl__140[wk->step]();
        return;
    }
    pl1c_sk_tbl__141[wk->step]();
}

void pl1c_nml_p00();
void pl1c_nml_p00(void *arg0, s32 arg1) {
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

void pl1c_nml_k00();
void pl1c_nml_k00(PLW *wk) {
    u8 temp_a2;

    wk->step += 1;
    temp_a2 = wk->strength;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (wk->target_dist < 0x2C) {
            pl_atck_nml((s32) wk, NML_ANIM_CLOSE_LK);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_FAR_LK);
        break;
    case 1:
        if (wk->lever_act & 4) {
            wk->step = 2;
            pl_atck_nml((s32) wk, 0x1E);
            break;
        }
        if (wk->target_dist < 0x30) {
            pl_atck_nml((s32) wk, NML_ANIM_CLOSE_MK);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_FAR_MK);
        break;
    case 2:
        if (wk->target_dist < 0x34) {
            pl_atck_nml((s32) wk, NML_ANIM_CLOSE_HK);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_FAR_HK);
        break;
    }
}

void pl1c_nml_k02();
void pl1c_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x48000;
        wk->acc_x = -0x1800;
        wk->vel_y = 0x48000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk, 1, 0x48000);
        ef_jmp_set(wk);
    }
}

void pl1c_nml_k03();
void pl1c_nml_k03(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        CpSnd_cm_vo_Req(wk, 0x40);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_NML, 0x1F);
    }
}

void pl1c_sit_p00();
void pl1c_sit_p00(PLW *wk) {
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

void pl1c_sit_k00();
void pl1c_sit_k00(PLW *wk) {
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

void pl1c_jatck_set(PLW *wk);
void pl1c_jatck_set(PLW *wk) {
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

s32 cmd_gc1c_ck();
static s32 com_sp_haou_ck_00224890(s32 arg0);
static s32 com_sp_hien_k_ck(PLW *arg0);
static s32 com_sp_hien_p_ck(s32 arg0);
static s32 com_sp_hyaku_ck(s32 arg0);
static s32 com_sp_koou_ck(s32 arg0);
static s32 com_sp_kuuga_ck(s32 arg0);
s32 com_sp_provoke_ck_00224820(s32);
static s32 com_sp_raiou_ck(s32 arg0);
static s32 com_sp_saiha_ck(s32 arg0);
static s32 com_sp_ukuuga_ck(s32 arg0);
void pl1c_special_ck();
void pl1c_special_ck(s32 arg0) {
    if ((com_sp_hien_k_ck((PLW *) arg0) == 0) && (com_sp_hien_p_ck(arg0) == 0) && (com_sp_haou_ck_00224890(arg0) == 0) && (com_sp_hyaku_ck(arg0) == 0) && (com_sp_ukuuga_ck(arg0) == 0) && (com_sp_kuuga_ck(arg0) == 0) && (com_sp_saiha_ck(arg0) == 0) && (com_sp_koou_ck(arg0) == 0) && (com_sp_raiou_ck(arg0) == 0) && (com_sp_provoke_ck_00224820(arg0) == 0)) {
        cmd_gc1c_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc1c_ck(s32 arg0) {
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

static s32 com_sp_hyaku_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_63214k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 com_sp_ukuuga_ck(s32 arg0) {
    s32 s1 = arg0;
    s8 *s0 = (s8 *)(s1 + 0x3C0);
    s8 *a1 = (s8 *)(s1 + 0x2E8);
    if (M2C_FIELD(arg0, s8 *, 4) == 1) {
        if (M2C_FIELD(arg0, s8 *, 5) == 0) {
            if ((M2C_FIELD(arg0, s8 *, 6) == 7) && (M2C_FIELD(arg0, u16 *, 0x200) == 4) && (M2C_FIELD(arg0, u8 *, 0x142) == 2) && (M2C_FIELD(arg0, s8 *, 7) >= 2)) {
                if ((cmd_623p_check(arg0, a1) == 1) && (M2C_FIELD(arg0, u16 *, 0x4FE) & 0x400) && (land_pos_ck(arg0) != 1)) {
                    s0[1] = 1;
                    return 1;
                }
            }
        }
    }
    return 0;
}

static s32 com_sp_kuuga_ck(s32 arg0) {
    s8 *temp_s0;
    s32 temp_s1;

    temp_s1 = arg0 + 0x2E0;
    temp_s0 = (s8 *) (arg0 + 0x3C0);
    if (cmd_623p_check(arg0, temp_s1) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s1);
            temp_s0[1] = 0;
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_koou_ck(s32 arg0) {
    s32 *temp_s0;

    temp_s0 = (s32 *) (arg0 + 0x2C8);
    if (cmd_236p_check((PLW *) arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck((PLW *) arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_raiou_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C0);
    if (cmd_236k_check((PLW *)arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((PLW *)arg0) == 1)) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_saiha_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_214p_check((PLW *)arg0, temp_s0) == 1 &&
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

s32 cmd_start_check();
s32 com_sp_provoke_ck_00224820(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 cmd_641236p_check(PLW *, s8 *);
static s32 com_sp_haou_ck_00224890(s32 arg0) {
    s32 input_result;
    s8 *temp_s1;

    temp_s1 = (void *) ((s32)arg0 + 0x2F8);
    input_result = cmd_641236p_check((PLW *)arg0, temp_s1);
    if (input_result == 1) {
        if ((M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_hien_p_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *)(arg0 + 0x300);
    if (cmd_23623p_check((PLW *)arg0, temp_s0) == 1) {
        if ((super_ck((PLW *)arg0) == 1) && (super_ok_ck((PLW *)arg0) == 1)) {
            pl_super_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(PLW *, s32);
static s32 com_sp_hien_k_ck(PLW *arg0) {
    s32 temp_s0;

    temp_s0 = (s32) ((u8 *) arg0 + 0x308);
    if (cmd_2363214k_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_YUR_FLYING_PHOENIX_KICK;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 em1c_special_ck();
s32 em1c_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 6:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 3:
    case 4:
    case 5:
        return 1;
    case 0:
    case 1:
    case 2:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return 1;
        }
        break;
    case 7:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return em_super_ck();
        }
        break;
    case 8:
    case 9:
        return em_super_ck();
    }
    return 0;
}

void em1c_special(PLW *wk) {
    pl1c_special(wk);
}

extern void (*pl1c_sp_tbl__421[])();
void pl1c_special(PLW *wk) {
    pl1c_sp_tbl__421[(u16) wk->sp_id]();
}

extern void (*pl1c_sp0_tbl__426[])();
void pl1c_sp0();
void pl1c_sp0(PLW *wk) {
    pl1c_sp0_tbl__426[wk->step]();
}

void pl1c_sp00();
void pl1c_sp00(PLW *wk) {
    u8 temp_v1;

    CpSnd_cm_vo_Req(wk, 0x3C);
    wk->step += 1;
    wk->air_flag = 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_y = 0x48000;
        wk->acc_y = -0x3C00;
block_10:
        break;
    case 1:
        wk->vel_y = 0x50000;
        wk->acc_y = -0x3E00;
        goto block_10;
    case 2:
        wk->vel_y = 0x58000;
        wk->acc_y = -0x4000;
        goto block_10;
    }
    ef_jmp_set(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

void pl1c_sp01();
void pl1c_sp01(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_rate_add_y();
    }
    if (wk->vel_y <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
    }
    pl_char_move(wk);
}

void pl1c_sp02();
void pl1c_sp02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pshl1c_00_set(wk, (wk->strength + 3) & 0xFF);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
    }
}

void pl1c_sp03();
void pl1c_sp03(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        CpSnd_cm_vo_Req(wk, 0x40);
        ef_gr_set(wk, 0, 0);
        wk->frm_time = 1;
        pl_char_move(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl1c_sp1_tbl__464[])();
void pl1c_sp1();
void pl1c_sp1(PLW *wk) {
    pl1c_sp1_tbl__464[wk->step]();
}

void pl1c_sp10();
void pl1c_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
}

void pl1c_sp11();
void pl1c_sp11(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        pshl1c_00_set(wk, (wk->strength + 6) & 0xFF);
    }
    pl_char_move(wk);
}

void pl1c_sp12(PLW *wk) {
    if (wk->shell == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern void (*pl1c_sp2_tbl__485[])();
void pl1c_sp2();
void pl1c_sp2(PLW *wk) {
    pl1c_sp2_tbl__485[wk->step]();
}

void pl1c_sp20();
void pl1c_sp20(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
}

M2C_UNK pshl1c_00_set(PLW *, s32);
void pl1c_sp21();
void pl1c_sp21(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        pshl1c_00_set(wk, (wk->strength + 9) & 0xFF);
    }
}

void pl1c_sp22();
void pl1c_sp22(PLW *wk) {
    if (wk->shell == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
    }
    pl_char_move(wk);
}

extern void (*pl1c_sp3_tbl__506[])();
void pl1c_sp3();
void pl1c_sp3(PLW *wk) {
    pl1c_sp3_tbl__506[wk->step]();
}

void pl1c_sp30(PLW *wk);
void pl1c_sp30(PLW *wk) {
    u8 *p = wk->unk_3C0;

    wk->step += 1;
    switch (wk->strength) {
    case 0:
        wk->vel_x = (wk->dir != 0) ? 0x60000 : -0x60000;
        wk->acc_x = (wk->dir != 0) ? 0 : 0;
        p[0] = 0x14;
        break;
    case 1:
        wk->vel_x = (wk->dir != 0) ? 0x60000 : -0x60000;
        wk->acc_x = (wk->dir != 0) ? 0 : 0;
        p[0] = 0x20;
        break;
    case 2:
        wk->vel_x = (wk->dir != 0) ? 0x60000 : -0x60000;
        wk->acc_x = (wk->dir != 0) ? 0 : 0;
        p[0] = 0x2C;
        break;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
    ef_smoke_dash_set(wk, (u8) wk->dir);
}

M2C_UNK ef_phit_spe_set(PLW *, M2C_UNK, M2C_UNK);
void pl1c_sp31(PLW *wk);
void pl1c_sp31(PLW *wk) {
    s32 temp_a0;
    u8 *cnt = (u8 *)&wk->unk_3C0[0];

    if (wk->frm_03 == 0) {
        pl_rate_add_x();
    }
    if (wk->hit_flag == 1) {
        ok_catch(wk);
        pl_catch_sd(wk);
        wk->step = 3;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
        wk->timer = wk->strength + 2;
        ef_phit_spe_set(wk, -0x32, 0x3C);
        return;
    }
    if ((--(*cnt) == 0) || (wk->hit_flag < 0) || ((temp_a0 = wk->dir) == 0 && (u8)wk->wall_edge == 1) || (temp_a0 == 1 && (u8)wk->wall_edge == 2)) {
        wk->step += 1;
        ef_smoke_dash_set(wk, (u8) wk->dir);
        if (wk->hit_flag < 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -(wk->vel_x / 30);
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1B);
            wk->air_flag = 1;
            wk->vel_y = 0x66666;
            wk->acc_y = -0x6D3A;
            wk->vel_x = (wk->dir != 0) ? -0x22222 : 0x22222;
            wk->acc_x = 0;
        } else {
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
            wk->acc_x = -(wk->vel_x / 20);
            wk->vel_y = 0;
            wk->acc_y = 0;
        }
    } else {
        pl_char_move(wk);
    }
}

void pl1c_sp32();
void pl1c_sp32(PLW *wk) {
    s8 temp_a0;

    temp_a0 = wk->dir;
    if (temp_a0 == 0) {
        if ((u8) wk->wall_edge != 1) {
            goto block_3;
        }
        goto block_6;
    }
block_3:
    if ((temp_a0 == 1) && ((u8) wk->wall_edge == 2)) {
block_6:
        wk->step = 5;
        pl_char_set(wk, ANIM_KIND_SP, 0x60);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
        if (wk->air_flag != 0) {
            pl_rate_add_y(wk);
            if (land_pos_ck((s32) wk) == 1) {
                wk->step = 5;
                pl_char_set(wk, ANIM_KIND_SP, 0x60);
                wk->air_flag = 0;
                land_pos_set(wk);
                ef_gr_set(wk, 0, 0);
            }
        }
    }
    if ((s8) wk->frm_flags < 0) {
        wk->air_flag = 0;
        wk->step = 5;
        pl_char_set(wk, ANIM_KIND_SP, 0x60);
        land_pos_set(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1c_sp33();
void pl1c_sp33(PLW *wk) {
    s16 temp_v1_2;
    s8 temp_v1;

    pl_char_move(wk);
    catch_hosei0(wk);
    temp_v1 = wk->frm_02;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 != 2) {
            catch_dm_calc(wk, wk->strength + 0x55);
            ef_phit_spe_set(wk, -0x1F, 0x4E);
        } else {
            ef_phit_spe_set(wk, -0x1F, 0x4E);
        }
        wk->frm_02 = 0;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v1_2 = wk->timer - 1;
        wk->timer = temp_v1_2;
        if ((s16) temp_v1_2 <= 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
        }
    }
}

M2C_UNK catch_dm_calc(PLW *, s32);
void pl1c_sp34();
void pl1c_sp34(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    catch_hosei0(wk);
    temp_v1 = wk->frm_02;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 != 2) {
            catch_dm_calc(wk, wk->strength + 0x55);
            ef_phit_spe_set(wk, -0x1F, 0x4E);
        } else {
            ef_phit_spe_set(wk, -0x1F, 0x4E);
        }
        wk->frm_02 = 0;
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x58);
        ef_phit_spe_set(wk, -0x1F, 0x4E);
    }
}

extern void (*pl1c_sp4_tbl__606[])();
void pl1c_sp4();
void pl1c_sp4(PLW *wk) {
    pl1c_sp4_tbl__606[wk->step]();
}

void pl1c_sp40(PLW *wk);
void pl1c_sp40(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = (wk->dir != 0) ? 0x40000 : -0x40000;
        wk->acc_x = (wk->dir != 0) ? -0x1000 : 0x1000;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x6000;
block_7:;
        break;
    case 1:
        wk->vel_x = (wk->dir != 0) ? 0x44000 : -0x44000;
        wk->acc_x = (wk->dir != 0) ? -0x1000 : 0x1000;
        wk->vel_y = 0x6C000;
        wk->acc_y = -0x6000;
        goto block_7;
    case 2:
        wk->vel_x = (wk->dir != 0) ? 0x48000 : -0x48000;
        wk->acc_x = (wk->dir != 0) ? -0x1000 : 0x1000;
        wk->vel_y = 0x70000;
        wk->acc_y = -0x6000;
        goto block_7;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
}

void pl1c_sp41();
void pl1c_sp41(PLW *wk) {
    s8 temp_v0;

    if (wk->frm_02 != 0) {
        wk->air_flag = 1;
        ef_jmp_set(wk);
        wk->frm_02 = 0;
        CpSnd_cm_vo_Req(wk, 0x21);
    }
    temp_v0 = wk->frm_03;
    if (temp_v0 != 0) {
        if ((s8) temp_v0 == 2) {
            pl_rate_add_x(wk);
        } else {
            pl_rate_add(wk);
        }
        if (wk->vel_x == 0) {
            wk->acc_x = 0;
        }
        if (wk->vel_y <= 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
        }
    }
    pl_char_move(wk);
    if (wk->frm_03 == 3) {
        wk->frm_03 = 2;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x10;
        } else {
            wk->pos_x = wk->pos_x - 0x10;
        }
    }
}

void pl1c_sp42();
void pl1c_sp42(PLW *wk) {
    pl_rate_add();
    if (wk->vel_x == 0) {
        wk->acc_x = 0;
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x27);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

void pl1c_sp43(PLW *wk);
void pl1c_sp43(PLW *wk) {
    u8 *p = (u8 *)&wk->unk_3C0;
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
    }
    pl_char_move(wk);
    if ((wk->is_cpu == 0) && (p[1] != 0)) {
        pl_special_set(wk);
        wk->sp_id = SP_YUR_YURI_DOUBLE_UPPERS;
        wk->atck_flag = 1;
        wk->strength = 2;
    }
}

extern void (*pl1c_sp5_tbl__677[])();
void pl1c_sp5();
void pl1c_sp5(PLW *wk) {
    pl1c_sp5_tbl__677[wk->step]();
}

void pl1c_sp50();
void pl1c_sp50(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->vel_x = 0x20000;
    wk->acc_x = 0;
    wk->vel_y = 0x80000;
    wk->acc_y = -0x4000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x2A);
}

void pl1c_sp51();
void pl1c_sp51(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->air_flag = 1;
        ef_jmp_set(wk);
        wk->frm_02 = 0;
        CpSnd_cm_vo_Req(wk, 0x21);
    }
    if (wk->frm_03 != 0) {
        pl_rate_add(wk);
        if (wk->vel_y <= 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x2B);
        }
    }
    pl_char_move(wk);
}

void pl1c_sp52();
void pl1c_sp52(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x2C);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl1c_sp6_tbl__703[2])();
void pl1c_sp6();
void pl1c_sp6(PLW *wk) {
    pl1c_sp6_tbl__703[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl1c_sp60();
void pl1c_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x2D);
}

extern void (*pl1c_sp7_tbl__712[])();
void pl1c_sp7();
void pl1c_sp7(PLW *wk) {
    pl1c_sp7_tbl__712[wk->step]();
}

M2C_UNK combo_calc();
void pl1c_sp70();
void pl1c_sp70(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2E);
}

void pl1c_sp71();
void pl1c_sp71(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xD, 0x35);
    }
    pl_char_move(wk);
}

M2C_UNK shl_super_time_set();
void pl1c_sp72();
void pl1c_sp72(PLW *wk) {
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set();
    }
    pl_char_move(wk);
}

void pl1c_sp73();
void pl1c_sp73(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->timer = 0x23;
        pshl1c_00_set(wk, (s32) wk->strength);
    }
    pl_char_move(wk);
}

void pl1c_sp74();
void pl1c_sp74(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x31);
    }
}

extern void (*pl1c_sp8_tbl__745[])();
void pl1c_sp8();
void pl1c_sp8(PLW *wk) {
    pl1c_sp8_tbl__745[wk->step]();
}

void pl1c_sp80();
void pl1c_sp80(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->vel_x = 0x80000;
    wk->acc_x = -0x8000;
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x32);
}

void pl1c_sp81();
void pl1c_sp81(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x10, 0x3D);
    }
    pl_char_move(wk);
}

extern s32 pl1c_sp82_tbl__760[][2];
void pl1c_sp82(PLW *wk);
void pl1c_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 < 0) {
        wk->step++;
        wk->acc_x = -0x8000;
        wk->acc_y = -0x6000;
        wk->vel_x = pl1c_sp82_tbl__760[wk->strength][0];
        wk->vel_y = pl1c_sp82_tbl__760[wk->strength][1];
        return;
    }

    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->vel_x = 0x80000;
        wk->acc_x = -0x8000;
    }

    if (wk->frm_03 == 0) {
        if ((u8)wk->unk_1A3[1] != 0) {
            wk->unk_1A3[1] = 0;
            super_time_set(wk);
            ef_smoke_attack_set(wk, 0x10);
        }
        pl_rate_dir_x(wk);
        if (wk->vel_x < 0) {
            wk->vel_x = 0;
            wk->acc_x = 0;
        }
    }
}

void pl1c_sp83();
void pl1c_sp83(PLW *wk) {
    if (wk->vel_x < 0) {
        wk->step += 1;
    } else {
        if (wk->frm_03 == 0) {
            if (wk->air_flag == 0) {
                wk->air_flag = 1;
                ef_jmp_set(wk);
                if (wk->strength == 1) {
                    CpSnd_pl_vo_Req(wk, 0x22);
                }
                CpSnd_cm_vo_Req(wk, 0x21);
                CpSnd_cm_vo_Req(wk, 0x3C);
            }
            pl_rate_add_y(wk);
        }
        pl_rate_dir_x(wk);
    }
    pl_char_move(wk);
}

void pl1c_sp84();
void pl1c_sp84(PLW *wk) {
    pl_rate_add_y();
    if (wk->vel_y < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x35);
    }
    pl_char_move(wk);
}

void pl1c_sp85();
void pl1c_sp85(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x38);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl1c_sp9_tbl__805[])();
void pl1c_sp9();
void pl1c_sp9(PLW *wk) {
    pl1c_sp9_tbl__805[wk->step]();
}

void pl1c_sp90();
void pl1c_sp90(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3B);
}

void pl1c_sp91();
void pl1c_sp91(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x10, 0x3D);
    }
    pl_char_move(wk);
}

void pl1c_sp92(PLW *wk);
void pl1c_sp92(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->timer = 0x1E;
        wk->vel_x = (wk->dir != 0) ? 0x80000 : -0x80000;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3E);
        CpSnd_pl_vo_Req(wk, 0x29);
        ef_smoke_dash_set(wk, (u8) wk->dir);
    }
    pl_char_move(wk);
}

void pl1c_sp93(PLW *wk);
void pl1c_sp93(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v0_2;
    s8 temp_v0;

    if (wk->frm_03 != 0) {
        pl_char_move(wk);
        return;
    }
    pl_rate_add_x();
    temp_v0 = wk->hit_flag;
    if (temp_v0 < 0) {
        wk->step = 6;
        wk->air_flag = 1;
        wk->vel_x = (wk->dir != 0) ? -0x38000 : 0x38000;
        wk->vel_y = 0x68000;
        wk->acc_y = -0x5800;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x41);
        ef_jmp_set(wk);
        return;
    }
    if (temp_v0 != 0) {
        temp_s1 = wk->opp;
        wk->step += 1;
        ok_catch(wk);
        temp_s1->air_flag = 0;
        temp_s1->down_flag = 0;
        temp_s1->crouch = 0;
        wk->invuln_flag = 1;
        switch (wk->strength) {
        case 0:
            wk->timer = 3;
            break;
        case 1:
            wk->timer = 5;
            break;
        case 2:
            wk->timer = 7;
            break;
        }
        wk->air_flag = 1;
        wk->vel_y = 0x1800;
        wk->acc_y = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x44);
        ef_jmp_set(wk);
        catch_hosei0(wk);
        catch_out(wk, 0x51);
    } else {
        temp_v0_2 = wk->timer - 1;
        wk->timer = temp_v0_2;
        if ((s16) temp_v0_2 <= 0) {
            wk->step = 7;
            wk->acc_x = (wk->dir != 0) ? -0xAAAA : 0xAAAA;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x47);
        }
    }
    pl_char_move(wk);
}

void pl1c_sp94(PLW *wk);
void pl1c_sp94(PLW *wk) {
    s16 temp_v0;

    pl_rate_add_y();
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 <= 0) {
            if (wk->strength == 2) {
                wk->step = 8;
                wk->vel_x = (wk->dir != 0) ? -0x18000 : 0x18000;
                pl_char_set(wk, ANIM_KIND_SP, 0x4A);
                wk->vel_y = 0x6C000;
                wk->acc_y = -0x6C00;
            } else {
                wk->step += 1;
                wk->pos_fx_y += 0x200000;
                wk->vel_x = (wk->dir != 0) ? -0x3C000 : 0x3C000;
                wk->vel_y = 0x7B6DB;
                wk->acc_y = -0x8D0F;
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4B);
            }
        }
    }
    pl_char_move(wk);
}

void pl1c_sp95();
void pl1c_sp95(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 7;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->acc_x = 0;
        wk->vel_x = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4E);
    }
    pl_char_move(wk);
}

void pl1c_sp96();
void pl1c_sp96(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->acc_y = 0;
        wk->vel_y = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x51);
    }
}

void pl1c_sp97();
void pl1c_sp97(PLW *wk) {
    pl_rate_add_x();
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1c_sp98();
void pl1c_sp98(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_rate_add_y();
    }
    if (wk->frm_02 != 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl1c_sp99();
void pl1c_sp99(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_rate_add_y();
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x54);
    }
    pl_char_move(wk);
}

void pl1c_sp9a();
void pl1c_sp9a(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->vel_x = 0;
        wk->acc_x = 0;
        CpSnd_cm_vo_Req(wk, 0x40);
        ef_gr_set(wk, 0, 0);
        pl_to_normal(wk);
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
    }
}

extern void (*pl1c_spa_tbl__913[])();
void pl1c_spa();
void pl1c_spa(PLW *wk) {
    pl1c_spa_tbl__913[wk->step]();
}

void pl1c_spa0(PLW *wk);
void pl1c_spa0(PLW *wk) {
    wk->step += 1;
    wk->vel_x = (wk->dir != 0) ? 0x40000 : -0x40000;
    wk->acc_x = (wk->dir != 0) ? -0x1000 : 0x1000;
    wk->vel_y = 0x50000;
    wk->acc_y = -0x6000;
    pl_char_set(wk, ANIM_KIND_SP, 0x5C);
}

void pl1c_spa1();
void pl1c_spa1(PLW *wk) {
    s8 temp_v0;

    if (wk->frm_02 != 0) {
        wk->air_flag = 1;
        ef_jmp_set(wk);
        wk->frm_02 = 0;
        CpSnd_cm_vo_Req(wk, 0x21);
    }
    temp_v0 = wk->frm_03;
    if (temp_v0 != 0) {
        if ((s8) temp_v0 == 2) {
            pl_rate_add_x(wk);
        } else {
            pl_rate_add(wk);
        }
        if (wk->vel_x == 0) {
            wk->acc_x = 0;
        }
        if (wk->vel_y <= 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x5D);
        }
    }
    pl_char_move(wk);
}

void pl1c_spa2();
void pl1c_spa2(PLW *wk) {
    pl_rate_add();
    if (wk->vel_x == 0) {
        wk->acc_x = 0;
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x5E);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

void pl1c_spa3();
void pl1c_spa3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl1c_jnage_tbl__965[])();
extern void (*pl1c_nage_tbl__964[])();
void pl1c_nage();
void pl1c_nage(PLW *wk) {
    if ((u8) wk->unk_1F8[0] != 0) {
        if (wk->unk_1DA[2] == 0) {
            pl1c_jnage_tbl__965[wk->step](wk);
        }
        catch_hosei0(wk);
        return;
    }
    pl1c_nage_tbl__964[wk->step](wk);
    catch_hosei0(wk);
}

void pl1c_nage0();
void pl1c_nage0(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x55);
        return;
    }
    wk->step = 3;
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x56);
}

void pl1c_nage1();
void pl1c_nage1(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_02;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 != 2) {
            CpSnd_cm_vo_Req(wk, 0x21);
        } else {
            ef_phit_set(wk, -0x1F, 0x4E);
        }
        wk->frm_02 = 0;
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x42);
    }
}

void pl1c_nage3(PLW *wk);
void pl1c_nage3(PLW *wk) {
    s32 var_v1;
    s8 temp_a0;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, 0x43);
        return;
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
        wk->frm_02 = 0;
    }
}

void pl1c_nage4(PLW *wk);
void pl1c_nage4(PLW *wk) {
    s32 var_v1;
    s8 temp_a0;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = (wk->dir != 0) ? 0 : 0;
        wk->vel_y = 0x45D17;
        wk->acc_y = -0x32C6;
        pl_char_set(wk, ANIM_KIND_SP, 0x5F);
        return;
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
        wk->frm_02 = 0;
    }
}

void pl1c_nage5();
void pl1c_nage5(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        CpSnd_cm_vo_Req(wk, 0x40);
        pl_char_set(wk, ANIM_KIND_SP, 0x58);
    }
}

void pl1c_nage6();
void pl1c_nage6(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal(wk);
    }
}

M2C_UNK pl_jump_sub();
void pl1c_jnage0();
void pl1c_jnage0(PLW *wk) {
    pl_jump_sub();
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x57);
    if (wk->vel_y > 0) {
        wk->vel_y = 0;
    }
}

M2C_UNK pl_kick1_sd(PLW *);
void pl1c_jnage1();
void pl1c_jnage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        pl_jump_sub();
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            land_pos_set(wk);
            wk->air_flag = 0;
            ef_gr_set(wk, 0, 0);
            ef_sp_gr_hit_set(wk, -0x20, 0);
            pl_down3_sd(wk);
            pl_kick1_sd(wk);
            pl_char_set(wk, ANIM_KIND_SP, 0x59);
        }
    }
    pl_char_move(wk);
}

void pl1c_jnage2(PLW *wk);
void pl1c_jnage2(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        catch_out(wk, 0x4D);
        temp_s0->dir ^= 1;
        wk->air_flag = 1;
        wk->vel_x = (wk->dir != 0) ? 0x24924 : -0x24924;
        wk->acc_x = (wk->dir != 0) ? -0xA72 : 0xA72;
        wk->vel_y = 0x49249;
        wk->acc_y = -0x29CB;
        pl_char_set(wk, ANIM_KIND_SP, 0x5A);
    }
}

void pl1c_jnage3();
void pl1c_jnage3(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        CpSnd_cm_vo_Req(wk, 0x40);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x5B);
    }
    pl_char_move(wk);
}

void pl1c_jnage4();
void pl1c_jnage4(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
    }
    pl_char_move(wk);
}
