#include "common.h"
#include "plw.h"
#include "m2c.h"
void pl1b_jatck01();
void pl1b_special();
extern void (*pl1b_sp0_tbl__478[])();
void pl1b_sp0();
void pl1b_win0();
void pl1b_sp90();
void pl1b_win3();
void em1b_special();

extern s8 stage_type;
void pl1b_init();
void pl1b_init(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    efct1b_set();
    if (temp_s0->char_id == CHAR_KYO) {
        if (stage_type != 1) {
            if (stage_type == 2) {
                goto block_4;
            }
        } else {
block_4:
            pls1b_set(wk, 7);
        }
    }
}

extern void (*pl1b_win_tbl__47[])();
void pl1b_win();
void pl1b_win(PLW *wk) {
    pl1b_win_tbl__47[wk->step]();
}

void pl1b_win0(PLW *wk) {
    wk->step += 1;
    wk->dir = (s8) wk->opp_dir;
    pl_char_set(wk, ANIM_KIND_SYS, 0);
}

void pl1b_win1();
void pl1b_win1(PLW *wk) {
    if (Sys->unk_125 == 0) {
        wk->step += 1;
    }
    pl_char_move(wk);
}

extern u8 win_chr_tbl__62_0038F710[];
void pl1b_win2();
void pl1b_win2(PLW *wk) {
    PLW *temp_a1;
    u8 temp_a0;
    u8 temp_v1;

    temp_a1 = wk->opp;
    wk->step += 1;
    if ((u8) temp_a1->unk_1E1[0] == 1) {
        wk->win_pose = 3;
    } else if (wk->win_pose == 3) {
        wk->win_pose = 0;
    }
    if (temp_a1->char_id == CHAR_KSK) {
        wk->win_pose = 1;
        pl_speech(wk, 6);
    } else {
        temp_v1 = *((u8 *)win_chr_tbl__62_0038F710 + wk->win_pose);
        if (temp_v1 != 1) {
            if (temp_v1 == 4) {
                goto block_9;
            }
        } else {
block_9:
            CpSnd_pl_vo_Req(wk, 0x13);
        }
    }
    pl_char_set(wk, ANIM_KIND_SYS, *((u8 *)win_chr_tbl__62_0038F710 + wk->win_pose) + 0x2C);
    temp_a0 = *((u8 *)win_chr_tbl__62_0038F710 + wk->win_pose);
    if (temp_a0 != 2) {
        if (temp_a0 == 5) {
            goto block_13;
        }
    } else {
block_13:
        pls1b_set(wk, 4);
    }
}

void pl1b_win3(PLW *wk) {
    score_wait_wait(wk);
}

extern void (*pl1b_appear_tbl__87[2])();
void pl1b_appear();
void pl1b_appear(PLW *wk) {
    pl1b_appear_tbl__87[wk->step]();
}

void pl1b_appear0();
void pl1b_appear0(PLW *wk) {
    PLW *temp_a1;
    s8 temp_v1;

    temp_a1 = wk->opp;
    wk->step += 1;
    temp_v1 = temp_a1->char_id;
    if ((temp_v1 == 0x10) || (temp_v1 == 0x25)) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x50);
        wk->timer = 0x3E;
        return;
    }
    if ((u8) temp_a1->unk_1E1[0] == 1) {
        pl_char_set(wk, ANIM_KIND_SYS, 0x51);
        return;
    }
    if (wk->slot == Sys->unk_03B[0xD6]) {
        pl_to_normal();
        return;
    }
    pl_char_set(wk, ANIM_KIND_SYS, 0x24);
}

void pl1b_appear1();
void pl1b_appear1(PLW *wk) {
    s16 temp_v1;
    PLW *hp_opp = wk->opp;

    if (Sys->unk_13F[3] == 0) {
        if ((s8) wk->frm_flags < 0) {
            wk->routine_0 = 1;
            wk->routine_1 = 0;
            wk->routine_2 = 0;
            wk->step = 0;
            wk->timer = 0;
            wk->unk_1B4[0] = 0;
            pl_char_set(wk, ANIM_KIND_SYS, 0);
            return;
        }
        if (hp_opp->char_id == CHAR_KSK) {
            temp_v1 = wk->timer;
            if (temp_v1 == 0) {
                pl_char_move(wk);
                if (wk->frm_03 == 1) {
                    wk->frm_03 = 0;
                    pl_speech(wk, 5);
                }
            } else {
                wk->timer = temp_v1 - 1;
            }
        } else {
            pl_char_move(wk);
            if (wk->frm_03 == 1) {
                wk->frm_03 = 0;
                pl_speech(wk, 0);
            }
        }
    }
}

extern void (*pl1b_jatck_tbl__129[])();
extern void (*pl1b_nk_tbl__126[])();
extern void (*pl1b_np_tbl__125[2])();
extern void (*pl1b_sk_tbl__128[2])();
extern void (*pl1b_sp_tbl__127[2])();
void pl1b_atck(PLW *wk);
void pl1b_atck(PLW *wk) {
    u8 temp_a1;

    temp_a1 = (u8) wk->unk_1F8[0];
    if (temp_a1 == 0) {
        wk->crouch = 0;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl1b_np_tbl__125[wk->step](wk);
            return;
        }
        pl1b_nk_tbl__126[wk->step](wk);
    } else if (temp_a1 == 1) {
        wk->crouch = 1;
        if ((u8) wk->unk_1F8[1] == 0) {
            pl1b_sp_tbl__127[wk->step](wk);
            return;
        }
        pl1b_sk_tbl__128[wk->step](wk);
    } else if (temp_a1 == 2) {
        pl1b_jatck_tbl__129[wk->step](wk);
    }
}

