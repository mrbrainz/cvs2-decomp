#include "common.h"
#include "plw.h"
#include "m2c.h"
static void pls10_fr_5_pos_set(PLW *wk);
static void pls10_fr_1_pos_set(PLW *wk);
static void pls10_prio_set(PLW *wk);
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
void pls10_ers();
void pls10_die();

void free_set_002797D0(void *arg0, s8 arg1, s32 arg2);
static void efct_set_00279880(void *arg0, s8 arg1, s32 arg2);
void pls10_set(void *arg0, s32 arg1);
void pls10_set(void *arg0, s32 arg1) {
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {
    case 0:
        free_set_002797D0(arg0, 7, 0);
        efct_set_00279880((void *)((s32) arg0), 8, 0);
        return;
    case 1:
        free_set_002797D0(arg0, 0xC, 1);
        return;
    case 2:
        free_set_002797D0(arg0, 0xF, 2);
        return;
    case 3:
        efct_set_00279880((void *)((s32) arg0), 0x10, 1);
        return;
    case 4:
        free_set_002797D0(arg0, 0x12, 3);
        return;
    case 5:
        free_set_002797D0(arg0, 0x14, 4);
        return;
    case 6:
        free_set_002797D0(arg0, 0xC, 5);
        return;
    case 7:
        free_set_002797D0(arg0, 0xC, 6);
        return;
    case 8:
        free_set_002797D0(arg0, 0xF, 7);
        return;
    case 9:
        free_set_002797D0(arg0, 0xC, 8);
        /* fallthrough */
    default:
        return;
    }
}

static void exp_fr_set(s32 arg0, s32 arg1, s32 arg2);
static void exp_bk_set(s32 arg0, s32 arg1, s32 arg2);
void exp10_set();
void exp10_set(PLW *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a1;

    temp_a1 = arg1 & 0xFF;
    switch (temp_a1) {                              /* irregular */
    case 0:
        exp_fr_set((s32) arg0, arg2, arg3);
        break;
    case 1:
        exp_bk_set((s32) arg0, arg2, arg3);
        break;
    }
}

extern u8 free_mv_tbl__61[];
void free_set_002797D0(void *arg0, s8 arg1, s32 arg2);
void free_set_002797D0(void *arg0, s8 arg1, s32 arg2) {
    struct { s8 p[0x10]; s32 v; } *fa_temp_v0_10;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x24]; s8 v; } *fa_temp_v0_24;
    struct { s8 p[0x8c]; s8 v; } *fa_temp_v0_8C;
    struct { s8 p[0x8e]; s8 v; } *fa_temp_v0_8E;
    struct { s8 p[0x8f]; s8 v; } *fa_temp_v0_8F;
    struct { s8 p[0x1]; s8 v; } *fa_temp_v0_1;
    struct { s8 p[0x2]; s8 v; } *fa_temp_v0_2;
    s32 temp_a2;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));

    fa_temp_v0_2 = (void *)temp_v0;

    fa_temp_v0_1 = (void *)temp_v0;

    fa_temp_v0_8F = (void *)temp_v0;

    fa_temp_v0_8E = (void *)temp_v0;

    fa_temp_v0_8C = (void *)temp_v0;

    fa_temp_v0_24 = (void *)temp_v0;

    fa_temp_v0_20 = (void *)temp_v0;

    fa_temp_v0_10 = (void *)temp_v0;
    if (temp_v0 != 0) {
        temp_a2 = arg2 & 0xFF;
        fa_temp_v0_10->v = *(s32 *)(free_mv_tbl__61 + (temp_a2 * 4));
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        fa_temp_v0_1->v = (s8) M2C_FIELD(arg0, s8 *, 1);
        fa_temp_v0_8C->v = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        fa_temp_v0_8E->v = 0;
        fa_temp_v0_20->v = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        fa_temp_v0_2->v = 0;
        fa_temp_v0_8F->v = 0;
        if (temp_a2 == 8) {
            fa_temp_v0_24->v = 2;
            fa_temp_v0_8F->v = 2;
        }
    }
}

