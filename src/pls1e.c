#include "common.h"
#include "plw.h"
#include "m2c.h"
void type00_mov_00283360(PLW *wk);
void type01_mov_002836C0(PLW *wk);
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
void pls1e_die();
s32 Push_work();
void pls1e_ers();

static void pls1e_move();
s32 pls1e_set();
s32 pls1e_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls1e_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = (s8) arg0->obj_prio;
        temp_v0->sort_prio = -1;
    }
    return (s32) temp_v0;
}

extern void (*pls1e_jmp_tbl__44[])();
static void pls1e_move();
static void pls1e_move(PLW *wk) {
    if (wk->char_id != wk->owner->char_id) {
        Push_work();
        return;
    }
    pls1e_jmp_tbl__44[wk->unk_020]();
}

extern void (*type00_jmp_tbl__51[])();
void type00_move_002831F0(PLW *wk);
void type00_move_002831F0(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;
    int temp_a1_2;

    temp_a2 = wk->owner;
    temp_a1 = wk->char_id;
    temp_a3 = temp_a2->opp;
    if (temp_a1 != temp_a2->char_id) {
        Push_work(wk, temp_a1, temp_a2, temp_a3);
        return;
    }
    temp_a1_2 = temp_a2->obj_prio;
    wk->obj_prio = temp_a1_2;
    wk->sort_prio = -1;
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        type00_jmp_tbl__51[wk->routine_0](wk, temp_a1_2, temp_a2, temp_a3);
    }
}

void type00_int_00283270(PLW *wk);
void type00_int_00283270(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_flags = temp_s0->disp_flags;
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = temp_s0->scale_y;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    wk->alpha = 0.0f;
    wk->timer = 0x10;
    type00_mov_00283360(wk);
}

