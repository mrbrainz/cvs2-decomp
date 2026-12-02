#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl1a_special();
extern void (*pl1a_sp0_tbl__462[])();
void pl1a_sp0();
void pl1a_win0();
void pl1a_sp60();
void pl1a_appear00();
void pl1a_win4();
s32 efct1a_set();
void pl1a_init();
void em1a_special();

void pl1a_init(PLW *wk) {
    wk->unk_196[0] = 1;
    efct1a_set();
}

extern void (*pl1a_win_tbl__42[])();
void pl1a_win();
void pl1a_win(PLW *wk) {
    pl1a_win_tbl__42[wk->step]();
}

void pl1a_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl1a_win1();
void pl1a_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038F4F0[];
void pl1a_win2();
void pl1a_win2(PLW *wk) {
    u8 temp_v1;

    if (Sys->unk_13B == 0) {
        temp_v1 = *((u8 *)win_chr_tbl__57_0038F4F0 + wk->win_pose);
        if ((temp_v1 == 0) || (temp_v1 == 2) || (temp_v1 == 4)) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SYS, 2);
            return;
        }
        wk->step = 4;
        pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038F4F0 + wk->win_pose) + 0x2C);
        return;
    }
    wk->win_pose = 1;
    wk->step = 4;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038F4F0 + wk->win_pose) + 0x2C);
}

extern u8 win_chr_tbl2__71[];
void pl1a_win3(PLW *wk);
void pl1a_win3(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->opp;
    if (wk->dir != 0) {
        wk->pos_x += 3;
        if (wk->pos_x >= (temp_v1->pos_x - 0x38)) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl2__71 + wk->win_pose) + 0x2C);
        }
    } else {
        wk->pos_x -= 3;
        if (wk->pos_x <= (temp_v1->pos_x + 0x38)) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl2__71 + wk->win_pose) + 0x2C);
        }
    }
    pl_char_move(wk);
}

void pl1a_win4(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl1a_appear_tbl0c__88[2])();
extern void (*pl1a_appear_tbl0d__89[2])();
extern void (*pl1a_appear_tbl0f__90[2])();
extern void (*pl1a_appear_tbl19__91[2])();
extern void (*pl1a_appear_tbl__87[2])();
void pl1a_appear();
void pl1a_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    switch (temp_v1) {                              /* irregular */
    case 12:
        pl1a_appear_tbl0c__88[wk->step]();
        return;
    case 25:
        pl1a_appear_tbl19__91[wk->step]();
        return;
    case 13:
        pl1a_appear_tbl0d__89[wk->step]();
        return;
    case 15:
        pl1a_appear_tbl0f__90[wk->step]();
        return;
    default:
        if (wk->slot == Sys->unk_03B[0xD6]) {
            pl_to_normal();
            return;
        }
        pl1a_appear_tbl__87[wk->step]();
        return;
    }
}

