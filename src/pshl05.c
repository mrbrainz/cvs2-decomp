#include "common.h"
#include "plw.h"
#include "m2c.h"
void type04_mov_0029DDB0(PLW *wk);
void type03_mov_0029DB10(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_jmp_tbl__52[])();
void type00_move_0029D350();
s32 Push_hitck();
void pshl05_ers();
s32 pshl_hit_stop_ck();

static void pshl05_move();
s32 pshl05_set();
s32 pshl05_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl05_move;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->is_square = 0;
        arg0->shell_cnt += 1;
        arg0->link = temp_v0;
        temp_v0->owner = arg0;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl05_jmp_tbl__44[])();
static void pshl05_move();
static void pshl05_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl05_jmp_tbl__44[wk->unk_020]();
}

void type00_move_0029D350(PLW *wk) {
    type00_jmp_tbl__52[wk->routine_0]();
}

extern s32 type00_spd_tbl[];
void type00_int_0029D370(PLW *wk);
void type00_int_0029D370(PLW *wk) {
    PLW *temp_s0;
    s16 temp_s2;
    s16 temp_s2_2;
    s16 temp_s2_3;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    pshl_tbl_set((s32) wk, 0);
    wk->unk_154[0] = 1;
    wk->shl_kaesi_ok = 1;
    wk->shl_golf_ok = 1;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, (s32 *) &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->strength);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_y *= 0.6f;
    if (temp_s0->dir == 0) {
        temp_s2 = temp_s0->pos_x;
        wk->pos_x = temp_s2 - (s16)(89.0f * temp_s0->scale_x);
    } else {
        temp_s2_2 = temp_s0->pos_x;
        wk->pos_x = temp_s2_2 + (s16)(89.0f * temp_s0->scale_x);
    }
    temp_s2_3 = temp_s0->pos_y;
    wk->pos_y = temp_s2_3 + (s16)(54.0f * temp_s0->scale_y);
    wk->vel_x = type00_spd_tbl[wk->strength];
    wk->acc_x = 0;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
    }
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->timer2 = 0;
}

void type00_mov_0029D520();
void type00_mov_0029D520(PLW *wk) {
    shell_char_move();
    pl_rate_add_x(wk);
    if (screen_lr_ck(wk) == 0) {
        wk->disp_on = 0;
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->work_status = WORK_STATUS_HIT;
    }
}

extern void (*type01_jmp_tbl__73[])();
void type01_move_0029D580();
void type01_move_0029D580(PLW *wk) {
    type01_jmp_tbl__73[wk->routine_0]();
}

void type01_mov_0029D6B0();
extern u8 type01_time_t[];
void type01_int_0029D5A0(PLW *wk);
void type01_int_0029D5A0(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a2;
    u8 *temp_v1;
    u8 temp_a1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 4);
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_a2 = temp_s0->dir;
    wk->dir = temp_a2;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    temp_a1 = wk->strength;
    wk->timer = (s16) *((u8 *)type01_time_t + temp_a1);
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->timer2 = 0;
    type01_mov_0029D6B0(wk, temp_a1, temp_a2, 1);
}

static M2C_UNK type01_pos_set(void * arg0, void * arg1);
void type01_mov_0029D6B0(void *arg0) {
    s16 temp_a0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x18);
    shell_char_move();
    type01_pos_set(arg0, temp_s1);
    if ((M2C_FIELD(temp_s1, s8 *, 4) != 1) || (M2C_FIELD(temp_s1, s8 *, 5) != 0) || (M2C_FIELD(temp_s1, s8 *, 6) != 7)) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, s8 *, 0) = 2;
        M2C_FIELD(arg0, s16 *, 0x1E) = 1;
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    if (M2C_FIELD(temp_s1, u8 *, 0x192) != 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, s8 *, 0) = 2;
        M2C_FIELD(arg0, s16 *, 0x1E) = 1;
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    temp_a0 = M2C_FIELD(arg0, s16 *, 0x1C);
    M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, s8 *, 0) = 2;
        M2C_FIELD(arg0, s16 *, 0x1E) = 1;
    }
}

