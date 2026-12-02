#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
s32 Push_work();
void pls04_ers();

void free_set_00275F70(void *arg0, s8 arg1);
void pls04_set(void *arg0, s32 arg1);
void pls04_set(void *arg0, s32 arg1) {
    switch (arg1 & 0xFF) {
    case 0:
        free_set_00275F70(arg0, 7);
        break;
    default:
        break;
    }
}

static void pls04_move(u8 *self);
void free_set_00275F70(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls04_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

extern void *pls04_jmp_tbl__50[];
static void pls04_move(u8 *self)
{
    struct vec3 { f32 v[3]; };
    struct vec4 { f32 v[4]; };
    u8 *a2 = *(u8 **)(self + 0x18);
    u8 *a3 = *(u8 **)(a2 + 0x3B0);
    s32 a1 = *(s8 *)(self + 0x1);

    if (a1 != *(s8 *)(a2 + 0x1)) {
        Push_work(self, a1, a2, a3);
        return;
    }

    *(s8 *)(self + 0x24) = *(s8 *)(a2 + 0x24);
    *(s8 *)(self + 0x8B) = *(s8 *)(a2 + 0x8B) - 1;
    *(u32 *)(self + 0x28) = *(u32 *)(a2 + 0x28) | 0x40;

    *(struct vec4 *)((u8 *)self + 0x60) = *(struct vec4 *)((u8 *)a2 + 0x60);
    *(struct vec3 *)((u8 *)self + 0x48) = *(struct vec3 *)((u8 *)a2 + 0x48);

    if (*(u8 *)(a3 + 0x1A4) == 0) {
        s32 idx = *(s8 *)(self + 0x4);
        ((void (*)(void *))pls04_jmp_tbl__50[idx])(self);
    }
}

void pls04_int(PLW *wk);
void pls04_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 7);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->pos_y = temp_s0->ground_y;
    wk->pos_y_frac = 0;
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

void pls04_mov();
void pls04_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a0_2;
    s8 temp_a1;
    u16 temp_a0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    ef_char_move();
    wk->pos_x = temp_s0->pos_x;
    temp_a1 = temp_s0->routine_0;
    if ((temp_a1 == 1) && (temp_s0->routine_1 == 7) && (temp_s0->unk_020 == 2)) {
        if (temp_s0->frm_03 != 2) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
        }
    } else {
        if ((u8) temp_s0->unk_190[2] != 0) {
            wk->routine_0 += 1;
            wk->disp_on = 0;
            return;
        }
        if ((temp_a1 != 1) || (temp_s0->routine_1 != 0) || (temp_s0->routine_2 != 7) || ((temp_a0 = (u16) temp_s0->sp_id, (temp_a0 != 3)) && (temp_a0 != 4)) || ((temp_a0_2 = temp_s0->step, (temp_a0_2 != 2)) && (temp_a0_2 != 3))) {
            wk->routine_0 += 1;
            temp_v1 = temp_s0->cd->anim;
            ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 8);
        }
    }
}

void pls04_die();
void pls04_die(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
        pls04_ers();
        return;
    }
    ef_char_move();
}

void pls04_ers(PLW *wk) {
    Push_work();
}
