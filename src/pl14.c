#include "common.h"
#include "plw.h"
#include "m2c.h"
void kabe_jmp_set_00209CF0(PLW *wk, s32 x);
void pl14_special();
extern void (*pl14_sp0_tbl__400[])();
void pl14_sp0();
void pl14_win0();
void pl14_spa0();
void pl14_appear220();
void pl14_appear020();
void pl14_appear0();
void kabe_jmp_set_R_00209CB0();
extern s32 scroll_work[];
void kabe_jmp_set_L_00209CD0();
void pl14_win3();
s32 efct14_set();
void pl14_init();
void em14_special();

void pl14_init(PLW *wk) {
    efct14_set();
}

extern void (*pl14_win_tbl__42[])();
void pl14_win();
void pl14_win(PLW *wk) {
    pl14_win_tbl__42[wk->step]();
}

void pl14_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl14_win1();
void pl14_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038E920[];
void pl14_win2();
void pl14_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038E920 + wk->win_pose) + 0x2C);
}

void pl14_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl14_appear_tbl02__67[2])();
extern void (*pl14_appear_tbl22__68[2])();
extern void (*pl14_appear_tbl__66[2])();
void pl14_appear();
void pl14_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    switch (temp_v1) {                              /* irregular */
    case 2:
        pl14_appear_tbl02__67[wk->step]();
        return;
    case 34:
        pl14_appear_tbl22__68[wk->step]();
        return;
    default:
        if (wk->slot == Sys->unk_03B[0xD6]) {
            pl_to_normal();
            return;
        }
        pl14_appear_tbl__66[wk->step]();
        return;
    }
}

