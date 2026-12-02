#include "common.h"
#include "plw.h"
#include "m2c.h"
void type03_mov(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_jmp_tbl__53[])();
void type00_move_0027D450();
void pls16_die();
s32 Push_work();
void pls16_ers();

static void pls16_move(PLW *wk);
s32 pls16_set();
s32 pls16_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls16_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->is_square = 0;
    }
    return (s32) temp_v0;
}

extern void (*pls16_jmp_tbl__44[])();
static void pls16_move(PLW *wk) {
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
        pls16_jmp_tbl__44[wk->unk_020](wk);
    }
}

void type00_move_0027D450(PLW *wk) {
    type00_jmp_tbl__53[wk->routine_0]();
}

void type00_int_0027D470(PLW *wk);
void type00_int_0027D470(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

extern void (*type00_mov_tbl__63_003F0FB8[2])();
void type00_mov_0027D510(PLW *wk);
void type00_mov_0027D510(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    if ((temp_a2->routine_0 != ROUTINE_0_MOVE) || (temp_a2->routine_1 != 0) || (temp_a1 = temp_a2->routine_2, (temp_a1 != 7))) {
        wk->routine_0 += 1;
        return;
    }
    type00_mov_tbl__63_003F0FB8[wk->routine_1]();
}

void ty00_m00_0027D580(PLW *wk);
void ty00_m00_0027D580(PLW *wk) {
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Position;

    PLW *temp_v0;

    temp_v0 = wk->owner;
    *(Position *)((u8 *)wk + 0x3C) = *(Position *)((u8 *)temp_v0 + 0x3C);
    ef_char_move(wk);
    if ((s8)wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

extern void (*type01_jmp_tbl__78[])();
void type01_move_0027D5E0();
void type01_move_0027D5E0(PLW *wk) {
    if ((u8) wk->unk_021 != 0) {
        wk->obj_prio = wk->owner->obj_prio;
        wk->sort_prio = wk->owner->sort_prio + 1;
    }
    type01_jmp_tbl__78[wk->routine_0]();
}

void type01_int_0027D630(PLW *wk);
void type01_int_0027D630(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_a1;
    u8 *temp_a1_2;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_a1 = temp_s0->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 0xC)];
    if ((u8) wk->unk_021 == 0) {
        ef_char_set(wk, temp_a1_2, 3);
    } else {
        ef_char_set(wk, temp_a1_2, 2);
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

typedef struct {
    f32 x, y, z;
} V3f_local;
void type01_mov_0027D6F0(PLW *wk);
void type01_mov_0027D6F0(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    if ((temp_a2->routine_0 != ROUTINE_0_MOVE) || (temp_a2->routine_1 != 0) ||
        (temp_a1 = temp_a2->routine_2, temp_a1 != 7)) {
        wk->routine_0 += 1;
        return;
    }
    *(V3f_local *)((u8 *)wk + 0x3C) = *(V3f_local *)((u8 *)temp_a2 + 0x3C);
    ef_char_move(wk);
    if (M2C_FIELD(wk, s8 *, 0xB3) < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

extern void (*type02_jmp_tbl__103[])();
void type02_move_0027D790();
void type02_move_0027D790(PLW *wk) {
    if ((u8) wk->unk_021 != 0) {
        wk->obj_prio = wk->owner->obj_prio;
        wk->sort_prio = wk->owner->sort_prio + 1;
    }
    type02_jmp_tbl__103[wk->routine_0]();
}

void type02_int_0027D7E0(PLW *wk);
void type02_int_0027D7E0(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_a1;
    u8 *temp_a1_2;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_a1 = temp_s0->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 0xC)];
    if ((u8) wk->unk_021 == 0) {
        ef_char_set(wk, temp_a1_2, 4);
    } else {
        ef_char_set(wk, temp_a1_2, 5);
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type02_mov_0027D8A0(PLW *wk);
void type02_mov_0027D8A0(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    if ((temp_a2->routine_0 != ROUTINE_0_MOVE) || (temp_a2->routine_1 != 0) || (temp_a1 = temp_a2->routine_2, (temp_a1 != 7))) {
        wk->routine_0 += 1;
        return;
    }
    *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)temp_a2 + 0x3C);
    ef_char_move(wk);
    if (*(s8 *)((u8 *)wk + 0xB3) < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

extern void (*type03_jmp_tbl__128[])();
void type03_move();
void type03_move(PLW *wk) {
    if ((u8) wk->unk_021 != 0) {
        wk->obj_prio = wk->owner->obj_prio;
        wk->sort_prio = wk->owner->sort_prio + 1;
    }
    type03_jmp_tbl__128[wk->routine_0]();
}

void type03_int(PLW *wk);
void type03_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_a1;
    u8 *temp_a1_2;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_a1 = temp_s0->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 0xC)];
    if ((u8) wk->unk_021 == 0) {
        ef_char_set(wk, temp_a1_2, 6);
    } else {
        ef_char_set(wk, temp_a1_2, 8);
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type03_mov(wk);
}

extern void (*type03_mov_tbl__143[2])();
void type03_mov(PLW *wk) {
    PLW *temp_a2;
    u16 temp_a1;

    temp_a2 = wk->owner;
    if ((temp_a2->routine_0 != ROUTINE_0_MOVE) || (temp_a2->routine_1 != 0) || (temp_a2->routine_2 != 8) || (temp_a1 = (u16) temp_a2->sp_id, (temp_a1 != 3))) {
        wk->routine_0 += 1;
        return;
    }
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
    if (temp_a2->hitstop2 == 0) {
        type03_mov_tbl__143[wk->routine_1](wk);
    }
}

void ty03_m00();
void ty03_m00(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s1 = wk->owner;
    ef_char_move();
    if (temp_s1->unk_3C0[0] != 0) {
        wk->routine_1 += 1;
        temp_a0 = temp_s1->cd->anim;
        temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 0xC)];
        if ((u8) wk->unk_021 == 0) {
            ef_char_set(wk, temp_a1, 7);
            return;
        }
        ef_char_set(wk, temp_a1, 9);
    }
}

void ty03_m01();
void ty03_m01(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

extern void (*type04_jmp_tbl__172[])();
void type04_move();
void type04_move(PLW *wk) {
    wk->obj_prio = wk->owner->obj_prio;
    wk->sort_prio = wk->owner->sort_prio + 1;
    type04_jmp_tbl__172[wk->routine_0]();
}

void type04_mov();
void type04_int(PLW *wk);
void type04_int(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0xA);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_a2 = temp_s0->dir;
    wk->dir = temp_a2;
    wk->disp_on = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->timer = 0x1E;
    type04_mov(wk, 4, temp_a2, 1);
}

extern void (*type04_mov_tbl__182[2])();
void type04_mov(PLW *wk) {
    type04_mov_tbl__182[wk->routine_1]();
}

void ty04_m00(PLW *wk) {
    PLW *temp_a1;
    s16 temp_a1_2;

    temp_a1 = wk->owner;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a1->pos_fx_x;
    wk->alpha -= 0.033333335f;
    temp_a1_2 = wk->timer;
    wk->timer = temp_a1_2 - 1;
    if (temp_a1_2 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void pls16_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pls16_ers(PLW *wk) {
    Push_work();
}
