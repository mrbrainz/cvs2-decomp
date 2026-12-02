#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl03_special();
extern void (*pl03_sp0_tbl__376[])();
void pl03_sp0();
void pl03_win2();
void pl03_win0();
void pl03_sp60();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK pl_rate_add_x();
void pl03_sp2_rate();
void pl03_appear190();
void pl03_win3();
void pl03_sp34();
s32 efct03_set();
void pl03_init();
void em03_special();

void pl03_init(PLW *wk) {
    efct03_set();
}

extern void (*pl03_win_tbl__42[])();
void pl03_win();
void pl03_win(PLW *wk) {
    pl03_win_tbl__42[wk->step]();
}

void pl03_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl03_win1();
void pl03_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl03_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, wk->win_pose + 0x2C);
}

void pl03_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern s8 stage_type;
extern void (*pl03_appear_tbl19__66[2])();
extern void (*pl03_appear_tbl__65[])();
void pl03_appear();
void pl03_appear(PLW *wk) {
    if ((wk->opp->char_id == CHAR_RUG) && (stage_type != 8)) {
        pl03_appear_tbl19__66[wk->step]();
        return;
    }
    pl03_appear_tbl__65[wk->step]();
}

void pl03_appear0();
void pl03_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl03_appear1();
void pl03_appear1(PLW *wk) {
    u32 temp_hi;

    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        temp_hi = Rnd() % 3U;
        switch (temp_hi) {                          /* irregular */
        case 0:
            pl_speech(wk, 0);
            break;
        case 1:
            pl_speech(wk, 1);
            break;
        case 2:
            pl_speech(wk, 2);
            break;
        }
        pl_char_move(wk);
    }
}

void pl03_appear2();
void pl03_appear2(PLW *wk) {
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

void pl03_appear190(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void pl03_appear191();
void pl03_appear191(PLW *wk) {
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
            pshl03_00_set(wk, 2);
            wk->frm_03 = 0;
        }
    }
}

extern void (*pl03_nk_tbl__114[])();
extern void (*pl03_np_tbl__113[2])();
extern void (*pl03_sk_tbl__116[2])();
extern void (*pl03_sp_tbl__115[2])();
void pl03_atck();
void pl03_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl03_np_tbl__113[wk->step]();
            return;
        }
        pl03_nk_tbl__114[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl03_sp_tbl__115[wk->step]();
        return;
    }
    pl03_sk_tbl__116[wk->step]();
}

void pl03_nml_p00();
void pl03_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1E;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x3A) {
                var_a1 = 4;
            } else {
                var_a1 = 5;
            }
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl03_nml_k00(PLW *wk);
void pl03_nml_k00(PLW *wk) {
    s32 saved_reg_s0;
    M2C_UNK var_s0;
    u8 temp_a1;

    var_s0 = saved_reg_s0;
    wk->step += 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {
    case 0:
        if ((wk->lever_act & 0xC) && ((u8) wk->unk_1B4[1] == 0)) {
            var_s0 = 0x21;
            wk->step = 5;
        } else {
            if (wk->target_dist < 0x30) {
                var_s0 = 6;
            } else {
                var_s0 = 7;
            }
        }
        break;
    case 1:
        if (wk->lever_act & 0xC) {
            wk->step = 2;
            var_s0 = 0x1F;
            ef_jmp_set(wk);
            if (wk->lever_act & 4) {
                wk->vel_x = 0x30000;
                wk->acc_x = -0x1800;
            } else {
                wk->vel_x = -0x30000;
                wk->acc_x = 0x1800;
            }
            rate_x_dir(wk);
            pl_rate_add_x(wk);
        } else {
            if (wk->target_dist < 0x2E) {
                var_s0 = 8;
            } else {
                var_s0 = 9;
            }
        }
        break;
    case 2:
        if ((wk->lever_act & 0xC) && (wk->target_dist < 0x48)) {
            var_s0 = 0x20;
            ef_jmp_set(wk);
        } else if (wk->target_dist < 0x36) {
            var_s0 = 0xA;
        } else {
            wk->step = 3;
            wk->air_flag = 1;
            ef_jmp_set(wk);
            wk->vel_x = 0x60000;
            wk->acc_x = -0x1000;
            wk->vel_y = 0x20000;
            wk->acc_y = -0x9C00;
            rate_x_dir(wk);
            pl_rate_add_x(wk);
            var_s0 = 0xB;
        }
        break;
    }
    pl_atck_nml(wk, var_s0);
}

