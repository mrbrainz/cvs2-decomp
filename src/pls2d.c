#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
typedef struct { f32 a, b, c, d; } V4f;
void pls2d_fr5_mov();
extern void (*pls2d_fr2_mov_jmp_tbl__158[])();
void pls2d_fr2_mov();
s32 Push_work();
void pls2d_ers();
void pls2d_die();

static void free_set2_0028F470(void *arg0, s8 arg1, s8 arg2);
void efct_set_0028F510(void *arg0, s8 arg1);
static void free_set_0028F3C0(void *arg0, s32 arg1, s8 arg2);
void pls2d_set(PLW *arg0, s32 arg1);
void pls2d_set(PLW *arg0, s32 arg1) {
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {
    case 0:
        efct_set_0028F510(arg0, 2);
        return;
    case 1:
        free_set_0028F3C0(arg0, 0, 0);
        free_set_0028F3C0(arg0, 0, 1);
        return;
    case 2:
        free_set_0028F3C0(arg0, 1, 0);
        free_set_0028F3C0(arg0, 1, 1);
        return;
    case 3:
        free_set_0028F3C0(arg0, 2, 0);
        return;
    case 4:
        free_set_0028F3C0(arg0, 3, 0);
        return;
    case 5:
        free_set_0028F3C0(arg0, 3, 1);
        return;
    case 6:
        free_set_0028F3C0(arg0, 4, 0);
        free_set_0028F3C0(arg0, 4, 1);
        return;
    case 7:
        free_set2_0028F470(arg0, 5, 0);
        return;
    case 8:
        free_set_0028F3C0(arg0, 5, 8);
        /* fallthrough */
    default:
        return;
    }
}

extern u8 free_mv_tbl__53[];
static void free_set_0028F3C0(void *arg0, s32 arg1, s8 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)free_mv_tbl__53)[(arg1 & 0xFF)]);
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        *(V3f *)((u8 *)temp_v0 + 0x3C) = *(V3f *)((u8 *)arg0 + 0x3C);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

static void pls2d_fr5_move(PLW *wk);
static void free_set2_0028F470(void *arg0, s8 arg1, s8 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 2, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls2d_fr5_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)temp_v0 + 0x3C) = *(struct vec3 *)((char *)arg0 + 0x3C); }
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

static void pls2d_move(PLW *wk);
void efct_set_0028F510(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls2d_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

extern void (*pls2d_fr1_jmp_tbl__72[])();
void pls2d_fr1_move(PLW *wk);
void pls2d_fr1_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    wk->obj_prio = temp_a2->obj_prio;
    wk->sort_prio = temp_a2->sort_prio - 1;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls2d_fr1_jmp_tbl__72[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls2d_fr2_jmp_tbl__81[])();
void pls2d_fr2_move(PLW *wk);
void pls2d_fr2_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work();
        return;
    }
    wk->obj_prio = temp_a2->obj_prio;
    wk->sort_prio = temp_a2->sort_prio - 1;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls2d_fr2_jmp_tbl__81[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls2d_fr3_jmp_tbl__90[])();
void pls2d_fr3_move(PLW *wk);
void pls2d_fr3_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work();
        return;
    }
    wk->obj_prio = temp_a2->obj_prio;
    wk->sort_prio = temp_a2->sort_prio - 1;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls2d_fr3_jmp_tbl__90[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls2d_fr4_jmp_tbl__99[])();
void pls2d_fr4_move(PLW *wk);
void pls2d_fr4_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    wk->obj_prio = temp_a2->obj_prio;
    wk->sort_prio = temp_a2->sort_prio - 1;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls2d_fr4_jmp_tbl__99[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls2d_jmp_tbl__108[])();
static void pls2d_move(PLW *wk) {
    s8 temp_a1;
    PLW *temp_a2;
    PLW *temp_a3;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    wk->obj_prio = (s8) temp_a2->obj_prio;
    wk->sort_prio = (s8) (temp_a2->sort_prio + 1);
    wk->disp_flags = (s32) temp_a2->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    if (M2C_FIELD(temp_a3, u8 *, 0x1A4) == 0) {
        pls2d_jmp_tbl__108[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

void pls2d_fr1_int(PLW *wk);
void pls2d_fr1_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    wk->disp_flags = 0x20;
    wk->alpha = 1.0f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->dir = temp_s0->dir;
    wk->vel_x = 0x30000;
    wk->acc_x = -0x3000;
    if ((u8) wk->unk_021 != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->disp_on = 1;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->timer = 0x10;
}

void pls2d_fr2_int(PLW *wk);
void pls2d_fr2_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 3);
    wk->disp_flags = 0x60;
    wk->alpha = 0.0f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x = 0.0f;
    wk->scale_y = 0.0f;
    wk->pos_y += 0x50;
    wk->disp_on = 1;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->timer = 0x5A;
}

void pls2d_fr3_int(PLW *wk);
void pls2d_fr3_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (u8) wk->unk_021 + 4);
    wk->disp_flags = 0;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    wk->disp_on = 1;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls2d_fr4_int(PLW *wk);
void pls2d_fr4_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 6);
    wk->disp_flags = 0x20;
    wk->alpha = 1.0f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->dir = temp_s0->dir;
    wk->vel_x = 0x30000;
    wk->acc_x = -0x3000;
    if ((u8) wk->unk_021 != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->disp_on = 1;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->timer = 0x20;
}