void pl14_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl14_appear1();
void pl14_appear1(PLW *wk) {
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

void pl14_appear020(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void pl14_appear021();
void pl14_appear021(PLW *wk) {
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

void pl14_appear220(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

void pl14_appear221();
void pl14_appear221(PLW *wk) {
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

extern void (*pl14_nk_tbl__120[])();
extern void (*pl14_np_tbl__119[2])();
extern void (*pl14_sk_tbl__122[])();
extern void (*pl14_sp_tbl__121[2])();
void pl14_atck();
void pl14_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl14_np_tbl__119[wk->step]();
            return;
        }
        pl14_nk_tbl__120[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl14_sp_tbl__121[wk->step]();
        return;
    }
    pl14_sk_tbl__122[wk->step]();
}

void pl14_nml_p00();
void pl14_nml_p00(void *arg0, s32 arg1) {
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

void pl14_nml_k00(void *arg0, M2C_UNK arg1);
void pl14_nml_k00(void *arg0, M2C_UNK arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x28) {
            var_a1 = 8;
        } else {
            if (M2C_FIELD(arg0, u16 *, 0x206) & 4) { ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
                ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0x14000;
                ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = 0; }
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
    pl_atck_nml(arg0, var_a1);
}

void pl14_nml_k02();
void pl14_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
}

void pl14_sit_p00();
void pl14_sit_p00(PLW *wk) {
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

void pl14_sit_k00();
void pl14_sit_k00(PLW *wk) {
    u8 temp_a2;

    wk->step += 1;
    temp_a2 = wk->strength;
    switch (temp_a2) {                              /* irregular */
    case 0:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_LK);
        break;
    case 1:
        wk->step = 2;
        wk->vel_x = 0x98000;
        wk->acc_x = -0x10000;
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_MK);
        ef_smoke_dash_set(wk, (u8) wk->dir);
        break;
    case 2:
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

void pl14_sit_k02();
void pl14_sit_k02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        pl_rate_dir_x(wk);
    }
    if (wk->vel_x < 0) {
        wk->step = 1;
        pl_rate_clr(wk);
        pl_char_set(wk, ANIM_KIND_NML, 0x1E);
    }
}

void pl14_jatck_set(PLW *wk);
void pl14_jatck_set(PLW *wk) {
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

static s32 cmd_benisuzaku_ck(PLW *arg0);
s32 cmd_gc14_ck();
static s32 cmd_jmusasa_ck(s32 arg0);
static s32 cmd_kacyou_ck(s32 arg0);
static s32 cmd_kagerou_ck(s32 arg0);
static s32 cmd_mizudori_ck(s32);
static s32 cmd_musasa_ck(s32 arg0);
s32 cmd_provoke_ck_002089E0(s32);
static s32 cmd_ryuuen_ck(s32 arg0);
static s32 cmd_shinobi_ck(s32 arg0);
static s32 cmd_spshinobi_ck(s32 arg0);
void pl14_special_ck();
void pl14_special_ck(s32 arg0) {
    if ((cmd_benisuzaku_ck((PLW *) arg0) == 0) && (cmd_spshinobi_ck(arg0) == 0) && (cmd_mizudori_ck(arg0) == 0) && (cmd_kacyou_ck(arg0) == 0) && (cmd_ryuuen_ck(arg0) == 0) && (cmd_jmusasa_ck(arg0) == 0) && (cmd_musasa_ck(arg0) == 0) && (cmd_kagerou_ck(arg0) == 0) && (cmd_shinobi_ck(arg0) == 0) && (cmd_provoke_ck_002089E0(arg0) == 0)) {
        cmd_gc14_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc14_ck(s32 arg0) {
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

extern s32 cmd_236p_check(PLW *, s32 *);
extern s32 pl_sp_punch(PLW *, s32 *);
static s32 cmd_kacyou_ck(s32 arg0) {
    s32 *temp_s0 = (s32 *)(arg0 + 0x2C0);

    if (cmd_236p_check((PLW *)arg0, temp_s0) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            if (pl_sp_ok_ck((PLW *)arg0) == 1) {
                pl_special_set((PLW *)arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 0;
                M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
                M2C_FIELD(arg0, u8 *, 0x1AF) = 1;
                pl_sp_punch((PLW *)arg0, temp_s0);
                return 1;
            }
        }
    }
    return 0;
}

static s32 cmd_ryuuen_ck(s32 arg0) {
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

static s32 cmd_jmusasa_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F0;
    if (cmd_214p_check(arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, s8 *, 0x157) != 0) && (land_pos_ck2((PLW *) arg0, -0x16) == 0) && (pl_sp_ok_ck2(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, (s32 *) temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_musasa_ck(s32 arg0) {
    s32 temp_s1;
    s32 temp_s0;

    temp_s0 = arg0 + 0x3C0;
    temp_s1 = arg0 + 0x300;
    if (chg_28p_check(arg0, temp_s1) == 1) {
        if (pl_sp_ok_ck((PLW *)arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8)M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *)arg0, (s32 *)temp_s1);
            M2C_FIELD(temp_s0, s16 *, 6) = (s16)(M2C_FIELD(temp_s1, s16 *, 6) & 0xF);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_shinobi_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (cmd_41236k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_kagerou_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2F8);
    if (chg_28k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x7;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_mizudori_ck(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) (arg0 + 0x2D8);
    if (cmd_236236p_check((PLW *) arg0, temp_s1) == 1) {
        if ((M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 3;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_spshinobi_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2E8;
    if (cmd_2141236k_check(arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_benisuzaku_ck(PLW *arg0) {
    s32 temp_v0;
    s8 *temp_s0;

    temp_s0 = (void *) ((u8 *) arg0 + 0x308);
    temp_v0 = cmd_214214p_check(arg0, temp_s0);
    if (temp_v0 == 1) {
        if ((arg0->air_flag != 0) && (land_pos_ck2(arg0, -0x10) == 0) && (super_ck(arg0) == 1) && (super_ok_ck2(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_MAI_CRIMSON_FIREBIRD_DIVER;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_002089E0(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em14_special_ck();
s32 em14_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 1:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 2:
    case 4:
    case 7:
    case 8:
        return 1;
    case 0:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return 1;
        }
        break;
    case 6:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return 1;
        }
        break;
    case 3:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return em_super_ck();
        }
        break;
    case 5:
        return em_super_ck();
    case 9:
        if (M2C_FIELD(arg0, s8 *, 0x157) != 0) {
            return em_super_ck();
        }
        break;
    }
    return 0;
}

void em14_special(PLW *wk) {
    pl14_special(wk);
}

extern void (*pl14_sp_tbl__395[])();
void pl14_special(PLW *wk) {
    pl14_sp_tbl__395[(u16) wk->sp_id]();
}

void pl14_sp0(PLW *wk) {
    pl14_sp0_tbl__400[wk->step]();
}

void pl14_sp00();
void pl14_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

M2C_UNK pshl14_00_set(PLW *, M2C_UNK);
void pl14_sp01();
void pl14_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl14_00_set(wk, 0);
    }
}

extern void (*pl14_sp1_tbl__415[2])();
void pl14_sp1();
void pl14_sp1(PLW *wk) {
    pl14_sp1_tbl__415[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl14_sp10();
void pl14_sp10(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 3);
}

extern void (*pl14_sp2_tbl__424[2])();
void pl14_sp2();
void pl14_sp2(PLW *wk) {
    pl14_sp2_tbl__424[wk->step]();
}

void pl14_sp20();
void pl14_sp20(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 4);
}

void pl14_sp21(PLW *wk);
void pl14_sp21(PLW *wk) {
    s8 temp_a0;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pshl14_00_set(wk, 1);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir == 0) {
            wk->pos_x -= (s8) temp_a0;
        } else {
            wk->pos_x += (s8) temp_a0;
        }
        wk->frm_02 = 0;
    }
}

extern void (*pl14_sp3_tbl__448[])();
void pl14_sp3();
void pl14_sp3(PLW *wk) {
    pl14_sp3_tbl__448[wk->step]();
}

M2C_UNK combo_calc();
void pl14_sp30();
void pl14_sp30(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 7);
}

void pl14_sp31();
void pl14_sp31(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x24, 0x36);
    }
    pl_char_move(wk);
}

M2C_UNK shl_super_time_set(PLW *);
void pl14_sp32();
void pl14_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
    }
}

void pl14_sp33(PLW *wk);
void pl14_sp33(PLW *wk) {
    u8 *p;
    s8 temp_a0;

    p = (u8 *)(u8 *)wk + 0x3C0;
    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 == 4) {
        wk->step += 1;
        return;
    }
    if (temp_a0 == 0) {
        return;
    }
    if (temp_a0 == 3) {
        p[0] = (u8)temp_a0;
        if (wk->strength != 2) {
            pshl14_00_set(wk, 3);
            wk->frm_03 = 0;
            goto end3;
        }
        pshl14_00_set(wk, 6);
        wk->frm_03 = 0;
end3:
        return;
    }
    p[0] = (u8)temp_a0;
    pshl14_00_set(wk, 2);
    wk->frm_03 = 0;
}

extern void (*pl14_sp4_tbl__486[])();
void pl14_sp4();
void pl14_sp4(PLW *wk) {
    pl14_sp4_tbl__486[wk->step]();
}

void pl14_sp40();
void pl14_sp40(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x50000;
        wk->vel_y = 0x40000;
block_9:;
        break;
    case 1:
        wk->vel_x = 0x50000;
        wk->vel_y = 0x40000;
        goto block_9;
    case 2:
        wk->vel_x = 0x50000;
        wk->vel_y = 0x40000;
        goto block_9;
    }
    wk->acc_x = 0;
    wk->acc_y = -0x4000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xA);
}

void pl14_sp41(PLW *wk);
void pl14_sp41(PLW *wk) {
    s8 temp_v0;
    u8 temp_v1;

    temp_v0 = wk->frm_03;
    if (temp_v0 == 0) {
        wk->air_flag = 1;
        pl_rate_add_x();
    } else if (temp_v0 == 2) {
        wk->step += 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {
        case 0:
            wk->vel_x = 0x60000;
            break;
        case 1:
            wk->vel_x = 0x64000;
            break;
        case 2:
            wk->vel_x = 0x68000;
            break;
        }
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl14_sp42();
void pl14_sp42(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xD);
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

extern void (*pl14_sp5_tbl__519[])();
void pl14_sp5();
void pl14_sp5(PLW *wk) {
    pl14_sp5_tbl__519[wk->step]();
}

void pl14_sp50();
void pl14_sp50(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->unk_3C8[0] = 0;
    combo_calc();
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x50000;
        wk->vel_y = 0x40000;
block_9:;
        break;
    case 1:
        wk->vel_x = 0x68000;
        wk->vel_y = 0x40000;
        goto block_9;
    case 2:
        wk->vel_x = 0;
        wk->vel_y = 0x40000;
        goto block_9;
    }
    wk->acc_x = 0;
    wk->acc_y = -0x4000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x10);
}

void pl14_sp51();
void pl14_sp51(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        if (wk->strength == 2) {
            pl_spcom_ef(wk, 0, 0x3A);
            return;
        }
        pl_spcom_ef(wk, -0xE, 0x2C);
    }
}

M2C_UNK super_time_set(PLW *);
void pl14_sp52();
void pl14_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl14_sp53(PLW *wk);
void pl14_sp53(PLW *wk) {
    s8 temp_v0;
    u8 temp_v1;

    temp_v0 = wk->frm_03;
    if (temp_v0 == 0) {
        wk->air_flag = 1;
        pl_rate_add_x();
    } else if (temp_v0 == 2) {
        wk->step += 1;
        wk->hit_flag = 0;
        temp_v1 = wk->strength;
        switch (temp_v1) {
        case 0:
            wk->vel_x = 0x60000;
            break;
        case 1:
            wk->vel_x = 0x68000;
            break;
        case 2:
            wk->vel_x = 0xA0000;
            break;
        }
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl14_sp54(PLW *wk);
void pl14_sp54(PLW *wk) {
    u8 *p = (u8 *)&wk->unk_3C0;

    pl_rate_add();
    if (land_pos_ck((s32)wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->no_atk_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x13);
        ef_sp_gr_hit_set(wk, 0, 0);
    } else if (wk->hit_flag != 0) {
        wk->hit_flag = 0;
        ((s8 *)p)[8] += 1;
        switch (wk->strength) {
        case 0: if (p[8] >= 4) wk->no_atk_flag = 1; break;
        case 1: if (p[8] >= 6) wk->no_atk_flag = 1; break;
        case 2: if (p[8] >= 9) wk->no_atk_flag = 1; break;
        }
    }
    pl_char_move(wk);
}

extern void (*pl14_sp6_tbl__580[])();
void pl14_sp6();
void pl14_sp6(PLW *wk) {
    pl14_sp6_tbl__580[wk->step]();
}

void pl14_sp60();
void pl14_sp60(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x58000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x7C000;
        goto block_9;
    case 2:
        wk->vel_x = 0xA0000;
        goto block_9;
    }
    wk->acc_x = 0;
    wk->vel_y = -0x50000;
    wk->acc_y = 0;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x16);
}

void pl14_sp61();
void pl14_sp61(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
        return;
    }
    pl_char_move(wk);
}

void pl14_sp62();
void pl14_sp62(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1C);
    }
    pl_char_move(wk);
}

void pl14_sp63();
void pl14_sp63(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        ef_gr_set(wk, 0, 0);
    }
}

