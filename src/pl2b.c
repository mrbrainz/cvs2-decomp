#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl2b_special();
void pl2b_win0();
void pl2b_sp30();
extern void (*pl2b_sp0_tbl__425[])();
void pl2b_sp0();
void pl2b_appear10();
s32 efct2b_set();
void pl2b_init();
void em2b_special();

void pl2b_init(PLW *wk) {
    wk->unk_196[0] = 1;
    efct2b_set();
}

extern void (*pl2b_win_tbl__42[])();
void pl2b_win();
void pl2b_win(PLW *wk) {
    pl2b_win_tbl__42[wk->step]();
}

void pl2b_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl2b_win1();
void pl2b_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern s16 scroll_work[];
void pl2b_win2();
void pl2b_win2(PLW *wk) {
    u8 temp_a0;

    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, wk->win_pose + 0x2C);
    temp_a0 = wk->win_pose;
    if ((temp_a0 == 0) || (temp_a0 == 2) || (temp_a0 == 4)) {
        if (wk->pos_x < scroll_work[0x3]) {
            wk->dir = 0;
            return;
        }
        wk->dir = 1;
    }
}

void pl2b_win3();
void pl2b_win3(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->win_pose;
    switch (temp_v1) {
    case 0:
    case 2:
    case 4:
        if (wk->frm_03 != 0) {
            wk->step += 1;
            pl_speech(wk, 5);
            wk->timer = 0x42;
            return;
        }
        break;
    case 1:
    case 3:
    case 5:
        wk->step += 1;
        wk->timer = 0;
        break;
    }
    return;
}

void pl2b_win4();
void pl2b_win4(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v0;

    fa_wk_1C = (void *)wk;
    temp_v0 = fa_wk_1C->v;
    if (temp_v0 == 0) {
        score_wait_wait(wk);
        return;
    }
    fa_wk_1C->v = (s16) (temp_v0 - 1);
    pl_char_move(wk);
}

extern void (*pl2b_appear_tbl2__91[])();
extern void (*pl2b_appear_tbl__90[])();
void pl2b_appear();
void pl2b_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if ((temp_v1 == 0xD) || (temp_v1 == 0x2D) || (temp_v1 == 0x2A) || (temp_v1 == 0x1E)) {
        pl2b_appear_tbl2__91[wk->step]();
        return;
    }
    pl2b_appear_tbl__90[wk->step]();
}

void pl2b_appear0();
void pl2b_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    if (Rnd() & 1) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        return;
    }
    wk->step = 4;
    wk->wait_timer = 0;
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

void pl2b_appear1();
void pl2b_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

M2C_UNK pl_speech(PLW *, M2C_UNK);
void pl2b_appear2();
void pl2b_appear2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->wait_timer = 0x78;
        pl_speech(wk, 1);
    }
}

void pl2b_appear3();
void pl2b_appear3(PLW *wk) {
    struct { s8 p[0x1fc]; s16 v; } *fa_wk_1FC;
    s16 temp_v1;

    fa_wk_1FC = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1FC->v - 1;
    fa_wk_1FC->v = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        fa_wk_1FC->v = 0xC;
        pl_char_set(wk, ANIM_KIND_SYS, 0x52);
    }
}

void pl2b_appear4();
void pl2b_appear4(PLW *wk) {
    struct { s8 p[0x1fc]; s16 v; } *fa_wk_1FC;
    s16 temp_v1;

    fa_wk_1FC = (void *)wk;
    temp_v1 = fa_wk_1FC->v;
    if (temp_v1 != 0) {
        fa_wk_1FC->v = (s16) (temp_v1 - 1);
    }
    if ((s8) wk->frm_flags < 0) {
        if (fa_wk_1FC->v == 0) {
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            wk->unk_1B4[0] = 0;
            pl_char_set(wk, ANIM_KIND_SYS, 0);
        }
    } else {
        pl_char_move(wk);
    }
}

