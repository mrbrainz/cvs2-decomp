#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
extern void (*pls27_ty01_tbl__54[])();
void type01_move_00289AB0();
void pls27_ers();
void pls27_die();

static void pls27_move(PLW *wk);
s32 pls27_set();
s32 pls27_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls27_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
    return (s32) temp_v0;
}

extern void (*pls27_jmp_tbl__44[])();
static void pls27_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if ((temp_a1 != temp_a2->char_id) || ((u8) temp_a2->unk_190[2] != 0)) {
        Push_work(wk);
        return;
    }
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls27_jmp_tbl__44[wk->unk_020](wk);
    }
}

void type01_move_00289AB0(PLW *wk) {
    pls27_ty01_tbl__54[wk->routine_0]();
}

void type01_int_00289AD0(PLW *wk);
void type01_int_00289AD0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->shell;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 2);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->disp_flags |= 0x20;
    wk->obj_prio = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x40;
    wk->unk_0A8[2] = 0x40;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type01_mov_00289BE0(PLW *wk);
void type01_mov_00289BE0(PLW *wk) {
    PLW *temp_a2;
    s32 temp_a1;

    temp_a2 = wk->owner->shell;
    temp_a1 = temp_a2->unk_022;
    if ((temp_a1 == 5) && (temp_a2->frm_02 != 0)) {
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
        ef_char_move(wk);
    } else {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->timer = 10;
    }
}

void type01_die_00289C60();
void type01_die_00289C60(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    wk->alpha = (f32) (wk->alpha - 0.1f);
}

extern void (*pls27_ty02_tbl__79[])();
void type02_move_00289CC0();
void type02_move_00289CC0(PLW *wk) {
    pls27_ty02_tbl__79[wk->routine_0]();
}

void type02_int_00289CE0(PLW *wk);
void type02_int_00289CE0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->shell;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 3);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->disp_flags |= 0x20;
    wk->obj_prio = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->pos_y = temp_s0->ground_y;
    wk->scale_y = 0.0f;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x40;
    wk->unk_0A8[2] = 0x40;
    wk->timer2 = 0xA;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type02_mov_00289E10(PLW *wk);
void type02_mov_00289E10(PLW *wk) {
    PLW *temp_a1;
    PLW *temp_a2;
    f32 temp_f1;
    s32 temp_a1_2;

    temp_a1 = wk->owner;
    temp_a2 = temp_a1->shell;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
    wk->pos_y = temp_a1->ground_y;
    temp_a1_2 = temp_a2->unk_022;
    if ((temp_a1_2 == 6) && (temp_a2->frm_02 != 0)) {
        ef_char_move(wk);
        if ((wk->scale_y <= 1.2f) && (wk->frm_03 == 0)) {
            wk->scale_y += 0.05f;
        }
    } else {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->timer = 0xA;
    }
}

void type02_die();
void type02_die(PLW *wk) {
    s16 temp_v1;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    wk->alpha = (f32) (wk->alpha - 0.1f);
}

extern void (*pls27_ty03_tbl__107[])();
void type03_move_00289F40();
void type03_move_00289F40(PLW *wk) {
    pls27_ty03_tbl__107[wk->routine_0]();
}

s32 fptosi(f32);
void type03_int_00289F60(PLW *wk);
void type03_int_00289F60(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->shell;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (u8) wk->unk_021 + 6);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->obj_prio = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    if (wk->dir == 0) {
        wk->pos_x = wk->pos_x - fptosi(wk->scale_x * (f32) ((u8) wk->unk_021 * 0x10));
    } else {
        wk->pos_x = wk->pos_x + fptosi(wk->scale_x * (f32) ((u8) wk->unk_021 * 0x10));
    }
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x40;
    wk->unk_0A8[2] = 0x40;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type03_mov_0028A0E0();
void type03_mov_0028A0E0(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if (((s8) wk->frm_flags < 0) || ((u8) temp_a1->unk_190[2] != 0)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move();
}

extern void (*pls27_ty04_tbl__128[])();
void type04_move_0028A130();
void type04_move_0028A130(PLW *wk) {
    pls27_ty04_tbl__128[wk->routine_0]();
}

void type04_int_0028A150(PLW *wk);
void type04_int_0028A150(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->obj_prio = 3;
    wk->sort_prio = -1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->pos_y += (s16)(144.0f * wk->scale_y);
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x40;
    wk->unk_0A8[2] = 0x40;
    wk->timer = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void type04_mov_0028A280(PLW *wk);
void type04_mov_0028A280(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if ((temp_a1->routine_0 == ROUTINE_0_MOVE) && (temp_a1->routine_1 == 0) && (temp_a1->routine_2 == 8) && (temp_a1->frm_02 < 0) && ((u8) temp_a1->unk_190[2] == 0)) {
        if (temp_a1->hitstop == 0) {
            wk->timer += 0x1000;
        }
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a1->pos_fx_x;
        if (temp_a1->dir != 0) {
            wk->pos_fx_x += aaSin(wk->timer, temp_a1) * 0x70;
            wk->pos_fx_y += fptosi((8.388608e6f * wk->scale_y) + (f32) (aaSin(0x2000 - wk->timer) * 0x30));
            return;
        }
        wk->pos_fx_x -= aaSin(wk->timer, temp_a1) * 0x70;
        wk->pos_fx_y += fptosi((8.388608e6f * wk->scale_y) + (f32) (aaSin(0x2000 - wk->timer) * 0x30));
        return;
    }
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

extern void (*pls27_ty05_tbl__154[])();
void type05_move_0028A420();
void type05_move_0028A420(PLW *wk) {
    pls27_ty05_tbl__154[wk->routine_0]();
}

void type05_int_0028A440(PLW *wk);
void type05_int_0028A440(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->shell;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 5);
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    wk->scale_z = (f32) temp_s0->scale_z;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->obj_prio = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s1->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x40;
    wk->unk_0A8[2] = 0x40;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type05_mov_0028A550();
void type05_mov_0028A550(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void pls27_die(PLW *wk) {
    wk->routine_0 += 1;
    pls27_ers(wk);
}

void pls27_ers(PLW *wk) {
    Push_work();
}