void pl03_nml_k02();
void pl03_nml_k02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl03_nml_k03();
void pl03_nml_k03(PLW *wk) {
    pl_rate_add();
    if ((wk->vel_y < 0) && (land_pos_ck((s32) wk) == 1)) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->frm_time = 1;
        pl_char_move(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl03_nml_k05();
void pl03_nml_k05(PLW *wk) {
    s8 temp_a2;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->air_flag = 1;
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        wk->vel_y = 0x30000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
    }
}

void pl03_nml_k06();
void pl03_nml_k06(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if ((wk->vel_y < 0) && (land_pos_ck((s32) wk) == 1)) {
        wk->step = 4;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_NML, 0x22);
    }
}

void pl03_sit_p00();
void pl03_sit_p00(PLW *wk) {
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

void pl03_sit_k00();
void pl03_sit_k00(PLW *wk) {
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

void pl03_jatck_set(PLW *wk);
void pl03_jatck_set(PLW *wk) {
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

s32 cmd_gc03_ck();
static s32 com_cfb_ck(s32 arg0);
static s32 com_prv_ck(s32);
static s32 com_snc_ck(s32 arg0);
static s32 com_sp_sonic_ck(s32 arg0);
static s32 com_ssk_ck(PLW *arg0);
static s32 com_sss_ck(PLW *arg0);
void pl03_special_ck();
void pl03_special_ck(s32 arg0) {
    if ((com_sss_ck((PLW *) arg0) == 0) && (com_cfb_ck(arg0) == 0) && (com_sp_sonic_ck(arg0) == 0) && (com_ssk_ck((PLW *) arg0) == 0) && (com_snc_ck(arg0) == 0) && (com_prv_ck(arg0) == 0)) {
        cmd_gc03_ck(arg0);
    }
}

s32 em03_special_ck(PLW *wk);
s32 em03_special_ck(PLW *wk) {
    u16 temp_v0;

    temp_v0 = (u16) wk->sp_id;
    switch (temp_v0) {
    case 2:
    case 3:
        if (wk->air_flag == 0) {
            return em_super_ck();
        }
        break;
    case 4:
        wk->atck_flag = 0;
        /* fallthrough */
    case 0:
        if (wk->air_flag == 0) {
            return 1;
        }
        break;
    case 1:
        if ((wk->air_flag == 0) && (wk->shell_cnt == 0)) {
            return 1;
        }
        break;
    case 5:
        if ((wk->air_flag == 0) && (wk->shell_cnt == 0)) {
            return em_super3_ck();
        }
        break;
    }
    return 0;
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc03_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 6;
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

M2C_UNK combo_kick(s32, s32);
static s32 com_sss_ck(PLW *arg0) {
    s32 uninit_v0;
    s32 temp_s0;

    temp_s0 = (s32) ((u8 *)arg0 + 0x2D0);
    if (chg_1318k_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_GUI_SOMERSAULT_STRIKE;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_kick((s32) arg0, temp_s0);
            return 0;
        }
    }
    return 0;
}

M2C_UNK chg_4646k_check(s32, s32);
static s32 com_cfb_ck(s32 arg0) {
    s32 offset;
    u8 temp;

    offset = arg0 + 0x2D8;
    if (chg_4646k_check(arg0, offset) == 1) {
        if (super_ck((PLW *)arg0) == 1) {
            if (super_ok_ck((PLW *)arg0) == 1) {
                pl_super_set((PLW *)arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 3;
                temp = M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, s8 *, 0xA4) = (s8)temp;
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                combo_kick(arg0, offset);
                return 1;
            }
        }
    }
    return 0;
}

s32 super3_ck(s32);
static s32 com_sp_sonic_ck(s32 arg0) {
    u8 temp_a1;

    if (chg_4646p_check(arg0, arg0 + 0x2E8) == 1) {
        if ((M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super3_ck(arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 2;
            pl_com_all_clr(arg0, temp_a1);
            return 1;
        }
    }
    return 0;
}

extern s32 chg_28k_check(PLW *, void *);
extern void pl_sp_kick(PLW *, void *);
static s32 com_ssk_ck(PLW *arg0) {
    void *temp_s0;

    temp_s0 = (void *) ((u8 *) arg0 + 0x2C0);
    if (chg_28k_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set(arg0);
            arg0->sp_id = SP_GUI_SOMERSAULT_KICK;
            arg0->dir = arg0->opp_dir;
            arg0->atck_flag = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

extern s32 chg_46p_check();
extern s32 pl_sp_punch(PLW *, s32 *);
static s32 com_snc_ck(s32 arg0)
{
    s32 *temp_s0 = (s32 *)(arg0 + 0x2C8);

    if (chg_46p_check((PLW *)arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((PLW *)arg0) == 1)) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
static s32 com_prv_ck(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

void em03_special(PLW *wk) {
    pl03_special(wk);
}

extern void (*pl03_sp_tbl__371[])();
void pl03_special(PLW *wk) {
    pl03_sp_tbl__371[(u16) wk->sp_id]();
}

void pl03_sp0(PLW *wk) {
    pl03_sp0_tbl__376[wk->step]();
}

void pl03_sp00();
void pl03_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 0xB);
}

void pl03_sp01();
void pl03_sp01(PLW *wk) {

    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        switch (wk->strength) {
        case 0:
            wk->vel_y = 0x80000;
            break;
        case 1:
            wk->vel_y = 0x90000;
            break;
        case 2:
            wk->vel_y = 0xA0000;
            break;
        }
        wk->vel_x = 0x18000;
        wk->acc_x = 0;
        wk->acc_y = -0x6000;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl03_sp02();
void pl03_sp02(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, (wk->strength * 2) + 0xC);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_to_sit();
void pl03_sp03();
void pl03_sp03(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
    }
    pl_char_move(wk);
}

extern void (*pl03_sp1_tbl__408[])();
void pl03_sp1();
void pl03_sp1(PLW *wk) {
    pl03_sp1_tbl__408[wk->step]();
}

void pl03_sp10();
void pl03_sp10(PLW *wk) {
    wk->step += 1;
    wk->unk_196[1] = 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 8);
}

M2C_UNK pshl03_00_set(PLW *, M2C_UNK);
void pl03_sp11();
void pl03_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl03_00_set(wk, 0);
    }
}

extern void (*pl03_sp2_tbl__423[])();
void pl03_sp2();
void pl03_sp2(PLW *wk) {
    pl03_sp2_tbl__423[wk->step]();
}

M2C_UNK combo_calc();
void pl03_sp20();
void pl03_sp20(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x17);
}

void pl03_sp21();
void pl03_sp21(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xA, 0x65);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl03_sp22();
void pl03_sp22(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 >= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl03_sp23();
void pl03_sp23(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        if (wk->strength != 2) {
            wk->step = 6;
        }
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
        pl_rate_add_x(wk);
        wk->air_flag = 1;
    }
    pl_char_move(wk);
}

void pl03_sp24();
void pl03_sp24(PLW *wk) {
    pl_rate_add_x();
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x1A);
        return;
    }
    pl_char_move(wk);
}

void pl03_sp25();
void pl03_sp25(PLW *wk) {
    s8 temp_a2;

    if (wk->frm_03 == 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x50000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl03_sp26();
void pl03_sp26(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1B);
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            return;
        }
        goto block_4;
    }
block_4:
    pl_char_move(wk);
}

