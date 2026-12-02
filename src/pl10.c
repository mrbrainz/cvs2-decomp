#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl10_special();
void pl10_sp64();
extern void (*pl10_sp0_tbl__462[])();
void pl10_sp0();
void pl10_win0();
void pl10_win3();
void pl10_sp63();
s32 efct10_set();
void pl10_init();
void em10_special();

void pl10_init(PLW *wk) {
    efct10_set();
}

extern void (*pl10_win_tbl__42[])();
void pl10_win();
void pl10_win(PLW *wk) {
    pl10_win_tbl__42[wk->step]();
}

void pl10_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl10_win1();
void pl10_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038E1C0[];
M2C_UNK pls10_set();
void pl10_win2(PLW *wk);
void pl10_win2(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->win_pose;
    switch (temp_v1) {                              /* irregular */
    case 1:
    case 3:
    case 5:
        pls10_set(wk, 6);
        break;
    }
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038E1C0 + wk->win_pose) + 0x2C);
}

void pl10_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl10_appear_tbl__70[2])();
extern void (*vs00_appear_tbl__71_0038E1D0[])();
extern void (*vs11_appear_tbl__72[])();
void pl10_appear();
void pl10_appear(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if (temp_v1 == 0) {
        vs00_appear_tbl__71_0038E1D0[wk->step]();
        return;
    }
    if (temp_v1 == 0x11) {
        vs11_appear_tbl__72[wk->step]();
        return;
    }
    pl10_appear_tbl__70[wk->step]();
}

void pl10_appear0();
void pl10_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pls10_set(wk, 7);
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl10_appear1();
void pl10_appear1(PLW *wk) {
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

void vs00_appear0_001FA960();
void vs00_appear0_001FA960(PLW *wk) {
    wk->step += 1;
    pls10_set(wk, 6);
    pl_char_set(wk, ANIM_KIND_SYS, 0x52);
}

void vs00_appear1_001FA9B0();
void vs00_appear1_001FA9B0(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if (wk->frm_03 == 1) {
            wk->step += 1;
            pl_speech(wk, 2);
            wk->wait_timer = 0xA3;
        }
        pl_char_move(wk);
    }
}

void vs00_appear2_001FAA20();
void vs00_appear2_001FAA20(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x53);
    }
    pl_char_move(wk);
}

void vs00_appear3_001FAA80();
void vs00_appear3_001FAA80(PLW *wk) {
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

void vs11_appear0();
void vs11_appear0(PLW *wk) {
    wk->step += 1;
    pls10_set(wk, 6);
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

void vs11_appear1();
void vs11_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        if (wk->frm_02 != 0) {
            wk->step += 1;
            wk->wait_timer = pl_speech(wk, 3);
        }
        pl_char_move(wk);
    }
}

void vs11_appear2();
void vs11_appear2(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void vs11_appear3();
void vs11_appear3(PLW *wk) {
    if (wk->opp->step == 4) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
    }
}

void vs11_appear4();
void vs11_appear4(PLW *wk) {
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

extern void (*pl10_jatck_tbl__159[2])();
extern void (*pl10_nk_tbl__156[2])();
extern void (*pl10_np_tbl__155[2])();
extern void (*pl10_sk_tbl__158[2])();
extern void (*pl10_sp_tbl__157[2])();
void pl10_atck();
void pl10_atck(PLW *wk) {
    u8 temp_v1;

    temp_v1 = (u8) wk->unk_1F8[0];
    if (temp_v1 == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl10_np_tbl__155[wk->step]();
            return;
        }
        pl10_nk_tbl__156[wk->step]();
        return;
    }
    if (temp_v1 == 1) {
        wk->crouch = 1;
        if ((u8) wk->is_kick == 0) {
            pl10_sp_tbl__157[wk->step]();
            return;
        }
        pl10_sk_tbl__158[wk->step]();
        return;
    }
    pl10_jatck_tbl__159[wk->step]();
}

void pl10_nml_p00();
void pl10_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x21;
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