void pl1b_nml_p00();
void pl1b_nml_p00(void *arg0, s32 arg1) {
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

void pl1b_nml_k00(PLW *wk);
void pl1b_nml_k00(PLW *wk) {
    s32 saved_reg_s0;
    M2C_UNK var_s0;
    u16 temp_v1;
    u8 temp_a1;

    var_s0 = saved_reg_s0;
    wk->step += 1;
    temp_a1 = wk->strength;
    switch (temp_a1) {
    case 0:
        if (wk->target_dist < 0x30) {
            var_s0 = 6;
        } else {
            var_s0 = 7;
        }
        break;
    case 1:
        if (wk->lever_act & 4) {
            wk->step = 3;
            wk->vel_x = 0x30000;
            wk->acc_x = -0x1800;
            rate_x_dir(wk);
            var_s0 = 0x20;
        } else {
            if (wk->target_dist < 0x32) {
                var_s0 = 8;
            } else {
                var_s0 = 9;
            }
        }
        break;
    case 2:
        if (wk->target_dist < 0x34) {
            var_s0 = 0xA;
        } else {
            wk->step = 2;
            temp_v1 = wk->lever_act;
            var_s0 = 0xB;
            if (temp_v1 & 8) {
                wk->vel_x = -0x30000;
                wk->acc_x = 0x1800;
            } else if (temp_v1 & 4) {
                wk->vel_x = 0x30000;
                wk->acc_x = -0x1800;
            } else {
                wk->vel_x = 0;
                wk->acc_x = 0;
            }
            rate_x_dir(wk);
        }
        break;
    }
    pl_atck_nml(wk, var_s0);
}

void pl1b_nml_k02();
void pl1b_nml_k02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 == 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
}

void pl1b_nml_k03();
void pl1b_nml_k03(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        pl_to_normal(wk);
        return;
    }
    if (wk->frm_03 != 0) {
        pl_rate_add_x(wk);
    }
    pl_char_move(wk);
    pl_at_mv_x(wk);
}

