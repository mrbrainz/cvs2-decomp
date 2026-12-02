#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pshl2c_se_set(PLW *wk);
static void pshl2c_char_set2(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
void pshl2c_201();
extern void (*pshl2c_02_jmp_tbl__242[])();
void pshl2c_02_mov();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl2c_ers();

static void pshl2c_move();
s32 pshl2c_set();
s32 pshl2c_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl2c_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = (s8) arg0->obj_prio;
        arg0->shell_cnt += 1;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl2c_jmp_tbl__44[])();
static void pshl2c_move();
static void pshl2c_move(PLW *wk) {
    pshl2c_jmp_tbl__44[wk->unk_020]();
}

extern void (*pshl2c_00_jmp_tbl__49[])();
void pshl2c_00_move();
void pshl2c_00_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl2c_00_jmp_tbl__49[wk->routine_0]();
}

void pshl2c_00_int(PLW *wk);
void pshl2c_00_int(PLW *wk)
{
  PLW *temp_s0;
  s32 dist;
  s32 var_v1;
  u8 *temp_v1_2;
  u8 temp_v1;
  temp_s0 = wk->owner;
  wk->routine_0 += 1;
  wk->step = 0;
  wk->cd = temp_s0->cd;
  wk->unk_154[0] = 0;
  wk->shl_kaesi_ok = 0;
  wk->shl_golf_ok = 0;
  wk->unk_14A[0] = 1;
  wk->vital = 0;
  wk->unk_146 = wk->vital;
  wk->hit_flag = HIT_NONE;
  pshl_tbl_set((s32) wk, 0);
  temp_v1 = temp_s0->strength;
  switch (temp_v1)
  {
    case 0:
      dist = 0xA0;
      break;

    case 1:
      dist = 0x80;
      break;

    case 2:
      dist = 0x60;
      break;

  }

  if (temp_s0->dir == 0)
  {
    var_v1 = -0x80000;
    wk->pos_x = temp_s0->pos_x + (s32)(((f32) dist) * temp_s0->scale_x);
    wk->vel_x = var_v1;
  }
  else
  {
    var_v1 = 0x80000;
    wk->pos_x = temp_s0->pos_x - (s32)(((f32) dist) * temp_s0->scale_x);
    wk->vel_x = var_v1;
  }
  wk->pos_y = temp_s0->pos_y + (s32)(208.0f + temp_s0->scale_y);
  wk->vel_y = -0x90000;
  wk->acc_y = 0;
  temp_v1_2 = temp_s0->cd->anim;
  shell_char_set(wk, &temp_v1_2[*((s32 *) (((s8 *) temp_v1_2) + 8))], 0);
  wk->disp_flags = 0;
  wk->color_b_bits = 0x3F800000;
  wk->color_g_bits = 0x3F800000;
  wk->color_r_bits = 0x3F800000;
  wk->alpha = 1.0f;
  wk->scale_z = 1.0f;
  wk->scale_y = 1.0f;
  wk->scale_x = 1.0f;
  wk->obj_prio = temp_s0->obj_prio;
  wk->sort_prio = -1;
  wk->unk_0A5[0] = 1;
  wk->disp_prio = temp_s0->disp_prio;
  wk->dir = temp_s0->dir;
  wk->disp_on = 1;
  wk->unk_0A8[1] = 0x10;
  wk->unk_0A8[0] = 0x10;
  wk->unk_0A8[3] = 0x40;
  wk->unk_0A8[2] = 0x40;
  wk->hit_flag = HIT_NONE;
  wk->timer2 = 0;
  wk->blend_src = BLEND_SRCALPHA;
  wk->blend_dst = BLEND_INVSRCALPHA;
}

extern void (*pshl2c_00_jmp_tbl__71[])();
void pshl2c_00_mov();
void pshl2c_00_mov(PLW *wk) {
    wk->disp_on = wk->owner->disp_on;
    pshl2c_00_jmp_tbl__71[wk->step]();
}

