#include "common.h"
#include "plw.h"
#include "m2c.h"

extern u8 model_work[];
static void ef_jmp_move(PLW *wk);
static void ef_smoke_dash_move(void *arg0);
s32 ef_jmp_set();
s32 ef_jmp_set(PLW *arg0) {
    void *var_v0;

    var_v0 = (void *) (Pull_work(0, 3, 0));
    if (var_v0 != 0) {
        M2C_FIELD(var_v0, M2C_UNK **, 0x10) = (void *)ef_smoke_dash_move;
        M2C_FIELD(var_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(var_v0, s8 *, 1) = (s8) arg0->char_id;
        M2C_FIELD(var_v0, s8 *, 0x8C) = (s8) arg0->slot;
        M2C_FIELD(var_v0, s32 *, 0x28) = 0x10;
        M2C_FIELD(var_v0, s8 *, 0x20) = 0;
        M2C_FIELD(var_v0, u8 *, 0x21) = 0xCDU;
        M2C_FIELD(var_v0, s8 *, 0x23) = 0;
        M2C_FIELD(var_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(var_v0, s16 *, 0x1E) = 8;
        M2C_FIELD(var_v0, s8 *, 0x22) = (s8) arg0->dir;
        M2C_FIELD(var_v0, s16 *, 0xAC) = 0;
        M2C_FIELD(var_v0, s16 *, 0x88) = (s16) M2C_FIELD(var_v0, u8 *, 0x21);
        M2C_FIELD(var_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
        M2C_FIELD(var_v0, s8 *, 0x24) = 3;
        M2C_FIELD(var_v0, s8 *, 0x8B) = -1;
        M2C_FIELD(var_v0, s16 *, 0x3E) = (s16) arg0->pos_x;
        M2C_FIELD(var_v0, s16 *, 0x42) = (s16) (arg0->ground_y - 2);
        M2C_FIELD(var_v0, s32 *, 0x48) = 0x40800000;
        M2C_FIELD(var_v0, s32 *, 0x4C) = 0x40800000;
        M2C_FIELD(var_v0, s32 *, 0x50) = 0x40800000;
        var_v0 = (void *) (Pull_work(0, 3, 0));
        if (var_v0 != 0) {
            M2C_FIELD(var_v0, M2C_UNK **, 0x10) = (void *)ef_jmp_move;
            M2C_FIELD(var_v0, PLW **, 0x18) = arg0;
            M2C_FIELD(var_v0, s8 *, 1) = (s8) arg0->char_id;
            M2C_FIELD(var_v0, s8 *, 0x8C) = (s8) arg0->slot;
            M2C_FIELD(var_v0, s32 *, 0x28) = 0x10;
            M2C_FIELD(var_v0, s8 *, 0x20) = 0;
            M2C_FIELD(var_v0, s8 *, 0x23) = 0;
            M2C_FIELD(var_v0, s16 *, 0x1C) = 0xA;
            M2C_FIELD(var_v0, s16 *, 0x1E) = (s16) (M2C_FIELD(var_v0, s16 *, 0x1C) + 0x10);
            M2C_FIELD(var_v0, s8 *, 0x22) = (s8) arg0->dir;
            M2C_FIELD(var_v0, s16 *, 0xAC) = 0;
        }
    }
    return (s32) var_v0;
}

static void ef_jmp_move2(PLW *wk);
static void ef_jmp_set2(PLW *arg0);
static void ef_jmp_set2(PLW *arg0) {
    PLW *temp_t0;
    union {
        PLW p;
        struct {
            s8 pad[0x54];
            f32 unk_54;
        } f;
    } *temp_v0;

    temp_v0 = (void *)Pull_work(arg0, 3, 2);
    if (temp_v0 != 0) {
        temp_v0->p.move = (void (*)(PLW *))ef_jmp_move2;
        temp_v0->p.owner = arg0;
        temp_v0->p.link = arg0->owner;
        temp_v0->p.char_id = arg0->char_id;
        temp_v0->p.pl_slot = arg0->pl_slot;
        temp_v0->p.disp_flags = 0x10;
        temp_v0->p.unk_020 = 0;
        temp_v0->p.unk_023 = 0;
        temp_v0->p.timer = 0;
        temp_v0->p.timer2 = 0x10;
        temp_v0->p.ang_z = 0;
        temp_v0->p.obj_prio = 3;
        temp_v0->p.sort_prio = -1;
        temp_v0->p.unk_021 = 0x20U;
        temp_v0->p.model_id = (u8)temp_v0->p.unk_021;
        temp_v0->p.model = model_work + 0x20;
        temp_t0 = arg0->owner;
        temp_v0->p.pos_x = temp_t0->pos_x;
        temp_v0->p.pos_y = temp_t0->pos_y;
        temp_v0->f.unk_54 = 0.0625f;
        if (temp_t0->dir != 0) {
            temp_v0->f.unk_54 = -temp_v0->f.unk_54;
        }
        temp_v0->p.unk_058_bits = 0x3F800000;
        temp_v0->p.pos3d_x = (f32)temp_v0->p.pos_x;
        temp_v0->p.pos3d_y = (f32)temp_v0->p.pos_y;
        M2C_FIELD(temp_v0, s32 *, 0x48) = 0x40000000;
        M2C_FIELD(temp_v0, s32 *, 0x4C) = 0x40000000;
        M2C_FIELD(temp_v0, s32 *, 0x50) = 0x3F800000;
        temp_v0->p.dir = temp_t0->dir;
        temp_v0->p.ang_z = 0;
        M2C_FIELD(temp_v0, s32 *, 0x60) = 0x3F800000;
        temp_v0->p.disp_flags |= 0x40;
        temp_v0->p.blend_src = 4;
        temp_v0->p.blend_dst = 1;
    }
}

static void ef_jmp_move(PLW *wk) {
    s16 temp_a1_2;

    switch (wk->routine_0) {
    case 0:
        wk->timer -= 1;
        wk->timer2 -= 1;
        temp_a1_2 = wk->timer;
        if (temp_a1_2 <= 0) {
            wk->routine_0 += 1;
            return;
        }
        if ((temp_a1_2 % 3) == 0) {
            ef_jmp_set2(wk);
            return;
        }
        break;
    case 1:
        wk->timer2 -= 1;
        if (wk->timer2 <= 0) {
            wk->routine_0 += 1;
            return;
        }
        break;
    case 2:
        Push_work();
        break;
    }
}

static void ef_jmp_move2(PLW *wk) {
    switch (wk->routine_0) {
    case 0:
        wk->routine_0 += 1;
        wk->disp_on = 1;
        /* fallthrough */
    case 1:
        wk->timer += 1;
        if (wk->timer >= wk->timer2) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            break;
        }
        wk->pos3d_x = wk->pos3d_x + wk->unk_054;
        wk->pos3d_y = wk->pos3d_y + wk->unk_058;
        wk->pos_x = (s32)wk->pos3d_x;
        wk->pos_y = (s32)wk->pos3d_y;
        wk->model_id = (u8)wk->unk_021 + wk->timer;
        wk->model = model_work + 0x20;
        break;
    case 2:
        Push_work();
        break;
    }
}

s32 ef_smoke_dash_set(PLW *arg0, s32 arg1);
s32 ef_smoke_dash_set(PLW *arg0, s32 arg1) {
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x21]; u8 v; } *fa_temp_v0_21;
    struct { s8 p[0x24]; s8 v; } *fa_temp_v0_24;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x3e]; s16 v; } *fa_temp_v0_3E;
    struct { s8 p[0x42]; s16 v; } *fa_temp_v0_42;
    struct { s8 p[0x48]; s32 v; } *fa_temp_v0_48;
    struct { s8 p[0x4c]; s32 v; } *fa_temp_v0_4C;
    struct { s8 p[0x50]; s32 v; } *fa_temp_v0_50;
    struct { s8 p[0x80]; s32 v; } *fa_temp_v0_80;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x8b]; s8 v; } *fa_temp_v0_8B;
    struct { s8 p[0x8c]; s8 v; } *fa_temp_v0_8C;
    struct { s8 p[0xac]; s16 v; } *fa_temp_v0_AC;
    struct { s8 p[0x1]; s8 v; } *fa_temp_v0_1;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));

    fa_temp_v0_1 = (void *)temp_v0;

    fa_temp_v0_AC = (void *)temp_v0;

    fa_temp_v0_8C = (void *)temp_v0;

    fa_temp_v0_8B = (void *)temp_v0;

    fa_temp_v0_88 = (void *)temp_v0;

    fa_temp_v0_80 = (void *)temp_v0;

    fa_temp_v0_50 = (void *)temp_v0;

    fa_temp_v0_4C = (void *)temp_v0;

    fa_temp_v0_48 = (void *)temp_v0;

    fa_temp_v0_42 = (void *)temp_v0;

    fa_temp_v0_3E = (void *)temp_v0;

    fa_temp_v0_28 = (void *)temp_v0;

    fa_temp_v0_24 = (void *)temp_v0;

    fa_temp_v0_21 = (void *)temp_v0;

    fa_temp_v0_1E = (void *)temp_v0;

    fa_temp_v0_1C = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)ef_smoke_dash_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        fa_temp_v0_1->v = (s8) arg0->char_id;
        fa_temp_v0_8C->v = (s8) arg0->pl_slot;
        fa_temp_v0_28->v = 0x11;
        if (arg1 == 0) {
            fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 4);
            fa_temp_v0_80->v = 0x43340000;
        }
        fa_temp_v0_24->v = (s8) arg0->obj_prio;
        fa_temp_v0_8B->v = -1;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_1E->v = 8;
        fa_temp_v0_48->v = 0x40800000;
        fa_temp_v0_4C->v = 0x40800000;
        fa_temp_v0_50->v = 0x40800000;
        fa_temp_v0_3E->v = (s16) arg0->pos_x;
        fa_temp_v0_42->v = (s16) arg0->ground_y;
        fa_temp_v0_21->v = 0x50U;
        fa_temp_v0_88->v = (s16) fa_temp_v0_21->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
        fa_temp_v0_AC->v = 0;
    }
    return (s32) temp_v0;
}

