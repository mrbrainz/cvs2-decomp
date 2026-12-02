#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl00_sp3_e();
void pl00_special();
extern void (*pl00_sp0_tbl__488[])();
void pl00_sp0();
void vs10_appear0();
void vs09_appear0();
void vs01_appear0();
void pl00_win2();
void pl00_win0();
void pl00_sp80();
void pl00_win3();
void pl00_init();
void em00_special();

void pl00_init(PLW *wk) {

}

extern void (*pl00_win_tbl__42[])();
void pl00_win();
void pl00_win(PLW *wk) {
    pl00_win_tbl__42[wk->step]();
}

void pl00_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl00_win1();
void pl00_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl00_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, wk->win_pose + 0x2C);
}

void pl00_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl00_appear_tbl__65[])();
extern void (*vs01_appear_tbl__66[2])();
extern void (*vs09_appear_tbl__67[2])();
extern void (*vs10_appear_tbl__68[2])();
extern void (*vs13_appear_tbl__69[])();
void pl00_appear(PLW *wk);
void pl00_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if (temp_v1 == 1) {
        vs01_appear_tbl__66[wk->step]();
    } else if (temp_v1 == 9) {
        vs09_appear_tbl__67[wk->step]();
    } else if (temp_v1 == 16) {
        vs10_appear_tbl__68[wk->step]();
    } else if (temp_v1 == 19) {
        vs13_appear_tbl__69[wk->step]();
    } else {
        pl00_appear_tbl__65[wk->step]();
    }
}

void pl00_appear0();
void pl00_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl00_appear1();
void pl00_appear1(PLW *wk) {
    s32 temp_v0;

    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        temp_v0 = Rnd() & 1;
        switch (temp_v0) {                          /* irregular */
        case 0:
            pl_speech(wk, 1);
            break;
        case 1:
            pl_speech(wk, 2);
            break;
        }
        pl_char_move(wk);
    }
}

void pl00_appear2();
void pl00_appear2(PLW *wk) {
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

void vs01_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

void vs01_appear1();
void vs01_appear1(PLW *wk) {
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

void vs09_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x52);
}