void pl1b_sit_p00();
void pl1b_sit_p00(PLW *wk) {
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

void pl1b_sit_k00();
void pl1b_sit_k00(PLW *wk) {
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

void pl1b_jatck00();
void pl1b_jatck00(PLW *wk) {
    wk->step += 1;
    wk->vel_y = -0x40000;
    wk->acc_y = 0;
    wk->acc_x = 0;
    if (wk->dir != 0) {
        wk->vel_x = 0x40000;
    } else {
        wk->vel_x = -0x40000;
    }
    pl1b_jatck01(wk);
}

void pl1b_jatck01(PLW *wk) {
    if (wk->frm_03 == 0) {
        pl_rate_add();
    }
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->crouch = 0;
        land_pos_set(wk);
        wk->air_flag = 0;
        wk->atck_flag = 0;
        M2C_FIELD(wk, s16 *, 0x204) = 0;
        wk->unk_1DE[1] = 0;
        pl_com_clr(&wk->unk_258[0x10]);
        pl_to_clr(wk);
        if (wk->jump_type == -1) {
            wk->jump_type = 0;
            wk->wait_timer = 7;
        } else {
            wk->jump_type = 0;
            wk->wait_timer = 0;
        }
        wk->atck_flag = 0;
        pl_char_set(wk, ANIM_KIND_NML, 0x1F);
        pl_land_sd(wk);
        ef_gr_set(wk, 0, 0);
        return;
    }
    pl_char_move(wk);
}

void pl1b_jatck02();
void pl1b_jatck02(PLW *wk) {
    struct { s8 p[0x1fc]; s16 v; } *fa_wk_1FC;
    s16 temp_v1;

    fa_wk_1FC = (void *)wk;
    temp_v1 = fa_wk_1FC->v;
    if (temp_v1 != 0) {
        fa_wk_1FC->v = (s16) (temp_v1 - 1);
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        if (pl_sit_ck() == 1) {
            pl_to_sit(wk);
            return;
        }
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1b_jatck_set(PLW *wk);
void pl1b_jatck_set(PLW *wk)
{
  u8 temp_a3;
  wk->step = 3;
  temp_a3 = wk->strength;
  if ((((temp_a3 == 2) && (((u8) wk->is_kick) != 0)) && (wk->lever_act & 2)) && ((wk->ground_y + 0x50) < wk->pos_y))
  {
    wk->unk_1F8[0] = 2;
    wk->routine_0 = 1;
    wk->routine_1 = 0;
    wk->routine_2 = 5;
    wk->step = 0;
    if (wk->dir == 0)
    {
      wk->pos_x = wk->pos_x - 0x20;
    }
    else
    {
      wk->pos_x = wk->pos_x + 0x20;
    }
    pl_atck_nml(wk, 0x1E);
    return;
  }
  if (wk->unk_022 == 0)
  {
    if (((u8) wk->is_kick) == 0)
    {
      switch (temp_a3)
      {
        case 0:
          pl_atck_nml(wk, NML_ANIM_NJUMP_LP);
          return;

        case 1:
          pl_atck_nml(wk, NML_ANIM_NJUMP_MP);
          return;

        case 2:
          pl_atck_nml(wk, NML_ANIM_NJUMP_HP);
          return;

      }

    }
    else
    {
      switch (temp_a3)
      {
        case 0:
          pl_atck_nml(wk, NML_ANIM_NJUMP_LK);
          return;

        case 1:
          pl_atck_nml(wk, NML_ANIM_NJUMP_MK);
          return;

        case 2:
          pl_atck_nml(wk, NML_ANIM_NJUMP_HK);
          return;

      }

    }
  }
  else
    if (((u8) wk->is_kick) == 0)
  {
    switch (temp_a3)
    {
      case 0:
        pl_atck_nml(wk, NML_ANIM_DJUMP_LP);
        return;

      case 1:
        pl_atck_nml(wk, NML_ANIM_DJUMP_MP);
        return;

      case 2:
        pl_atck_nml(wk, NML_ANIM_DJUMP_HP);
        return;

    }

  }
  else
  {
    switch (temp_a3)
    {
      case 0:
        pl_atck_nml(wk, NML_ANIM_DJUMP_LK);
        return;

      case 1:
        pl_atck_nml(wk, NML_ANIM_DJUMP_MK);
        return;

      case 2:
        pl_atck_nml(wk, NML_ANIM_DJUMP_HK);

    }

  }
  return;
}

s32 cmd_gc1b_ck();
static s32 com_3dan_ck(PLW *wk);
static s32 com_sp_core_ck(s32 arg0);
static s32 com_sp_denei_ck(s32 arg0);
static s32 com_sp_elect_ck(PLW *arg0);
static s32 com_sp_iaigeri_ck(s32 arg0);
static s32 com_sp_inazuma_ck(s32 arg0);
static s32 com_sp_koma_ck(s32 arg0);
s32 com_sp_provoke_ck_00221690(s32);
static s32 com_sp_raijin1_ck(s32 arg0);
static s32 com_sp_raijin2_ck(s32 arg0);
static s32 com_sp_raikou1_ck(s32);
void pl1b_special_ck();
void pl1b_special_ck(s32 arg0) {
    if ((com_sp_elect_ck((PLW *) arg0) == 0) && (com_sp_denei_ck(arg0) == 0) && (com_sp_raikou1_ck(arg0) == 0) && (com_sp_core_ck(arg0) == 0) && (com_sp_raijin2_ck(arg0) == 0) && (com_sp_inazuma_ck(arg0) == 0) && (com_sp_koma_ck(arg0) == 0) && (com_sp_raijin1_ck(arg0) == 0) && (com_sp_iaigeri_ck(arg0) == 0) && (com_3dan_ck((PLW *) arg0) == 0) && (com_sp_provoke_ck_00221690(arg0) == 0)) {
        cmd_gc1b_ck(arg0);
    }
}

s32 cmd_gc_check();
M2C_UNK pl_gc_set(s32);
s32 pl_sp_ok_ck3(s32);
s32 cmd_gc1b_ck(s32 arg0) {
    if (M2C_FIELD(arg0, s8 *, 0x1F1) == 1) {
        if (cmd_gc_check() == 1) {
            if (pl_sp_ok_ck3(arg0) == 1) {
                M2C_FIELD(arg0, s16 *, 0x200) = 0xB;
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

M2C_UNK combo_kick(s32, s32);
static s32 com_sp_denei_ck(s32 arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x2F8;
    if (cmd_236236k_check((PLW *) arg0, temp_s0) == 1) {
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

static s32 com_sp_raikou1_ck(s32 arg0) {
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

static s32 com_sp_raijin2_ck(s32 arg0) {
    s32 *temp_s0 = (s32 *) (arg0 + 0x2C8);

    if ((cmd_623p_check((PLW *) arg0, (s32) temp_s0) == 1) &&
        (M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
        (pl_sp_ok_ck((PLW *) arg0) == 1)) {
        pl_special_set((PLW *) arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 1;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, u8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *) arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_sp_raijin1_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2C0);
    if (cmd_236p_check((PLW *)arg0, temp_s0) == 1) {
        if ((M2C_FIELD(arg0, u8 *, 0x1D6) == 0) &&
            (pl_sp_ok_ck((PLW *)arg0) == 1)) {
            pl_special_set((PLW *)arg0);
            M2C_FIELD(arg0, s16 *, 0x200) = 0;
            M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
            M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
            pl_sp_punch((PLW *)arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

static s32 com_sp_koma_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2F0);
    if (cmd_63214k_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x6;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_kick((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_sp_iaigeri_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x2D0);
    if (cmd_236k_check((PLW *)arg0, temp_s0) == 1 &&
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

static s32 com_3dan_ck(PLW *wk) {
    u8 *base;
    u8 *temp_s1;
    u8 temp_s1_2;

    base = (u8 *)wk + 0x3C0;
    temp_s1 = (u8 *)wk + 0x320;
    if ((wk->routine_0 == 1) && (wk->routine_1 == 0) && (wk->routine_2 == 7) && ((u16) wk->sp_id == SP_BEN_IAIDO_KICK)) {
        if ((cmd_28k_check(wk, temp_s1) == 1) && (wk->hit_flag != 0)) {
            base[0] = 1;
            temp_s1_2 = wk->strength;
            pl_sp_kick(wk, temp_s1);
            base[1] = wk->strength;
            wk->strength = temp_s1_2;
        }
    }
    return 0;
}

static s32 com_sp_inazuma_ck(s32 arg0) {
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

static s32 com_sp_core_ck(s32 arg0) {
    void *temp_s0;

    temp_s0 = (void *)(arg0 + 0x308);
    if (cmd_632146p_check((PLW *)arg0, temp_s0) == 1 &&
        pl_sp_ok_ck((PLW *)arg0) == 1) {
        pl_special_set((PLW *)arg0);
        M2C_FIELD(arg0, s16 *, 0x200) = 0x9;
        M2C_FIELD(arg0, u8 *, 0xA4) = M2C_FIELD(arg0, u8 *, 0x1B6);
        M2C_FIELD(arg0, s8 *, 0x1AF) = 1;
        pl_sp_punch((PLW *)arg0, temp_s0);
        return 1;
    }
    return 0;
}

static s32 com_sp_elect_ck(PLW *arg0) {
    s8 *temp_s0;

    temp_s0 = (s8 *)arg0 + 0x310;
    if (cmd_632163214p_check(arg0, temp_s0) == 1) {
        if ((super_ck(arg0) == 1) && (super_ok_ck(arg0) == 1)) {
            pl_super_set(arg0);
            arg0->sp_id = SP_BEN_ELEC_TRIGGER;
            arg0->dir = (s8)arg0->opp_dir;
            arg0->atck_flag = 1;
            combo_punch(arg0, temp_s0);
            return 1;
        }
    }
    return 0;
}

s32 cmd_start_check();
s32 com_sp_provoke_ck_00221690(s32 arg0) {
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

s32 em1b_special_ck();
s32 em1b_special_ck(void *arg0) {
    struct { s8 p[0x1af]; s8 v; } *fa_arg0_1AF;
    struct { s8 p[0x200]; u16 v; } *fa_arg0_200;
    u16 temp_v0;

    fa_arg0_200 = (void *)arg0;
    fa_arg0_1AF = (void *)arg0;
    temp_v0 = fa_arg0_200->v;
    switch (temp_v0) {
    case 5:
    case 9:
        fa_arg0_1AF->v = 0;
        /* fallthrough */
    case 0:
    case 1:
    case 2:
    case 6:
    case 8:
        return 1;
    case 4:
        fa_arg0_200->v = 3U;
        return em_super_ck();
    case 10:
        fa_arg0_1AF->v = 0;
        /* fallthrough */
    case 3:
    case 7:
        return em_super_ck();
    default:
        return 0;
    }
}

void em1b_special(PLW *wk) {
    pl1b_special(wk);
}

extern void (*pl1b_sp_tbl__473[])();
void pl1b_special(PLW *wk) {
    pl1b_sp_tbl__473[(u16) wk->sp_id]();
}

void pl1b_sp0(PLW *wk) {
    pl1b_sp0_tbl__478[wk->step]();
}

void pl1b_sp00();
void pl1b_sp00(PLW *wk) {
    wk->step += 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, (s32) wk->strength);
}

M2C_UNK pshl1b_set(PLW *, M2C_UNK);
void pl1b_sp01();
void pl1b_sp01(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        pshl1b_set(wk, 0);
    }
}

void pl1b_sp02();
void pl1b_sp02(PLW *wk) {
    pl_char_move(wk);
    if (wk->link == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x42);
    }
}

extern void (*pl1b_sp1_tbl__499[])();
void pl1b_sp1();
void pl1b_sp1(PLW *wk) {
    pl1b_sp1_tbl__499[wk->step]();
}

void pl1b_sp10();
void pl1b_sp10(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, 5);
    pls1b_set(wk, 0xA);
}

void pl1b_sp11();
void pl1b_sp11(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        pshl1b_set(wk, 1);
    }
}

void pl1b_sp12();
void pl1b_sp12(PLW *wk) {
    pl_char_move(wk);
    if (wk->link == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x45);
    }
}

extern void (*pl1b_sp2_tbl__520[])();
void pl1b_sp2();
void pl1b_sp2(PLW *wk) {
    pl1b_sp2_tbl__520[wk->step]();
}

void pl1b_sp20();
void pl1b_sp20(PLW *wk) {
    wk->step += 1;
    wk->unk_3C0[0] = 0;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 8);
}

void pl1b_sp21(PLW *wk);
void pl1b_sp21(PLW *wk) {
    u8 temp_v1;
    u8 *p = &wk->unk_3C0[0];

    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
        return;
    }
    pl_char_move(wk);
    if (p[0] != 0) {
        wk->step += 1;
        wk->strength = p[1];
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_x = 0x38000;
block_13:;
            break;
        case 1:
            wk->vel_x = 0x38000;
            goto block_13;
        case 2:
            wk->vel_x = 0x38000;
            goto block_13;
        }
        wk->acc_x = 0;
        rate_x_dir(wk);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3C);
    }
}

void pl1b_sp22();
void pl1b_sp22(PLW *wk) {
    u8 temp_v1;

    pl_char_move(wk);
    pl_rate_add_x(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        wk->unk_022 = wk->dir;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x3F);
        temp_v1 = wk->strength;
        switch (temp_v1) {                          /* irregular */
        case 0:
            wk->vel_y = 0x48000;
            wk->acc_y = -0x4800;
block_11:;
            break;
        case 1:
            wk->vel_y = 0x58000;
            wk->acc_y = -0x4800;
            goto block_11;
        case 2:
            wk->vel_y = 0x68000;
            wk->acc_y = -0x4800;
            goto block_11;
        }
        pls1b_set(wk, 6);
        ef_jmp_set(wk);
    }
}

void pl1b_sp23();
void pl1b_sp23(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        CpSnd_pl_vo_Req(wk, 0x28);
        pl_rate_add_y(wk);
    }
}

void pl1b_sp24();
void pl1b_sp24(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->acc_y = 0;
        wk->vel_y = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x4B);
    }
}

extern void (*pl1b_sp3_tbl__564[])();
void pl1b_sp3();
void pl1b_sp3(PLW *wk) {
    pl1b_sp3_tbl__564[wk->step]();
}

void pl1b_sp30();
void pl1b_sp30(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xB);
    pls1b_set(wk, 0xB);
}

void pl1b_sp31();
void pl1b_sp31(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x25, 0x58);
    }
    pl_char_move(wk);
}

void pl1b_sp32();
void pl1b_sp32(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->wait_timer = (s16) ((wk->strength + 1) * 4);
    }
}

void pl1b_sp33();
void pl1b_sp33(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->frm_02 = 0;
        pshl1b_set(wk, 2);
    }
}

