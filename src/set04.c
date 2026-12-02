#include "common.h"
#include "plw.h"
#include "m2c.h"

M2C_UNK ef_zanzo_set(s32, M2C_UNK);
void pl_spcom_ef2(PLW *arg0, s32 arg1, s32 arg2);
void pl_spcom_ef();
void pl_spcom_ef(s32 arg0) {
    s32 a1;
    s32 a2;
    pl_spcom_ef2((PLW *)arg0, a1, a2);
    ef_zanzo_set(arg0, 0);
}

static void ef_comn_set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void pl_spcom_ef2(PLW *arg0, s32 arg1, s32 arg2)
{
  s32 i;
  s32 n;
  s32 j;
  arg0->hit_flag = 0;
  arg0->shl_hit = 0;
  if (arg0->groove != (-1))
  {
    if (arg0->groove < 3)
    {
      for (i = 0; i < 4; i++) ef_comn_set((s32) arg0, arg1, arg2, 0, i);
      ef_comn_set((s32) arg0, arg1, arg2, 1, 0);
      ef_comn_set((s32) arg0, arg1, arg2, 2, 0);
      n = 0;
      if (arg0->strength == 1) n = 3;
      else if (arg0->strength == 2) n = 6;
      for (j = 0; j < n; j++) ef_comn_set((s32) arg0, arg1, arg2, 3, j);
    }
    else
    {
      for (i = 0; i < 4; i++) ef_comn_set((s32) arg0, arg1, arg2, 0, i);
      ef_comn_set((s32) arg0, arg1, arg2, 1, 0);
      if (arg0->strength != 0)
      {
        for (i = 0; i < 4; i++)
        {
          ef_comn_set((s32) arg0, arg1, arg2, 9, i);
          ef_comn_set((s32) arg0, arg1, arg2, 8, i);
        }
      }
      else
      {
        ef_comn_set((s32) arg0, arg1, arg2, 4, 0);
        ef_comn_set((s32) arg0, arg1, arg2, 8, 0);
      }
    }
    pl_spcom_sd(arg0);
  }
}

void pl_oricom_vc(PLW *);
void pl_oricom_sd(PLW *);
void pl_oricom_ef(PLW *arg0, s32 arg1, s32 arg2);
void pl_oricom_ef(PLW *arg0, s32 arg1, s32 arg2) {
    ef_comn_set((s32)arg0, arg1, arg2, 5, 0);
    ef_comn_set((s32)arg0, arg1, arg2, 6, 0);
    ef_comn_set((s32)arg0, arg1, arg2, 7, 0);
    pl_oricom_vc(arg0);
    pl_oricom_sd(arg0);
}

typedef struct { f32 x, y, z; } V3f;
static void set04_mv(void *a);
static void ef_comn_set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    PLW *wk;

    wk = (PLW *)Pull_work(0, 3, 0);
    if (wk != 0) {
        wk->move = (void *)set04_mv;
        wk->disp_on = 0;
        wk->owner = (PLW *)arg0;
        wk->char_id = ((PLW *)arg0)->char_id;
        wk->pl_slot = ((PLW *)arg0)->slot;
        wk->disp_flags = 0;
        wk->unk_020 = arg3;
        wk->unk_021 = arg4;
        wk->obj_prio = 0;
        *(V3f *)&wk->pos_fx_x = *(V3f *)&((PLW *)arg0)->pos_fx_x;
        if (M2C_FIELD(arg0, s8 *, 0xA4) == 0) {
            wk->pos_x = wk->pos_x + arg1;
        } else {
            wk->pos_x = wk->pos_x - arg1;
        }
        wk->pos_y = wk->pos_y + arg2;
        wk->scale_x = 1.0f;
        wk->scale_y = 1.0f;
        wk->scale_z = 1.0f;
        wk->dir = ((PLW *)arg0)->dir;
        wk->ang_z = 0;
        wk->disp_flags |= 0x400;
        wk->color_b_bits = 0x3F800000;
        wk->color_g_bits = 0x3F800000;
        wk->color_r_bits = 0x3F800000;
        wk->blend_src = 4;
        wk->blend_dst = 1;
        wk->disp_flags |= 0x40;
    }
}