void pl03_sp27();
void pl03_sp27(PLW *wk) {
    s32 var_v0;
    u8 temp_v1;

    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        temp_v1 = wk->strength;
        if (temp_v1 != 2) {
            var_v0 = 0x20000;
            switch (temp_v1) {                      /* irregular */
            case 0:
                var_v0 = 0x18000;
                wk->vel_x = var_v0;
                goto block_11;
            case 1:
                wk->vel_x = var_v0;
                goto block_11;
            }
        } else {
            var_v0 = 0x28000;
            wk->vel_x = var_v0;
block_11:;
        }
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x6000;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl03_sp28();
void pl03_sp28(PLW *wk) {
    pl03_sp2_rate();
    pl_rate_add_y(wk);
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            return;
        }
        goto block_4;
    }
block_4:
    pl_char_move(wk);
}

void pl03_sp29();
void pl03_sp29(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
    }
    pl_char_move(wk);
}

void pl03_sp2_rate(PLW *wk) {
    if (wk->vel_y > 0) {
        wk->acc_y = -0x8000;
    }
    pl_rate_add_x();
}

extern void (*pl03_sp3_tbl__503[])();
void pl03_sp3();
void pl03_sp3(PLW *wk) {
    pl03_sp3_tbl__503[wk->step]();
}

void pl03_sp30();
void pl03_sp30(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x25);
}

void pl03_sp31();
void pl03_sp31(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -6, 0x5B);
    }
    pl_char_move(wk);
}

M2C_UNK ef_smoke_attack_set(PLW *, M2C_UNK);
void pl03_sp32(PLW *wk);
void pl03_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
        if (wk->dir != 0) {
            wk->vel_x = 0x30000;
        } else {
            wk->vel_x = -0x30000;
        }
        wk->vel_y = 0;
        wk->acc_x = 0;
        wk->acc_y = 0;
        ef_smoke_attack_set(wk, 0x10);
    }
}

M2C_UNK pl_jump_sub(PLW *);
void pl03_sp33();
void pl03_sp33(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    pl_jump_sub(wk);
}

void pl03_sp34(PLW *wk) {
    pl_char_move(wk);
}

extern void (*pl03_sp4_tbl__538[2])();
void pl03_sp4();
void pl03_sp4(PLW *wk) {
    pl03_sp4_tbl__538[wk->step]();
}