void pl1b_sp34();
void pl1b_sp34(PLW *wk) {
    pl_char_move(wk);
    if (wk->link == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0xE);
    }
}

extern void (*pl1b_sp4_tbl__597[])();
void pl1b_sp4();
void pl1b_sp4(PLW *wk) {
    pl1b_sp4_tbl__597[wk->step]();
}

void pl1b_sp40();
void pl1b_sp40(PLW *wk) {
    wk->step += 1;
    wk->unk_196[2] = 1;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0xF);
    pls1b_set(wk, 0xC);
}

void pl1b_sp41();
void pl1b_sp41(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->super_freeze = 1;
        pl_spcom_ef(wk, 0x2D, 0x4E);
    }
    pl_char_move(wk);
}

void pl1b_sp42();
void pl1b_sp42(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        super_time_set(wk);
        wk->wait_timer = (s16) ((wk->strength + 1) * 4);
    }
}

void pl1b_sp43();
void pl1b_sp43(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->frm_02 = 0;
        pshl1b_set(wk, 3);
    }
}

void pl1b_sp44();
void pl1b_sp44(PLW *wk) {
    pl_char_move(wk);
    if (wk->link == 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x12);
    }
}

extern void (*pl1b_sp5_tbl__630[2])();
void pl1b_sp5();
void pl1b_sp5(PLW *wk) {
    pl1b_sp5_tbl__630[wk->step]();
}