void pl1a_appear00(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl1a_appear01();
void pl1a_appear01(PLW *wk) {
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

void pl1a_appear0c0();
void pl1a_appear0c0(PLW *wk) {

    wk->step += 1;
    wk->unk_1B1[1] = 1;
    if (wk->dir == 0) {
        wk->pos_x = wk->pos_x - 0x30;
    } else {
        wk->pos_x = wk->pos_x + 0x30;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x55);
}

void pl1a_appear0c1(PLW *wk);
void pl1a_appear0c1(PLW *wk) {
    s8 temp_a0;

    if (Sys->unk_13F[3] == 0) {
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
        pl_char_move(wk);
        temp_a0 = wk->frm_03;
        if (temp_a0 != 0) {
            if (wk->dir != 0) {
                wk->pos_x -= temp_a0;
            } else {
                wk->pos_x += temp_a0;
            }
            wk->frm_03 = 0;
        }
    }
}

void pl1a_appear0f0();
void pl1a_appear0f0(PLW *wk) {

    wk->step += 1;
    wk->unk_1B1[1] = 1;
    if (wk->dir == 0) {
        wk->pos_x = wk->pos_x - 0x2D;
    } else {
        wk->pos_x = wk->pos_x + 0x2D;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x52);
}

void pl1a_appear0f1();
void pl1a_appear0f1(PLW *wk) {

    if (Sys->unk_13F[3] == 0) {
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
        if (wk->frm_03 != 0) {
            if (wk->dir != 0) {
                wk->pos_x = wk->pos_x - 0x2F;
            } else {
                wk->pos_x = wk->pos_x + 0x2F;
            }
            wk->frm_03 = 0;
        }
    }
}

void pl1a_appear190();
void pl1a_appear190(PLW *wk) {
    wk->step += 1;
    pls1a_set(wk, 5);
    pl_char_set(wk, ANIM_KIND_SYS, 0x53);
}

void pl1a_appear191();
void pl1a_appear191(PLW *wk) {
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

extern void (*pl1a_nk_tbl__175[2])();
extern void (*pl1a_np_tbl__174[2])();
extern void (*pl1a_sk_tbl__177[2])();
extern void (*pl1a_sp_tbl__176[2])();
void pl1a_atck();
void pl1a_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl1a_np_tbl__174[wk->step]();
            return;
        }
        pl1a_nk_tbl__175[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl1a_sp_tbl__176[wk->step]();
        return;
    }
    pl1a_sk_tbl__177[wk->step]();
}

void pl1a_nml_p00();
void pl1a_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x38) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl1a_nml_k00();
void pl1a_nml_k00(void *arg0, s32 arg1) {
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

void pl1a_sit_p00();
void pl1a_sit_p00(PLW *wk) {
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

void pl1a_sit_k00();
void pl1a_sit_k00(PLW *wk) {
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

void pl1a_jatck_set(PLW *wk);
void pl1a_jatck_set(PLW *wk) {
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

static s32 cmd_black_ck(PLW *arg0);
static s32 cmd_cmtaidee_ck(s32 arg0);
static s32 cmd_cmtrans_ck(s32 arg0);
static s32 cmd_dee_ck(s32 arg0);
s32 cmd_gc1a_ck();
static s32 cmd_goa_ck(s32 arg0);
static s32 cmd_meihem_ck(s32 arg0);
static s32 cmd_nega_ck(s32 arg0);
static s32 cmd_out_ck(s32 arg0);
s32 cmd_provoke_ck_0021D110(s32);
static s32 cmd_taidee_ck(s32 arg0);
static s32 cmd_wizaring_ck();
void pl1a_special_ck();
void pl1a_special_ck(s32 arg0) {
    if ((cmd_wizaring_ck() == 0) && (cmd_nega_ck(arg0) == 0) && (cmd_goa_ck(arg0) == 0) && (cmd_black_ck((PLW *) arg0) == 0) && (cmd_taidee_ck(arg0) == 0) && (cmd_out_ck(arg0) == 0) && (cmd_dee_ck(arg0) == 0) && (cmd_meihem_ck(arg0) == 0) && (cmd_cmtrans_ck(arg0) == 0) && (cmd_provoke_ck_0021D110(arg0) == 0) && (cmd_cmtaidee_ck(arg0) == 0)) {
        cmd_gc1a_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc1a_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 0xD;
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

static s32 cmd_wizaring_ck(PLW *arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) ((u8 *)arg0 + 0x310);
    if (cmd_236236p_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_VIC_WITHERING_FORCE;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_nega_ck(s32 arg0) {
    s32 temp_s0 = arg0 + 0x2D8;

    if (cmd_632163214k_check((PLW *) arg0, temp_s0) == 1) {
        if (super_ck((PLW *) arg0) == 1) {
            if (super_ok_ck((PLW *) arg0) == 1) {
                pl_super_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 3;
                M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                combo_kick(arg0, temp_s0);
                return 1;
            }
        }
    }
    return 0;
}

static s32 cmd_goa_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = (s32)(PLW *) arg0 + 0x2E8;
    if (cmd_632146p_check(((PLW *) arg0), temp_s0) == 1 && (M2C_FIELD(((PLW *) arg0), s8 *, 0x157) == 0) && (pl_sp_ok_ck(((PLW *) arg0)) == 1)) {
        pl_special_set(((PLW *) arg0));
        M2C_FIELD(((PLW *) arg0), s16 *, 0x200) = 5;
        M2C_FIELD(((PLW *) arg0), u8 *, 0xA4) = M2C_FIELD(((PLW *) arg0), u8 *, 0x1B6);
        M2C_FIELD(((PLW *) arg0), s8 *, 0x1AF) = 1;
        pl_sp_punch(((PLW *) arg0), temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_black_ck(PLW *arg0) {
    s32 temp_s0;

    temp_s0 = (s32)arg0 + 0x2F0;
    if (cmd_41236p_check(arg0, temp_s0) == 1 && (arg0->air_flag == 0) && (pl_sp_ok_ck(arg0) == 1)) {
        pl_special_set(arg0);
        arg0->sp_id = SP_VIC_NAIL_BOMB;
        M2C_FIELD(arg0, u8 *, 0xA4) = arg0->opp_dir;
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch(arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_out_ck(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x2C0;
    if (cmd_214k_check(arg0, temp_s1) == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            if (pl_sp_ok_ck(arg0) == 1) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 0;
                M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                pl_sp_kick(arg0, temp_s1);
                return 1;
            }
        } else if (pl_sp_ok_ck2(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_meihem_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = (s32)(PLW *) arg0 + 0x2E0;
    if (cmd_214p_check(((PLW *) arg0), temp_s0) == 1 && (M2C_FIELD(((PLW *) arg0), s8 *, 0x157) == 0) && (pl_sp_ok_ck(((PLW *) arg0)) == 1)) {
        pl_special_set(((PLW *) arg0));
        M2C_FIELD(((PLW *) arg0), s16 *, 0x200) = 4;
        M2C_FIELD(((PLW *) arg0), u8 *, 0xA4) = M2C_FIELD(((PLW *) arg0), u8 *, 0x1B6);
        M2C_FIELD(((PLW *) arg0), s8 *, 0x1AF) = 1;
        pl_sp_punch(((PLW *) arg0), temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_dee_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = (s32)(PLW *) arg0 + 0x300;
    if (cmd_41236k_check(((PLW *) arg0), temp_s0) == 1 && (M2C_FIELD(((PLW *) arg0), s8 *, 0x157) == 0) && (pl_sp_ok_ck(((PLW *) arg0)) == 1)) {
        pl_special_set(((PLW *) arg0));
        M2C_FIELD(((PLW *) arg0), s16 *, 0x200) = 8;
        M2C_FIELD(((PLW *) arg0), u8 *, 0xA4) = M2C_FIELD(((PLW *) arg0), u8 *, 0x1B6);
        M2C_FIELD(((PLW *) arg0), s8 *, 0x1AF) = 1;
        pl_sp_kick(((PLW *) arg0), temp_s0);
        return 1;
    }
    return 0;
}

extern s32 cmd_623k_check(s32, void *);
static s32 cmd_taidee_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = (s32)(PLW *) arg0 + 0x308;
    if (cmd_623k_check((s32) arg0, (void *) temp_s0) == 1 && (M2C_FIELD(((PLW *) arg0), s8 *, 0x157) == 0) && (pl_sp_ok_ck(((PLW *) arg0)) == 1)) {
        pl_special_set(((PLW *) arg0));
        M2C_FIELD(((PLW *) arg0), s16 *, 0x200) = 9;
        M2C_FIELD(((PLW *) arg0), u8 *, 0xA4) = M2C_FIELD(((PLW *) arg0), u8 *, 0x1B6);
        M2C_FIELD(((PLW *) arg0), s8 *, 0x1AF) = 1;
        pl_sp_kick(((PLW *) arg0), temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_cmtaidee_ck(s32 arg0) {
    void *s0 = (void *)(arg0 + 0x3C0);
    void *a1 = (void *)(arg0 + 0x318);

    if (M2C_FIELD(arg0, s8 *, 4) == 1) {
        if ((M2C_FIELD(arg0, s8 *, 5) == 0) && (M2C_FIELD(arg0, s8 *, 6) == 7) && (M2C_FIELD(arg0, u16 *, 0x200) == 4)) {
            if (cmd_623k_check(arg0, a1) == 1) {
                if (M2C_FIELD(arg0, s8 *, 0x153) == 1) {
                    M2C_FIELD(s0, s8 *, 5) = 1;
                }
            }
        }
    }
    return 0;
}

static s32 cmd_cmtrans_ck(s32 arg0) {
    void *s0 = (void *)(arg0 + 0x3C0);
    void *a1 = (void *)(arg0 + 0x320);

    if (M2C_FIELD(arg0, s8 *, 4) == 1) {
        if ((M2C_FIELD(arg0, s8 *, 5) == 0) && (M2C_FIELD(arg0, s8 *, 6) == 7) && (M2C_FIELD(arg0, u16 *, 0x200) == 5)) {
            if (cmd_623p_check(arg0, a1) == 1) {
                if (M2C_FIELD(arg0, s8 *, 0x153) == 1) {
                    M2C_FIELD(s0, s8 *, 5) = 1;
                }
            }
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_0021D110(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em1a_special_ck();
s32 em1a_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 2:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
        return 1;
    case 1:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return 1;
        }
        break;
    case 3:
    case 10:
        return em_super_ck();
    }
    return 0;
}

void em1a_special(PLW *wk) {
    pl1a_special(wk);
}

extern void (*pl1a_sp_tbl__457[])();
void pl1a_special(PLW *wk) {
    pl1a_sp_tbl__457[(u16) wk->sp_id]();
}

void pl1a_sp0(PLW *wk) {
    pl1a_sp0_tbl__462[wk->step]();
}

void pl1a_sp00();
void pl1a_sp00(PLW *wk) {

    if (wk->strength == 2) {
        wk->step = wk->step + 1;
    } else {
        wk->step = 3;
    }
    super_add(wk, 4);
    wk->timer = (s16) (wk->strength + 1);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

void pl1a_sp01();
void pl1a_sp01(PLW *wk) {
    s8 temp_a1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->air_flag = 1;
        wk->vel_x = 0x40000;
        wk->vel_y = 0x40000;
        wk->acc_x = -0x1000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
    }
}

void pl1a_sp02();
void pl1a_sp02(PLW *wk) {

    if (wk->frm_03 == 1) {
        pl_char_move(wk);
    }
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_land_sd(wk);
        land_pos_set(wk);
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x12;
        } else {
            wk->pos_x = wk->pos_x - 0x12;
        }
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

void pl1a_sp03();
void pl1a_sp03(PLW *wk) {
    s16 temp_v0;

    if ((s8) wk->frm_flags < 0) {
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 <= 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
        }
    }
    pl_char_move(wk);
}

extern void (*pl1a_sp1_tbl__499[])();
void pl1a_sp1();
void pl1a_sp1(PLW *wk) {
    pl1a_sp1_tbl__499[wk->step]();
}

void pl1a_sp10();
void pl1a_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

void pl1a_sp11();
void pl1a_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
}

void pl1a_sp12();
void pl1a_sp12(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
    }
}

extern void (*pl1a_sp2_tbl__520[2])();
void pl1a_sp2();
void pl1a_sp2(PLW *wk) {
    pl1a_sp2_tbl__520[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl1a_sp20();
void pl1a_sp20(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0xF);
}

extern void (*pl1a_sp3_tbl__529[])();
void pl1a_sp3();
void pl1a_sp3(PLW *wk) {
    pl1a_sp3_tbl__529[wk->step](wk);
    if (wk->frm_03 == 7) {
        catch_hosei1(wk);
        return;
    }
    catch_hosei0(wk);
}

M2C_UNK combo_calc();
void pl1a_sp30();
void pl1a_sp30(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x10);
}

void pl1a_sp31();
void pl1a_sp31(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0, 0x3A);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl1a_sp32();
void pl1a_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 2) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

s32 catch_check(PLW *, M2C_UNK);
void pl1a_sp33();
void pl1a_sp33(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        if (catch_check(wk, 0x27) == 1) {
            ok_catch(wk);
            pl_catch_sd(wk);
            wk->step = 5;
            return;
        }
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x13);
        wk->vel_x = -0x60000;
        wk->acc_x = 0;
        wk->vel_y = 0x44000;
        wk->acc_y = -0x8000;
        wk->air_flag = 1;
        rate_x_dir(wk);
    }
}

void pl1a_sp34(PLW *wk);
void pl1a_sp34(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == 0x10) {
        pl_rate_add(wk);
        wk->air_flag = 1;
    } else {
        temp_v1 = wk->frm_02;
        if (temp_v1 != 0) {
            if (wk->dir != 0) {
                wk->pos_x -= temp_v1;
            } else {
                wk->pos_x += (s16) temp_v1;
            }
            wk->frm_02 = 0;
        }
        land_pos_set(wk);
        wk->air_flag = 0;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->air_flag = 0;
        pl_to_normal(wk);
    }
}

M2C_UNK catch_dm_calc(PLW *, s32);
void pl1a_sp35(PLW *wk);
void pl1a_sp35(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        cam_shake_set(0U);
        catch_dm_calc(wk, wk->strength + 0x41);
        ef_sp_gr_hit_set(wk, 0, 0);
    }
    if (wk->frm_03 == 0xA) {
        wk->frm_03 = 0;
        wk->step++;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0x38000;
        wk->acc_y = -0x4000;
        rate_x_dir(wk);
    }
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir != 0) {
            wk->pos_x -= temp_a0;
        } else {
            wk->pos_x += temp_a0;
        }
        wk->frm_02 = 0;
    }
    if (wk->frm_03 == 8) {
        wk->frm_03 = 0;
        land_pos_set(wk);
    }
}

void pl1a_sp351();
void pl1a_sp351(PLW *wk) {
    s8 temp_a1;

    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        cam_shake_set(0U);
        catch_dm_calc(wk, wk->strength + 0x41);
        ef_sp_gr_hit_set(wk, 0, 0);
    }
    if (wk->frm_03 == 3) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        wk->vel_x = -0x20000;
        wk->acc_x = 0;
        wk->vel_y = 0x88000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
    }
    if (wk->frm_03 == 8) {
        wk->frm_03 = 0;
        land_pos_set(wk);
        cam_shake_set(0U);
        catch_dm_calc(wk, wk->strength + 0x41);
        ef_sp_gr_hit_set(wk, 0, 0);
    }
}

void pl1a_sp36();
void pl1a_sp36(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_sp_gr_hit_set(wk, 0, 0);
        cam_shake_set(1U);
        catch_dm_calc(wk, wk->strength + 0x47);
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

void pl1a_sp37();
void pl1a_sp37(PLW *wk) {
    s8 temp_a3;

    if (wk->frm_03 == 5) {
        temp_a3 = wk->step + 1;
        wk->step = temp_a3;
        wk->air_flag = 1;
        wk->frm_03 = 0;
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0xA0000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
        catch_out(wk, wk->strength + 0x52);
    }
    pl_char_move(wk);
}

void pl1a_sp38();
void pl1a_sp38(PLW *arg0) {
    s8 temp_a0;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    if (arg0->frm_03 == 0) {
        pl_char_move(arg0);
    }
    temp_a0 = arg0->frm_02;
    if (temp_a0 != 0) {
        if ((s8) temp_a0 != 0x63) {
            pls1a_set(arg0, temp_a0 & 0xFF);
            M2C_FIELD(temp_s0, s8 *, 2) = (s8) arg0->frm_02;
        }
        arg0->frm_02 = 0x63;
    } else {
        M2C_FIELD(temp_s0, s8 *, 2) = 0;
    }
    pl_rate_add(arg0);
    if (land_pos_ck((s32) arg0) == 1) {
        arg0->step += 1;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        pl_char_set(arg0, ANIM_KIND_SP, 0x14);
        M2C_FIELD(temp_s0, s8 *, 2) = 0;
    }
}

extern void (*pl1a_sp4_tbl__633[])();
void pl1a_sp4();
void pl1a_sp4(PLW *wk) {
    pl1a_sp4_tbl__633[wk->step]();
}

void pl1a_sp40(PLW *wk);
void pl1a_sp40(PLW *wk) {
    u8 *p = wk->unk_3C0;
    u8 temp_v1;

    wk->step += 1;
    p[1] = 0;
    wk->unk_3C4 = 0;
    wk->unk_3C5[0] = 0;
    super_add(wk, 4);
    temp_v1 = wk->strength;
    switch (temp_v1) {
    case 0:
        wk->vel_x = 0x80000;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = 0;
        p[0] = 0x14;
        break;
    case 1:
        wk->vel_x = 0x90000;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = 0;
        p[0] = 0x17;
        break;
    case 2:
        wk->vel_x = 0xA0000;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = 0;
        p[0] = 0x1A;
        break;
    }
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
}

void pl1a_sp41(PLW *wk);
void pl1a_sp41(PLW *wk) {
    u8 *s0 = (u8 *)wk + 0x3C0;
    s8 t;
    s16 v;
    u8 a0;
    s32 at;
    pl_char_move(wk);
    t = wk->frm_02;
    if (t != 0) {
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - (s8) t;
        } else {
            wk->pos_x += (s8) t;
        }
        wk->frm_02 = 0;
        ef_smoke_attack_set(wk, 8);
        ef_smoke_dash_set(wk, (u8) wk->dir);
    }
    if (wk->frm_03 == 0) {
        pl_rate_add(wk);
        if (s0[4] == 0) {
            ef_smoke_attack_set(wk, 8);
            ef_smoke_dash_set(wk, (u8) wk->dir);
        }
        s0[4] = 1;
        s0[1] += 1;
        s0[0] -= 1;
        if (s0[0] == 6) {
            wk->vel_x = 0x60000;
            wk->acc_x = -0x4000;
            wk->vel_y = 0;
            wk->acc_y = 0;
            rate_x_dir(wk);
            ef_smoke_attack_set(wk, 8);
        }
        if (s0[0] == 0 || (s0[1] > 5 && (u8) wk->wall_edge != 0) || (s0[1] > 5 && (u8) wk->unk_19B[0] != 0)) {
            wk->step += 1;
            wk->air_flag = 0;
            land_pos_set(wk);
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
        }
    }
    if (s0[5] != 0 && wk->hit_flag == 1) {
        pl_special_set(wk);
        wk->sp_id = SP_VIC_DA_CIDE_SLAYER_FOLLOWUP;
        wk->dir = (s8) wk->opp_dir;
        wk->atck_flag = 1;
        wk->strength = 1;
    }
}

void pl1a_sp42(PLW *arg0);
void pl1a_sp42(PLW *arg0) {
    void *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x3C0;
    if ((s8)arg0->frm_flags < 0) {
        M2C_FIELD(temp_s1, u8 *, 5) = 0U;
        pl_to_normal();
        return;
    }
    pl_char_move(arg0);
    if ((M2C_FIELD(temp_s1, u8 *, 5) != 0) && (arg0->hit_flag == 1)) {
        pl_special_set(arg0);
        arg0->sp_id = SP_VIC_DA_CIDE_SLAYER_FOLLOWUP;
        arg0->dir = (s8) arg0->opp_dir;
        arg0->atck_flag = 1;
        arg0->strength = 1;
    }
}

extern void (*pl1a_sp5_tbl__682[])();
void pl1a_sp5();
void pl1a_sp5(PLW *wk) {
    pl1a_sp5_tbl__682[wk->step](wk);
    catch_hosei0(wk);
}

void pl1a_sp50();
void pl1a_sp50(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->unk_3C5[0] = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1B);
}

s32 catch_check(PLW *, s32);
void pl1a_sp51(PLW *wk);
void pl1a_sp51(PLW *wk) {
    u8 temp_v1;
    u8 *p = &wk->unk_3C0[0];

    *p = 0;
    p[1] = 0;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        if (catch_check(wk, wk->strength + 0x60) == 1) {
            wk->step = 3;
            super_add(wk, 4);
            ok_catch(wk);
            pl_catch_sd(wk);
            temp_v1 = wk->strength;
            switch (temp_v1) {                      /* irregular */
            case 0:
                wk->vel_x = 0x70000;
                wk->acc_x = 0;
                wk->vel_y = 0;
                wk->acc_y = 0;
                *p = 0x34;
block_12:
                break;
            case 1:
                wk->vel_x = 0x78000;
                wk->acc_x = 0;
                wk->vel_y = 0;
                wk->acc_y = 0;
                *p = 0x37;
                goto block_12;
            case 2:
                wk->vel_x = 0x80000;
                wk->acc_x = 0;
                wk->vel_y = 0;
                wk->acc_y = 0;
                *p = 0x3A;
                goto block_12;
            }
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
            return;
        }
        wk->step += 1;
    }
}

void pl1a_sp53(PLW *arg0);
void pl1a_sp53(PLW *arg0) {
    s8 temp_v1;
    u8 temp_v1_2;
    u8 *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    pl_char_move(arg0);
    temp_v1 = arg0->frm_02;
    if (temp_v1 != 0) {
        if (arg0->dir == 0) {
            arg0->pos_x -= temp_v1;
        } else {
            arg0->pos_x += temp_v1;
        }
        arg0->frm_02 = 0;
        ef_smoke_attack_set(arg0, 0x10);
        ef_smoke_dash_set(arg0, (u8) arg0->dir);
    }
    if (arg0->frm_03 == 2) {
        pl_rate_dir_x(arg0);
        temp_s0[1] += 1;
        if (temp_s0[1] == 0xC) {
            temp_s0[1] = 0U;
            ef_smoke_attack_set(arg0, 0x10);
            ef_smoke_dash_set(arg0, (u8) arg0->dir);
        }
        temp_v1_2 = temp_s0[0];
        if (temp_v1_2 != 0) {
            temp_s0[0] = temp_v1_2 - 1;
        }
        if ((temp_s0[0] == 0) || ((u8) arg0->unk_1DE[2] != 0)) {
            arg0->step += 1;
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x21);
            arg0->vel_x = 0x50000;
            arg0->acc_x = -0x4000;
        }
    }
}

void pl1a_sp54(PLW *arg0);
void pl1a_sp54(PLW *arg0) {
    struct { s8 p[0x5]; u8 v; } *fa_temp_s0_5;
    PLW *temp_s1;
    s8 temp_v1;
    void *temp_s0;

    temp_s1 = arg0->opp;
    temp_s0 = (u8 *)arg0 + 0x3C0;
    fa_temp_s0_5 = (void *)temp_s0;
    pl_char_move(arg0);
    temp_v1 = arg0->frm_02;
    if (temp_v1 != 0) {
        if (arg0->dir == 0) {
            arg0->pos_x -= (s8)temp_v1;
        } else {
            arg0->pos_x += (s8)temp_v1;
        }
        arg0->frm_02 = 0;
    }
    if (arg0->vel_x < 0) {
        arg0->vel_x = 0;
        arg0->acc_x = 0;
    }
    pl_rate_dir_x(arg0);
    if (arg0->frm_03 == 1) {
        arg0->frm_03 = 0;
        arg0->hit_flag = 1;
        catch_out(arg0, arg0->strength + 0x60);
        temp_s1->invuln_flag = 1;
    }
    if ((s8) arg0->frm_flags < 0) {
        fa_temp_s0_5->v = 0U;
        pl_to_normal(arg0);
    }
    if ((fa_temp_s0_5->v != 0) && (arg0->hit_flag == 1)) {
        pl_special_set(arg0);
        arg0->sp_id = SP_VIC_TRANQUILITY;
        arg0->dir = (s8) arg0->opp_dir;
        arg0->atck_flag = 1;
        arg0->strength = 1;
    }
}

extern void (*pl1a_sp6_tbl__742[])();
void pl1a_sp6();
void pl1a_sp6(PLW *wk) {
    pl1a_sp6_tbl__742[wk->step](wk);
    catch_hosei0(wk);
}

void pl1a_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x24);
}

void pl1a_sp61();
void pl1a_sp61(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        if (catch_check(wk, wk->strength + 0x2C) == 1) {
            super_add(wk, 4);
            ok_catch(wk);
            pl_catch_sd(wk);
            wk->step = 3;
            pl_char_set(wk, ANIM_KIND_SP, 0x25);
            return;
        }
        wk->step += 1;
    }
}

