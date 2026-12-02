#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl22_special();
void pl22_K_nage1();
void vs14_appear0();
s32 efct22_set();
void pl22_init();
void em22_special();

void pl22_init(PLW *wk) {
    efct22_set();
}

static void pl22_win0(PLW *wk);
static void pl22_win1(PLW *wk);
static void pl22_win2(PLW *wk);
static void pl22_win3(PLW *wk);
void score_wait_wait(PLW *wk); /* UNVERIFIED signature */

void pl22_win(PLW *wk) {
    static void (*pl22_win_tbl[])(PLW *) = { pl22_win0, pl22_win1, pl22_win2, pl22_win3 };
    pl22_win_tbl[wk->step](wk);
}

static void pl22_win0(PLW *wk) {
    wk->step++;
    wk->dir = wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

static void pl22_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step++;
    }
    pl_char_move(wk);
}

static void pl22_win2(PLW *wk) {
    static u8 win_chr_tbl[16] = { 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3 };
    wk->step++;
    pl_char_set(wk, ANIM_KIND_SYS, win_chr_tbl[wk->win_pose] + 0x2C);
}

static void pl22_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl22_appear_tbl__66[])();
extern void (*vs14_appear_tbl__67[])();
void pl22_appear();
void pl22_appear(PLW *wk) {
    if (wk->opp->char_id == CHAR_MAI) {
        vs14_appear_tbl__67[wk->step]();
        return;
    }
    pl22_appear_tbl__66[wk->step]();
}

extern u8 pl22_ap_tbl[];
void pl22_appear0(PLW *wk);
void pl22_appear0(PLW *wk) {
    s8 temp_v1;

    temp_v1 = wk->opp->char_id;
    if (temp_v1 == 0x21) {
        wk->unk_021 = 0;
    } else if (temp_v1 == 9 || temp_v1 == 0x1D) {
        wk->unk_021 = 2;
    } else {
        if (wk->slot == Sys->unk_03B[0xD6]) {
            pl_to_normal();
            return;
        }
        wk->unk_021 = pl22_ap_tbl[Rnd() & 0xF];
    }
    wk->step += 1;
    if ((s32) (u8) wk->unk_021 > 2) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x24);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x51);
}

extern u8 pl22_ap_tbl0__92[3];
extern s16 pl22_ap_tbl1__93[3];
void pl22_appear1(PLW *wk);
void pl22_appear1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pl_char_move(wk);
        if ((s32) (u8) wk->unk_021 > 2) {
            wk->step = 3;
            return;
        }
        if (wk->frm_03 == 1) {
            wk->frm_03 = 0;
            wk->step += 1;
            wk->timer = pl22_ap_tbl1__93[(u8) wk->unk_021];
            CpSnd_pl_vo_Req(wk, (s32) pl22_ap_tbl0__92[(u8) wk->unk_021]);
        }
    }
}

void pl22_appear2();
void pl22_appear2(PLW *wk) {
    s16 temp_v0;

    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SYS, 0x52);
        return;
    }
    pl_char_move(wk);
}

void pl22_appear3();
void pl22_appear3(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 = 1;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        wk->step = 0;
        wk->unk_1B4[0] = 0;
        pl_char_set(wk, ANIM_KIND_SYS, 0);
        wk->unk_021 = 0;
        return;
    }
    pl_char_move(wk);
}

void vs14_appear0(PLW *wk) {
    wk->step += 1;
    pl_char_set(wk, ANIM_KIND_SYS, 0x50);
}

M2C_UNK pls22_set(PLW *, M2C_UNK, M2C_UNK);
void vs14_appear1(PLW *wk);
void vs14_appear1(PLW *wk)
{
  s32 temp_a2;
  s32 var_v0;
  s8 temp_v1;
  int new_var2;
  int new_var;
  if (Sys->unk_13F[3] == 0)
  {
    if (((s8) wk->frm_flags) < 0)
    {
      wk->step = 4;
      pl_char_set(wk, ANIM_KIND_SYS, 0x24);
      return;
    }
    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 != 0)
    {
      if (temp_v1 == 1)
      {
        var_v0 = 0;
      }
      else
      {
        var_v0 = 0x80;
      }
      temp_a2 = var_v0 & 0xFF;
      new_var2 = (temp_a2 + 1) & 0xFF;
      new_var = new_var2;
      pls22_set(wk, 3, temp_a2);
      pls22_set(wk, 3, new_var);
 wk->frm_03 = 0; }
  }
}

