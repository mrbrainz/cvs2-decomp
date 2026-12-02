#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pl0b_spe_land_set(PLW *wk);
extern void (*pl0b_sp0_tbl__511[])();
void pl0b_sp0();
void pl0b_nage10();
void pl0b_appear20();
void pl0b_appear10();
static void win_move();
void pl0b_win2();
s32 efct0b_set();
void pl0b_init();
void em0b_special();

void pl0b_init(PLW *wk) {
    efct0b_set();
}

extern void (*pl0b_win_tbl__42[])();
void pl0b_win();
void pl0b_win(PLW *wk) {
    pl0b_win_tbl__42[wk->step]();
}

void pl0b_win0();
void pl0b_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
    wk->unk_3C5[1] = 0;
}

void pl0b_win1();
void pl0b_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl0b_win2(PLW *wk) {
    wk->step += 1;
}

static void win_move(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*win3_jp__65[])();
void pl0b_win3();
void pl0b_win3(PLW *wk) {
    win3_jp__65[wk->win_pose]();
}

void win_0000(PLW *arg0);
void win_0000(PLW *arg0) {
    s16 temp_v1_2;

    switch (M2C_FIELD(arg0->unk_3C0, u8 *, 6)) {
    case 0:
        M2C_FIELD(arg0->unk_3C0, u8 *, 6) += 1;
        arg0->timer = 0x1E;
        pl_char_set(arg0, ANIM_KIND_SYS, 0x2C);
        break;
    case 1:
        if ((s8) arg0->frm_flags < 0) {
            if (Rnd() & 1) {
                pl_char_set(arg0, ANIM_KIND_SYS, 0x58);
            } else {
                pl_char_set(arg0, ANIM_KIND_SYS, 0x59);
            }
        } else {
            pl_char_move(arg0);
        }
        temp_v1_2 = arg0->timer;
        if (temp_v1_2 == 0) {
            score_wait_set(arg0);
            break;
        }
        arg0->timer = temp_v1_2 - 1;
        break;
    }
}

void win_1000(PLW *wk);
void win_1000(PLW *wk) {
    switch (M2C_FIELD(wk->unk_3C0, u8 *, 6)) {
    case 0:
        M2C_FIELD(wk->unk_3C0, u8 *, 6) += 1;
        pl_char_set(wk, ANIM_KIND_SYS, wk->win_pose + 0x2C);
        return;
    case 1:
        win_move(wk);
        return;
    }
}

void win_2000(PLW *arg0);
void win_2000(PLW *arg0) {
    u8 *temp_v1;
    u8 *cnt;

    temp_v1 = arg0->unk_3C0;
    cnt = &((u8 *)temp_v1)[6];
    switch ((u8) arg0->unk_3C5[1]) {                              /* irregular */
    case 0:
        (*cnt)++;
        pl_char_set(arg0, ANIM_KIND_SYS, arg0->win_pose + 0x2C);
        break;
    case 1:
        pl_char_move(arg0);
        if (arg0->frm_03 != 0) {
            (*cnt)++;
            arg0->frm_03 = 0;
            efct0b_set2(arg0);
            break;
        }
        break;
    case 2:
        win_move(arg0);
        break;
    }
}

extern void (*pl0b_appear_tbl__106[2])();
extern void (*pl0b_appear_vs26_tbl__108[])();
extern void (*pl0b_appear_yuri_tbl__107[])();
void pl0b_appear();
void pl0b_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if (temp_v1 == 0x1C) {
        pl0b_appear_yuri_tbl__107[wk->step]();
        return;
    }
    if (temp_v1 == 0x26) {
        pl0b_appear_vs26_tbl__108[wk->step]();
        return;
    }
    pl0b_appear_tbl__106[wk->step]();
}

void pl0b_appear0();
void pl0b_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl0b_appear1();
void pl0b_appear1(PLW *wk) {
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

void pl0b_appear10(PLW *wk) {
    wk->step += 1;
    wk->unk_3C8[0] = 0x2A;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl0b_appear11(PLW *wk);
void pl0b_appear11(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        s8 *base = (s8 *)wk->unk_3C0;
        u8 *p = (u8 *)(base + 8);
        (*(u8 *)&wk->unk_3C8[0]) -= 1;
        if ((s32) (*(u8 *)&wk->unk_3C8[0]) <= 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SYS, 0x54);
            *p = 0x28;
        }
        pl_char_move(wk);
        return;
    }
    pl_char_move(wk);
}

void pl0b_appear12();
void pl0b_appear12(PLW *wk) {
    (*(u8 *)&wk->unk_3C8[0]) -= 1;
    if ((s32) (*(u8 *)&wk->unk_3C8[0]) <= 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl0b_appear13();
void pl0b_appear13(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x55);
    }
    pl_char_move(wk);
}

