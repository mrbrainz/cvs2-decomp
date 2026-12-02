#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void efct2d_ers();
void efct2d_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct2d_move(PLW *wk);
void efct2d_set();
void efct2d_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct2d_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 0;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
}

typedef struct { f32 a, b, c, d; } V4f;
extern void (*efct2d_jmp_tbl__44[])();
static void efct2d_move(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->obj_prio = temp_v1->obj_prio;
    wk->sort_prio = temp_v1->sort_prio - 1;
    wk->disp_flags = temp_v1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if (special_req_ck() == 0) {
        efct2d_jmp_tbl__44[wk->routine_0](wk);
    }
}

static void efct2d_char_set(PLW *wk);
void efct2d_int(PLW *wk);
void efct2d_int(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s1->cd;
    efct2d_char_set(wk);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s1->disp_prio;
    wk->dir = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

struct batch_vec3 { f32 x, y, z; };
s32 fptosi(f32);
void efct2d_mov(void *arg0);
void efct2d_mov(void *arg0);
void efct2d_mov(void *arg0) {
    void *temp_s0;
    s32 r;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    if (M2C_FIELD(arg0, s8 *, 1) != M2C_FIELD(temp_s0, s8 *, 1)) {
        Push_work(arg0);
        return;
    }
    efct2d_char_set(arg0);
    *(struct batch_vec3 *)((u8 *)arg0 + 0x3C) = *(struct batch_vec3 *)((u8 *)temp_s0 + 0x3C);
    if (M2C_FIELD(temp_s0, s8 *, 0xA4) != 0) {
        r = fptosi(5.0f * M2C_FIELD(arg0, f32 *, 0x48));
        M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (M2C_FIELD(arg0, s16 *, 0x3E) - r);
    }
}

void efct2d_die(PLW *wk) {
    wk->routine_0 += 1;
    efct2d_ers(wk);
}

void efct2d_ers(PLW *wk) {
    Push_work();
}

static void efct2d_char_set(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a3;
    u8 *temp_a1;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->cd->anim;
    temp_a1 = &temp_a3[*(s32 *)(temp_a3 + 0xC)];
    if (temp_a2->frame->eff_no != 0) {
        wk->disp_on = 1;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->eff_no);
        return;
    }
    wk->disp_on = 0;
    wk->unk_022 = 0;
}
