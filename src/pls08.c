#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_mov_tbl__63_00392D80[])();
void type00_mov_00276F10();
void pls08_die();
s32 Push_work();
void pls08_ers();

static void pls08_move(PLW *wk);
void pls08_set();
void pls08_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls08_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
}

extern void (*pls08_jmp_tbl__44[2])();
static void pls08_move(PLW *wk) {
    s8 temp_a1;
    void *temp_a2;
    void *temp_a3;

    temp_a2 = M2C_FIELD(wk, void **, 0x18);
    temp_a1 = wk->char_id;
    temp_a3 = M2C_FIELD(temp_a2, void **, 0x3B0);
    if (temp_a1 != M2C_FIELD(temp_a2, s8 *, 1)) {
        Push_work(wk);
        return;
    }
    wk->disp_flags = (s32) M2C_FIELD(temp_a2, s32 *, 0x28);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    if (M2C_FIELD(temp_a3, u8 *, 0x1A4) == 0) {
        pls08_jmp_tbl__44[wk->unk_020](wk);
    }
}

extern void (*pls08_jmp_tbl__53[])();
void type00_move_00276E40();
void type00_move_00276E40(PLW *wk) {
    pls08_jmp_tbl__53[wk->routine_0]();
}

M2C_UNK ef_char_set(PLW *, u8 *, M2C_UNK);
void type00_int_00276E60(PLW *wk);
void type00_int_00276E60(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 5);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->obj_prio = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
}

void type00_mov_00276F10(PLW *wk) {
    type00_mov_tbl__63_00392D80[wk->routine_1]();
}

s32 fptosi(f32);
void ty00_m00_00276F30(PLW *wk);
void ty00_m00_00276F30(PLW *wk) {
    PLW *temp_s1;
    s32 temp_v0;
    s32 var_v1;

    temp_s1 = wk->owner->opp;
    ef_char_move();
    if (wk->frm_03 != 0) {
        wk->frm_03 = 0;
        wk->routine_1 += 1;
        temp_v0 = temp_s1->pos_x - wk->pos_x;
        var_v1 = temp_v0 >> 5;
        if (temp_v0 < 0) {
            var_v1 = (s32) (temp_v0 + 0x1F) >> 5;
        }
        wk->vel_x = var_v1 * 0x6000;
        wk->acc_x = 0;
        wk->vel_y = 0x60000;
        wk->acc_y = -0x3000;
        if (wk->dir == 0) {
            wk->pos_x = wk->pos_x - fptosi(35.0f * wk->scale_x);
        } else {
            wk->pos_x = wk->pos_x + fptosi(35.0f * wk->scale_x);
        }
        wk->pos_y = wk->pos_y + fptosi(127.0f * wk->scale_y);
    }
}

void ty00_m01_00277030();
void ty00_m01_00277030(PLW *wk) {
    PLW *temp_s1;
    s16 temp_a0;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    pl_rate_add();
    temp_a0 = temp_s1->ground_y;
    if (wk->pos_y < temp_a0) {
        wk->pos_y = temp_a0;
        wk->pos_y_frac = 0;
        wk->routine_1 += 1;
        temp_v1 = temp_s1->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 6);
        wk->timer = 0x3C;
    }
}

void ty00_m02_002770B0();
void ty00_m02_002770B0(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_a0;

    fa_wk_1C = (void *)wk;
    ef_char_move();
    temp_a0 = fa_wk_1C->v;
    fa_wk_1C->v = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->routine_1 += 1;
        fa_wk_1C->v = 0x1E;
    }
}

void ty00_m03_00277100();
void ty00_m03_00277100(PLW *wk) {
    s16 temp_a1;

    wk->disp_flags = (s32) (wk->disp_flags | 0x20);
    wk->alpha = (f32) (wk->alpha - 0.033333335f);
    temp_a1 = wk->timer;
    wk->timer = (s16) (temp_a1 - 1);
    if (temp_a1 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

extern void (*pls08_jmp_tbl__99[])();
void type01_move();
void type01_move(PLW *wk) {
    pls08_jmp_tbl__99[wk->routine_0]();
}

void type01_mov();
typedef struct { f32 x, y, z; } Vec3;void type01_mov();
void type01_int(PLW *wk);
void type01_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    *(Vec3 *)((u8 *)wk + 0x3C) = *(Vec3 *)((u8 *)temp_s0 + 0x3C);
    wk->pos_y += (s16)(144.0f * wk->scale_y);
    wk->vel_y = -0x10000;
    wk->acc_y = 0;
    wk->obj_prio = 0;
    *(u8 *)((u8 *)wk + 0x26) = 4;
    *(u8 *)((u8 *)wk + 0x27) = 5;
    type01_mov(wk);
}

extern void (*type01_mov_tbl__109[2])();
void type01_mov(PLW *wk) {
    type01_mov_tbl__109[wk->routine_1]();
}

void ty01_m00();
void ty01_m00(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    ef_char_move();
    pl_rate_add_y(wk);
    if (temp_s0->frm_03 != 0) {
        wk->routine_1 += 1;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
    }
}

void ty01_m01();
void ty01_m01(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_0 += 1;
    }
}

void pls08_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pls08_ers(PLW *wk) {
    Push_work();
}