void pl0b_appear14();
void pl0b_appear14(PLW *wk) {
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

void pl0b_appear20(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl0b_appear21();
void pl0b_appear21(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        wk->step += 1;
        wk->unk_3C8[0] = 0x38;
        pl_char_set(wk, ANIM_KIND_SYS, 0x54);
        return;
    }
    pl_char_move(wk);
}

void pl0b_appear22();
void pl0b_appear22(PLW *wk) {
    (*(u8 *)&wk->unk_3C8[0]) -= 1;
    if ((s32) (*(u8 *)&wk->unk_3C8[0]) <= 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl0b_appear23();
void pl0b_appear23(PLW *wk) {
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

extern void (*pl0b_nk_tbl__195[2])();
extern void (*pl0b_np_tbl__194[2])();
extern void (*pl0b_sk_tbl__197[2])();
extern void (*pl0b_sp_tbl__196[2])();
void pl0b_atck();
void pl0b_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl0b_np_tbl__194[wk->step]();
            return;
        }
        pl0b_nk_tbl__195[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl0b_sp_tbl__196[wk->step]();
        return;
    }
    pl0b_sk_tbl__197[wk->step]();
}

void pl0b_nml_p00();
void pl0b_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x44) {
            var_a1 = 4;
        } else {
            var_a1 = 5;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl0b_nml_k00();
void pl0b_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1E;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
                var_a1 = 8;
            } else {
                var_a1 = 9;
            }
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x36) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl0b_nml_k01();
void pl0b_nml_k01(PLW *wk) {

    if (wk->frm_03 != 0) {
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 2;
        } else {
            wk->pos_x = wk->pos_x - 2;
        }
    }
    pl_atck_move();
}

void pl0b_sit_p00();
void pl0b_sit_p00(PLW *wk) {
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

void pl0b_sit_k00();
void pl0b_sit_k00(PLW *wk) {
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

void pl0b_jatck_set(PLW *wk);
void pl0b_jatck_set(PLW *wk) {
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

s32 em0b_special_ck();
s32 em0b_special_ck(void *arg0) {
    struct { s8 p[0x200]; u16 v; } *fa_arg0_200;
    u16 temp_a1;

    fa_arg0_200 = (void *)arg0;
    temp_a1 = fa_arg0_200->v;
    switch (temp_a1) {
    case 5:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return em_super_ck();
        }
block_15:
        break;
    case 6:
    case 7:
        return em_super_ck();
    case 0:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            fa_arg0_200->v = 0xAU;
            return 1;
        }
        goto block_15;
    case 4:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return 1;
        }
        goto block_15;
    case 11:
        if ((M2C_FIELD(arg0, s8 *, 4) == 1) && (M2C_FIELD(arg0, s8 *, 5) == 0) && (M2C_FIELD(arg0, s8 *, 6) == 7) && (temp_a1 == 2)) {
            return 1;
        }
        goto block_15;
    case 1:
    case 2:
        return 1;
    }
    return 0;
}

