#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl0d_sp082(PLW *wk);
void pl0d_sp4_land_set();
void pl0d_sp09_land_set();
void pl0d_special();
extern void (*pl0d_sp00_tbl__499[])();
void pl0d_sp00();
void pl0d_win0();
void pl0d_sp120();
void pl0d_sp060();
void em0d_special();

M2C_UNK efct0d_set();
M2C_UNK pls0d_set(PLW *, M2C_UNK);
void pl0d_init();
void pl0d_init(PLW *wk) {
    efct0d_set();
    pls0d_set(wk, 0);
}

extern void (*pl0d_win_tbl__42[])();
void pl0d_win();
void pl0d_win(PLW *wk) {
    pl0d_win_tbl__42[wk->step]();
}

void pl0d_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl0d_win1();
void pl0d_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__57_0038DAC0[];
void pl0d_win2();
void pl0d_win2(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__57_0038DAC0 + wk->win_pose) + 0x2C);
}

void pl0d_win3();
void pl0d_win3(PLW *wk) {
    score_wait_wait(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pls0d_set(wk, 2);
    }
}

extern void (*pl0d_appear_tbl__68[2])();
void pl0d_appear();
void pl0d_appear(PLW *wk) {
    pl0d_appear_tbl__68[wk->step]();
}

void pl0d_appear0();
void pl0d_appear0(PLW *wk) {
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl0d_appear1();
void pl0d_appear1(PLW *wk) {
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

extern void (*pl0d_jatck_tbl__110[2])();
extern void (*pl0d_nk_tbl__107[2])();
extern void (*pl0d_np_tbl__106[])();
extern void (*pl0d_sk_tbl__109[2])();
extern void (*pl0d_sp_tbl__108[2])();
void pl0d_atck(PLW *wk);
void pl0d_atck(PLW *wk) {
    u8 temp_a1;

    temp_a1 = (u8) wk->unk_1F8[0];
    if (temp_a1 == 0) {
        wk->crouch = 0;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl0d_np_tbl__106[wk->step](wk);
            return;
        }
        pl0d_nk_tbl__107[wk->step](wk);
    } else if (temp_a1 == 1) {
        wk->crouch = 1;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl0d_sp_tbl__108[wk->step](wk);
            return;
        }
        pl0d_sk_tbl__109[wk->step](wk);
    } else if (temp_a1 == 2) {
        pl0d_jatck_tbl__110[wk->step](wk);
    }
}

 rate_x_dir();
void pl0d_nml_p00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            ((struct { s8 p[0x90]; s32 v; } *)arg0)->v = 0x20000;
            ((struct { s8 p[0x98]; s32 v; } *)arg0)->v = 0;
            rate_x_dir((s32) arg0, var_a1, 2);
            var_a1 = 0x1E;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
                var_a1 = 2;
            } else {
                var_a1 = 3;
            }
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