void pl1a_sp63();
void pl1a_sp63(PLW *arg0) {
    s8 temp_a1;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    pl_char_move(arg0);
    if (arg0->frm_03 == 1) {
        arg0->step += 1;
        arg0->frm_02 = 0x63;
        Vib_req((s32) arg0->slot, 4);
        catch_out(arg0, arg0->strength + 0x2C);
    }
    if (arg0->frm_03 == 2) {
        arg0->frm_03 = 0;
        pls1a_set(arg0, 7);
    }
    if (arg0->frm_03 == 4) {
        arg0->frm_03 = 0;
        pls1a_set(arg0, 2);
        pls1a_set(arg0, 6);
    }
    temp_a1 = arg0->frm_02;
    if (temp_a1 != 0) {
        if ((s8) temp_a1 != 0x63) {
            M2C_FIELD(temp_s0, s8 *, 2) = temp_a1;
        }
        arg0->frm_02 = 0x63;
        return;
    }
    M2C_FIELD(temp_s0, s8 *, 2) = 0;
}

extern void (*pl1a_sp7_tbl__776[])();
void pl1a_sp7();
void pl1a_sp7(PLW *wk) {
    pl1a_sp7_tbl__776[wk->step](wk);
    catch_hosei0(wk);
}

void pl1a_sp70();
void pl1a_sp70(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    super_add(wk, 4);
    if (wk->strength == 0) {
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x8000;
    } else {
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        wk->vel_y = 0xA0000;
        wk->acc_y = -0x8000;
    }
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->air_flag = 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x19);
}

