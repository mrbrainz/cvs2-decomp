#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
s32 Push_work();
void pls0d_ers();
void pls0d_die();

void efct_set_00277C00(PLW *, s32);
void free_set_00277AF0(s32, s32);
static void free_set2(PLW *, s32);
void pls0d_set();
void pls0d_set(PLW *arg0, s32 arg1) {
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {
    case 0:
        efct_set_00277C00(arg0, 2);
        return;
    case 1:
        free_set_00277AF0((s32) arg0, 0);
        return;
    case 2:
        free_set_00277AF0((s32) arg0, 1);
        return;
    case 3:
        free_set_00277AF0((s32) arg0, 3);
        return;
    case 4:
        free_set2(arg0, 4);
        return;
    case 5:
        free_set_00277AF0((s32) arg0, 5);
        /* fallthrough */
    default:
        return;
    }
}

extern u8 free_mv_tbl__50[];
void free_set_00277AF0(s32 arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = (s32) (((s32 *)free_mv_tbl__50)[(arg1 & 0xFF)]);
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

void pls0d_fr4_move(PLW *wk);
static void free_set2(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 2, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls0d_fr4_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
}

static void pls0d_move(PLW *wk);
void efct_set_00277C00(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls0d_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
}

extern void (*pls0d_fr1_jmp_tbl__69[])();
void pls0d_fr1_move(PLW *wk);
void pls0d_fr1_move(PLW *wk) {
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
        pls0d_fr1_jmp_tbl__69[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls0d_fr2_jmp_tbl__78[])();
void pls0d_fr2_move(PLW *wk);
void pls0d_fr2_move(PLW *wk) {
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
        pls0d_fr2_jmp_tbl__78[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls0d_fr5_jmp_tbl__87[])();
void pls0d_fr5_move(PLW *wk);
void pls0d_fr5_move(PLW *wk) {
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
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls0d_fr5_jmp_tbl__87[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls0d_fr3_jmp_tbl__96[])();
void pls0d_fr3_move(PLW *wk);
void pls0d_fr3_move(PLW *wk) {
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
    wk->disp_flags = temp_a2->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls0d_fr3_jmp_tbl__96[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

extern void (*pls0d_fr4_jmp_tbl__105[])();
void pls0d_fr4_move(PLW *wk) {
    PLW *temp_a1;
    extern s16 scroll_work[0x40];

    temp_a1 = wk->owner;
    if (wk->char_id != temp_a1->char_id) {
        Push_work(wk);
        return;
    }
    wk->obj_prio = 7;
    wk->sort_prio = (s8) (temp_a1->sort_prio - 1);
    wk->disp_flags = (s32) temp_a1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a1 + 0x48);
    wk->pos_x = (s16) scroll_work[0x3];
    wk->pos_y = temp_a1->ground_y + 0x58 + scroll_work[0x2a] / 2;
    pls0d_fr4_jmp_tbl__105[wk->routine_0](wk);
}

extern s16 scroll_work[];
void pls0d_fr4_mov();
void pls0d_fr4_int();
void pls0d_fr4_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->dir = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    wk->pos_x = scroll_work[0x3];
    wk->pos_y = temp_s0->ground_y + 0x58;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_on = 1;
    wk->timer = 0xA;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    pls0d_fr4_mov(wk, 0x20, 0x10, 0xA);
}

void pls0d_fr4_mov();
void pls0d_fr4_mov(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    temp_v1 = fa_wk_1C->v;
    if (temp_v1 == 0) {
        if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
    } else {
        fa_wk_1C->v = (s16) (temp_v1 - 1);
    }
}

extern void (*pls0d_jmp_tbl__127[])();
static void pls0d_move(PLW *wk) {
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
        pls0d_jmp_tbl__127[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

s32 fptosi(f32);
void pls0d_fr1_int(PLW *wk);
void pls0d_fr1_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_flags = temp_s0->disp_flags | 0x20;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    if (temp_s0->dir != 0) {
        wk->pos_x = wk->pos_x + fptosi(21.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(21.0f * wk->scale_x);
    }
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls0d_fr2_int(PLW *wk);
void pls0d_fr2_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->color_b_bits = 0;
    wk->color_g_bits = 0;
    wk->color_r_bits = 0;
    wk->alpha = 0.0f;
    if (temp_s0->dir != 0) {
        wk->pos_x = wk->pos_x + fptosi(21.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(21.0f * wk->scale_x);
    }
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls0d_fr5_int();
void pls0d_fr5_int(PLW *wk) {
    pls0d_fr2_int(wk);
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha_bits = 0x3F800000;
}

void pls0d_fr3_int(PLW *wk);
void pls0d_fr3_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = temp_s0->dir;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x11);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls0d_int(PLW *wk);
void pls0d_int(PLW *wk) {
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
    wk->disp_on = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls0d_fr1_mov(PLW *wk);
void pls0d_fr1_mov(PLW *wk) {
    PLW *temp_v1;
    f32 temp_f0;
    f32 temp_f1;

    temp_v1 = wk->owner;
    if (temp_v1->frm_03 == 0) {
        temp_f1 = wk->alpha;
        if (!(temp_f1 <= 0.0f)) {
            temp_f0 = temp_f1 - 0.1f;
            wk->alpha = temp_f0;
            if (temp_f0 <= 0.0f) {
                wk->routine_0 += 1;
                wk->disp_on = 0;
            }
        }
    }
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_v1->pos_fx_x;
    if (temp_v1->dir != 0) {
        wk->pos_x = wk->pos_x + fptosi(21.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(21.0f * wk->scale_x);
    }
}

void pls0d_fr2_mov(PLW *wk);
void pls0d_fr2_mov(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    if (wk->alpha < 1.0f) {
        wk->alpha += 0.1f;
    }
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_v1->pos_fx_x;
    if (temp_v1->dir != 0) {
        wk->pos_x = wk->pos_x + fptosi(21.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(21.0f * wk->scale_x);
    }
}

void pls0d_fr5_mov(PLW *wk);
void pls0d_fr5_mov(PLW *wk) {
    PLW *temp_v0;

    temp_v0 = wk->owner;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_v0->pos_fx_x;
    if (temp_v0->dir != 0) {
        wk->pos_x = wk->pos_x + fptosi(21.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(21.0f * wk->scale_x);
    }
}

void pls0d_mov(PLW *wk);
void pls0d_mov(PLW *wk) {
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

void pls0d_fr3_mov(PLW *wk);
void pls0d_fr3_mov(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if ((s8) temp_a1->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a1->pos_fx_x;
    wk->dir = temp_a1->dir;
    ef_char_move();
}

void pls0d_die(PLW *wk) {
    wk->routine_0 += 1;
}

void pls0d_ers(PLW *wk) {
    Push_work();
}