void pl0d_nml_p02();
void pl0d_nml_p02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_02 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl0d_nml_k00();
void pl0d_nml_k00(void *arg0, s32 arg1) {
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
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x32) {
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

void pl0d_sit_p00();
void pl0d_sit_p00(PLW *wk) {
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

void pl0d_sit_k00();
void pl0d_sit_k00(PLW *wk) {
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

void pl0d_jatck01();
void pl0d_jatck00(PLW *wk);
void pl0d_jatck00(PLW *wk) {
    wk->step++;
    wk->vel_y = -0x4C000;
    if (wk->dir != 0) {
        wk->vel_x = 0x40000;
    } else {
        wk->vel_x = -0x40000;
    }
    wk->acc_x = 0;
    wk->acc_y = 0;
    pl0d_jatck01();
}

void pl0d_jatck01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        pl_rate_add(wk);
    }
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        pl_land_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl0d_jatck_set(PLW *wk);
void pl0d_jatck_set(PLW *wk) {
    if (wk->strength == 1) {
        if (((u8) wk->is_kick != 0) && (wk->unk_022 == 1) && (wk->lever_act & 2) && ((wk->ground_y + 0x50) < wk->pos_y)) {
            wk->unk_1F8[0] = 2;
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 5;
            wk->step = 0;
            pl_char_set(wk, ANIM_KIND_NML, 0x1F);
            return;
        }
    }
    wk->step = 3;
    if (wk->unk_022 == 0) {
        if ((u8) wk->is_kick == 0) {
            switch (wk->strength) {
            case 0: pl_atck_nml(wk, NML_ANIM_NJUMP_LP); break;
            case 1: pl_atck_nml(wk, NML_ANIM_NJUMP_MP); break;
            case 2: pl_atck_nml(wk, NML_ANIM_NJUMP_HP); break;
            }
        } else {
            switch (wk->strength) {
            case 0: pl_atck_nml(wk, NML_ANIM_NJUMP_LK); break;
            case 1: pl_atck_nml(wk, NML_ANIM_NJUMP_MK); break;
            case 2: pl_atck_nml(wk, NML_ANIM_NJUMP_HK); break;
            }
        }
    } else if ((u8) wk->is_kick == 0) {
        switch (wk->strength) {
        case 0: pl_atck_nml(wk, NML_ANIM_DJUMP_LP); break;
        case 1: pl_atck_nml(wk, NML_ANIM_DJUMP_MP); break;
        case 2: pl_atck_nml(wk, NML_ANIM_DJUMP_HP); break;
        }
    } else {
        switch (wk->strength) {
        case 0: pl_atck_nml(wk, NML_ANIM_DJUMP_LK); break;
        case 1: pl_atck_nml(wk, NML_ANIM_DJUMP_MK); break;
        case 2: pl_atck_nml(wk, NML_ANIM_DJUMP_HK); break;
        }
    }
}

static s32 cmd_ashura_b_ck(PLW *arg0);
static s32 cmd_ashura_bf_ck(s32 arg0);
static s32 cmd_ashura_f_ck(s32 arg0);
static s32 cmd_ashura_ff_ck(s32 arg0);
static s32 cmd_f_hadou_ck(s32 arg0);
s32 cmd_gc0d_ck();
static s32 cmd_hadou_ck_001EF2C0(s32 arg0);
static s32 cmd_hyakki_ck(s32 arg0);
s32 cmd_provoke_ck_001EF520(s32);
static s32 cmd_reppa_ck_001EED60(s32 arg0);
static s32 cmd_senpu_ck_001EF3B0(s32 arg0);
static s32 cmd_sp_hadou_ck_001EECB0(s32 arg0);
static s32 cmd_sp_zanku_ck(s32);
static s32 cmd_syoryu_ck_001EF100(s32 arg0);
static s32 cmd_syungoku_ck(s32 arg0);
static s32 cmd_tensin_ck(s32 arg0);
void pl0d_special_ck();
void pl0d_special_ck(s32 arg0) {
    if ((cmd_syungoku_ck(arg0) == 0) && (cmd_sp_zanku_ck(arg0) == 0) && (cmd_sp_hadou_ck_001EECB0(arg0) == 0) && (cmd_reppa_ck_001EED60(arg0) == 0) && (cmd_ashura_f_ck(arg0) == 0) && (cmd_ashura_ff_ck(arg0) == 0) && (cmd_ashura_b_ck((PLW *) arg0) == 0) && (cmd_ashura_bf_ck(arg0) == 0) && (cmd_syoryu_ck_001EF100(arg0) == 0) && (cmd_hyakki_ck(arg0) == 0) && (cmd_f_hadou_ck(arg0) == 0) && (cmd_hadou_ck_001EF2C0(arg0) == 0) && (cmd_senpu_ck_001EF3B0(arg0) == 0) && (cmd_tensin_ck(arg0) == 0) && (cmd_provoke_ck_001EF520(arg0) == 0)) {
        cmd_gc0d_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc0d_ck(s32 arg0) {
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

s32 super3_ck(s32);
void pl_com_all_clr(s32, s32);
s32 pl_btn_ck(s32);
static s32 cmd_syungoku_ck(s32 arg0) {
    u8 temp_a1;

    if (btn_aa6cd_check(arg0, arg0 + 0x318) == 1) {
        if ((super3_ck(arg0) == 1) && (pl_btn_ck(arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xB;
            temp_a1 = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0xA4) = temp_a1;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 2;
            pl_com_all_clr(arg0, (s32) temp_a1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_sp_zanku_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x308);
    if (cmd_236236p_check((PLW *) arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) && (super_ok_ck2(arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 9;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_632163214p_check(PLW *, s8 *);
static s32 cmd_sp_hadou_ck_001EECB0(s32 arg0) {
    s32 input_result;
    s8 *temp_s1;

    temp_s1 = (void *) ((s32)arg0 + 0x2E8);
    input_result = cmd_632163214p_check((PLW *)arg0, temp_s1);
    if (input_result == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (M2C_FIELD((PLW *) arg0, u8 *, 0x1D6) == 0) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_punch((PLW *) arg0, temp_s1);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_reppa_ck_001EED60(s32 arg0) {
    s32 plw = arg0;
    s32 ptr = arg0 + 0x2F8;
    
    if (cmd_23623p_check((PLW *)plw, (void *)ptr) == 1) {
        if ((super_ck((PLW *)plw) == 1) && (super_ok_ck((PLW *)plw) == 1)) {
            pl_super_set((PLW *)plw);
            *(s16 *)(plw + 0x200) = 7;
            *(u8 *)(plw + 0xA4) = *(u8 *)(plw + 0x1B6);
            *(s8 *)(plw + 0x1AF) = 1;
            combo_punch((PLW *)plw, (void *)ptr);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_ashura_f_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x300);
    if (cmd_623p_check((PLW *)arg0, temp_s0) == 1) {
        if (cmd_PP_check((PLW *)arg0) != 1) {
            return 0;
        }
        if (pl_sp_ok_ck((PLW *)arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x22) = M2C_FIELD(arg0, s8 *, 0xA4);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_punch((PLW *)arg0, temp_s0);
            M2C_FIELD(arg0, s8 *, 0x1F9) = 0;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_ashura_ff_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x340;
    if (cmd_623k_check(arg0, temp_s0) == 1) {
        if (cmd_KK_check(arg0) == 1) goto block_pass;
        return 0;
block_pass:
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            ((PLW *)arg0)->dir = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((PLW *)arg0)->dir;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_kick(arg0, temp_s0);
            M2C_FIELD(arg0, s8 *, 0x1F9) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }

    }
    return 0;
}

static s32 cmd_ashura_b_ck(PLW *arg0) {
    s32 temp_s1;

    temp_s1 = (s32) arg0 + 0x338;
    if (cmd_421p_check(arg0, temp_s1) == 1) {
        if (cmd_PP_check(arg0) != 1) {
            return 0;
        }
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set(arg0);
            arg0->sp_id = SP_GOU_ASHURA_SENKU;
            M2C_FIELD(arg0, u8 *, 0xA4) = arg0->opp_dir;
            arg0->unk_022 = (s8) (arg0->dir ^ 1);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_punch(arg0, temp_s1);
            arg0->is_kick = 0;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_ashura_bf_ck(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x348;
    if (cmd_421k_check((PLW *) arg0, temp_s1) == 1) {
        if (cmd_KK_check((PLW *) arg0) == 1) {
            goto block_3;
        }
        return 0;
block_3:
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x22) = (s8) ((s8) M2C_FIELD(arg0, u8 *, 0xA4) ^ 1);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            pl_sp_kick((PLW *) arg0, temp_s1);
            M2C_FIELD(arg0, s8 *, 0x1F9) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

static s32 cmd_syoryu_ck_001EF100(s32 arg0) {
    s32 temp_s0 = arg0 + 0x2C0;

    if (cmd_623p_check((PLW *) arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_hyakki_ck(s32 arg0) {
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

static s32 cmd_f_hadou_ck(s32 arg0) {
    s32 *command = (s32 *)(arg0 + 0x310);

    if (cmd_63214p_check((PLW *)arg0, command) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((PLW *)arg0) == 1)) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xA;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *)arg0, command);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_hadou_ck_001EF2C0(s32 arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x2C8;
    if (cmd_236p_check(arg0, temp_s1) == 1) {
        if (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) {
            if (M2C_FIELD(arg0, s8 *, 0x157) == 0) {
                if (pl_sp_ok_ck(arg0) == 1) {
                    pl_special_set((PLW *) arg0);
                    M2C_FIELD(arg0, s16 *, 0x200) = 1;
                    M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
                    M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                    pl_sp_punch(arg0, temp_s1);
                    return 1;
                }
                goto block_8;
            }
            if (pl_sp_ok_ck2(arg0) == 1) {
                pl_special_set((PLW *) arg0);
                M2C_FIELD(arg0, s16 *, 0x200) = 4;
                M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
                pl_sp_punch(arg0, temp_s1);
                return 1;
            }
            goto block_8;
        }
    }
block_8:
    return 0;
}

static s32 cmd_senpu_ck_001EF3B0(s32 arg0) {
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

static s32 cmd_tensin_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x328);
    if (cmd_214p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0xD;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_001EF520(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xC;
            M2C_FIELD(arg0, s8 *, 0x1AF) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            return 1;
        }
    }
    return 0;
}

s32 em0d_special_ck(PLW *wk);
s32 em0d_special_ck(PLW *wk) {
    switch ((u16)wk->sp_id) {
    case SP_GOU_ASHURA_SENKU:
    case 15:
        wk->unk_022 = wk->dir ^ wk->unk_49C[5];
        if (wk->strength == 0) {
            wk->unk_1F8[1] = 1;
        } else {
            wk->unk_1F8[1] = 0;
        }
        wk->atck_flag = 0;
        return 1;
    case SP_GOU_PROVOKE:
        wk->atck_flag = 0;
    case SP_GOU_GOUSHOURYUKEN:
    case SP_GOU_TATSUMAKI:
        return 1;
    case SP_GOU_GOUHADOUKEN:
    case SP_GOU_SHAKUNETSU_HADOUKEN:
        if (wk->shell_cnt != 0) goto ret0;
        return 1;
    case SP_GOU_ZANKU_HADOUKEN:
        if (wk->shell_cnt != 0) goto ret0;
        if (wk->air_flag == 0) goto ret0;
        return 1;
    case SP_GOU_TATSUMAKI_AIR:
        if (wk->air_flag == 0) goto ret0;
        return 1;
    case SP_GOU_MESSATSU_GOUHADOU:
        if (wk->shell_cnt != 0) goto ret0;
        return em_super_ck(wk);
    case SP_GOU_MESSATSU_GOUSHOURYU:
        return em_super_ck(wk);
    case SP_GOU_TENMA_GOUZANKU:
        if (wk->shell_cnt != 0) goto ret0;
        if (wk->air_flag == 0) goto ret0;
        return em_super_ck(wk);
    case SP_GOU_SHUNGOKUSATSU:
        wk->atck_flag = 0;
        return em_super3_ck(wk);
    case SP_GOU_ZENPOU_TENSHIN:
    case SP_GOU_HYAKKISHU:
        return 0;
    }
ret0:
    return 0;
}

void em0d_special(PLW *wk) {
    pl0d_special(wk);
}

extern void (*pl0d_sp_tbl__494[])();
void pl0d_special(PLW *wk) {
    pl0d_sp_tbl__494[(u16) wk->sp_id]();
}

void pl0d_sp00(PLW *wk) {
    pl0d_sp00_tbl__499[wk->step]();
}

void pl0d_sp000();
void pl0d_sp000(PLW *wk) {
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
void pl0d_sp001();
void pl0d_sp001(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

M2C_UNK pl_jump_sub();
void pl0d_sp002();
void pl0d_sp002(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_x == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl0d_sp003();
void pl0d_sp003(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 3);
    }
    pl_char_move(wk);
}

extern void (*pl0d_sp01_tbl__530[])();
void pl0d_sp01();
void pl0d_sp01(PLW *wk) {
    pl0d_sp01_tbl__530[wk->step]();
}

void pl0d_sp010();
void pl0d_sp010(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 6);
}

M2C_UNK pshl0d_set(PLW *, M2C_UNK);
void pl0d_sp011();
void pl0d_sp011(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl0d_set(wk, 0);
        wk->shell_cnt += 1;
    }
}

extern void (*pl0d_sp02_tbl__545[])();
void pl0d_sp02();
void pl0d_sp02(PLW *wk) {
    pl0d_sp02_tbl__545[wk->step]();
}

void pl0d_sp020();
void pl0d_sp020(PLW *wk) {
    u8 temp_a0;

    wk->step += 1;
    wk->air_flag = 1;
    wk->unk_196[2] = 1;
    ef_jmp_set(wk);
    wk->timer2 = 8;
    wk->vel_y = 0x2EC00;
    wk->acc_y = -0x6000;
    wk->acc_x = 0;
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
    pl_char_set(wk, ANIM_KIND_SP, 9);
}

void pl0d_sp021();
void pl0d_sp021(PLW *wk) {
    s16 temp_v0;

    pl_rate_add_x();
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
    temp_v0 = wk->timer2 - 1;
    wk->timer2 = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xA);
        return;
    }
    pl_char_move(wk);
}

void pl0d_sp022();
void pl0d_sp022(PLW *wk) {
    s16 temp_v0;

    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 < 0) {
            wk->step += 1;
            wk->vel_y = -0x2000;
            wk->acc_y = -0x6000;
            pl_char_set(wk, ANIM_KIND_SP, 0xD);
            return;
        }
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
}

void pl0d_sp023();
void pl0d_sp023(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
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

extern void (*pl0d_sp03_tbl__580[])();
void pl0d_sp03();
void pl0d_sp03(PLW *wk) {
    pl0d_sp03_tbl__580[wk->step]();
}

void pl0d_sp030(PLW *wk);
void pl0d_sp030(PLW *wk) {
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
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
}

void pl0d_sp03_e();
void pl0d_sp031();
void pl0d_sp031(PLW *wk) {
    s16 temp_v0;

    pl_rate_add();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        pl0d_sp03_e(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0xD);
            return;
        }
        goto block_6;
    }
block_6:
    pl_char_move(wk);
}

void pl0d_sp03_e();
void pl0d_sp032();
void pl0d_sp032(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        pl0d_sp03_e(wk);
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

void pl0d_sp03_e();
void pl0d_sp033();
void pl0d_sp033(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl0d_sp03_e(wk);
        return;
    }
    pl_char_move(wk);
}

void pl0d_sp03_e();
void pl0d_sp03_e(PLW *wk) {
    wk->step = 4;
    land_pos_set(wk);
    ef_gr_set(wk, 0, 0);
    wk->air_flag = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x11);
}

extern void (*pl0d_sp04_tbl__636[])();
void pl0d_sp04();
void pl0d_sp04(PLW *wk) {
    pl0d_sp04_tbl__636[wk->step]();
}

void pl0d_sp040();
void pl0d_sp040(PLW *wk) {
    wk->step += 1;
    wk->acc_x = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x12);
}

void pl0d_sp041();
void pl0d_sp041(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        pl0d_sp4_land_set(wk);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        pshl0d_set(wk, 1);
        wk->shell_cnt += 1;
    }
}

void pl0d_sp042();
void pl0d_sp042(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        pl0d_sp4_land_set(wk);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0x33);
        return;
    }
    pl_char_move(wk);
}

void pl0d_sp043();
void pl0d_sp043(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        pl0d_sp4_land_set(wk);
        return;
    }
    pl_char_move(wk);
}

void pl0d_sp4_land_set(PLW *wk) {
    land_pos_set(wk);
    ef_gr_set(wk, 0, 0);
    wk->air_flag = 0;
    wk->atck_flag = 0;
    wk->step = 4;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
}

extern void (*pl0d_sp05_tbl__675[])();
void pl0d_sp05();
void pl0d_sp05(PLW *wk) {
    pl0d_sp05_tbl__675[wk->step]();
}

M2C_UNK combo_calc();
void pl0d_sp050();
void pl0d_sp050(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x18);
}

void pl0d_sp051();
void pl0d_sp051(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->wait_timer = 0x32;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x1E, 0x30);
    }
    pl_char_move(wk);
}

void pl0d_sp052();
void pl0d_sp052(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
        return;
    }
    pl_char_move(wk);
}

void pl0d_sp053();
void pl0d_sp053(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pshl0d_set(wk, (wk->strength + 5) & 0xFF);
        wk->shell_cnt += 1;
    }
}

extern void (*pl0d_sp06_tbl__706[2])();
void pl0d_sp06();
void pl0d_sp06(PLW *wk) {
    pl0d_sp06_tbl__706[wk->step]();
}

void pl0d_sp060(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x44);
}

extern void (*pl0d_sp07_tbl__715[])();
void pl0d_sp07();
void pl0d_sp07(PLW *wk) {
    pl0d_sp07_tbl__715[wk->step]();
}

void pl0d_sp070();
void pl0d_sp070(PLW *wk) {
    s8 temp_a2;

    temp_a2 = wk->step + 1;
    wk->step = temp_a2;
    wk->unk_022 = 1;
    wk->vel_x = 0x80000;
    wk->acc_x = -0x8000;
    rate_x_dir(wk);
    combo_calc(wk);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1C);
}

void pl0d_sp071();
void pl0d_sp071(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xF, 0x36);
    }
    pl_char_move(wk);
}