void pl10_nml_k00();
void pl10_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl10_sit_p00();
void pl10_sit_p00(PLW *wk) {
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

void pl10_sit_k00();
void pl10_sit_k00(PLW *wk) {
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
        if (wk->lever_act & 4) {
            pl_atck_nml((s32) wk, 0x1F);
            break;
        }
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

M2C_UNK pl_land_set(PLW *);
void pl10_jatck00();
void pl10_jatck00(PLW *wk) {
    pl_rate_add();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        pl_land_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl10_jatck_set(PLW *wk);
void pl10_jatck_set(PLW *wk) {
    u8 temp_a2;

    wk->step = 3;
    temp_a2 = wk->strength;
    if ((temp_a2 == 2) && ((u8) wk->is_kick == 0) && (wk->lever_act & 2)) {
        wk->unk_1F8[0] = 2;
        wk->hit_flag = 0;
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 5;
        wk->step = 0;
        pl_atck_nml(wk, 0x20);
        return;
    }
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            switch (temp_a2) {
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
            switch (temp_a2) {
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
        switch (temp_a2) {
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
        switch (temp_a2) {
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

static s32 cmd_aragemi_ck(PLW *wk);
static s32 cmd_aratuika_ck(s32 arg0);
static s32 cmd_dokutuika_ck(s32 arg0);
s32 cmd_gc10_ck();
static s32 cmd_kai_ck(s32 arg0);
static s32 cmd_kototuki_ck(s32 arg0);
static s32 cmd_musiki_ck(s32);
static s32 cmd_oboro_ck(s32 arg0);
static s32 cmd_oni_ck(PLW *pl);
static s32 cmd_orochi_ck(PLW *arg0);
s32 cmd_provoke_ck_001FBAF0(s32);
static s32 cmd_red_ck(s32 arg0);
void pl10_special_ck();
void pl10_special_ck(s32 arg0) {
    if ((cmd_orochi_ck((PLW *) arg0) == 0) && (cmd_musiki_ck(arg0) == 0) && (cmd_kototuki_ck(arg0) == 0) && (cmd_oni_ck((PLW *) arg0) == 0) && (cmd_oboro_ck(arg0) == 0) && (cmd_red_ck(arg0) == 0) && (cmd_kai_ck(arg0) == 0) && (cmd_dokutuika_ck(arg0) == 0) && (cmd_aratuika_ck(arg0) == 0) && (cmd_aragemi_ck((PLW *) arg0) == 0) && (cmd_provoke_ck_001FBAF0(arg0) == 0)) {
        cmd_gc10_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc10_ck(s32 arg0) {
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

s32 em10_special_ck();
s32 em10_special_ck(void *arg0) {
    struct { s8 p[0x1af]; s8 v; } *fa_arg0_1AF;
    struct { s8 p[0x200]; u16 v; } *fa_arg0_200;
    u16 temp_v0;

    fa_arg0_200 = (void *)arg0;
    fa_arg0_1AF = (void *)arg0;
    temp_v0 = fa_arg0_200->v;
    switch (temp_v0) {
    case 0:
        fa_arg0_1AF->v = 0;
        /* fallthrough */
    case 1:
    case 2:
    case 3:
    case 4:
    case 8:
    case 9:
        return 1;
    case 5:
    case 6:
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            return em_super_ck();
        }
        break;
    case 7:
        fa_arg0_200->v = 3U;
        return 1;
    }
    return 0;
}

static s32 cmd_orochi_ck(PLW *arg0) {
    s8 *temp_s1;

    temp_s1 = (s8 *)arg0 + 0x2E8;
    if (cmd_2141236p_check(arg0, temp_s1) == 1) {
        if ((arg0->shell_cnt == 0) && (super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_KYO_SERPENT_WAVE;
            arg0->dir = (s8)arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_musiki_ck(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) (arg0 + 0x2F0);
    if (cmd_236236p_check((PLW *) arg0, temp_s1) == 1) {
        if ((M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 6;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_kototuki_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2E0;
    if (cmd_63214k_check(arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 4;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_oni_ck(PLW *pl) {
    s32 *wk = (s32 *)((u8 *)pl + 0x2C8);

    if (cmd_623p_check(pl, wk) == 1) {
        if (pl_sp_ok_ck(pl) == 1) {
            pl_special_set(pl);
            pl->sp_id = SP_KYO_FIRE_BALL;
            M2C_FIELD(pl, u8 *, 0xA4) = pl->opp_dir;
            M2C_FIELD(pl, s8 *, 0x1AF) = 1;
            pl_sp_punch(pl, wk);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_red_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_421k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_oboro_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x300);
    if (cmd_623k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x8;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_kai_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x308);
    if (cmd_236k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x9;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 cmd_aratuika_ck(s32 arg0) {
    s8 *flag;
    s8 *w1;
    s8 *w2;

    flag = (s8 *)(arg0 + 0x3C0);
    w1 = (s8 *)(arg0 + 0x2D8);
    w2 = (s8 *)(arg0 + 0x338);
    if ((M2C_FIELD(arg0, s8 *, 4) == 1) && (M2C_FIELD(arg0, s8 *, 5) == 0) && (M2C_FIELD(arg0, s8 *, 6) == 7) && (flag[0] == 0) && (((u8 *)flag)[1] == 0) && (M2C_FIELD(arg0, u16 *, 0x200) == 3)) {
        w1[4] = 1;
        w2[4] = 1;
        if (cmd_236p_check(arg0, w1) == 1) {
            flag[0] = 1;
            pl_sp_punch(arg0, w1);
        } else if (cmd_63214p_check(arg0, w2) == 1) {
            flag[0] = -1;
            pl_sp_punch(arg0, w2);
        }
    }
    return 0;
}

static s32 cmd_dokutuika_ck(s32 arg0) {
    s8 *temp_s0;
    s8 *temp_s1;

    temp_s0 = (s8 *) (arg0 + 0x3C0);
    temp_s1 = (s8 *) (arg0 + 0x338);
    if ((M2C_FIELD(arg0, s8 *, 4) == 1) && (M2C_FIELD(arg0, s8 *, 5) == 0) && (M2C_FIELD(arg0, s8 *, 6) == 7) && (temp_s0[0] == 0) && (((u8 *) temp_s0)[1] == 0) && (M2C_FIELD(arg0, u16 *, 0x200) == 0xB)) {
        temp_s1[4] = 1;
        if (cmd_63214p_check(arg0, temp_s1) == 1) {
            temp_s0[0] = 1;
            pl_sp_punch(arg0, temp_s1);
        }
    }
    return 0;
}

static s32 cmd_aragemi_ck(PLW *wk) {
    void *temp_s1;

    temp_s1 = (u8 *)wk + 0x2D8;
    if (cmd_236p_check(wk, temp_s1) == 1) {
        if (pl_sp_ok_ck(wk) == 1) {
            pl_special_set(wk);
            wk->sp_id = SP_KYO_WICKED_CHEW;
            wk->dir = wk->opp_dir;
            wk->atck_flag = 1;
            pl_sp_punch(wk, temp_s1);
            if (wk->strength == 2) {
                wk->sp_id = SP_KYO_POISON_GNAWFEST;
            }
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_001FBAF0(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

void em10_special(PLW *wk) {
    pl10_special(wk);
}

extern void (*pl10_sp_tbl__457[])();
void pl10_special(PLW *wk) {
    pl10_sp_tbl__457[(u16) wk->sp_id]();
}

void pl10_sp0(PLW *wk) {
    pl10_sp0_tbl__462[wk->step]();
}

void pl10_sp00();
void pl10_sp00(PLW *wk) {

    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    if (!(Rnd() & 1)) {
        CpSnd_pl_vo_Req(wk, 0x10);
        wk->wait_timer = 0x51;
    } else {
        CpSnd_pl_vo_Req(wk, 0x11);
        wk->wait_timer = 0x2F;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

void pl10_sp01();
void pl10_sp01(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl10_sp02();
void pl10_sp02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x51);
        return;
    }
    pl_char_move(wk);
}

extern void (*pl10_sp1_tbl__487[])();
void pl10_sp1();
void pl10_sp1(PLW *wk) {
    pl10_sp1_tbl__487[wk->step]();
}

M2C_UNK ef_smoke_dash_set(PLW *, u8);
#include "common.h"
#include "plw.h"
void pl10_sp10(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x10000;
        wk->vel_y = 0x50000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x18000;
        wk->vel_y = 0x70000;
        goto block_9;
    case 2:
        wk->vel_x = 0x20000;
        wk->vel_y = 0x90000;
        goto block_9;
    }
    wk->acc_x = -0x2000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 1);
    pl_at_mv_x(wk);
    ef_smoke_dash_set(wk, (u8) wk->dir);
}

M2C_UNK pls10_set(PLW *, M2C_UNK);
void pl10_sp11(PLW *wk);
void pl10_sp11(PLW *wk) {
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
    temp_a0 = wk->frm_03;
    if (temp_a0 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        pl_jump_sd(wk);
    } else if (temp_a0 == 2) {
        wk->frm_03 = 1;
        pls10_set(wk, 0);
    }
}

M2C_UNK pl_jump_sub();
void pl10_sp12();
void pl10_sp12(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl10_sp13();
void pl10_sp13(PLW *wk) {
    pl_rate_add_y();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 4);
    }
}

extern void (*pl10_sp2_tbl__528[])();
void pl10_sp2();
void pl10_sp2(PLW *wk) {
    pl10_sp2_tbl__528[wk->step]();
}

M2C_UNK ef_smoke_dash_set(PLW *, u8);
void pl10_sp20();
void pl10_sp20(PLW *wk) {
    wk->step += 1;
    wk->air_flag = 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 7);
    ef_smoke_dash_set(wk, (u8) wk->dir);
    pl_jump_sd(wk);
}

void pl10_sp21();
void pl10_sp21(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->acc_y = -0x8000;
        wk->acc_x = 0;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x28000;
            wk->vel_y = 0x80000;
block_11:
            break;
        case 1:
            wk->vel_x = 0x2C000;
            wk->vel_y = 0x90000;
            goto block_11;
        case 2:
            wk->vel_x = 0x30000;
            wk->vel_y = 0xA0000;
            goto block_11;
        }
        rate_x_dir(wk);
    }
}

void pl10_sp22();
void pl10_sp22(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xA);
        return;
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
}

M2C_UNK pl_to_sit();
void pl10_sp23();
void pl10_sp23(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl10_sp3_tbl__561[])();
void pl10_sp3();
void pl10_sp3(PLW *wk) {
    pl10_sp3_tbl__561[wk->step]();
}

void pl10_sp30();
void pl10_sp30(PLW *wk) {
    wk->step += 1;
    wk->unk_3C0[0] = 0;
    wk->unk_3C0[1] = 0;
    wk->vel_x = 0x6C000;
    wk->acc_x = 0;
    rate_x_dir();
    super_add(wk, 4);
    ef_smoke_attack_set(wk, 0x10);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xD);
}

M2C_UNK pl_at_mv_x(PLW *);
void pl10_sp31(PLW *arg0);
void pl10_sp31(PLW *arg0) {
    s8 temp_a0;
    s8 *temp_s0;

    temp_s0 = (s8 *)arg0 + 0x3C0;
    if ((s8)arg0->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(arg0);
    pl_at_mv_x(arg0);
    if (arg0->frm_03 == 1) {
        pl_rate_add_x(arg0);
    }
    if (arg0->frm_03 == -1) {
        temp_a0 = temp_s0[0];
        switch (temp_a0) {                          /* irregular */
        case 1:
            arg0->step = 2;
            temp_s0[0] = 0;
            ((u8 *)temp_s0)[1] += 1;
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x10);
            if (arg0->dir == 0) {
                arg0->pos_x = arg0->pos_x - 0xA;
            } else {
                arg0->pos_x = arg0->pos_x + 0xA;
            }
            CpSnd_pl_vo_Req(arg0, 0x21);
            return;
        case -1:
            arg0->step = 3;
            temp_s0[0] = 0;
            ((u8 *)temp_s0)[1] += 1;
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x13);
            CpSnd_pl_vo_Req(arg0, 0x20);
            break;
        }
    }
}

void pl10_sp32(PLW *arg0);
void pl10_sp32(PLW *arg0) {
    struct { s8 p[0x1]; u8 v; } *fa_temp_s0_1;
    s8 temp_a0_2;
    u16 temp_a0;

    fa_temp_s0_1 = (void *)((u8 *)arg0 + 0x3C0);

    if ((s8) arg0->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(arg0);
    pl_at_mv_x(arg0);
    temp_a0 = arg0->lever_trg;
    if ((temp_a0 & 0x770) && (fa_temp_s0_1->p[0] == 0)) {
        if (temp_a0 & 0x700) {
            fa_temp_s0_1->p[0] = 1;
        } else {
            fa_temp_s0_1->p[0] = -1;
        }
    }
    if ((arg0->frm_03 != 0) && (fa_temp_s0_1->v == 1)) {
        temp_a0_2 = fa_temp_s0_1->p[0];
        switch (temp_a0_2) {
        case 1:
            arg0->step = 3;
            fa_temp_s0_1->p[0] = 0;
            fa_temp_s0_1->v += 1;
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x13);
            if (arg0->dir == 0) {
                arg0->pos_x -= 0x1D;
                return;
            }
            arg0->pos_x += 0x1D;
            return;
        case -1:
            arg0->step = 5;
            fa_temp_s0_1->p[0] = 0;
            fa_temp_s0_1->v += 1;
            arg0->vel_x = -0x6C000;
            arg0->acc_x = 0;
            if (arg0->dir != 0) {
                arg0->vel_x = -arg0->vel_x;
            }
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x16);
            break;
        }
    }
}

void pl10_sp33(PLW *arg0);
void pl10_sp33(PLW *arg0) {
    struct { s8 p[0x1]; u8 v; } *fa_temp_s0_1;
    s8 temp_a0_2;
    u16 temp_a0;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;

    fa_temp_s0_1 = (void *)temp_s0;
    if ((s8)arg0->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(arg0);
    pl_at_mv_x(arg0);
    temp_a0 = arg0->lever_trg;
    if ((temp_a0 & 0x770) && ((s8) M2C_FIELD(temp_s0, s8 *, 0) == 0)) {
        if (temp_a0 & 0x700) {
            M2C_FIELD(temp_s0, s8 *, 0) = 1;
        } else {
            M2C_FIELD(temp_s0, s8 *, 0) = -1;
        }
    }
    if ((arg0->frm_03 != 0) && (fa_temp_s0_1->v == 1)) {
        temp_a0_2 = (s8) M2C_FIELD(temp_s0, s8 *, 0);
        switch (temp_a0_2) {                        /* irregular */
        case 1:
            arg0->step = 4;
            arg0->ignore_def_attr = 1;
            arg0->hit_flag = 0;
            M2C_FIELD(temp_s0, s8 *, 0) = 0;
            fa_temp_s0_1->v += 1;
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x19);
            return;
        case -1:
            arg0->step = 5;
            M2C_FIELD(temp_s0, s8 *, 0) = 0;
            fa_temp_s0_1->v += 1;
            arg0->vel_x = -0x6C000;
            arg0->acc_x = 0;
            if (arg0->dir != 0) {
                arg0->vel_x = -arg0->vel_x;
            }
            pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x16);
            break;
        }
    }
}

void pl10_sp34();
void pl10_sp34(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl10_sp35();
void pl10_sp35(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        wk->timer = 0x10;
        if (wk->dir == 0) {
            wk->pos_x -= 0x14;
            return;
        }
        wk->pos_x += 0x14;
        return;
    }
    pl_char_move(wk);
}

void pl10_sp36();
void pl10_sp36(PLW *wk) {
    s16 temp_v1;

    pl_rate_add_x();
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        wk->frm_time = 1;
        pl_char_move(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_char_move(wk);
    }
}

extern void (*pl10_sp4_tbl__664[])();
void pl10_sp4();
void pl10_sp4(PLW *wk) {
    pl10_sp4_tbl__664[wk->step](wk);
    catch_hosei0(wk);
}

extern s16 sp4_time_tbl__669[];
void pl10_sp40(PLW *wk);
void pl10_sp40(PLW *wk) {
    s32 temp_a1;

    wk->step += 1;
    temp_a1 = wk->strength * 2;
    wk->timer = *((s16 *)((u8 *)sp4_time_tbl__669 + temp_a1));
    wk->vel_x = 0x60000;
    wk->acc_x = 0;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1C);
}

void pl10_sp41();
void pl10_sp41(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        ef_smoke_attack_set(wk, 0x10);
    }
    pl_char_move(wk);
}

void pl10_sp42(PLW *wk);
void pl10_sp42(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v1;
    s32 var_v1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    pl_rate_add_x(wk);
    var_v1 = wk->pos_x - temp_s1->pos_x;
    var_v1 = var_v1 < 0 ? -var_v1 : var_v1;
    if ((s16) var_v1 < 0x40) {
        wk->step = 4;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x22);
        pl_at_mv_x(wk);
        return;
    }
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        wk->step = 3;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1F);
    }
}

void pl10_sp44();
void pl10_sp44(PLW *wk) {
    s8 temp_v0;

    temp_v0 = wk->hit_flag;
    if (temp_v0 != 0) {
        if (temp_v0 < 0) {
            wk->step = 5;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x25);
        } else {
            wk->step = 6;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x28);
            ok_catch(wk);
        }
    } else if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
    } else {
        pl_char_move(wk);
    }
    pl_at_mv_x(wk);
}

void pl10_sp45();
void pl10_sp45(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
}

M2C_UNK exp10_set(PLW *, M2C_UNK, M2C_UNK, M2C_UNK);
void pl10_sp46();
void pl10_sp46(PLW *wk) {
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        exp10_set(wk, 0, -0x22, 0x7C);
        catch_out(wk, wk->strength + 0x6F);
    }
}

void pl10_sp47();
void pl10_sp47(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        exp10_set(wk, 0, -0x32, 0x6C);
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        exp10_set(wk, 0, -0x12, 0x74);
    }
}

extern void (*pl10_sp5_tbl__735[])();
void pl10_sp5();
void pl10_sp5(PLW *wk) {
    pl10_sp5_tbl__735[wk->step]();
}

void pl10_sp50();
void pl10_sp50(PLW *wk) {
    wk->step += 1;
    wk->no_atemi = 1;
    combo_calc();
    if (wk->strength != 2) {
        pls10_set(wk, 1);
        pl_char_set(wk, ANIM_KIND_SP, 0x2B);
        return;
    }
    pls10_set(wk, 3);
    pl_char_set(wk, ANIM_KIND_SP, 0x2C);
}

void pl10_sp51();
void pl10_sp51(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        wk->timer = 0x32;
        pl_spcom_ef(wk, -0x20, 0x65);
    }
    pl_char_move(wk);
}

void pl10_sp52();
void pl10_sp52(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        fa_wk_1C->v = 0x3C;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2D);
    }
}

void pl10_sp53();
void pl10_sp53(PLW *wk) {
    s16 temp_v0;

    if (!(wk->lever_act & 0x700) || (temp_v0 = wk->timer - 1, wk->timer = temp_v0, ((s16) temp_v0 == 0))) {
        wk->step += 1;
        pls10_set(wk, 2);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x30);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pshl10_set();
void pl10_sp54(PLW *wk);
void pl10_sp54(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == -1) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->shell_cnt += 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
        case 1:
        case 2:
            wk->vel_x = 0x70000;
            wk->acc_x = -0x4000;
            break;
        }
        rate_x_dir(wk);
        pshl10_set(wk, 0);
    }
}