void pl1a_sp71();
void pl1a_sp71(PLW *wk) {
    if (wk->frm_03 != 1) {
        pl_rate_add();
        wk->air_flag = 1;
    }
    if ((wk->frm_03 == 2) && (jp_catch_check2(wk, wk->strength + 0x6B) == 1)) {
        ok_catch(wk);
        pl_catch_sd(wk);
        wk->step = 3;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0x70000;
        wk->acc_y = -0x8000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x1A);
    }
    if (wk->vel_y < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x1B);
        return;
    }
    pl_char_move(wk);
}

void pl1a_sp72();
void pl1a_sp72(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x14);
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1a_sp73();
void pl1a_sp73(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        cam_shake_set(1U);
        ef_sp_gr_hit_set(wk, 0, 0);
    }
    if (wk->frm_03 != 1) {
        pl_char_move(wk);
    }
}

void pl1a_sp74();
void pl1a_sp74(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 3) {
        wk->step += 1;
        wk->vel_x = -0x60000;
        wk->acc_x = 0;
        wk->vel_y = 0x44000;
        wk->acc_y = -0x8000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        catch_out(wk, wk->strength + 0x6C);
        pl_char_set(wk, ANIM_KIND_SP, 0x34);
    }
}

void pl1a_sp75(PLW *wk);
void pl1a_sp75(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == 0x10) {
        pl_rate_add(wk);
    } else {
        temp_v1 = wk->frm_02;
        if (temp_v1 != 0) {
            if (wk->dir != 0) {
                wk->pos_x -= temp_v1;
            } else {
                wk->pos_x += temp_v1;
            }
            wk->frm_02 = 0;
        }
        land_pos_set(wk);
    }
    if (wk->frm_03 == 3) {
        pl_rate_add(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x14);
        pl_to_normal(wk);
    }
}

