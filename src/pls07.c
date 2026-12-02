#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void pls07_ers();
void pls07_die();

void free_set_00276950(void *arg0, s8 arg1);
void pls07_set();
void pls07_set(PLW *arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 & 0xFF;
    switch (temp_a1) {                              /* irregular */
    case 0:
        free_set_00276950((void *)((s32) arg0), 0x4E);
        break;
    case 1:
        free_set_00276950((void *)((s32) arg0), 0x48);
        break;
    case 2:
        free_set_00276950((void *)((s32) arg0), 0x49);
        break;
    case 3:
        free_set_00276950((void *)((s32) arg0), 0x4A);
        break;
    }
}


static void pls07_move(PLW *wk);

void free_set_00276950(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s32 **, 0x10) = (void *)pls07_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

typedef struct { f32 x, y, z, w; } V4f;
extern void (*pls07_jmp_tbl__53[])();
static void pls07_move(PLW *wk) {
    PLW *own;
    PLW *opp;

    own = wk->owner;
    opp = own->opp;
    if (wk->char_id != own->char_id) {
        Push_work(wk);
        return;
    }
    wk->obj_prio = own->obj_prio;
    wk->sort_prio = own->sort_prio - 1;
    wk->disp_flags = own->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)own + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)own + 0x48);
    if (M2C_FIELD(opp, u8 *, 0x1A4) == 0) {
        pls07_jmp_tbl__53[wk->routine_0]();
    }
    if (wk->frm_03 != 0) {
        wk->scale_x *= 2.0f;
        wk->scale_y *= 2.0f;
    }
}

void pls07_int(PLW *wk);
void pls07_int(PLW *wk) {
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

void pls07_mov(PLW *wk);
void pls07_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a2;
    s32 temp_s2;
    s32 temp_s0_2;

    temp_a2 = wk->unk_020;
    temp_s0 = wk->owner;
    if (temp_a2 != 0x4E) {
        if (temp_a2 != 0x48) {
            temp_s2 = temp_s0->pos_y;
            wk->pos_y = temp_s2 + (s32)(32.0f * wk->scale_y);
        }
        if (wk->unk_020 != 0x49) {
            temp_s0_2 = temp_s0->pos_y;
            wk->pos_y = temp_s0_2 + (s32)(56.0f * wk->scale_y);
        }
        if ((s8) wk->frm_flags < 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            return;
        }
        ef_char_move(wk);
        return;
    }
    *(V3f *)((u8 *)wk + 0x3C) = *(V3f *)((u8 *)temp_s0 + 0x3C);
    temp_s2 = (s32)(16.0f * wk->scale_y); wk->pos_y = wk->pos_y + temp_s2;
    if ((temp_s0->routine_0 != ROUTINE_0_MOVE) || (temp_s0->routine_1 != 0) || (temp_s0->step > 4)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        return;
    }
    ef_char_move(wk);
}

void pls07_die(PLW *wk) {
    wk->routine_0 += 1;
    pls07_ers(wk);
}

void pls07_ers(PLW *wk) {
    Push_work();
}
