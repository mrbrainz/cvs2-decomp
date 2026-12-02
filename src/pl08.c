#include "common.h"
#include "plw.h"
#include "m2c.h"
static void balrog_lever(PLW *wk);
static void kabe_jmp_set(void *arg0, s32 arg1);
static void pl08_sp2_to_land();
static void pl08_sp6_to_land();
void pl08_special();
extern void (*app_move_tbl__142[])();
void pl08_app_mov();
static void s_barcelona_set();
void pl08_win0();
void pl08_spe0();
void pl08_sp60();
void kabe_jmp_set_R();
/* scroll_work (0x49CFA0, 0xAC bytes): pl08 reads s32 [1] (fixed-point x) and s16 [3] (its integer half, kabe_jmp1) */
extern union { s32 w[0xAC / 4]; s16 h[0xAC / 2]; } scroll_work;
void kabe_jmp_set_L();
static void barcelona_set();
void type3_win03();
s32 pl_suki_move();
void pl08_sp25();
void em08_special();

extern void (*pl08_win_tbl__38[])();
void pl08_win();
void pl08_win(PLW *wk) {
    pl08_win_tbl__38[wk->step]();
}

void pl08_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl08_win1();
void pl08_win1(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (Sys->unk_125 == 0) {
        wk->step += 1;
        wk->unk_3C7 = 0;
        if ((u8) temp_s1->unk_1E1[0] == 1) {
            wk->unk_020 = 4;
            return;
        }
        wk->unk_020 = Rnd() & 3;
        if ((wk->unk_020 == 2) && (wk->unk_3C0[1] == 0)) {
            wk->unk_020 = 1;
        }
        if (wk->unk_020 == 1) {
            efct08_set(wk);
        }
    }
}

extern void (*win_move_tbl__60[])();
void pl08_win2();
void pl08_win2(PLW *wk) {
    win_move_tbl__60[wk->unk_020]();
}

void type0_win_001DA560(PLW *arg0);
void type0_win_001DA560(PLW *arg0) {
    u8 *base = (u8 *)arg0 + 0x3C0;
    u8 *temp_s0 = base + 7;

    if (base[7] == 0) {
        pl_char_set(arg0, ANIM_KIND_SYS, arg0->unk_020 + 0x2C);
        *temp_s0 += 1;
    } else {
        score_wait_wait(arg0);
    }
}

extern void (*type3_win_tbl__73[])();
void type3_win();
void type3_win(PLW *wk) {
    type3_win_tbl__73[(u8) wk->unk_3C7]();
}

void type3_win00();
void type3_win00(PLW *wk) {
    wk->unk_3C7 += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x2F);
}

void type3_win01(PLW *wk);
void type3_win01(PLW *wk) {
    PLW *temp_s0;
    s32 temp_a2;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->unk_3C7 += 1;
        temp_a2 = temp_s0->pos_x - wk->pos_x;
        wk->vel_x = (temp_a2 << 0xF) / 50;
        wk->acc_x = 0;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x5000;
    }
}

void type3_win02();
void type3_win02(PLW *wk) {
    pl_rate_add();
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        wk->unk_3C7 += 1;
    }
}

void type3_win03(PLW *wk) {
    score_wait_wait(wk);
}

void pls08_set(PLW *, s32, s32);
void type4_win(PLW *arg0);
void type4_win(PLW *arg0) {
    u8 *temp_v1;
    u8 *base;

    base = (u8 *)arg0 + 0x3C0;
    temp_v1 = base + 7;
    if (base[7] == 0) {
        pl_char_set(arg0, ANIM_KIND_SYS, 0x30);
        *temp_v1 += 1;
        return;
    }
    score_wait_wait(arg0);
    if (arg0->frm_03 != 0) {
        arg0->frm_03 = 0;
        pls08_set(arg0, 0, 0);
    }
}

M2C_UNK efct08_mask_set();
M2C_UNK efct08_nail_set(PLW *);
void pl08_init();
void pl08_init(PLW *wk) {
    wk->unk_3C0[0] = 1;
    wk->unk_3C0[1] = 1;
    wk->unk_196[0] = 1;
    efct08_mask_set();
    efct08_nail_set(wk);
}

extern void (*pl08_appear_tbl__114[2])();
void pl08_appear();
void pl08_appear(PLW *wk) {
    pl08_appear_tbl__114[wk->step]();
}

void pl08_app_int(PLW *wk);
void pl08_app_int(PLW *wk) {
    PLW *temp_a1;
    s8 temp_v1;

    temp_a1 = wk->opp;
    wk->step += 1;
    wk->unk_3C7 = 0;
    if ((u8) temp_a1->unk_1DE[3] == 1) {
        wk->unk_020 = 1;
        pl08_app_mov();
        return;
    }
    temp_v1 = temp_a1->char_id;
    if (temp_v1 == 8 || temp_v1 == 10 || temp_v1 == 27 || temp_v1 == 37) {
        wk->unk_020 = 2;
        pl08_app_mov();
        return;
    }
    if ((u32)(temp_v1 - 4) <= 3U || temp_v1 == 0x20 || (u32)(temp_v1 - 0x17) <= 1U || temp_v1 == 0x27) {
        wk->unk_020 = 3;
        pl08_app_mov();
        return;
    }
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    wk->unk_020 = 0;
    pl08_app_mov();
}

void pl08_app_mov(PLW *wk) {
    app_move_tbl__142[wk->unk_020]();
}

extern void (*type00_app_tbl__147[])();
void type00_app_001DA930();
void type00_app_001DA930(PLW *wk) {
    type00_app_tbl__147[(u8) wk->unk_3C7]();
}

void ty00_app00();
void ty00_app00(PLW *wk) {
    wk->unk_3C7 += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void ty00_app01();
void ty00_app01(PLW *a0) {
    if (Sys->unk_13F[3] == 0) {
        a0->unk_3C7 += 1;
        pls08_set(a0, 1, 0);
    }
}

void type01_app_001DA9B0(PLW *arg0);
void type01_app_001DA9B0(PLW *arg0) {
    u8 *temp_v1;

    temp_v1 = &((u8 *)((u16 *)arg0->unk_3C0))[7];
    if (*temp_v1 == 0) {
        pl_char_move(arg0);
        if (Sys->unk_13F[3] == 0) {
            *temp_v1 += 1;
            pl_char_set(arg0, ANIM_KIND_SYS, 0x50);
        }
    } else {
        pl_suki_move();
    }
}

void type02_app_001DAA30(PLW *wk);
void type02_app_001DAA30(PLW *wk) {
    s8 *base = (s8 *)wk->unk_3C0;
    u8 *p = (u8 *)(base + 7);
    if (wk->unk_3C7 == 0) {
        pl_char_move(wk);
        if (Sys->unk_13F[3] == 0) {
            *p += 1;
            pl_char_set(wk, ANIM_KIND_SYS, 0x51);
        }
    } else {
        pl_char_move(wk);
        if (wk->frm_03 != 0) {
            wk->frm_03 = 0;
            pls08_set(wk, 0, 0);
        }
        if ((s8) wk->frm_flags < 0) {
            pl_to_normal(wk);
        }
    }
}

void type03_app_001DAAE0(PLW *wk);
void type03_app_001DAAE0(PLW *wk) {
    u8 *base = (u8 *)wk + 0x3C0;
    u8 *temp_a3 = base + 7;

    if (base[7] == 0) {
        *temp_a3 += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x52);
        return;
    }
    if (Sys->unk_13F[3] == 0) {
        pl_suki_move();
    }
}