void pl2b_appear10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void pl2b_appear11(PLW *wk);
void pl2b_appear11(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v1;

    temp_s0 = wk->opp;
    if ((Sys->unk_13F[3] == 0) && (pl_char_move(wk), (wk->frm_03 != 0))) {
        wk->step += 1;
        temp_v1 = temp_s0->char_id;
        if ((temp_v1 == 0xD) || (temp_v1 == 0x2D)) {
            pl_speech(wk, 3);
        } else {
            pl_speech(wk, 2);
        }
    }
}

void pl2b_appear12();
void pl2b_appear12(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->wait_timer == 0) {
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            wk->unk_1B4[0] = 0;
            pl_char_set(wk, ANIM_KIND_SYS, 0);
        }
    } else {
        pl_char_move(wk);
    }
}

extern void (*pl2b_nk_tbl__168[])();
extern void (*pl2b_np_tbl__167[])();
extern void (*pl2b_sk_tbl__170[])();
extern void (*pl2b_sp_tbl__169[2])();
void pl2b_atck();
void pl2b_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl2b_np_tbl__167[wk->step]();
            return;
        }
        pl2b_nk_tbl__168[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl2b_sp_tbl__169[wk->step]();
        return;
    }
    pl2b_sk_tbl__170[wk->step]();
}