s32 cmd_gc0b_ck();
static s32 com_hadou_ck2(s32 arg0);
static s32 com_jsenpu_ck(PLW *pl);
static s32 com_otosi_ck(s32 arg0);
static s32 com_ouka_ck(s32 arg0);
s32 com_provoke_001E7480(s32);
static s32 com_senpu_ck(s32 arg0);
static s32 com_senpu_ck2(s32 arg0);
static s32 com_sp_hadou_ck();
static s32 com_sp_midare_ck(s32 arg0);
static s32 com_sp_senpu_ck(s32 arg0);
static s32 com_syouryu_ck(s32 arg0);
void pl0b_special_ck();
void pl0b_special_ck(s32 arg0) {
    if ((com_sp_hadou_ck() == 0) && (com_sp_midare_ck(arg0) == 0) && (com_sp_senpu_ck(arg0) == 0) && (com_syouryu_ck(arg0) == 0) && (com_hadou_ck2(arg0) == 0) && (com_otosi_ck(arg0) == 0) && (com_senpu_ck(arg0) == 0) && (com_senpu_ck2(arg0) == 0) && (com_jsenpu_ck((PLW *) arg0) == 0) && (com_ouka_ck(arg0) == 0) && (com_provoke_001E7480(arg0) == 0)) {
        cmd_gc0b_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc0b_ck(s32 arg0) {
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

static s32 com_sp_hadou_ck(PLW *arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) ((u8 *)arg0 + 0x2E8);
    if (cmd_236236p_check(arg0, temp_s1) == 1) {
        if ((super_ck(arg0) == 1) && (arg0->shell_cnt == 0) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_SAK_SHINKU_HADOUKEN;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 com_sp_midare_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F0;
    if (cmd_236236k_check(arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_senpu_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F8;
    if (cmd_214214k_check(arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 7;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_syouryu_ck(s32 arg0) {
    s32 *temp_s0 = (s32 *)(arg0 + 0x2C8);

    if (cmd_623p_check((PLW *)arg0, (s32)temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 1;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_otosi_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x330);
    if (cmd_623k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0xE;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_hadou_ck2(s32 arg0) {
    s32 *temp_s0 = (s32 *) (arg0 + 0x310);

    if (cmd_236p_check((PLW *) arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck((void *) arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xA;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_senpu_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_214k_check((PLW *)arg0, temp_s0) == 1 &&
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

extern void (*pl0b_sp_tbl__502[])();
extern void (*pl0b_sp1_tbl__540[])();
extern void (*pl0b_sp2_tbl__579[])();
extern void (*pl0b_sp3_tbl__615[2])();
extern void (*pl0b_sp4_tbl__624[])();
extern void (*pl0b_sp5_tbl__658[])();
extern void (*pl0b_sp6_tbl__686[])();
extern void (*pl0b_sp7_tbl__755[])();
extern void (*pl0b_sp8_tbl__799[])();
extern void (*pl0b_sp9_tbl__829[])();
extern void (*pl0b_spa_tbl__855[])();
extern void (*pl0b_spb_tbl__883[])();
extern void (*pl0b_sp1_tbl__910[])();
extern void (*pl0b_spd_tbl__953[])();
extern void (*pl0b_spe_tbl__988[])();
extern void (*pl0b_nage_tbl1__1135[])();
extern void (*pl0b_nage_tbl__1134[])();
static s32 com_senpu_ck2(s32 arg0) {
    void *temp_s0;
    u16 lv;
    u8 *p;
    u8 *q;

    temp_s0 = (void *)(arg0 + 0x318);
    if ((M2C_FIELD(arg0, s8 *, 4) == 1) && (M2C_FIELD(arg0, s8 *, 5) == 0) && (M2C_FIELD(arg0, s8 *, 6) == 7) && (M2C_FIELD(arg0, u16 *, 0x200) == 2)) {
        M2C_FIELD(temp_s0, s8 *, 4) = 1;
        if ((cmd_214k_check((PLW *)arg0, temp_s0) == 1) && (M2C_FIELD(arg0, s8 *, 0x157) != 0)) {
            M2C_FIELD(arg0, s8 *, 0x3C4) = 1;
            M2C_FIELD(arg0, s8 *, 0x3C5) = 0;
            lv = M2C_FIELD(arg0, u16 *, 0x4FE);
            p = (u8 *)(arg0 + 0x3C0);
            q = &p[5];
            if (lv & 0x40) {
                *q = 2;
            } else if (lv & 0x20) {
                *q = 1;
            }
            pl_com_clr(temp_s0);
        }
    }
    return 0;
}

static s32 com_jsenpu_ck(PLW *pl) {
    s32 temp_s0;

    temp_s0 = (s32)pl + 0x2E0;
    if (cmd_214k_check(pl, temp_s0) == 1 && pl->air_flag != 0 && pl_sp_ok_ck2(pl) == 1) {
        pl_special_set(pl);
        pl->sp_id = SP_SAK_SHUNPUKYAKU;
        M2C_FIELD(pl, s8 *, 0x1AF) = 1;
        pl_sp_kick(pl, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_ouka_ck(s32 arg0) {
    s32 temp_s0;
    s32 var_a0;

    temp_s0 = arg0 + 0x320;
    if (cmd_236k_check(arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            var_a0 = 0x40;
            if (M2C_FIELD(arg0, s32 *, 0x94) < 0) {
                var_a0 = 0x58;
            }
            if ((var_a0 < (M2C_FIELD(arg0, s16 *, 0x42) + M2C_FIELD(arg0, s16 *, 0x20E))) && (pl_sp_ok_ck2(arg0) == 1)) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 12;
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                pl_sp_kick(arg0, temp_s0);
                return 1;
            }
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 com_provoke_001E7480(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

void pl0b_special();
void pl0b_special(PLW *wk) {
    pl0b_sp_tbl__502[(u16) wk->sp_id]();
}

void em0b_special(PLW *wk) {
    pl0b_special(wk);
}

void pl0b_sp0(PLW *wk) {
    pl0b_sp0_tbl__511[wk->step]();
}

void pl0b_sp00();
void pl0b_sp00(PLW *wk) {
    wk->step += 1;
    wk->unk_3C0[0] = 0;
    wk->unk_3C2[0] = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0xE);
}

extern M2C_UNK sp01_tbl;
void pl0b_sp01(PLW *wk);
void pl0b_sp01(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_3C0[0] != 0) {
            wk->unk_3C0[0] = 0;
            if (M2C_FIELD(wk->unk_3C0, u8 *, 2) != 2) {
                M2C_FIELD(wk->unk_3C0, u8 *, 2) += 1;
                pl_char_set(wk, ANIM_KIND_SP, M2C_FIELD(wk->unk_3C0, u8 *, 2) + 0xF);
                return;
            }
        }
        wk->step += 1;
        wk->unk_196[1] = 1;
        wk->strength = M2C_FIELD(wk, u8 *, 0x3C2);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
        return;
    }
    if (wk->lever2_trg & *(u16 *)((u8 *)&sp01_tbl + (wk->strength * 2))) {
        wk->unk_3C0[0] = 1;
    }
}

M2C_UNK pshl0b_set(PLW *, M2C_UNK);
void pl0b_sp02();
void pl0b_sp02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        CpSnd_pl_vo_Req(wk, 0x28);
        wk->shell_cnt += 1;
        pshl0b_set(wk, 0);
    }
}

void pl0b_sp1();
void pl0b_sp1(PLW *wk) {
    pl0b_sp1_tbl__540[wk->step]();
}

void pl0b_sp10();
void pl0b_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    wk->vel_x = 0x60000;
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xA);
}

void pl0b_sp11(PLW *wk);
void pl0b_sp11(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 < 0) {
        pl_rate_add_x(wk);
        return;
    }
    if (temp_v1 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
        wk->vel_x = 0x18000;
        wk->acc_x = 0;
        wk->acc_y = -0x6000;
        switch (wk->strength) {
        case 0:
            wk->vel_y = 0x50000;
            break;
        case 1:
            wk->vel_y = 0x60000;
            break;
        case 2:
            wk->vel_y = 0x78000;
            break;
        }
        rate_x_dir(wk);
    }
}

void pl0b_sp12();
void pl0b_sp12(PLW *wk) {
    if (wk->vel_y < 0) {
        wk->acc_y = -0x5000;
    }
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0xD);
        return;
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
}

void pl0b_sp13();
void pl0b_sp13(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl0b_sp2();
void pl0b_sp2(PLW *wk) {
    pl0b_sp2_tbl__579[wk->step]();
}

void pl0b_sp20();
void pl0b_sp20(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    super_add(wk, 4);
    wk->unk_3C4 = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x55);
}

void pl0b_sp21(PLW *wk);
void pl0b_sp21(PLW *wk) {
    s8 temp_a2;
    u8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        temp_a2 = wk->step + 1;
        wk->step = temp_a2;
        wk->frm_03 = 0;
        wk->vel_x = 0x38000;
        wk->acc_x = 0;
        wk->acc_y = -0x6000;
        temp_v1 = wk->strength;
        switch (temp_v1) {
        case 0:
            wk->vel_y = 0x30000;
            break;
        case 1:
            wk->vel_y = 0x48000;
            break;
        case 2:
            wk->vel_y = 0x60000;
            break;
        }
        rate_x_dir(wk);
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    }
}

void pl0b_sp22();
void pl0b_sp22(s32 arg0) {
    pl_rate_add_y();
    if (land_pos_ck(arg0) == 1) {
        M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
        land_pos_set((PLW *) arg0);
        M2C_FIELD(arg0, s8 *, 0x157) = 0;
        pl_land_sd(arg0);
        ef_gr_set(arg0, 0, 0);
        if (M2C_FIELD(arg0, u8 *, 0x3C4) != 0) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xB;
            M2C_FIELD(arg0, u8 *, 0x142) = (u8) M2C_FIELD(arg0, u8 *, 0x3C5);
            return;
        }
        pl_char_set((PLW *) arg0, ANIM_KIND_SP, 0x18);
        return;
    }
    pl_rate_add_x(arg0);
    pl_char_move((PLW *) arg0);
}

void pl0b_sp23();
void pl0b_sp23(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl0b_sp3();
void pl0b_sp3(PLW *wk) {
    pl0b_sp3_tbl__615[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl0b_sp30();
void pl0b_sp30(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 9);
}

void pl0b_sp4();
void pl0b_sp4(PLW *wk) {
    pl0b_sp4_tbl__624[wk->step]();
}

void pl0b_sp40(PLW *wk);
void pl0b_sp40(PLW *wk) {
    s32 saved_reg_s0;
    s32 var_s0;
    u8 temp_v1;

    var_s0 = saved_reg_s0;
    wk->step += 1;
    super_add(wk, 4);
    wk->crouch = 0;
    if ((wk->vel_y >= 0) && ((wk->pos_y - wk->ground_y) > 0x28)) {
        wk->acc_y = -0x2800;
    }
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        var_s0 = 0xC000;
        break;
    case 1:
        var_s0 = 0x14000;
        break;
    case 2:
        var_s0 = 0x1C000;
        break;
    }
    if (wk->unk_022 < 0) {
        wk->vel_x = wk->vel_x / 2;
    }
    if (wk->dir != 0) {
        if (wk->vel_x < 0) {
            var_s0 = -var_s0;
            goto block_20;
        }
    } else if (wk->vel_x <= 0) {
        var_s0 = -var_s0;
block_20:;
    }
    wk->vel_x += var_s0;
    wk->acc_x = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x2F);
}

void pl0b_sp41();
void pl0b_sp41(PLW *wk) {
    pl_rate_add_x();
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x30);
        return;
    }
    pl_char_move(wk);
}

void pl0b_sp5();
void pl0b_sp5(PLW *wk) {
    pl0b_sp5_tbl__658[wk->step]();
}

M2C_UNK combo_calc();
void pl0b_sp50();
void pl0b_sp50(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x1C);
}

void pl0b_sp51();
void pl0b_sp51(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->timer = 0x32;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x10, 0x3A);
    }
    pl_char_move(wk);
}

void pl0b_sp52();
void pl0b_sp52(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
    if (wk->timer <= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x1D);
        return;
    }
    pl_char_move(wk);
}

void pl0b_sp53();
void pl0b_sp53(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl0b_set(wk, (wk->strength + 1) & 0xFF);
        wk->shell_cnt += 1;
    }
}

void pl0b_sp6();
void pl0b_sp6(PLW *wk) {
    pl0b_sp6_tbl__686[wk->step]();
}

void pl0b_sp60();
void pl0b_sp60(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->vel_x = 0x80000;
    wk->acc_x = -0x8000;
    rate_x_dir(wk);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
}

M2C_UNK ef_smoke_attack_set(PLW *, M2C_UNK);
void pl0b_sp61();
void pl0b_sp61(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0xF, 0x44);
        ef_smoke_attack_set(wk, 0x10);
    }
    pl_char_move(wk);
}

extern u8 sp62_tbl[];
void pl0b_sp62(PLW *wk);
void pl0b_sp62(PLW *wk) {
    s32 temp_a1;
    s32 var_v1;
    s8 temp_a0;
    u8 *tbl4;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 < 0) {
        wk->step += 1;
        wk->acc_x = -0x8000;
        wk->acc_y = -0x6000;
        temp_a1 = wk->strength * 8;
        wk->vel_x = *(s32 *)(sp62_tbl + temp_a1);
        tbl4 = sp62_tbl + 4;
        wk->vel_y = *(s32 *)(tbl4 + (wk->strength * 8));
        rate_x_dir(wk);
        return;
    }
    if (temp_a0 == 2) {
        wk->frm_03 = 0;
        wk->vel_x = 0x80000;
        wk->acc_x = -0x8000;
        rate_x_dir(wk);
    }
    if (wk->frm_03 == 0) {
        if ((u8) wk->unk_1A3[1] != 0) {
            wk->unk_1A3[1] = 0;
            super_time_set(wk);
        }
        pl_rate_add_x(wk);
        if (wk->dir != 0) {
            var_v1 = wk->vel_x;
        } else {
            var_v1 = -wk->vel_x;
        }
        if (var_v1 < 0) {
            wk->acc_x = 0;
            wk->vel_x = 0;
        }
    }
}

void pl0b_sp63();
void pl0b_sp63(PLW *wk) {
    s32 var_v0;

    if (wk->dir != 0) {
        var_v0 = wk->vel_x;
    } else {
        var_v0 = -wk->vel_x;
    }
    if (var_v0 < 0) {
        wk->step += 1;
        wk->acc_x = 0;
        wk->vel_x = 0;
    } else {
        if (wk->frm_03 == 0) {
            wk->air_flag = 1;
            pl_rate_add_y(wk);
        }
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

M2C_UNK pl_rate_add_y();
void pl0b_sp64();
void pl0b_sp64(PLW *wk) {
    pl_rate_add_y();
    if (wk->vel_y < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl0b_sp65();
void pl0b_sp65(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->atck_flag = 0;
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_move(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

void pl0b_sp7();
void pl0b_sp7(PLW *wk) {
    pl0b_sp7_tbl__755[wk->step]();
}

void pl0b_sp70();
void pl0b_sp70(PLW *wk) {
    wk->step += 1;
    wk->crouch = 1;
    wk->unk_196[2] = 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
}

void pl0b_sp71();
void pl0b_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x20, 0x1C);
    }
}

void pl0b_sp72();
void pl0b_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->vel_x = 0x30000;
        wk->acc_x = 0;
        ef_smoke_attack_set(wk, 0x10);
    }
}

void pl0b_sp73();
void pl0b_sp73(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->acc_x = -0x4000;
    }
    if (wk->vel_x >= 0) {
        pl_rate_dir_x(wk);
    }
}

void pl0b_sp74(PLW *wk);
void pl0b_sp74(PLW *wk) {
    s8 temp_a0;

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
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->vel_x >= 0) {
        pl_rate_dir_x(wk);
    }
}

