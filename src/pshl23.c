#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_hitck();
void pshl23_ers();

extern void (*pshl23_jmp_tbl__53[])();
static void pshl23_move();
s32 fptosi(f32);
s32 pshl23_set(PLW *arg0, PLW *arg1);
s32 pshl23_set(PLW *arg0, PLW *arg1)
{
  PLW *temp_v0;
  void *r;
  s16 y1;
  s32 y0;
  s16 res;
  f32 sc;
  r = (void *) Pull_hitck(0, 0x80, 0);
  temp_v0 = r;
  if (r != 0)
  {
    temp_v0->work_status = WORK_STATUS_ACTIVE;
    temp_v0->move = pshl23_move;
    temp_v0->owner = arg0;
    temp_v0->char_id = arg0->char_id;
    temp_v0->pl_slot = arg0->slot;
    temp_v0->is_square = 0;
    temp_v0->unk_020 = arg0->strength;
    temp_v0->strength = arg0->strength;
    temp_v0->side = arg0->side;
    temp_v0->oricom_timer = arg0->oricom_timer;
    temp_v0->ratio = arg0->ratio;
    y1 = arg1->pos_y;
    y0 = arg0->pos_y;
    sc = arg0->scale_y;
    res = y1;
    if (((f32) y1) < (((f32) y0) + (32.0f * sc)))
    {
      res = y0 + fptosi(32.0f * sc);
    }
    else
      if (!(((f32) y1) <= (((f32) y0) + (64.0f * sc))))
    {
      res = y0 + fptosi(64.0f * sc);
    }
    temp_v0->pos_y = res;
    temp_v0->obj_prio = 2;
    arg0->shell_cnt += 1;
  }
  arg0->shell = temp_v0;
  return (s32) temp_v0;
}

static void pshl23_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl23_jmp_tbl__53[wk->routine_0]();
}

typedef struct { f32 x, y, z; } V3f;
extern struct { s32 x; s32 y; } pshl23_spd_tbl[];
void pshl23_int(PLW *wk);
void pshl23_int(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->cd = temp_s0->cd;
    wk->vital = 0;
    wk->unk_146 = wk->vital;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0);
    wk->vel_x = pshl23_spd_tbl[wk->unk_020].x;
    wk->vel_y = pshl23_spd_tbl[wk->unk_020].y;
    if (temp_s0->dir == 0) {
        wk->vel_x = -wk->vel_x;
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - (s16)(64.0f * temp_s0->scale_x);
    } else {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 + (s16)(64.0f * temp_s0->scale_x);
    }
    wk->disp_flags = temp_s0->disp_flags;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    M2C_FIELD(wk, s32 *, 0x60) = 0x3F800000;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
}

void pshl23_mov();
void pshl23_mov(PLW *wk) {
    PLW *temp_s0;
    s16 temp_a0;

    temp_s0 = wk->owner;
    if (pshl_hit_stop_ck() == 0) {
        shell_char_move(wk);
        if (wk->frm_03 == 0) {
            wk->pos_fx_x += wk->vel_x;
            wk->pos_fx_y += wk->vel_y;
        }
        if (screen_lr_ck(wk) == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            return;
        }
        temp_a0 = wk->timer;
        wk->timer = temp_a0 - 1;
        if (temp_a0 <= 0) {
            wk->routine_0 = wk->routine_0 + 1;
            goto block_9;
        }
        if (wk->pos_y < temp_s0->ground_y) {
            wk->routine_0 = wk->routine_0 + 1;
block_9:;
        }
    }
}

void pshl23_die(PLW *arg0, s32 arg1, s32 arg2);
void pshl23_die(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_a1;
    PLW *temp_v1;
    s8 temp_v0;
    u8 *temp_v1_2;

    temp_v1 = arg0->owner;
    temp_v0 = arg0->routine_1;
    temp_a1 = temp_v1->opp;
    if (temp_v0 == 0) {
        arg0->routine_1 = temp_v0 + 1;
        if (arg0->unk_14F[2] != 0) {
            temp_a1->shell_cnt -= 1;
            if (temp_a1->shell == arg0) {
                temp_a1->shell = 0;
            }
        } else {
            temp_v1->shell_cnt -= 1;
            temp_v1->shell = 0;
        }
        temp_v1_2 = temp_v1->cd->anim;
        shell_char_set(arg0, temp_v1_2 + M2C_FIELD(temp_v1_2, s32 *, 8), 1);
        return;
    }
    shell_char_move((s32) arg0, (s32) temp_a1, arg2);
    if ((s8) arg0->frm_flags < 0) {
        arg0->routine_0 += 1;
        arg0->routine_1 = 0;
    }
}

void pshl23_ers(PLW *wk) {
    Push_hitck();
}