static void pshl2c_char_set();
M2C_UNK shell_char_move();
void pshl2c_000();
void pshl2c_000(PLW *wk) {
    PLW *temp_s0;
    s16 temp_a0;

    temp_s0 = wk->owner;
    shell_char_move();
    if (wk->hit_flag == HIT_NONE) {
        wk->pos_fx_x += wk->vel_x;
    }
    wk->pos_fx_y += wk->vel_y;
    if ((u8) temp_s0->unk_190[2] != 0) {
        wk->step = 4;
        wk->vel_x = 0x60000;
        wk->vel_y = 0x80000;
        wk->acc_y = -0x6000;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
        pshl2c_char_set(wk, 3);
        return;
    }
    temp_a0 = temp_s0->ground_y;
    if (wk->pos_y < temp_a0) {
        wk->pos_y = temp_a0;
        wk->pos_y_frac = 0;
        if ((wk->hit_flag == HIT_LANDED) && (temp_s0->routine_0 == ROUTINE_0_MOVE) && (temp_s0->routine_1 == 0) && (temp_s0->routine_2 == 8)) {
            wk->step = 3;
            wk->no_atk_flag = 0;
            wk->hit_flag = HIT_NONE;
            wk->work_status = WORK_STATUS_ACTIVE;
            pshl2c_char_set(wk, wk->strength + 8);
            return;
        }
        wk->step += 1;
        pshl2c_char_set(wk, 2);
    }
}

void pshl2c_001();
void pshl2c_001(PLW *wk) {
    shell_char_move();
    if (wk->frm_03 != 0) {
        wk->step += 1;
        wk->vel_x = -wk->vel_x;
        wk->vel_y = -wk->vel_y;
        wk->timer = 0x1E;
    }
}

void pshl2c_002();
void pshl2c_002(PLW *wk) {
    s16 temp_v1;

    shell_char_move();
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->step = 0;
        wk->disp_on = 0;
    }
}

static void pshl2c_char_set();
void pshl2c_003();
void pshl2c_003(PLW *wk) {
    s32 temp_v1;
    s32 var_a0;

    shell_char_move();
    if (wk->frm_02 != 0) {
        wk->work_status = WORK_STATUS_ACTIVE;
        wk->no_atk_flag = 0;
        temp_v1 = wk->vel_x;
        var_a0 = temp_v1 >> 1;
        if (temp_v1 < 0) {
            var_a0 = (s32) (temp_v1 + 1) >> 1;
        }
        wk->pos_fx_x += var_a0;
        if (wk->hit_flag != HIT_NONE) {
            wk->hit_flag = HIT_NONE;
            if (wk->timer2 == 0) {
                CpSnd_wk_vo_Req(wk, 0x29);
            }
            wk->timer2 ^= 1;
        }
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        if (wk->hit_flag != HIT_LANDED) {
            wk->step = 1;
            pshl2c_char_set(wk, 2);
        }
    }
    if (wk->frm_03 != 0) {
        wk->step = 2;
        wk->vel_y = -wk->vel_y;
        wk->timer = 0x1E;
        if (screen_lr_ck(wk) != 0) {
            CpSnd_wk_vo_Req(wk, 0x16);
        }
    }
}

void pshl2c_004();
void pshl2c_004(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    shell_char_move();
    wk->pos_fx_x += wk->vel_x;
    wk->pos_fx_y += wk->vel_y;
    wk->vel_y += wk->acc_y;
    if (temp_s0->ground_y > wk->pos_y) {
        wk->step += 1;
        wk->no_atk_flag = 0;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        pshl2c_char_set(wk, 4);
    }
}

M2C_UNK shell_char_move();
void pshl2c_005();
void pshl2c_005(PLW *wk) {
    shell_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->step = 0;
        wk->disp_on = 0;
    }
}