extern void (*pl08_nk_tbl__197[])();
extern void (*pl08_np_tbl__196[2])();
extern void (*pl08_sk_tbl__199[])();
extern void (*pl08_sp_tbl__198[2])();
void pl08_atck();
void pl08_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl08_np_tbl__196[wk->step]();
            return;
        }
        pl08_nk_tbl__197[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl08_sp_tbl__198[wk->step]();
        return;
    }
    pl08_sk_tbl__199[wk->step]();
}

void pl08_nml_p00(void *arg0, s32 arg1) {
    s32 var_a1;
    u8 temp_v0;

    var_a1 = arg1;
    M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
    temp_v0 = M2C_FIELD(arg0, u8 *, 0x142);
    switch (temp_v0) {
    case 0:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x20) {
            var_a1 = 0;
            if (M2C_FIELD(arg0, u8 *, 0x3C0) == 0) {
                var_a1 = 0x20;
            }
        } else {
            var_a1 = 1;
            if (M2C_FIELD(arg0, u8 *, 0x3C0) == 0) {
                var_a1 = 0x21;
            }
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
    pl_atck_nml(arg0, var_a1);
}

void pl08_nml_k00();
void pl08_nml_k00(void *arg0, s32 arg1) {
    s32 var_a1;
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
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1F;
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
        } else {
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
                var_a1 = 8;
            } else {
                var_a1 = 9;
            }
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, u16 *, 0x206) & 4) {
            var_a1 = 0x1E;
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 5;
        } else {
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
            if (M2C_FIELD(arg0, s16 *, 0x202) < 0x34) {
                var_a1 = 0xA;
            } else {
                var_a1 = 0xB;
            }
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl08_nml_k02(void *arg0);
void pl08_nml_k02(void *arg0) {
    struct { s8 p[0x157]; s8 v; } *fa_arg0_157;
    struct { s8 p[0x90]; s32 v; } *fa_arg0_90;
    struct { s8 p[0x94]; s32 v; } *fa_arg0_94;
    struct { s8 p[0x98]; s32 v; } *fa_arg0_98;
    struct { s8 p[0x9c]; s32 v; } *fa_arg0_9C;
    struct { s8 p[0xb0]; s8 v; } *fa_arg0_B0;
    struct { s8 p[0x7]; s8 v; } *fa_arg0_7;
    s32 temp_a3;

    fa_arg0_7 = (void *)arg0;
    fa_arg0_B0 = (void *)arg0;
    fa_arg0_9C = (void *)arg0;
    fa_arg0_98 = (void *)arg0;
    fa_arg0_94 = (void *)arg0;
    fa_arg0_90 = (void *)arg0;
    fa_arg0_157 = (void *)arg0;
    if (fa_arg0_B0->v != 0) {
        temp_a3 = fa_arg0_7->v + 1;
        fa_arg0_7->v = temp_a3;
        fa_arg0_B0->v = 0;
        fa_arg0_157->v = 1;
        fa_arg0_90->v = 0x20000;
        fa_arg0_98->v = 0;
        fa_arg0_94->v = 0x60000;
        fa_arg0_9C->v = 0xFFFF5800;
        rate_x_dir((s32) arg0, 0x20000, 1, temp_a3);
    }
    pl_atck_move(arg0);
}

void pl08_nml_k03();
void pl08_nml_k03(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->frm_time = 1;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

void pl08_nml_k05();
void pl08_nml_k05(PLW *wk) {
    s8 temp_a1;

    pl_atck_move();
    if (wk->frm_03 != 0) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        wk->vel_x = 0x50000;
        wk->acc_x = -0x1000;
        wk->vel_y = 0x2E000;
        wk->acc_y = -0x5400;
        rate_x_dir(wk);
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - 0x18;
        } else {
            wk->pos_x = wk->pos_x + 0x18;
        }
    }
}

