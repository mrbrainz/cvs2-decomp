#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pl09_sp0_tbl__377[])();
void pl09_sp0();
void pl09_win0();
void pl09_nage00();
s32 efct09_set();
void pl09_init();
void em09_special();

void pl09_init(PLW *wk) {
    efct09_set();
}

extern void (*pl09_win_tbl__42[])();
void pl09_win();
void pl09_win(PLW *wk) {
    pl09_win_tbl__42[wk->step]();
}

void pl09_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl09_win1();
void pl09_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038D0B0[];
void pl09_win2();
void pl09_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038D0B0 + wk->win_pose) + 0x2C);
}

void pl09_win3();
void pl09_win3(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->frm_03 == 1) {
            wk->wait_timer = pl_speech(wk, 2);
            return;
        }
        wk->wait_timer = pl_speech(wk, 1);
        wk->wait_timer = (s16) (wk->wait_timer + 0x14);
    }
}

void pl09_win4();
void pl09_win4(PLW *wk) {
    struct { s8 p[0x1fc]; s16 v; } *fa_wk_1FC;
    s16 temp_v1;

    fa_wk_1FC = (void *)wk;
    pl_char_move(wk);
    temp_v1 = fa_wk_1FC->v;
    if (temp_v1 == 0) {
        score_wait_set(wk);
        return;
    }
    fa_wk_1FC->v = (s16) (temp_v1 - 1);
}

extern void (*pl09_appear_tbl__78[2])();
void pl09_appear();
void pl09_appear(PLW *wk) {
    pl09_appear_tbl__78[wk->step]();
}

void pl09_appear0();
void pl09_appear0(PLW *wk) {
    PLW *temp_a1;
    s8 temp_v1;

    temp_a1 = wk->opp;
    wk->step += 1;
    temp_v1 = temp_a1->char_id;
    switch (temp_v1) {                              /* irregular */
    case 0:
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
        return;
    case 29:
        /* fallthrough */
    case 34:
        pl_char_set(wk, ANIM_KIND_SYS, 0x50);
        return;
    default:
        if (wk->slot == Sys->unk_03B[0xD6]) {
            pl_to_normal();
            return;
        }
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        return;
    }
}

void pl09_appear1();
void pl09_appear1(PLW *wk) {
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

extern void (*pl09_nk_tbl__104[])();
extern void (*pl09_np_tbl__103[2])();
extern void (*pl09_sk_tbl__106[2])();
extern void (*pl09_sp_tbl__105[2])();
void pl09_atck();
void pl09_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl09_np_tbl__103[wk->step]();
            return;
        }
        pl09_nk_tbl__104[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl09_sp_tbl__105[wk->step]();
        return;
    }
    pl09_sk_tbl__106[wk->step]();
}