extern M2C_UNK efct_mv_tbl__70;
static void efct_set_00279880(void *arg0, s8 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) *(&efct_mv_tbl__70 + (arg2 & 0xFF));
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8F) = 1;
    }
}

static void exp10_move(PLW *wk);
static void exp_fr_set(s32 arg0, s32 arg1, s32 arg2) {
    PLW *wk;

    if ((wk = (PLW *)Pull_work(0, 0, 0)) != 0) {
        wk->move = exp10_move;
        wk->owner = (PLW *)arg0;
        wk->char_id = ((PLW *)arg0)->char_id;
        wk->pl_slot = ((PLW *)arg0)->slot;
        wk->is_square = 0;
        wk->unk_020 = 0;
        wk->work_status = WORK_STATUS_ACTIVE;
        *(V3f *)&wk->pos_fx_x = *(V3f *)&((PLW *)arg0)->pos_fx_x;
        arg1 = (s16)((f32)arg1 * ((PLW *)arg0)->scale_x);
        arg2 = (s16)((f32)arg2 * ((PLW *)arg0)->scale_y);
        if (((PLW *)arg0)->dir == 0) {
            wk->pos_x += arg1;
        } else {
            wk->pos_x -= arg1;
        }
        wk->pos_y += arg2;
        wk->unk_08F = 0;
    }
}

static void exp_bk_set(s32 arg0, s32 arg1, s32 arg2) {
    PLW *wk;

    if ((wk = (PLW *)Pull_work(0, 0, 0)) != 0) {
        wk->move = exp10_move;
        wk->owner = (PLW *)arg0;
        wk->char_id = ((PLW *)arg0)->char_id;
        wk->pl_slot = ((PLW *)arg0)->slot;
        wk->is_square = 0;
        wk->unk_020 = 0;
        wk->work_status = WORK_STATUS_ACTIVE;
        *(V3f *)&wk->pos_fx_x = *(V3f *)&((PLW *)arg0)->pos_fx_x;
        arg1 = (s16)((f32)arg1 * ((PLW *)arg0)->scale_x);
        arg2 = (s16)((f32)arg2 * ((PLW *)arg0)->scale_y);
        if (((PLW *)arg0)->dir == 0) {
            wk->pos_x += arg1;
        } else {
            wk->pos_x -= arg1;
        }
        wk->pos_y += arg2;
        wk->unk_08F = 1;
    }
}

extern void (*pls10_jmp_tbl__95[])();
void pls10_move(PLW *wk);
void pls10_move(PLW *wk) {
    PLW *temp_s1;
    PLW *temp_s2;

    temp_s1 = wk->owner;
    temp_s2 = temp_s1->opp;
    if (wk->char_id != temp_s1->char_id) {
        Push_work();
        return;
    }
    pls10_prio_set(wk);
    wk->disp_flags = temp_s1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s1 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    if ((temp_s1->hitstop2 == 0) && ((u8) temp_s2->unk_1A3[1] == 0)) {
        pls10_jmp_tbl__95[wk->routine_0](wk);
    }
}

extern void (*pls10_fr_1_jmp_tbl__108[])();
void pls10_fr_1_move(PLW *wk);
void pls10_fr_1_move(PLW *wk) {
    PLW *temp_s1;
    PLW *temp_s2;

    temp_s1 = wk->owner;
    temp_s2 = temp_s1->opp;
    if (wk->char_id != temp_s1->char_id) {
        Push_work();
        return;
    }
    pls10_prio_set(wk);
    wk->disp_flags = temp_s1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s1 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    if ((temp_s1->hitstop2 == 0) && ((u8) temp_s2->unk_1A3[1] == 0)) {
        pls10_fr_1_jmp_tbl__108[wk->routine_0](wk);
    }
}

extern void (*pls10_fr_2_jmp_tbl__121[])();
void pls10_fr_2_move(PLW *wk);
void pls10_fr_2_move(PLW *wk) {
    PLW *temp_s1;
    PLW *temp_s2;

    temp_s1 = wk->owner;
    temp_s2 = temp_s1->opp;
    if (wk->char_id != temp_s1->char_id) {
        Push_work();
        return;
    }
    pls10_prio_set(wk);
    wk->disp_flags = temp_s1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s1 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    if ((temp_s1->hitstop2 == 0) && ((u8) temp_s2->unk_1A3[1] == 0)) {
        pls10_fr_2_jmp_tbl__121[wk->routine_0](wk);
    }
}

