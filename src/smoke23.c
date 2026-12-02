#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void smoke23_move(PLW *wk);
void efct23_smoke_set();
void efct23_smoke_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->work_status = 1;
        temp_v0->move = (void (*)(PLW *))smoke23_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 0;
    }
}

extern void (*smoke23_jmp_tbl__105[])(PLW *);
static void smoke23_move(PLW *wk) {
    struct vec3 { f32 v[3]; };
    struct vec4 { f32 v[4]; };
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->obj_prio = temp_v1->obj_prio;
    wk->sort_prio = temp_v1->sort_prio - 1;
    *(u32 *)((u8 *)wk + 0x28) = *(u32 *)((u8 *)temp_v1 + 0x28);

    *(struct vec4 *)((u8 *)wk + 0x60) = *(struct vec4 *)((u8 *)temp_v1 + 0x60);
    *(struct vec3 *)((u8 *)wk + 0x48) = *(struct vec3 *)((u8 *)temp_v1 + 0x48);

    if (special_req_ck() == 0) {
        smoke23_jmp_tbl__105[wk->routine_0](wk);
    }
}

void smoke23_int(PLW *wk);
void smoke23_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->disp_on = 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 5);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = 4;
    wk->blend_dst = 1;
}

void smoke23_mov(PLW *wk);
void smoke23_mov(PLW *wk) {
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Smoke23Vec3;

    PLW *temp_s0;
    s8 temp_a1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work(wk);
        return;
    }
    wk->dir = temp_s0->dir;
    *(Smoke23Vec3 *)((u8 *)wk + 0x3C) =
        *(Smoke23Vec3 *)((u8 *)temp_s0 + 0x3C);
    ef_char_move(wk);
    temp_a1 = wk->routine_1;
    if (temp_a1 == 0) {
        if ((temp_s0->frame->eff_no != 4) && ((s8) wk->frm_flags < 0)) {
            wk->routine_1 = temp_a1 + 1;
            temp_v1 = temp_s0->cd->anim;
            ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 6);
        }
    } else if ((s8) wk->frm_flags < 0) {
        Push_work(wk);
    }
}