void pl10_sp55();
void pl10_sp55(PLW *wk) {
    void *temp_v1;

    temp_v1 = wk->link;
    if ((temp_v1 == 0) || (M2C_FIELD(temp_v1, s8 *, 0x14E) == 0)) {
        if ((s8) wk->frm_flags < 0) {
            pl_to_normal(wk);
            return;
        }
        if (wk->frm_02 != 0) {
            pl_rate_add_x(wk);
            if (wk->vel_x == 0) {
                wk->acc_x = 0;
            }
        }
        pl_char_move(wk);
    }
}

extern void (*pl10_sp6_tbl__793[])();
void pl10_sp6();
void pl10_sp6(PLW *wk) {
    pl10_sp6_tbl__793[wk->step]();
}

M2C_UNK combo_calc();
void pl10_sp60();
void pl10_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_3C2[1] = 0;
    combo_calc();
    pls10_set(wk, 1);
    pl_char_set(wk, ANIM_KIND_SP, 0x33);
}

void pl10_sp61();
void pl10_sp61(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        wk->timer = 0x32;
        pl_spcom_ef(wk, -0x20, 0x65);
    }
    pl_char_move(wk);
}

void pl10_sp62();
void pl10_sp62(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        wk->unk_190[3] = 1;
        super_time_set(wk);
        fa_wk_1C->v = 0x3C;
        pls10_set(wk, 2);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x34);
    }
}