extern void (*pls10_fr_3_jmp_tbl__134[])();
void pls10_fr_3_move(PLW *wk);
void pls10_fr_3_move(PLW *wk) {
    PLW *temp_s1;
    PLW *temp_s2;

    temp_s1 = wk->owner;
    temp_s2 = temp_s1->opp;
    if (wk->char_id != temp_s1->char_id) {
        Push_work();
        return;
    }
    pls10_prio_set(wk);
    wk->disp_flags = temp_s1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s1 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    if ((temp_s1->hitstop2 == 0) && ((u8) temp_s2->unk_1A3[1] == 0)) {
        pls10_fr_3_jmp_tbl__134[wk->routine_0](wk);
    }
}

typedef struct {
    f32 a, b, c, d;
} PLS10_V4;
typedef struct {
    f32 a, b, c;
} PLS10_V3;
extern void (*pls10_fr_5_jmp_tbl__147[])();
void pls10_fr_5_move(PLW *wk);
void pls10_fr_5_move(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls10_prio_set(wk);
    wk->disp_flags = temp_s0->disp_flags;
    *(PLS10_V4 *)((u8 *)wk + 0x60) = *(PLS10_V4 *)((u8 *)temp_s0 + 0x60);
    *(PLS10_V3 *)((u8 *)wk + 0x48) = *(PLS10_V3 *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    if ((u8) temp_s1->unk_1A3[1] == 0) {
        pls10_fr_5_jmp_tbl__147[wk->routine_0](wk);
    }
}

extern void (*pls10_fr_6_jmp_tbl__158[])();
void pls10_fr_6_move(PLW *wk);
void pls10_fr_6_move(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls10_prio_set(wk);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    if ((u8) temp_s1->unk_1A3[1] == 0) {
        pls10_fr_6_jmp_tbl__158[wk->routine_0](wk);
    }
}

extern void (*pls10_fr_7_jmp_tbl__169[])();
void pls10_fr_7_move(PLW *wk);
void pls10_fr_7_move(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls10_prio_set(wk);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    if ((u8) temp_s1->unk_1A3[1] == 0) {
        pls10_fr_7_jmp_tbl__169[wk->routine_0](wk);
    }
}

extern void (*pls10_fr_8_jmp_tbl__180[])();
void pls10_fr_8_move(PLW *wk);
void pls10_fr_8_move(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls10_prio_set(wk);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    if ((u8) temp_s1->unk_1A3[1] == 0) {
        pls10_fr_8_jmp_tbl__180[wk->routine_0](wk);
    }
}

extern void (*pls10_bk_1_jmp_tbl__191[])();
void pls10_bk_1_move(PLW *wk);
void pls10_bk_1_move(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls10_prio_set(wk);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    if ((temp_s0->hitstop2 == 0) && ((u8) temp_s1->unk_1A3[1] == 0)) {
        pls10_bk_1_jmp_tbl__191[wk->routine_0](wk);
    }
}

extern void (*pls10_jmp_tbl__204[])();
static void exp10_move(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    pls10_prio_set(wk);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    if ((u8) temp_s1->unk_1A3[1] == 0) {
        pls10_jmp_tbl__204[wk->routine_0](wk);
    }
}

void pls10_int(PLW *wk);
void pls10_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls10_fr_1_int();
void pls10_fr_1_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    pls10_fr_1_pos_set(wk);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = (s16) temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

s32 fptosi(f32);
void pls10_fr_2_int(PLW *wk);
void pls10_fr_2_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x - fptosi(12.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(12.0f * temp_s0->scale_x);
    }
        wk->pos_y = wk->pos_y + fptosi(40.0f * temp_s0->scale_y);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls10_fr_3_int(PLW *wk);
void pls10_fr_3_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x - fptosi(56.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(56.0f * temp_s0->scale_x);
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls10_fr_5_int();
void pls10_fr_5_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = wk->unk_020;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_022);
    pls10_fr_5_pos_set(wk);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = (s16) temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls10_fr_6_int(PLW *wk);
void pls10_fr_6_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x - fptosi(33.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(33.0f * temp_s0->scale_x);
    }
        wk->pos_y = wk->pos_y + fptosi(96.0f * temp_s0->scale_y);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls10_bk_1_int(PLW *wk);
void pls10_bk_1_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->alpha = 0.0f;
    wk->disp_flags = 0x20;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void exp10_int();
void exp10_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = (s16) temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls10_mov();
void pls10_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a0;

    temp_s0 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    if ((temp_s0->routine_0 == ROUTINE_0_MOVE) && (temp_s0->routine_1 == 0) && ((temp_a0 = temp_s0->routine_2, (temp_a0 == 7)) || (temp_a0 == 8))) {
        ef_char_move(wk);
        wk->pos_x = temp_s0->pos_x;
        return;
    }
    wk->routine_0 += 1;
block_8:
    wk->disp_on = 0;
}