void pl08_nml_k06();
void pl08_nml_k06(PLW *wk) {
    pl_jump_sub();
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

void pl08_sit_p00();
void pl08_sit_p00(PLW *wk) {
    u8 temp_a1;

    wk->step += 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {                              /* irregular */
    case 0:
        if (wk->unk_3C0[0] == 0) {
            pl_atck_nml((s32) wk, 0x22);
            break;
        }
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

void pl08_sit_k00();
void pl08_sit_k00(PLW *wk) {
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
        wk->acc_x = -0x2000;
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
        break;
    }
}

M2C_UNK pl_rate_dir_x(PLW *);
void pl08_sit_k02();
void pl08_sit_k02(PLW *wk) {
    pl_atck_move();
    if ((wk->frm_03 != 0) && (wk->vel_x > 0)) {
        pl_rate_dir_x(wk);
    }
}

void pl08_jatck_set(PLW *wk);
void pl08_jatck_set(PLW *wk) {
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

s32 cmd_gc08_ck();
static s32 com_bakuchu(s32);
static s32 com_bakuten(s32);
static s32 com_barcelona(PLW *arg0);
static s32 com_lv3red(PLW *arg0);
s32 com_provoke_001DB8D0(s32);
static s32 com_r_izuna(s32 arg0);
static s32 com_rolling(s32 arg0);
static s32 com_s_scarlet(s32 arg0);
static s32 com_scarlet(s32 arg0);
static s32 com_skyhi(s32 arg0);
void pl08_special_ck();
void pl08_special_ck(s32 arg0) {
    if ((com_lv3red((PLW *) arg0) == 0) && (com_r_izuna(arg0) == 0) && (com_s_scarlet(arg0) == 0) && (com_barcelona((PLW *) arg0) == 0) && (com_skyhi(arg0) == 0) && (com_rolling(arg0) == 0) && (com_scarlet(arg0) == 0) && (com_provoke_001DB8D0(arg0) == 0) && (com_bakuten(arg0) == 0) && (com_bakuchu(arg0) == 0)) {
        cmd_gc08_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc08_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 0xE;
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

s32 super_ok_ck(PLW *);
s32 super3_ck(PLW *);
s32 chg_4646p_check(PLW *, void *);
static s32 com_lv3red(PLW *arg0) {
    u8 temp_a1;
    void *cmd = (u8 *)arg0 + 0x308;

    if (*(u8 *)&arg0->unk_196[0] == 0) return 0;
    if (chg_4646p_check(arg0, cmd) == 1) {
        if (super3_ck(arg0) == 1 && super_ok_ck(arg0) == 1) {
            pl_super_set(arg0);
            arg0->sp_id = SP_BAL_RED_IMPACT;
            temp_a1 = arg0->opp_dir;
            arg0->dir = (s8) temp_a1;
            arg0->atck_flag = 1;
            arg0->strength = 2;
            pl_com_all_clr(arg0, temp_a1);
            return 1;
        }
    }
    return 0;
}

s32 chg_1318k_check(s32, s32);
s32 super_ck(PLW *);
M2C_UNK combo_kick(s32, s32);
static s32 com_r_izuna(s32 arg0) {
    s32 uninit_v0;
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F0;
    uninit_v0 = chg_1318k_check(arg0, temp_s0);
    if (uninit_v0 == 1) {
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

M2C_UNK chg_4646k_check(s32, s32);
static s32 com_s_scarlet(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x300;
    if (chg_4646k_check(arg0, temp_s0) == 1) {
        if ((super_ck((PLW *) arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            combo_kick(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

extern s32 chg_28k_check(PLW *, void *);
extern void pl_sp_kick(PLW *, void *);
static s32 com_barcelona(PLW *arg0) {
    void *temp_s0 = (u8 *)arg0 + 0x2D0;

    if (chg_28k_check(arg0, temp_s0) == 1 && pl_sp_ok_ck(arg0) == 1) {
        pl_special_set(arg0);
        arg0->sp_id = SP_BAL_FLYING_BARCELONA;
        arg0->dir = arg0->opp_dir;
        arg0->atck_flag = 1;
        pl_sp_kick(arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_skyhi(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E0);
    if (chg_28p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x4;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_rolling(s32 arg0) {
    void *temp_s0 = (void *) (arg0 + 0x2C8);

    if (chg_46p_check((PLW *) arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((PLW *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 1;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, u8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

extern s32 chg_16k_check();
static s32 com_scarlet(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2E8);
    if (chg_16k_check((void *)arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((void *)arg0) == 1) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 com_provoke_001DB8D0(s32 arg0) {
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

static s32 com_bakuten(s32 arg0) {
    if (cmd_PPP_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xB;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

static s32 com_bakuchu(s32 arg0) {
    if (cmd_KKK_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0xC;
            M2C_FIELD(arg0, u8 *, 0xA4) = (u8) M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            M2C_FIELD(arg0, s8 *, 0x142) = 0;
            return 1;
        }
    }
    return 0;
}

int em08_special_ck(PLW *wk);
int em08_special_ck(PLW *wk) {
    u16 temp_v0;

    temp_v0 = (u16) wk->sp_id;
    switch (temp_v0) {
    case 0:
    case 2:
    case 3:
    case 4:
    case 11:
    case 12:
        wk->atck_flag = 0;
        /* fallthrough */
    case 1:
    case 5:
        return 1;
    case 13:
        wk->sp_id = 7;
        /* fallthrough */
    case 6:
    case 7:
        wk->atck_flag = 0;
        /* fallthrough */
    case 8:
        if (wk->air_flag == 0) {
            return em_super_ck();
        }
        break;
    case 9:
        if ((wk->air_flag == 0) && ((u8) wk->unk_196[0] != 0)) {
            return em_super3_ck();
        }
        break;
    }
    return 0;
}

void em08_special(PLW *wk) {
    pl08_special(wk);
}

extern void (*pl08_sp_tbl__518[])();
void pl08_special(PLW *wk) {
    pl08_sp_tbl__518[(u16) wk->sp_id]();
}

extern void (*pl08_sp0_tbl__523[2])();
void pl08_sp0();
void pl08_sp0(PLW *wk) {
    pl08_sp0_tbl__523[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl08_sp00();
void pl08_sp00(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

extern void (*pl08_sp1_tbl__532[])();
void pl08_sp1();
void pl08_sp1(PLW *wk) {
    pl08_sp1_tbl__532[wk->step]();
}

void pl08_sp10();
void pl08_sp10(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->timer2 = (s16) wk->strength;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 1);
}

void pl08_sp11();
void pl08_sp11(PLW *wk) {
    s8 temp_a3;

    if (wk->frm_03 == 0) {
        temp_a3 = wk->step + 1;
        wk->step = temp_a3;
        wk->air_flag = 1;
        wk->vel_x = 0x50000;
        wk->vel_y = 0x80000;
        wk->acc_x = 0;
        wk->acc_y = -0x10000;
        rate_x_dir(wk);
    }
    pl_char_move(wk);
}

void pl08_sp12();
void pl08_sp12(PLW *wk) {
    s16 temp_v0;

    if (wk->frm_03 == 0) {
        pl_jump_sub();
        if (land_pos_ck((s32) wk) != 1) {
            pl_char_move(wk);
            return;
        }
        goto block_4;
    }
block_4:
    wk->step = 1;
    temp_v0 = wk->timer2 - 1;
    wk->timer2 = temp_v0;
    if ((s16) temp_v0 < 0) {
        wk->step = 3;
    }
    land_pos_set(wk);
    wk->air_flag = 0;
    pl_land_sd(wk);
    ef_gr_set(wk, 0, 0);
    pl_char_move(wk);
}

extern void (*pl08_sp2_tbl__557[])();
void pl08_sp2();
void pl08_sp2(PLW *wk) {
    pl08_sp2_tbl__557[wk->step]();
}

void kabe_jmp0();
void kabe_jmp0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->unk_1B4[1] = 1;
    if ((u16) wk->sp_id == SP_BAL_FLYING_BARCELONA) {
        pl_char_set(wk, ANIM_KIND_SP, 4);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 6);
}

void kabe_jmp1(PLW *wk) {
    u16 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        CpSnd_cm_vo_Req(wk, 0x3B);
        if (wk->is_cpu == 0) {
            temp_v1 = wk->raw_lever;
            if (temp_v1 & 0xC) {
                if (temp_v1 & 4) {
                    kabe_jmp_set_L(wk);
                    return;
                }
                kabe_jmp_set_R(wk);
                return;
            }
        }
        if (wk->pos_x > scroll_work.h[3]) {
            kabe_jmp_set_R(wk);
            return;
        }
        kabe_jmp_set_L(wk);
    }
}

void kabe_jmp_set_R(void *a0) {
    kabe_jmp_set(a0, scroll_work.w[1] + 0x03400000);
}

void kabe_jmp_set_L(void *a0) {
    kabe_jmp_set(a0, scroll_work.w[1] + 0x01C00000);
}

static void kabe_jmp_set(void *arg0, s32 arg1) {
    s32 var_a2;

    arg1 = arg1 - (M2C_FIELD(arg0, s32 *, 0x3C) + 0x02800000);
    var_a2 = arg1 >> 8;
    if (arg1 < 0) {
        var_a2 = (s32) (arg1 + 0xFF) >> 8;
    }
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (var_a2 * 0xC);
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0x4E666;
    M2C_FIELD(arg0, s32 *, 0x9C) = -0x3000;
    if (M2C_FIELD(arg0, s32 *, 0x90) < 0) {
        M2C_FIELD(arg0, s8 *, 0xA4) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xA4) = 1;
}

s32 land_pos_ck2(PLW *, M2C_UNK);
M2C_UNK pl_jump_sub();
M2C_UNK pl_to_sit();
void kabe_jmp2(PLW *wk);
void kabe_jmp2(PLW *wk) {
    s32 var_a0;

    pl_jump_sub();
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            ef_gr_set(wk, 0, 0);
            pl_land_sd(wk);
            pl_to_sit(wk);
            return;
        }
    }
    if (land_pos_ck2(wk, -0x18) != 1) {
        if (wk->vel_x < 0) {
            var_a0 = 1;
        } else {
            var_a0 = 2;
        }
        if ((u8) wk->wall_edge == var_a0) {
            wk->step += 1;
            wk->wait_timer = 4;
            wk->unk_1B1[1] = 1;
            pl_char_set(wk, ANIM_KIND_SP, 7);
        }
    }
    pl_char_move(wk);
}

void kabe_jmp3(PLW *wk) {

    if (wk->dir != 0) {
        wk->pos_x = scroll_work.h[3] + 0xA0;
    } else {
        wk->pos_x = scroll_work.h[3] - 0xA0;
    }
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->unk_1B1[1] = 0;
        CpSnd_cm_vo_Req(wk, 0x3D);
    }
}

void pl08_sp20(PLW *wk);
void pl08_sp20(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    wk->step += 1;
    wk->atck_flag = 1;
    super_add(wk, 4);
    wk->vel_x = ((s16)((temp_s0->pos_x - wk->pos_x) * 4) << 0x10) / 256;
    wk->vel_y = (((s16)((temp_s0->pos_y - wk->pos_y) * 6) << 0x10) / 256) + 0x8C000;
    wk->acc_x = 0;
    wk->acc_y = -0x7000;
    wk->pos_y += 0x13;
    if (wk->vel_x < 0) {
        wk->dir = 0;
    } else {
        wk->dir = 1;
    }
    pl_char_set(wk, ANIM_KIND_SP, 5);
}

static void izuna_set();
s32 jp_catch_check4();
void pl08_sp21(PLW *wk);
void pl08_sp21(PLW *wk) {
    s32 temp_v0;
    if (wk->vel_y < 0) {
        if (wk->is_cpu == 0) {
            if (wk->lever_trg & 0x700) {
                wk->step += 1;
                if (wk->lever_act & 0xE) {
                    temp_v0 = jp_catch_check4((s32) wk, 0x2E);
                    if (temp_v0 == 1) {
                        izuna_set(wk);
                        return;
                    }
                }
                barcelona_set(wk);
                return;
            }
            goto block_13;
        }
        temp_v0 = jp_catch_check4((s32) wk, 0x2E);
        if (temp_v0 == 1) {
            izuna_set(wk);
            return;
        }
        if (land_pos_ck2(wk, -0x28) == 1) {
            wk->step += 1;
            barcelona_set(wk);
            return;
        }
        goto block_13;
    }
block_13:
    balrog_lever(wk);
    pl_jump_sub(wk);
    if (land_pos_ck2(wk, 0x20) == 1) {
        pl08_sp2_to_land(wk);
        return;
    }
    pl_char_move(wk);
}

void pl08_sp22();
void pl08_sp22(PLW *wk) {
    balrog_lever(wk);
    pl_jump_sub(wk);
    if (land_pos_ck2(wk, 0x20) == 1) {
        pl08_sp2_to_land(wk);
        return;
    }
    pl_char_move(wk);
}

void pl08_sp23();
void pl08_sp23(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
    }
    pl_char_move(wk);
}

void pl08_sp24();
void pl08_sp24(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_y < 0) {
        if (land_pos_ck2(wk, 0x20) == 1) {
            land_pos_set(wk);
            wk->air_flag = 0;
            wk->crouch = 0;
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x3D);
        }
    }
    pl_char_move(wk);
}

void pl08_sp25(PLW *wk) {
    pl_suki_move();
}

static void pl08_sp2_to_land(PLW *wk) {
    wk->step = 7;
    land_pos_set(wk);
    wk->air_flag = 0;
    wk->vel_x = -0x30000;
    wk->vel_y = 0xC0000;
    wk->acc_x = 0;
    wk->acc_y = -0x1C000;
    wk->dir = 1;
    if (wk->opp_dir == 0) {
        wk->dir = 0;
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0xB);
    pl_land_sd(wk);
    ef_gr_set(wk, 0, 0);
}

M2C_UNK ok_catch();
M2C_UNK pl_catch_sd();
static void r_izuna_set();
static void izuna_set(PLW *wk) {
    if ((u16) wk->sp_id == 0xD) {
        r_izuna_set();
        wk->step = 0xD;
        return;
    }
    pl_special_set(wk);
    wk->sp_id = 3;
    ok_catch(wk);
    pl_catch_sd(wk);
}

static void barcelona_set(PLW *wk) {
    wk->step = 6;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 8);
}

static void balrog_lever(PLW *wk) {
    PLW *opp = wk->opp;
    s32 d;
    u16 lv;

    if (wk->is_cpu != 0) {
        d = opp->pos_x - wk->pos_x;
        if (d > 8) {
            wk->pos_x += 4;
        } else if (d < 8) {
            wk->pos_x -= 4;
        }
    } else {
        lv = wk->raw_lever;
        if (lv & 0xC) {
            if (lv & 4) {
                wk->pos_x -= 4;
            } else {
                wk->pos_x += 4;
            }
        }
    }
}

extern void (*pl08_sp3_tbl__723[])();
void pl08_sp3();
void pl08_sp3(PLW *wk) {
    pl08_sp3_tbl__723[wk->step](wk);
    catch_hosei0(wk);
}


void pl08_sp30(PLW *wk) {
    u16 temp_v1;

    wk->step = 3;
    wk->dir = 0;
    if ((wk->is_cpu == 0) && (temp_v1 = wk->raw_lever, ((temp_v1 & 0xC) != 0))) {
        if (temp_v1 & 4) {
            wk->dir = 1;
            goto block_6;
        }
    } else if (wk->pos_x > scroll_work.h[3]) {
        wk->dir = 1;
block_6:;
    }
    if (land_pos_ck2(wk, -0x18) == 1) {
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->step = 1;
        wk->vel_x = -0x1000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x8000;
        wk->timer2 = 8;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0xC);
}

void pl08_sp31();
void pl08_sp31(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
    }
}

void pl08_sp32();
void pl08_sp32(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_y < 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

void pl08_sp33();
void pl08_sp33(PLW *wk) {
    pl_char_move(wk);
    wk->vel_x = 0;
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = -0x8000;
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->pos_y += 0x48;
    }
}

M2C_UNK catch_dm_calc(PLW *, s32);
M2C_UNK pl_kick1_sd(PLW *);
void pl08_sp34();
void pl08_sp34(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        temp_s0->down_flag = 1;
        catch_dm_calc(wk, wk->strength + 0x5C);
        pl_down3_sd(wk);
        pl_kick1_sd(temp_s0);
        ef_sp_gr_hit_set(wk, 0x30, 0);
    }
}

void pl08_sp35();
void pl08_sp35(PLW *wk) {
    PLW *hp_opp = wk->opp;
    if (wk->frm_03 == 0) {
        wk->step += 1;
        hp_opp->down_flag = 1;
        catch_out(wk, 0x2E);
    }
    pl_char_move(wk);
}

extern void (*pl08_sp4_tbl__773[])();
void pl08_sp4();
void pl08_sp4(PLW *wk) {
    pl08_sp4_tbl__773[wk->step]();
}

extern struct { s32 a; s32 b; s32 c; s32 d; } sp4_rate_t_0038CEA0[];
void pl08_sp40(PLW *wk);
void pl08_sp40(PLW *wk) {
    wk->step += 1;
    wk->dir ^= 1;
    wk->unk_3C5[1] = 0;
    wk->atck_flag = 1;
    wk->vel_x = sp4_rate_t_0038CEA0[wk->strength].a;
    wk->acc_x = sp4_rate_t_0038CEA0[wk->strength].b;
    wk->vel_y = sp4_rate_t_0038CEA0[wk->strength].c;
    wk->acc_y = sp4_rate_t_0038CEA0[wk->strength].d;
    rate_x_dir(wk);
    switch (wk->strength) {
    case 0:
        M2C_FIELD(wk, s16 *, 0x3C4) = 0x38;
        break;
    case 1:
        M2C_FIELD(wk, s16 *, 0x3C4) = 0x18;
        break;
    case 2:
        M2C_FIELD(wk, s16 *, 0x3C4) = 8;
        break;
    }
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 0xD);
}

void pl08_sp41(PLW *wk);
void pl08_sp41(PLW *wk) {
    s32 temp_v1;
    u8 *base;
    u8 *flag;

    pl_char_move(wk);
    if (M2C_FIELD(wk, s16 *, 0x3C4) > wk->pos_y) {
        pl_rate_clr_y(wk);
    }
    base = (u8 *)(u8 *)wk + 0x3C0;
    flag = base + 6;
    if (base[6] == 0) {
        if (wk->is_cpu == 0) {
            if (wk->lever_trg & 0x700) {
                *flag = 1;
            }
        } else {
            *flag = 1;
        }
        if (*flag != 0) {
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xE);
        }
    }
    pl_rate_add(wk);
    if (wk->hit_flag != 0) {
        wk->step += 1;
        wk->vel_x = 0x10000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x4800;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x11);
        return;
    }
    if (((u8) wk->unk_19B[0] != 0) || ((u8) wk->wall_edge == (wk->dir + 1))) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x4800;
        pl_char_set(wk, ANIM_KIND_SP, 0x12);
        return;
    }
    temp_v1 = wk->vel_x;
    if ((temp_v1 < 0x50000) && (temp_v1 > -0x50000)) {
        wk->step += 1;
        wk->vel_x = -0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x4800;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x11);
    }
}

void pl08_sp42();
void pl08_sp42(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            wk->air_flag = 0;
            land_pos_set(wk);
            pl_char_set(wk, ANIM_KIND_SP, 0x13);
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
        }
    }
    pl_char_move(wk);
}

extern void (*pl08_sp5_tbl__823[])();
void pl08_sp5();
void pl08_sp5(PLW *wk) {
    pl08_sp5_tbl__823[wk->step]();
}

void pl08_sp50();
void pl08_sp50(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x14);
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp5_rate_t_0038CEE0[];
void pl08_sp51();
void pl08_sp51(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = sp5_rate_t_0038CEE0[wk->strength].f0;
        wk->acc_x = sp5_rate_t_0038CEE0[wk->strength].f1;
        wk->vel_y = sp5_rate_t_0038CEE0[wk->strength].f2;
        wk->acc_y = sp5_rate_t_0038CEE0[wk->strength].f3;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl08_sp52();
void pl08_sp52(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x17);
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
        }
    }
    pl_char_move(wk);
}

extern void (*pl08_sp6_tbl__848[])();
void pl08_sp6();
void pl08_sp6(PLW *wk) {
    pl08_sp6_tbl__848[wk->step]();
}

void pl08_sp60(PLW *wk) {
    wk->step += 1;
    wk->unk_1B4[1] = 1;
    pl_char_set(wk, ANIM_KIND_SP, 4);
}

void pl08_sp61(PLW *wk) {
    u16 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        CpSnd_cm_vo_Req(wk, 0x3B);
        if (wk->is_cpu == 0) {
            temp_v1 = wk->raw_lever;
            if (temp_v1 & 0xC) {
                if (temp_v1 & 4) {
                    kabe_jmp_set_L(wk);
                    return;
                }
                kabe_jmp_set_R(wk);
                return;
            }
        }
        if (wk->pos_x > scroll_work.h[3]) {
            kabe_jmp_set_R(wk);
            return;
        }
        kabe_jmp_set_L(wk);
    }
}

void pl08_sp62(PLW *wk);
void pl08_sp62(PLW *wk) {
    s32 target;

    pl_jump_sub(wk);

    if (wk->vel_y < 0) {
        if (land_pos_ck(wk) == 1) {
            pl_land_sd(wk);
            pl_to_sit(wk);
            return;
        }
    }

    if (land_pos_ck2(wk, -0x18) != 1) {
        target = (wk->vel_x < 0) ? 1 : 2;
        if ((u8)wk->unk_1DE[2] == target) {
            wk->step++;
            wk->wait_timer = 4;
            wk->unk_1B1[1] = 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x1A);
        }
    }

    pl_char_move(wk);
}

void pl08_sp63();
void pl08_sp63(PLW *wk) {

    if (wk->dir != 0) {
        wk->pos_fx_x = scroll_work.w[1] + 0xA00000;
    } else {
        wk->pos_fx_x = scroll_work.w[1] + 0xFF600000;
    }
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x23, 0x60);
        combo_calc(wk);
        CpSnd_pl_vo_Req(wk, 0x12);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->unk_1B1[1] = 0;
        wk->super_freeze = 0;
        super_time_set(wk);
        CpSnd_cm_vo_Req(wk, 0x3D);
    }
}

void pl08_sp64(PLW *wk);
void pl08_sp64(PLW *wk) {
    PLW *temp_a1;
    s32 temp_v0;
    s32 temp_v1;

    temp_a1 = wk->opp;
    wk->step += 1;
    temp_v0 = (temp_a1->pos_fx_x - wk->pos_fx_x) * 4;
    wk->vel_x = temp_v0 / 256;
    temp_v1 = (temp_a1->pos_fx_y - wk->pos_fx_y) * 6;
    wk->vel_y = temp_v1 / 256 + 0x8C000;
    wk->acc_x = 0;
    wk->acc_y = -0x7000;
    wk->pos_y += 0x13;
    if (wk->vel_x < 0) {
        wk->dir = 0;
    } else {
        wk->dir = 1;
    }
    pl_char_set(wk, ANIM_KIND_SP, 5);
}

static void r_izuna_set();
void pl08_sp65(PLW *wk);
void pl08_sp65(PLW *wk) {
    s32 temp_v0;
    if (wk->vel_y < 0) {
        if (wk->is_cpu == 0) {
            if (wk->lever_trg & 0x700) {
                wk->step += 1;
                if (wk->lever_act & 0xE) {
                    temp_v0 = jp_catch_check4((s32) wk, 0x2E);
                    if (temp_v0 == 1) {
                        r_izuna_set(wk);
                        return;
                    }
                }
                s_barcelona_set(wk);
                return;
            }
            goto block_13;
        }
        temp_v0 = jp_catch_check4((s32) wk, 0x2E);
        if (temp_v0 == 1) {
            r_izuna_set(wk);
            return;
        }
        if (land_pos_ck2(wk, -0x28) == 1) {
            wk->step += 1;
            s_barcelona_set(wk);
            return;
        }
        goto block_13;
    }
block_13:
    balrog_lever(wk);
    pl_jump_sub();
    if (land_pos_ck2(wk, 0x20) == 1) {
        pl08_sp6_to_land(wk);
        return;
    }
    pl_char_move(wk);
}

void pl08_sp66();
void pl08_sp66(PLW *wk) {
    balrog_lever(wk);
    pl_jump_sub();
    if (land_pos_ck2(wk, 0x20) == 1) {
        pl08_sp6_to_land(wk);
        return;
    }
    pl_char_move(wk);
}

void pl08_sp67();
void pl08_sp67(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
    }
    pl_char_move(wk);
}

void pl08_sp68();
void pl08_sp68(PLW *wk) {
    pl_jump_sub();
    if (wk->vel_y < 0) {
        if (land_pos_ck2(wk, 0x20) == 1) {
            land_pos_set(wk);
            wk->air_flag = 0;
            wk->crouch = 0;
            pl_land_sd(wk);
            pl_to_normal(wk);
        }
    }
    pl_char_move(wk);
}

static void pl08_sp6_to_land(PLW *wk) {
    wk->step = 7;
    land_pos_set(wk);
    wk->air_flag = 0;
    wk->vel_x = -0x30000;
    wk->vel_y = 0xC0000;
    wk->acc_x = 0;
    wk->acc_y = -0x1C000;
    wk->dir = 1;
    if (wk->opp_dir == 0) {
        wk->dir = 0;
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0xB);
    pl_land_sd(wk);
}

M2C_UNK CpSnd_pl_vo_Req(PLW *, M2C_UNK);
M2C_UNK ok_catch(PLW *);
M2C_UNK pl_catch_sd(PLW *);
static void r_izuna_set(PLW *wk) {
    pl_super_set(wk);
    wk->sp_id = 7;
    ok_catch(wk);
    pl_catch_sd(wk);
    CpSnd_pl_vo_Req(wk, 0x13);
}

static void s_barcelona_set(PLW *wk) {
    wk->step = 6;
    wk->atck_flag = 1;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x1D);
}

extern void (*pl08_sp7_tbl__971[])();
void pl08_sp7();
void pl08_sp7(PLW *wk) {
    pl08_sp7_tbl__971[wk->step](wk);
    catch_hosei0(wk);
}


void pl08_sp70(PLW *wk) {
    u16 temp_v1;

    wk->step = 3;
    wk->dir = 0;
    if ((wk->is_cpu == 0) && (temp_v1 = wk->raw_lever, ((temp_v1 & 0xC) != 0))) {
        if (temp_v1 & 4) {
            wk->dir = 1;
            goto block_6;
        }
    } else if (wk->pos_x > scroll_work.h[3]) {
        wk->dir = 1;
block_6:;
    }
    if (land_pos_ck2(wk, -0x18) == 1) {
        land_pos_set(wk);
        wk->step = 1;
        wk->vel_x = -0x1000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x8000;
        wk->timer2 = 8;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x1B);
}

void pl08_sp71();
void pl08_sp71(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer2 - 1;
    wk->timer2 = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->step += 1;
    }
}

