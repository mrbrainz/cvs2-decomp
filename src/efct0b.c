#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void efct0b_die();
s32 Push_work();
void efct0b_ers();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct0b_move(PLW *wk);
s32 efct0b_set();
s32 efct0b_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct0b_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 1;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
    return (s32) temp_v0;
}

typedef struct { f32 a, b, c, d; } V4f;
extern void (*efct0b_jmp_tbl__44[])();
static void efct0b_move(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->obj_prio = temp_v1->obj_prio;
    wk->sort_prio = temp_v1->sort_prio - 1;
    wk->disp_flags = temp_v1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if (special_req_ck() == 0) {
        efct0b_jmp_tbl__44[wk->routine_0](wk);
    }
}

static void efct0b_char_set(PLW *wk);
void efct0b_int(PLW *wk);
void efct0b_int(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct0b_char_set(wk);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void efct0b_mov(PLW *wk);
void efct0b_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    efct0b_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct0b_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void efct0b_ers(PLW *wk) {
    Push_work();
}

static void efct0b_char_set(PLW *wk) {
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

static void efct0b_move2(u8 *arg0);
void efct0b_set2();
void efct0b_set2(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct0b_move2;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 1;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
}

extern void (*efct0b_jmp_tbl2__89[])(void *work);
static void efct0b_move2(u8 *arg0) {
    struct vec3 { f32 v[3]; };
    struct vec4 { f32 v[4]; };
    u8 *a1 = *(u8 **)(arg0 + 0x18);
    u8 *s0 = arg0;

    if ((s8)arg0[1] != (s8)a1[1]) {
        Push_work(arg0);
        return;
    }

    *(s8 *)(s0 + 0x24) = *(s8 *)(a1 + 0x24);
    *(s8 *)(s0 + 0x8B) = (s8)(*(s8 *)(a1 + 0x8B) - 1);
    *(u32 *)(s0 + 0x28) = *(u32 *)(a1 + 0x28);

    *(struct vec4 *)((u8 *)s0 + 0x60) = *(struct vec4 *)((u8 *)a1 + 0x60);
    *(struct vec3 *)((u8 *)s0 + 0x48) = *(struct vec3 *)((u8 *)a1 + 0x48);

    if (special_req_ck(arg0) == 0) {
        efct0b_jmp_tbl2__89[(s8)s0[4]](s0);
    }
}

s32 fptosi(f32);
void efct0b_int2(PLW *wk);
void efct0b_int2(PLW *wk) {
    PLW *temp_s0;
    s32 temp_a0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x11);
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x + fptosi(59.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(59.0f * wk->scale_x);
    }
    wk->pos_y = wk->pos_y + fptosi(99.0f * wk->scale_y);
    wk->unk_046 = (s16) (wk->unk_046 - 4);
    wk->vel_y = 0x20000;
    wk->acc_y = -0x1000;
    temp_a0 = temp_s0->pos_fx_x - wk->pos_fx_x;
    wk->vel_x = temp_a0 / 64;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void efct0b_mov2(PLW *wk);
void efct0b_mov2(PLW *wk) {
    PLW *temp_v1;
    s16 temp_a1_2;
    s32 temp_a1;
    s32 temp_a2_2;
    s8 temp_a2;
    u8 *temp_v1_2;

    temp_a2 = wk->routine_1;
    temp_v1 = wk->owner;
    switch (temp_a2) {
    case 0:
        temp_a2_2 = wk->pos_fx_x;
        wk->pos_fx_x = temp_a2_2 + wk->vel_x;
        wk->pos_fx_y += wk->vel_y;
        temp_a1 = wk->vel_y;
        wk->vel_y = temp_a1 + wk->acc_y;
        if ((f32) wk->pos_y <= ((f32) temp_v1->ground_y + (85.0f * wk->scale_y))) {
            wk->routine_1 += 1;
            wk->timer = 4;
        }
        ef_char_move();
        return;
    case 1:
        wk->timer -= 1;
        if (wk->timer <= 0) {
            wk->routine_1 += 1;
            wk->vel_y = 0x10000;
            wk->acc_y = -0x2000;
            return;
        }
        break;
    case 2:
        wk->pos_fx_x += wk->vel_x;
        wk->pos_fx_y += wk->vel_y;
        wk->vel_y += wk->acc_y;
        temp_a1_2 = wk->pos_y;
        if (temp_a1_2 <= temp_v1->ground_y) {
            wk->routine_1 += 1;
            wk->pos_y = temp_v1->ground_y;
            wk->pos_y_frac = 0;
            temp_v1_2 = temp_v1->cd->anim;
            ef_char_set(wk, &temp_v1_2[M2C_FIELD(temp_v1_2, s32 *, 0xC)], 0x12);
            return;
        }
        ef_char_move();
        return;
    case 3:
        ef_char_move();
        break;
    }
}