extern void (*type02_jmp_tbl__95[])();
void type02_move_0029D7A0();
void type02_move_0029D7A0(PLW *wk) {
    type02_jmp_tbl__95[wk->routine_0]();
}

void type02_mov_0029D8D0();
extern u8 type02_time_t[];
void type02_int_0029D7C0(PLW *wk);
void type02_int_0029D7C0(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a2;
    u8 *temp_v1;
    u8 temp_a1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    pshl_tbl_set((s32) wk, 0);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 8);
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_a2 = temp_s0->dir;
    wk->dir = temp_a2;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    temp_a1 = wk->strength;
    wk->timer = (s16) *((u8 *)type02_time_t + temp_a1);
    wk->timer2 = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type02_mov_0029D8D0(wk, temp_a1, temp_a2, 1);
}

static s32 type02_pos_set(void *arg0, void *arg1);
void type02_mov_0029D8D0(void *arg0) {
    s16 temp_a0;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x18);
    shell_char_move();
    type02_pos_set(arg0, temp_s1);
    if ((M2C_FIELD(temp_s1, s8 *, 4) != 1) || (M2C_FIELD(temp_s1, s8 *, 5) != 0) || (M2C_FIELD(temp_s1, s8 *, 6) != 7)) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, s8 *, 0) = 2;
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    if (M2C_FIELD(temp_s1, u8 *, 0x192) != 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, s8 *, 0) = 2;
        M2C_FIELD(arg0, s16 *, 0x1E) = 1;
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    temp_a0 = M2C_FIELD(arg0, s16 *, 0x1C);
    M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 5) = 0;
        M2C_FIELD(arg0, s16 *, 0x1E) = 1;
        M2C_FIELD(arg0, s8 *, 0) = 2;
    }
}

extern void (*type03_jmp_tbl__117[])();
void type03_move_0029D9C0();
void type03_move_0029D9C0(PLW *wk) {
    type03_jmp_tbl__117[wk->routine_0]();
}

extern u8 type03_tama_t[];
extern u8 type03_time_t[];
void type03_int_0029D9E0(PLW *wk);
void type03_int_0029D9E0(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->vital = (s16) *((u8 *)type03_tama_t + wk->strength);
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, (wk->strength + 1) & 0xFF);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 0xC);
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->timer = (s16) *((u8 *)type03_time_t + wk->strength);
    wk->timer2 = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type03_mov_0029DB10(wk);
}

static void type03_pos_set_0029E480(void *arg0, void *arg1);
void type03_mov_0029DB10(PLW *wk)
{
  PLW *temp_s1;
  s16 temp_a0;
  s8 temp_v1;
  u8 temp_v1_2;
  temp_s1 = wk->owner;
  type03_pos_set_0029E480(wk, temp_s1);
  if (pshl_hit_stop_ck(wk) == 0)
  {
    shell_char_move(wk);
    if (((temp_s1->routine_0 != ROUTINE_0_MOVE) || (temp_s1->routine_1 != 0)) || (temp_s1->routine_2 != 8))
    {
      wk->routine_0 += 1;
      wk->work_status = WORK_STATUS_HIT;
      wk->disp_on = 0;
      return;
    }
    if (((u8) temp_s1->unk_190[2]) != 0)
    {
      wk->routine_0 += 1;
      wk->routine_1 = 0;
      wk->work_status = WORK_STATUS_HIT;
      wk->timer2 = 1;
      wk->disp_on = 0;
      return;
    }
    temp_a0 = wk->timer;
    wk->timer = temp_a0 - 1;
    if (temp_a0 == 0)
    {
      wk->routine_0 += 1;
      wk->work_status = WORK_STATUS_HIT;
      wk->timer2 = 1;
      return;
    }
    if (wk->routine_1 != 0)
    {
      temp_v1 = wk->routine_2;
      if (temp_v1 == 0)
      {
        wk->routine_2 = temp_v1 + 1;
        *((&wk->unk_08F) + 0) = 8;
        return;
      }
      temp_v1_2 = ((u8) (*((&wk->unk_08F) + 0))) - 1;
      *((&wk->unk_08F) + 0) = ((u8) (*((&wk->unk_08F) + 0))) - 1;
      if (!(temp_v1_2 & 0xFF))
      {
        wk->work_status = WORK_STATUS_ACTIVE;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        pshl_tbl_set((s32) wk, (wk->strength + 1) & 0xFF);
      }
      return;
    }
  }
}