void pl1b_sp50();
void pl1b_sp50(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    wk->step += 1;
    wk->atck_flag = 0;
    wk->crouch = 0;
    provoke_gauge_up();
    if ((u8) temp_s0->unk_1E1[0] == 0) {
        pl_char_set(wk, ANIM_KIND_SP, 0x13);
        return;
    }
    pl_char_set(wk, ANIM_KIND_SP, 0x14);
}

extern void (*pl1b_sp6_tbl__642[])();
void pl1b_sp6();
void pl1b_sp6(PLW *wk) {
    pl1b_sp6_tbl__642[wk->step]();
}

void pl1b_sp60();
void pl1b_sp60(PLW *wk) {
    wk->step += 1;
    wk->crouch = 0;
    wk->wait_timer = (s16) ((wk->strength + 1) * 2);
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x15);
}

s32 cmd_KKK_check();
void pl1b_sp61();
void pl1b_sp61(PLW *wk) {
    s16 temp_v0;

    if (cmd_KKK_check() == 1) {
        wk->wait_timer = 1;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        temp_v0 = wk->wait_timer - 1;
        wk->wait_timer = temp_v0;
        if ((s16) temp_v0 == 0) {
            wk->step += 1;
            pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x18);
        }
    }
    pl_char_move(wk);
}

void pl1b_sp62(PLW *wk) {
    s8 temp_a0;

    if ((s8) wk->frm_flags < 0) {
        pl_to_normal();
    } else {
        pl_char_move(wk);
    }
    temp_a0 = wk->frm_02;
    if (temp_a0) {
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - temp_a0;
        } else {
            wk->pos_x += temp_a0;
        }
        wk->frm_02 = 0;
    }
}


extern void (*pl1b_sp7_tbl__674[])();
void pl1b_sp7();
void pl1b_sp7(PLW *wk) {
    wk->unk_19B[1] = 1;
    pl1b_sp7_tbl__674[wk->step]();
}

M2C_UNK combo_calc();
void pl1b_sp70();
void pl1b_sp70(PLW *wk) {
    wk->step += 1;
    wk->unk_022 = wk->dir;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, 0x1B);
}

void pl1b_sp71(PLW *wk);
void pl1b_sp71(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->step += 1;
        wk->unk_1A3[1] = 1;
        pl_spcom_ef(wk, 7, 0x23);
        if (wk->dir == 0) {
            wk->vel_x = -0x80000;
        } else {
            wk->vel_x = 0x80000;
        }
        wk->acc_x = 0;
        CpSnd_pl_vo_Req(wk, 0x2B);
    }
}

extern u8 pl1b_sp72_tbl__692[];
void pl1b_sp72();
void pl1b_sp72(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 == 0) {
        wk->step += 1;
        wk->super_freeze = 0;
        wk->timer2 = (s16) (wk->strength + 2);
        wk->wait_timer = (s16) (((s16 *)pl1b_sp72_tbl__692)[wk->strength]);
        super_time_set(wk);
        pls1b_set(wk, 1);
    }
}

