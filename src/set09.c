#include "common.h"
#include "plw.h"
#include "m2c.h"

static void ef_work_comn(void *arg0, s16 arg1, s16 arg2, s32 arg3, s8 arg4);
void ef_explosion_set(void *arg0, s16 arg1, s16 arg2);
void ef_explosion_set(void *arg0, s16 arg1, s16 arg2) {
    s8 r;

    if (*(s8 *)((u8 *)arg0 + 0xA4) != 0) {
        arg1 = *(s16 *)((u8 *)arg0 + 0x3E) - arg1;
    } else {
        arg1 = *(s16 *)((u8 *)arg0 + 0x3E) + arg1;
    }
    arg2 = arg2 + *(s16 *)((u8 *)arg0 + 0x42);
    r = Rnd() & 0xF;
    ef_work_comn(arg0, arg1, arg2, 0, r);
    ef_work_comn(arg0, arg1, arg2, 1, r);
}

extern u8 model_work[];
extern u8 set09_mdl_tbl[2];
static void set09_mv(PLW *wk);
static void ef_work_comn(void *arg0, s16 arg1, s16 arg2, s32 arg3, s8 arg4)
{
  struct 
  {
    s8 p[0x20];
    s8 v;
  } *fa_temp_v0_20;
  struct 
  {
    s8 p[0x21];
    u8 v;
  } *fa_temp_v0_21;
  struct 
  {
    s8 p[0x24];
    s8 v;
  } *fa_temp_v0_24;
  struct 
  {
    s8 p[0x26];
    s8 v;
  } *fa_temp_v0_26;
  struct 
  {
    s8 p[0x27];
    s8 v;
  } *fa_temp_v0_27;
  struct 
  {
    s8 p[0x28];
    s32 v;
  } *fa_temp_v0_28;
  struct 
  {
    s8 p[0x3e];
    s16 v;
  } *fa_temp_v0_3E;
  struct 
  {
    s8 p[0x42];
    s16 v;
  } *fa_temp_v0_42;
  struct 
  {
    s8 p[0x48];
    s32 v;
  } *fa_temp_v0_48;
  struct 
  {
    s8 p[0x4c];
    s32 v;
  } *fa_temp_v0_4C;
  struct 
  {
    s8 p[0x50];
    s32 v;
  } *fa_temp_v0_50;
  struct 
  {
    s8 p[0x64];
    s32 v;
  } *fa_temp_v0_64;
  struct 
  {
    s8 p[0x68];
    s32 v;
  } *fa_temp_v0_68;
  struct 
  {
    s8 p[0x6c];
    s32 v;
  } *fa_temp_v0_6C;
  struct 
  {
    s8 p[0x88];
    s16 v;
  } *fa_temp_v0_88;
  struct 
  {
    s8 p[0x8c];
    s8 v;
  } *fa_temp_v0_8C;
  struct 
  {
    s8 p[0xa4];
    s8 v;
  } *fa_temp_v0_A4;
  struct 
  {
    s8 p[0xac];
    s16 v;
  } *fa_temp_v0_AC;
  struct 
  {
    s8 p[0x1];
    s8 v;
  } *fa_temp_v0_1;
  void *temp_v0;
  temp_v0 = (void *) Pull_work(0, 3, 0);
  fa_temp_v0_1 = (void *) temp_v0;
  fa_temp_v0_AC = (void *) temp_v0;
  fa_temp_v0_A4 = (void *) temp_v0;
  fa_temp_v0_8C = (void *) temp_v0;
  fa_temp_v0_88 = (void *) temp_v0;
  fa_temp_v0_6C = (void *) temp_v0;
  fa_temp_v0_68 = (void *) temp_v0;
  fa_temp_v0_64 = (void *) temp_v0;
  fa_temp_v0_50 = (void *) temp_v0;
  fa_temp_v0_4C = (void *) temp_v0;
  fa_temp_v0_48 = (void *) temp_v0;
  fa_temp_v0_42 = (void *) temp_v0;
  fa_temp_v0_3E = (void *) temp_v0;
  fa_temp_v0_28 = (void *) temp_v0;
  fa_temp_v0_27 = (void *) temp_v0;
  fa_temp_v0_26 = (void *) temp_v0;
  fa_temp_v0_24 = (void *) temp_v0;
  fa_temp_v0_21 = (void *) temp_v0;
  fa_temp_v0_20 = (void *) temp_v0;
  if (temp_v0 != 0)
  {
    *((M2C_UNK **) (((s8 *) temp_v0) + 0x10)) = (void *) set09_mv;
    *((void **) (((s8 *) temp_v0) + 0x18)) = arg0;
    fa_temp_v0_1->v = (s8) (*((s8 *) (((s8 *) arg0) + 1)));
    fa_temp_v0_8C->v = (s8) (*((s8 *) (((s8 *) arg0) + 0x548)));
    fa_temp_v0_28->v = 0;
    fa_temp_v0_20->v = arg3;
    fa_temp_v0_21->v = arg4;
    fa_temp_v0_88->v = (s16) set09_mdl_tbl[fa_temp_v0_20->v];
    *((u8 **) (((s8 *) temp_v0) + 0x2C)) = (u8 *) (model_work + 0x20);
    fa_temp_v0_24->v = (s8) ((arg3 != 0) ? (2) : (5));
    fa_temp_v0_3E->v = arg1;
    fa_temp_v0_42->v = arg2;
    fa_temp_v0_4C->v = (fa_temp_v0_48->v = 0x3FE66666);
    fa_temp_v0_50->v = 0x3F800000;
    fa_temp_v0_A4->v = (s8) (*((s8 *) (((s8 *) arg0) + 0xA4)));
    fa_temp_v0_AC->v = (s16) ((fa_temp_v0_21->v << 0xC) + 0x800);
    if (arg3 == 0)
    {
      fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 0x400);
      fa_temp_v0_6C->v = 0x3F800000;
      fa_temp_v0_68->v = 0x3F800000;
      fa_temp_v0_64->v = 0x3F800000;
    }
    fa_temp_v0_26->v = 4;
    fa_temp_v0_27->v = 1;
    fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 0x40);
  }
}

