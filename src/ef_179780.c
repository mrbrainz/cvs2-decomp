#include "common.h"
#include "plw.h"
static void ef_fire_pl_die();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void ef_fire_die();
extern void (*ef_fire_jmp_tbl__65[])();
static void ef_fire_move();
#include "m2c.h"
s32 Push_work();
void ef_fire_ers();

typedef struct { u8 pad[0x18a]; u8 first; u8 pad2[10]; u8 second; } StatusW;
static s32 status_check(StatusW *arg0);
void *Pull_work(s32 arg0, s32 arg1, s32 arg2);
void ef_fire_set(PLW *wk);
void ef_fire_set(PLW *wk) {
    s32 i;
    PLW *ef;

    if (status_check((void *)wk) == -1) {
        return;
    }
    for (i = 0; i < 4; i++) {
        ef = (PLW *)Pull_work(0, 3, 0);
        if (ef == 0) {
            ef_fire_pl_die(wk);
            return;
        }
        ef->move = (void (*)(struct PLW *))ef_fire_move;
        ef->owner = wk;
        ef->char_id = wk->char_id;
        ef->disp_flags = 1;
        ef->unk_023 = i;
        ef->unk_08D[0] = 0;
        ef->vel_x = ((u8 *)wk)[0x18A];
        ef->unk_020 = 0;
        ef->timer = 0;
        ef->timer2 = 0;
        ef->blend_src = 4;
        ef->blend_dst = 1;
        ef->obj_prio = wk->obj_prio;
        ef->sort_prio = -1;
    }
}

static s32 status_check(StatusW *arg0) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = arg0->first;
    if (temp_v1 == 0) {
        arg0->first = (u8) arg0->second;
        return 0;
    }
    temp_v0 = arg0->second;
    if (temp_v1 == temp_v0) {
        return -1;
    }
    arg0->first = temp_v0;
    return 0;
}

static void ef_fire_move(void *arg0) {
    ef_fire_jmp_tbl__65[M2C_FIELD(arg0, s8 *, 4)]();
}

typedef struct { u8 *a; u8 *b; } FireDtEnt;
extern struct { FireDtEnt *tbl; u32 col; } dt_tbl_00387DC0[];
extern u8 model_work[];
static void ef_fire_sub_ini(PLW *wk);
void ef_fire_int(PLW *wk);
void ef_fire_int(PLW *wk) {
    PLW *ow;

    ow = wk->owner;
    wk->routine_0++;
    wk->routine_1 = 0;
    wk->vel_y = *dt_tbl_00387DC0[wk->vel_x].tbl[wk->unk_023].a;
    wk->acc_x = *dt_tbl_00387DC0[wk->vel_x].tbl[wk->unk_023].b;
    wk->dir = 0;
    ef_fire_sub_ini(wk);
    wk->disp_flags |= 0x400;
    wk->color_r = ((dt_tbl_00387DC0[wk->vel_x].col >> 16) & 0xFF) / 255.0f;
    wk->color_g = ((dt_tbl_00387DC0[wk->vel_x].col >> 8) & 0xFF) / 255.0f;
    wk->color_b = (u8)dt_tbl_00387DC0[wk->vel_x].col / 255.0f;
    wk->disp_flags |= 0x10;
    wk->scale_x = 4.0f;
    wk->scale_y = 4.0f;
    wk->scale_z = 4.0f;
    wk->unk_021 = wk->vel_y;
    wk->model_id = (u8)wk->unk_021;
    wk->model = model_work + 0x20;
    wk->obj_prio = ow->obj_prio;
    wk->disp_on = 1;
}

void ef_fire_mov(PLW *wk);
void ef_fire_mov(PLW *wk) {
    PLW *pl;
    s8 st;
    u8 v;

    pl = wk->owner;
    st = pl->routine_1;
    if (st == 4 || (u32)(st - 5) < 2U) {
        ((u8 *)pl)[0x18A] = 0;
        ef_fire_pl_die(pl);
        wk->disp_on = 0;
        wk->routine_0 += 1;
        return;
    }
    v = pl->elem_kind;
    if (v == 0) {
        if (wk->vel_x != v) {
            ((u8 *)pl)[0x18A] = v;
            wk->vel_x = ((u8 *)pl)[0x18A];
            ef_fire_pl_die(pl);
        }
        ef_fire_sub_ini(wk);
        wk->model_id = ((u8 *)wk)[0x98] + wk->timer2;
        wk->model = model_work + 0x20;
        wk->timer2 += 1;
        if (wk->timer2 >= 8) {
            wk->disp_on = 0;
            wk->routine_0 += 1;
        }
        return;
    }
    if (((u8 *)pl)[0x18A] != wk->vel_x) {
        wk->disp_on = 0;
        wk->routine_0 += 1;
        return;
    }
    wk->timer += 1;
    if (wk->timer >= 8) {
        wk->timer = 0;
    }
    wk->obj_prio = pl->obj_prio;
    ef_fire_sub_ini(wk);
    wk->model_id = ((u8 *)wk)[0x94] + wk->timer;
    wk->model = model_work + 0x20;
}

static void ef_fire_pl_die(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
}

void ef_fire_die(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 0;
    ef_fire_ers();
}

void ef_fire_ers(void) {
    Push_work();
}

static void ef_fire_sub_ini(PLW *wk) {
    typedef struct { f32 x, y, z; } FireV3;
    s32 sign;
    s32 p;
    PLW *ow;
    u8 *hit;

    ow = wk->owner;
    hit = ow->cd->hit;
    p = *(s32 *)(hit + 0x18);
    p = (s32)hit + p;
    p += ow->frame->unk_0F[2] * 16;
    wk->dir = 0;
    sign = ow->dir;
    sign = (s8)((sign == 0) ? 1 : -1);
    *(FireV3 *)&wk->pos_fx_x = *(FireV3 *)&ow->pos_fx_x;
    wk->pos_x += sign * *(s16 *)(p + wk->unk_023 * 4);
    wk->pos_y += *(s16 *)((wk->unk_023 << 2) + p + 2);
}
