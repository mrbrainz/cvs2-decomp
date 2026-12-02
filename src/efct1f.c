#include "common.h"
#include "plw.h"
#include "m2c.h"
void free_set_00183310();
void efct_set_00183380();
void efct1f_ers();
void efct1f_die();

void efct1f_set();
void efct1f_set(PLW *arg0) {
    free_set_00183310(arg0);
    efct_set_00183380(arg0);
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void free1f_move(PLW *wk);
void free_set_00183310(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)free1f_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct1f_move(PLW *wk);
void efct_set_00183380(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct1f_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

extern void (*free1f_jmp_tbl__54[])();
static void free1f_move(PLW *wk) {
    PLW *temp_v1;
    struct V4 { f32 a,b,c,d; };
    struct V3 { f32 a,b,c; };

    temp_v1 = wk->owner;
    wk->obj_prio = temp_v1->obj_prio;
    wk->sort_prio = temp_v1->sort_prio - 1;
    wk->disp_flags = temp_v1->disp_flags;
    *(struct V4 *)((u8 *)wk + 0x60) = *(struct V4 *)((u8 *)temp_v1 + 0x60);
    *(struct V3 *)((u8 *)wk + 0x48) = *(struct V3 *)((u8 *)temp_v1 + 0x48);
    if (wk->frm_03 == 0) {
        wk->scale_x *= 2.0f;
        wk->scale_y *= 2.0f;
    }
    if (wk->unk_022 >= 9) {
        wk->disp_flags = 0x20;
        wk->alpha = 0.7f;
    }
    if (special_req_ck() == 0) {
        free1f_jmp_tbl__54[wk->routine_0](wk);
    }
}

extern void (*efct1f_jmp_tbl__67[])();
static void efct1f_move(PLW *wk) {
    PLW *temp_v1;
    struct V4 { f32 a,b,c,d; };
    struct V3 { f32 a,b,c; };

    temp_v1 = wk->owner;
    wk->obj_prio = temp_v1->obj_prio;
    wk->sort_prio = temp_v1->sort_prio + 1;
    wk->disp_flags = temp_v1->disp_flags;
    *(struct V4 *)((u8 *)wk + 0x60) = *(struct V4 *)((u8 *)temp_v1 + 0x60);
    *(struct V3 *)((u8 *)wk + 0x48) = *(struct V3 *)((u8 *)temp_v1 + 0x48);
    wk->scale_x *= 2.0f;
    wk->scale_y *= 2.0f;
    if (wk->unk_022 >= 9) {
        wk->disp_flags = 0x20;
        wk->alpha = 0.7f;
    }
    if (special_req_ck() == 0) {
        efct1f_jmp_tbl__67[wk->routine_0](wk);
    }
}

static void free1f_char_set(PLW *wk);
void free1f_int(PLW *wk);
void free1f_int(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    free1f_char_set(wk);
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

static void efct1f_char_set(PLW *wk);
void efct1f_int(PLW *wk);
void efct1f_int(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct1f_char_set(wk);
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void free1f_mov(PLW *wk);
void free1f_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    free1f_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct1f_mov(PLW *wk);
void efct1f_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    efct1f_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct1f_die(PLW *wk) {
    wk->routine_0 += 1;
    efct1f_ers(wk);
}

void efct1f_ers(PLW *wk) {
    Push_work();
}

static void free1f_char_set(PLW *wk) {
    PLW *temp_a3;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 temp_v1;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->eff_no != 0) {
        wk->disp_on = 1;
        if (wk->unk_022 == (temp_v1 = temp_a3->frame->eff_no)) {
            if (temp_a3->hitstop2 == 0) {
                ef_char_move();
            }
        } else {
            wk->unk_022 = (s8) temp_v1;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->eff_no);
        }
    } else {
        wk->disp_on = 0;
        wk->unk_022 = 0;
    }
}

static void efct1f_char_set(PLW *wk) {
    PLW *temp_a3;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 temp_v1;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->unk_13 != 0) {
        wk->disp_on = 1;
        if (wk->unk_022 == (temp_v1 = temp_a3->frame->unk_13)) {
            if (temp_a3->hitstop2 == 0) {
                ef_char_move();
            }
        } else {
            wk->unk_022 = (s8) temp_v1;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->unk_13);
        }
    } else {
        wk->disp_on = 0;
        wk->unk_022 = 0;
    }
}