static void set09_char_set();
static s32 set09_char_move(void *arg0);
f32 motion_float_liner(s32, s32, s32);
extern s32 mot_data_tbl_00395FC0[2][2];
extern void *set09_char_tbl[2];
extern s8 set09_mot_cnt[2][2];
extern u8 set09_time_tbl[2];
static void set09_mv(PLW *wk) {
    f32 f;
    s32 n2;

    switch (wk->routine_0) {
    case 0:
        wk->disp_on = 1;
        wk->routine_0 += 1;
        wk->timer = 0;
        set09_char_set(wk, set09_char_tbl[wk->unk_020]);
        /* fallthrough */
    case 1:
        n2 = wk->unk_020 * 2;
        wk->scale_x = 1.8f * (motion_float_liner((&mot_data_tbl_00395FC0[0][0])[n2], wk->timer, (&set09_mot_cnt[0][0])[n2]) / 16.0f);
        n2 = wk->unk_020 * 2;
        wk->scale_y = 1.8f * (motion_float_liner((&mot_data_tbl_00395FC0[0][0])[n2], wk->timer, (&set09_mot_cnt[0][0])[n2]) / 16.0f);
        n2 = wk->unk_020 * 2;
        f = motion_float_liner((&mot_data_tbl_00395FC0[0][1])[n2], wk->timer, (&set09_mot_cnt[0][1])[n2]) / 16.0f;
        wk->color_r = f;
        wk->color_b = f;
        wk->color_g = f;
        wk->timer += 1;
        if (wk->timer >= set09_time_tbl[wk->unk_020]) {
            wk->timer = set09_time_tbl[wk->unk_020];
        }
        if (M2C_FIELD(Sys, s16 *, 0x11C) <= -1) {
            wk->disp_on = 0;
        } else {
            wk->disp_on = 1;
        }
        if ((s8)set09_char_move(wk) < 0) {
            Push_work(wk);
        }
        break;
    }
}

extern u8 model_work[];
static void set09_char_set(void *arg0, void *arg1) {
    M2C_FIELD(arg0, void **, 0xB8) = arg1;
    M2C_FIELD(arg0, s8 *, 0x90) = (s8) M2C_FIELD(arg1, s8 *, 0);
    M2C_FIELD(arg0, s8 *, 0x91) = (s8) M2C_FIELD(arg1, s8 *, 1);
    M2C_FIELD(arg0, s16 *, 0x92) = (s16) M2C_FIELD(arg1, s16 *, 2);
    M2C_FIELD(arg0, s16 *, 0x88) = (s16) M2C_FIELD(arg1, s16 *, 2);
    M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x20);
}

static s32 set09_char_move(void *arg0) {
    s8 *p = M2C_FIELD(arg0, s8 **, 0xB8);
    s32 r = 0;

    if ((s8)--M2C_FIELD(arg0, s8 *, 0x90) == 0 && (r = (s8)(M2C_FIELD(arg0, s8 *, 0x91) & 0x80)) == 0) {
        set09_char_set(arg0, p + 4);
    }
    return r;
}