void pl2b_nml_p00();
void pl2b_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x44) {
            var_a1 = 2;
        } else {
            var_a1 = 3;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x48) {
            if (M2C_FIELD(arg0, s16 *, 0x15A) != 0) {
                var_a1 = 0x1F;
            } else {
                var_a1 = 4;
            }
        } else {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = 0;
            if (M2C_FIELD(arg0, s16 *, 0x15A) != 0) {
                var_a1 = 0x1E;
            } else {
                var_a1 = 5;
            }
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

extern u8 pl2b_p02_tbl__207[];
void pl2b_nml_p02();
void pl2b_nml_p02(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    wk->vel_x = (((s32 *)pl2b_p02_tbl__207)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
}

void pl2b_nml_k00(void *arg0, s32 arg1);
void pl2b_nml_k00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_a2;

    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_a2 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_a2) {
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 6;
        } else {
            var_a1 = 7;
        }
        break;
    case 1:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x36) {
            var_a1 = 8;
        } else {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 3;
            var_a1 = 9;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = 0;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
            var_a1 = 0xA;
        } else {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            var_a1 = 0xB;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = 0;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

extern u8 pl2b_k02_tbl__234[];
void pl2b_nml_k02();
void pl2b_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    wk->vel_x = (((s32 *)pl2b_k02_tbl__234)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
}

extern u8 pl2b_k03_tbl__244[];
void pl2b_nml_k03();
void pl2b_nml_k03(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    wk->vel_x = (((s32 *)pl2b_k03_tbl__244)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
}

void pl2b_sit_p00();
void pl2b_sit_p00(PLW *wk) {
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

void pl2b_sit_k00();
void pl2b_sit_k00(PLW *wk) {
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
        wk->step = 2;
        wk->vel_x = 0x80000;
        wk->acc_x = -0x6000;
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

M2C_UNK pl_rate_dir_x(PLW *);
void pl2b_sit_k02();
void pl2b_sit_k02(PLW *wk) {
    pl_atck_move();
    if ((wk->frm_03 != 0) && (wk->vel_x > 0)) {
        pl_rate_dir_x(wk);
    }
}

void pl2b_jatck_set(PLW *wk);
void pl2b_jatck_set(PLW *wk) {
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

s32 cmd_gc2b_ck();
static s32 cmd_hadou_ck_00254090(s32 arg0);
static s32 cmd_nise_ck(s32 arg0);
s32 cmd_provoke_ck_00254260(s32);
static s32 cmd_retu_ck(s32 arg0);
static s32 cmd_sp_hadou_ck_00253F60(s32 arg0);
static s32 cmd_sp_senpu_ck_00253ED0(s32 arg0);
s32 cmd_syoryu_ck_00254000(s32 arg0);
void pl2b_special_ck();
void pl2b_special_ck(s32 arg0) {
    if ((cmd_sp_senpu_ck_00253ED0(arg0) == 0) && (cmd_sp_hadou_ck_00253F60(arg0) == 0) && (cmd_syoryu_ck_00254000(arg0) == 0) && (cmd_hadou_ck_00254090(arg0) == 0) && (cmd_retu_ck(arg0) == 0) && (cmd_nise_ck(arg0) == 0) && (cmd_provoke_ck_00254260(arg0) == 0)) {
        cmd_gc2b_ck(arg0);
    }
}

s32 cmd_632146p_check(s32, s32);
s32 super3_ck(PLW *);
static s32 cmd_sp_senpu_ck_00253ED0(s32 arg0) {
    if (cmd_632146p_check(arg0, arg0 + 0x2E8) == 1) {
        if ((super3_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 2;
            return 1;
        }
    }
    return 0;
}

s32 cmd_23623p_check(PLW *, s8 *);
static s32 cmd_sp_hadou_ck_00253F60(s32 arg0) {
    s32 input_result;
    s8 *temp_s0;

    temp_s0 = (void *) ((s32)arg0 + 0x2E0);
    input_result = cmd_23623p_check((PLW *)arg0, temp_s0);
    if (input_result == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_syoryu_ck_00254000(s32 arg0) {
    s32 temp_s0 = (s32) (PLW *) arg0 + 0x2C0;

    if (cmd_623p_check(((PLW *) arg0), temp_s0) == 1) {
        if (pl_sp_ok_ck(((PLW *) arg0)) == 1) {
            pl_special_set(((PLW *) arg0));
            M2C_FIELD(((PLW *) arg0), s16 *, 0x200) = 0;
            M2C_FIELD(((PLW *) arg0), u8 *, 0xA4) = (u8) M2C_FIELD(((PLW *) arg0), u8 *, 0x1B6);
            M2C_FIELD(((PLW *) arg0), s8 *, 0x1AF) = 1;
            pl_sp_punch(((PLW *) arg0), temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_hadou_ck_00254090(s32 arg0) {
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

static s32 cmd_retu_ck(s32 arg0) {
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

static s32 cmd_nise_ck(s32 arg0) {
    s32 uninit_v0;
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D8;
    uninit_v0 = cmd_236k_check(arg0, temp_s0);
    if (uninit_v0 == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_00254260(s32 arg0) {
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

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc2b_ck(s32 arg0) {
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

extern s32 em_super_ck();
extern s32 em_super3_ck();
s32 em2b_special_ck(PLW *wk);
s32 em2b_special_ck(PLW *wk) {
    u16 temp_v0;

    temp_v0 = (u16) wk->sp_id;
    switch (temp_v0) {
    case 3:
    case 6:
        wk->atck_flag = 0;
    case 0:
    case 2:
        return 1;
    case 1:
        if (wk->shell_cnt != 0) {
            break;
        }
        return 1;
    case 4:
        return em_super_ck();
    case 5:
        return em_super3_ck();
    default:
        break;
    }
    return 0;
}

void em2b_special(PLW *wk) {
    pl2b_special(wk);
}

extern void (*pl2b_sp_tbl__420[])();
void pl2b_special(PLW *wk) {
    pl2b_sp_tbl__420[(u16) wk->sp_id]();
}

void pl2b_sp0(PLW *wk) {
    pl2b_sp0_tbl__425[wk->step]();
}

void pl2b_sp00(PLW *wk);
void pl2b_sp00(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {
    case 0:
        wk->vel_x = 0x4000;
        break;
    case 1:
        wk->vel_x = 0x8000;
        break;
    case 2:
        wk->vel_x = 0x10000;
        break;
    }
    wk->acc_x = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

void pl2b_sp01();
void pl2b_sp01(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 1;
        pls2b_set(wk, 2);
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->vel_x = 0x40000;
            wk->vel_y = 0x70000;
block_13:
            break;
        case 1:
            wk->vel_x = 0x60000;
            wk->vel_y = 0x90000;
            goto block_13;
        case 2:
            wk->vel_x = 0x80000;
            wk->vel_y = 0xB0000;
            goto block_13;
        }
        wk->acc_x = -0x8000;
        wk->acc_y = -0x6000;
        return;
    }
    pl_rate_dir_x(wk);
}


M2C_UNK pl_rate_add_y();
M2C_UNK pl_rate_dir_x();

void pl2b_sp02(PLW *wk) {
    pl_rate_dir_x();
    pl_rate_add_y(wk);
    if (wk->vel_x < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2b_sp03();
void pl2b_sp03(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
    }
    pl_char_move(wk);
}

extern void (*pl2b_sp1_tbl__463[2])();
void pl2b_sp1();
void pl2b_sp1(PLW *wk) {
    pl2b_sp1_tbl__463[wk->step]();
}

void pl2b_sp10();
void pl2b_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
}

M2C_UNK pshl2b_set(PLW *, M2C_UNK);
extern u8 pl2b_sp11_tbl__472[];
void pl2b_sp11();
void pl2b_sp11(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    wk->vel_x = (((s32 *)pl2b_sp11_tbl__472)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pshl2b_set(wk, 0);
        wk->shell_cnt += 1;
    }
}

extern void (*pl2b_sp2_tbl__484[])();
void pl2b_sp2();
void pl2b_sp2(PLW *wk) {
    pl2b_sp2_tbl__484[wk->step]();
}

void pl2b_sp20(PLW *wk);
void pl2b_sp20(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    temp_v1 = wk->strength;
    switch (temp_v1) {
    case 0:
        wk->vel_x = 0x30000;
        wk->vel_y = 0x40000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x48000;
        wk->vel_y = 0x50000;
        goto block_9;
    case 2:
        wk->vel_x = 0x60000;
        wk->vel_y = 0x60000;
        goto block_9;
    }
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
}

M2C_UNK pl_jump_sd();
void pl2b_sp21();
void pl2b_sp21(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
    }
    pl_char_move(wk);
}

M2C_UNK pls2b_set(PLW *, M2C_UNK);
void pl2b_sp22();
void pl2b_sp22(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pls2b_set(wk, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl2b_sp3_tbl__512[2])();
void pl2b_sp3();
void pl2b_sp3(PLW *wk) {
    pl2b_sp3_tbl__512[wk->step]();
}

void pl2b_sp30(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
}

extern void (*pl2b_sp4_tbl__521[])();
void pl2b_sp4();
void pl2b_sp4(PLW *wk) {
    pl2b_sp4_tbl__521[wk->step]();
}

M2C_UNK combo_calc();
void pl2b_sp40();
void pl2b_sp40(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
}

void pl2b_sp41();
void pl2b_sp41(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x30, 0x44);
    }
    pl_char_move(wk);
}

void pl2b_sp42();
void pl2b_sp42(PLW *wk) {
    u8 temp_a1;

    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        temp_a1 = wk->strength;
        switch (temp_a1) {                          /* irregular */
        case 0:
            wk->timer = 1;
            wk->vel_x = -0x10000;
block_9:
            break;
        case 1:
            wk->timer = 2;
            wk->vel_x = -0x18000;
            goto block_9;
        case 2:
            wk->timer = 3;
            wk->vel_x = -0x20000;
            goto block_9;
        }
        wk->acc_x = 0;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl2b_sp43();
void pl2b_sp43(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
        }
    }
}

void pl2b_sp44();
void pl2b_sp44(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pls2b_set(wk, 2);
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_y = 0x90000;
            wk->acc_y = -0x6000;
block_11:;
            break;
        case 1:
            wk->vel_y = 0xB0000;
            wk->acc_y = -0x6000;
            goto block_11;
        case 2:
            wk->vel_y = 0xD0000;
            wk->acc_y = -0x6000;
            goto block_11;
        }
        wk->vel_x = -0x80000;
        wk->acc_x = 0x8000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_jump_sd(wk);
    }
}

M2C_UNK pl_jump_sub();
void pl2b_sp45();
void pl2b_sp45(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2b_sp46();
void pl2b_sp46(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1B);
    }
    pl_char_move(wk);
}

extern void (*pl2b_sp5_tbl__580[])();
void pl2b_sp5();
void pl2b_sp5(PLW *wk) {
    pl2b_sp5_tbl__580[wk->step]();
}

void pl2b_sp50();
void pl2b_sp50(PLW *wk) {
    wk->step += 1;
    wk->hit_flag = 0;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x1E);
}

void pl2b_sp51();
void pl2b_sp51(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x20, 0x3C);
    }
    pl_char_move(wk);
}

void pl2b_sp52();
void pl2b_sp52(PLW *wk) {
    pl_char_move(wk);
    wk->step += 1;
}

M2C_UNK super_time_set(PLW *);
void pl2b_sp53();
void pl2b_sp53(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

extern u8 pl2b_sp54_tbl__605[];
void pl2b_sp54();
void pl2b_sp54(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    wk->vel_x = (((s32 *)pl2b_sp54_tbl__605)[wk->frm_02]);
    wk->frm_02 = 0;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    pl_rate_add_x(wk);
    if (wk->hit_flag == 1) {
        wk->hit_flag = 0;
        CpSnd_pl_vo_Req(wk, 0x30);
    }
}

extern void (*pl2b_sp6_tbl__617[2])();
void pl2b_sp6();
void pl2b_sp6(PLW *wk) {
    pl2b_sp6_tbl__617[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl2b_sp60();
void pl2b_sp60(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

extern void (*pl2b_sp7_tbl__626[])();
void pl2b_sp7();
void pl2b_sp7(PLW *wk) {
    pl2b_sp7_tbl__626[wk->step]();
}

void pl2b_sp70();
void pl2b_sp70(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0x8000;
    wk->acc_x = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x1F);
}

M2C_UNK pls2b_set(PLW *, M2C_UNK);
void pl2b_sp71();
void pl2b_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 1;
        pls2b_set(wk, 2);
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        wk->vel_x = 0x60000;
        wk->vel_y = 0x90000;
        wk->acc_x = -0x8000;
        wk->acc_y = -0x6000;
        return;
    }
    pl_rate_dir_x(wk);
}

void pl2b_sp72();
void pl2b_sp72(PLW *wk) {
    pl_rate_dir_x(wk);
    pl_rate_add_y(wk);
    if (wk->vel_x < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl2b_sp73();
void pl2b_sp73(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x20);
    }
    pl_char_move(wk);
}

extern void (*pl2b_nage_tbl__660[])();
void pl2b_nage();
void pl2b_nage(PLW *wk) {
    pl2b_nage_tbl__660[wk->step](wk);
    catch_hosei0(wk);
}

void pl2b_nage0();
void pl2b_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 1);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 2);
}

M2C_UNK pl_kick0_sd(PLW *);
void pl2b_nage1();
void pl2b_nage1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            ef_sp_gr_hit_set(wk, 0x60, 0);
            Vib_req((s32) wk->slot, 3);
            catch_out(wk, 0x1F);
            return;
        }
        catch_out(wk, 0x20);
        ef_phit_set(wk, -0x20, 0x20);
        Vib_req((s32) wk->slot, 3);
        pl_kick0_sd(temp_s0);
        return;
    }
    pl_char_move(wk);
}

void pl2b_nage2();
void pl2b_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] == 0) {
            wk->dir ^= 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}
