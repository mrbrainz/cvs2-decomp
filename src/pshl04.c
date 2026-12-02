#include "common.h"
#include "plw.h"
#include "m2c.h"
void type00_mov_0029D0F0(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_move_jmp_tbl__52_00394460[])();
void type00_move_0029CFE0();
void pshl04_die();
s32 Push_hitck();
void pshl04_ers();

static void pshl04_move();
s32 pshl04_set();
s32 pshl04_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl04_move;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->is_square = 0;
        temp_v0->owner = arg0;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl04_move_jmp_tbl__44[2])();
static void pshl04_move();
static void pshl04_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl04_move_jmp_tbl__44[wk->unk_020]();
}

void type00_move_0029CFE0(PLW *wk) {
    type00_move_jmp_tbl__52_00394460[wk->routine_0]();
}

void type00_int_0029D000(PLW *wk);
void type00_int_0029D000(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], (s32) wk->strength);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0;
    wk->unk_0A8[0] = 0;
    wk->unk_0A8[3] = 0;
    wk->unk_0A8[2] = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type00_mov_0029D0F0(wk);
}

void type00_mov_0029D0F0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if ((temp_s0->routine_0 != ROUTINE_0_MOVE) || (temp_s0->routine_1 != 0) || (temp_s0->routine_2 != 7)) {
        wk->disp_on = 0;
        wk->routine_0 += 1;
        wk->work_status = WORK_STATUS_HIT;
        return;
    }
    if (temp_s0->frm_02 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        wk->work_status = WORK_STATUS_HIT;
        return;
    }
    if (temp_s0->dir == 0) {
        wk->pos_x = temp_s0->pos_x - (s32)(75.0f * temp_s0->scale_x);
    } else {
        wk->pos_x = temp_s0->pos_x + (s32)(75.0f * temp_s0->scale_x);
    }
    wk->pos_y = temp_s0->pos_y + (s32)(71.0f * temp_s0->scale_y);
}

void pshl04_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pshl04_ers(PLW *wk) {
    Push_hitck();
}