extern void (*pl22_nk_tbl__143[])();
extern void (*pl22_np_tbl__142[2])();
extern void (*pl22_sk_tbl__145[])();
extern void (*pl22_sp_tbl__144[2])();
void pl22_atck();
void pl22_atck(PLW *wk) {
    if ((u8) wk->unk_1F8[0] == 0) {
        wk->crouch = 0;
        if ((u8) wk->is_kick == 0) {
            pl22_np_tbl__142[wk->step]();
            return;
        }
        pl22_nk_tbl__143[wk->step]();
        return;
    }
    wk->crouch = 1;
    if ((u8) wk->is_kick == 0) {
        pl22_sp_tbl__144[wk->step]();
        return;
    }
    pl22_sk_tbl__145[wk->step]();
}

void pl_atck_nml();
void pl22_nml_p00();
void pl22_nml_p00(void *arg0, s32 arg1) {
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

void pl_atck_nml(s32, s32);
void pl22_nml_k00(void *arg0, M2C_UNK arg1);
void pl22_nml_k00(void *arg0, M2C_UNK arg1) {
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
        ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 3;
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x30) {
            var_a1 = 8;
        } else {
            var_a1 = 9;
        }
        break;
    case 2:
        if (M2C_FIELD(arg0, s16 *, 0x202) < 0x38) {
            var_a1 = 0xA;
        } else {
            var_a1 = 0xB;
            ((struct { s8 p[0x7]; s8 v; } *)arg0)->v = 2;
        }
        break;
    }
    pl_atck_nml((s32) arg0, var_a1);
}

void pl22_nml_k02();
void pl22_nml_k02(PLW *wk) {
    pl_atck_move();
    if ((wk->frm_03 != 0) && (wk->hit_flag != 0)) {
        pl_char_set(wk, ANIM_KIND_NML, 0x1E);
        wk->frm_03 = 0;
    }
}

void pl22_nml_k03();
void pl22_nml_k03(PLW *wk) {
    pl_atck_move();
    if ((wk->frm_03 != 0) && (wk->hit_flag != 0)) {
        pl_char_set(wk, ANIM_KIND_NML, 0x1F);
        wk->frm_03 = 0;
    }
}

void pl22_sit_p00();
void pl22_sit_p00(s32 a0) {
    u8 temp_v1;

    M2C_FIELD(a0, s8 *, 7) = (s8) (M2C_FIELD(a0, s8 *, 7) + 1);
    temp_v1 = M2C_FIELD(a0, u8 *, 0x142);
    if (temp_v1 == 0) {
        pl_atck_nml(a0, NML_ANIM_CROUCH_LP);
        return;
    }
    if (temp_v1 == 1) {
        pl_atck_nml(a0, NML_ANIM_CROUCH_MP);
        return;
    }
    pl_atck_nml(a0, NML_ANIM_CROUCH_HP);
}

void pl22_sit_k00();
void pl22_sit_k00(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    if (temp_v1 == 0) {
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_LK);
        return;
    }
    if (temp_v1 == 1) {
        pl_atck_nml((s32) wk, NML_ANIM_CROUCH_MK);
        return;
    }
    pl_atck_nml((s32) wk, NML_ANIM_CROUCH_HK);
    wk->step = 2;
    wk->vel_x = 0x80000;
    wk->acc_x = -0x6000;
    ef_smoke_dash_set(wk, (u8) wk->dir);
}

M2C_UNK pl_rate_dir_x(PLW *);
void pl22_sit_k02();
void pl22_sit_k02(PLW *wk) {
    pl_atck_move();
    if ((wk->frm_03 != 0) && (wk->vel_x > 0)) {
        pl_rate_dir_x(wk);
    }
}