void pl08_sp72();
void pl08_sp72(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (wk->vel_y < 0) {
        wk->step += 1;
    }
}

void pl08_sp73();
void pl08_sp73(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->pos_y += 0x48;
        wk->vel_x = 0;
        wk->acc_x = 0;
        wk->vel_y = 0;
        wk->acc_y = -0x8000;
    }
}

extern u8 sp7_hit_dt_t[];
void pl08_sp74();
void pl08_sp74(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        catch_dm_calc(wk, *((u8 *)sp7_hit_dt_t + (wk->strength * 4)));
        pl_down3_sd(wk);
        pl_kick1_sd(temp_s0);
        catch_hosei0(wk);
        ef_sp_gr_hit_set(wk, 0x30, 0);
    }
}

void pl08_sp75();
void pl08_sp75(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->strength == 0) {
            wk->step = 8;
            return;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x1B);
    }
}

void pl08_sp76();
void pl08_sp76(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 < 0) {
        wk->frm_03 = 0;
        catch_dm_calc(wk, (s32) *(sp7_hit_dt_t + 1 + (wk->strength * 4)));
        pl_down3_sd(wk);
        pl_kick1_sd(temp_s1);
        ef_sp_gr_hit_set(wk, 0x30, 0);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->strength == 1) {
            wk->step = 8;
            return;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x1B);
    }
}

