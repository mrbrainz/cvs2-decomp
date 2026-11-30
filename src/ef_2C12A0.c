#include "common.h"
#include "plw.h"
#include "m2c.h"
static s32 ef_gr_hit_public(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void ef_gr_set();

 ef_gr_hit_public();

void ef_gr_hit_set(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) M2C_FIELD(arg0, s8 *, 0x548), 4);
    ef_gr_hit_public(arg0, arg1, arg2, 0);
}

 ef_gr_hit_public();

s32 ef_sp_gr_hit_set(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) M2C_FIELD(arg0, s8 *, 0x548), 4);
    ef_gr_hit_public(arg0, arg1, arg2, 1);
    return ef_gr_hit_public(arg0, arg1, arg2, 0);
}

void ef_gr_set(void *a0, void *a1, void *a2) {
    ef_gr_hit_public((void *)((void *)(a0)), a1, a2, (void *)2);
}

void ef_sp_wall_hit_set();
void ef_sp_wall_hit_set(void *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) M2C_FIELD(arg0, s8 *, 0x548), 4);
    ef_gr_hit_public(arg0, arg1, arg2, 3);
}

M2C_UNK ef_explosion_set(void *, M2C_UNK, M2C_UNK);
void ef_bomb_set();
void ef_bomb_set(PLW *arg0, M2C_UNK arg1, M2C_UNK arg2) {
    Vib_req((s32) arg0->unk_08C, 4);
    ef_explosion_set(arg0, arg1, arg2);
}

static void ef_gr_hit_move(PLW *wk);
extern u8 model_work[];
extern s16 scroll_work[];
extern u8 ef_gr_hit_tbl[];
static s32 ef_gr_hit_public(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x24]; s8 v; } *fa_temp_v0_24;
    struct { s8 p[0x26]; s8 v; } *fa_temp_v0_26;
    struct { s8 p[0x27]; s8 v; } *fa_temp_v0_27;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x3e]; s16 v; } *fa_temp_v0_3E;
    struct { s8 p[0x42]; s16 v; } *fa_temp_v0_42;
    struct { s8 p[0x48]; f32 v; } *fa_temp_v0_48;
    struct { s8 p[0x4c]; f32 v; } *fa_temp_v0_4C;
    struct { s8 p[0x50]; s32 v; } *fa_temp_v0_50;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x8c]; s8 v; } *fa_temp_v0_8C;
    struct { s8 p[0xa4]; s8 v; } *fa_temp_v0_A4;
    struct { s8 p[0xac]; u16 v; } *fa_temp_v0_AC;
    struct { s8 p[0x1]; s8 v; } *fa_temp_v0_1;
    s32 var_a1;
    void *temp_v0;
    u8 *temp_v1;

    temp_v0 = (void *) (Pull_work(0, 3, 0));

    fa_temp_v0_1 = (void *)temp_v0;

    fa_temp_v0_AC = (void *)temp_v0;

    fa_temp_v0_A4 = (void *)temp_v0;

    fa_temp_v0_8C = (void *)temp_v0;

    fa_temp_v0_88 = (void *)temp_v0;

    fa_temp_v0_50 = (void *)temp_v0;

    fa_temp_v0_4C = (void *)temp_v0;

    fa_temp_v0_48 = (void *)temp_v0;

    fa_temp_v0_42 = (void *)temp_v0;

    fa_temp_v0_3E = (void *)temp_v0;

    fa_temp_v0_28 = (void *)temp_v0;

    fa_temp_v0_27 = (void *)temp_v0;

    fa_temp_v0_26 = (void *)temp_v0;

    fa_temp_v0_24 = (void *)temp_v0;

    fa_temp_v0_23 = (void *)temp_v0;

    fa_temp_v0_22 = (void *)temp_v0;

    fa_temp_v0_20 = (void *)temp_v0;

    fa_temp_v0_1E = (void *)temp_v0;

    fa_temp_v0_1C = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)ef_gr_hit_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        fa_temp_v0_1->v = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v1 = ef_gr_hit_tbl + (arg3 << 4);
        fa_temp_v0_8C->v = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        fa_temp_v0_28->v = 0;
        fa_temp_v0_20->v = arg3;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_1E->v = (s16) M2C_FIELD(temp_v1, s8 *, 5);
        fa_temp_v0_22->v = (s8) M2C_FIELD(temp_v1, s8 *, 4);
        fa_temp_v0_23->v = (s8) M2C_FIELD(temp_v1, s8 *, 0);
        fa_temp_v0_88->v = (s16) fa_temp_v0_23->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
        fa_temp_v0_24->v = (s8) M2C_FIELD(temp_v1, s8 *, 2);
        if (arg3 == 3) {
            fa_temp_v0_3E->v = (s16) (scroll_work[3] + ((M2C_FIELD(arg0, s8 *, 0xA4) != 0) ? 0xC0 : -0xC0));
            fa_temp_v0_42->v = M2C_FIELD(arg0, s16 *, 0x42) + arg2;
        } else {
            if (M2C_FIELD(arg0, s8 *, 0xA4) != 0) {
                var_a1 = -(s16) arg1;
            } else {
                var_a1 = (s16) arg1;
            }
            fa_temp_v0_3E->v = (s16) (M2C_FIELD(arg0, s16 *, 0x3E) + var_a1);
            fa_temp_v0_42->v = M2C_FIELD(arg0, s16 *, 0x42) + arg2;
        }
        fa_temp_v0_48->v = (f32) M2C_FIELD(temp_v1, f32 *, 8);
        fa_temp_v0_4C->v = (f32) M2C_FIELD(temp_v1, f32 *, 0xC);
        fa_temp_v0_50->v = 0x3F800000;
        fa_temp_v0_A4->v = 0;
        if (arg3 == 3) {
            fa_temp_v0_A4->v = (s8) M2C_FIELD(arg0, s8 *, 0xA4);
        }
        fa_temp_v0_AC->v = (u16) M2C_FIELD(temp_v1, u16 *, 6);
        fa_temp_v0_26->v = 4;
        fa_temp_v0_27->v = (s8) M2C_FIELD(temp_v1, s8 *, 3);
        if (fa_temp_v0_27->v != 5) {
            fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 0x40);
        }
    }
}

extern u8 model_work[];
extern s16 scroll_work[];
static void ef_gr_hit_move(PLW *wk) {
#pragma divbyzerocheck on
    if (wk->timer >= wk->unk_022 * wk->timer2) {
        wk->unk_002 = 0;
        Push_work();
        return;
    }
    wk->unk_002 = 1;
    wk->unk_088 = wk->unk_023 + wk->timer / wk->timer2;
    wk->unk_02C = model_work + 0x20;
    if (wk->unk_020 == 3) {
        wk->pos_x = scroll_work[3] + (wk->dir != 0 ? 0xC0 : -0xC0);
    }
    wk->timer += 1;
}
#pragma divbyzerocheck off
