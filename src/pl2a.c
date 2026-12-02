#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl2a_special();
void pl2a_win0();
void pl2a_sp90();
void pl2a_sp7a();
void pl2a_sp40();
void pl2a_sp30();
extern void (*pl2a_sp3_tbl__711[])();
void pl2a_sp3();
void pl2a_sit_p01();
void pl2a_sit_k01();
void pl2a_nml_p01();
s32 pl_atck_move();
void pl2a_nml_k01();
s32 efct2a_set();
void pl2a_init();
void em2a_special();

void pl2a_init(PLW *wk) {
    wk->unk_196[0] = 1;
    efct2a_set();
}

extern void (*pl2a_win_tbl__42[])();
void pl2a_win();
void pl2a_win(PLW *wk) {
    pl2a_win_tbl__42[wk->step]();
}

void pl2a_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl2a_win1();
void pl2a_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2a_win2();
void pl2a_win2(PLW *wk) {
    wk->step += 1;
    wk->unk_1B1[1] = 1;
    pl_char_set(wk, ANIM_KIND_SYS, wk->win_pose + 0x2C);
}

extern s16 pl2a_win3_tbl__61[3];
void pl2a_win3(PLW *wk);
void pl2a_win3(PLW *wk) {
    s8 temp_a0;
    u8 temp_v1;

    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir != 0) {
            wk->pos_x += pl2a_win3_tbl__61[(s8) temp_a0];
        } else {
            wk->pos_x -= pl2a_win3_tbl__61[(s8) temp_a0];
        }
        wk->frm_02 = 0;
    }
    temp_v1 = wk->win_pose;
    switch (temp_v1) {
    case 0:
    case 3:
        if ((s8) wk->frm_flags < 0) {
            wk->step = 5;
            wk->timer = 0x24;
        }
        break;
    case 1:
    case 2:
    case 4:
    case 5:
        if (wk->frm_03 != 0) {
            wk->step += 1;
            pl_speech(wk, 4);
            wk->timer = 0x36;
        }
        break;
    }
}

void pl2a_win4();
void pl2a_win4(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1C->v;
    if (temp_v1 == 0) {
        wk->step = 6;
        pl_char_set(wk, ANIM_KIND_SYS, 0x50);
        return;
    }
    fa_wk_1C->v = (s16) (temp_v1 - 1);
}

extern s16 pl2a_win5_tbl__91[4];
void pl2a_win5(PLW *wk);
void pl2a_win5(PLW *wk) {
    s16 temp_v1;
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir != 0) {
            wk->pos_x += pl2a_win5_tbl__91[(s8) temp_a0];
        } else {
            wk->pos_x = wk->pos_x - pl2a_win5_tbl__91[(s8) temp_a0];
        }
        wk->frm_02 = 0;
    }
    temp_v1 = wk->timer;
    if (temp_v1 == 0) {
        score_wait_wait(wk);
        return;
    }
    wk->timer = temp_v1 - 1;
}

void pl2a_win6(PLW *wk);
void pl2a_win6(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step = 5;
        temp_a0 = wk->win_pose;
        switch (temp_a0) {                          /* irregular */
        case 1:
        case 4:
        case 2:
            /* fallthrough */
        case 5:
            pl_speech(wk, 5);
            wk->timer = 0x96;
            break;
        }
    }
}

extern void (*pl2a_appear_tbl__116[])();
extern void (*vs2f_appear_tbl__117[])();
void pl2a_appear();
void pl2a_appear(PLW *wk) {
    if (wk->opp->char_id == CHAR_ROL) {
        vs2f_appear_tbl__117[wk->step]();
        return;
    }
    pl2a_appear_tbl__116[wk->step]();
}