void pls2d_int(PLW *wk);
void pls2d_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls2d_fr1_mov();
void pls2d_fr1_mov(PLW *wk) {
    s16 temp_a0;

    pl_rate_add();
    wk->alpha = (f32) (wk->alpha - 0.0625f);
    temp_a0 = wk->timer;
    wk->timer = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void pls2d_fr2_mov(PLW *wk) {
    pls2d_fr2_mov_jmp_tbl__158[wk->routine_1]();
}

void pls2d_fr2_mov0();
void pls2d_fr2_mov0(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x48]; f32 v; } *fa_wk_48;
    struct { s8 p[0x4c]; f32 v; } *fa_wk_4C;
    struct { s8 p[0x60]; f32 v; } *fa_wk_60;
    s16 temp_v0;

    fa_wk_60 = (void *)wk;
    fa_wk_4C = (void *)wk;
    fa_wk_48 = (void *)wk;
    fa_wk_1C = (void *)wk;
    if (Sys->unk_13F[3] == 0) {
        fa_wk_60->v += 0.011111111f;
        fa_wk_48->v += 0.011111111f;
        fa_wk_4C->v += 0.011111111f;
        temp_v0 = fa_wk_1C->v - 1;
        fa_wk_1C->v = temp_v0;
        if ((s16) temp_v0 <= 0) {
            fa_wk_1C->v = 0x2D;
            wk->routine_1 += 1;
        }
        ef_char_move();
    }
}

void pls2d_fr2_mov1();
void pls2d_fr2_mov1(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x48]; f32 v; } *fa_wk_48;
    struct { s8 p[0x4c]; f32 v; } *fa_wk_4C;
    s16 temp_v0;

    fa_wk_4C = (void *)wk;
    fa_wk_48 = (void *)wk;
    fa_wk_1C = (void *)wk;
    fa_wk_48->v += 0.011111111f;
    fa_wk_4C->v += 0.011111111f;
    temp_v0 = fa_wk_1C->v - 1;
    fa_wk_1C->v = temp_v0;
    if ((s16) temp_v0 <= 0) {
        fa_wk_1C->v = 0x5A;
        wk->routine_1 += 1;
    }
    ef_char_move();
}

void pls2d_fr2_mov2();
void pls2d_fr2_mov2(PLW *wk) {
    s16 temp_v0;

    wk->alpha = (f32) (wk->alpha - 0.011111111f);
    wk->scale_x = (f32) (wk->scale_x - 0.011111111f);
    wk->scale_y = (f32) (wk->scale_y - 0.011111111f);
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 <= 0) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
    }
    ef_char_move();
}

void pls2d_fr3_mov();
void pls2d_fr3_mov(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
    }
}

void pls2d_fr4_mov();
void pls2d_fr4_mov(PLW *wk) {
    s16 temp_a0;

    pl_rate_add();
    wk->alpha = (f32) (wk->alpha - 0.03125f);
    temp_a0 = wk->timer;
    wk->timer = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void pls2d_mov(PLW *wk);
void pls2d_mov(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if (temp_a1->frame->unk_0B[1] == 0) {
        wk->disp_on = 0;
        return;
    }
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a1->pos_fx_x;
    wk->dir = temp_a1->dir;
    ef_char_move();
}

void pls2d_die(PLW *wk) {
    wk->routine_0 += 1;
}

void pls2d_ers(PLW *wk) {
    Push_work();
}

extern s16 scroll_work[];
extern void (*pls2d_fr5_jmp_tbl__216[])();
static void pls2d_fr5_move(PLW *wk) {
    PLW *temp_a1;
    s32 var_v0;
    s32 t2;
    s16 sv;

    temp_a1 = wk->owner;
    if (wk->char_id != temp_a1->char_id) {
        Push_work();
        return;
    }
    wk->obj_prio = 7;
    wk->sort_prio = temp_a1->sort_prio - 1;
    wk->disp_flags = temp_a1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a1 + 0x48);
    wk->scale_x *= 1.4f;
    wk->scale_y *= 1.4f;
    wk->pos_x = scroll_work[0x3];
    t2 = temp_a1->ground_y + 0x71;
    sv = scroll_work[0x2a];
    var_v0 = sv / 2;
    wk->pos_y = t2 + var_v0;
    pls2d_fr5_jmp_tbl__216[wk->routine_0]();
}

void pls2d_fr5_int();
void pls2d_fr5_int(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s1->cd;
    wk->dir = 0;
    temp_v1 = temp_s1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 7);
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = (s16) temp_s1->disp_prio;
    wk->disp_on = 1;
    wk->timer = 0xA;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    pls2d_fr5_mov(wk);
}

void pls2d_fr5_mov(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer;
    if (temp_v1 == 0) {
        if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
    } else {
        wk->timer = temp_v1 - 1;
    }
}

extern void (*pls2d_fr6_jmp_tbl__242[])();
void pls2d_fr6_move(PLW *wk);
void pls2d_fr6_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk);
        return;
    }
    wk->obj_prio = temp_a2->obj_prio;
    wk->sort_prio = temp_a2->sort_prio - 1;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls2d_fr6_jmp_tbl__242[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

void pls2d_fr6_int(PLW *wk);
void pls2d_fr6_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 8);
    wk->unk_054_bits = 0;
    wk->unk_058_bits = 0;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_flags = temp_s0->disp_flags | 0x20;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    if (temp_s0->dir != 0) {
        wk->pos_x += (s16)(4.0f * wk->scale_x);
    }
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    (*(&wk->pal_id + (1))) = 4;
    (*(&wk->pal_id + (2))) = 5;
}

void pls2d_fr6_mov(PLW *wk);
void pls2d_fr6_mov(PLW *wk) {
    PLW *owner;

    owner = wk->owner;
    if ((s8)wk->frm_flags < 0) {
        wk->routine_0++;
        wk->disp_on = 0;
    }
    *(V3f *)&wk->pos_fx_x = *(V3f *)&owner->pos_fx_x;
    if (owner->dir) {
        wk->pos_x += (s16)(4.0f * wk->scale_x);
    }
    ef_char_move(wk);
}
