#include "common.h"
#include "plw.h"
#include "m2c.h"
static void efct07_char_set(PLW *wk);
void efct07_ers();
void efct07_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct07_move(void *arg0);
s32 efct07_set();
s32 efct07_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct07_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 0;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->unk_021 = (s8) M2C_FIELD(arg0, s8 *, 0x548);
    }
    return (s32) temp_v0;
}

extern s32 special_req_ck(void *obj);
extern void (*efct07_jmp_tbl__44[])(void *obj);
static void efct07_move(void *arg0)
{
    struct vec3 { f32 v[3]; };
    struct vec4 { f32 v[4]; };
    u8 *self = (u8 *)arg0;
    u8 *src = *(u8 **)(self + 0x18);

    *(s8 *)(self + 0x24) = *(s8 *)(src + 0x24);
    *(s8 *)(self + 0x8B) = *(s8 *)(src + 0x8B) - 1;
    *(s32 *)(self + 0x28) = *(s32 *)(src + 0x28);

    *(struct vec4 *)((u8 *)self + 0x60) = *(struct vec4 *)((u8 *)src + 0x60);
    *(struct vec3 *)((u8 *)self + 0x48) = *(struct vec3 *)((u8 *)src + 0x48);

    if (special_req_ck(arg0) == 0) {
        efct07_jmp_tbl__44[*(s8 *)(self + 0x4)](arg0);
    }

    if (*(s8 *)(self + 0xB0) != 0) {
        *(f32 *)(self + 0x48) *= 2.0f;
        *(f32 *)(self + 0x4C) *= 2.0f;
    }
}

void efct07_int(PLW *wk);
void efct07_int(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct07_char_set(wk);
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

void efct07_mov(PLW *wk);
void efct07_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    efct07_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct07_die(PLW *wk) {
    wk->routine_0 += 1;
    efct07_ers(wk);
}

void efct07_ers(PLW *wk) {
    Push_work();
}

static void efct07_char_set(PLW *wk) {
    PLW *temp_a3;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 temp_v1;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->eff_no != 0) {
        wk->disp_on = 1;
        if (wk->unk_022 == (temp_v1 = temp_a3->frame->eff_no)) {
            if (temp_a3->hitstop2 == 0) {
                ef_char_move();
            }
        } else {
            wk->unk_022 = (s8) temp_v1;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->eff_no);
        }
    } else {
        wk->disp_on = 0;
        wk->unk_022 = 0;
    }
}