void pl08_sp77();
void pl08_sp77(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 < 0) {
        wk->frm_03 = 0;
        catch_dm_calc(wk, (s32) *(sp7_hit_dt_t + 2 + (wk->strength * 4)));
        pl_down3_sd(wk);
        catch_hosei0(wk);
        pl_kick1_sd(temp_s1);
        ef_sp_gr_hit_set(wk, 0x30, 0);
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
    }
}

void pl08_sp78();
void pl08_sp78(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SP, 0x1C);
    wk->vel_x = 0x10000;
    wk->acc_x = 0;
    wk->vel_y = 0xA0000;
    wk->acc_y = -0x6800;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    CpSnd_cm_vo_Req(wk, 0x3D);
}

void pl08_sp79();
void pl08_sp79(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
    }
}

void pl08_sp7a();
void pl08_sp7a(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_dm_calc(wk, (s32) *(sp7_hit_dt_t + 3 + (wk->strength * 4)));
        pl_down4_sd(wk);
        catch_hosei0(wk);
        pl_kick1_sd(temp_s0);
        ef_sp_gr_hit_set(wk, 0x30, 0);
    }
}

void pl08_sp7b();
void pl08_sp7b(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        temp_s0->down_flag = 1;
        catch_out(wk, 0x3F);
    }
}