extern s32 pl0d_sp072_tbl__730[];
void pl0d_sp072(PLW *wk);
void pl0d_sp072(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 < 0) {
        wk->step += 1;
        wk->acc_x = -0x8000;
        wk->acc_y = -0x6000;
        wk->vel_x = pl0d_sp072_tbl__730[wk->strength * 2];
        wk->vel_y = pl0d_sp072_tbl__730[wk->strength * 2 + 1];
        rate_x_dir(wk);
        wk->jump_type = 1;
        pl_jump_sd(wk);
        wk->jump_type = 0;
        ef_jmp_set(wk);
        return;
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->vel_x = 0x80000;
        wk->acc_x = -0x8000;
        rate_x_dir(wk);
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    }
    if (wk->frm_03 == 0) {
        if ((u8) wk->unk_1A3[1] != 0) {
            wk->unk_1A3[1] = 0;
            super_time_set(wk);
        }
        pl_rate_add_x(wk);
        if (wk->vel_x == 0) {
            wk->vel_x = 0;
            wk->acc_x = 0;
        }
    }
}

void pl0d_sp073();
void pl0d_sp073(PLW *wk) {
    if (wk->vel_x == 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
    } else if (wk->frm_03 == 0) {
        if (wk->air_flag == 0) {
            wk->air_flag = 1;
            ef_jmp_set(wk);
        }
        pl_rate_add_y(wk);
    }
    pl_rate_add_x(wk);
    pl_char_move(wk);
}