extern void (*type04_jmp_tbl__148[])();
void type04_move_0029DC60();
void type04_move_0029DC60(PLW *wk) {
    type04_jmp_tbl__148[wk->routine_0]();
}

extern u8 type04_tama_t[];
extern u8 type04_time_t[];
void type04_int_0029DC80(PLW *wk);
void type04_int_0029DC80(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->vital = (s16) *((u8 *)type04_tama_t + wk->strength);
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, (wk->strength + 1) & 0xFF);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 0x10);
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->timer = (s16) *((u8 *)type04_time_t + wk->strength);
    wk->timer2 = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type04_mov_0029DDB0(wk);
}

static s32 type04_pos_set(void *arg0, void *arg1);
void type04_mov_0029DDB0(PLW *wk)
{
  PLW *temp_s1;
  s16 temp_a0;
  s8 temp_v1;
  u8 temp_v1_2;
  temp_s1 = wk->owner;
  type04_pos_set(wk, temp_s1);
  if (pshl_hit_stop_ck(wk) == 0)
  {
    shell_char_move(wk);
    if (((temp_s1->routine_0 != ROUTINE_0_MOVE) || (temp_s1->routine_1 != 0)) || (temp_s1->routine_2 != 8))
    {
      wk->routine_0 += 1;
      wk->work_status = WORK_STATUS_HIT;
      wk->disp_on = 0;
      return;
    }
    if (((u8) temp_s1->unk_190[2]) != 0)
    {
      wk->routine_0 += 1;
      wk->routine_1 = 0;
      wk->work_status = WORK_STATUS_HIT;
      wk->timer2 = 1;
      wk->disp_on = 0;
      return;
    }
    temp_a0 = wk->timer;
    wk->timer = temp_a0 - 1;
    if (temp_a0 == 0)
    {
      wk->routine_0 += 1;
      wk->work_status = WORK_STATUS_HIT;
      wk->timer2 = 1;
      return;
    }
    if (wk->routine_1 != 0)
    {
      temp_v1 = wk->routine_2;
      if (temp_v1 == 0)
      {
        wk->routine_2 = temp_v1 + 1;
        *((&wk->unk_08F) + 0) = 8;
        return;
      }
      temp_v1_2 = ((u8) (*((&wk->unk_08F) + 0))) - 1;
      *((&wk->unk_08F) + 0) = ((u8) (*((&wk->unk_08F) + 0))) - 1;
      if (!(temp_v1_2 & 0xFF))
      {
        wk->work_status = WORK_STATUS_ACTIVE;
        wk->routine_1 = 0;
        wk->routine_2 = 0;
        pshl_tbl_set((s32) wk, (wk->strength + 1) & 0xFF);
      }
      return;
    }
  }
}

extern void (*type05_jmp_tbl__179[])();
void type05_move_0029DF00();
void type05_move_0029DF00(PLW *wk) {
    type05_jmp_tbl__179[wk->routine_0]();
}

extern u8 type05_tama_t[];
extern u8 type05_time_t[];
void type05_mov_0029E050(PLW *wk);
void type05_int_0029DF20(PLW *wk);
void type05_int_0029DF20(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->vital = (s16) *((u8 *)type05_tama_t + wk->strength);
    wk->unk_146 = (s16) wk->vital;
    pshl_tbl_set((s32) wk, (wk->strength + 1) & 0xFF);
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], wk->strength + 0x14);
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x10;
    wk->unk_0A8[2] = 0x10;
    wk->timer = (s16) *((u8 *)type05_time_t + wk->strength);
    wk->timer2 = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type05_mov_0029E050(wk);
}