void pl0b_sp8();
void pl0b_sp8(PLW *wk) {
    pl0b_sp8_tbl__799[wk->step]();
}

void pl0b_sp80(PLW *wk);
void pl0b_sp80(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    super_add(wk, 4);
    temp_v1 = wk->strength;

    switch (temp_v1) {
    case 0:
        wk->vel_x = 0x48000;
        break;
    case 1:
        wk->vel_x = 0x60000;
        break;
    case 2:
        wk->vel_x = 0x78000;
        break;
    }

    wk->acc_x = 0;
    wk->vel_y = -0x50000;
    wk->acc_y = 0;
    rate_x_dir(wk);
    pl_rate_add(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x52);
}

void pl0b_sp81();
void pl0b_sp81(PLW *wk) {
    s8 temp_a1;

    if (wk->hit_flag < 0) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->vel_x = -0x8000;
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x4C);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add(wk);
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 2;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_land_sd(wk);
            pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        }
    }
    pl_char_move(wk);
}

void pl0b_sp82();
void pl0b_sp82(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
    }
}

void pl0b_sp9();
void pl0b_sp9(PLW *wk) {
    pl0b_sp9_tbl__829[wk->step]();
}

void pl0b_sp90();
void pl0b_sp90(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    wk->vel_x = 0x60000;
    wk->acc_x = 0;
    wk->acc_y = 0;
    wk->vel_y = 0;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4A);
    ef_smoke_attack_set(wk, 0x10);
}