void pl09_nml_p00();
void pl09_nml_p00(void *arg0, s32 arg1) {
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

void pl09_nml_k00();
void pl09_nml_k00(void *arg0, s32 arg1) {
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

void pl09_nml_k02();
void pl09_nml_k02(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        if ((wk->is_cpu == 0) && (wk->lever2_trg & 0x20)) {
            wk->unk_022 = 1;
        }
    } else {
        wk->step = 1;
        if (wk->unk_022 != 0) {
            pl_char_set(wk, ANIM_KIND_NML, 0x1E);
        }
    }
}

void pl09_sit_p00();
void pl09_sit_p00(PLW *wk) {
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

void pl09_sit_k00();
void pl09_sit_k00(PLW *wk) {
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

void pl09_jatck_set(PLW *wk);
void pl09_jatck_set(PLW *wk) {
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

static s32 cmd_canon_ck();
s32 cmd_gc09_ck();
static s32 cmd_gcanon_ck(s32 arg0);
static s32 cmd_geno_ck(s32 arg0);
s32 cmd_gshot_ck(s32 arg0);
static s32 cmd_knee_ck(s32 arg0);
s32 cmd_provoke_ck_001E0190(s32);
static s32 cmd_raid_ck(s32 arg0);
static s32 cmd_shot_ck(s32 arg0);
static s32 cmd_upper_ck(s32 arg0);
void pl09_special_ck();
void pl09_special_ck(s32 arg0) {
    if ((cmd_canon_ck() == 0) && (cmd_geno_ck(arg0) == 0) && (cmd_gcanon_ck(arg0) == 0) && (cmd_raid_ck(arg0) == 0) && (cmd_upper_ck(arg0) == 0) && (cmd_knee_ck(arg0) == 0) && (cmd_shot_ck(arg0) == 0) && (cmd_gshot_ck(arg0) == 0) && (cmd_provoke_ck_001E0190(arg0) == 0)) {
        cmd_gc09_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc09_ck(s32 arg0) {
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

static s32 cmd_canon_ck(PLW *arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) ((u8 *)arg0 + 0x2F8);
    if (cmd_236236p_check(arg0, temp_s1) == 1) {
        if ((super_ck(arg0) == 1) && (arg0->shell_cnt == 0) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_SAG_TIGER_CANNON;
            arg0->dir = (s8) arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

M2C_UNK combo_kick(s32, s32);
static s32 cmd_raid_ck(s32 arg0) {
    s32 temp;

    temp = arg0 + 0x2F0;
    if ((cmd_214214k_check(arg0, temp) == 1) && (super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
        pl_super_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 6;
        M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        combo_kick(arg0, temp);
        return 1;
    }
    return 0;
}

M2C_UNK cmd_236236k_check(s32, s32);
static s32 cmd_geno_ck(s32 arg0) {
    s32 temp_s0;
    s32 check_result;

    temp_s0 = arg0 + 0x2E8;
    check_result = cmd_236236k_check(arg0, temp_s0);
    if (check_result == 1) {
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

static s32 cmd_gcanon_ck(s32 arg0) {
    s8 *temp_s1;

    temp_s1 = (void *) (arg0 + 0x300);
    if (cmd_214214p_check((PLW *) arg0, temp_s1) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_upper_ck(s32 arg0) {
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

static s32 cmd_knee_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D8);
    if (cmd_623k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_shot_ck(s32 arg0) {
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

s32 cmd_gshot_ck(s32 arg0) {
    s32 uninit_v0;
    s32 temp_s0;

    temp_s0 = arg0 + 0x2D0;
    uninit_v0 = cmd_236k_check(arg0, temp_s0);
    if (uninit_v0 == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (pl_sp_ok_ck(arg0) == 1)) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 2;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_001E0190(s32 arg0) {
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

s32 em09_special_ck();
s32 em09_special_ck(void *arg0) {
    u16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u16 *, 0x200);
    switch (temp_v0) {
    case 4:
        M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
        /* fallthrough */
    case 0:
    case 3:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            return 1;
        }
        break;
    case 1:
    case 2:
        if ((M2C_FIELD(arg0, s8 *, 0x157) == 0) && (M2C_FIELD(arg0, u8 *, 0x1D6) == 0)) {
            return 1;
        }
        break;
    case 7:
    case 8:
        if ((M2C_FIELD(arg0, s8 *, 0x157) == 0) && (M2C_FIELD(arg0, u8 *, 0x1D6) == 0)) {
            return em_super_ck();
        }
        break;
    case 5:
    case 6:
        if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
            return em_super_ck();
        }
        break;
    }
    return 0;
}

extern void (*pl09_sp_tbl__361[])();
void pl09_special();
void pl09_special(PLW *wk) {
    pl09_sp_tbl__361[(u16) wk->sp_id]();
}

void em09_special(PLW *wk) {
    pl09_special(wk);
}

s32 land_pos_ck(s32);
M2C_UNK pl_rate_add();
static s32 pl09_jump_sub();
static s32 pl09_jump_sub(s32 arg0) {
    pl_rate_add();
    return land_pos_ck(arg0) == 1;
}

void pl09_sp0(PLW *wk) {
    pl09_sp0_tbl__377[wk->step]();
}

void pl09_sp00();
void pl09_sp00(PLW *wk) {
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
        wk->vel_x = 0x60000;
        wk->vel_y = 0x78000;
        goto block_9;
    case 2:
        wk->vel_x = 0x80000;
        wk->vel_y = 0x90000;
        goto block_9;
    }
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

void pl09_sp01();
void pl09_sp01(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0xA;
        } else {
            wk->pos_x = wk->pos_x - 0xA;
        }
    }
}

M2C_UNK ef_jmp_set(PLW *);
M2C_UNK pl_jump_sd();
void pl09_sp02();
void pl09_sp02(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl09_sp03();
void pl09_sp03(PLW *wk) {
    if (wk->vel_x < 0) {
        wk->step += 1;
        wk->acc_x = 0;
        wk->vel_x = 0;
    } else {
        if (wk->vel_y < 0) {
            wk->acc_y = -0x6000;
        }
        pl_rate_dir(wk);
    }
    pl_char_move(wk);
}

void pl09_sp04();
void pl09_sp04(PLW *wk) {
    if (wk->vel_y < 0) {
        wk->acc_y = -0x6000;
    }
    pl_rate_dir(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_to_sit();
void pl09_sp05();
void pl09_sp05(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl09_sp1_tbl__430[])();
void pl09_sp1();
void pl09_sp1(PLW *wk) {
    if ((u16) wk->sp_id == SP_SAG_TIGER_SHOT) {
        wk->crouch = 0;
    } else {
        wk->crouch = 1;
    }
    pl09_sp1_tbl__430[wk->step]();
}

void pl09_sp10();
void pl09_sp10(PLW *wk) {
    wk->step += 1;
    if ((u16) wk->sp_id == SP_SAG_GROUND_TIGER_SHOT) {
        super_add(wk, 4);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 9);
        return;
    }
    wk->unk_196[2] = 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

M2C_UNK pshl09_set(PLW *, M2C_UNK);
void pl09_sp11();
void pl09_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->step += 1;
        if ((u16) wk->sp_id == SP_SAG_TIGER_SHOT) {
            pshl09_set(wk, 0);
        } else {
            pshl09_set(wk, 1);
        }
        wk->shell_cnt += 1;
    }
}

void pl09_sp12();
void pl09_sp12(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        if ((u16) wk->sp_id == SP_SAG_TIGER_SHOT) {
            pl_to_normal();
            return;
        }
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl09_sp3_tbl__464[])();
void pl09_sp3();
void pl09_sp3(PLW *wk) {
    pl09_sp3_tbl__464[wk->step]();
}

void pl09_sp30();
void pl09_sp30(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->unk_196[2] = 1;
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_x = 0x90000;
        wk->vel_y = 0xB0000;
block_9:
        break;
    case 1:
        wk->vel_x = 0x88000;
        wk->vel_y = 0xC0000;
        goto block_9;
    case 2:
        wk->vel_x = 0x80000;
        wk->vel_y = 0xD0000;
        goto block_9;
    }
    wk->acc_x = 0;
    wk->acc_y = -0x1A000;
    if (wk->dir == 0) {
        wk->vel_x = -wk->vel_x;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xC);
}

void pl09_sp31();
void pl09_sp31(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x28;
        } else {
            wk->pos_x = wk->pos_x - 0x28;
        }
    }
}

void pl09_sp32(PLW *wk);
void pl09_sp32(PLW *wk) {
    pl_rate_add(wk);
    if (wk->vel_y < 0) {
        wk->step += 1;
        if (wk->dir != 0) {
            wk->vel_x = 0x10000;
        } else {
            wk->vel_x = -0x10000;
        }
        wk->vel_y = 0;
        wk->acc_x = 0;
        wk->acc_y = -0x6000;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
    }
    pl_char_move(wk);
}


#include "common.h"
#include "plw.h"
void pl09_sp33(PLW *wk) {
    if (pl09_jump_sub((s32) wk) != 0) {
        wk->step += 1;
        land_pos_set(wk);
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

void pl09_sp34();
void pl09_sp34(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl09_sp4_tbl__513[2])();
void pl09_sp4();
void pl09_sp4(PLW *wk) {
    pl09_sp4_tbl__513[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl09_sp40();
void pl09_sp40(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x12);
}

extern void (*pl09_sp5_tbl__522[])();
void pl09_sp5();
void pl09_sp5(PLW *wk) {
    pl09_sp5_tbl__522[wk->step]();
}

void pl09_sp50();
void pl09_sp50(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->vel_x = 0x80000;
    wk->acc_x = 0;
    wk->vel_y = 0x20000;
    wk->acc_y = -0x3000;
    rate_x_dir(wk);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x13);
}

void pl09_sp51();
void pl09_sp51(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x28, 0x62);
    }
    pl_char_move(wk);
}

M2C_UNK super_time_set(PLW *);
void pl09_sp52();
void pl09_sp52(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl09_sp53();
void pl09_sp53(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0x28;
        } else {
            wk->pos_x = wk->pos_x - 0x28;
        }
    }
}

void pl09_sp54();
void pl09_sp54(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_y = -0x8000;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x16);
        return;
    }
    pl_char_move(wk);
}


#include "common.h"
#include "plw.h"
void pl09_sp55(PLW *wk) {
    if (pl09_jump_sub((s32) wk) != 0) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
        return;
    }
    if (wk->frm_03 == 4) {
        pl_char_move(wk);
    }
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } pl09_sp56_tbl__568[];
void pl09_sp56();
void pl09_sp56(PLW *wk) {
    if (wk->frm_03 == 6) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
        wk->vel_x = pl09_sp56_tbl__568[wk->strength].f0;
        wk->vel_y = pl09_sp56_tbl__568[wk->strength].f1;
        wk->acc_x = pl09_sp56_tbl__568[wk->strength].f2;
        wk->acc_y = pl09_sp56_tbl__568[wk->strength].f3;
    }
    pl_char_move(wk);
}

M2C_UNK pl_rate_dir();
void pl09_sp57();
void pl09_sp57(PLW *wk) {
    if (wk->vel_x < 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
    } else {
        pl_rate_dir();
    }
    pl_char_move(wk);
}


#include "common.h"
#include "plw.h"
void pl09_nage12(PLW *wk);
void pl09_sp58(PLW *wk) {
    if (pl09_jump_sub((s32) wk) != 0) {
        if (wk->strength == 2) {
            wk->step = 6;
            wk->strength = 3;
            pl_char_set(wk, ANIM_KIND_SP, 0x1C);
            return;
        }
        wk->step += 1;
        if (wk->strength == 3) {
            wk->strength = 2;
        }
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1D);
        return;
    }
    pl_char_move(wk);
}

void pl09_sp59();
void pl09_sp59(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl09_sp6_tbl__601[])();
void pl09_sp6();
void pl09_sp6(PLW *wk) {
    pl09_sp6_tbl__601[wk->step]();
}

void pl09_sp60();
void pl09_sp60(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->step + 1;
    wk->step = temp_a1;
    wk->unk_196[2] = 1;
    wk->vel_x = 0x20000;
    wk->acc_x = 0;
    wk->acc_y = 0;
    wk->vel_y = 0;
    rate_x_dir(wk);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x20);
}

void pl09_sp61();
void pl09_sp61(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x28, 0x61);
    }
    pl_char_move(wk);
}

void pl09_sp62();
void pl09_sp62(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl09_sp63();
void pl09_sp63(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 3) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_smoke_attack_set(wk, 0x10);
        if (wk->dir != 0) {
            wk->vel_x = 0xA0000;
            return;
        }
        wk->vel_x = -0xA0000;
        return;
    }
    pl_rate_add_x(wk);
}

void pl09_sp64();
void pl09_sp64(PLW *wk) {
    pl_rate_add_x();
    if (wk->frm_03 == 0x16) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl09_sp65();
void pl09_sp65(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_land_sd();
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x23);
        return;
    }
    pl_char_move(wk);
}

