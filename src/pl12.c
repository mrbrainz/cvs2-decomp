#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl12_special();
extern void (*pl12_sp0_tbl__426[])();
void pl12_sp0();
void vs29_appear0();
void vs17_appear0_00202370();
void vs16_appear0_002022E0();
void pl12_win0();
void pl12_appear0();
s32 pl_atck_move();
void pl12_sit_p02();
s32 efct12_set();
void pl12_init();
void em12_special();

void pl12_init(PLW *wk) {
    efct12_set();
}

extern void (*pl12_win_tbl__42[])();
void pl12_win();
void pl12_win(PLW *wk) {
    pl12_win_tbl__42[wk->step]();
}

void pl12_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl12_win1();
void pl12_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038E5C0[];
void pl12_win2();
void pl12_win2(PLW *wk) {
    PLW *hp_opp = wk->opp;
    wk->step += 1;
    if (hp_opp->char_id == CHAR_ROK) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x56);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038E5C0 + wk->win_pose) + 0x2C);
}

void pl12_win3();
void pl12_win3(PLW *wk) {
    if (wk->frm_03 == 5) {
        wk->frm_03 = 0;
        pls12_set(wk, 0);
    }
    score_wait_wait(wk);
}

extern void (*pl12_appear_tbl__71[2])();
extern void (*vs01_appear_tbl__72[2])();
extern void (*vs16_appear_tbl__73[2])();
extern void (*vs17_appear_tbl__74[])();
extern void (*vs29_appear_tbl__75[2])();
void pl12_appear();
void pl12_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    switch (temp_v1) {                              /* irregular */
    case 1:
        vs01_appear_tbl__72[wk->step]();
        return;
    case 22:
        vs16_appear_tbl__73[wk->step]();
        return;
    case 23:
        vs17_appear_tbl__74[wk->step]();
        return;
    case 41:
        vs29_appear_tbl__75[wk->step]();
        return;
    default:
        if (wk->slot == Sys->unk_03B[0xD6]) {
            pl_to_normal();
            return;
        }
        pl12_appear_tbl__71[wk->step]();
        return;
    }
}

void pl12_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl12_appear1();
void pl12_appear1(PLW *wk) {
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

M2C_UNK pls12_set(PLW *, M2C_UNK);
void vs01_appear0_00202200();
void vs01_appear0_00202200(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
    pls12_set(wk, 2);
}

void vs01_appear1_00202250();
void vs01_appear1_00202250(PLW *wk) {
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
        if (wk->frm_03 == 1) {
            wk->frm_03 = 0;
            pls12_set(wk, 1);
        }
    }
}

void vs16_appear0_002022E0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void vs16_appear1_00202300();
void vs16_appear1_00202300(PLW *wk) {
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

void vs17_appear0_00202370(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x52);
}

void vs17_appear1_00202390();
void vs17_appear1_00202390(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pl_char_move(wk);
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SYS, 0x53);
        }
    }
}

void vs17_appear2();
void vs17_appear2(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (temp_s0->frm_03 == 2) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x54);
    }
}

void vs17_appear3();
void vs17_appear3(PLW *wk) {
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

void vs29_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x55);
}

void vs29_appear1();
void vs29_appear1(PLW *wk) {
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

extern void (*pl12_nk_tbl__169[2])();
extern void (*pl12_np_tbl__168[])();
extern void (*pl12_sk_tbl__171[2])();
extern void (*pl12_sp_tbl__170[])();
void pl12_atck();
void pl12_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl12_np_tbl__168[wk->step]();
            return;
        }
        pl12_nk_tbl__169[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl12_sp_tbl__170[wk->step]();
        return;
    }
    pl12_sk_tbl__171[wk->step]();
}

void pl12_nml_p00(void *arg0, s32 arg1);
void pl12_nml_p00(void *arg0, s32 arg1) {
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

void pl12_nml_p02();
void pl12_nml_p02(PLW *wk) {
    pl_atck_move();
    if ((wk->hit_flag != 0) && (wk->is_cpu == 0) && ((wk->atck_btn & 0x700) == 0x400) && ((wk->lever & 0xF) == 6)) {
        wk->crouch = 0;
        wk->unk_1F8[0] = 1;
        wk->is_kick = 0;
        wk->strength = 2;
        wk->step = 2;
        pl_atck_nml((s32) wk, 0x1E);
    }
}

void pl12_nml_k00();
void pl12_nml_k00(void *arg0, s32 arg1) {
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

void pl12_sit_p00();
void pl12_sit_p00(PLW *wk) {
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
            wk->crouch = 0;
            wk->step = 2;
            pl_atck_nml((s32) wk, 0x1E);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HP);
        break;
    }
}

