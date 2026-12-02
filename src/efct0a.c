#include "common.h"
#include "plw.h"
#include "m2c.h"
static void efct0a_char_set(PLW *wk);
void efct0a_ers();
void efct0a_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct0a_move(void *a0);
s32 efct0a_set();
s32 efct0a_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct0a_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 0;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
    return (s32) temp_v0;
}

extern s32 special_req_ck(void *obj);
extern void (*efct0a_jmp_tbl__44[])(void *obj);
static void efct0a_move(void *a0) {
    struct pos3 { f32 x, y, z; };
    u8 *obj = (u8 *)a0;
    u8 *src = *(u8 **)(obj + 0x18);
    s32 type;

    *(s8 *)(obj + 0x24) = *(s8 *)(src + 0x24);
    *(s8 *)(obj + 0x8B) = *(s8 *)(src + 0x8B) - 1;

    *(struct pos3 *)((u8 *)obj + 0x48) = *(struct pos3 *)((u8 *)src + 0x48);

    if (special_req_ck(obj) == 0) {
        type = *(s8 *)(obj + 0x4);
        efct0a_jmp_tbl__44[type](obj);
    }
}

void efct0a_int(PLW *wk);
void efct0a_int(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct0a_char_set(wk);
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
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

void efct0a_mov(PLW *wk);
void efct0a_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    efct0a_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct0a_die(PLW *wk) {
    wk->routine_0 += 1;
    efct0a_ers(wk);
}

void efct0a_ers(PLW *wk) {
    Push_work();
}

static void efct0a_char_set(PLW *wk) {
    PLW *temp_a3;
    u8 temp_v1;
    s8 temp_a2_2;
    u8 *temp_a1;
    u8 *temp_a2;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->eff_no != 0) {
        wk->disp_on = 1;
        temp_a2_2 = wk->unk_022;
        temp_v1 = temp_a3->frame->eff_no;
        if (temp_a2_2 == temp_v1) {
            if (temp_a3->hitstop2 == 0) {
                ef_char_move(wk);
            }
        } else {
            wk->unk_022 = temp_a3->frame->eff_no;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->eff_no);
        }
    } else {
        wk->disp_on = 0;
        wk->unk_022 = 0;
    }
    if (wk->frm_03 == 0) {
        wk->disp_flags = 0x400;
        wk->color_r_bits = 0x3F19999A;
        wk->color_g_bits = 0x3E99999A;
        wk->color_b_bits = 0x3F19999A;
        return;
    }
    wk->disp_flags = 0;
    wk->color_r_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_b_bits = 0x3F800000;
}