void type05_mov_0029E050(PLW *wk) {
    PLW *temp_s1;
    s16 temp_a0;
    s8 temp_v1;
    s32 temp_v1_2;

    temp_s1 = wk->owner;
    type05_pos_set_0029E5B0(wk, temp_s1);
    if (pshl_hit_stop_ck(wk) == 0) {
        shell_char_move(wk);
        if ((u8) temp_s1->unk_190[2] != 0) {
            wk->routine_0 += 1;
            wk->work_status = WORK_STATUS_HIT;
            wk->disp_on = 0;
            return;
        }
        if (wk->routine_1 != 0) {
            temp_v1 = wk->routine_2;
            if (temp_v1 == 0) {
                wk->routine_2 = temp_v1 + 1;
                *(u8 *)&wk->unk_08F = 8;
            } else {
                temp_v1_2 = *(volatile u8 *)&wk->unk_08F - 1;
                *(u8 *)&wk->unk_08F = temp_v1_2;
                if ((u8)temp_v1_2 == 0) {
                    wk->work_status = WORK_STATUS_ACTIVE;
                    wk->routine_1 = 0;
                    wk->routine_2 = 0;
                    pshl_tbl_set((s32) wk, (wk->strength + 1) & 0xFF);
                }
            }
            return;
        }
        {
            if ((temp_s1->routine_0 != ROUTINE_0_MOVE) || (temp_s1->routine_1 != 0) || (temp_s1->routine_2 != 8)) {
                wk->routine_0 += 1;
                wk->work_status = WORK_STATUS_HIT;
                wk->disp_on = 0;
                return;
            }
            temp_a0 = wk->timer;
            wk->timer = temp_a0 - 1;
            if (temp_a0 == 0) {
                wk->routine_0 += 1;
                wk->work_status = WORK_STATUS_HIT;
                wk->timer2 = 1;
            }
        }
    }
}

extern void (*pshl05_die_tbl__211[2])();
void pshl05_die();
void pshl05_die(PLW *wk) {
    pshl05_die_tbl__211[wk->step]();
}

extern u8 die_chr_t[];
void pshl05_die_int(PLW *wk);
void pshl05_die_int(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;
    u8 *temp_a3;

    temp_v1 = wk->owner;
    temp_a1 = temp_v1->opp;
    wk->step += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a1->shell_cnt -= 1;
        if (temp_a1->shell == wk) {
            temp_a1->shell = 0;
        }
    } else {
        temp_v1->shell_cnt -= 1;
        temp_v1->shell = 0;
    }
    temp_a3 = temp_v1->cd->anim;
    shell_char_set(wk, &temp_a3[M2C_FIELD(temp_a3, s32 *, 8)], (s32) *((wk->unk_020 * 2) + (die_chr_t + wk->timer2)));
}

void pshl05_die_mov();
void pshl05_die_mov(PLW *wk) {
    struct { s8 p[0x14]; s32 v; } *fa_temp_v1_14;
    PLW *temp_v1;

    temp_v1 = wk->owner;

    fa_temp_v1_14 = (void *)temp_v1;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        if (wk == temp_v1->link) {
            fa_temp_v1_14->v = 0;
        }
    }
    shell_char_move();
}

extern void (*type01_die_tbl__234[2])();
void type01_die_0029E2A0();
void type01_die_0029E2A0(PLW *wk) {
    type01_die_tbl__234[wk->step]();
}

void type01_die_int(PLW *wk);
void type01_die_int(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;
    u8 *temp_v1_2;

    temp_v1 = wk->owner;
    temp_a1 = temp_v1->opp;
    wk->step += 1;
    if (wk->unk_14F[2] != 0) {
        temp_a1->shell_cnt -= 1;
        if (temp_a1->shell == wk) {
            temp_a1->shell = 0;
        }
    } else {
        temp_v1->shell_cnt -= 1;
        temp_v1->shell = 0;
    }
    temp_v1_2 = temp_v1->cd->anim;
    shell_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 8)], 7);
}