void pl10_sp63(PLW *wk) {
    wk->step += 1;
    pl10_sp64(wk);
}

void pl10_sp64(PLW *arg0) {
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    pl_char_move(arg0);
    if (arg0->frm_03 != 0) {
        arg0->frm_03 = 0;
        arg0->step += 1;
        pls10_set(arg0, 4);
    }
    if (arg0->lever_chg & 0x770) {
        M2C_FIELD(temp_s0, u8 *, 3) += 1;
    }
}

void pl10_sp65();
void pl10_sp65(PLW *arg0) {
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    pl_char_move(arg0);
    if ((s8) arg0->frm_flags < 0) {
        arg0->step += 1;
        pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x37);
        pl_at_mv_x(arg0);
    }
    if (arg0->lever_chg & 0x770) {
        M2C_FIELD(temp_s0, u8 *, 3) += 1;
    }
}

void pl10_sp66(PLW *arg0);
void pl10_sp66(PLW *arg0) {
    u8 temp_a2;
    void *temp_s0;

    temp_s0 = (void *)((PLW *)arg0)->unk_3C0;
    if ((s8) arg0->frm_flags < 0) {
        arg0->step += 1;
        temp_a2 = arg0->strength;
        switch (temp_a2) {                          /* irregular */
        case 0:
            if (arg0->is_cpu == 0) {
                if (M2C_FIELD(temp_s0, u8 *, 3) > 0xF) {
                    arg0->step = 0xC;
                    arg0->wait_timer = 0x68;
                    pl_char_set(arg0, ANIM_KIND_SP, 0x3A);
                } else {
                    pl_to_normal();
                }
            } else if ((s32) arg0->em_level < 0xA) {
                arg0->step = 0xC;
                arg0->wait_timer = 0x68;
                pl_char_set(arg0, ANIM_KIND_SP, 0x3A);
            } else {
                pl_to_normal();
            }
            break;
        case 1:
            pl_char_set(arg0, ANIM_KIND_SP, 0x3B);
            pl_at_mv_x(arg0);
            break;
        case 2:
            pl_char_set(arg0, ANIM_KIND_SP, 0x3C);
            pl_at_mv_x(arg0);
            break;
        }
        if ((arg0->strength != 0) && (arg0->hit_flag != 1)) {
            arg0->step = 0xB;
            pl_char_set(arg0, ANIM_KIND_SP, 0x59);
        }
    } else {
        pl_char_move(arg0);
        pl_at_mv_x(arg0);
        if (arg0->frm_03 == 1) {
            arg0->frm_03 = 0;
            pls10_set(arg0, 5);
        }
        if (arg0->lever_chg & 0x770) {
            ((u8 *)temp_s0)[3]++;
        }
    }
}