M2C_UNK pl_rate_add_y();
void pl0d_sp074();
void pl0d_sp074(PLW *wk) {
    pl_rate_add_y();
    if (wk->vel_y < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl0d_sp075();
void pl0d_sp075(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1F);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl0d_sp08_tbl__773[])();
void pl0d_sp08();
void pl0d_sp08(PLW *wk) {
    pl0d_sp08_tbl__773[wk->step]();
}

void pl0d_sp080();
void pl0d_sp080(PLW *wk) {

    wk->step += 1;
    wk->unk_240[5] = 1;
    wk->unk_3C0[0] = 1;
    wk->atck_flag = 0;
    if ((u8) wk->is_kick == 0) {
        wk->vel_x = 0xB8000;
    } else {
        wk->vel_x = 0x80000;
    }
    wk->acc_x = -0x3000;
    ef_zanzo_set((s32) wk, 3);
    pl_char_set(wk, ANIM_KIND_SP, 0x22);
}

void pl0d_sp081();
void pl0d_sp081(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl0d_sp082(wk);
        return;
    }
    wk->pos_x += wk->frm_03;
    pl_char_move(wk);
}

M2C_UNK pl_land_sd();
void pl0d_sp082(PLW *wk) {
    s32 temp_a1;
    s8 temp_a0;

    if (wk->unk_022 == 0) {
        wk->pos_fx_x -= wk->vel_x;
    } else {
        wk->pos_fx_x += wk->vel_x;
    }
    wk->vel_x += wk->acc_x;
    wk->dir = (s8) wk->opp_dir;
    temp_a0 = wk->unk_022;
    if (temp_a0 == 0) {
        if ((u8) wk->unk_1DE[2] != 1) {
            goto block_6;
        }
        goto block_9;
    }
block_6:
    if ((temp_a0 == 1) && ((u8) wk->unk_1DE[2] == 2)) {
block_9:
        wk->unk_19B[1] = 1;
        wk->step += 1;
        wk->wait_timer = 0xA;
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    temp_a1 = wk->vel_x;
    if (!(temp_a1 > (((u8) wk->unk_1F8[1] == 0) ? 0x30000 : 0x24000))) {
        wk->step += 1;
        wk->wait_timer = 0xA;
        pl_land_sd(wk, temp_a1);
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        return;
    }
    pl_char_move(wk);
}

void pl0d_sp083();
void pl0d_sp083(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->dir = (s8) wk->opp_dir;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0d_sp09_tbl__819[])();
void pl0d_sp09();
void pl0d_sp09(PLW *wk) {
    pl0d_sp09_tbl__819[wk->step]();
}

void pl0d_sp090();
void pl0d_sp090(PLW *wk) {
    wk->step += 1;
    wk->unk_196[1] = 1;
    wk->acc_x = 0;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x23);
}