extern void (*pl14_sp7_tbl__615[])();
void pl14_sp7();
void pl14_sp7(PLW *wk) {
    pl14_sp7_tbl__615[wk->step]();
}

void pl14_sp70(PLW *wk);
void pl14_sp70(PLW *wk) {
    u8 *p;
    wk->step += 1;
    wk->unk_3C8[0] = 0;
    p = (u8 *)wk->unk_3C0;
    switch (wk->strength) {
    case 0:
        p[1] = 0x46;
        break;
    case 1:
        p[1] = 0x55;
        break;
    case 2:
        p[1] = 0x64;
        break;
    default:
        break;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1F);
}

void pl14_sp71(PLW *wk);
void pl14_sp71(PLW *wk) {
    s8 *p = (s8 *)wk->unk_3C0;
    wk->unk_3C0[1] = (s8) wk->unk_3C0[1] - 1;
    if (wk->unk_3C0[1] == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x22);
        return;
    }
    pl_char_move(wk);
    if (wk->hit_flag != 0) {
        wk->step += 1;
        p[1] = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x22);
    }
}

extern void (*pl14_sp8_tbl__637[])();
void pl14_sp8();
void pl14_sp8(PLW *wk) {
    pl14_sp8_tbl__637[wk->step]();
}

void pl14_sp80();
void pl14_sp80(PLW *arg0) {
    void *temp_a2;

    arg0->step += 1;
    arg0->air_flag = 1;
    arg0->unk_19B[0] = 1;
    arg0->unk_3C0[1] = 0x32;
    temp_a2 = (u8 *)arg0 + 0x3C0;
    if (arg0->dir == 0) {
        if (!(M2C_FIELD(temp_a2, u16 *, 6) & 4)) {
            arg0->dir = 0;
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x25);
            kabe_jmp_set_R_00209CB0(arg0);
            arg0->vel_x = -arg0->vel_x;
        } else {
            arg0->dir = 1;
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x28);
            kabe_jmp_set_L_00209CD0(arg0);
            arg0->vel_x = -arg0->vel_x;
        }
    } else if (!(M2C_FIELD(temp_a2, u16 *, 6) & 8)) {
        arg0->dir = 1;
        pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x25);
        kabe_jmp_set_L_00209CD0(arg0);
    } else {
        arg0->dir = 0;
        pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x28);
        kabe_jmp_set_R_00209CB0(arg0);
    }
    arg0->vel_y = 0x90000;
    arg0->acc_x = 0;
    arg0->acc_y = -0x6000;
    rate_x_dir(arg0);
    super_add(arg0, 4);
}

