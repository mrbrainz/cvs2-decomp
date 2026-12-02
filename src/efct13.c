#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void efct13_die();
s32 Push_work();
void efct13_ers();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct13_main(PLW *wk);
s32 efct13_set();
s32 efct13_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct13_main;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 0;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->unk_023 = (s8) M2C_FIELD(arg0, s8 *, 0x548);
    }
    return (s32) temp_v0;
}

typedef struct { f32 a, b, c, d; } V4f;
extern void (*efct13_jmp_tbl__44[])();
static void efct13_main(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->obj_prio = temp_v1->obj_prio;
    wk->sort_prio = temp_v1->sort_prio - 1;
    wk->disp_flags = temp_v1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if (special_req_ck() == 0) {
        efct13_jmp_tbl__44[wk->routine_0](wk);
    }
}

void efct13_int(PLW *wk);
void efct13_int(PLW *wk) {
    PLW *temp_t1;
    u8 *temp_t2;

    temp_t1 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 0;
    wk->cd = temp_t1->cd;
    wk->unk_022 = 0;
    temp_t2 = temp_t1->cd->anim;
    M2C_FIELD(wk, u8 **, 0xC0) = &temp_t2[M2C_FIELD(temp_t2, s32 *, 0xC)];
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_t1->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_t1->disp_prio;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

extern void (*efct13_mov_jp__56[2])();
void efct13_mov();
void efct13_mov(PLW *wk) {
    if (wk->char_id != wk->owner->char_id) {
        Push_work();
        return;
    }
    efct13_mov_jp__56[wk->unk_020]();
}

extern M2C_UNK ef_char_set(PLW *, u8 *, M2C_UNK);
void type_0000_001815E0(PLW *wk);
void type_0000_001815E0(PLW *wk) {
    struct copyvec { f32 v[3]; };
    PLW *temp_s0;
    s8 temp_a0;
    u8 **slot;

    temp_s0 = wk->owner;
    temp_a0 = wk->routine_1;
    slot = (u8 **)((u8 *)wk + 0xC0);
    switch (temp_a0) {
    case 0:
        wk->routine_1 = temp_a0 + 1;
        wk->unk_022 = 0;
        /* fallthrough */
    case 1:
        if (temp_s0->frame->eff_no != 0) {
            wk->disp_on = 1;
            if (wk->unk_022 != temp_s0->frame->eff_no) {
                wk->unk_022 = temp_s0->frame->eff_no;
                ef_char_set(wk, *slot, (s32)temp_s0->frame->eff_no);
            }
            wk->dir = temp_s0->dir;
            *(struct copyvec *)((u8 *)wk + 0x3C) = *(struct copyvec *)((u8 *)temp_s0 + 0x3C);
            break;
        } else {
            wk->disp_on = 0;
            wk->unk_022 = 0;
            break;
        }
    }
}

void efct13_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void efct13_ers(PLW *wk) {
    Push_work();
}