extern void (*pshl2c_00_die_tbl__138[2])();
void pshl2c_00_die();
void pshl2c_00_die(PLW *wk) {
    pshl2c_00_die_tbl__138[wk->routine_1]();
}

void pshl2c_00_die0();
void pshl2c_00_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a2->shell_cnt -= 1;
        if (temp_a2->shell == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->shell_cnt -= 1;
        fa_temp_a1_3AC->v = 0;
    }
}

M2C_UNK shell_char_move();
void pshl2c_00_die1();
void pshl2c_00_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

extern void (*pshl2c_01_jmp_tbl__158[])();
void pshl2c_01_move();
void pshl2c_01_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl2c_01_jmp_tbl__158[wk->routine_0]();
}

s32 fptosi(f32);
void pshl2c_01_int(PLW *wk);
void pshl2c_01_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->step = 0;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->unk_14A[0] = 1;
    wk->vital = 0;
    wk->unk_146 = wk->vital;
    wk->hit_flag = HIT_NONE;
    pshl_tbl_set((s32) wk, 0);
    wk->unk_022 = 0;
    wk->timer2 = 0;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 5);
    pshl2c_se_set(wk);
    if (temp_s0->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - fptosi(256.0f * temp_s0->scale_x);
        wk->vel_x = 0x40000;
    } else {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 + fptosi(256.0f * temp_s0->scale_x);
        wk->vel_x = -0x40000;
    }
    temp_s2 = temp_s0->pos_y;
    wk->pos_y = temp_s2 + fptosi(208.0f + temp_s0->scale_y);
    wk->vel_y = -0x80000;
    wk->acc_y = 0;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x40;
    wk->unk_0A8[2] = 0x40;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

extern void (*pshl2c_01_jmp_tbl__176[])();
void pshl2c_01_mov();
void pshl2c_01_mov(PLW *wk) {
    wk->disp_on = wk->owner->disp_on;
    pshl2c_01_jmp_tbl__176[wk->step]();
}

void pshl2c_100();
void pshl2c_100(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    shell_char_move();
    wk->pos_fx_x += wk->vel_x;
    wk->pos_fx_y += wk->vel_y;
    if (temp_s0->ground_y > wk->pos_y) {
        wk->step += 1;
        wk->no_atk_flag = 0;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        pshl2c_char_set2(wk);
    }
}

void pshl2c_101(PLW *wk) {
    if (wk->owner->frm_02 == 0) {
        wk->step += 1;
        wk->timer = 0x1E;
        wk->vel_x = 0x40000;
        wk->vel_y = 0x80000;
        wk->acc_y = 0;
        if (wk->dir != 0) {
            wk->vel_x = -wk->vel_x;
        }
        pshl2c_char_set(wk, 0x50);
        if (screen_lr_ck(wk) != 0) {
            CpSnd_wk_vo_Req(wk, 0x15);
        }
    } else {
        pshl2c_char_set2(wk);
        if (wk->frame->atk_idx == 0) {
            wk->no_atk_flag = 0;
            wk->work_status = WORK_STATUS_ACTIVE;
        }
        pshl2c_se_set(wk);
        return;
    }
}


void pshl2c_102();
void pshl2c_102(PLW *wk) {
    s16 temp_v1;

    shell_char_move();
    pshl2c_se_set(wk);
    if (wk->frm_03 == 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
        wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
    }
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->step = 0;
        wk->disp_on = 0;
    }
}

extern void (*pshl2c_00_die_tbl__207[2])();
void pshl2c_01_die();
void pshl2c_01_die(PLW *wk) {
    pshl2c_00_die_tbl__207[wk->routine_1]();
}