void pl08_sp7d(PLW *wk) {
    u16 temp_v1;

    wk->step += 1;
    wk->unk_020 = 3;
    wk->dir = 0;
    wk->timer = 0x32;
    if ((wk->is_cpu == 0) && (temp_v1 = wk->raw_lever, ((temp_v1 & 0xC) != 0))) {
        if (temp_v1 & 4) {
            wk->dir = 1;
            goto block_6;
        }
    } else if (wk->pos_x > scroll_work.h[3]) {
        wk->dir = 1;
block_6:;
    }
    if (land_pos_ck2(wk, -0x18) == 1) {
        land_pos_set(wk);
        wk->unk_020 = 1;
        wk->vel_x = -0x1000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x8000;
        wk->timer2 = 8;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x1B);
    catch_hosei0(wk);
    wk->super_freeze = 1;
    pl_spcom_ef(wk, -0x25, 0x72);
    combo_calc(wk);
    CpSnd_pl_vo_Req(wk, 0x12);
}

void pl08_sp7e();
void pl08_sp7e(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        wk->step = wk->unk_020;
        wk->super_freeze = 0;
        CpSnd_cm_vo_Req(wk, 0x3D);
    }
}

extern void (*pl08_sp8_tbl__1090[])();
void pl08_sp8();
void pl08_sp8(PLW *wk) {
    pl08_sp8_tbl__1090[wk->step]();
}