void pl10_sp67();
void pl10_sp67(PLW *wk) {
    s8 temp_a3;

    if ((s8) wk->frm_flags < 0) {
        if (wk->strength == 1) {
            pl_to_normal();
            return;
        }
        temp_a3 = wk->step + 1;
        wk->step = temp_a3;
        wk->vel_x = 0x20000;
        wk->vel_y = 0x90000;
        wk->acc_x = -0x2000;
        wk->acc_y = -0x6000;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x3D);
        pl_at_mv_x(wk);
        return;
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
}

void pl10_sp68(PLW *wk);
void pl10_sp68(PLW *wk) {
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
        ef_jmp_set(wk);
    } else if (wk->frm_03 == 2) {
        wk->frm_03 = 1;
        pls10_set(wk, 0);
    }
}

void pl10_sp69();
void pl10_sp69(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl10_sp6a();
void pl10_sp6a(PLW *wk) {
    pl_rate_add_y();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x3E);
    }
}

void pl10_sp6c();
void pl10_sp6c(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->wait_timer - 1;
    wk->wait_timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        wk->step = 0xB;
        pl_to_normal(wk);
    }
}

extern void (*pl10_sp7_tbl__906[])();
void pl10_sp7();
void pl10_sp7(PLW *wk) {
    pl10_sp7_tbl__906[wk->step]();
}