void pl09_sp66();
void pl09_sp66(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl09_sp7_tbl__652[])();
void pl09_sp7();
void pl09_sp7(PLW *wk) {
    pl09_sp7_tbl__652[wk->step]();
}

void pl09_sp70();
void pl09_sp70(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    combo_calc();
    if ((u16) wk->sp_id == SP_SAG_GROUND_TIGER_CANNON) {
        pl_char_set(wk, ANIM_KIND_SP, 0x27);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x26);
}

void pl09_sp71();
void pl09_sp71(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        if ((u16) wk->sp_id == SP_SAG_GROUND_TIGER_CANNON) {
            pl_spcom_ef(wk, 0x28, 0x34);
        } else {
            pl_spcom_ef(wk, 0x18, 0x48);
        }
    }
    pl_char_move(wk);
}

M2C_UNK shl_super_time_set(PLW *);
void pl09_sp72();
void pl09_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
    }
}

void pl09_sp73();
void pl09_sp73(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        if ((u16) wk->sp_id == SP_SAG_GROUND_TIGER_CANNON) {
            pshl09_set(wk, (wk->strength + 5) & 0xFF);
        } else {
            pshl09_set(wk, (wk->strength + 2) & 0xFF);
        }
        wk->shell_cnt += 1;
    }
}