typedef struct {
    u8 pad0[2];
    s8 unk_02;
    u8 pad3[1];
    s8 unk_04;
    u8 pad5[0x17];
    s16 unk_1C;
    s16 unk_1E;
    u8 pad20[1];
    u8 unk_21;
    u8 pad22[0xA];
    u8 *unk_2C;
    u8 pad30[0x58];
    s16 unk_88;
} SmokeWk;
static void ef_smoke_dash_move(void *arg0) {
    SmokeWk *wk = (SmokeWk *)arg0;
    s16 temp_a2_2;

    switch (wk->unk_04) {
    case 0:
        wk->unk_04 += 1;
        wk->unk_02 = 1;
        /* fallthrough */
    case 1:
        wk->unk_1C += 1;
        temp_a2_2 = wk->unk_1C;
        if (temp_a2_2 >= wk->unk_1E) {
            wk->unk_04 += 1;
            wk->unk_02 = 0;
        } else {
            wk->unk_88 = wk->unk_21 + temp_a2_2;
            wk->unk_2C = model_work + 0x20;
        }
        break;
    case 2:
        Push_work();
        break;
    }
}

extern u8 model_work[];
static void ef_smoke_at_move(PLW *wk);
s32 ef_smoke_attack_set();
s32 ef_smoke_attack_set(PLW *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)ef_smoke_at_move;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->char_id;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->pl_slot;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x11;
        M2C_FIELD(temp_v0, s8 *, 0xA4) = (s8) arg0->dir;
        M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) arg0->obj_prio;
        M2C_FIELD(temp_v0, s8 *, 0x8B) = -1;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = (s16) arg1;
        M2C_FIELD(temp_v0, s32 *, 0x48) = 0x40800000;
        M2C_FIELD(temp_v0, s32 *, 0x4C) = 0x40800000;
        M2C_FIELD(temp_v0, s32 *, 0x50) = 0x40800000;
        M2C_FIELD(temp_v0, s16 *, 0x3E) = (s16) arg0->pos_x;
        M2C_FIELD(temp_v0, s16 *, 0x42) = (s16) arg0->ground_y;
        M2C_FIELD(temp_v0, u8 *, 0x21) = 0x50U;
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, u8 *, 0x21);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
        M2C_FIELD(temp_v0, s16 *, 0xAC) = 0;
    }
    return (s32) temp_v0;
}

