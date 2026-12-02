#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void pls0a_die();
s32 Push_work();
void pls0a_ers();

static void pls0a_move(void *arg0);
s32 pls0a_set();
s32 pls0a_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls0a_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
    return (s32) temp_v0;
}

extern void (*pls0a_jmp_tbl__44[])();
static void pls0a_move(void *arg0) {
    s8 temp_a1;
    void *temp_a2;
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x18);
    temp_a1 = M2C_FIELD(arg0, s8 *, 1);
    temp_a2 = M2C_FIELD(temp_v1, void **, 0x3B0);
    if (temp_a1 != M2C_FIELD(temp_v1, s8 *, 1)) {
        Push_work(arg0, temp_a1, temp_a2);
        return;
    }
    if (M2C_FIELD(temp_a2, u8 *, 0x1A4) == 0) {
        pls0a_jmp_tbl__44[M2C_FIELD(arg0, s8 *, 0x20)](arg0, temp_a1, temp_a2);
    }
}

extern void (*pls0a_jmp_tbl__53[])();
void type00_move_00277450(PLW *wk);
void type00_move_00277450(PLW *wk) {
    struct { s8 p[0x4c]; s64 v; } *fa_wk_4C;
    struct { s8 p[0x60]; s64 v; } *fa_wk_60;
    struct { s8 p[0x68]; s64 v; } *fa_wk_68;
    PLW *temp_a1;

    fa_wk_68 = (void *)wk;
    fa_wk_60 = (void *)wk;
    fa_wk_4C = (void *)wk;
    temp_a1 = wk->owner;
    wk->obj_prio = temp_a1->obj_prio;
    wk->sort_prio = temp_a1->sort_prio - 1;
    wk->disp_flags = temp_a1->disp_flags;
    { struct vec4 { f32 x,y,z,w; }; *(struct vec4 *)((u8 *)wk + 0x60) = *(struct vec4 *)((u8 *)temp_a1 + 0x60); }
    { struct vec3 { f32 x,y,z; }; *(struct vec3 *)((u8 *)wk + 0x48) = *(struct vec3 *)((u8 *)temp_a1 + 0x48); }
    pls0a_jmp_tbl__53[wk->routine_0](wk, temp_a1);
}

void type00_mov_00277560();
void type00_int_002774D0(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x38);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = (s16) temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_on = 1;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type00_mov_00277560(wk, 1);
}

extern void (*type00_mov_tbl__63_003F0F68[2])();
void type00_mov_00277560();
void type00_mov_00277560(PLW *wk) {
    type00_mov_tbl__63_003F0F68[wk->routine_1]();
}

void ty00_m00_00277580(PLW *wk);
void ty00_m00_00277580(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    ef_char_move();
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    if (temp_s1->frm_02 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
        goto block_6;
    }
    if ((temp_s1->routine_0 != ROUTINE_0_MOVE) || (temp_s1->routine_1 != 0) || (temp_s1->routine_2 != 7)) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
block_6:;
    }
}

typedef struct {
    float x;
    float y;
    float z;
} Type01Position;
extern void (*pls0a_jmp_tbl__78[])();
void type01_move_00277630(PLW *wk);
void type01_move_00277630(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->obj_prio = temp_a1->obj_prio;
    wk->sort_prio = temp_a1->sort_prio + 1;
    *(Type01Position *)((char *)wk + 0x48) =
        *(Type01Position *)((char *)temp_a1 + 0x48);
    pls0a_jmp_tbl__78[wk->routine_0](wk, temp_a1);
}

void type01_mov_002777F0();
s32 fptosi(f32);
void type01_int_00277680(PLW *wk);
void type01_int_00277680(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
    wk->disp_flags = 0x20;
    wk->alpha = 1.0f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir == 0) {
        wk->pos_x = wk->pos_x + fptosi(25.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(25.0f * wk->scale_x);
    }
    wk->pos_y = wk->pos_y + fptosi(92.0f * wk->scale_y);
    wk->vel_x = 0x30000;
    wk->acc_x = 0;
    wk->vel_y = 0;
    wk->acc_y = -0x2000;
    if (wk->dir != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->disp_on = 1;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->timer = 0x1E;
    type01_mov_002777F0(wk);
}

extern void (*type01_mov_tbl__93[2])();
void type01_mov_002777F0(PLW *wk) {
    type01_mov_tbl__93[wk->routine_1]();
}

void ty01_m00_00277810();
void ty01_m00_00277810(PLW *wk) {
    s16 temp_a0;

    pl_rate_add();
    wk->alpha = (f32) (wk->alpha - 0.033333335f);
    temp_a0 = wk->timer;
    wk->timer = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

extern void (*pls0a_jmp_tbl__104[])();
void type02_move(PLW *wk);
void type02_move(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->obj_prio = temp_a1->obj_prio;
    wk->sort_prio = temp_a1->sort_prio + 1;
    *(Type01Position *)((char *)wk + 0x48) =
        *(Type01Position *)((char *)temp_a1 + 0x48);
    pls0a_jmp_tbl__104[wk->routine_0](wk, temp_a1);
}

void type02_mov();
void type02_int(PLW *wk);
void type02_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    wk->disp_flags = 0x20;
    wk->alpha = 1.0f;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->vel_x = 0x30000;
    wk->acc_x = -0x3000;
    if ((u8) wk->unk_021 != 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->disp_on = 1;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->timer = 0x10;
    type02_mov(wk);
}

void type02_mov(PLW *wk) {
    s16 temp_a0;

    pl_rate_add();
    wk->alpha = (f32) (wk->alpha - 0.0625f);
    temp_a0 = wk->timer;
    wk->timer = (s16) (temp_a0 - 1);
    if (temp_a0 == 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

void pls0a_die(PLW *wk) {
    wk->disp_on = 0;
    wk->routine_0 += 1;
}

void pls0a_ers(PLW *wk) {
    Push_work();
}
