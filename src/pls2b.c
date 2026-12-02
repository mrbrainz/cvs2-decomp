#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
extern void (*pls2b_jmp_tbl__59[])();
void pls2b_move00();
s32 Push_work();
void pls2b_ers();
void pls2b_die();

void free_set_0028DD70(void *arg0, s8 arg1);
void pls2b_set();
void pls2b_set(PLW *arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {                              /* irregular */
    case 0:
        free_set_0028DD70((void *)((s32) arg0), 0);
        break;
    case 1:
        free_set_0028DD70((void *)((s32) arg0), 1);
        break;
    case 2:
        free_set_0028DD70((void *)((s32) arg0), 2);
        break;
    }
}


static void pls2b_move(PLW *wk);

void free_set_0028DD70(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void **, 0x10) = (void *)pls2b_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x8C);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
    pls2b_move(temp_v0);
}

extern void (*pls2b_mvjmp_tbl__52[])();
static void pls2b_move(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if (wk->char_id != temp_a1->char_id) {
        Push_work(wk);
        return;
    }
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a1 + 0x60);
    pls2b_mvjmp_tbl__52[wk->unk_020](wk);
}

void pls2b_move00(PLW *wk) {
    pls2b_jmp_tbl__59[wk->routine_0]();
}

extern void (*pls2b_jmp_tbl1__64[])();
void pls2b_move01();
void pls2b_move01(PLW *wk) {
    pls2b_jmp_tbl1__64[wk->routine_0]();
}

extern void (*pls2b_jmp_tbl1__69[])();
void pls2b_move02();
void pls2b_move02(PLW *wk) {
    pls2b_jmp_tbl1__69[wk->routine_0]();
}

s32 fptosi(f32);
void pls2b_int(PLW *wk);
void pls2b_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x33);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x - fptosi(64.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(64.0f * temp_s0->scale_x);
    }
    wk->alpha = 1.0f;
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->obj_prio = 2;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls2b_mov(PLW *wk);
void pls2b_mov(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move(wk);
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
        return;
    }
    if (((temp_s0->routine_0 != ROUTINE_0_MOVE) && (temp_s0->routine_1 != 1)) || (wk->pos_y < temp_s0->ground_y)) {
        wk->routine_0 += 1;
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
    }
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        pls2b_set(temp_s0, 1);
    }
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
}

void pls2b_int1(PLW *wk);
void pls2b_int1(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x34);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x - fptosi(64.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(64.0f * temp_s0->scale_x);
    }
    wk->alpha = 1.0f;
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    wk->obj_prio = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

struct vec3 { f32 x,y,z; };
struct vec4 { f32 x,y,z,w; };
void pls2b_mov1(PLW *wk);
void pls2b_mov1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move(wk);
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
        return;
    }
    if (((temp_s0->routine_0 != ROUTINE_0_MOVE) && (temp_s0->routine_1 != 1)) || (wk->pos_y < temp_s0->ground_y)) {
        wk->routine_0 += 1;
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        return;
    }
    wk->disp_flags = temp_s0->disp_flags;
    *(struct vec4 *)((u8 *)wk + 0x60) = *(struct vec4 *)((u8 *)temp_s0 + 0x60);
    *(struct vec3 *)((u8 *)wk + 0x48) = *(struct vec3 *)((u8 *)temp_s0 + 0x48);
    wk->scale_x *= 1.1f;
    wk->scale_y *= 1.1f;
}

void pls2b_int2(PLW *wk);
void pls2b_int2(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x57);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->alpha = 1.0f;
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->obj_prio = 2;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls2b_mov2();
void pls2b_mov2(PLW *wk) {
    if (wk->owner->hitstop2 == 0) {
        ef_char_move();
    }
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
    }
}

void pls2b_die(PLW *wk) {
    wk->routine_0 += 1;
}

void pls2b_ers(PLW *wk) {
    Push_work();
}