void pl14_sp81(PLW *arg0);
void pl14_sp81(PLW *arg0) {
    s32 var_v0;
    u8 temp_v1;
    void *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x3C0;
    pl_char_move(arg0);
    if (arg0->frm_03 == 0) {
        pl_rate_add(arg0);
        if (land_pos_ck2(arg0, -0xB0) == 0) {
            land_pos_set(arg0);
            arg0->pos_y += 0xB0;
        }
        M2C_FIELD(temp_s1, s8 *, 1) = (s8) (M2C_FIELD(temp_s1, s8 *, 1) - 1);
        if ((u8) M2C_FIELD(temp_s1, s8 *, 1) == 0) {
            arg0->step = 4;
            arg0->vel_x = 0x10000;
            arg0->vel_y = 0;
            arg0->acc_x = 0;
            arg0->acc_y = -0x8000;
            rate_x_dir(arg0);
            pl_char_set(arg0, ANIM_KIND_SP, 0x2B);
            return;
        }
        if ((land_pos_ck2(arg0, -0x40) == 0) && ((u8) arg0->unk_1DE[2] != 0)) {
            arg0->step += 1;
            arg0->unk_19B[0] = 0;
            temp_v1 = arg0->strength;
            switch (temp_v1) { case 0: arg0->vel_x = 0x70000; break; case 1: arg0->vel_x = 0x8C000; break; case 2: arg0->vel_x = 0xA8000; break; }
            arg0->vel_y = -0x50000;
            arg0->acc_x = 0;
            arg0->acc_y = 0;
            rate_x_dir(arg0);
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x2C);
        }
    }
}