void pl10_sp70();
void pl10_sp70(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x3F);
}

M2C_UNK pshl10_set(PLW *, M2C_UNK);
void pl10_sp71();
void pl10_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        pshl10_set(wk, 1);
        wk->shell_cnt += 1;
    }
}

extern void (*pl10_sp8_tbl__921[])();
void pl10_sp8();
void pl10_sp8(PLW *wk) {
    pl10_sp8_tbl__921[wk->step]();
}

void pl10_sp80();
void pl10_sp80(PLW *wk) {
    PLW *temp_v1;
    u8 temp_a0;

    temp_v1 = wk->opp;
    if (temp_v1->juggle_timer != 0) {
        temp_v1->juggle_timer = 0;
        temp_v1->juggle_cnt = 0;
    }
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x40);
    temp_a0 = wk->strength;
    switch (temp_a0) {                              /* irregular */
    case 0:
        wk->vel_x = 0x40000;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x6000;
block_12:
        break;
    case 1:
        wk->vel_x = 0x40000;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x4000;
        goto block_12;
    case 2:
        wk->vel_x = 0x40000;
        wk->vel_y = 0x40000;
        wk->acc_y = -0x2000;
        goto block_12;
    }
    wk->acc_x = 0;
}

void pl10_sp81(PLW *wk);
void pl10_sp81(PLW *wk) {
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
    if (wk->frm_03 == 2) {
        wk->frm_03 = 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        pl_jump_sd(wk);
    }
    if (wk->frm_03 == 0) {
        wk->step += 1;
    }
}