void pl22_jatck_set(PLW *wk);
void pl22_jatck_set(PLW *wk) {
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
                pl_atck_nml((s32) wk, (s32) 0x12);
                break;
            case 1:
                pl_atck_nml((s32) wk, (s32) 0x13);
                break;
            case 2:
                pl_atck_nml((s32) wk, (s32) 0x14);
                break;
            }
        } else {
            temp_a1_2 = wk->strength;
            switch (temp_a1_2) {
            case 0:
                pl_atck_nml((s32) wk, (s32) 0x15);
                break;
            case 1:
                pl_atck_nml((s32) wk, (s32) 0x16);
                break;
            case 2:
                pl_atck_nml((s32) wk, (s32) 0x17);
                break;
            }
        }
    } else if ((u8) wk->is_kick == 0) {
        temp_a1_3 = wk->strength;
        switch (temp_a1_3) {
        case 0:
            pl_atck_nml((s32) wk, (s32) 0x18);
            break;
        case 1:
            pl_atck_nml((s32) wk, (s32) 0x19);
            break;
        case 2:
            pl_atck_nml((s32) wk, (s32) 0x1A);
            break;
        }
    } else {
        temp_a1_4 = wk->strength;
        switch (temp_a1_4) {
        case 0:
            pl_atck_nml((s32) wk, (s32) 0x1B);
            break;
        case 1:
            pl_atck_nml((s32) wk, (s32) 0x1C);
            break;
        case 2:
            pl_atck_nml((s32) wk, (s32) 0x1D);
            break;
        }
    }
}

static s32 cmd_baku_ck(s32 arg0);
s32 cmd_gc22_ck();
static s32 cmd_kakato_ck(s32 arg0);
s32 cmd_provoke_ck_00237070(s32);
static s32 cmd_slash_ck(s32 arg0);
static s32 cmd_sp_cyclone_ck(s32 arg0);
static s32 cmd_sp_ranbu_ck(s32 arg0);
static s32 cmd_sp_upper_ck();
static s32 cmd_tiger_ck(s32 arg0);
static s32 cmd_upper_ck_00236E20(s32 arg0);
void pl22_special_ck();
void pl22_special_ck(s32 arg0) {
    if ((cmd_sp_upper_ck() == 0) && (cmd_sp_ranbu_ck(arg0) == 0) && (cmd_sp_cyclone_ck(arg0) == 0) && (cmd_tiger_ck(arg0) == 0) && (cmd_upper_ck_00236E20(arg0) == 0) && (cmd_slash_ck(arg0) == 0) && (cmd_kakato_ck(arg0) == 0) && (cmd_baku_ck(arg0) == 0) && (cmd_provoke_ck_00237070(arg0) == 0)) {
        cmd_gc22_ck(arg0);
    }
}

static s32 cmd_sp_upper_ck(PLW *wk) {
    s8 *cmd = wk->unk_2D8;
    if (cmd_236236p_check(wk, cmd) == 1 && super_ck(wk) == 1 && wk->shell_cnt == 0 && super_ok_ck(wk) == 1) {
        pl_super_set(wk);
        wk->sp_id = SP_JOE_SCREW_UPPER;
        wk->dir = wk->opp_dir;
        wk->atck_flag = 1;
        combo_punch(wk, cmd);
        return 1;
    }
    return 0;
}