void pl1b_sp73();
void pl1b_sp73(PLW *wk) {
    PLW *temp_a3;
    s16 temp_v0;

    temp_a3 = wk->opp;
    if (wk->hit_flag != 0) {
        wk->step += 1;
        wk->disp_flags = 0x20;
        wk->alpha_bits = 0x3F800000;
        if (wk->hit_flag == 1) {
            wk->timer = 3;
            temp_a3->air_flag = 0;
            temp_a3->down_flag = 0;
            temp_a3->crouch = 0;
            wk->invuln_flag = 1;
            wk->unk_18C[1] = 1;
            ok_catch(wk);
            catch_hosei0(wk);
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x1C);
        return;
    }
    temp_v0 = wk->wait_timer - 1;
    wk->wait_timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->step = 5;
        pl_char_set(wk, ANIM_KIND_SP, 0x1D);
        CpSnd_cm_vo_Req(wk, 0x40);
    }
    pl_char_move(wk);
    pl_rate_add_x(wk);
    if (!(Rnd() & 7)) {
        pls1b_set(wk, 3);
    }
}

void pl1b_sp74();
void pl1b_sp74(PLW *wk) {
    s16 temp_v0;
    s16 temp_v0_2;

    pl_char_move(wk);
    wk->disp_flags = 0x20;
    wk->alpha -= 0.05f;
    if (wk->hit_flag == 1) {
        temp_v0 = wk->timer - 1;
        wk->timer = temp_v0;
        if ((s16) temp_v0 <= 0) {
            temp_v0_2 = wk->timer2 - 1;
            wk->timer2 = temp_v0_2;
            if ((s16) temp_v0_2 <= 0) {
                wk->timer = 0x64;
            } else {
                wk->timer = 3;
                catch_dm_calc(wk, wk->strength + 0x4B);
                ef_phit_sup_set(wk, -0x2B, 0x2B);
            }
        }
    }
    if (wk->alpha < 0.0f) {
        wk->step += 1;
        wk->disp_flags = 0;
        wk->alpha = 1.0f;
        pl_char_set(wk, ANIM_KIND_SP, 0x1E);
        if (wk->hit_flag == 1) {
            pls1b_set(wk, 2);
            CpSnd_pl_vo_Req(wk, 0x21);
            CpSnd_pl_vo_Req(wk, 0x2C);
        }
    } else {
        pl_rate_add_x(wk);
    }
}

void pl1b_sp75();
void pl1b_sp75(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->hit_flag == 1) {
            pl_char_set(wk, ANIM_KIND_SP, 0x1E);
            catch_out(wk, wk->strength + 0x4E);
            return;
        }
        pl_char_set(wk, ANIM_KIND_SP, 0x1F);
    }
}

void pl1b_sp76();
void pl1b_sp76(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x20);
    }
}

extern void (*pl1b_sp8_tbl__742[])();
void pl1b_sp8();
void pl1b_sp8(PLW *wk) {
    pl1b_sp8_tbl__742[wk->step]();
}

void pl1b_sp80();
void pl1b_sp80(PLW *wk) {
    u8 temp_v1;

    wk->step += 1;
    wk->unk_022 = wk->dir;
    super_add(wk, 4);
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x21);
    temp_v1 = wk->strength;
    switch (temp_v1) {                              /* irregular */
    case 0:
        wk->vel_y = 0x48000;
        wk->acc_y = -0x4800;
block_10:;
        break;
    case 1:
        wk->vel_y = 0x58000;
        wk->acc_y = -0x4800;
        goto block_10;
    case 2:
        wk->vel_y = 0x68000;
        wk->acc_y = -0x4800;
        goto block_10;
    }
    pls1b_set(wk, 6);
}

void pl1b_sp81();
void pl1b_sp81(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        ef_jmp_set(wk);
        pl_rate_add_y(wk);
    }
}

void pl1b_sp82();
void pl1b_sp82(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->acc_y = 0;
        wk->vel_y = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x48);
    }
}

extern void (*pl1b_sp9_tbl__767[])();
void pl1b_sp9();
void pl1b_sp9(PLW *wk) {
    pl1b_sp9_tbl__767[wk->step]();
}

void pl1b_sp90(PLW *wk) {
    wk->step = 1;
    wk->atck_flag = 0;
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x24);
}

M2C_UNK pls1b_set(PLW *, M2C_UNK);
M2C_UNK ok_catch();
void pl1b_sp91(PLW *wk);
void pl1b_sp91(PLW *wk) {
    PLW *temp_s0;
    u8 *p;

    temp_s0 = wk->opp;
    p = wk->unk_3C0;
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        if (catch_check(wk, wk->strength + 0x34) == 1) {
            wk->step = 2;
            wk->timer = 0x3C;
            super_add(wk, 4);
            ok_catch(wk);
            pl_catch_sd(wk);
            catch_hosei0(wk);
            temp_s0->unk_189[1] = 3;
            pls1b_set(wk, 6);
            pls1b_set(wk, 0xD);
            CpSnd_pl_vo_Req(wk, 0x2A);
            wk->timer2 = 0x40;
            p[2] = 0;
            return;
        }
        wk->step = 4;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2A);
        CpSnd_pl_vo_Req(wk, 0xE);
    }
}