void pl10_sp82();
void pl10_sp82(PLW *wk) {
    u8 temp_a0;

    pl_rate_dir();
    pl_char_move(wk);
    temp_a0 = wk->strength;
    switch (temp_a0) {                              /* irregular */
    case 0:
        if (land_pos_ck((s32) wk) == 1) {
            wk->step = 6;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            pl_char_set(wk, ANIM_KIND_SP, 0x46);
            break;
        }
        break;
    case 1:
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            wk->acc_y = -0x1000;
            pl_char_set(wk, ANIM_KIND_SP, 0x43);
            break;
        }
        break;
    case 2:
        if ((s8) wk->frm_flags < 0) {
            wk->step += 1;
            wk->acc_y = -0x1000;
            pl_char_set(wk, ANIM_KIND_SP, 0x44);
        }
        break;
    }
}

void pl10_sp83();
void pl10_sp83(PLW *wk) {
    pl_rate_dir();
    pl_char_move(wk);
    if (wk->strength == 1) {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step = 6;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            pl_char_set(wk, ANIM_KIND_SP, 0x47);
            return;
        }
        if (wk->frm_03 != 0) {
            wk->frm_03 = 0;
            wk->acc_y = -0x6000;
        }
    } else if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->hit_flag = 0;
        wk->acc_y = -0x2000;
        pl_char_set(wk, ANIM_KIND_SP, 0x45);
    }
}

M2C_UNK pl_rate_dir();
void pl10_sp84();
void pl10_sp84(PLW *wk) {
    pl_rate_dir();
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->acc_y = -0x6000;
    }
}

void pl10_sp85();
void pl10_sp85(PLW *wk) {
    pl_rate_dir();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x48);
    }
}

void pl10_sp86();
void pl10_sp86(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl10_sp9_tbl__997[])();
void pl10_sp9();
void pl10_sp9(PLW *wk) {
    pl10_sp9_tbl__997[wk->step]();
}

static void sp90_tuika_ck();
static void sp90_tuika_ck(PLW *wk) {
    if (wk->is_cpu == 0) {
        if ((wk->frm_03 != 0) && (wk->lever2_trg & 0x70)) {
            wk->unk_3C4 = 1;
            goto block_7;
        }
    } else if ((wk->frm_03 != 0) && ((s32) wk->em_level > 0x13)) {
        wk->unk_3C4 = 1;
block_7:;
    }
}

void pl10_sp90();
void pl10_sp90(PLW *wk) {
    PLW *hp_opp = wk->opp;

    wk->step += 1;
    hp_opp->juggle_timer = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x49);
    wk->unk_3C4 = 0;
    switch (wk->strength) {
    case 0:
        wk->vel_x = 0x8000;
        break;
    case 1:
        wk->vel_x = 0xC000;
        break;
    case 2:
        wk->vel_x = 0x10000;
        break;
    }
    wk->acc_x = 0;
    wk->acc_y = 0;
    wk->vel_y = 0;
}

void pl10_sp91();
void pl10_sp91(PLW *wk) {
    u8 temp_a0;

    sp90_tuika_ck(wk);
    pl_rate_dir();
    pl_char_move(wk);
    pl_at_mv_x(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->vel_x = 0x38000;
            wk->vel_y = 0x50000;
block_11:
            break;
        case 1:
            wk->vel_x = 0x40000;
            wk->vel_y = 0x58000;
            goto block_11;
        case 2:
            wk->vel_x = 0x48000;
            wk->vel_y = 0x60000;
            goto block_11;
        }
        wk->acc_x = 0;
        wk->acc_y = -0x6000;
    }
}

void pl10_sp92(PLW *wk);
void pl10_sp92(PLW *wk) {
    sp90_tuika_ck(wk);
    pl_rate_dir();
    if (wk->pos_y <= (wk->ground_y - 0x10)) {
        wk->step = 5;
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_3C4 != 0) {
            wk->step += 1;
            wk->hit_flag = 0;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4C);
            return;
        }
        wk->step = 4;
        pl_char_set(wk, ANIM_KIND_SP, 0x4F);
    }
}

void pl10_sp93();
void pl10_sp93(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 5;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x50);
        return;
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x4F);
    }
}

void pl10_sp94();
void pl10_sp94(PLW *wk) {
    pl_rate_dir();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 5;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x50);
    }
}

extern void (*pl10_spa_tbl__1062[])();
void pl10_spa();
void pl10_spa(PLW *wk) {
    pl10_spa_tbl__1062[wk->step]();
}

void pl10_spa0();
void pl10_spa0(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->vel_x = 0x18000;
    wk->vel_y = 0x70000;
    wk->acc_x = -0x2000;
    wk->acc_y = -0x6000;
    rate_x_dir(wk);
    pl_char_set(wk, ANIM_KIND_SP, 0x54);
    pl_at_mv_x(wk);
    ef_smoke_dash_set(wk, (u8) wk->dir);
}