static s32 cmd_sp_ranbu_ck(s32 arg0) {
    s8 *temp_s0;

    temp_s0 = (void *) (arg0 + 0x2E0);
    if (cmd_2363214p_check((PLW *) arg0, temp_s0) == 1) {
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

s32 cmd_214214p_check(PLW *, s8 *);
s32 super3_ck(s32);
void pl_com_all_clr(s32, s32);
static s32 cmd_sp_cyclone_ck(s32 arg0) {
    u8 temp_a1;

    if (cmd_214214p_check((PLW *) arg0, (s8 *) (arg0 + 0x300)) == 1) {
        if ((super3_ck(arg0) == 1) && (super_ok_ck((PLW *) arg0) == 1)) {
            pl_super_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 8;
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

static s32 cmd_tiger_ck(s32 arg0) {
    void *temp_s0 = (void *) (arg0 + 0x2C0);

    if (cmd_623k_check((void *) arg0, temp_s0) == 1) {
        if (pl_sp_ok_ck((void *) arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_kick((PLW *) arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 cmd_upper_ck_00236E20(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C8);
    if (cmd_41236p_check((PLW *)arg0, temp_s0) == 1) {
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

static s32 cmd_slash_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_16k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_kakato_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2F8);
    if (cmd_214k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 cmd_baku_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2F0);
    if (rapid_p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x6;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

s32 cmd_start_check();
s32 cmd_provoke_ck_00237070(s32 arg0) {
    if (cmd_start_check() == 1) {
        if (pl_sp_ok_ck(arg0) == 1) {
            pl_special_set((PLW *) arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 5;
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
s32 cmd_gc22_ck(s32 arg0) {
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

s32 em22_special_ck(PLW *wk);
s32 em22_special_ck(PLW *wk) {
    u16 temp_v0;
    temp_v0 = (u16) wk->sp_id;
    switch (temp_v0) {
    case 5:
        wk->atck_flag = 0;
    case 0: case 2:
        return 1;
    case 1:
        if (wk->shell_cnt != 0) goto zero;
        return 1;
    case 3:
        if (wk->shell_cnt != 0) goto zero;
        return em_super_ck();
    case 4:
        return em_super_ck();
    case 8:
        if (wk->shell_cnt != 0) goto zero;
        return em_super3_ck();
    case 6: case 7: default:
    zero:
        return 0;
    }
}

void em22_special(PLW *wk) {
    pl22_special(wk);
}

extern void (*pl22_sp_tbl__411[])();
void pl22_special(PLW *wk) {
    pl22_sp_tbl__411[(u16) wk->sp_id]();
}

extern void (*pl22_sp0_tbl__416[])();
void pl22_sp0();
void pl22_sp0(PLW *wk) {
    pl22_sp0_tbl__416[wk->step]();
}

void pl22_sp00();
void pl22_sp00(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    temp_v1 = wk->strength;
    if (temp_v1 == 0) {
        wk->vel_x = 0x40000;
        wk->vel_y = 0x50000;
    } else if (temp_v1 == 1) {
        wk->vel_x = 0x60000;
        wk->vel_y = 0x70000;
    } else {
        wk->vel_x = 0x80000;
        wk->vel_y = 0x90000;
    }
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 5);
}

void pl22_sp01();
void pl22_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    }
}

void pl22_sp02();
void pl22_sp02(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_x <= 0) {
        wk->step += 1;
        wk->frm_03 = 0;
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

void pl22_sp03();
void pl22_sp03(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->frm_time = 1;
        pl_char_move(wk);
        return;
    }
    if ((wk->frm_03 == 0) && (wk->vel_y < 0)) {
        pl_char_move(wk);
    }
}

extern void (*pl22_sp1_tbl__456[2])();
void pl22_sp1();
void pl22_sp1(PLW *wk) {
    pl22_sp1_tbl__456[wk->step]();
}

void pl22_sp10();
void pl22_sp10(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 2);
}

void pl22_sp11(PLW *wk);
void pl22_sp11(PLW *wk) {
    s8 temp_v1;

    pl_char_move(wk);
    temp_v1 = wk->frm_03;
    if (temp_v1 != 0) {
        if ((s8) temp_v1 == 2) {
            wk->frm_03 = 0;
            pshl22_set(wk, 7);
            (*(u8 *)&wk->shell_cnt)++;
        } else {
            wk->frm_03 = 0;
            pshl22_set(wk, 0);
            (*(u8 *)&wk->shell_cnt)++;
        }
    }
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
    }
}

extern void (*pl22_sp2_tbl__477[])();
void pl22_sp2();
void pl22_sp2(PLW *wk) {
    pl22_sp2_tbl__477[wk->step]();
}

void pl22_sp20();
void pl22_sp20(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->air_flag = 1;
    wk->unk_196[2] = 1;
    ef_jmp_set(wk);
    temp_v1 = wk->strength;
    if (temp_v1 == 0) {
        wk->vel_x = 0x70000;
        wk->vel_y = 0xA000;
    } else if (temp_v1 == 1) {
        wk->vel_x = 0x80000;
        wk->vel_y = 0xB000;
    } else {
        wk->vel_x = 0x90000;
        wk->vel_y = 0x10000;
    }
    wk->acc_x = 0;
    wk->acc_y = -0x1000;
    rate_x_dir(wk);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 8);
}

void pl22_sp21();
void pl22_sp21(PLW *wk) {
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
    }
    pl_char_move(wk);
}

void pl22_sp22(PLW *wk);
void pl22_sp22(PLW *wk) {
    PLW *temp_s1;
    s32 var_v1;

    temp_s1 = wk->opp;
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step = 4;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
        return;
    }
    var_v1 = wk->pos_x - temp_s1->pos_x;
    var_v1 = (var_v1 < 0) ? -var_v1 : var_v1;
    if ((s16) var_v1 < 0x70) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

void pl22_sp23();
void pl22_sp23(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
    }
    if (wk->frm_03 == 0) {
        pl_char_move(wk);
    }
}

extern void (*pl22_sp3_tbl__524[])();
void pl22_sp3();
void pl22_sp3(PLW *wk) {
    pl22_sp3_tbl__524[wk->step]();
}

M2C_UNK combo_calc();
void pl22_sp30();
void pl22_sp30(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xB);
}

void pl22_sp31();
void pl22_sp31(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0, 0x3A);
    }
    pl_char_move(wk);
}

M2C_UNK shl_super_time_set(PLW *);
void pl22_sp32();
void pl22_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
    }
}

void pl22_sp33(PLW *wk);
void pl22_sp33(PLW *wk) {
    s8 temp_v1;
    s8 temp_v1_2;

    pl_char_move(wk);
    temp_v1 = (s8) wk->frm_flags;
    if (temp_v1 < 0) {
        pl_to_normal(wk);
        return;
    }
    if (temp_v1 == 0) {
        temp_v1_2 = wk->frm_03;
        if (temp_v1_2 != 0) {
            if ((s8) temp_v1_2 == 1) {
                wk->frm_03 = 0;
                pshl22_set(wk, (wk->strength + 1) & 0xFF);
                (*(u8 *)&wk->shell_cnt)++;
            } else {
                wk->frm_03 = 0;
                pshl22_set(wk, (wk->strength + 4) & 0xFF);
                (*(u8 *)&wk->shell_cnt)++;
            }
        }
    }
}

extern void (*pl22_sp4_tbl__561[])();
void pl22_sp4();
void pl22_sp4(PLW *wk) {
    pl22_sp4_tbl__561[wk->step]();
}

void pl22_sp40();
void pl22_sp40(PLW *wk) {
    wk->step += 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x22);
}

void pl22_sp41();
void pl22_sp41(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, -0x30, 0x30);
    }
}

