#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void ef_piyo_die();
extern void (*ef_piyo_jmp_tbl__54[])();
static void ef_piyo_move();
#include "m2c.h"
s32 Push_work();
void ef_piyo_ers();

void ef_piyo_set(PLW *wk);
void ef_piyo_set(PLW *wk) {
    s32 i;
    PLW *ef;

    for (i = 0; i < 4; i++) {
        ef = (PLW *)Pull_work(0, 4, 0);
        if (ef == 0) {
            return;
        }
        ef->move = ef_piyo_move;
        ef->owner = wk;
        ef->char_id = wk->char_id;
        ef->pl_slot = wk->pl_slot;
        ef->disp_flags = 0x11;
        ef->unk_023 = i;
        ef->dir = wk->dir;
        ef->ang_z = 0;
        ef->obj_prio = wk->obj_prio;
        ef->scale_x = 2.0f;
        ef->scale_y = 2.0f;
        ef->scale_z = 2.0f;
    }
}

static void ef_piyo_move(PLW *arg0) {
    ef_piyo_jmp_tbl__54[arg0->routine_0]();
}

static void pos_set(PLW *arg0);
extern u8 model_work[];
extern struct { s16 x; s16 y; } piyo_pos_tbl[];
extern struct { u8 a; u8 b; u16 c; } sdt_tbl[];
void ef_piyo_int(PLW *arg0);
void ef_piyo_int(PLW *arg0) {
    s16 temp_a2;
    s32 temp_a1;
    s32 temp_a3;
    s32 var_v1;
    PLW *temp_v0;

    temp_v0 = arg0->owner;
    arg0->routine_0 = (s8) (arg0->routine_0 + 1);
    arg0->vel_x = sdt_tbl[arg0->unk_023].a;
    temp_a2 = (s16) arg0->vel_x;
    arg0->model_id = temp_a2;
    arg0->model = (u8 *) (model_work + 0x20);
    arg0->ang_z = sdt_tbl[arg0->unk_023].c;
    if (temp_v0->dir == 0) {
        var_v1 = temp_v0->pos_x + piyo_pos_tbl[temp_v0->char_id].x;
        arg0->vel_y = var_v1;
    } else {
        var_v1 = temp_v0->pos_x - piyo_pos_tbl[temp_v0->char_id].x;
        arg0->vel_y = var_v1;
    }
    arg0->acc_x = temp_v0->pos_y + piyo_pos_tbl[temp_v0->char_id].y;
    pos_set(arg0);
    arg0->disp_on = 1;
}

void ef_piyo_mov(PLW *a0);
void ef_piyo_mov(PLW *a0) {
    s8 var_a1;
    PLW *temp_a2;

    temp_a2 = a0->owner;
    var_a1 = a0->char_id;
    if (var_a1 != temp_a2->char_id) {
        a0->disp_on = 0;
        a0->routine_0 = (s8) (a0->routine_0 + 1);
        return;
    }
    if ((temp_a2->dizzy_flag == 0) && ((temp_a2->routine_0 != 1) || (temp_a2->routine_1 != 1) || (temp_a2->routine_2 != 1) || (M2C_FIELD(temp_a2, u8 *, 0x186) != 6))) {
        a0->disp_on = 0;
        a0->routine_0 = (s8) (a0->routine_0 + 1);
        return;
    }
    pos_set(a0);
}

f32 flCos(f32);
f32 flSin(f32);
static void pos_set(PLW *arg0) {
    PLW *owner;
    PLW *wk;
    f32 c;
    f32 s;
    f32 f;
    u16 t;

    wk = arg0;
    owner = wk->owner;
    *(u16 *)&wk->ang_z += 0x200;
    c = flCos(3.1415927f * (360.0f * *(u16 *)&wk->ang_z / 65536.0f) / 180.0f);
    s = flSin(3.1415927f * (360.0f * *(u16 *)&wk->ang_z / 65536.0f) / 180.0f);
    if (owner->dir == 0) {
        wk->vel_y = owner->pos_x + piyo_pos_tbl[owner->char_id].x;
    } else {
        wk->vel_y = owner->pos_x - piyo_pos_tbl[owner->char_id].x;
    }
    wk->acc_x = owner->pos_y + piyo_pos_tbl[owner->char_id].y;
    wk->pos_x = (s32)(32.0f * c + (f32)wk->vel_y);
    wk->pos_y = (s32)(6.4f * s + (f32)wk->acc_x);
    wk->obj_prio = owner->obj_prio;
    if (!(s <= 0.0f)) {
        wk->sort_prio = 1;
    } else {
        wk->sort_prio = -1;
    }
    t = wk->ang_z - 0x4000;
    if (t >= 0x8000) {
        f = 0x10000 - t;
    } else {
        f = t;
    }
    wk->scale_x = wk->scale_y = 2.0f * (0.5f + 0.5f * (f / 32768.0f));
}

void ef_piyo_die(PLW *arg0) {
    arg0->routine_0 = (s8) (arg0->routine_0 + 1);
    arg0->disp_on = 0;
}

void ef_piyo_ers(void) {
    Push_work();
}