extern u8 model_work[];
f32 motion_float_liner(s32, s32, s8);
extern u8 set04_alp_cnt[];
extern u8 set04_alp_mot[];
extern u8 set04_mdl_tbl[];
extern u8 set04_scl_cnt[];
extern u8 set04_scl_mot_x[];
extern u8 set04_scl_mot_y[];
extern void (*set04_type_jmp__107[])();
static void set04_mv(void *a) {
    u8 *arg0 = a;
    f32 temp_f0;
    s8 temp_a0;
    s8 temp_a0_2;
    s8 temp_a0_3;
    s8 temp_a0_4;

    if (((u8) player_work->super_freeze == 0) && ((u8) player_work[1].super_freeze == 0)) {
        Push_work();
        return;
    }
    temp_a0 = (*(s8 *)(arg0 + 4));
    switch (temp_a0) {                              /* irregular */
    case 0:
        (*(s8 *)(arg0 + 2)) = 1;
        (*(s8 *)(arg0 + 4)) = (s8) ((*(s8 *)(arg0 + 4)) + 1);
        (*(s16 *)(arg0 + 0x1C)) = 0;
        (*(u8 *)(arg0 + 7)) = (u8) *(set04_mdl_tbl + (*(s8 *)(arg0 + 0x20)));
        (*(s16 *)(arg0 + 0x88)) = (s16) (*(u8 *)(arg0 + 7));
        (*(u8 **)(arg0 + 0x2C)) = (u8 *) (model_work + 0x20);
        /* fallthrough */
    case 1:
        temp_a0_2 = (*(s8 *)(arg0 + 0x20));
        (*(f32 *)(arg0 + 0x48)) = (f32) (motion_float_liner(*(s32 *)(set04_scl_mot_x + (temp_a0_2 * 4)), (*(s16 *)(arg0 + 0x1C)), *(set04_scl_cnt + temp_a0_2)) / 16.0f);
        temp_a0_3 = (*(s8 *)(arg0 + 0x20));
        (*(f32 *)(arg0 + 0x4C)) = (f32) (motion_float_liner(*(s32 *)(set04_scl_mot_y + (temp_a0_3 * 4)), (*(s16 *)(arg0 + 0x1C)), *(set04_scl_cnt + temp_a0_3)) / 16.0f);
        temp_a0_4 = (*(s8 *)(arg0 + 0x20));
        temp_f0 = motion_float_liner(*(s32 *)(set04_alp_mot + (temp_a0_4 * 4)), (*(s16 *)(arg0 + 0x1C)), *(set04_alp_cnt + temp_a0_4)) / 16.0f;
        (*(f32 *)(arg0 + 0x64)) = temp_f0;
        (*(f32 *)(arg0 + 0x6C)) = temp_f0;
        (*(f32 *)(arg0 + 0x68)) = temp_f0;
        (*(s16 *)(arg0 + 0x1C)) = (s16) ((*(s16 *)(arg0 + 0x1C)) + 1);
        set04_type_jmp__107[(*(s8 *)(arg0 + 0x20))](arg0);
        return;
    case 2:
        Push_work(arg0);
        break;
    }
}

extern s8 set04_time_tbl[];
extern s8 timer_tbl__124[8];
void set04_type00(PLW *wk);
void set04_type00(PLW *wk) {
    s16 t;
    switch (wk->routine_1) {
    case 0:
        wk->timer2 = timer_tbl__124[*(u8 *)&wk->unk_021];
        wk->disp_on = 0;
        wk->routine_1++;
    case 1:
        wk->timer = 0;
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if (t >= 0) {
            break;
        }
        wk->routine_1++;
        wk->disp_on = 1;
    case 2:
        if (wk->timer > set04_time_tbl[wk->unk_020]) {
            wk->routine_0 = 2;
        }
        break;
    }
}

extern s8 set04_time_tbl[];
void set04_type01(void *arg0);
void set04_type01(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0xac]; u16 v; } *fa_arg0_AC;
    fa_arg0_AC = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    if (fa_arg0_1C->v >= *(set04_time_tbl + M2C_FIELD(arg0, s8 *, 0x20))) {
        fa_arg0_1C->v = 0;
    }
    fa_arg0_AC->v += 0x400;
}

void set04_type02(PLW *wk) {
    if (wk->timer > set04_time_tbl[wk->unk_020]) {
        wk->routine_0 = 2;
    }
}