void pl22_sp42(PLW *wk);
void pl22_sp42(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->timer = wk->strength + 1;
        wk->vel_x = (wk->dir == 0) ? -0x28000 : 0x28000;
        wk->acc_x = 0;
    }
}

void pl22_sp43();
void pl22_sp43(PLW *wk) {
    s16 temp_v1;

    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x25);
        }
    } else {
        pl_rate_add_x(wk);
    }
}

s32 pshl22_set(PLW *, M2C_UNK);
void pl22_sp44(PLW *wk);
void pl22_sp44(PLW *wk) {
    s32 var_v0;
    s8 temp_a0;
    s8 temp_v1;
    u8 temp_v0;

    pl_char_move(wk);
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir == 0) {
            wk->pos_x -= temp_a0;
        } else {
            wk->pos_x += temp_a0;
        }
    }
    temp_v1 = wk->frm_03;
    if (temp_v1 != 0) {
        if (temp_v1 == 2) {
            var_v0 = 9;
        } else {
            var_v0 = 8;
        }
        pshl22_set(wk, var_v0 & 0xFF);
        wk->frm_03 = 0;
        wk->shell_cnt += 1;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->air_flag = 1;
        temp_v0 = wk->strength;
        if (temp_v0 == 0) {
            wk->vel_x = 0x50000;
            wk->vel_y = 0x60000;
        } else if (temp_v0 == 1) {
            wk->vel_x = 0x68000;
            wk->vel_y = 0x78000;
        } else {
            wk->vel_x = 0x80000;
            wk->vel_y = 0x90000;
        }
        wk->acc_x = -0x8000;
        wk->acc_y = -0x6000;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2B);
    }
}