void pl10_spa1(PLW *wk);
void pl10_spa1(PLW *wk) {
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
    temp_a0 = wk->frm_03;
    if (temp_a0 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        pl_jump_sd(wk);
    } else if (temp_a0 == 2) {
        wk->frm_03 = 1;
        pls10_set(wk, 0);
    }
}

void pl10_spa2();
void pl10_spa2(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl10_spa3();
void pl10_spa3(PLW *wk) {
    pl_rate_add_y();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x55);
    }
}

extern void (*pl10_spb_tbl__1099[])();
void pl10_spb();
void pl10_spb(PLW *wk) {
    pl10_spb_tbl__1099[wk->step]();
}

void pl10_spb0();
void pl10_spb0(PLW *wk) {
    wk->step += 1;
    wk->unk_3C0[0] = 0;
    wk->unk_3C0[1] = 0;
    wk->vel_x = 0x6C000;
    wk->acc_x = 0;
    rate_x_dir();
    super_add(wk, 4);
    ef_smoke_attack_set(wk, 0x10);
    pl_char_set(wk, ANIM_KIND_SP, 0xF);
    pl_at_mv_x(wk);
}

void pl10_spb1(PLW *arg0);
void pl10_spb1(PLW *arg0) {
    void *temp_s0;

    temp_s0 = (void *)((PLW *)arg0)->unk_3C0;
    if ((s8) arg0->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(arg0);
    pl_at_mv_x(arg0);
    if (arg0->frm_03 == 1) {
        pl_rate_add_x(arg0);
    }
    if ((arg0->frm_03 == -1) && (((s8 *)temp_s0)[0] != 0)) {
        arg0->step = 2;
        ((u8 *)temp_s0)[0] = 0;
        ((u8 *)temp_s0)[1]++;
        pl_char_set(arg0, ANIM_KIND_SP, 0x56);
        if (arg0->dir == 0) {
            arg0->pos_x = arg0->pos_x - 0xA;
        } else {
            arg0->pos_x = arg0->pos_x + 0xA;
        }
    }
}

void pl10_spb2(PLW *arg0);
void pl10_spb2(PLW *arg0) {
    u16 temp_a1;
    u8 *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;
    if ((s8) arg0->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(arg0);
    pl_at_mv_x(arg0);
    temp_a1 = arg0->lever_trg;
    if ((temp_a1 & 0x770) && ((s8) temp_s0[0] == 0) && ((arg0->lever_act & 0xF) == 4) && (temp_a1 & 0x700)) {
        temp_s0[0] = 1;
    }
    if ((arg0->frm_03 != 0) && (temp_s0[1] == 1) && ((s8) temp_s0[0] != 0)) {
        arg0->step = 3;
        temp_s0[0] = 0;
        temp_s0[1] += 1;
        pl_char_set(arg0, ANIM_KIND_SP, 0x57);
        if (arg0->dir == 0) {
            arg0->pos_x = arg0->pos_x - 0x1D;
        } else {
            arg0->pos_x = arg0->pos_x + 0x1D;
        }
    }
}

void pl10_spb3();
void pl10_spb3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        pl_jump_sd(wk);
        wk->vel_x = 0x40000;
        wk->vel_y = 0x70000;
        wk->acc_x = -0x8000;
        wk->acc_y = -0x6000;
        rate_x_dir(wk);
    }
}

void pl10_spb4();
void pl10_spb4(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl10_spb5();
void pl10_spb5(PLW *wk) {
    pl_rate_add_y();
    pl_char_move(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x58);
    }
}

extern void (*pl10_jnage_tbl__1172[2])();
extern void (*pl10_nage_tbl__1171[])();
void pl10_nage();
void pl10_nage(PLW *wk) {
    if (wk->unk_1DA[2] != 2) {
        pl10_nage_tbl__1171[wk->step]();
        catch_hosei0(wk);
        return;
    }
    pl10_jnage_tbl__1172[wk->step]();
    catch_hosei0(wk);
}

void pl10_nage0();
void pl10_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 1) {
        wk->dir = (wk->dir + 1) & 1;
        wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x52);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x53);
}

void pl10_nage1();
void pl10_nage1(PLW *wk) {
    if ((wk->frm_02 == 1) && (wk->unk_1DA[2] == 1)) {
        wk->frm_02 = 0;
        catch_dm_calc(wk, 0x2C);
        ef_gr_hit_set(wk, 0x50, 0);
    }
    if ((wk->frm_02 == 2) && (wk->unk_1DA[2] == 1)) {
        wk->frm_02 = 0;
        catch_dm_calc(wk, 0x52);
        ef_sp_gr_hit_set(wk, 0x50, 0);
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->unk_1DA[2] == 1) {
            catch_out(wk, 0x47);
            return;
        }
        catch_out(wk, 0x2D);
        ef_phit_set(wk, -0x3D, 0x3A);
        return;
    }
    pl_char_move(wk);
}

void pl10_nage2();
void pl10_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if (wk->unk_1DA[2] == 1) {
            wk->dir ^= 1;
        }
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl10_jnage0();
void pl10_jnage0(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 4);
    }
    pl_char_move(wk);
}

void pl10_jnage1();
void pl10_jnage1(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}