extern void (*pl1a_sp8_tbl__845[])();
void pl1a_sp8();
void pl1a_sp8(PLW *wk) {
    pl1a_sp8_tbl__845[wk->step](wk);
    catch_hosei0(wk);
}

void pl1a_sp80();
void pl1a_sp80(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    wk->unk_196[2] = 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x26);
}

void pl1a_sp81(PLW *wk);
void pl1a_sp81(PLW *wk) {
    s8 temp_a0;

    if (wk->hit_flag == 1) {
        ok_catch();
        pl_catch_sd(wk);
        wk->step = 3;
        pl_char_set(wk, ANIM_KIND_SP, 0x29);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x2A);
        return;
    }
    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir != 0) {
            wk->pos_x += (s8) temp_a0;
        } else {
            wk->pos_x = wk->pos_x - (s8) temp_a0;
        }
        wk->frm_02 = 0;
    }
}

void pl1a_sp83();
void pl1a_sp83(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, wk->strength + 0x31);
    }
    pl_char_move(wk);
}

void pl1a_sp84();
void pl1a_sp84(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        if (wk->dir != 0) {
            wk->dir = 0;
            return;
        }
        wk->dir = 1;
    }
}

extern void (*pl1a_sp9_tbl__888[])();
void pl1a_sp9();
void pl1a_sp9(PLW *wk) {
    pl1a_sp9_tbl__888[wk->step](wk);
    catch_hosei0(wk);
}