M2C_UNK combo_calc();
void pl08_sp80();
void pl08_sp80(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x20);
}

void pl08_sp81();
void pl08_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0xC, 0x37);
    }
}

extern struct { s32 a; s32 b; } sp8_irate_t[];
void pl08_sp82();
void pl08_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->vel_x = sp8_irate_t[wk->strength].a;
        wk->acc_x = sp8_irate_t[wk->strength].b;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

extern struct { s32 f0; s32 f1; s32 f2; s32 f3; } sp8_rate_t_0038CFD0[];
void pl08_sp83();
void pl08_sp83(PLW *wk) {
    pl_rate_add_x();
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = sp8_rate_t_0038CFD0[wk->strength].f0;
        wk->acc_x = sp8_rate_t_0038CFD0[wk->strength].f1;
        wk->vel_y = sp8_rate_t_0038CFD0[wk->strength].f2;
        wk->acc_y = sp8_rate_t_0038CFD0[wk->strength].f3;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl08_sp84();
void pl08_sp84(PLW *wk) {
    pl_char_move(wk);
    pl_jump_sub(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x23);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

extern void (*pl08_sp9_tbl__1127[])();
void pl08_sp9();
void pl08_sp9(PLW *wk) {
    pl08_sp9_tbl__1127[wk->step]();
}

void pl08_sp90();
void pl08_sp90(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x26);
}

void pl08_sp91();
void pl08_sp91(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0xD, 0x42);
    }
}

M2C_UNK super_time_set(PLW *);
void pl08_sp92();
void pl08_sp92(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl08_sp93();
void pl08_sp93(PLW *wk) {
    pl_char_move(wk);
    if (wk->hit_flag > 0) {
        wk->step += 1;
        ok_catch(wk);
        pl_char_set(wk, ANIM_KIND_SP, 0x27);
        catch_hosei0(wk);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl08_sp94();
void pl08_sp94(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, 0x61);
        temp_s0->unk_240[9] = 0;
        return;
    }
    catch_hosei0(wk);
}

void pl08_sp95();
void pl08_sp95(PLW *wk) {

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x + 0x1C;
        } else {
            wk->pos_x = wk->pos_x - 0x1C;
        }
    }
}

M2C_UNK pl_rate_clr(PLW *);
void pl08_sp96();
void pl08_sp96(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        pl_rate_clr(wk);
        pl_to_normal(wk);
    }
}

extern void (*pl08_spa_tbl__1178[])();
void pl08_spa();
void pl08_spa(PLW *wk) {
    pl08_spa_tbl__1178[wk->step]();
}


extern u8 korogari_t[4];

void pl08_spa0(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->timer2 = (s16) korogari_t[wk->strength];
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x28);
    combo_calc(wk);
}

void pl08_spa1();
void pl08_spa1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0xE, 0x3D);
    }
    pl_char_move(wk);
}

void pl08_spa2();
void pl08_spa2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
    }
}

void pl08_spa3();
void pl08_spa3(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = 0x50000;
        wk->vel_y = 0x80000;
        wk->acc_x = 0;
        wk->acc_y = -0x10000;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
    pl_char_move(wk);
}

void pl08_spa4();
void pl08_spa4(PLW *wk) {
    s16 temp_v0;

    if (wk->frm_03 == 0) {
        pl_jump_sub();
        if (land_pos_ck((s32) wk) == 0) {
            pl_char_move(wk);
            return;
        }
        goto block_4;
    }
block_4:
    wk->step = 3;
    temp_v0 = wk->timer2 - 1;
    wk->timer2 = temp_v0;
    if ((s16) temp_v0 < 0) {
        wk->step = 5;
    }
    land_pos_set(wk);
    wk->air_flag = 0;
    pl_land_sd(wk);
    ef_gr_set(wk, 0, 0);
    pl_char_move(wk);
}

void pl08_spa5();
void pl08_spa5(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        if ((s32) wk->strength < 3) {
            pl_to_normal(wk);
            return;
        }
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x2B);
        wk->vel_x = -0x30000;
        wk->acc_x = 0x100;
        wk->vel_y = 0xE0000;
        wk->acc_y = -0x10000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl08_spa6();
void pl08_spa6(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        if ((wk->vel_x * wk->acc_x) < 0) {
            pl_rate_add_x(wk);
        }
        pl_rate_add_y(wk);
        if (land_pos_ck((s32) wk) == 1) {
            land_pos_set(wk);
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x2C);
            wk->vel_x = 0x40000;
            wk->acc_x = -0x100;
            wk->vel_y = 0x50000;
            wk->acc_y = -0x5000;
            if (wk->dir != 0) {
                wk->vel_x = -wk->vel_x;
                wk->acc_x = -wk->acc_x;
            }
        }
    }
}

void pl08_spa7();
void pl08_spa7(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        if ((wk->vel_x * wk->acc_x) < 0) {
            pl_rate_add_x(wk);
        }
        pl_rate_add_y(wk);
        if (land_pos_ck((s32) wk) == 1) {
            land_pos_set(wk);
            pl_to_normal(wk);
        }
    }
}

extern void (*pl08_spb_tbl__1250[])();
void pl08_spb();
void pl08_spb(PLW *wk) {
    pl08_spb_tbl__1250[wk->step]();
}

void pl08_spb0();
void pl08_spb0(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x2D);
    wk->vel_x = 0x30000;
    wk->acc_x = 0;
    wk->vel_y = 0xA0000;
    wk->acc_y = -0xA000;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
}

void pl08_spb1();
void pl08_spb1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    }
}