void pl0d_sp091(PLW *wk);
void pl0d_sp091(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 == 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 0;
        shl_super_time_set(wk);
    } else if (temp_v1 == 1) {
        if ((u8) wk->unk_1A3[1] == 0) {
            wk->unk_1A3[1] = 1;
            pl_spcom_ef(wk, -0x34, 0x2C);
        }
    }
}

void pl0d_sp092();
void pl0d_sp092(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->wait_timer = 8;
        pshl0d_set(wk, (wk->strength + 8) & 0xFF);
        wk->shell_cnt += 1;
    }
}

void pl0d_sp093();
void pl0d_sp093(PLW *wk) {
    s16 temp_v0;
    s16 temp_v0_2;

    temp_v0 = wk->wait_timer;
    if (temp_v0 != 0) {
        temp_v0_2 = temp_v0 - 1;
        wk->wait_timer = temp_v0_2;
        if ((s16) temp_v0_2 == 0) {
            if (wk->dir == 0) {
                wk->vel_x = 0x10000;
                wk->acc_x = -0x500;
            } else {
                wk->vel_x = -0x10000;
                wk->acc_x = 0x500;
            }
            wk->vel_y = 0x74000;
            wk->acc_y = -0x5000;
        }
        pl_char_move(wk);
        return;
    }
    pl_jump_sub();
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        pl0d_sp09_land_set(wk);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0x33);
        return;
    }
    pl_char_move(wk);
}