void pl1a_sp90();
void pl1a_sp90(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2B);
}

void pl1a_sp91(PLW *wk);
void pl1a_sp91(PLW *wk) {
    s8 temp_a0;

    if (wk->hit_flag == 1) {
        ok_catch();
        pl_catch_sd(wk);
        wk->step = 3;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2E);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x31);
    }
    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir != 0) {
            wk->pos_x += (s8) temp_a0;
        } else {
            wk->pos_x = wk->pos_x - (s8) temp_a0;
        }
        wk->frm_02 = 0;
    }
}

void pl1a_sp93();
void pl1a_sp93(PLW *wk) {
    if (wk->frm_03 == 3) {
        wk->frm_03 = 0;
        catch_dm_calc(wk, wk->strength + 0x69);
        cam_shake_set(0U);
        ef_sp_gr_hit_set(wk, 0, 0);
    }
    if (wk->frm_03 == 1) {
        wk->step += 1;
        catch_out(wk, 0x58);
    }
    pl_char_move(wk);
}

void pl1a_sp94(PLW *wk);
void pl1a_sp94(PLW *wk) {
    s8 temp_a0;

    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        if (wk->dir != 0) {
            wk->dir = 0;
        } else {
            wk->dir = 1;
        }
    }
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir != 0) {
            wk->pos_x -= (s8) temp_a0;
        } else {
            wk->pos_x += (s32) (s8) temp_a0;
        }
        wk->frm_02 = 0;
    }
}