M2C_UNK catch_dm_calc2(PLW *, s32);
void pl1b_sp92(PLW *arg0);
void pl1b_sp92(PLW *arg0) {
    struct { s8 p[0x2]; u8 v; } *fa_temp_s2_2;
    PLW *temp_s0;
    s16 temp_v1;
    s16 temp_v1_2;
    u8 temp_v0;
    void *temp_s2;

    temp_s0 = arg0->opp;
    temp_s2 = (u8 *)arg0 + 0x3C0;
    fa_temp_s2_2 = (void *)temp_s2;
    pl_char_move(arg0);
    catch_hosei0(arg0);
    temp_s0->unk_189[1] = 3;
    if (arg0->frm_03 != 0) {
        arg0->frm_03 = 0;
        temp_v0 = fa_temp_s2_2->v;
        if (temp_v0 == 0) {
            fa_temp_s2_2->v = (u8) (temp_v0 + 1);
            catch_dm_calc(arg0, arg0->strength + 0x51);
        } else {
            catch_dm_calc2(arg0, arg0->strength + 0x51);
        }
    }
    temp_v1 = arg0->timer - 1;
    arg0->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        arg0->step = 3;
        catch_out(arg0, arg0->strength + 0x27);
        pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x27);
        temp_s0->unk_189[1] = 0;
        return;
    }
    temp_v1_2 = arg0->timer2 - 1;
    arg0->timer2 = temp_v1_2;
    if ((s16) temp_v1_2 <= 0) {
        arg0->timer2 = 0x40;
        CpSnd_pl_vo_Req(arg0, 0x2A);
    }
}

extern void (*pl1b_spa_tbl__798[])();
void pl1b_spa();
void pl1b_spa(PLW *wk) {
    pl1b_spa_tbl__798[wk->step]();
}

void pl1b_spa0();
void pl1b_spa0(PLW *wk) {
    wk->step += 1;
    wk->atck_flag = 0;
    combo_calc();
    pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x2D);
}

void pl1b_spa1();
void pl1b_spa1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->super_freeze = 1;
        if (wk->strength == 2) {
            pl_spcom_ef(wk, 0, 0x41);
            return;
        }
        pl_spcom_ef(wk, 0x17, 0x4C);
    }
}

extern s16 pl1b_spa2_tbl__816[4];
void pl1b_spa2(PLW *wk);
void pl1b_spa2(PLW *wk) {
    PLW *temp_s0;
    u8 *p;

    temp_s0 = wk->opp;
    p = wk->unk_3C0;
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        wk->unk_1A3[1] = 0;
        super_time_set(wk);
    }
    if (wk->frm_03 != 0) {
        if (catch_check(wk, wk->strength + 0x30) == 1) {
            wk->step += 1;
            wk->timer = pl1b_spa2_tbl__816[wk->strength];
            wk->timer2 = 1;
            wk->unk_020 = 0xF;
            wk->unk_021 = 0;
            ok_catch(wk);
            pl_catch_sd(wk);
            catch_hosei0(wk);
            temp_s0->unk_189[1] = 3;
            pls1b_set(wk, 0xD);
            pls1b_set(wk, 6);
            CpSnd_pl_vo_Req(wk, 0x2C);
            p[2] = 0;
            return;
        }
        wk->step = 5;
        pl_char_set(wk, ANIM_KIND_SP, wk->strength + 0x33);
        CpSnd_pl_vo_Req(wk, 0xE);
    }
}

extern M2C_UNK pl1b_spa3_tbl__828;
void pl1b_spa3(PLW *arg0);
void pl1b_spa3(PLW *arg0) {
    struct { s8 p[0x2]; u8 v; } *fa_temp_s0_2;
    s16 temp_v1;
    s16 temp_v1_2;
    s8 temp_v1_3;
    u32 temp_v1_4;
    u8 temp_v0;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x3C0;

    fa_temp_s0_2 = (void *)temp_s0;
    arg0->opp->unk_189[1] = 3;
    pl_char_move(arg0);
    catch_hosei0(arg0);
    temp_v1 = arg0->timer2 - 1;
    arg0->timer2 = temp_v1;
    if ((s16) temp_v1 <= 0) {
        arg0->timer2 = ((s16 *)&pl1b_spa3_tbl__828)[arg0->strength];
        temp_v0 = fa_temp_s0_2->v;
        if (temp_v0 == 0) {
            fa_temp_s0_2->v = (u8) (temp_v0 + 1);
            catch_dm_calc(arg0, arg0->strength + 0x42);
        } else {
            catch_dm_calc2(arg0, arg0->strength + 0x42);
        }
    }
    temp_v1_2 = arg0->timer - 1;
    arg0->timer = temp_v1_2;
    if ((s16) temp_v1_2 <= 0) {
        arg0->step += 1;
        pl_char_set(arg0, ANIM_KIND_SP, arg0->strength + 0x30);
    }
    temp_v1_3 = arg0->unk_020 - 1;
    arg0->unk_020 = temp_v1_3;
    if ((s8) temp_v1_3 == 0) {
        arg0->unk_020 = 0xF;
        temp_v1_4 = ((struct { u8 pad[0x21]; u8 val; } *)arg0)->val + 1;
        arg0->unk_021 = temp_v1_4;
        if (((u8) temp_v1_4) == 3) {
            arg0->unk_020 = 0x64;
        }
        CpSnd_pl_vo_Req(arg0, 0x2C);
    }
}

void pl1b_spa4();
void pl1b_spa4(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    catch_hosei0(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, wk->strength + 0x3C);
        temp_s0->unk_189[1] = 0;
    }
}

extern void (*pl1b_spb_tbl__850[])();
void pl1b_spb();
void pl1b_spb(PLW *wk) {
    pl1b_spb_tbl__850[wk->step]();
}