void vs09_appear1();
void vs09_appear1(PLW *wk) {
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

void vs10_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void vs10_appear1();
void vs10_appear1(PLW *wk) {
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

void vs13_appear0(PLW *wk);
void vs13_appear0(PLW *wk) {
    wk->step += 1;
    wk->wait_timer = 0xA;
    wk->unk_1B1[1] = 1;
    if (wk->slot == 0) {
        wk->pos_x = -0x12;
    } else {
        wk->pos_x = 0x12;
    }
}

void vs13_appear1();
void vs13_appear1(PLW *wk) {
    s16 temp_a0;

    pl_char_move(wk);
    if (Sys->unk_13F[3] == 0) {
        temp_a0 = wk->wait_timer;
        wk->wait_timer = (s16) (temp_a0 - 1);
        if (temp_a0 < 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SYS, 0x10);
        }
    }
}

M2C_UNK pl_jump_sd();
void vs13_appear2();
void vs13_appear2(PLW *wk) {
    s8 temp_a2;

    if ((s8) wk->frm_flags < 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->air_flag = 1;
        wk->vel_x = -0x20000;
        wk->vel_y = 0x74000;
        wk->acc_x = 0x500;
        wk->acc_y = -0x5000;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0x14);
        pl_jump_sd(wk);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_jump_sub();
extern u8 pl_init_pos_tbl[];
void vs13_appear3(PLW *wk);
void vs13_appear3(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    u8 *temp_v0;

    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->unk_1B1[1] = 0;
        temp_v0 = pl_init_pos_tbl + (wk->slot * 0xC);
        *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)temp_v0 + 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

void vs13_appear4();
void vs13_appear4(PLW *wk) {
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

extern void (*pl00_nk_tbl__185[])();
extern void (*pl00_np_tbl__184[])();
extern void (*pl00_sk_tbl__187[2])();
extern void (*pl00_sp_tbl__186[2])();
void pl00_atck();
void pl00_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl00_np_tbl__184[wk->step]();
            return;
        }
        pl00_nk_tbl__185[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl00_sp_tbl__186[wk->step]();
        return;
    }
    pl00_sk_tbl__187[wk->step]();
}

void pl00_nml_p00(PLW *wk);
void pl00_nml_p00(PLW *wk) {
    s32 var_s0;

    wk->step += 1;
    switch (wk->strength) {
    case 0:
        if (wk->target_dist < 0x20) {
            var_s0 = 0;
        } else {
            var_s0 = 1;
        }
        break;
    case 1:
        if (wk->lever_act & 4) {
            var_s0 = 0x1E;
            wk->step = 2;
        } else {
            var_s0 = 3;
            if (wk->target_dist < 0x2E) {
                var_s0 = 2;
            }
        }
        break;
    case 2:
        if (wk->lever_act & 4) {
            wk->step = 3;
            wk->vel_x = 0xA0000;
            var_s0 = 0x21;
            wk->acc_x = -0xC000;
            rate_x_dir(wk);
        } else {
            if (wk->target_dist < 0x3A) {
                var_s0 = 4;
            } else {
                var_s0 = 5;
            }
        }
        break;
    }
    pl_atck_nml(wk, var_s0);
}

void pl00_nml_p02();
void pl00_nml_p02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_02 != 0) {
        wk->vel_x = 0x20000;
        wk->acc_x = 0;
        rate_x_dir(wk);
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl00_nml_p03();
void pl00_nml_p03(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_02 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl00_nml_k00();
void pl00_nml_k00(PLW *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_a2;

    var_a1 = arg1;
    arg0->step += 1;
    temp_a2 = arg0->strength;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (arg0->target_dist < 0x30) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
        break;
    case 1:
        if (arg0->lever_act & 4) {
            arg0->step = 2;
            arg0->vel_x = 0x36000;
            arg0->vel_y = 0x40000;
            arg0->acc_x = 0;
            arg0->acc_y = -0x6000;
            ef_jmp_set(arg0);
            rate_x_dir(arg0);
            var_a1 = 0x1F;
        } else {
            if (arg0->target_dist < 0x30) {
                var_a1 = 8;
            } else {
                var_a1 = 9;
            }
        }
        break;
    case 2:
        if (arg0->target_dist < 0x34) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl00_nml_k02();
void pl00_nml_k02(PLW *wk) {
    if (wk->frm_03 == 1) {
        pl_char_move(wk);
        return;
    }
    wk->air_flag = 1;
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 0) {
        pl_char_move(wk);
        return;
    }
    wk->step += 1;
    land_pos_set(wk);
    wk->air_flag = 0;
    ef_gr_set(wk, 0, 0);
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_NML, 0x20);
}

void pl00_nml_k03();
void pl00_nml_k03(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl00_sit_p00();
void pl00_sit_p00(PLW *wk) {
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

void pl00_sit_k00();
void pl00_sit_k00(PLW *wk) {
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

void pl00_jatck_set(PLW *wk);
void pl00_jatck_set(PLW *wk) {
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

static s32 cmd_fire_hadou_ck(s32 arg0);
s32 cmd_gc00_ck();
static s32 cmd_hadou_ck(s32 arg0);
static s32 cmd_provoke_ck(s32);
static s32 cmd_senpu_ck(s32 arg0);
static s32 cmd_sp_hadou_ck(s32);
static s32 cmd_sp_senpu_ck(PLW *arg0);
static s32 cmd_sp_syoryu_ck(s32 arg0);
static s32 cmd_syoryu_ck(PLW *pl);
void pl00_special_ck();
void pl00_special_ck(s32 arg0) {
    if ((cmd_sp_senpu_ck((PLW *) arg0) == 0) && (cmd_sp_syoryu_ck(arg0) == 0) && (cmd_sp_hadou_ck(arg0) == 0) && (cmd_syoryu_ck((PLW *) arg0) == 0) && (cmd_fire_hadou_ck(arg0) == 0) && (cmd_hadou_ck(arg0) == 0) && (cmd_senpu_ck(arg0) == 0) && (cmd_provoke_ck(arg0) == 0)) {
        cmd_gc00_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc00_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 7;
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

M2C_UNK combo_kick(PLW *, s32);
static s32 cmd_sp_senpu_ck(PLW *arg0) {
    u32 offset = (u32)arg0 + 0x2E8;
    
    if (cmd_214214k_check(arg0, offset) == 1) {
        if (super_ck(arg0) == 1) {
            if (super_ok_ck(arg0) == 1) {
                pl_super_set(arg0);
                arg0->sp_id = SP_RYU_SHINKU_TATSUMAKI_SENPUKYAKU;
                arg0->dir = (s8)arg0->opp_dir;
                arg0->atck_flag = 1;
                combo_kick(arg0, offset);
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_23623k_check(s32, s32);
s32 super3_ck(s32);
void pl_com_all_clr(s32, s32);
static s32 cmd_sp_syoryu_ck(s32 arg0) {
    s32 uninit_v0;
    u8 temp_a1;

    if (cmd_23623k_check(arg0, arg0 + 0x310) == 1) {
        if (super3_ck(arg0) == 1) {
            if (super_ok_ck((PLW *) arg0) == 1) {
                pl_super_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 0xA;
                temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                M2C_FIELD(arg0, s8 *, 0x142) = 2;
                pl_com_all_clr(arg0, (s32) temp_a1);
                return 1;
            }
        }
    }
    return 0;
}

static s32 cmd_sp_hadou_ck(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) (arg0 + 0x2E0);
    if (cmd_236236p_check((PLW *) arg0, temp_s1) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

extern s32 cmd_623p_check(PLW *pl, s32 arg1);
static s32 cmd_syoryu_ck(PLW *pl) {
    s32 temp_s0 = (s32) pl + 0x2C0;

    if (cmd_623p_check(pl, temp_s0) == 1) {
        if (pl_sp_ok_ck(pl) == 1) {
            pl_special_set(pl);
            pl->sp_id = SP_RYU_SHOURYUKEN;
            M2C_FIELD(pl, u8 *, 0xA4) = (u8) pl->opp_dir;
            M2C_FIELD(pl, s8 *, 0x1AF) = 1;
            pl_sp_punch(pl, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_fire_hadou_ck(s32 arg0) {
    s32 uninit_v0;
    s32 temp_s0;

    temp_s0 = arg0 + 0x308;
    uninit_v0 = cmd_41236p_check(arg0, temp_s0);
    if (uninit_v0 == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_hadou_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C8);
    if (cmd_236p_check((PLW *)arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((PLW *)arg0) == 1)) {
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

static s32 cmd_senpu_ck(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x2D0;
    if (cmd_214k_check(arg0, temp_s1) == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            if (pl_sp_ok_ck(arg0) == 1) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 2;
                M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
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

s32 cmd_start_check();
static s32 cmd_provoke_ck(s32 arg0) {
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

s32 em_super_ck();
s32 em_super3_ck();
s32 em00_special_ck(PLW *wk);
s32 em00_special_ck(PLW *wk) {
    switch (*(u16 *)&wk->sp_id) {
    case SP_RYU_PROVOKE:
        wk->atck_flag = 0;
        /* fallthrough */
    case SP_RYU_SHOURYUKEN:
    case SP_RYU_TATSUMAKI:
        if (wk->air_flag == 0) {
            return 1;
        }
        break;
    case SP_RYU_HADOUKEN:
    case SP_RYU_SHAKUNETSU_HADOUKEN:
        if ((wk->air_flag == 0) && (wk->shell_cnt == 0)) {
            return 1;
        }
        break;
    case 8:
        return 0;
    case SP_RYU_TATSUMAKI_AIR:
        if (wk->air_flag != 0) {
            return 1;
        }
        break;
    case SP_RYU_SHINKU_HADOUKEN:
        if ((wk->air_flag == 0) && (wk->shell_cnt == 0)) {
            return em_super_ck();
        }
        break;
    case SP_RYU_SHINKU_TATSUMAKI_SENPUKYAKU:
        if (wk->air_flag == 0) {
            return em_super_ck();
        }
        break;
    case SP_RYU_SHIN_SHOURYUKEN:
        if (wk->air_flag == 0) {
            return em_super3_ck();
        }
        break;
    }
    return 0;
}

void em00_special(PLW *wk) {
    pl00_special(wk);
}

extern void (*pl00_sp_tbl__483[])();
void pl00_special(PLW *wk) {
    pl00_sp_tbl__483[(u16) wk->sp_id]();
}

void pl00_sp0(PLW *wk) {
    pl00_sp0_tbl__488[wk->step]();
}

void pl00_sp00();
void pl00_sp00(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x40000;
        wk->vel_y = 0x50000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x60000;
        wk->vel_y = 0x70000;
        goto block_9;
    case 2:
        wk->vel_x = 0x80000;
        wk->vel_y = 0x90000;
        goto block_9;
    }
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

M2C_UNK ef_jmp_set(PLW *);
M2C_UNK pl_jump_sd();
void pl00_sp01();
void pl00_sp01(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl00_sp02();
void pl00_sp02(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl00_sp03();
void pl00_sp03(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
    }
    pl_char_move(wk);
}

extern void (*pl00_sp1_tbl__519[])();
void pl00_sp1();
void pl00_sp1(PLW *wk) {
    pl00_sp1_tbl__519[wk->step]();
}

void pl00_sp10();
void pl00_sp10(PLW *wk) {
    s32 var_s0;

    wk->step += 1;
    if ((u16) wk->sp_id == SP_RYU_HADOUKEN) {
        var_s0 = 6;
    } else {
        var_s0 = 9;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, var_s0 + wk->strength);
}

M2C_UNK pshl00_set(PLW *, M2C_UNK);
void pl00_sp11();
void pl00_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if ((u16) wk->sp_id == SP_RYU_HADOUKEN) {
            pshl00_set(wk, 0);
        } else {
            pshl00_set(wk, 1);
        }
        wk->shell_cnt += 1;
    }
}

extern void (*pl00_sp2_tbl__544[])();
void pl00_sp2();
void pl00_sp2(PLW *wk) {
    pl00_sp2_tbl__544[wk->step]();
}

void pl00_sp20();
void pl00_sp20(PLW *wk) {
    u8 temp_a0;

    wk->step += 1;
    wk->air_flag = 1;
    wk->unk_196[2] = 1;
    ef_jmp_set(wk);
    wk->vel_y = 0x40000;
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    temp_a0 = wk->strength;
    switch (temp_a0) {                              /* irregular */
    case 0:
        wk->vel_x = 0x28000;
        wk->timer = 0;
        break;
    case 1:
        wk->vel_x = 0x32000;
        wk->timer = 2;
        break;
    case 2:
        wk->vel_x = 0x3C000;
        wk->timer = 3;
        break;
    }
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0xC);
}

void pl00_sp21();
void pl00_sp21(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xD);
        return;
    }
    pl_char_move(wk);
}

void pl00_sp22();
void pl00_sp22(PLW *wk) {
    s16 temp_v0;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 < 0) {
            wk->step += 1;
            wk->vel_y = -0x2000;
            wk->acc_y = -0x6000;
            pl_char_set(wk, ANIM_KIND_SP, 0x10);
            return;
        }
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
}

void pl00_sp23();
void pl00_sp23(PLW *wk) {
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

extern void (*pl00_sp3_tbl__579[])();
void pl00_sp3();
void pl00_sp3(PLW *wk) {
    pl00_sp3_tbl__579[wk->step]();
}

void pl00_sp30(PLW *wk);
void pl00_sp30(PLW *wk) {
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
        switch (temp_v1) {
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
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x11);
}

void pl00_sp31();
void pl00_sp31(PLW *wk) {
    s16 temp_v0;

    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        pl00_sp3_e(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x10);
            return;
        }
        goto block_6;
    }
block_6:
    pl_char_move(wk);
}

void pl00_sp32();
void pl00_sp32(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        pl00_sp3_e(wk);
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

void pl00_sp33();
void pl00_sp33(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        pl00_sp3_e(wk);
        return;
    }
    pl_char_move(wk);
}

void pl00_sp3_e(PLW *wk) {
    wk->step = 4;
    land_pos_set(wk);
    pl_land_sd(wk);
    ef_gr_set(wk, 0, 0);
    wk->air_flag = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x14);
}

extern void (*pl00_sp4_tbl__638[])();
void pl00_sp4();
void pl00_sp4(PLW *wk) {
    pl00_sp4_tbl__638[wk->step]();
}

M2C_UNK combo_calc();
void pl00_sp40();
void pl00_sp40(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x1D);
}

void pl00_sp41();
void pl00_sp41(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0xD, 0x46);
    }
    pl_char_move(wk);
}

M2C_UNK shl_super_time_set(PLW *);
void pl00_sp42();
void pl00_sp42(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
    }
}

void pl00_sp43();
void pl00_sp43(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = (s8) wk->frm_flags;
    if (temp_v1 < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((temp_v1 == 0) && (wk->frm_03 != 0)) {
        wk->frm_03 = 0;
        pshl00_set(wk, (wk->strength + 2) & 0xFF);
        wk->shell_cnt += 1;
    }
}

extern void (*pl00_sp5_tbl__671[])();
void pl00_sp5();
void pl00_sp5(PLW *wk) {
    pl00_sp5_tbl__671[wk->step]();
}

void pl00_sp50();
void pl00_sp50(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->vel_x = 0;
    wk->acc_x = 0;
    wk->vel_y = 0x40000;
    wk->acc_y = -0x6000;
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x15);
}

void pl00_sp51();
void pl00_sp51(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x28, 0x1D);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl00_sp52();
void pl00_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pls00_set(void *arg0, s32 arg1);
void pl00_sp53(PLW *wk);
void pl00_sp53(PLW *wk) {
    if (wk->frm_03 == 0) {
        if (wk->air_flag == 0) {
            pls00_set(wk, 0);
            ef_jmp_set(wk);
        }
        wk->air_flag = 1;
        pl_rate_add_y(wk);
        if (wk->vel_y < 0) {
            wk->step += 1;
            wk->wait_timer = (wk->strength * 2) + 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x16);
        }
    }
    pl_char_move(wk);
}

void pl00_sp54();
void pl00_sp54(PLW *wk) {
    s16 temp_v0;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->wait_timer - 1;
        wk->wait_timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
            return;
        }
    }
    wk->pos_fx_y = (s32) (wk->pos_fx_y + 0x2000);
    pl_char_move(wk);
}

void pl00_sp55();
void pl00_sp55(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl00_sp6_tbl__717[2])();
void pl00_sp6();
void pl00_sp6(PLW *wk) {
    pl00_sp6_tbl__717[wk->step]();
}

void pl00_sp60();
void pl00_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    if (!(Rnd() & 1)) {
        CpSnd_pl_vo_Req(wk, 0x10);
    } else {
        CpSnd_pl_vo_Req(wk, 0x11);
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x1E);
}

extern void (*pl00_sp7_tbl__729[])();
void pl00_sp7();
void pl00_sp7(PLW *wk) {
    pl00_sp7_tbl__729[wk->step]();
}

void pl00_sp70();
void pl00_sp70(PLW *wk) {
    s8 temp_a3;

    temp_a3 = wk->step + 1;
    wk->step = temp_a3;
    wk->vel_x = 0x60000;
    wk->vel_y = 0x70000;
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x26);
}

void pl00_sp71();
void pl00_sp71(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl00_sp72();
void pl00_sp72(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl00_sp73();
void pl00_sp73(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x27);
    }
    pl_char_move(wk);
}

extern void (*pl00_sp8_tbl__756[2])();
void pl00_sp8();
void pl00_sp8(PLW *wk) {
    pl00_sp8_tbl__756[wk->step]();
}

void pl00_sp80(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x1F);
}

extern void (*pl00_spa_tbl__765[])();
void pl00_spa();
void pl00_spa(PLW *wk) {
    pl00_spa_tbl__765[wk->step]();
}

void pl00_spa0();
void pl00_spa0(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x20);
}

void pl00_spa1();
void pl00_spa1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x1C, 0x38);
    }
}