extern void (*pl09_sp9_tbl__691[])();
void pl09_sp9();
void pl09_sp9(PLW *wk) {
    pl09_sp9_tbl__691[wk->step]();
}

void pl09_sp90();
void pl09_sp90(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0x60000;
    wk->vel_y = 0x78000;
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    pl_char_set(wk, ANIM_KIND_SP, 0x2B);
}

void pl09_sp91();
void pl09_sp91(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        if (wk->dir != 0) {
            wk->pos_x = wk->pos_x + 0xA;
        } else {
            wk->pos_x = wk->pos_x - 0xA;
        }
    }
}

void pl09_sp92();
void pl09_sp92(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl09_sp93();
void pl09_sp93(PLW *wk) {
    if (wk->vel_x < 0) {
        wk->step += 1;
        wk->acc_x = 0;
        wk->vel_x = 0;
    } else {
        if (wk->vel_y < 0) {
            wk->acc_y = -0x6000;
        }
        pl_rate_dir(wk);
    }
    pl_char_move(wk);
}

void pl09_sp94();
void pl09_sp94(PLW *wk) {
    if (wk->vel_y < 0) {
        wk->acc_y = -0x6000;
    }
    pl_rate_dir(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, 0x2C);
        return;
    }
    pl_char_move(wk);
}