void pl14_sp82();
void pl14_sp82(PLW *wk) {

    if (wk->frm_03 == 0) {
        pl_rate_add();
    } else {
        if (wk->dir != 0) {
            wk->pos_fx_x = scroll_work[0x1] + 0xFF600000;
        } else {
            wk->pos_fx_x = scroll_work[0x1] + 0xA00000;
        }
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x2F);
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

void pl14_sp84();
void pl14_sp84(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_rate_add();
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0x11);
        ef_gr_set(wk, 0, 0);
    }
    pl_char_move(wk);
}

void kabe_jmp_set_R_00209CB0(void *a0) {
    kabe_jmp_set_00209CF0(a0, scroll_work[1] + 0x03400000);
}

void kabe_jmp_set_L_00209CD0(void *a0) {
    kabe_jmp_set_00209CF0(a0, scroll_work[1] + 0x01C00000);
}

void kabe_jmp_set_00209CF0(PLW *wk, s32 x) {
    s32 var_a2;

    x -= (wk->pos_fx_x + 0x02800000);
    var_a2 = x / 256;
    wk->vel_x = var_a2 * 0xC;
    if (wk->vel_x >= 0x70000) {
        wk->vel_x = 0x70000;
    }
    if (wk->vel_x < (s32)0xFFF90001) {
        wk->vel_x = -0x70000;
    }
}

extern void (*pl14_sp9_tbl__711[])();
void pl14_sp9();
void pl14_sp9(PLW *wk) {
    pl14_sp9_tbl__711[wk->step]();
}

void pl14_sp90();
void pl14_sp90(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->unk_3C8[0] = 0;
    wk->vel_x = 0x80000;
    wk->vel_y = -0x38000;
    wk->acc_x = 0;
    wk->acc_y = 0;
    rate_x_dir(wk);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x30);
}