extern void (*pl1a_spa_tbl__938[])();
void pl1a_spa();
void pl1a_spa(PLW *wk) {
    pl1a_spa_tbl__938[wk->step](wk);
    catch_hosei0(wk);
}

void pl1a_spa0();
void pl1a_spa0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x34);
}

void pl1a_spa1();
void pl1a_spa1(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0, 0x3A);
    }
    pl_char_move(wk);
}

void pl1a_spa2();
void pl1a_spa2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl1a_spa3();
void pl1a_spa3(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->air_flag = 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x50000;
        wk->acc_x = 0;
block_9:;
        break;
    case 1:
        wk->vel_x = 0x70000;
        wk->acc_x = 0;
        goto block_9;
    case 2:
        wk->vel_x = 0x90000;
        wk->acc_x = 0;
        goto block_9;
    }
    rate_x_dir(wk);
    wk->vel_y = 0x60000;
    wk->acc_y = -0x8000;
}

void pl1a_spa4();
void pl1a_spa4(PLW *wk) {
    pl_char_move(wk);
    if ((wk->frm_03 == 0) && (pl_jump_sub(wk), (land_pos_ck((s32) wk) == 1))) {
        wk->air_flag = 0;
        land_pos_set(wk);
        if (catch_check(wk, wk->strength + 0x39) == 1) {
            ok_catch(wk);
            pl_catch_sd(wk);
            wk->step = 6;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x36);
            return;
        }
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x35);
    }
}

void pl1a_spa6();
void pl1a_spa6(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
        return;
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        cam_shake_set(0U);
        catch_dm_calc(wk, wk->strength + 0x44);
        ef_sp_gr_hit_set(wk, -0x40, 0);
    }
    pl_char_move(wk);
}

void pl1a_spa7();
void pl1a_spa7(PLW *wk) {
    if (wk->frm_03 != 0) {
        catch_out(wk, wk->strength + 0x4A);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3A);
        return;
    }
    pl_char_move(wk);
}

void pl1a_spa8();
void pl1a_spa8(PLW *wk) {
    s8 temp_a2;

    if (wk->frm_03 != 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->air_flag = 1;
        wk->vel_x = 0x48000;
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1a_spa9();
void pl1a_spa9(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_y < 0) {
        wk->step += 1;
        ok_catch(wk);
        pl_catch_sd(wk);
        wk->unk_1B1[1] = 0;
        wk->vel_x = 0x48000;
        wk->acc_x = 0;
        wk->vel_y = 0x20000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
    }
}

void pl1a_spa91();
void pl1a_spa91(PLW *wk) {
    s8 temp_a1;

    pl_jump_sub();
    if (wk->vel_y < 0) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->vel_x = 0x48000;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
    }
}

void pl1a_spaa();
void pl1a_spaa(PLW *arg0) {
    s8 temp_a0;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    pl_char_move(arg0);
    temp_a0 = arg0->frm_02;
    if (temp_a0 != 0) {
        if ((s8) temp_a0 != 0x63) {
            pls1a_set(arg0, temp_a0 & 0xFF);
            M2C_FIELD(temp_s0, s8 *, 2) = (s8) arg0->frm_02;
        }
        arg0->frm_02 = 0x63;
    } else {
        M2C_FIELD(temp_s0, s8 *, 2) = 0;
    }
    if (arg0->frm_03 != 3) {
        arg0->unk_1B1[1] = 0;
        pl_jump_sub(arg0);
    }
    if (land_pos_ck((s32) arg0) == 1) {
        arg0->step += 1;
        land_pos_set(arg0);
        arg0->air_flag = 0;
        pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x3D);
        M2C_FIELD(temp_s0, s8 *, 2) = 0;
    }
}

M2C_UNK pls1a_set(PLW *, M2C_UNK);
void pl1a_spab();
void pl1a_spab(PLW *wk) {
    if (wk->frm_03 == 1) {
        catch_out(wk, wk->strength + 0x4F);
        wk->frm_03 = 0;
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        if ((s32) wk->strength > 0) {
            pls1a_set(wk, 1);
            pls1a_set(wk, 2);
        }
        cam_shake_set(1U);
        ef_bomb_set(wk, -0x48, 0);
        ef_sp_gr_hit_set(wk, -0x48, 0);
        catch_dm_calc(wk, wk->strength + 0x3C);
    }
    if (wk->frm_03 == 3) {
        wk->frm_03 = 0;
        pls1a_set(wk, 4);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl1a_spb_tbl__1044[])();
void pl1a_spb();
void pl1a_spb(PLW *wk) {
    pl1a_spb_tbl__1044[wk->step](wk);
    catch_hosei0(wk);
}

void pl1a_spb0();
void pl1a_spb0(PLW *wk) {
    wk->step += 1;
    wk->air_flag = 0;
    wk->hit_flag = 0;
    land_pos_set(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x40);
}

void pl1a_spb1(PLW *wk);
void pl1a_spb1(PLW *wk) {
    s8 temp_a0;

    if (wk->hit_flag == 1) {
        ok_catch();
        pl_catch_sd(wk);
        wk->step = 3;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x43);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x46);
    }
    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir != 0) {
            wk->pos_x += (s8) temp_a0;
        } else {
            wk->pos_x = wk->pos_x - (s8) temp_a0;
        }
        wk->frm_02 = 0;
    }
}

void pl1a_spb3();
void pl1a_spb3(PLW *wk) {
    if (wk->frm_03 == 3) {
        wk->frm_03 = 0;
        cam_shake_set(0U);
        ef_sp_gr_hit_set(wk, 0, 0);
        catch_dm_calc(wk, 0x56);
    }
    if (wk->frm_03 == 1) {
        wk->step += 1;
        catch_out(wk, 0x58);
    }
    pl_char_move(wk);
}