void pshl05_ers(PLW *wk) {
    wk->disp_on = 0;
    Push_hitck();
}

s32 fptosi(f32);
static M2C_UNK type01_pos_set(void * arg0, void * arg1) {
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_v0;

    if (M2C_FIELD(arg1, s8 *, 0xA4) == 0) {
        temp_s2 = M2C_FIELD(arg1, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2 - fptosi(112.0f * M2C_FIELD(arg1, f32 *, 0x48));
    } else {
        temp_s2_2 = M2C_FIELD(arg1, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2_2 + fptosi(112.0f * M2C_FIELD(arg1, f32 *, 0x48));
    }
    temp_s2_3 = M2C_FIELD(arg1, s16 *, 0x42);
    temp_v0 = fptosi(54.0f * M2C_FIELD(arg1, f32 *, 0x4C));
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (temp_s2_3 + temp_v0);
    return temp_v0;
}

static s32 type02_pos_set(void *arg0, void *arg1) {
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_v0;

    if (M2C_FIELD(arg1, s8 *, 0xA4) == 0) {
        temp_s2 = M2C_FIELD(arg1, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2 - fptosi(82.0f * M2C_FIELD(arg1, f32 *, 0x48));
    } else {
        temp_s2_2 = M2C_FIELD(arg1, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2_2 + fptosi(82.0f * M2C_FIELD(arg1, f32 *, 0x48));
    }
    temp_s2_3 = M2C_FIELD(arg1, s16 *, 0x42);
    temp_v0 = fptosi(115.0f * M2C_FIELD(arg1, f32 *, 0x4C));
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (temp_s2_3 + temp_v0);
    return temp_v0;
}

static void type03_pos_set_0029E480(void *arg0, void *arg1) {
    s32 temp_s2;
    s32 temp_s2_2;

    if (M2C_FIELD(arg1, s8 *, 0xA4) == 0) {
        temp_s2 = M2C_FIELD(arg1, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2 - fptosi(64.0f * M2C_FIELD(arg1, f32 *, 0x48));
    } else {
        temp_s2_2 = M2C_FIELD(arg1, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2_2 + fptosi(64.0f * M2C_FIELD(arg1, f32 *, 0x48));
    }
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) M2C_FIELD(arg1, s16 *, 0x42);
}

static s32 type04_pos_set(void *arg0, void *arg1) {
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_v0;

    if (M2C_FIELD(arg1, s8 *, 0xA4) == 0) {
        temp_s2 = M2C_FIELD(arg1, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2 - fptosi(82.0f * M2C_FIELD(arg1, f32 *, 0x48));
    } else {
        temp_s2_2 = M2C_FIELD(arg1, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2_2 + fptosi(82.0f * M2C_FIELD(arg1, f32 *, 0x48));
    }
    temp_s2_3 = M2C_FIELD(arg1, s16 *, 0x42);
    temp_v0 = fptosi(115.0f * M2C_FIELD(arg1, f32 *, 0x4C));
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (temp_s2_3 + temp_v0);
    return temp_v0;
}

static s32 type05_pos_set_0029E5B0(void *arg0, void *arg1);
static s32 type05_pos_set_0029E5B0(void *arg0, void *arg1) {
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_v0;

    if (M2C_FIELD(arg1, s8 *, 0xA4) == 0) {
        temp_s2 = M2C_FIELD(arg1, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2 - fptosi(124.0f * M2C_FIELD(arg1, f32 *, 0x48));
    } else {
        temp_s2_2 = M2C_FIELD(arg1, s16 *, 0x3E);
        M2C_FIELD(arg0, s16 *, 0x3E) = temp_s2_2 + fptosi(124.0f * M2C_FIELD(arg1, f32 *, 0x48));
    }
    temp_s2_3 = M2C_FIELD(arg1, s16 *, 0x42);
    temp_v0 = fptosi(54.0f * M2C_FIELD(arg1, f32 *, 0x4C));
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (temp_s2_3 + temp_v0);
    return temp_v0;
}