void pls10_fr_1_mov(PLW *wk);
void pls10_fr_1_mov(PLW *wk) {
    PLW *temp_a2;

    temp_a2 = wk->owner;
    if ((temp_a2->routine_0 != ROUTINE_0_MOVE) || (temp_a2->routine_1 != 0) || (temp_a2->routine_2 != 8) || (temp_a2->step >= 4)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move(wk);
    pls10_fr_1_pos_set(wk);
}

void pls10_fr_2_mov();
void pls10_fr_2_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_s0 = wk->owner;
    if ((temp_s0->routine_0 != ROUTINE_0_MOVE) || (temp_s0->routine_1 != 0) || (temp_s0->routine_2 != 8) || (temp_a1 = temp_s0->step, (temp_a1 != 4))) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    if (Sys->unk_13F[3] == 0) {
        ef_char_move(wk);
        wk->pos_x = temp_s0->pos_x;
    }
}

extern void (*pls10_fr_3_jmp_tbl__300[2])();
void pls10_fr_3_mov();
void pls10_fr_3_mov(PLW *wk) {
    pls10_fr_3_jmp_tbl__300[wk->routine_1]();
}

void pls10_fr_30_mv();
void pls10_fr_30_mv(PLW *wk) {
    PLW *temp_a1;
    u8 *temp_v1;

    temp_a1 = wk->owner;
    if ((temp_a1->routine_0 != ROUTINE_0_MOVE) || (temp_a1->routine_1 != 0) || (temp_a1->routine_2 != 8) || (temp_a1->step != 5)) {
        wk->routine_1 += 1;
        wk->cd = temp_a1->cd;
        temp_v1 = temp_a1->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x13);
        return;
    }
    ef_char_move();
}

void pls10_fr_31_mv();
void pls10_fr_31_mv(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
        return;
    }
    ef_char_move();
}

void pls10_fr_5_mov();
void pls10_fr_5_mov(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    if (temp_s1->frm_03 < 0) {
        wk->routine_0 += 1;
        wk->cd = temp_s1->cd;
        temp_v1 = temp_s1->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x17);
        if (temp_s1->routine_1 == 7) {
            wk->disp_on = 0;
        }
    } else {
        pls10_fr_5_pos_set(wk);
    }
}

void pls10_set(void *arg0, s32 arg1);
void pls10_fr_6_mov();
void pls10_fr_6_mov(void *arg0) {
    s8 temp_a1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(arg0, void **, 0x18);
    temp_a1 = M2C_FIELD(temp_a2, s8 *, 5);
    if (temp_a1 != 7) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    if (M2C_FIELD(temp_a2, s8 *, 0xB0) == 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        pls10_set((void *) temp_a2, 8);
        return;
    }
    if (Sys->unk_13F[3] == 0) {
        ef_char_move();
    }
}

void pls10_fr_7_mov();
void pls10_fr_7_mov(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->owner->routine_1;
    if (temp_a1 != 7) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    if (Sys->unk_13F[3] == 0) {
        ef_char_move();
    }
}

