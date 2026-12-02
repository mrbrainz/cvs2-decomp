#include "common.h"
#include "plw.h"
#include "m2c.h"
static void efct23_char_set(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
void efct23_ers();
void efct23_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct23_move(void *a0);
s32 efct23_set();
s32 efct23_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->move = (void (*)(PLW *))efct23_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 0;
    }
    return (s32) temp_v0;
}

extern s32 special_req_ck(void *obj);
extern void *efct23_jmp_tbl__44[];
static void efct23_move(void *a0)
{
    struct vec3 { f32 v[3]; };
    struct vec4 { f32 v[4]; };
    u8 *self = (u8 *)a0;
    u8 *src = *(u8 **)(self + 0x18);

    *(s8 *)(self + 0x24) = *(s8 *)(src + 0x24);
    *(s8 *)(self + 0x8B) = (s8)(*(s8 *)(src + 0x8B) - 1);
    *(u32 *)(self + 0x28) = *(u32 *)(src + 0x28);

    *(struct vec4 *)((u8 *)self + 0x60) = *(struct vec4 *)((u8 *)src + 0x60);
    *(struct vec3 *)((u8 *)self + 0x48) = *(struct vec3 *)((u8 *)src + 0x48);

    if (special_req_ck(a0) == 0) {
        s32 idx = *(s8 *)(self + 0x4);
        ((void (*)(void *))efct23_jmp_tbl__44[idx])(a0);
    }

    if (*(s8 *)(self + 0x22) >= 7) {
        *(s8 *)(self + 0x24) = 2;
    }
}

void efct23_int(PLW *wk);
void efct23_int(PLW *wk) {
    PLW *temp_s0;
    s8 var_a3;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct23_char_set(wk);
    var_a3 = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    if (wk->unk_022 >= 7) {
        var_a3 = 5;
    }
    wk->blend_dst = var_a3;
}

void efct23_mov(PLW *wk);
void efct23_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    efct23_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct23_die(PLW *wk) {
    wk->routine_0 += 1;
    efct23_ers(wk);
}

void efct23_ers(PLW *wk) {
    Push_work();
}

static void efct23_char_set(PLW *wk) {
    PLW *temp_a3;
    s8 var_v1;
    u8 *temp_a1;
    u8 *temp_a2;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->eff_no != 0) {
        wk->disp_on = 1;
        if (wk->unk_022 == temp_a3->frame->eff_no) {
            if (temp_a3->hitstop2 == 0) {
                ef_char_move();
            }
        } else {
            wk->unk_022 = (s8) temp_a3->frame->eff_no;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->eff_no);
            if (wk->unk_022 >= 7) {
                var_v1 = 5;
            } else {
                var_v1 = 1;
            }
            *((s8 *) wk + 0x27) = var_v1;
        }
    } else {
        wk->disp_on = 0;
        wk->unk_022 = 0;
    }
}