void pl12_sit_p02(PLW *wk) {
    wk->crouch = 0;
    pl_atck_move();
}

void pl12_sit_k00();
void pl12_sit_k00(PLW *wk) {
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

void pl12_jatck_set(PLW *wk);
void pl12_jatck_set(PLW *wk) {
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

static s32 cmd_barn_ck(s32 arg0);
static s32 cmd_bwolf_ck(s32 arg0);
static s32 cmd_cshoot_ck(s32 arg0);
s32 cmd_gc12_ck();
static s32 cmd_pdunk_ck(s32 arg0);
static s32 cmd_powerg_ck(s32 arg0);
s32 cmd_provoke_ck_00203080(s32);
static s32 cmd_pwave_ck(s32 arg0);
static s32 cmd_rtackle_ck(s32 arg0);
void pl12_special_ck();
void pl12_special_ck(s32 arg0) {
    if ((cmd_rtackle_ck(arg0) == 0) && (cmd_powerg_ck(arg0) == 0) && (cmd_bwolf_ck(arg0) == 0) && (cmd_pwave_ck(arg0) == 0) && (cmd_pdunk_ck(arg0) == 0) && (cmd_barn_ck(arg0) == 0) && (cmd_cshoot_ck(arg0) == 0) && (cmd_provoke_ck_00203080(arg0) == 0)) {
        cmd_gc12_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc12_ck(s32 arg0) {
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

static s32 cmd_rtackle_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (chg_28p_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_powerg_ck(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *)(arg0 + 0x2E8);
    if (cmd_21416p_check((PLW *)arg0, temp_s1) == 1) {
        if ((M2C_FIELD((PLW *)arg0, u8 *, 0x1D6) == 0) &&
            (super_ck((PLW *)arg0) == 1) &&
            (super_ok_ck((PLW *)arg0) == 1)) {
            pl_super_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8)M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *)arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_bwolf_ck(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x2F0;
    if (cmd_236236k_check(arg0, temp_s1) == 1) {
        if ((M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_pdunk_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2F8);
    if (cmd_623k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_pwave_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2C0;
    if (cmd_236p_check(arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_barn_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C8);
    if (cmd_214p_check((PLW *)arg0, temp_s0) == 1) {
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

static s32 cmd_cshoot_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_214k_check((PLW *)arg0, temp_s0) == 1 &&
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

s32 cmd_start_check();
s32 cmd_provoke_ck_00203080(s32 arg0) {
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

s32 em12_special_ck();
s32 em12_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 4:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 1:
    case 2:
    case 3:
    case 7:
        return 1;
    case 0:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return 1;
        }
        break;
    case 5:
    case 6:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return em_super_ck();
        }
        break;
    }
    return 0;
}

void em12_special(PLW *wk) {
    pl12_special(wk);
}

extern void (*pl12_sp_tbl__421[])();
void pl12_special(PLW *wk) {
    pl12_sp_tbl__421[(u16) wk->sp_id]();
}

void pl12_sp0(PLW *wk) {
    pl12_sp0_tbl__426[wk->step]();
}

void pl12_sp00();
void pl12_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 2);
}

M2C_UNK pshl12_00_set(PLW *, s32);
void pl12_sp01();
void pl12_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl12_00_set(wk, (wk->strength + 6) & 0xFF);
    }
}

extern void (*pl12_sp1_tbl__441[])();
void pl12_sp1();
void pl12_sp1(PLW *wk) {
    pl12_sp1_tbl__441[wk->step]();
}

void pl12_sp10();
void pl12_sp10(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0xC0000;
        wk->vel_y = 0x5000;
block_9:
        break;
    case 1:
        wk->vel_x = 0xC0000;
        wk->vel_y = 0x7800;
        goto block_9;
    case 2:
        wk->vel_x = 0xC0000;
        wk->vel_y = 0xA000;
        goto block_9;
    }
    wk->acc_x = 0;
    wk->acc_y = -0x1000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 5);
}

M2C_UNK pls12_set(PLW *, M2C_UNK);
void pl12_sp11();
void pl12_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pls12_set(wk, 3);
    }
}

void pl12_sp12();
void pl12_sp12(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 8);
    }
}

extern void (*pl12_sp2_tbl__466[])();
void pl12_sp2();
void pl12_sp2(PLW *wk) {
    pl12_sp2_tbl__466[wk->step]();
}

void pl12_sp20();
void pl12_sp20(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0;
        wk->vel_y = 0x50000;
block_8:
        break;
    case 1:
        wk->vel_x = 0x8000;
        wk->vel_y = 0x70000;
        goto block_8;
    case 2:
        wk->vel_x = 0x10000;
        wk->vel_y = 0x90000;
        goto block_8;
    }
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xB);
}