s32 land_pos_ck(PLW *);
M2C_UNK pl_jump_sub();
void pl0d_sp094();
void pl0d_sp094(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck(wk) == 1) {
        pl0d_sp09_land_set(wk);
    }
}

void pl0d_sp09_land_set(PLW *wk) {
    wk->step = 5;
    land_pos_set(wk);
    wk->air_flag = 0;
    ef_gr_set(wk, 0, 0);
    pl_char_set(wk, ANIM_KIND_SP, 0x24);
}

extern void (*pl0d_sp0a_tbl__874[])();
void pl0d_sp0a();
void pl0d_sp0a(PLW *wk) {
    pl0d_sp0a_tbl__874[wk->step]();
}

void pl0d_sp0a0();
void pl0d_sp0a0(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x25);
}

void pl0d_sp0a1();
void pl0d_sp0a1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x26);
    }
    pl_char_move(wk);
}

void pl0d_sp0a2();
void pl0d_sp0a2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        pshl0d_set(wk, (wk->strength + 2) & 0xFF);
        wk->shell_cnt += 1;
    }
}

extern void (*pl0d_sp0b_tbl__895[])();
void pl0d_sp0b();
void pl0d_sp0b(PLW *wk) {
    pl0d_sp0b_tbl__895[wk->step](wk);
    catch_hosei0(wk);
}

void pl0d_sp0b0();
void pl0d_sp0b0(PLW *wk) {
    wk->step += 1;
    wk->unk_022 = wk->dir;
    wk->atck_flag = 0;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x29);
}

void pl0d_sp0b1();
void pl0d_sp0b1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0xD, 0x65);
        wk->vel_x = 0x48000;
        wk->acc_x = 0;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl0d_sp0b2();
void pl0d_sp0b2(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->timer2 = 0x30;
        wk->wait_timer = 4;
        wk->unk_1B4[1] = 1;
    }
    pl_char_move(wk);
}

void pl0d_sp0b3_ng();
void pl0d_sp0b3_ok();
void pl0d_sp0b3();
void pl0d_sp0b3(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;
    s8 temp_a0;

    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        pl0d_sp0b3_ng();
        return;
    }
    temp_v1_2 = wk->wait_timer;
    if (temp_v1_2 == 0) {
        pl_rate_add_x();
        temp_a0 = wk->unk_022;
        if (temp_a0 == 0) {
            if ((u8) wk->wall_edge != 1) {
                goto block_6;
            }
            goto block_8;
        }
block_6:
        if (temp_a0 == 1) {
            if ((u8) wk->wall_edge == 2) {
block_8:
                pl0d_sp0b3_ng(wk);
                return;
            }
            goto block_10;
        }
block_10:
        if (catch_check(wk, 0x53) == 1) {
            pl0d_sp0b3_ok(wk);
            return;
        }
        pl_char_move(wk);
        return;
    }
    wk->wait_timer = temp_v1_2 - 1;
}

M2C_UNK ok_catch(PLW *);
M2C_UNK pl_catch_sd(PLW *);
void pl0d_sp0b3_ok();
void pl0d_sp0b3_ok(PLW *wk) {
    wk->step += 1;
    wk->timer2 = 0x1E;
    pl_char_set(wk, ANIM_KIND_SP, 0x2A);
    ok_catch(wk);
    pl_catch_sd(wk);
}

void pl0d_sp0b3_ng();
void pl0d_sp0b3_ng(PLW *wk) {
    wk->step = 7;
    wk->wait_timer = 8;
    pl_land_sd();
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl0d_sp0b4();
void pl0d_sp0b4(PLW *wk) {
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    s16 temp_v1;

    fa_wk_1E = (void *)wk;
    temp_v1 = fa_wk_1E->v - 1;
    fa_wk_1E->v = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        fa_wk_1E->v = 0x3C;
        gouki_mp_on();
        pl_char_move(wk);
    }
}