void pl2a_appear0();
void pl2a_appear0(PLW *wk) {

    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    wk->unk_1B1[1] = 1;
    if (wk->dir == 0) {
        wk->pos_x = wk->pos_x + 0x18;
    } else {
        wk->pos_x = wk->pos_x - 0x18;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl2a_appear1();
void pl2a_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

extern u8 pl2a_app_tbl__140[];
void pl2a_appear2();
void pl2a_appear2(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        wk->unk_1B1[1] = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    wk->vel_x = (((s32 *)pl2a_app_tbl__140)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
}

void vs2f_appear0();
void vs2f_appear0(PLW *wk) {

    wk->step += 1;
    wk->unk_1B1[1] = 1;
    if (wk->dir == 0) {
        wk->pos_fx_x = wk->pos_fx_x + 0xFFA6E000;
    } else {
        wk->pos_fx_x = wk->pos_fx_x + 0x592000;
    }
    wk->timer = 0x6F;
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

void vs2f_appear1();
void vs2f_appear1(PLW *wk) {
    s16 temp_v0;
    s8 temp_a2;

    if (Sys->unk_13F[3] == 0) {
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 <= 0) {
            temp_a2 = wk->step + 1;
            wk->step = temp_a2;
            wk->vel_x = -0x58000;
            wk->acc_x = 0x1000;
            wk->vel_y = 0x48000;
            wk->acc_y = -0x8000;
            rate_x_dir(wk);
            pl_char_set(wk, ANIM_KIND_SYS, 0x52);
            return;
        }
        pl_char_move(wk);
    }
}

void vs2f_appear2();
void vs2f_appear2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
    }
}

extern u8 pl_init_pos_tbl[];
void vs2f_appear3();
void vs2f_appear3(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->pos_fx_x = *(s32 *)((u8 *)pl_init_pos_tbl + (wk->slot * 0xC));
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

void vs2f_appear4();
void vs2f_appear4(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->timer = 0x28;
        wk->timer2 = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
    }
}

void vs2f_appear5();
void vs2f_appear5(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    s16 temp_v0;

    fa_wk_1E = (void *)wk;
    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v0;
    if ((s16) temp_v0 <= 0) {
        if (fa_wk_1E->v == 0) {
            pl_speech(wk, 1);
            fa_wk_1E->v = (s16) (fa_wk_1E->v + 1);
            fa_wk_1C->v = 0x20;
        } else {
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            wk->unk_1B4[0] = 0;
            wk->unk_1B1[1] = 0;
        }
    }
    pl_char_move(wk);
}

extern void (*pl2a_nk_tbl__195[])();
extern void (*pl2a_np_tbl__194[])();
extern void (*pl2a_sk_tbl__197[2])();
extern void (*pl2a_sp_tbl__196[2])();
void pl2a_atck();
void pl2a_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl2a_np_tbl__194[wk->step]();
            return;
        }
        pl2a_nk_tbl__195[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl2a_sp_tbl__196[wk->step]();
        return;
    }
    pl2a_sk_tbl__197[wk->step]();
}