M2C_UNK ef_jmp_set(PLW *);
M2C_UNK pl_jump_sd(PLW *);
void pl22_sp45();
void pl22_sp45(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    }
}

void pl22_sp46();
void pl22_sp46(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    pl_rate_dir(wk);
    if (wk->vel_x <= 0) {
        wk->step += 1;
        wk->vel_x = 0;
        wk->acc_x = 0;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2E);
        temp_s0->juggle_cnt = 0;
    }
}

void pl22_sp47();
void pl22_sp47(PLW *wk) {
    pl_char_move(wk);
    pl_rate_dir(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        pls22_set(wk, 4, 0);
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->atck_flag = 0;
        wk->air_flag = 0;
        land_pos_set(wk);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x35);
    }
}

extern void (*pl22_sp5_tbl__643[2])();
void pl22_sp5();
void pl22_sp5(PLW *wk) {
    pl22_sp5_tbl__643[wk->step]();
}

M2C_UNK provoke_gauge_up();
void pl22_sp50();
void pl22_sp50(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    pl_char_set(wk, ANIM_KIND_SP, 0xE);
}

extern void (*pl22_sp6_tbl__652[])();
void pl22_sp6();
void pl22_sp6(PLW *wk) {
    pl22_sp6_tbl__652[wk->step]();
}

extern struct { s32 a; s32 b; } sp6_spd_tbl__657[];
void pl22_sp60();
void pl22_sp60(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    wk->vel_x = sp6_spd_tbl__657[wk->strength].a;
    wk->acc_x = sp6_spd_tbl__657[wk->strength].b;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x19);
}

void pl22_sp61();
void pl22_sp61(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->timer = 0x10;
            M2C_FIELD(wk, s16 *, 0x3C0) = 0x100;
block_11:
            break;
        case 1:
            wk->timer = 0xE;
            M2C_FIELD(wk, s16 *, 0x3C0) = 0x200;
            goto block_11;
        case 2:
            wk->timer = 0xC;
            M2C_FIELD(wk, s16 *, 0x3C0) = 0x400;
            goto block_11;
        }
        wk->unk_3C4 = 0;
        wk->unk_3C5[0] = 6;
    }
}