M2C_UNK catch_dm_calc(PLW *, s32);
M2C_UNK catch_dm_calc(PLW *, s32);
M2C_UNK catch_out2(PLW *, M2C_UNK);
void pl0d_sp0b5(PLW *wk);
void pl0d_sp0b5(PLW *wk) {
    PLW *temp_s0;
    s16 temp_v1;
    s32 temp_s0_2;
    s32 temp_s2;

    temp_s0 = wk->opp;
    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
        pl_char_move(wk);
        temp_s0->down_flag = 1;
        temp_s2 = (s16) (-0x30 - (Rnd() & 0x1F));
        ef_phit_set(wk, (s32) temp_s2, (s16) ((Rnd() & 0x1F) + 0x20));
        catch_out2(wk, 0x53);
        gouki_mp_off(temp_s0);
        if (temp_s0->vital < 0) {
            pls0d_set(wk, 5);
            wk->routine_0 = 1;
            wk->routine_1 = 4;
            wk->routine_2 = 2;
            wk->step = 3;
            pl_char_set(wk, ANIM_KIND_SP, 0x2B);
            pls0d_set(wk, 4);
            return;
        }
        pls0d_set(wk, 1);
        CpSnd_pl_vo_Req(wk, 0x12);
        return;
    }
    wk->wait_timer += 1;
    if (!(wk->wait_timer & 3)) {
        temp_s0_2 = (s16) (-0x30 - (Rnd() & 0x1F));
        ef_phit_set(wk, (s32) temp_s0_2, (s16) ((Rnd() & 0x1F) + 0x20));
        catch_dm_calc(wk, (s16) ((Rnd() & 1) + 0x59));
    }
}

void pl0d_sp0b7();
void pl0d_sp0b7(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

extern void (*pl0d_sp0c_tbl__971[2])();
void pl0d_sp0c();
void pl0d_sp0c(PLW *wk) {
    pl0d_sp0c_tbl__971[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl0d_sp0c0();
void pl0d_sp0c0(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0x2C);
}

void pl0d_sp0c1();
void pl0d_sp0c1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        cam_shake_set(1U);
    }
    pl_char_move(wk);
}

extern void (*pl0d_sp0d_tbl__989[2])();
void pl0d_sp0d();
void pl0d_sp0d(PLW *wk) {
    pl0d_sp0d_tbl__989[wk->step]();
}

void pl0d_sp0d0(PLW *wk);
void pl0d_sp0d0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->unk_240[5] = 1;
    if (wk->dir == 0) {
        wk->vel_x = -0x40000;
    } else {
        wk->vel_x = 0x40000;
    }
    wk->acc_x = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x46);
}

void pl0d_sp0d1();
void pl0d_sp0d1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

extern void (*pl0d_sp0e_tbl__1010[])();
void pl0d_sp0e();
void pl0d_sp0e(PLW *wk) {
    pl0d_sp0e_tbl__1010[wk->step]();
}

void pl0d_sp0e0();
void pl0d_sp0e0(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0x2E);
}

void pl0d_sp0e1();
void pl0d_sp0e1(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        switch (wk->strength) {
        case 0:
            wk->vel_x = 0x20000;
            break;
        case 1:
            wk->vel_x = 0x30000;
            break;
        case 2:
            wk->vel_x = 0x40000;
            break;
        }
        wk->acc_x = 0;
        wk->vel_y = 0x70000;
        wk->acc_y = -0x5800;
        rate_x_dir(wk);
    }
}

M2C_UNK pl_rate_add(PLW *);
void pl0d_sp0e2();
void pl0d_sp0e2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
    }
    pl_rate_add(wk);
}

void pl0d_sp0e_p_check();
void pl0d_sp0e_k_check();
void pl0d_sp0e3(PLW *wk) {
    u16 temp_a0;
    u8 temp_v1;

    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        wk->crouch = 1;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        wk->atck_flag = 1;
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x30000;
            wk->acc_x = -0x3800;
block_11:
            break;
        case 1:
            wk->vel_x = 0x30000;
            wk->acc_x = -0x4800;
            goto block_11;
        case 2:
            wk->vel_x = 0x30000;
            wk->acc_x = -0x5800;
            goto block_11;
        }
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x32);
        return;
    }
    if ((wk->vel_y < 0) && (wk->is_cpu == 0)) {
        temp_a0 = wk->lever2_trg;
        if (temp_a0 & 0x700) {
            pl0d_sp0e_p_check(wk);
            return;
        }
        if (temp_a0 & 0x70) {
            pl0d_sp0e_k_check(wk);
        }
    }
}

void pl0d_sp0e_p_check();
void pl0d_sp0e_p_check(PLW *wk) {
    PLW *hp_opp = wk->opp;
    if (wk->lever2 & 0xC) {
        if ((u8) hp_opp->wall_edge == 0) {
            if (jp_catch_check2(wk, wk->strength + 0x71) == 1) {
                ok_catch(wk);
                pl_catch_sd(wk);
                wk->step = 6;
                wk->vel_y = 0x40000;
                wk->acc_y = -0x5800;
                wk->acc_x = 0;
                wk->vel_x = 0x20000;
                rate_x_dir(wk);
                pl_char_set(wk, ANIM_KIND_SP, 0x2F);
                catch_hosei1(wk);
                return;
            }
            goto block_4;
        }
        goto block_5;
    }
block_4:
block_5:
    wk->step = 0x11;
    wk->atck_flag = 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3F);
}