extern void (*type00_mov_tbl__65[])();
void type00_mov_00283360(PLW *wk) {
    PLW *temp_a3;
    PLW *temp_s0;

    temp_a3 = wk->owner;
    temp_s0 = temp_a3->opp;
    if ((temp_a3->routine_0 != ROUTINE_0_MOVE) || (temp_a3->routine_1 != 0) || (temp_a3->routine_2 != 8)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a3->pos_fx_x;
    wk->pos_y += (s16)(64.0f * temp_a3->scale_y);
    ef_char_move(wk);
    if ((u8) temp_s0->unk_1A3[1] == 0) {
        type00_mov_tbl__65[wk->routine_0](wk);
    }
}

void ty00_m00_00283440(PLW *wk);
void ty00_m00_00283440(PLW *wk) {
    struct copyvec { f32 v[4]; };
    PLW *temp_a2;
    s16 temp_a1;

    temp_a2 = wk->owner;
    wk->alpha += 0.0625f;
    temp_a1 = wk->timer;
    wk->timer = temp_a1 - 1;
    if (temp_a1 == 0) {
        wk->routine_1 += 1;
        *(struct copyvec *)((u8 *)wk + 0x60) = *(struct copyvec *)((u8 *)temp_a2 + 0x60);
        return;
    }
    if ((s8)M2C_FIELD(temp_a2, s8 *, 0x3C4) != 0) {
        wk->routine_1 += 1;
        wk->routine_1 += 1;
    }
}

void ty00_m01_002834D0();
void ty00_m01_002834D0(PLW *wk) {
    if ((s8) wk->owner->unk_3C4 != 0) {
        wk->routine_1 += 1;
        wk->timer = 0x28;
    }
}

void ty00_m02_00283500();
void ty00_m02_00283500(PLW *wk) {
    PLW *temp_a1;
    s16 temp_a1_2;

    temp_a1 = wk->owner;
    M2C_FIELD(wk, f32 *, 0x48) = (f32) (M2C_FIELD(wk, f32 *, 0x48) - (M2C_FIELD(temp_a1, f32 *, 0x48) / 40.0f)); /* keep M2C_FIELD */
    M2C_FIELD(wk, f32 *, 0x4C) = (f32) (M2C_FIELD(wk, f32 *, 0x4C) - (M2C_FIELD(temp_a1, f32 *, 0x4C) / 40.0f)); /* keep M2C_FIELD */
    temp_a1_2 = wk->timer;
    wk->timer = (s16) (temp_a1_2 - 1);
    if (temp_a1_2 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

extern void (*type01_jmp_tbl__98[])();
void type01_move_00283560();
void type01_move_00283560(PLW *wk) {
    if ((u8) wk->owner->opp->super_freeze == 0) {
        type01_jmp_tbl__98[wk->routine_0]();
    }
}

void type01_int_002835B0(PLW *wk);
void type01_int_002835B0(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags | 0x20;
    wk->scale_x = temp_s0->scale_x;
    wk->scale_y = 1.1f * temp_s0->scale_y;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type01_mov_002836C0(wk);
}

extern void (*type01_mov_tbl__110[2])();
void type01_mov_002836C0(PLW *wk) {
    PLW *temp_s1;
    s8 temp_a1;

    temp_s1 = wk->owner;
    if ((temp_s1->routine_0 != ROUTINE_0_MOVE) || (temp_s1->routine_1 != 0) || (temp_a1 = temp_s1->routine_2, (temp_a1 != 8))) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move(wk);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    type01_mov_tbl__110[wk->routine_1](wk);
}

void ty01_m00_00283770();
void ty01_m00_00283770(PLW *wk) {
    if ((s8) wk->owner->unk_3C4 != 0) {
        wk->routine_1 += 1;
        wk->timer = 0x28;
    }
}

void ty01_m01_002837A0();
void ty01_m01_002837A0(PLW *wk) {
    s16 temp_a1;

    wk->scale_x = (f32) (wk->scale_x + ((wk->owner->scale_x / 40.0f) / 2.0f));
    wk->alpha = (f32) (wk->alpha - 0.025f);
    temp_a1 = wk->timer;
    wk->timer = (s16) (temp_a1 - 1);
    if (temp_a1 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

extern void (*type02_jmp_tbl__131[])();
void type02_move_00283810(PLW *wk);
void type02_move_00283810(PLW *wk) {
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
    wk->sort_prio = -1;
    if (((u8 *)temp_a3->unk_1A3)[1] == 0) {
        type02_jmp_tbl__131[wk->routine_0]();
    }
}

void type02_int_00283890(PLW *wk);
void type02_int_00283890(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x13);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags | 0x20;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type02_mov_00283990(PLW *wk);
void type02_mov_00283990(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if ((temp_s0->frm_03 == 0) || ((u8) temp_s0->unk_190[2] != 0)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move();
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
}

extern void (*type03_jmp_tbl__152[])();
void type03_move_00283A10(PLW *wk);
void type03_move_00283A10(PLW *wk) {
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
    wk->sort_prio = -1;
    if (((u8 *)temp_a3->unk_1A3)[1] == 0) {
        type03_jmp_tbl__152[wk->routine_0]();
    }
}

void type03_int_00283A90(PLW *wk);
void type03_int_00283A90(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x17);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags | 0x20;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type03_mov_00283B90(PLW *wk);
void type03_mov_00283B90(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if ((temp_s0->frm_03 == 0) || ((u8) temp_s0->unk_190[2] != 0)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move();
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
}

extern void (*type04_jmp_tbl__173[])();
void type04_move_00283C10(PLW *wk);
void type04_move_00283C10(PLW *wk) {
    PLW *owner = wk->owner;

    if (wk->char_id != owner->char_id) {
        Push_work();
    } else {
        wk->obj_prio = owner->obj_prio;
        wk->sort_prio = -1;
        type04_jmp_tbl__173[wk->routine_0]();
    }
}

s32 fptosi(f32);
void type04_int_00283C80(PLW *wk);
void type04_int_00283C80(PLW *wk) {
    PLW *temp_s0;
    s32 var_v1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x19);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        var_v1 = 0x40000;
        wk->pos_x = wk->pos_x + fptosi(60.0f * temp_s0->scale_x);
        wk->vel_x = var_v1;
    } else {
        var_v1 = -0x40000;
        wk->pos_x = wk->pos_x - fptosi(60.0f * temp_s0->scale_x);
        wk->vel_x = var_v1;
    }
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

void type04_mov_00283DE0();
void type04_mov_00283DE0(PLW *wk) {
    ef_char_move();
    if (wk->frm_03 != 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    }
    if (screen_lr_ck(wk) == 0) {
        wk->routine_0 += 1;
    }
}

extern void (*type05_jmp_tbl__197[])();
void type05_move(PLW *wk);
void type05_move(PLW *wk) {
    PLW *owner = wk->owner;

    if (wk->char_id != owner->char_id) {
        Push_work();
    } else {
        wk->obj_prio = owner->obj_prio;
        wk->sort_prio = -1;
        type05_jmp_tbl__197[wk->routine_0]();
    }
}

void type05_int(PLW *wk);
void type05_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x1A);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir == 0) {
        wk->vel_x = -0x38000;
        wk->pos_x = temp_s0->pos_x + 0x1AE;
    } else {
        wk->vel_x = 0x38000;
        wk->pos_x = temp_s0->pos_x - 0x1AE;
    }
    wk->timer = 0x48;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
}

extern void (*type05_mov_tbl__213[2])();
void type05_mov();
void type05_mov(PLW *wk) {
    type05_mov_tbl__213[wk->routine_1]();
}

void ty05_m00();
void ty05_m00(PLW *wk) {
    PLW *temp_a1;
    s16 temp_v0;
    u8 *temp_v1;

    temp_a1 = wk->owner;
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->routine_1 += 1;
        temp_a1->unk_3D7[6] = 1;
        temp_v1 = temp_a1->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x1B);
        return;
    }
    ef_char_move();
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
}

void ty05_m01(PLW *wk);
void ty05_m01(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a0;

    temp_s0 = wk->owner;
    ef_char_move();
    temp_a0 = wk->frm_02;
    if (temp_a0 != 0) {
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - (s8) temp_a0;
        } else {
            wk->pos_x += (s8) temp_a0;
        }
        wk->frm_02 = 0;
    }
    if (wk->frm_03 == 1) {
        wk->pos_fx_x += wk->vel_x;
    }
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        temp_s0->unk_3D7[6] = 2;
    }
}

void pls1e_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pls1e_ers(PLW *wk) {
    Push_work();
}