s16 fptosi(f32);
extern u8 set04_e139_ang__150[];
extern u16 type03_ang_tbl__149[];
void set04_type03(PLW *wk);
void set04_type03(PLW *wk) {
    s16 t;
    switch (wk->routine_1) {
    case 0:
        wk->timer2 = 5;
        wk->disp_on = 0;
        wk->routine_1++;
        wk->ang_z = type03_ang_tbl__149[*(u8 *)&wk->unk_021];
    case 1:
        wk->timer = 0;
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if (t >= 0) {
            break;
        }
        wk->routine_1++;
        wk->disp_on = 1;
        break;
    case 2:
        wk->ang_z = (s16)type03_ang_tbl__149[*(u8 *)&wk->unk_021] + ((s16)(u16)fptosi(0.5f + 65536.0f * (f32)(motion_float_liner((s32)(set04_e139_ang__150 + *(u8 *)&wk->unk_021 / 3 * 4), wk->timer - 1, 2) / 16.0 * 100.0) / 360.0f) & 0xFFFF);
        wk->model_id = *(u8 *)&wk->step + (wk->timer & 3);
        wk->model = model_work + 0x20;
        if (wk->timer > set04_time_tbl[wk->unk_020]) {
            wk->routine_0 = 2;
        }
        break;
    }
}

extern u8 set04_e138_ang__164[];
extern s8 timer_tbl__163[8];
void set04_type04(PLW *wk);
void set04_type04(PLW *wk) {
    s16 t;
    u8 *tgt = M2C_FIELD(wk, u8 **, 0x18);
    switch (wk->routine_1) {
    case 0:
        wk->timer2 = timer_tbl__163[*(u8 *)&wk->unk_021];
        wk->disp_on = 0;
        wk->routine_1++;
        wk->ang_z = 0;
        wk->obj_prio = 5;
    case 1:
        wk->timer = 0;
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if (t >= 0) {
            break;
        }
        wk->routine_1++;
        wk->disp_on = 1;
        break;
    case 2:
        if (M2C_FIELD(tgt, s8 *, 0xA4) != 0) {
            M2C_FIELD(wk, s32 *, 0x28) |= 4;
            M2C_FIELD(wk, s32 *, 0x80) = 0x43340000;
            wk->ang_z = fptosi(0.5f + 65536.0f * (f32)(motion_float_liner((s32)(set04_e138_ang__164 + 8), wk->timer - 1, 2) / 16.0 * 100.0) / 360.0f);
        } else {
            t = wk->timer;
            wk->ang_z = fptosi(0.5f + 65536.0f * (f32)(motion_float_liner((s32)set04_e138_ang__164, t - 1, 2) / 16.0 * 100.0) / 360.0f);
        }
        if (wk->timer > set04_time_tbl[wk->unk_020]) {
            wk->routine_0 = 2;
        }
        break;
    }
}

void set04_type07(void *arg0);
void set04_type07(void *arg0) {
    s16 temp_v1;
    s8 temp_a1;
    s8 *p = (s8 *)arg0;

    temp_a1 = p[5];
    switch (temp_a1) {                              /* irregular */
    case 0:
        *(s16 *)(p + 0x1E) = 0x10;
        p[2] = 0;
        p[5] = (s8) (p[5] + 1);
        /* fallthrough */
    case 1:
        *(s16 *)(p + 0x1C) = 0;
        temp_v1 = *(s16 *)(p + 0x1E) - 1;
        *(s16 *)(p + 0x1E) = temp_v1;
        if ((s16) temp_v1 < 0) {
            p[5] = (s8) (p[5] + 1);
            p[2] = 1;
        case 2:
            if (*(s16 *)(p + 0x1C) > set04_time_tbl[p[0x20]]) {
                p[4] = 2;
            }
        }
        break;
    }
}

extern s8 timer_tbl__192[8];
void set04_type08(PLW *wk);
void set04_type08(PLW *wk) {
    s16 t;
    switch (wk->routine_1) {
    case 0:
        wk->timer2 = timer_tbl__192[*(u8 *)&wk->unk_021];
        wk->disp_on = 0;
        wk->routine_1++;
        wk->ang_z = 0;
    case 1:
        wk->timer = 0;
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if (t >= 0) {
            break;
        }
        wk->routine_1++;
        wk->disp_on = 1;
        break;
    case 2:
        if (wk->timer > set04_time_tbl[wk->unk_020]) {
            wk->routine_0 = 2;
        }
        break;
    }
}