void pl12_sp21(PLW *wk);
void pl12_sp21(PLW *wk) {
    s8 temp_a0;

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
    if (wk->frm_03 == 0) {
        wk->step++;
        wk->air_flag = 1;
        ef_jmp_set(wk);
    }
}

void pl12_sp22(PLW *wk);
void pl12_sp22(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_02;
    if (temp_v1) {
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - temp_v1;
        } else {
            wk->pos_x += temp_v1;
        }
        wk->frm_02 = 0;
    }
    pl_rate_add(wk);
    if (wk->vel_y <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0xE);
    }
}

void pl12_sp23();
void pl12_sp23(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0xF);
    }
}

extern void (*pl12_sp3_tbl__509[])();
void pl12_sp3();
void pl12_sp3(PLW *wk) {
    pl12_sp3_tbl__509[wk->step]();
}

void pl12_sp30();
void pl12_sp30(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x40000;
        wk->vel_y = 0x60000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x40000;
        wk->vel_y = 0x70000;
        goto block_9;
    case 2:
        wk->vel_x = 0x40000;
        wk->vel_y = 0x80000;
        goto block_9;
    }
    wk->acc_x = 0;
    wk->acc_y = -0x8000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x10);
}

void pl12_sp31();
void pl12_sp31(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
    }
}

void pl12_sp32();
void pl12_sp32(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x13);
    }
}

extern void (*pl12_sp4_tbl__534[2])();
void pl12_sp4();
void pl12_sp4(PLW *wk) {
    pl12_sp4_tbl__534[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl12_sp40();
void pl12_sp40(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x14);
}

extern void (*pl12_sp5_tbl__543[])();
void pl12_sp5();
void pl12_sp5(PLW *wk) {
    pl12_sp5_tbl__543[wk->step]();
}

M2C_UNK combo_calc();
void pl12_sp50();
void pl12_sp50(PLW *wk) {
    wk->step += 1;
    combo_calc();
    wk->unk_3C0[0] = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
}

void pl12_sp51();
void pl12_sp51(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0, 0x70);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl12_sp52();
void pl12_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl12_sp53(PLW *wk);
void pl12_sp53(PLW *wk) {
    u8 *p = (u8 *)&wk->unk_3C0[0];
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pshl12_00_set(wk, (s32) wk->strength);
        if (*p == 1) {
            ef_bomb_set(wk, -0x10, 0);
        } else {
            ef_bomb_set(wk, -0x50, 0);
        }
        cam_shake_set(1U);
        *p += 1;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
    }
}

extern void (*pl12_sp6_tbl__575[])();
void pl12_sp6();
void pl12_sp6(PLW *wk) {
    pl12_sp6_tbl__575[wk->step]();
}

void pl12_sp60(PLW *wk);
void pl12_sp60(PLW *wk) {
    u8 temp_v1;
    u8 *s0 = (u8 *)wk + 0x3C0;

    wk->step += 1;
    combo_calc();
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0xC0000;
        wk->vel_y = 0x5000;
block_10:
        break;
    case 1:
        wk->vel_x = 0xC0000;
        wk->vel_y = 0x8000;
        goto block_10;
    case 2:
        wk->vel_x = 0xC0000;
        wk->vel_y = 0xA000;
        goto block_10;
    }
    wk->acc_x = 0;
    wk->acc_y = -0x1000;
    rate_x_dir(wk);
    s0[1] = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
}

void pl12_sp61();
void pl12_sp61(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0, 0x34);
    }
    pl_char_move(wk);
}

void pl12_sp62();
void pl12_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl12_sp63();
void pl12_sp63(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pls12_set(wk, 5);
    }
}

void pl12_sp64();
void pl12_sp64(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (wk->hit_flag != 0) {
        wk->step = 6;
        wk->hit_flag = 0;
        wk->air_flag = 0;
        wk->vel_x = 0x20000;
        wk->acc_x = -0x1000;
        wk->vel_y = 0;
        wk->acc_y = 0;
        rate_x_dir(wk);
        land_pos_set(wk);
        cam_shake_set(2U);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1B);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1E);
    }
}

void pl12_sp66();
void pl12_sp66(PLW *arg0) {
    void *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x3C0;
    pl_jump_sub();
    pl_char_move(arg0);
    if (arg0->frm_03 == 2) {
        arg0->frm_03 = 0;
        arg0->vel_x = 0;
        arg0->acc_x = 0;
        cam_shake_set(1U);
        M2C_FIELD(temp_s1, u8 *, 1) += 1;
    }
    if ((s8) arg0->frm_flags < 0) {
        arg0->step += 1;
        pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x21);
    }
}

