#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
void efct_ers_001806E0();
void efct_die_001806D0();

static void efct_move_001804D0(PLW *arg0);
void efct0e_set();
void efct0e_set(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v0;

    temp_s0 = wk->owner;
    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct_move_001804D0;
        temp_v0->owner = temp_s0;
        temp_v0->char_id = (s8) temp_s0->char_id;
        temp_v0->pl_slot = (s8) temp_s0->slot;
        temp_v0->is_square = 0;
        temp_v0->link = wk;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
}

extern void (*efct_jmp_tbl__44[])();
static void efct_move_001804D0(PLW *arg0) {
    PLW *temp_v1;

    temp_v1 = arg0->link;
    arg0->obj_prio = (s8) temp_v1->obj_prio;
    arg0->sort_prio = (s8) (temp_v1->sort_prio - 1);
    arg0->disp_flags = (s32) temp_v1->disp_flags;
    *(V4f *)((u8 *)arg0 + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if (special_req_ck() == 0) {
        efct_jmp_tbl__44[arg0->routine_0](arg0);
    }
}

static void efct_char_set_001806F0(PLW *wk);
void efct_int_00180580(PLW *wk);
void efct_int_00180580(PLW *wk) {
    PLW *temp_s0;
    PLW *hp_owner = wk->owner;

    temp_s0 = wk->link;
    wk->routine_0 += 1;
    wk->cd = hp_owner->cd;
    wk->unk_022 = 0;
    efct_char_set_001806F0(wk);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void efct_mov_00180620(PLW *arg0);
void efct_mov_00180620(PLW *arg0) {
    PLW *temp_s0;

    temp_s0 = arg0->link;
    if (temp_s0 == 0) {
        Push_work();
        return;
    }
    if (temp_s0->routine_0 > 1) {
        Push_work();
        return;
    }
    if (arg0->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    efct_char_set_001806F0(arg0);
    arg0->dir = (s8) temp_s0->dir;
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_s0 + 0x3C); }
}

void efct_die_001806D0(PLW *wk) {
    wk->routine_0 += 1;
    efct_ers_001806E0(wk);
}

void efct_ers_001806E0(PLW *wk) {
    Push_work();
}

static void efct_char_set_001806F0(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a1;
    u8 *temp_a3;
    u8 temp_v1;

    temp_a2 = wk->link;
    temp_a3 = wk->owner->cd->anim;
    temp_a1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 0xC)];
    temp_v1 = temp_a2->frame->eff_no;
    if (temp_v1 != 0) {
        wk->disp_on = 1;
        if (wk->unk_022 == (temp_v1 = temp_a2->frame->eff_no)) {
            ef_char_move();
            return;
        }
        wk->unk_022 = (s8) temp_v1;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->eff_no);
        return;
    }
    wk->disp_on = 0;
    wk->unk_022 = 0;
}