void pl2a_nml_p00(void *arg0, s32 arg1);
void pl2a_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x36) {
            var_a1 = 2;
        } else {
            var_a1 = 3;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x3A) {
            var_a1 = 4;
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
        } else {
            var_a1 = 5;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl2a_nml_p01(PLW *wk) {
    pl_atck_move();
}

void pl2a_nml_p02();
void pl2a_nml_p02(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if ((wk->frm_02 != 0) && (wk->is_cpu == 0) && (wk->lever & 0x400)) {
        wk->step = 1;
        pl_atck_nml((s32) wk, 0x1E);
    }
}

void pl2a_nml_k00(void *arg0, M2C_UNK arg1);
void pl2a_nml_k00(void *arg0, M2C_UNK arg1) {
    M2C_UNK var_a1;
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
            var_a1 = 8;
        } else {
            var_a1 = 9;
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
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

void pl2a_nml_k01(PLW *wk) {
    pl_atck_move();
}

extern u8 pl2a_k02_tbl__265[];
void pl2a_nml_k02();
void pl2a_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    wk->vel_x = (((s32 *)pl2a_k02_tbl__265)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
}

void pl2a_sit_p00();
void pl2a_sit_p00(PLW *wk) {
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

void pl2a_sit_p01(PLW *wk) {
    pl_atck_move();
}

void pl2a_sit_k00();
void pl2a_sit_k00(PLW *wk) {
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

void pl2a_sit_k01(PLW *wk) {
    pl_atck_move();
}

void pl2a_jatck_set(PLW *wk);
void pl2a_jatck_set(PLW *wk) {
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

static s32 cmd_atemi_ck(PLW *arg0);
static s32 cmd_chika_ck(s32 arg0);
s32 cmd_gc2a_ck();
static s32 cmd_mizo_ck(s32 arg0);
s32 cmd_provoke_ck_00250FC0(s32);
static s32 cmd_sake_ck(s32);
s32 cmd_sp_button(PLW *wk);
static s32 cmd_sp_iai_ck(s32 arg0);
static s32 cmd_sp_kiri(PLW *arg0);
static s32 cmd_sp_ranbu_ck_00250A40(s32 arg0);
static s32 cmd_sp_touma(PLW *arg0);
static s32 cmd_touma_ck(PLW *w);
void pl2a_special_ck();
void pl2a_special_ck(s32 arg0) {
    if ((cmd_sp_button((PLW *) arg0) == 0) && (cmd_sp_touma((PLW *) arg0) == 0) && (cmd_sp_kiri((PLW *) arg0) == 0) && (cmd_sp_iai_ck(arg0) == 0) && (cmd_sp_ranbu_ck_00250A40(arg0) == 0) && (cmd_mizo_ck(arg0) == 0) && (cmd_touma_ck((PLW *) arg0) == 0) && (cmd_chika_ck(arg0) == 0) && (cmd_atemi_ck((PLW *) arg0) == 0) && (cmd_sake_ck(arg0) == 0) && (cmd_provoke_ck_00250FC0(arg0) == 0)) {
        cmd_gc2a_ck(arg0);
    }
}

static s32 cmd_sp_kiri(PLW *arg0) {
    s32 temp_s0;
    s8 temp_a1;

    temp_s0 = (s32) arg0 + 0x2E8;
    if (cmd_21416p_check(arg0, temp_s0) == 1) {
        if (super_ck(arg0) == 1) {
            temp_a1 = arg0->routine_0;
            if ((temp_a1 == 1) && (arg0->routine_1 == 0) && (arg0->routine_2 == 7) && (arg0->step >= 5) && (arg0->hit_flag == 1) && (arg0->dir != arg0->opp_dir) && (M2C_FIELD(arg0, u16 *, 0x200) == 1)) {
                pl_super_set(arg0);
                arg0->sp_id = SP_HIB_HEAVENLY_SPIRIT_OF_VICTORY;
                arg0->dir = arg0->opp_dir;
                arg0->atck_flag = 1;
                combo_punch(arg0, (s8 *) temp_s0);
                return 1;
            }
            if ((temp_a1 == 1) && (arg0->routine_1 == 0) && (arg0->routine_2 == 7) && (arg0->hit_flag == 1) && (M2C_FIELD(arg0, u16 *, 0x200) == 2)) {
                pl_super_set(arg0);
                arg0->sp_id = SP_HIB_HEAVENLY_SPIRIT_OF_VICTORY;
                arg0->dir = arg0->opp_dir;
                arg0->atck_flag = 1;
                combo_punch(arg0, (s8 *) temp_s0);
                return 1;
            }
            if (super_ok_ck(arg0) == 1) {
                pl_super_set(arg0);
                arg0->sp_id = SP_HIB_HEAVENLY_SPIRIT_OF_VICTORY;
                arg0->dir = arg0->opp_dir;
                arg0->atck_flag = 1;
                combo_punch(arg0, (s8 *) temp_s0);
                return 1;
            }
        }
    }
    return 0;
}

static s32 cmd_sp_iai_ck(s32 arg0) {
    s32 uninit_v0;
    u8 temp_a1;

    if (cmd_641236p_check(arg0, arg0 + 0x2F0) == 1) {
        if (super3_ck(arg0) == 1) {
            if (super_ok_ck((PLW *) arg0) == 1) {
                pl_super_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 0x6;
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

s32 cmd_236k_check();
static s32 cmd_sp_touma(PLW *arg0) {
    s32 temp_v0;
    temp_v0 = cmd_236k_check(arg0, (u8 *)arg0 + 0x310);
    if (temp_v0 == 1) {
        if ((arg0->routine_0 == 1) && (arg0->routine_1 == 0) && (arg0->routine_2 == 8) && (arg0->step == 5) && (arg0->hit_flag == 1) && (arg0->timer == 2) && (arg0->timer2 == 9) && ((arg0->lever_chg & 0x770) == 0x40) && (M2C_FIELD(arg0, u16 *, 0x200) == 7)) {
            arg0->step = 0xA;
            return 1;
        }
    }
    return 0;
}

s32 cmd_sp_button(PLW *wk) {
    u16 tbl0[10] = { 0, 0x100, 0x200, 0x400, 0x100, 0x200, 0x400, 0x100, 0x200, 0 };
    u16 tbl1[10] = { 0, 0x100, 0x200, 0x400, 0x10, 0x20, 0x10, 0x40, 0, 0 };
    u16 tbl2[10] = { 0, 0x100, 0x200, 0x400, 0x100, 0x200, 0x400, 0x10, 0x20, 0 };

    if (wk->routine_0 == 1 && wk->routine_1 == 0 && wk->routine_2 == 8 && wk->step == 5 &&
        wk->hit_flag != 0 && *(u16 *)&wk->sp_id == SP_HIB_GOING_MY_WAY_ROOT_1) {
        switch (wk->timer) {
        case 0:
            if (wk->timer2 == 4 && (wk->lever_trg & 0x770) == 0x10) {
                wk->step = 4;
                wk->timer = 1;
                return 0;
            }
            if (wk->timer2 == 7 && (wk->lever_trg & 0x770) == 0x10) {
                wk->step = 4;
                wk->timer = 2;
                return 0;
            }
            if ((wk->lever_trg & 0x770) == tbl0[wk->timer2] && tbl0[wk->timer2] != 0) {
                wk->step = 4;
            }
            break;
        case 1:
            if ((wk->lever_trg & 0x770) == tbl1[wk->timer2] && tbl1[wk->timer2] != 0) {
                wk->step = 4;
            }
            break;
        case 2:
            if ((wk->lever_trg & 0x770) == tbl2[wk->timer2] && tbl2[wk->timer2] != 0) {
                wk->step = 4;
            }
            break;
        }
    }
    return 0;
}

static s32 cmd_sp_ranbu_ck_00250A40(s32 arg0) {
    s32 uninit_v0;
    u8 temp_a1;

    if (cmd_632146k_check(arg0, arg0 + 0x2F8) == 1) {
        if (super3_ck(arg0) == 1) {
            if (super_ok_ck((PLW *) arg0) == 1) {
                pl_super_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 0x7;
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

static s32 cmd_sake_ck(s32 arg0) {
    if (cmd_KKK_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_touma_ck(PLW *w) {
    s32 *temp_s0 = (s32 *) ((u8 *)w + 0x2C0);
    s8 a1;

    if (cmd_236p_check(w, temp_s0) == 1) {
        a1 = w->routine_0;
        if ((a1 == 1) && (w->routine_1 == 0) && (w->routine_2 == 7) && (w->hit_flag == 1) && ((u16)w->sp_id == SP_HIB_PIERCING_MOON_POUNCE)) {
            pl_special_set(w);
            w->sp_id = SP_HIB_DISTANCE_SLASH;
            w->atck_flag = 1;
            w->timer = 0;
            pl_sp_punch(w, temp_s0);
            return 1;
        }
        if ((a1 == 1) && (w->routine_1 == 0) && (w->routine_2 == 7) && (w->step >= 5) && (w->hit_flag == 1) && (w->dir != w->opp_dir) && ((u16)w->sp_id == SP_HIB_BECKONING_SLASH)) {
            pl_special_set(w);
            w->sp_id = SP_HIB_DISTANCE_SLASH;
            w->atck_flag = 1;
            w->dir = w->opp_dir;
            w->timer = 1;
            pl_sp_punch(w, temp_s0);
            return 1;
        }
        if ((a1 == 1) && (w->routine_1 == 0) && (w->routine_2 == 8) && (w->step == 5) && (w->hit_flag == 1) && (w->timer == 0) && (w->timer2 == 9) && ((w->lever_chg & 0x770) == 0x400) && ((u16)w->sp_id == SP_HIB_GOING_MY_WAY_ROOT_1)) {
            w->step = 6;
            return 1;
        }
        if (pl_sp_ok_ck(w) == 1) {
            pl_special_set(w);
            w->sp_id = SP_HIB_DISTANCE_SLASH;
            w->dir = w->opp_dir;
            w->atck_flag = 1;
            w->timer = 0;
            pl_sp_punch(w, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_chika_ck(s32 arg0) {
    s32 *temp_s0 = (s32 *) (arg0 + 0x2C8);

    if ((cmd_214p_check((PLW *) arg0, temp_s0) == 1) &&
        (pl_sp_ok_ck((PLW *) arg0) == 1)) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 1;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, u8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *) arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_mizo_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_623k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x2;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_atemi_ck(PLW *arg0) {
    s32 temp_s0;

    temp_s0 = (s32) arg0 + 0x2D8;
    if (cmd_41236k_check(arg0, temp_s0) == 1) {
        if ((arg0->routine_0 == 1) && (arg0->routine_1 == 0) && (arg0->routine_2 == 7) && (arg0->step >= 5) && (arg0->hit_flag == 1) && (arg0->dir != arg0->opp_dir) && (M2C_FIELD(arg0, u16 *, 0x200) == 1)) {
            pl_special_set(arg0);
            arg0->sp_id = SP_HIB_MELDING_BEING_BLADE;
            arg0->dir = arg0->opp_dir;
            arg0->atck_flag = 0;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set(arg0);
            arg0->sp_id = SP_HIB_MELDING_BEING_BLADE;
            arg0->dir = arg0->opp_dir;
            arg0->atck_flag = 0;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_00250FC0(s32 arg0) {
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
s32 cmd_gc2a_ck(s32 arg0) {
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

int em2a_special_ck(PLW *wk);
int em2a_special_ck(PLW *wk) {
    switch ((u16) wk->sp_id) {
    case SP_HIB_NARROW_ESCAPE:
    case SP_HIB_PROVOKE:
        wk->atck_flag = 0;
        /* fallthrough */
    case SP_HIB_DISTANCE_SLASH:
    case SP_HIB_BECKONING_SLASH:
    case SP_HIB_PIERCING_MOON_POUNCE:
    case SP_HIB_MELDING_BEING_BLADE:
        return 1;
    case SP_HIB_HEAVENLY_SPIRIT_OF_VICTORY:
        return em_super_ck();
    case SP_HIB_NO_FEAR_FEINT:
    case SP_HIB_GOING_MY_WAY_ROOT_1:
        return em_super3_ck();
    default:
        return 0;
    }
}

void em2a_special(PLW *wk) {
    pl2a_special(wk);
}

extern void (*pl2a_sp_tbl__571[])();
void pl2a_special(PLW *wk) {
    pl2a_sp_tbl__571[(u16) wk->sp_id]();
}

extern void (*pl2a_sp0_tbl__576[2])();
void pl2a_sp0();
void pl2a_sp0(PLW *wk) {
    pl2a_sp0_tbl__576[wk->step]();
}

void pl2a_sp00(PLW *wk);
void pl2a_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    if (wk->timer == 0) {
        switch (wk->strength) {
        case 2:
            wk->unk_196[2] = 1;
            CpSnd_pl_vo_Req(wk, 0x19);
            break;
        default:
            CpSnd_pl_vo_Req(wk, 0x18);
            break;
        }
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xA);
        return;
    }
    CpSnd_pl_vo_Req(wk, 0x19);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x14);
}

void pl2a_sp01();
void pl2a_sp01(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    temp_v1 = wk->frm_02;
    if (temp_v1 != 0) {
        pls2a_set(wk, 1, ((s8) temp_v1 - 1) & 0xFF);
        wk->frm_02 = 0;
    }
}

extern void (*pl2a_sp1_tbl__601[])();
void pl2a_sp1();
void pl2a_sp1(PLW *wk) {
    wk->unk_19B[1] = 1;
    pl2a_sp1_tbl__601[wk->step]();
}

void pl2a_sp10();
void pl2a_sp10(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    super_add(wk, 4);
    wk->vel_x = 0x60000;
    wk->acc_x = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->timer = 0xA;
        wk->timer2 = 0x3C;
block_12:
        break;
    case 1:
        wk->timer = 0x14;
        wk->timer2 = 0x5A;
        goto block_12;
    case 2:
        wk->timer = 0x1E;
        wk->timer2 = 0x78;
        goto block_12;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0xD);
}

void pl2a_sp11();
void pl2a_sp11(PLW *wk) {
    s16 temp_v0;

    if (wk->frm_03 == 0) {
        pl_rate_add_x();
    }
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        if (wk->strength != 0) {
            if (wk->dir != 0) {
                wk->pos_fx_x = wk->pos_fx_x + 0x120000;
            } else {
                wk->pos_fx_x = wk->pos_fx_x + 0xFFEE0000;
            }
        }
    }
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if (((s16) temp_v0 == 0) || (wk->target_dist < 0x20)) {
        wk->step += 1;
    } else if (wk->is_cpu == 0) {
        if (!(wk->lever & 0x700)) {
            wk->timer2 = 0;
        }
    }
    pl_char_move(wk);
}

void pl2a_sp12(PLW *wk);
void pl2a_sp12(PLW *wk) {
    s16 temp_v0;

    pl_rate_add_x();
    temp_v0 = wk->timer2;
    if (temp_v0 != 0) {
        wk->timer2 = temp_v0 - 1;
    }
    if (wk->is_cpu == 0) {
        if (!(wk->lever & 0x700) || (wk->timer2 == 0)) {
            if (wk->target_dist > 0x20) {
                wk->step += 1;
                wk->acc_x = -0x2000;
                if (wk->dir == 0) {
                    wk->acc_x = -wk->acc_x;
                }
                pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
                return;
            }
            wk->step = 5;
            wk->vel_x = 0xA0000;
            wk->unk_19B[1] = 1;
            if (wk->dir == 0) {
                wk->vel_x = -wk->vel_x;
            }
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x11);
            return;
        }
        pl_char_move(wk);
        return;
    }
    if (wk->target_dist > 0x20) {
        wk->step += 1;
        wk->acc_x = -0x2000;
        if (wk->dir == 0) {
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
        return;
    }
    wk->step = 5;
    wk->vel_x = 0xA0000;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x11);
}

void pl2a_sp13();
void pl2a_sp13(PLW *wk) {
    s8 temp_v1;

    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
    }
    temp_v1 = wk->frm_02;
    if (temp_v1 != 0) {
        pls2a_set(wk, 1, ((s8) temp_v1 - 1) & 0xFF);
        wk->frm_02 = 0;
    }
}

void pl2a_sp14();
void pl2a_sp14(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

M2C_UNK pls2a_set(PLW *, M2C_UNK, M2C_UNK);
void pl2a_sp15(PLW *wk);
void pl2a_sp15(PLW *wk) {
    s32 temp_a1;
    s8 temp_v1;

    pl_rate_add_x();
    pl_char_move(wk);
    temp_v1 = wk->frm_02;
    if (temp_v1 != 0) {
        pls2a_set(wk, 1, ((s8) temp_v1 - 1) & 0xFF);
        wk->frm_02 = 0;
    }
    if (wk->frm_03 != 0) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->vel_x = 0xB0000;
        wk->acc_x = -0x8000;
        pl_rune_sd(wk, temp_a1);
    }
}

void pl2a_sp16();
void pl2a_sp16(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir_x(wk);
    if (wk->vel_x < 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
}

void pl2a_sp17();
void pl2a_sp17(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir = (s8) wk->opp_dir;
        pl_to_normal(wk);
    }
}

extern void (*pl2a_sp2_tbl__702[2])();
void pl2a_sp2();
void pl2a_sp2(PLW *wk) {
    pl2a_sp2_tbl__702[wk->step]();
}

void pl2a_sp20();
void pl2a_sp20(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 7);
}

void pl2a_sp3(PLW *wk) {
    pl2a_sp3_tbl__711[wk->step]();
}

void pl2a_sp30(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x17);
}

void pl2a_sp31();
void pl2a_sp31(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

M2C_UNK ef_pgcancel_set(PLW *, M2C_UNK, M2C_UNK);
void pl2a_sp32();
void pl2a_sp32(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    ok_catch(wk);
    pl_catch_sd(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x18);
    ef_pgcancel_set(wk, -0x32, 0x40);
}

M2C_UNK catch_hosei0(PLW *);
void pl2a_sp33();
void pl2a_sp33(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        catch_hosei0(wk);
    }
}

extern u8 pl2a_sp34_tbl__736[];
void pl2a_sp34();
void pl2a_sp34(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    wk->vel_x = (((s32 *)pl2a_sp34_tbl__736)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
    catch_hosei0(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x31);
        temp_s0->hitstop = 0;
        temp_s0->hitstop2 = 0;
    }
}

void pl2a_sp35();
void pl2a_sp35(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir = (s8) wk->opp_dir;
        temp_s0->juggle_cnt = 0;
        temp_s0->unk_240[9] = 0;
        pl_to_normal(wk);
    }
}

extern void (*pl2a_sp4_tbl__751[])();
void pl2a_sp4();
void pl2a_sp4(PLW *wk) {
    wk->unk_19B[1] = 1;
    pl2a_sp4_tbl__751[wk->step]();
}

void pl2a_sp40(PLW *wk) {
    wk->step += 1;
    wk->unk_1F2[3] = -1;
    pl_char_set(wk, ANIM_KIND_SP, 3);
}

void pl2a_sp41(PLW *wk);
void pl2a_sp41(PLW *wk) {
    s32 temp_a0_2;
    u16 temp_a0;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->is_cpu == 0) {
        if (wk->lever_trg & 0x70) {
            temp_a0 = wk->lever2;
            if ((temp_a0 & 4) == 4) {
                wk->step += 1;
                wk->vel_x = 0x60000;
                wk->acc_x = 0;
                wk->timer = 0x1E;
                if (wk->dir == 0) {
                    wk->vel_x = -wk->vel_x;
                }
                pl_char_set(wk, ANIM_KIND_SP, 4);
                ef_zanzo_set((s32) wk, 6);
                return;
            }
            if ((temp_a0 & 8) == 8) {
                wk->step = 4;
                wk->vel_x = -0x48000;
                wk->acc_x = 0x1000;
                wk->vel_y = 0x68000;
                wk->acc_y = -0x8000;
                if (wk->dir == 0) {
                    wk->vel_x = -wk->vel_x;
                    wk->acc_x = -wk->acc_x;
                }
                pl_char_set(wk, ANIM_KIND_SP, 6);
                ef_zanzo_set((s32) wk, 6);
            }
        }
    } else {
        temp_a0_2 = (u16) wk->em_arg0 & 0xF;
        switch (temp_a0_2) {                        /* irregular */
        case 1:
            wk->step += 1;
            wk->vel_x = 0x60000;
            wk->acc_x = 0;
            wk->timer = 0x1E;
            if (wk->dir == 0) {
                wk->vel_x = -wk->vel_x;
            }
            pl_char_set(wk, ANIM_KIND_SP, 4);
            ef_zanzo_set((s32) wk, 6);
            return;
        case 2:
            wk->step = 4;
            wk->vel_x = -0x48000;
            wk->acc_x = 0x1000;
            wk->vel_y = 0x68000;
            wk->acc_y = -0x8000;
            if (wk->dir == 0) {
                wk->vel_x = -wk->vel_x;
                wk->acc_x = -wk->acc_x;
            }
            pl_char_set(wk, ANIM_KIND_SP, 6);
            ef_zanzo_set((s32) wk, 6);
            break;
        }
    }
}

void pl2a_sp42(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer;
    if (temp_v0 != 0) {
        wk->timer = temp_v0 - 1;
    }
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
    if (wk->is_cpu == 0) {
        if (((wk->lever2 & 0xF) != 4) && (wk->timer == 0)) {
            wk->step += 1;
            wk->acc_x = -0x6000;
            if (wk->dir == 0) {
                wk->acc_x = -wk->acc_x;
            }
            pl_char_set(wk, ANIM_KIND_SP, 5);
        }
    } else if (wk->timer == 0) {
        wk->step += 1;
        wk->acc_x = -0x6000;
        if (wk->dir == 0) {
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, 5);
        return;
    }
}


void pl2a_sp43();
void pl2a_sp43(PLW *wk) {
    pl_rate_add_x();
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl2a_sp44();
void pl2a_sp44(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
    }
}

s32 pl_atck_ck(PLW *);
M2C_UNK pl_jatck_set(PLW *);
void pl2a_sp45();
void pl2a_sp45(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
    if (pl_atck_ck(wk) == 1) {
        pl_jatck_set(wk);
    }
}

extern void (*pl2a_sp5_tbl__830[])();
void pl2a_sp5();
void pl2a_sp5(PLW *wk) {
    wk->unk_19B[1] = 1;
    pl2a_sp5_tbl__830[wk->step]();
}

M2C_UNK combo_calc();
void pl2a_sp50();
void pl2a_sp50(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x19);
}

void pl2a_sp51();
void pl2a_sp51(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x28, 0x1D);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl2a_sp52();
void pl2a_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl2a_sp53();
void pl2a_sp53(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->timer = 0x10;
        wk->hit_flag = 0;
        wk->vel_x = 0x40000;
        wk->acc_x = 0x8000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pls2a_set(wk, 1, 6);
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
    }
}

void pl2a_sp54();
void pl2a_sp54(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;
    s16 temp_v1_2;

    temp_s0 = wk->opp;
    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->hit_flag == 1) {
        wk->step += 1;
        ok_catch(wk);
        wk->timer = 0x28;
        wk->vel_x = 0x10000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        temp_s0->air_flag = 0;
        temp_s0->down_flag = 0;
        temp_s0->crouch = 0;
        pls2a_set(wk, 1, 5);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1C);
        catch_hosei1(wk);
        temp_s0->pos_x = wk->pos_x;
        temp_v1 = wk->ground_y;
        wk->pos_y = temp_v1;
        temp_s0->pos_y = temp_v1;
        return;
    }
    temp_v1_2 = wk->timer - 1;
    wk->timer = temp_v1_2;
    if ((s16) temp_v1_2 == 0) {
        wk->step = 7;
        wk->acc_x = -0x10000;
        if (wk->dir == 0) {
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x22);
    }
}

void pl2a_sp55();
void pl2a_sp55(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    pl_rate_add_x();
    pl_char_move(wk);
    temp_v1 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        fa_wk_1C->v = 4;
        wk->vel_x = 0x120000;
        wk->acc_x = 0;
        CpSnd_pl_vo_Req(wk, 0x2D);
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1F);
    }
}

void pl2a_sp56();
void pl2a_sp56(PLW *wk) {
    s16 temp_v1;

    if ((u8) wk->wall_edge != 0) {
        wk->acc_x = 0;
        wk->vel_x = 0;
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        wk->vel_x = 0x90000;
        wk->acc_x = -0x8000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl2a_sp57();
void pl2a_sp57(PLW *wk) {
    if ((u8) wk->wall_edge != 0) {
        wk->acc_x = 0;
        wk->vel_x = 0;
    }
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        pl_rate_add_x(wk);
        return;
    }
    wk->step += 1;
}

void pl2a_sp58();
void pl2a_sp58(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir = (s8) wk->opp_dir;
        pl_to_normal(wk);
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->unk_18C[1] = 1;
        catch_out(wk, wk->strength + 0x49);
        pls2a_set(wk, 3, 0);
    }
}

extern void (*pl2a_sp6_tbl__908[])();
void pl2a_sp6();
void pl2a_sp6(PLW *wk) {
    pl2a_sp6_tbl__908[wk->step]();
}

void pl2a_sp60();
void pl2a_sp60(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x39);
}

void pl2a_sp61();
void pl2a_sp61(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x28, 0x1D);
    }
    pl_char_move(wk);
}

void pl2a_sp62();
void pl2a_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        wk->hit_flag = 0;
        super_time_set(wk);
        pls2a_set(wk, 1, 4);
    }
}

s32 dm_die_ck(PLW *, M2C_UNK);
void pl2a_sp63();
void pl2a_sp63(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    if ((wk->frm_02 != 0) && (wk->hit_flag == 1)) {
        wk->step += 1;
        ok_catch(wk);
        hibiki_mp_on0();
        sdStrVolumeSetN(0);
        pls2a_set(wk, 0, 0);
        if (dm_die_ck(wk, 0x45) != 0) {
            wk->timer2 = 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x3C);
        } else {
            wk->timer2 = 0;
            pl_char_set(wk, ANIM_KIND_SP, 0x3A);
        }
        temp_s1->air_flag = 0;
        temp_s1->down_flag = 0;
        temp_s1->crouch = 0;
        catch_hosei0(wk);
        return;
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl2a_sp64();
void pl2a_sp64(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        hibiki_mp_on1();
        temp_s0->unk_189[1] = 5;
        wk->unk_189[1] = 5;
        wk->timer = 0x48;
    }
}

void pl2a_sp65(PLW *wk);
void pl2a_sp65(PLW *wk) {
    PLW *temp_s0 = wk->opp;

    pl_char_move(wk);
    if (--wk->timer == 0) {
        wk->step++;
        wk->opp->unk_189[1] = 0;
        wk->unk_189[1] = 0;
        if (wk->timer2 != 0) {
            pl_char_set(wk, ANIM_KIND_SP, 0x3D);
        } else {
            pl_char_set(wk, ANIM_KIND_SP, 0x3B);
        }
        sdStreamFadeInN(0x1E);
        hibiki_mp_off(temp_s0);
    }
}

void pl2a_sp66();
void pl2a_sp66(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x45);
        pls2a_set(wk, 3, 0);
        if (temp_s1->vital < 0) {
            wk->routine_0 = 1;
            wk->routine_1 = 4;
            wk->routine_2 = 2;
            wk->step = 5;
            wk->timer = 0x78;
        }
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl2a_sp7_tbl__969[])();
void pl2a_sp7();
void pl2a_sp7(PLW *wk) {
    pl2a_sp7_tbl__969[wk->step]();
}

void pl2a_sp70();
void pl2a_sp70(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x26);
}