void pl0d_sp0e_k_check();
void pl0d_sp0e_k_check(PLW *wk) {
    PLW *hp_opp = wk->opp;
    if (wk->lever2 & 0xC) {
        if ((u8) hp_opp->wall_edge == 0) {
            if (jp_catch_check2(wk, wk->strength + 0x74) == 1) {
                ok_catch(wk);
                pl_catch_sd(wk);
                wk->step = 0xC;
                wk->vel_y = 0x58000;
                wk->acc_y = -0x1800;
                wk->acc_x = 0;
                wk->vel_x = 0x20000;
                rate_x_dir(wk);
                pl_char_set(wk, ANIM_KIND_SP, 0x3C);
                catch_hosei1(wk);
                return;
            }
            goto block_4;
        }
        goto block_5;
    }
block_4:
block_5:
    wk->step = 9;
    wk->atck_flag = 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x37);
}

void pl0d_sp0e4();
void pl0d_sp0e4(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_rate_add_x(wk);
    if (wk->acc_x < 0) {
        if (wk->vel_x < 0) {
            wk->step += 1;
            wk->frm_time = 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x35);
        }
    } else if (wk->vel_x > 0) {
        wk->step += 1;
        wk->frm_time = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x35);
    }
}



void pl0d_sp0e6(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        pl_rate_add(wk);
        if (land_pos_ck((PLW *)((s32) wk)) == 1) {
            wk->step += 1;
            wk->air_flag = 0;
            land_pos_set(wk);
            ef_sp_gr_hit_set(wk, 0, 0);
            pl_land_sd(wk);
            catch_dm_calc(wk, wk->strength + 0x71);
            pl_char_set(wk, ANIM_KIND_SP, 0x30);
        }
        catch_hosei0(wk);
        return;
    }
    catch_hosei1(wk);
}

void pl0d_sp0e7();
void pl0d_sp0e7(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        temp_s1->down_flag = 1;
        catch_out(wk, 0x78);
        pl_char_set(wk, ANIM_KIND_SP, 0x36);
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        if (Sys->unk_125 == 0) {
            Sys->unk_125 = 0xA;
            Sys->unk_126[0] = 2;
            Sys->unk_126[1] = 2;
        }
    }
    catch_hosei0(wk);
}

void pl0d_sp0e9(PLW *wk);
void pl0d_sp0e9(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((PLW *)((s32)wk)) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        wk->vel_x = 0x20000;
        temp_v1 = wk->strength;
        switch (temp_v1) {
        case 0:
            wk->acc_x = -0x2800;
            break;
        case 1:
            wk->acc_x = -0x3800;
            break;
        case 2:
            wk->acc_x = -0x4800;
            break;
        }
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x3A);
    }
}

void pl0d_sp0ec();
void pl0d_sp0ec(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->dir ^= 1;
    }
    catch_hosei0(wk);
}

void pl0d_sp0ed();
void pl0d_sp0ed(PLW *wk) {
    pl_rate_add(wk);
    if (wk->vel_y < 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x9000;
        pl_char_set(wk, ANIM_KIND_SP, 0x3D);
    } else {
        pl_char_move(wk);
    }
    catch_hosei0(wk);
}



void pl0d_sp0ee(PLW *wk) {
    pl_rate_add(wk);
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_sp_gr_hit_set(wk, 0, 0);
        pl_land_sd(wk);
        catch_dm_calc(wk, wk->strength + 0x74);
        pl_char_set(wk, ANIM_KIND_SP, 0x3E);
    } else {
        pl_char_move(wk);
    }
    catch_hosei0(wk);
}

void pl0d_sp0ef();
void pl0d_sp0ef(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        temp_s0->down_flag = 1;
        catch_out(wk, 0x77);
        temp_s0->invuln_flag = 1;
    }
    catch_hosei0(wk);
}


#include "common.h"
#include "plw.h"
void pl0d_sp0e11(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((PLW *)((s32) wk)) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x42);
    }
}

extern void (*pl0d_sp12_tbl__1149[2])();
void pl0d_sp12();
void pl0d_sp12(PLW *wk) {
    pl0d_sp12_tbl__1149[wk->step]();
}

void pl0d_sp120(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x45);
}

extern void (*pl0d_nage_tbl__1162[])();
void pl0d_nage();
void pl0d_nage(PLW *wk) {
    pl0d_nage_tbl__1162[wk->step](wk);
    catch_hosei0(wk);
}

void pl0d_nage0();
void pl0d_nage0(PLW *wk) {
    wk->step += 1;
    if (wk->unk_1DA[2] == 0) {
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x2D);
        return;
    }
    wk->dir ^= 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x43);
}

void pl0d_nage1();
void pl0d_nage1(PLW *wk) {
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

void pl0d_nage2();
void pl0d_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

M2C_UNK pl_to_sit();
void pl0d_suki_sit();
void pl0d_suki_sit(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}