static void ef_smoke_at_move(PLW *wk) {
    PLW *o = wk->owner;

    switch (wk->routine_0) {
    case 0:
        wk->routine_0 += 1;
        wk->disp_on = 1;
        /* fallthrough */
    case 1:
        if (wk->char_id != o->char_id) {
            wk->routine_0 = 3;
            wk->disp_on = 0;
            break;
        }
        wk->dir = o->dir;
        wk->pos_x = o->pos_x;
        wk->pos_y = o->ground_y;
        wk->timer += 1;
        wk->timer2 -= 1;
        if (wk->timer2 <= 0) {
            wk->routine_0 += 1;
        }
        if (wk->timer >= 8) {
            wk->timer = 0;
        }
        wk->model_id = (u8)wk->unk_021 + wk->timer;
        wk->model = model_work + 0x20;
        break;
    case 2:
        if (wk->char_id != o->char_id) {
            wk->routine_0 = 3;
            wk->disp_on = 0;
            break;
        }
        wk->dir = o->dir;
        wk->pos_x = o->pos_x;
        wk->pos_y = o->ground_y;
        wk->timer += 1;
        if (wk->timer >= 8) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
        wk->model_id = (u8)wk->unk_021 + wk->timer;
        wk->model = model_work + 0x20;
        break;
    case 3:
        Push_work();
        break;
    }
}

extern struct { s16 x; s16 y; s16 pad[2]; } pos_dt01_tbl[];
void ef_back_dust_set(PLW *arg0);
void ef_back_dust_set(PLW *arg0) {
    PLW *wk;
    u8 i;

    if ((wk = (PLW *)Pull_work(0, 3, 0)) == 0) {
        return;
    }
    wk->move = (void (*)(PLW *))ef_smoke_dash_move;
    wk->owner = arg0;
    wk->char_id = arg0->char_id;
    wk->pl_slot = arg0->pl_slot;
    wk->disp_flags = 0x11;
    wk->dir = arg0->dir;
    wk->obj_prio = arg0->obj_prio;
    wk->sort_prio = -1;
    wk->timer = 0;
    wk->timer2 = 0x10;
    wk->scale_x_bits = 0x40400000;
    M2C_FIELD(wk, s32 *, 0x4C) = 0x40400000;
    M2C_FIELD(wk, s32 *, 0x50) = 0x40400000;
    wk->pos_x = arg0->pos_x;
    wk->pos_y = arg0->ground_y;
    i = Rnd() & 7;
    wk->pos_x = wk->pos_x + pos_dt01_tbl[i].x;
    wk->pos_y += (s32)pos_dt01_tbl[i].y;
    wk->unk_021 = 0x20U;
    wk->model_id = (u8)wk->unk_021;
    wk->model = model_work + 0x20;
    wk->ang_z = 0;
}
