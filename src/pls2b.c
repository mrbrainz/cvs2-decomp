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
    if (wk->unk_001 != temp_a1->unk_001) {
        Push_work(wk);
        return;
    }
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a1 + 0x60);
    pls2b_mvjmp_tbl__52[wk->unk_020](wk);
}

void pls2b_move00(PLW *wk) {
    pls2b_jmp_tbl__59[wk->unk_004]();
}

extern void (*pls2b_jmp_tbl1__64[])();
void pls2b_move01();
void pls2b_move01(PLW *wk) {
    pls2b_jmp_tbl1__64[wk->unk_004]();
}

extern void (*pls2b_jmp_tbl1__69[])();
void pls2b_move02();
void pls2b_move02(PLW *wk) {
    pls2b_jmp_tbl1__69[wk->unk_004]();
}

s32 fptosi(f32);
void pls2b_int(PLW *wk);
void pls2b_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x33);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x - fptosi(64.0f * temp_s0->unk_048);
    } else {
        wk->pos_x = wk->pos_x + fptosi(64.0f * temp_s0->unk_048);
    }
    wk->alpha = 1.0f;
    wk->unk_048 = temp_s0->unk_048;
    wk->unk_04C = temp_s0->unk_04C;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_024 = 2;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void pls2b_mov(PLW *wk);
void pls2b_mov(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move(wk);
    if (screen_lr_ck(wk) == 0) {
        wk->unk_004 += 1;
        return;
    }
    if (((temp_s0->unk_004 != 1) && (temp_s0->unk_005 != 1)) || (wk->pos_y < temp_s0->ground_y)) {
        wk->unk_004 += 1;
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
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
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x34);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x - fptosi(64.0f * temp_s0->unk_048);
    } else {
        wk->pos_x = wk->pos_x + fptosi(64.0f * temp_s0->unk_048);
    }
    wk->alpha = 1.0f;
    wk->unk_048 = temp_s0->unk_048;
    wk->unk_04C = temp_s0->unk_04C;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    wk->unk_024 = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

struct vec3 { f32 x,y,z; };
struct vec4 { f32 x,y,z,w; };
void pls2b_mov1(PLW *wk);
void pls2b_mov1(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move(wk);
    if (screen_lr_ck(wk) == 0) {
        wk->unk_004 += 1;
        return;
    }
    if (((temp_s0->unk_004 != 1) && (temp_s0->unk_005 != 1)) || (wk->pos_y < temp_s0->ground_y)) {
        wk->unk_004 += 1;
        return;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        return;
    }
    wk->disp_flags = temp_s0->disp_flags;
    *(struct vec4 *)((u8 *)wk + 0x60) = *(struct vec4 *)((u8 *)temp_s0 + 0x60);
    *(struct vec3 *)((u8 *)wk + 0x48) = *(struct vec3 *)((u8 *)temp_s0 + 0x48);
    wk->unk_048 *= 1.1f;
    wk->unk_04C *= 1.1f;
}

void pls2b_int2(PLW *wk);
void pls2b_int2(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x57);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->alpha = 1.0f;
    wk->unk_048 = temp_s0->unk_048;
    wk->unk_04C = temp_s0->unk_04C;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_024 = 2;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void pls2b_mov2();
void pls2b_mov2(PLW *wk) {
    if (wk->owner->unk_14E == 0) {
        ef_char_move();
    }
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
    }
}

void pls2b_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls2b_ers(PLW *wk) {
    Push_work();
}