void pl03_sp40();
void pl03_sp40(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    if (!(Rnd() & 1)) {
        CpSnd_pl_vo_Req(wk, 0x10);
    } else {
        CpSnd_pl_vo_Req(wk, 0x11);
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x11);
}

extern void (*pl03_sp5_tbl__550[])();
void pl03_sp5();
void pl03_sp5(PLW *wk) {
    pl03_sp5_tbl__550[wk->step]();
}

void pl03_sp50();
void pl03_sp50(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->unk_196[1] = 1;
    wk->strength = 2;
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x14);
}

void pl03_sp51();
void pl03_sp51(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xC, 0x3D);
    }
    pl_char_move(wk);
}

void pl03_sp52();
void pl03_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        ef_smoke_attack_set(wk, 0x10);
    }
}

void pl03_sp53();
void pl03_sp53(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl03_00_set(wk, 1);
    }
}

void pl03_sp54();
void pl03_sp54(PLW *wk) {
    pl_char_move(wk);
    if (wk->shell == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x28);
    }
}

extern void (*pl03_sp6_tbl__583[2])();
void pl03_sp6();
void pl03_sp6(PLW *wk) {
    pl03_sp6_tbl__583[wk->step]();
}

void pl03_sp60(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x21);
}

extern void (*pl03_jnage_tbl__597[])();
extern void (*pl03_jnage_tbl_k__598[])();
extern void (*pl03_nage_tbl__596[])();
void pl03_nage();
void pl03_nage(PLW *wk) {
    if ((u8) wk->unk_1F8[0] != 0) {
        if (wk->unk_1DA[2] == 0) {
            pl03_jnage_tbl__597[wk->step]();
        } else {
            pl03_jnage_tbl_k__598[wk->step]();
        }
        catch_hosei0(wk);
        return;
    }
    pl03_nage_tbl__596[wk->step]();
    catch_hosei0(wk);
}

void pl03_nage0(PLW *wk);
void pl03_nage0(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        wk->step = 2;
        pl_char_set(wk, ANIM_KIND_SP, 0);
        wk->dir ^= 1;
    } else if (wk->unk_1DA[2] == 1) {
        wk->step = 4;
        pl_char_set(wk, ANIM_KIND_SP, 1);
    }
}

void pl03_nage1();
void pl03_nage1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl03_nage2();
void pl03_nage2(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x50);
    }
    pl_char_move(wk);
}

void pl03_nage3();
void pl03_nage3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl03_nage4();
void pl03_nage4(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_dm_calc(wk, 0x52);
        wk->unk_1B1[1] = 0;
        cam_shake_set(0U);
        ef_sp_gr_hit_set(wk, -0x70, 0);
    }
    pl_char_move(wk);
}

void pl03_nage5();
void pl03_nage5(PLW *wk) {
    if (wk->frm_03 < 0) {
        wk->step += 1;
        catch_out(wk, 0x51);
    }
    pl_char_move(wk);
}

extern s16 scroll_work[];
void pl03_jnage0(PLW *wk);
void pl03_jnage0(PLW *wk) {
    wk->step++;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 2);
    } else {
        pl_char_set(wk, ANIM_KIND_SP, 3);
    }

    if (wk->is_cpu != 0) {
        if (wk->dir != 0) {
            if (wk->pos_x > scroll_work[3]) {
                wk->dir = 0;
            }
        } else {
            if (wk->pos_x < scroll_work[3]) {
                wk->dir = 1;
            }
        }
    } else if (wk->lever2 & 8) {
        wk->dir ^= 1;
    }

    pl_char_move(wk);
}

void pl03_jnage1();
void pl03_jnage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x53);
    }
    pl_char_move(wk);
}

void pl03_jnage2(PLW *wk) {
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        pl_land_sd(wk);
        pl_to_sit(wk);
        return;
    }
    pl_char_move(wk);
}

void pl03_jnagek1();
void pl03_jnagek1(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->vel_y = 0;
    }
    pl_char_move(wk);
}

M2C_UNK catch_dm_calc(PLW *, M2C_UNK);
void pl03_jnagek2();
void pl03_jnagek2(PLW *wk) {
    pl_rate_add_y();
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            land_pos_set(wk);
            wk->air_flag = 0;
            catch_dm_calc(wk, 0x56);
            catch_dm_calc(wk, 0x55);
            pl_char_set(wk, ANIM_KIND_SP, 4);
            ef_phit_set(wk, -0x15, 0x48);
            ef_sp_gr_hit_set(wk, 0, 0);
            return;
        }
        goto block_4;
    }
block_4:
    pl_char_move(wk);
}

void pl03_jnagek3();
void pl03_jnagek3(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x54);
    }
    pl_char_move(wk);
}
