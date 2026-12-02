#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*pls12_jmp_tbl__65[])();
void pls12_move00();
s32 Push_work();
void pls12_ers();
void pls12_die();

void free_set_0027C770(PLW *, s32);
void pls12_set();
void pls12_set(PLW *arg0, s32 arg1) {
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {
    case 0:
        free_set_0027C770(arg0, 0);
        return;
    case 1:
        free_set_0027C770(arg0, 1);
        return;
    case 2:
        free_set_0027C770(arg0, 2);
        return;
    case 3:
        free_set_0027C770(arg0, 3);
        return;
    case 4:
        free_set_0027C770(arg0, 4);
        return;
    case 5:
        free_set_0027C770(arg0, 5);
        /* fallthrough */
    default:
        return;
    }
}

static void pls12_move(PLW *wk);
void free_set_0027C770(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls12_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->pl_slot;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 3;
    }
}

extern void (*pls12_mvjmp_tbl__56[])();
static void pls12_move(PLW *wk) {
    s8 temp_a1;
    void *temp_a2;
    void *temp_a3;

    temp_a2 = M2C_FIELD(wk, void **, 0x18);
    temp_a1 = wk->char_id;
    temp_a3 = M2C_FIELD(temp_a2, void **, 0x3B0);
    if (temp_a1 != M2C_FIELD(temp_a2, s8 *, 1)) {
        Push_work(wk);
        return;
    }
    wk->alpha = (f32) M2C_FIELD(temp_a2, f32 *, 0x60);
    wk->disp_flags = (s32) M2C_FIELD(temp_a2, s32 *, 0x28);
    wk->disp_flags = (s32) (wk->disp_flags | 0x20);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = (s8) M2C_FIELD(temp_a2, s8 *, 0x24);
    wk->sort_prio = (s8) (M2C_FIELD(temp_a2, s8 *, 0x8B) - 1);
    if (M2C_FIELD(temp_a3, u8 *, 0x1A4) == 0) {
        pls12_mvjmp_tbl__56[wk->unk_020](wk);
    }
}

void pls12_move00(PLW *wk) {
    pls12_jmp_tbl__65[wk->routine_0]();
}

s32 fptosi(f32);
void pls12_int(PLW *wk);
void pls12_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_046 = (s16) (wk->unk_046 - 4);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x10);
    wk->vel_x = 0x46;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x - fptosi(32.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x + fptosi(32.0f * temp_s0->scale_x);
    }
        wk->pos_y = wk->pos_y + fptosi(107.0f * temp_s0->scale_y);
    wk->vel_x = 0x30000;
    wk->acc_x = 0;
    wk->vel_y = 0x50000;
    wk->acc_y = -0x4000;
}

extern void (*pls12_mjmp_tbl0__78[2])();
void pls12_mov();
void pls12_mov(PLW *wk) {
    pls12_mjmp_tbl0__78[wk->routine_1]();
}

s32 screen_lr_ck();
void pls12_mov00(PLW *wk);
void pls12_mov00(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    if (wk->dir == 0) {
        wk->vel_x += wk->acc_x;
        wk->pos_fx_x -= wk->vel_x;
    } else {
        wk->vel_x += wk->acc_x;
        wk->pos_fx_x = wk->pos_fx_x + wk->vel_x;
    }
    wk->vel_y += wk->acc_y;
    wk->pos_fx_y += wk->vel_y;
    if (screen_lr_ck(wk) == 0) {
        wk->routine_1 += 1;
    } else if (((temp_s0->routine_0 != ROUTINE_0_MOVE) && (temp_s0->routine_1 != 1)) || (wk->pos_y < temp_s0->ground_y)) {
        wk->routine_1 += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x11);
    }
    ef_char_move(wk);
}

void pls12_mov01();
void pls12_mov01(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->routine_0 += 1;
    }
}

extern void (*pls12_jmp_tbl1__104[])();
void pls12_move01();
void pls12_move01(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls12_jmp_tbl1__104[wk->routine_0]();
    }
}

void pls12_int1(PLW *wk);
void pls12_int1(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_046 = (s16) (wk->unk_046 - 4);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x10);
    wk->vel_x = 0x46;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    if (temp_s0->dir == 0) {
        temp_s1_2 = temp_s1->pos_x;
        wk->pos_x = temp_s1_2 + fptosi(64.0f * temp_s0->scale_x);
    } else {
        temp_s1_3 = temp_s1->pos_x;
        wk->pos_x = temp_s1_3 - fptosi(64.0f * temp_s0->scale_x);
    }
        temp_s1_4 = temp_s0->pos_y;
    wk->pos_y = temp_s1_4 + fptosi(107.0f * temp_s0->scale_y);
    wk->vel_x = -0x20000;
    wk->acc_x = 0;
    wk->vel_y = 0x40000;
    wk->acc_y = -0x4000;
}