void pl08_spb2();
void pl08_spb2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
    }
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->step = 3;
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl08_spb3();
void pl08_spb3(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->step += 1;
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
    }
}

void pl08_spb4();
void pl08_spb4(PLW *wk) {
    s8 temp_a1;

    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        temp_a1 = wk->step + 1;
        wk->step = temp_a1;
        wk->frm_03 = 0;
        wk->vel_y = 0x50000;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    }
}

void pl08_spb5();
void pl08_spb5(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->frm_time = 1;
        pl_char_move(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl08_spc_tbl__1296[])();
void pl08_spc();
void pl08_spc(PLW *wk) {
    pl08_spc_tbl__1296[wk->step]();
}

void pl08_spc0();
void pl08_spc0(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x2E);
    wk->vel_x = 0x1C000;
    wk->acc_x = 0;
    wk->vel_y = 0x8C000;
    wk->acc_y = -0xA000;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
}

M2C_UNK ef_jmp_set(PLW *);
M2C_UNK pl_jump_sd();
void pl08_spc1();
void pl08_spc1(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd();
        ef_jmp_set(wk);
    }
    pl_char_move(wk);
}

void pl08_spc2();
void pl08_spc2(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->step += 1;
        pl_rate_clr(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x2F);
    }
}

extern void (*pl08_spe_tbl__1321[])();
void pl08_spe();
void pl08_spe(PLW *wk) {
    pl08_spe_tbl__1321[wk->step]();
}

void pl08_spe0(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    pl_char_set(wk, ANIM_KIND_SP, 0x34);
}

void pl08_spe1();
void pl08_spe1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = -0x30000;
        wk->acc_x = 0xE00;
        wk->vel_y = 0x70000;
        wk->acc_y = -0x7000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
            wk->acc_x = -wk->acc_x;
        }
    }
}

void pl08_spe2();
void pl08_spe2(PLW *wk) {
    pl_rate_add();
    if (wk->vel_y < 0) {
        if (land_pos_ck((s32) wk) == 1) {
            wk->step += 1;
            land_pos_set(wk);
            wk->air_flag = 0;
            pl_char_set(wk, ANIM_KIND_SP, 0x35);
            pl_land_sd(wk);
            ef_gr_set(wk, 0, 0);
        }
    }
    pl_char_move(wk);
}

extern void (*pl08_nage_tbl__1350[2])();
void pl08_nage();
void pl08_nage(PLW *wk) {
    pl08_nage_tbl__1350[wk->step](wk);
    if (wk->unk_1DA[2] == 0) {
        catch_hosei0(wk);
        return;
    }
    if (wk->frm_02 != 2) {
        catch_hosei0(wk);
        return;
    }
    catch_hosei1(wk);
}

void pl08_nage_int();
void pl08_nage_int(PLW *wk) {
    wk->step += 1;
    wk->unk_3C7 = 0;
    if ((u8) wk->unk_1F8[0] == 0) {
        if (wk->unk_1DA[2] == 0) {
            wk->unk_020 = 0;
            pl_char_set(wk, ANIM_KIND_SP, 0x30);
            wk->dir = (wk->dir + 1) & 1;
            wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
            return;
        }
        wk->unk_020 = 3;
        pl_char_set(wk, ANIM_KIND_SP, 0x31);
        return;
    }
    if (wk->unk_1DA[2] == 0) {
        wk->unk_020 = 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x32);
        return;
    }
    wk->unk_020 = 2;
    pl_char_set(wk, ANIM_KIND_SP, 0x33);
}

extern void (*pl08_nage_mov_tbl__1374[])();
void pl08_nage_mov();
void pl08_nage_mov(PLW *wk) {
    pl08_nage_mov_tbl__1374[wk->unk_020]();
}

extern void (*nage_bdrop_tbl__1379[2])();
void nage_bdrop();
void nage_bdrop(PLW *wk) {
    nage_bdrop_tbl__1379[(u8) wk->unk_3C7]();
}

void bdrop_mv00();
void bdrop_mv00(PLW *wk) {
    PLW *temp_s1;
    s8 temp_a0;
    s8 temp_a0_2;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 4) {
        wk->frm_03 = temp_a0 & ~4;
        catch_dm_calc(wk, 0x5F);
        pl_down2_sd(wk);
        pl_kick1_sd(temp_s1);
        ef_sp_gr_hit_set(wk, 0x40, 0);
    }
    temp_a0_2 = wk->frm_03;
    if (temp_a0_2 & 1) {
        wk->frm_03 = temp_a0_2 & ~1;
        wk->unk_3C7 += 1;
        catch_out(wk, 0x2D);
    }
}

void bdrop_mv01();
void bdrop_mv01(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        wk->dir = (wk->dir + 1) & 1;
        wk->opp_dir = ((s8) wk->opp_dir + 1) & 1;
    }
}

extern void (*nage_star_tbl__1401[2])();
void nage_star();
void nage_star(PLW *wk) {
    nage_star_tbl__1401[(u8) wk->unk_3C7]();
}

void star_mv00();
void star_mv00(PLW *wk) {
    if (wk->frm_03 == 1) {
        wk->unk_3C7 += 1;
        catch_out(wk, 0x2F);
    }
    pl_char_move(wk);
}

void star_mv01();
void star_mv01(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*nage_kure_tbl__1419[2])();
void nage_kure();
void nage_kure(PLW *wk) {
    nage_kure_tbl__1419[(u8) wk->unk_3C7]();
}

void kure_mv00();
void kure_mv00(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if (wk->frm_03 != 0) {
        wk->unk_3C7 += 1;
        catch_out(wk, 0x40);
        temp_s0->invuln_flag = 1;
    }
    pl_char_move(wk);
}

void kure_mv01();
void kure_mv01(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

extern void (*nage_kure2_tbl__1437[2])();
void nage_kure2();
void nage_kure2(PLW *wk) {
    nage_kure2_tbl__1437[(u8) wk->unk_3C7]();
}

void kure2_mv00();
void kure2_mv00(PLW *wk) {
    s8 temp_a0;
    s8 temp_a0_2;
    s8 temp_a0_3;

    pl_char_move(wk);
    temp_a0 = wk->frm_03;
    if (temp_a0 & 1) {
        wk->frm_03 = temp_a0 & ~1;
        catch_out(wk, 0x8B);
        ef_sp_gr_hit_set(wk, -0x50, 0);
    }
    temp_a0_2 = wk->frm_03;
    if (temp_a0_2 & 2) {
        wk->frm_03 = temp_a0_2 & ~2;
        ef_gr_set(wk, 0, 0);
        pl_land_sd(wk);
    }
    temp_a0_3 = wk->frm_03;
    if (temp_a0_3 & 4) {
        wk->frm_03 = temp_a0_3 & ~4;
        land_pos_set(wk);
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

void pl08_suki_sit();
void pl08_suki_sit(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_sit();
        return;
    }
    pl_char_move(wk);
}