void pl1a_spb4(PLW *wk);
void pl1a_spb4(PLW *wk) {
    s8 temp_a0;

    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        if (wk->dir != 0) {
            wk->dir = 0;
        } else {
            wk->dir = 1;
        }
    }
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir != 0) {
            wk->pos_x -= (s8) temp_a0;
        } else {
            wk->pos_x += (s32) (s8) temp_a0;
        }
        wk->frm_02 = 0;
    }
}

extern void (*pl1a_spc_tbl__1094[])();
void pl1a_spc();
void pl1a_spc(PLW *wk) {
    pl1a_spc_tbl__1094[wk->step](wk);
    catch_hosei0(wk);
}

void pl1a_spc0();
void pl1a_spc0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    super_add(wk, 4);
    wk->vel_x = 0x40000;
    wk->acc_x = 0;
    wk->vel_y = 0xA0000;
    wk->acc_y = -0x8000;
    rate_x_dir(wk);
    wk->air_flag = 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x49);
}

s32 dm_catch_check1(PLW *, M2C_UNK);
void pl1a_spc1();
void pl1a_spc1(PLW *wk) {
    if (wk->frm_03 != 1) {
        pl_rate_add();
        wk->air_flag = 1;
    }
    if ((wk->frm_03 == 2) && (dm_catch_check1(wk, 0x57) == 1)) {
        ok_catch(wk);
        pl_catch_sd(wk);
        wk->step = 3;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0x70000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x4A);
    }
    if (wk->vel_y < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x4B);
        return;
    }
    pl_char_move(wk);
}

void pl1a_spc2();
void pl1a_spc2(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x14);
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1a_spc3();
void pl1a_spc3(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        cam_shake_set(1U);
        ef_sp_gr_hit_set(wk, 0, 0);
    }
    if (wk->frm_03 != 1) {
        pl_char_move(wk);
    }
}

void pl1a_spc4();
void pl1a_spc4(PLW *wk) {
    s8 temp_a1;

    pl_char_move(wk);
    if (wk->frm_03 == 3) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->vel_x = -0x60000;
        wk->acc_x = 0;
        wk->vel_y = 0x44000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
        catch_out(wk, 0x57);
        pl_char_set(wk, ANIM_KIND_SP, 0x4C);
    }
}

void pl1a_spc5(PLW *wk);
void pl1a_spc5(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == 0x10) {
        pl_rate_add(wk);
    } else {
        temp_v1 = wk->frm_02;
        if (temp_v1 != 0) {
            if (wk->dir != 0) {
                wk->pos_x -= temp_v1;
            } else {
                wk->pos_x += temp_v1;
            }
            wk->frm_02 = 0;
        }
        land_pos_set(wk);
    }
    if (wk->frm_03 == 3) {
        pl_rate_add(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x14);
        pl_to_normal(wk);
    }
}

extern void (*pl1a_spd_tbl__1154[])();
void pl1a_spd();
void pl1a_spd(PLW *wk) {
    pl1a_spd_tbl__1154[wk->step]();
}

void pl1a_spd0();
void pl1a_spd0(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->unk_3C0[1] = 0;
    wk->unk_3C4 = 0;
    wk->vel_x = 0x80000;
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = 0;
    wk->unk_3C0[0] = 0x14;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x4F);
}

void pl1a_spd1(PLW *wk);
void pl1a_spd1(PLW *wk) {
    u8 *s0 = (u8 *)wk + 0x3C0;
    s8 t;
    s16 v;
    u8 a0;
    s32 at;
    pl_char_move(wk);
    t = wk->frm_02;
    if (t != 0) {
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - (s8) t;
        } else {
            wk->pos_x += (s8) t;
        }
        wk->frm_02 = 0;
        ef_smoke_attack_set(wk, 8);
        ef_smoke_dash_set(wk, (u8) wk->dir);
    }
    if (wk->frm_03 == 0) {
        pl_rate_add(wk);
        if (s0[4] == 0) {
            ef_smoke_attack_set(wk, 8);
            ef_smoke_dash_set(wk, (u8) wk->dir);
        }
        s0[4] = 1;
        s0[1] += 1;
        s0[0] -= 1;
        if (s0[0] == 6) {
            wk->vel_x = 0x60000;
            wk->acc_x = -0x4000;
            wk->vel_y = 0;
            wk->acc_y = 0;
            rate_x_dir(wk);
            ef_smoke_attack_set(wk, 8);
        }
        if (s0[0] == 0 || (s0[1] > 5 && (u8) wk->wall_edge != 0) || (s0[1] > 5 && (u8) wk->unk_19B[0] != 0)) {
            wk->step += 1;
            land_pos_set(wk);
            pl_char_set(wk, ANIM_KIND_SP, 0x50);
        }
    }
}

void pl1a_spd2();
void pl1a_spd2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl1a_nage_tbl__1197[])();
void pl1a_nage();
void pl1a_nage(PLW *wk) {
    pl1a_nage_tbl__1197[wk->step](wk);
    catch_hosei0(wk);
}

void pl1a_nage0();
void pl1a_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x4D);
        return;
    }
    wk->dir = (wk->dir + 1) & 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x4E);
}

void pl1a_nage1();
void pl1a_nage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            ef_phit_set(wk, -0x32, 0x52);
            catch_out(wk, 0x3F);
            return;
        }
        catch_out(wk, 0x40);
        return;
    }
    pl_char_move(wk);
}

void pl1a_nage2();
void pl1a_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] == 0) {
            pl_to_normal();
            return;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if ((wk->frm_03 == 2) && (wk->unk_1DA[2] == 1)) {
        wk->dir = (wk->dir + 1) & 1;
        wk->frm_03 = 0;
    }
}