void pl2a_sp71();
void pl2a_sp71(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x20, 0x34);
    }
    pl_char_move(wk);
}

void pl2a_sp72();
void pl2a_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->vel_x = 0x80000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
        wk->timer = 0x48;
    }
}

void pl2a_sp73();
void pl2a_sp73(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    s16 temp_v1;

    fa_wk_1E = (void *)wk;
    fa_wk_1C = (void *)wk;
    pl_rate_add_x();
    pl_char_move(wk);
    temp_v1 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v1;
    if (((s16) temp_v1 == 0) || (wk->target_dist < 0x20)) {
        wk->step += 1;
        if (wk->is_cpu != 0) {
            fa_wk_1C->v = (s16) (wk->em_arg0 & 0xF);
        } else {
            fa_wk_1C->v = 0;
        }
        fa_wk_1E->v = 0;
        wk->vel_x = 0x10000;
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

extern u8 pl2a_sp74_tbl0[];
extern u8 pl2a_sp74_tbl1[];
extern u8 pl2a_sp74_tbl2[];
void pl2a_sp74();
void pl2a_sp74(PLW *wk) {
    s16 temp_a2;

    wk->step += 1;
    wk->hit_flag = 0;
    temp_a2 = wk->timer;
    switch (temp_a2) {                              /* irregular */
    case 0:
        pl_char_set(wk, ANIM_KIND_SP, (s32) *((u8 *)pl2a_sp74_tbl0 + wk->timer2));
        break;
    case 1:
        pl_char_set(wk, ANIM_KIND_SP, (s32) *((u8 *)pl2a_sp74_tbl1 + wk->timer2));
        break;
    case 2:
        pl_char_set(wk, ANIM_KIND_SP, (s32) *((u8 *)pl2a_sp74_tbl2 + wk->timer2));
        break;
    }
    wk->timer2 = (s16) (wk->timer2 + 1);
}

void pl2a_sp75();
void pl2a_sp75(PLW *wk) {
    s16 temp_a1;

    pl_rate_add_x();
    pl_char_move(wk);
    if ((wk->is_cpu != 0) && (wk->hit_flag != 0)) {
        temp_a1 = wk->timer;
        if (temp_a1 == 0) {
            if (wk->timer2 == 9) {
                wk->step = 6;
                return;
            }
            goto block_6;
        }
block_6:
        if (temp_a1 == 2) {
            if (wk->timer2 == 9) {
                wk->step = 0xA;
                return;
            }
            goto block_10;
        }
block_10:
        switch (temp_a1) {                          /* irregular */
        case 0:
            if (pl2a_sp74_tbl0[wk->timer2] != 0x27) {
                wk->step = 4;
block_20:;
            }
            break;
        case 1:
            if (pl2a_sp74_tbl1[wk->timer2] != 0x27) {
                wk->step = 4;
                goto block_20;
            }
            break;
        case 2:
            if (pl2a_sp74_tbl2[wk->timer2] != 0x27) {
                wk->step = 4;
                goto block_20;
            }
            break;
        }
        goto block_21;
    }
block_21:
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl2a_sp76();
void pl2a_sp76(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0xA0000;
    wk->acc_x = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x31);
}

void pl2a_sp77(PLW *wk);
void pl2a_sp77(PLW *wk) {
    s32 temp_a1;

    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->vel_x = 0xB0000;
        wk->acc_x = -0x8000;
        pl_rune_sd(wk, temp_a1);
    }
}

void pl2a_sp78();
void pl2a_sp78(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir_x(wk);
    if (wk->vel_x < 0) {
        wk->vel_x = 0;
        wk->acc_x = 0;
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
}

void pl2a_sp79();
void pl2a_sp79(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir = (s8) wk->opp_dir;
        pl_to_normal(wk);
    }
}

void pl2a_sp7a(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x38);
}