void pl0b_sp91();
void pl0b_sp91(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 < 0) {
        pl_rate_add_x(wk);
        return;
    }
    if (temp_v1 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->vel_x = 0x18000;
        wk->acc_x = 0;
        rate_x_dir(wk);
    }
}

void pl0b_sp92();
void pl0b_sp92(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    pl_rate_add_x(wk);
}

void pl0b_spa();
void pl0b_spa(PLW *wk) {
    pl0b_spa_tbl__855[wk->step]();
}

void pl0b_spa0();
void pl0b_spa0(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0xE);
}

void pl0b_spa1();
void pl0b_spa1(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->unk_196[1] = 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3C);
    }
}

void pl0b_spa2();
void pl0b_spa2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        CpSnd_pl_vo_Req(wk, 0x28);
        wk->shell_cnt += 1;
        wk->unk_3C2[1] = 0;
        pshl0b_set(wk, 4);
    }
}

void pl0b_spa3();
void pl0b_spa3(PLW *wk) {
    if ((u8) wk->unk_3C2[1] != 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3F);
        return;
    }
    pl_char_move(wk);
}

void pl0b_spb();
void pl0b_spb(PLW *wk) {
    pl0b_spb_tbl__883[wk->step]();
}

void pl0b_spb0();
void pl0b_spb0(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x42);
    wk->unk_196[2] = 1;
}