void pl14_sp91();
void pl14_sp91(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x10, 0x1A);
    }
    pl_char_move(wk);
}

void pl14_sp92();
void pl14_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl14_sp93();
void pl14_sp93(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x31);
        return;
    }
    pl_char_move(wk);
}

void pl14_sp94();
void pl14_sp94(PLW *arg0) {
    void *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x3C0;
    pl_rate_add();
    if (arg0->hit_flag != 0) {
        arg0->hit_flag = 0;
        M2C_FIELD(temp_s1, s8 *, 8) = (s8) (M2C_FIELD(temp_s1, s8 *, 8) + 1);
        if ((s32) (u8) M2C_FIELD(temp_s1, s8 *, 8) >= (arg0->strength + 3)) {
            arg0->no_atk_flag = 1;
        }
    }
    if (land_pos_ck((s32) arg0) == 1) {
        arg0->step += 1;
        arg0->air_flag = 0;
        land_pos_set(arg0);
        pl_char_set(arg0, ANIM_KIND_SP, 0x34);
    }
    pl_char_move(arg0);
}

extern void (*pl14_spa_tbl__749[2])();
void pl14_spa();
void pl14_spa(PLW *wk) {
    pl14_spa_tbl__749[wk->step]();
}

void pl14_spa0(PLW *wk) {
    wk->step += 1;
    wk->strength = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x38);
}

void pl14_spa1(PLW *wk);
void pl14_spa1(PLW *wk) {
    s8 temp_a0;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pshl14_00_set(wk, 5);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir == 0) {
            wk->pos_x -= temp_a0;
        } else {
            wk->pos_x += (s16) temp_a0;
        }
        wk->frm_02 = 0;
    }
}

extern void (*pl14_jnage_tbl__778[])();
extern void (*pl14_nage_tbl__777[])();
void pl14_nage();
void pl14_nage(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        pl14_nage_tbl__777[wk->step]();
        if (wk->unk_1DA[2] == 0) {
            if (wk->frm_03 == 0) {
                catch_hosei1(wk);
                return;
            }
            land_pos_set(wk);
            catch_hosei0(wk);
            return;
        }
        catch_hosei0(wk);
        return;
    }
    pl14_jnage_tbl__778[wk->step]();
    catch_hosei0(wk);
}

void pl14_nage0();
void pl14_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x35);
    } else {
        wk->dir = (wk->dir + 1) & 1;
        wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x36);
    }
    pl_at_mv_x(wk);
}

void pl14_nage1();
void pl14_nage1(PLW *wk) {
    if (wk->frm_03 == 2) {
        if (wk->unk_1DA[2] != 0) {
            ef_sp_gr_hit_set(wk, 0x30, 0);
        }
        wk->frm_03 = 0;
    }
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            catch_out(wk, 0x15);
            return;
        }
        catch_out(wk, 0x16);
        return;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
}

void pl14_nage2();
void pl14_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] == 1) {
            wk->dir = (wk->dir + 1) & 1;
        }
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
}

void pl14_jnage0();
void pl14_jnage0(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0;
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = -0x8000;
}

void pl14_jnage1();
void pl14_jnage1(PLW *wk) {
    s16 temp_a1;

    if (wk->frm_03 == 0) {
        pl_rate_add_y();
        if (land_pos_ck2(wk, -0x10) == 1) {
            wk->step += 1;
            wk->air_flag = 0;
            land_pos_set(wk);
            temp_a1 = wk->pos_y + 1;
            wk->pos_y = temp_a1;
            wk->vel_x = -0x30000;
            wk->acc_x = 0;
            wk->vel_y = 0x98000;
            wk->acc_y = -0x8000;
            rate_x_dir(wk);
            cam_shake_set(1U);
            ef_sp_gr_hit_set(wk, 0, 0);
            pl_char_set(wk, ANIM_KIND_SP, 0x37);
        }
    }
    pl_char_move(wk);
}

void pl14_jnage2();
void pl14_jnage2(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x2F);
        return;
    }
    pl_char_move(wk);
}

void pl14_jnage3();
void pl14_jnage3(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0xF);
        pl_to_normal(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}
