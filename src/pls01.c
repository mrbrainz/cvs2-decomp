#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void pls01_ers();
void pls01_die();

void free_set_00275780(void *arg0, s8 arg1);
void pls01_set();
void pls01_set(PLW *arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 & 0xFF;
    switch (temp_a1) {                              /* irregular */
    case 0:
        free_set_00275780((void *)((s32) arg0), 0);
        break;
    case 1:
        free_set_00275780((void *)((s32) arg0), 2);
        break;
    }
}


static void pls01_move(PLW *wk);

void free_set_00275780(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 **, 0x10) = (void *)pls01_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

typedef struct {
    f32 x, y, z, w;
} V4f;
typedef struct {
    f32 x, y, z;
} V3f_local;
extern void (*pls01_jmp_tbl__51[])(PLW *, s8, PLW *, PLW *);
static void pls01_move(PLW *wk) {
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
    *(V3f_local *)((u8 *)wk + 0x48) = *(V3f_local *)((u8 *)temp_a2 + 0x48);
    if (*((u8 *)temp_a3 + 0x1A4) == 0) {
        pls01_jmp_tbl__51[wk->routine_0](wk, temp_a1, temp_a2, temp_a3);
    }
}

void pls01_int(PLW *wk);
void pls01_int(PLW *wk) {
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
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void pls01_mov();
void pls01_mov(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    if ((temp_a2->routine_0 != ROUTINE_0_MOVE) || (temp_a2->routine_1 != 0) || (temp_a1 = temp_a2->routine_2, (temp_a1 != 7))) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move();
}

void pls01_die(PLW *wk) {
    wk->routine_0 += 1;
    pls01_ers(wk);
}

void pls01_ers(PLW *wk) {
    Push_work();
}