void pl12_sp67();
void pl12_sp67(PLW *wk) {
    PLW *hp_opp = wk->opp;
    if ((s8) wk->frm_flags < 0) {
        if (wk->hit_flag != 0) {
            hp_opp->juggle_cnt = 0;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl12_sp7_tbl__631[])();
void pl12_sp7();
void pl12_sp7(PLW *wk) {
    pl12_sp7_tbl__631[wk->step]();
}

void pl12_sp70();
void pl12_sp70(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
}

void pl12_sp71();
void pl12_sp71(PLW *wk) {
    s8 temp_a1;
    u8 temp_v1;

    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->air_flag = 1;
        wk->vel_x = 0x40000;
        wk->acc_x = 0;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_y = 0x60000;
            wk->acc_y = -0x4000;
block_11:;
            break;
        case 1:
            wk->vel_y = 0x6C000;
            wk->acc_y = -0x4000;
            goto block_11;
        case 2:
            wk->vel_y = 0x78000;
            wk->acc_y = -0x4000;
            goto block_11;
        }
        rate_x_dir(wk);
    }
}

void pl12_sp72();
void pl12_sp72(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_y < 0x5A000) {
        wk->step += 1;
        wk->hit_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x27);
    }
    pl_char_move(wk);
}

void pl12_sp73();
void pl12_sp73(PLW *wk) {
    s8 temp_a1;

    pl_jump_sub();
    if (wk->vel_y < 0x24000) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->vel_x = 0x50000;
        wk->acc_x = 0;
        wk->vel_y = 0x18000;
        wk->acc_y = -0x8000;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl12_sp74();
void pl12_sp74(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2A);
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pls12_set(wk, 4);
    }
}

extern void (*pl12_sp8_tbl__670[])();
void pl12_sp8();
void pl12_sp8(PLW *wk) {
    pl12_sp8_tbl__670[wk->step]();
}

void pl12_sp80(PLW *wk);
void pl12_sp80(PLW *wk) {
    s32 temp_s0;

    wk->step += 1;
    temp_s0 = (wk->strength == 0) ? 2 : 3;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, temp_s0);
}

void pl12_sp81();
void pl12_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl12_00_set(wk, (wk->strength + 6) & 0xFF);
    }
}

extern void (*pl12_sp9_tbl__688[])();
void pl12_sp9();
void pl12_sp9(PLW *wk) {
    pl12_sp9_tbl__688[wk->step]();
}

void pl12_sp90();
void pl12_sp90(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->vel_x = 0;
    wk->vel_y = 0x50000;
    wk->acc_x = 0;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x2D);
}

void pl12_sp91(PLW *wk);
void pl12_sp91(PLW *wk) {
    s8 temp_a0;

    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir == 0) {
            wk->pos_x -= temp_a0;
        } else {
            wk->pos_x += temp_a0;
        }
        wk->frm_02 = 0;
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
    }
}

void pl12_sp92(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_02;
    if (temp_v1) {
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - temp_v1;
        } else {
            wk->pos_x += temp_v1;
        }
        wk->frm_02 = 0;
    }
    pl_rate_add(wk);
    if (wk->vel_y <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0xE);
    }
}


void pl12_sp93();
void pl12_sp93(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0xF);
    }
}

extern void (*pl12_jnage_tbl__732[2])();
extern void (*pl12_nage_tbl__731[])();
void pl12_nage();
void pl12_nage(PLW *wk) {
    if (wk->unk_1DA[2] != 2) {
        pl12_nage_tbl__731[wk->step]();
        catch_hosei0(wk);
        return;
    }
    pl12_jnage_tbl__732[wk->step]();
    catch_hosei0(wk);
}

void pl12_nage0();
void pl12_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0);
        return;
    }
    wk->dir = (wk->dir + 1) & 1;
    wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    pl_char_set(wk, ANIM_KIND_SP, 1);
}

void pl12_nage1();
void pl12_nage1(PLW *wk) {
    if (wk->frm_03 == 1) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 0) {
            ef_phit_set(wk, -0x35, 0x48);
            catch_out(wk, 0x23);
            return;
        }
        catch_out(wk, 0x24);
        return;
    }
    pl_char_move(wk);
}

void pl12_nage2();
void pl12_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] != 0) {
            wk->dir = (wk->dir + 1) & 1;
            wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl12_jnage0();
void pl12_jnage0(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 4);
    }
    pl_char_move(wk);
}

void pl12_jnage1();
void pl12_jnage1(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}