void pshl2c_01_die0();
void pshl2c_01_die0(PLW *wk) {
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a1_3AC;
    struct { s8 p[0x3ac]; s32 v; } *fa_temp_a2_3AC;
    PLW *temp_a1;
    PLW *temp_a2;

    temp_a1 = wk->owner;

    fa_temp_a1_3AC = (void *)temp_a1;
    temp_a2 = temp_a1->opp;
    fa_temp_a2_3AC = (void *)temp_a2;
    wk->routine_1 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a2->shell_cnt -= 1;
        if (temp_a2->shell == wk) {
            fa_temp_a2_3AC->v = 0;
        }
    } else {
        temp_a1->shell_cnt -= 1;
        fa_temp_a1_3AC->v = 0;
    }
}

void pshl2c_01_die1();
void pshl2c_01_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    shell_char_move();
}

extern void (*pshl2c_02_jmp_tbl__227[])();
void pshl2c_02_move();
void pshl2c_02_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl2c_02_jmp_tbl__227[wk->routine_0]();
}

void pshl2c_02_int(PLW *wk);
void pshl2c_02_int(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->hit_flag = HIT_NONE;
    wk->vital = 0;
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, 0);
    wk->work_status = WORK_STATUS_HIT;
    wk->unk_022 = 0;
    wk->timer2 = 0;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0xB);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    wk->scale_z_bits = 0x3F800000;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->obj_prio = temp_s0->obj_prio;
    wk->sort_prio = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_a2 = temp_s0->dir;
    wk->dir = temp_a2;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x40;
    wk->unk_0A8[2] = 0x40;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    pshl2c_02_mov(wk, 0x10, temp_a2, 1);
}

void pshl2c_02_mov(PLW *wk) {
    pshl2c_02_jmp_tbl__242[wk->step]();
}

void pshl2c_200(void *arg0);
void pshl2c_200(void *arg0) {
    s8 temp_v1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(arg0, void **, 0x18);
    if ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 0) || (M2C_FIELD(temp_a2, s8 *, 6) != 7)) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 0) = 2;
        return;
    }
    temp_v1 = M2C_FIELD(temp_a2, s8 *, 0xB0);
    if (temp_v1 == 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 0) = 2;
        return;
    }
    M2C_FIELD(arg0, s8 *, 0) = temp_v1;
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_a2 + 0x3C); }
}

void pshl2c_201(PLW *wk) {
    wk->disp_on = 0;
    wk->routine_0 = ROUTINE_0_DIE;
    wk->work_status = WORK_STATUS_HIT;
}

void pshl2c_02_die();
void pshl2c_02_die(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 0;
    temp_a1->shell_cnt -= 1;
    temp_a1->shell = 0;
}

void pshl2c_ers(PLW *wk) {
    Push_hitck();
}

static void pshl2c_char_set();
static void pshl2c_char_set(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    shell_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), arg1);
}

static void pshl2c_char_set2(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s2;
    s16 temp_a0;
    s8 temp_a2;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    temp_a2 = temp_s0->frm_02;
    temp_s2 = temp_s0->opp;
    temp_a1 = temp_s0->cd->anim;
    temp_a1 += *(s32 *) (temp_a1 + 8);
    if (temp_a2 != 0) {
        if (wk->unk_022 != temp_a2) {
            shell_char_set(wk, temp_a1, (s32) temp_a2);
            wk->unk_022 = temp_s0->frm_02;
        }
    } else {
        wk->unk_022 = 0;
    }
    temp_a0 = temp_s2->pos_x;
    wk->pos_x = temp_a0 - (s16)(temp_s0->pos_x - temp_a0);
    wk->pos_y = temp_s0->pos_y;
}

extern u8 pshl2c_se_tbl__287[8];
static void pshl2c_se_set(PLW *wk) {
    PLW *em;
    s16 n;

    em = wk->owner->opp;
    n = wk->frame->unk_0F[0];
    if (n < 9) {
        if (n != 0) {
            if (wk->timer2 != n) {
                wk->timer2 = n;
                CpSnd_cm_vo_Req(em, pshl2c_se_tbl__287[(s16)(n - 1)]);
            }
        } else {
            wk->timer2 = 0;
        }
    }
}