void pl1b_spb0();
void pl1b_spb0(PLW *wk) {
    wk->step += 1;
    wk->unk_022 = wk->dir;
    pl_char_set(wk, ANIM_KIND_SP, 0x3B);
    wk->vel_y = 0x58000;
    wk->acc_y = -0x4800;
    pls1b_set(wk, 6);
    ef_jmp_set(wk);
}

M2C_UNK pl_rate_add_y(PLW *);
void pl1b_spb1();
void pl1b_spb1(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->air_flag = 1;
        pl_rate_add_y(wk);
    }
}

void pl1b_spb2();
void pl1b_spb2(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add_y(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        wk->air_flag = 0;
        land_pos_set(wk);
        wk->acc_y = 0;
        wk->vel_y = 0;
        ef_gr_set(wk, 0, 0);
        pl_char_set(wk, ANIM_KIND_SP, 0x4E);
    }
}

extern void (*pl1b_jnage_tbl__876[])();
extern void (*pl1b_nage_tbl__875[])();
void pl1b_nage();
void pl1b_nage(PLW *wk) {
    if ((u8) wk->unk_1F8[0] != 0) {
        if (wk->unk_1DA[2] == 0) {
            pl1b_jnage_tbl__876[wk->step](wk);
        }
        catch_hosei0(wk);
        return;
    }
    pl1b_nage_tbl__875[wk->step](wk);
    catch_hosei0(wk);
}

void pl1b_nage0();
void pl1b_nage0(PLW *wk) {
    if (wk->unk_1DA[2] == 0) {
        wk->step = 2;
        wk->dir ^= 1;
        pl_char_set(wk, ANIM_KIND_SP, 0x37);
        return;
    }
    wk->step = 6;
    pl_char_set(wk, ANIM_KIND_SP, 0x36);
}

void pl1b_nage2();
void pl1b_nage2(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->frm_03 = 0;
        pls1b_set(wk, 8);
    }
}

void pl1b_nage3(PLW *wk);
void pl1b_nage3(PLW *wk) {
    s32 var_v1;
    s8 temp_a0;

    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
    }
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir != 0) {
            var_v1 = -(s8) temp_a0;
        } else {
            var_v1 = (s8) temp_a0;
        }
        wk->pos_x += (s16) var_v1;
        wk->frm_02 = 0;
    }
}

void pl1b_nage4();
void pl1b_nage4(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        CpSnd_cm_vo_Req(wk, 0x34);
        ef_gr_set(wk, 0, 0);
        ef_sp_gr_hit_set(wk, 0x20, 0);
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, 0x38);
    }
}

void pl1b_nage5();
void pl1b_nage5(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step = 7;
        wk->dir ^= 1;
    }
}

void pl1b_nage6();
void pl1b_nage6(PLW *wk) {
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        ef_phit_set(wk, -0x3E, 0x4C);
    }
    if (wk->frm_03 != 0) {
        wk->step += 1;
        catch_out(wk, 0x37);
    }
    pl_char_move(wk);
}

void pl1b_jnage0();
void pl1b_jnage0(PLW *wk) {
    ok_catch();
    wk->step = 2;
    pl_char_set(wk, ANIM_KIND_SP, 0x38);
}

void pl1b_jnage1();
void pl1b_jnage1(PLW *wk) {
    pl_jump_sub();
    if (land_pos_ck((s32) wk) == 1) {
        land_pos_set(wk);
        wk->air_flag = 0;
        ef_gr_set(wk, 0, 0);
        pl_to_normal(wk);
        return;
    }
    pl_char_move(wk);
}

void pl1b_jnage2();
void pl1b_jnage2(PLW *wk) {
    pl_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        wk->step += 1;
        if (wk->vel_y > 0) {
            wk->vel_y = 0;
        }
    }
}

void pl1b_jnage3();
void pl1b_jnage3(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_rate_add_y(wk);
    if (land_pos_ck2(wk, -0xC) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->pos_y += 0xC;
        wk->air_flag = 0;
        ef_gr_set(wk, 0, -0xC);
        ef_sp_gr_hit_set(wk, -0x10, -0xC);
        pl_down3_sd(wk);
        pl_kick1_sd(temp_s0);
        pl_char_set(wk, ANIM_KIND_SP, 0x39);
        catch_dm_calc(wk, 0x3F);
        cam_shake_set(1U);
        return;
    }
    pl_char_move(wk);
}

void pl1b_jnage4();
void pl1b_jnage4(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    pl_char_move(wk);
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        catch_out(wk, 0x3A);
        temp_s0->invuln_flag = 1;
    }
}

void pl1b_jnage5(PLW *wk);
void pl1b_jnage5(PLW *wk) {
    pl_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        wk->air_flag = 1;
        land_pos_set(wk);
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->step += 1;
        wk->air_flag = 1;
        wk->vel_x = (wk->dir != 0) ? -0x30000 : 0x30000;
        wk->acc_x = 0;
        wk->vel_y = 0x95555;
        wk->acc_y = -0xC71C;
    }
}

void pl1b_jnage6();
void pl1b_jnage6(PLW *wk) {
    pl_char_move(wk);
    pl_rate_add(wk);
    if (land_pos_ck((s32) wk) == 1) {
        wk->step += 1;
        land_pos_set(wk);
        wk->air_flag = 0;
        ef_gr_set(wk, 0x10, 0);
        CpSnd_cm_vo_Req(wk, 0x40);
        pl_char_set(wk, ANIM_KIND_SP, 0x3A);
    }
}