void pl22_sp62(PLW *wk);
void pl22_sp62(PLW *wk) {
    PLW *em;
    u16 lv;
    u8 *p;
    u8 *p2;
    u8 *q;
    s8 *q5;
    s16 t;

    em = wk->opp;
    pl_char_move(wk);
    if (wk->vel_x > 0) {
        pl_rate_dir_x(wk);
    } else {
        pl_rate_clr_x(wk);
    }
    if (wk->is_cpu != 0) {
        if ((u32) (Rnd() & 0x1F) < (u8) wk->em_level) {
            M2C_FIELD(wk, u16 *, 0x3C2) = 0x400;
        } else {
            M2C_FIELD(wk, u16 *, 0x3C2) = 0;
        }
    } else {
        M2C_FIELD(wk, u16 *, 0x3C2) = (s16) wk->lever2_trg & 0x700;
    }
    if (em->vital < 0) {
        M2C_FIELD(wk, u16 *, 0x3C2) = 0;
    }
    p = wk->unk_3C0;
    p2 = (u8 *)((u32)p + 2);
    lv = M2C_FIELD(wk, u16 *, 0x3C2);
    if (lv == 0) {
        t = wk->timer;
        wk->timer = t - 1;
        if (t == 0) {
            wk->step += 1;
            switch (M2C_FIELD(wk, u16 *, 0x3C0)) {
            case 0x100:
                pl_char_set(wk, ANIM_KIND_SP, 0x1F);
                break;
            case 0x200:
                pl_char_set(wk, ANIM_KIND_SP, 0x20);
                break;
            case 0x400:
                pl_char_set(wk, ANIM_KIND_SP, 0x21);
                break;
            }
        }
    } else if (wk->unk_3C5[0] != 0) {
        switch (lv & 0xFFFF) {
        case 0x100:
            wk->timer = 0x10;
            break;
        case 0x200:
            wk->timer = 0xE;
            break;
        case 0x400:
            wk->timer = 0xC;
            break;
        }
        wk->unk_3C4 = 1;
        M2C_FIELD(wk, u16 *, 0x3C0) = *(u16 *)p2;
    }
    if ((s8) wk->frm_flags < 0) {
        q = wk->unk_3C0;
        p2 = (u8 *)((u32)q + 4);
        if (wk->unk_3C4 != 0) {
            q5 = (s8 *)((u32)q + 5);
            *p2 = 0;
            if (wk->unk_3C5[0] != 0) {
                *q5 -= 1;
            }
            switch (M2C_FIELD(wk, u16 *, 0x3C0)) {
            case 0x100:
                pl_char_set(wk, ANIM_KIND_SP, 0x1C);
                break;
            case 0x200:
                pl_char_set(wk, ANIM_KIND_SP, 0x1D);
                break;
            case 0x400:
                pl_char_set(wk, ANIM_KIND_SP, 0x1E);
                break;
            }
        }
    }
}

void pl22_sp63();
void pl22_sp63(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
    }
    pl_char_move(wk);
}

extern void (*pl22_sp7_tbl__722[])();
void pl22_sp7();
void pl22_sp7(PLW *wk) {
    pl22_sp7_tbl__722[wk->step]();
}

void pl22_sp70();
void pl22_sp70(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x13);
}

void pl22_sp71();
void pl22_sp71(PLW *wk) {
    u8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        temp_a0 = wk->strength;
        switch (temp_a0) {                          /* irregular */
        case 0:
            wk->vel_x = 0x40000;
            wk->vel_y = 0x6C000;
            wk->acc_y = -0x7000;
block_11:
            break;
        case 1:
            wk->vel_x = 0x50000;
            wk->vel_y = 0x70000;
            wk->acc_y = -0x8000;
            goto block_11;
        case 2:
            wk->vel_x = 0x60000;
            wk->vel_y = 0x78000;
            wk->acc_y = -0x8000;
            goto block_11;
        }
        wk->acc_x = 0;
        if (wk->dir == 0) {
            wk->vel_x = -wk->vel_x;
        }
    }
}

void pl22_sp72();
void pl22_sp72(PLW *wk) {
    pl_rate_add();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x16);
        return;
    }
    pl_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        pls22_set(wk, 4, 0);
    }
}

extern void (*pl22_sp8_tbl__752[])();
void pl22_sp8();
void pl22_sp8(PLW *wk) {
    pl22_sp8_tbl__752[wk->step]();
}

void pl22_sp80();
void pl22_sp80(PLW *wk) {
    wk->step += 1;
    wk->strength = 2;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x31);
}

void pl22_sp81();
void pl22_sp81(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0, 0x3A);
    }
    pl_char_move(wk);
}

void pl22_sp82();
void pl22_sp82(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        shl_super_time_set(wk);
        wk->invuln_timer += 4;
    }
}

M2C_UNK pls22_cyc_set(PLW *, M2C_UNK);
void pl22_sp83();
void pl22_sp83(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 1) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->timer = 0x58;
        if (pshl22_set(wk, 0xB) != 0) {
            wk->shell_cnt += 1;
        }
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        pls22_cyc_set(wk, 0);
    }
}