void pl0b_spb1();
void pl0b_spb1(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 3;
        wk->air_flag = 0;
        land_pos_set(wk);
        return;
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x33);
    }
}

void pl0b_spb2();
void pl0b_spb2(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        pl_land_sd(wk);
        land_pos_set(wk);
        if (wk->strength != 0) {
            pl_to_sit(wk);
            return;
        }
        pl_to_normal(wk);
    }
}

void pl0b_spc();
void pl0b_spc(PLW *wk) {
    pl0b_sp1_tbl__910[wk->step]();
}

void pl0b_spc0(PLW *wk);
void pl0b_spc0(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    switch (wk->strength) {
    case 0:
        wk->vel_x = 0x34000;
        break;
    case 1:
        wk->vel_x = 0x42000;
        break;
    case 2:
        wk->vel_x = 0x50000;
        break;
    }
    wk->acc_x = 0;
    wk->vel_y = -0x30000;
    wk->acc_y = -0x6000;
    wk->unk_3C7 = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x52);
}

void pl0b_spc1();
void pl0b_spc1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir(wk);
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 2;
            wk->air_flag = 0;
            land_pos_set(wk);
            pl_land_sd(wk);
            if (wk->hit_flag != 0) {
                pl_char_set(wk, ANIM_KIND_SP, 0x4D);
                return;
            }
            pl_char_set(wk, ANIM_KIND_SP, 0x4E);
            return;
        }
        if (wk->hit_flag != 0) {
            wk->hit_flag = 0;
            wk->unk_3C7 += 1;
            if ((s32) wk->unk_3C7 >= 2) {
                wk->no_atk_flag = 1;
            }
        }
    }
}

void pl0b_spc2();
void pl0b_spc2(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 4;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
    }
}

M2C_UNK pl_to_sit();
void pl0b_spc3();
void pl0b_spc3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

void pl0b_spd();
void pl0b_spd(PLW *wk) {
    pl0b_spd_tbl__953[wk->step]();
}