void pl09_sp95();
void pl09_sp95(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl09_nage_tbl1__741[])();
extern void (*pl09_nage_tbl__740[])();
void pl09_nage();
void pl09_nage(PLW *wk) {
    if (wk->unk_1DA[2] != 0) {
        pl09_nage_tbl1__741[wk->step]();
    } else {
        pl09_nage_tbl__740[wk->step]();
    }
    catch_hosei0(wk);
}

void pl09_nage00(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x28);
}

M2C_UNK catch_out(PLW *, M2C_UNK);
void pl09_nage01();
void pl09_nage01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        catch_out(wk, 0x87);
    }
}

void pl09_nage10();
void pl09_nage10(PLW *wk) {
    wk->step += 1;
    wk->wait_timer = 0x64;
    wk->unk_3C0[0] = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x29);
}

void pl09_nage11();
void pl09_nage11(PLW *wk) {
    if (wk->frm_03 == 2) {
        wk->step += 1;
        wk->unk_3C2[0] = 0;
        pl09_nage12(wk);
        return;
    }
    pl_char_move(wk);
}

M2C_UNK ef_phit_set(PLW *, M2C_UNK, M2C_UNK);
void pl09_nage12(PLW *wk) {
    PLW *temp_s0;
    s32 var_s2;
    s8 temp_v1;
    u8 temp_v0;

    temp_v0 = wk->unk_3C0[0];
    temp_s0 = wk->opp;
    if (temp_v0 != 0) {
        var_s2 = 0x85;
    } else {
        var_s2 = 0x84;
        wk->unk_3C0[0] = temp_v0 + 1;
    }
    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 == 3) {
        if ((temp_s0->vital <= 0) || ((u8) wk->unk_3C2[0] != 0)) {
            wk->step += 1;
            wk->frm_03 = 0;
            pl_char_set(wk, ANIM_KIND_SP, 0x2A);
        }
    } else if (temp_v1 == 2) {
        wk->frm_03 = 0;
        catch_dm_calc3(wk, var_s2);
        ef_phit_set(wk, -0x50, 0x50);
    }
    pl_furi_check(wk);
    if (pl_nige_check(wk, temp_s0) == 1) {
        wk->unk_3C2[0] = 1;
    }
}

void pl09_nage13();
void pl09_nage13(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        catch_out(wk, 0x83);
        ef_phit_set(wk, -0x50, 0x50);
    }
}