void pl22_sp84();
void pl22_sp84(PLW *wk) {
    PLW *temp_v1;
    s16 temp_v1_2;

    temp_v1 = wk->shell;
    if ((temp_v1 == 0) || (temp_v1->hitstop2 == 0)) {
        pl_char_move(wk);
        temp_v1_2 = wk->timer - 1;
        wk->timer = temp_v1_2;
        if (((s16) temp_v1_2 <= 0) && (wk->shell == 0)) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x32);
        }
    }
}

extern void (*pl22_sp9_tbl__794[])();
void pl22_sp9();
void pl22_sp9(PLW *wk) {
    pl22_sp9_tbl__794[wk->step]();
}

void pl22_sp90();
void pl22_sp90(PLW *wk) {
    wk->step += 1;
    wk->vel_x = 0x60000;
    wk->vel_y = 0x70000;
    wk->acc_x = -0x8000;
    wk->acc_y = -0x6000;
    pl_char_set(wk, ANIM_KIND_SP, 0x33);
}

void pl22_sp91();
void pl22_sp91(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 == 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_jump_sd(wk);
        ef_jmp_set(wk);
    }
}

M2C_UNK pl_rate_dir();
void pl22_sp92();
void pl22_sp92(PLW *wk) {
    pl_rate_dir();
    if (wk->vel_x <= 0) {
        wk->step += 1;
        pl_char_move(wk);
    }
}

void pl22_sp93();
void pl22_sp93(PLW *wk) {
    pl_rate_add_y();
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->atck_flag = 0;
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        wk->frm_time = 1;
        pl_char_move(wk);
    }
}

extern void (*pl22_K_nage_tbl__826[])();
extern void (*pl22_nage_tbl__825[])();
void pl22_nage();
void pl22_nage(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        pl22_nage_tbl__825[wk->step]();
    } else {
        pl22_K_nage_tbl__826[wk->step]();
    }
    catch_hosei0(wk);
}

void pl22_nage0();
void pl22_nage0(PLW *wk) {
    wk->step += 1;
    wk->dir ^= 1;
    pl_char_set(wk, ANIM_KIND_SP, 0);
}

void pl22_nage1();
void pl22_nage1(PLW *wk) {
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x15);
        return;
    }
    pl_char_move(wk);
}

void pl22_nage2();
void pl22_nage2(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->dir ^= 1;
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
}

void pl22_K_nage0();
void pl22_K_nage0(PLW *wk) {
    wk->step += 1;
    wk->wait_timer = 0xB4;
    wk->timer = 0;
    wk->timer2 = 0;
    pl_char_set(wk, ANIM_KIND_SP, 1);
    pl22_K_nage1(wk);
}

void pl22_K_nage1(PLW *wk) {
    PLW *temp_s1;
    s16 temp_v0;

    temp_s1 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        ef_phit_set(wk, -0x50, 0x40);
        temp_v0 = wk->timer;
        if (temp_v0 == 0) {
            wk->timer = temp_v0 + 1;
            catch_dm_calc3(wk, 0x21);
        } else {
            catch_dm_calc3(wk, 0x22);
        }
        if ((temp_s1->vital <= 0) || (wk->timer2 != 0)) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, 0x12);
            return;
        }
        goto block_9;
    }
block_9:
    pl_furi_check(wk);
    if ((wk->timer != 0) && (pl_nige_check(wk, temp_s1) == 1)) {
        wk->timer2 = 1;
    }
}

void pl22_K_nage2(PLW *wk);
void pl22_K_nage2(PLW *wk) {
    u32 temp_a1;
    s8 temp_a2;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        catch_out(wk, 0x16);
        ef_phit_set(wk, -0x67, 0x46);
    }
    if ((s8) wk->frm_flags < 0) {
        temp_a2 = wk->dir;
        temp_a1 = (temp_a2 == 0) ? -0x20 : 0x20;
        wk->pos_x += (s16) temp_a1;
        pl_to_normal(wk, temp_a1, temp_a2);
    }
}