void pl0b_spd0();
void pl0b_spd0(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->vel_x = 0x60000;
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

void pl0b_spd1();
void pl0b_spd1(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 < 0) {
        pl_rate_add_x(wk);
        return;
    }
    if (temp_v1 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
        wk->vel_x = 0x18000;
        wk->acc_x = 0;
        wk->acc_y = -0x6000;
        wk->vel_y = 0x50000;
        rate_x_dir(wk);
    }
}

void pl0b_spd2();
void pl0b_spd2(PLW *wk) {
    if (wk->vel_y < 0) {
        wk->acc_y = -0x5000;
    }
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 1);
        return;
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
}

void pl0b_spd3();
void pl0b_spd3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl0b_spe();
void pl0b_spe(PLW *wk) {
    pl0b_spe_tbl__988[wk->step]();
}

void pl0b_spe0();
void pl0b_spe0(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    wk->timer = 0xA;
    wk->timer2 = 3;
    wk->unk_3CA[0] = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x24);
}

void pl0b_spe1();
void pl0b_spe1(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
        wk->acc_x = 0;
        wk->acc_y = -0x6000;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x18000;
            wk->vel_y = 0x60000;
block_11:
            break;
        case 1:
            wk->vel_x = 0x20000;
            wk->vel_y = 0x70000;
            goto block_11;
        case 2:
            wk->vel_x = 0x28000;
            wk->vel_y = 0x80000;
            goto block_11;
        }
        rate_x_dir(wk);
    }
}

void pl0b_spe2();
void pl0b_spe2(PLW *wk) {
    s16 temp_v0;
    u16 temp_v1;

    if (wk->timer2 != 0) {
        temp_v1 = wk->lever2_trg;
        if (temp_v1 & 0x700) {
            wk->unk_3CA[0] = 1;
            wk->timer2 -= 1;
            wk->step = 4;
        } else {
            temp_v0 = wk->timer;
            if (temp_v0 == 0) {
                if (((u8) wk->unk_3CA[0] == 0) && (temp_v1 & 0x70)) {
                    wk->step = 9;
                    wk->vel_x = 0;
                    wk->acc_x = 0;
                    wk->vel_y = 0;
                    wk->acc_y = -0x5000;
                    CpSnd_pl_vo_Req(wk, 7);
                    pl_char_set(wk, ANIM_KIND_SYS, 0x33);
                }
            } else {
                wk->timer = temp_v0 - 1;
            }
        }
    }
    if (wk->vel_y < 0) {
        wk->acc_y = -0x5000;
    }
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        pl0b_spe_land_set(wk);
        return;
    }
    pl_rate_add_x(wk);
}

void pl0b_spe3();
void pl0b_spe3(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

static s32 pshl_vs_atck_ck(PLW *arg0);
void pl0b_spe4();
void pl0b_spe4(PLW *arg0) {
    pl_char_move(arg0);
    if (arg0->hit_flag == 0) {
        if (pshl_vs_atck_ck(arg0) == 1) {
            arg0->step = 8;
            arg0->vel_y = 0x58000;
            goto block_5;
        }
    } else {
        arg0->step = 8;
        arg0->vel_y = 0x58000;
block_5:;
    }
    if (arg0->vel_y < 0) {
        arg0->acc_y = -0x5000;
    }
    pl_rate_add_y(arg0);
    if (land_pos_ck((s32) arg0) == 1) {
        pl0b_spe_land_set(arg0);
        return;
    }
    pl_rate_add_x(arg0);
    pl_char_move(arg0);
}

void pl0b_spe5();
void pl0b_spe5(PLW *wk) {
    pl_char_move(wk);
    if (wk->vel_y < 0) {
        wk->acc_y = -0x5000;
    }
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        pl0b_spe_land_set(wk);
        return;
    }
    pl_rate_add_x(wk);
}

void pl0b_spe6();
void pl0b_spe6(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
        if ((wk->vel_x * wk->acc_x) > 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x2A);
        }
    }
}

void pl0b_spe7();
void pl0b_spe7(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->dir = (s8) wk->opp_dir;
        pl_to_normal(wk);
    }
}

void pl0b_spe8();
void pl0b_spe8(PLW *wk) {
    pl_char_move(wk);
    if (wk->vel_y < 0) {
        wk->acc_y = -0x5000;
    }
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        pl0b_spe_land_set(wk);
        return;
    }
    pl_rate_add_x(wk);
    if (wk->timer2 != 0) {
        wk->step = 2;
        wk->hit_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x2E - wk->timer2);
    }
}

void pl0b_spe9();
void pl0b_spe9(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->timer = 5;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
    }
}

void pl0b_spea();
void pl0b_spea(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        pl_to_normal(wk);
    }
}