void pl2a_sp7b();
void pl2a_sp7b(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl2a_sp8_tbl__1075[2])();
void pl2a_sp8();
void pl2a_sp8(PLW *wk) {
    pl2a_sp8_tbl__1075[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl2a_sp80();
void pl2a_sp80(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

extern void (*pl2a_sp9_tbl__1084[2])();
void pl2a_sp9();
void pl2a_sp9(PLW *wk) {
    pl2a_sp9_tbl__1084[wk->step]();
}

void pl2a_sp90(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x3E);
}

extern void (*pl2a_nage_tbl__1097[])();
void pl2a_nage();
void pl2a_nage(PLW *wk) {
    pl2a_nage_tbl__1097[wk->step](wk);
    catch_hosei0(wk);
}

void pl2a_nage0();
void pl2a_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 1);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 2);
}

extern u8 pl2a_nage1_tbl__1109[];
void pl2a_nage1();
void pl2a_nage1(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x2C);
            return;
        }
        catch_out(wk, 0x2D);
        Vib_req((s32) temp_s1->slot, 3);
        dm_cnt_calc(wk, temp_s1);
        temp_s1->unk_240[9] = 0;
        return;
    }
    pl_char_move(wk);
    if (wk->frm_02 == 0x77) {
        wk->frm_02 = 0;
        ef_phit_set(wk, -0x24, 0x32);
        pl_kick0_sd(temp_s1);
    }
    wk->vel_x = (((s32 *)pl2a_nage1_tbl__1109)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
}

void pl2a_nage2();
void pl2a_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] == 0) {
            wk->dir ^= 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