void pls10_fr_8_mov();
void pls10_fr_8_mov(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    pls10_fr_5_pos_set(wk);
}

void pls10_bk_1_mov(PLW *wk);
void pls10_bk_1_mov(PLW *wk) {
    PLW *temp_s0;
    f32 temp_f1;

    temp_s0 = wk->owner;
    if ((temp_s0->routine_0 != ROUTINE_0_MOVE) || (temp_s0->routine_1 != 0) || (temp_s0->routine_2 != 8) || (temp_s0->step >= 4)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    temp_f1 = wk->alpha;
    if (temp_f1 <= 1.0f) {
        wk->alpha += 0.01f;
    } else {
        wk->disp_flags = 0;
        wk->alpha = 1.0f;
    }
    ef_char_move(wk);
    wk->pos_x = temp_s0->pos_x;
}

void exp10_mov();
void exp10_mov(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move();
}

void pls10_die(PLW *wk) {
    wk->routine_0 += 1;
    pls10_ers(wk);
}

void pls10_fr_5_die();
void pls10_fr_5_die(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        pls10_ers(wk);
    }
}

void pls10_ers(PLW *wk) {
    Push_work();
}

extern s16 pls10_fr_1_pos_tbl[];
static void pls10_fr_1_pos_set(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s16 temp_s1;

    temp_s0 = wk->owner;
    { struct vec3 { f32 x,y,z; }; *(struct vec3 *)((u8 *)wk + 0x3C) = *(struct vec3 *)((u8 *)temp_s0 + 0x3C); }
    temp_s2 = temp_s0->frm_03 * 2;
    temp_s1 = (s16) fptosi(temp_s0->scale_x * (f32) pls10_fr_1_pos_tbl[temp_s2]);
    wk->pos_y = fptosi(temp_s0->scale_y * (f32) pls10_fr_1_pos_tbl[temp_s2 + 1]);
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x + temp_s1;
    } else {
        wk->pos_x = wk->pos_x - temp_s1;
    }
}

extern s16 pls10_fr_5_pos_tbl[];
static void pls10_fr_5_pos_set(PLW *wk) {
    PLW *temp_s0;
    s32 temp_s2;
    s16 temp_s1;
    u8 *temp_a1;
    u8 *temp_a1_2;
    u8 temp_v0;

    temp_s0 = wk->owner;
    { struct vec3 { f32 x,y,z; }; *(struct vec3 *)((u8 *)wk + 0x3C) = *(struct vec3 *)((u8 *)temp_s0 + 0x3C); }
    temp_s2 = temp_s0->frm_03 * 2;
    temp_s1 = (s16) fptosi(temp_s0->scale_x * (f32) pls10_fr_5_pos_tbl[temp_s2]);
    wk->pos_y = fptosi(temp_s0->scale_y * (f32) pls10_fr_5_pos_tbl[temp_s2 + 1]);
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x + temp_s1;
    } else {
        wk->pos_x = wk->pos_x - temp_s1;
    }
    temp_a1 = temp_s0->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 0xC)];
    if (temp_s0->frame->unk_03 >= 0) {
        wk->disp_on = 1;
        if (wk->unk_022 == temp_s0->frame->unk_0B[1]) {
            ef_char_move(wk, temp_a1_2);
            return;
        }
        wk->unk_022 = (s8) temp_s0->frame->unk_0B[1];
        ef_char_set(wk, temp_a1_2, (s32) temp_s0->frame->unk_0B[1]);
        return;
    }
    wk->disp_on = 0;
    wk->unk_022 = 0;
}

static void pls10_prio_set(PLW *wk) {
    PLW *temp_a2;
    u8 temp_a1;

    temp_a1 = *((u8 *)wk + 0x8F);
    temp_a2 = wk->owner;
    switch (temp_a1) {
    case 0:
        wk->obj_prio = temp_a2->obj_prio;
        wk->sort_prio = temp_a2->sort_prio - 1;
        break;
    case 1:
        wk->obj_prio = temp_a2->obj_prio;
        wk->sort_prio = temp_a2->sort_prio + 1;
        break;
    case 2:
        break;
    }
}