static void pl0b_spe_land_set(PLW *wk) {
    int temp_a1;

    land_pos_set(wk);
    wk->air_flag = 0;
    pl_land_sd(wk);
    ef_gr_set(wk, 0, 0);
    if ((u8) wk->unk_3CA[0] != 0) {
        wk->step = 3;
        pl_char_set(wk, ANIM_KIND_SP, 0x27);
        return;
    }
    wk->step = 6;
    temp_a1 = wk->dir ^ 1;
    wk->dir = temp_a1;
    wk->vel_x = -0x20000;
    wk->acc_x = 0x2000;
    rate_x_dir(wk, temp_a1);
    pl_char_set(wk, ANIM_KIND_SP, 0x28);
}

extern PLW *Hitck_chain_top;
static s32 pshl_vs_atck_ck(PLW *arg0) {
    PLW *var_s0;
    ATKBOX *temp_s1;
    u8 temp_v0;
    u8 temp_v0_2;

    temp_v0 = arg0->frame->atk_idx;
    if (temp_v0 != 0) {
        temp_s1 = &arg0->atk_tbl[temp_v0 & 0xFF];
        var_s0 = Hitck_chain_top;
        while (var_s0 != 0) {
            if ((var_s0->disp_on != 0) && (M2C_FIELD(var_s0, u8 *, 0x140) == 0) && (var_s0->work_status == 1) && (var_s0->routine_0 == 1)) {
                temp_v0_2 = *var_s0->hurt_idx;
                if ((temp_v0_2 != 0) && (hit_range_ck(arg0, var_s0, &temp_s1->box, (HITBOX *)(M2C_FIELD(var_s0, s32 *, 0x160) + ((temp_v0_2 & 0xFF) * 8))) == 1)) {
                    return 1;
                }
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0xC);
        }
    }
    return 0;
}

void pl0b_nage();
void pl0b_nage(PLW *wk) {
    if (wk->unk_1DA[2] != 0) {
        pl0b_nage_tbl1__1135[wk->step]();
        catch_hosei1(wk);
        return;
    }
    pl0b_nage_tbl__1134[wk->step]();
    catch_hosei1(wk);
}

void pl0b_nage00();
void pl0b_nage00(PLW *wk) {
    wk->step += 1;
    wk->wait_timer = 0xB4;
    wk->timer = 0;
    wk->timer2 = 0;
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    wk->unk_3C9 = 0;
    pl_char_set(wk, ANIM_KIND_SP, 2);
}

void pl0b_nage01();
void pl0b_nage01(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v0;

    temp_s1 = wk->opp;
    pl_furi_check(wk);
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->timer;
        if (temp_v0 == 0) {
            wk->timer = temp_v0 + 1;
            catch_dm_calc3(wk, 3);
        } else {
            catch_dm_calc3(wk, 2);
        }
        if ((temp_s1->vital <= 0) || (wk->timer2 != 0)) {
            wk->step += 1;
            wk->air_flag = 1;
            pl_char_set(wk, ANIM_KIND_SP, 3);
            return;
        }
        goto block_8;
    }
block_8:
    if ((wk->timer != 0) && (pl_nige_check(wk, temp_s1) == 1)) {
        wk->timer2 = 1;
    }
}

void pl0b_nage02();
void pl0b_nage02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 4);
        return;
    }
    pl_char_move(wk);
}

void pl0b_nage03();
void pl0b_nage03(PLW *wk) {
    PLW *temp_s0;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        temp_s0 = wk->opp;
        wk->step += 1;
        wk->vel_y = 0;
        wk->acc_x = 0;
        wk->vel_x = 0;
        wk->acc_y = -0x6000;
        catch_out(wk, 1);
        Vib_req((s32) wk->slot, 3);
        ef_phit_set(wk, 0x1C, 0x46);
        if (temp_s0->down_flag != 0) {
            temp_s0->unk_18F = 0;
        }
    }
}

void pl0b_nage04();
void pl0b_nage04(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 5);
        return;
    }
    pl_char_move(wk);
}

void pl0b_nage05();
void pl0b_nage05(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl0b_nage06();
void pl0b_nage06(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_to_normal(wk);
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            return;
        }
        goto block_4;
    }
block_4:
    pl_char_move(wk);
    pl_char_move(wk);
}

void pl0b_nage10(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 6);
}

void pl0b_nage11();
void pl0b_nage11(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        ef_phit_set(wk, -0x48, 0x30);
        wk->acc_x = 0;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x6000;
        if (wk->dir == 0) {
            wk->vel_x = 0x36000;
        } else {
            wk->vel_x = -0x36000;
        }
        catch_out(wk, 5);
    }
}

void pl0b_nage12(PLW *wk);
void pl0b_nage12(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if ((wk->vel_y < 0) && (wk->pos_y <= (wk->ground_y + 0x50))) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 7);
    }
}

void pl0b_nage13();
void pl0b_nage13(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 8);
    }
}