extern void (*pls12_mjmp_tbl1__119[2])();
void pls12_mov1();
void pls12_mov1(PLW *wk) {
    pls12_mjmp_tbl1__119[wk->routine_1]();
}

void pls12_mov10(PLW *wk);
void pls12_mov10(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->dir == 0) {
        wk->vel_x += wk->acc_x;
        wk->pos_fx_x -= wk->vel_x;
    } else {
        wk->vel_x += wk->acc_x;
        wk->pos_fx_x += wk->vel_x;
    }
    wk->vel_y += wk->acc_y;
    wk->pos_fx_y += wk->vel_y;
    if (screen_lr_ck(wk) == 0) {
        wk->routine_1 += 1;
    } else {
        if ((temp_s0->routine_0 != ROUTINE_0_MOVE) && (temp_s0->routine_1 != 1)) {
            wk->routine_0 = wk->routine_0 + 1;
            goto block_13;
        }
        if (wk->dir != 0) {
            if (!(((f32) temp_s0->pos_x + (72.0f * temp_s0->scale_x)) < (f32) wk->pos_x)) {
                wk->routine_0 = wk->routine_0 + 1;
                goto block_13;
            }
        } else if (((f32) temp_s0->pos_x - (72.0f * temp_s0->scale_x)) <= (f32) wk->pos_x) {
            wk->routine_0 = wk->routine_0 + 1;
block_13:;
        }
    }
    ef_char_move(wk);
}

void pls12_mov11();
void pls12_mov11(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->routine_0 += 1;
    }
}

extern void (*pls12_jmp_tbl2__151[])();
void pls12_move02();
void pls12_move02(PLW *wk) {
    pls12_jmp_tbl2__151[wk->routine_0]();
}

void pls12_int2(PLW *wk);
void pls12_int2(PLW *wk) {
    PLW *temp_a1;
    PLW *temp_s0;
    u8 *temp_v1;

    temp_a1 = wk->owner;
    temp_s0 = temp_a1->opp;
    wk->routine_0 += 1;
    wk->cd = temp_a1->cd;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_prio = temp_a1->disp_prio;
    wk->unk_0A5[0] = 1;
    wk->dir = temp_s0->dir;
    temp_v1 = temp_a1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x12);
    wk->vel_x = 0x46;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->dir = temp_s0->dir;
}

extern void (*pls12_mjmp_tbl2__161[2])();
void pls12_mov2();
void pls12_mov2(PLW *wk) {
    wk->obj_prio = 2;
    wk->sort_prio = -1;
    if (Sys->unk_13F[3] == 0) {
        pls12_mjmp_tbl2__161[wk->routine_1]();
    }
}

void pls12_mov20();
void pls12_mov20(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if (screen_lr_ck(wk) == 0) {
        wk->routine_1 += 1;
    } else {
        if ((temp_s1->routine_0 != ROUTINE_0_MOVE) && (temp_s1->routine_1 != 1)) {
            wk->routine_0 = wk->routine_0 + 1;
            goto block_7;
        }
        if ((s8) wk->frm_flags < 0) {
            wk->routine_0 = wk->routine_0 + 1;
block_7:;
        }
    }
    ef_char_move(wk);
}

void pls12_mov21();
void pls12_mov21(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->routine_0 += 1;
    }
}

extern void (*pls12_jmp_tbl3__187[])();
void pls12_move03();
void pls12_move03(PLW *wk) {
    pls12_jmp_tbl3__187[wk->routine_0]();
}

void pls12_int3(PLW *wk);
void pls12_int3(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a2;
    u8 *temp_a1;
    u8 *temp_a3;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_prio = temp_s0->disp_prio;
    wk->unk_0A5[0] = 1;
    wk->dir = temp_s0->dir;
    temp_a2 = wk->unk_020;
    temp_a3 = temp_s0->cd->anim;
    temp_a1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 0xC)];
    switch (temp_a2) {                              /* irregular */
    case 3:
        ef_char_set(wk, temp_a1, 6);
        break;
    case 4:
        ef_char_set(wk, temp_a1, 0xA);
        break;
    case 5:
        ef_char_set(wk, temp_a1, 8);
        break;
    }
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x20;
    wk->unk_0A8[0] = 0x20;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->dir = temp_s0->dir;
}

void pls12_mov3();
void pls12_mov3(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
    }
}

void pls12_die(PLW *wk) {
    wk->routine_0 += 1;
}

void pls12_ers(PLW *wk) {
    Push_work();
}