void pl00_spa2();
void pl00_spa2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        wk->vel_x = -0x80000;
        wk->acc_x = 0x8000;
        wk->vel_y = 0xA0000;
        wk->acc_y = -0x6000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        super_time_set(wk);
    }
}

void pl00_spa3(PLW *wk);
void pl00_spa3(PLW *wk) {
    s8 temp_a1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        if (wk->hit_flag != 1) {
            wk->step = 6;
            wk->air_flag = 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x22);
        }
    } else {
        temp_a1 = wk->frm_02;
        if (temp_a1 == 1) {
            wk->frm_02 = 0;
            wk->step += 1;
            wk->air_flag = 1;
        } else if (temp_a1 == 2) {
            wk->frm_02 = 0;
            wk->hit_flag = 0;
        }
    }
}

void pl00_spa4();
void pl00_spa4(PLW *wk) {
    pl_rate_add();
    if (wk->vel_x == 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x21);
    }
    pl_char_move(wk);
}

void pl00_spa6();
void pl00_spa6(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl00_spa7();
void pl00_spa7(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x23);
    }
    pl_char_move(wk);
}

extern void (*pl00_nage_tbl__827[])();
void pl00_nage();
void pl00_nage(PLW *wk) {
    pl00_nage_tbl__827[wk->step](wk);
    catch_hosei0(wk);
}

void pl00_nage0();
void pl00_nage0(PLW *wk) {
    wk->step += 1;
    wk->dir ^= 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x24);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x25);
}

void pl00_nage1();
void pl00_nage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x3E);
            return;
        }
        catch_out(wk, 0x3F);
        return;
    }
    pl_char_move(wk);
}

void pl00_nage2();
void pl00_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
