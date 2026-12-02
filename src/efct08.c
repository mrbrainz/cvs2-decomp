#include "common.h"
#include "plw.h"
#include "m2c.h"
void nail_char_set(PLW *wk, PLW *pl);
static void mask_char_set(PLW *wk, PLW *pl);
void efct08_mask_mov(PLW *wk);
void efct08_nail_mov(PLW *wk);
static void efct08_char_set(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
void efct08_ers();
void efct08_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct08_move(PLW *wk);
void efct08_set();
void efct08_set(PLW *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct08_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
}

typedef struct { f32 a, b, c, d; } V4f;
extern void (*efct08_jmp_tbl__44[])();
static void efct08_move(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->obj_prio = temp_v1->obj_prio;
    wk->sort_prio = temp_v1->sort_prio - 1;
    wk->disp_flags = temp_v1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if (special_req_ck() == 0) {
        efct08_jmp_tbl__44[wk->routine_0](wk);
    }
}

void efct08_int(PLW *wk);
void efct08_int(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct08_char_set(wk);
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

void efct08_mov(PLW *wk);
void efct08_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    efct08_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct08_die(PLW *wk) {
    wk->routine_0 += 1;
    efct08_ers(wk);
}

void efct08_ers(PLW *wk) {
    Push_work();
}

static void efct08_char_set(PLW *wk) {
    PLW *temp_a3;
    s8 temp_v1;
    s8 temp_a2_2;
    u8 *temp_a1;
    u8 *temp_a2;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->unk_03 != 0) {
        wk->disp_on = 1;
        temp_a2_2 = wk->unk_022;
        temp_v1 = temp_a3->frame->unk_03;
        if (temp_a2_2 == temp_v1) {
            if (temp_a3->hitstop2 == 0) {
                ef_char_move(wk);
            }
        } else {
            wk->unk_022 = temp_a3->frame->unk_03;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->unk_03);
        }
    } else {
        wk->disp_on = 0;
        wk->unk_022 = 0;
    }
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct08_mask_move(void *arg0);
s32 efct08_mask_set();
s32 efct08_mask_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct08_mask_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 0;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
    return (s32) temp_v0;
}

static void mask_move(PLW *wk);
void mask_set();
void mask_set(PLW *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))mask_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
}

extern void (*efct08_mask_jmp_tbl__95[])(void *);
static void efct08_mask_move(void *arg0) {
    struct vec3 { f32 v[3]; };
    struct vec4 { f32 v[4]; };
    char *dst = (char *)arg0;
    char *src = *(char **)((char *)arg0 + 0x18);

    dst[0x24] = src[0x24];
    dst[0x8B] = (char)(src[0x8B] - 1);
    *(int *)(dst + 0x28) = *(int *)(src + 0x28);

    *(struct vec4 *)((u8 *)dst + 0x60) = *(struct vec4 *)((u8 *)src + 0x60);
    *(struct vec3 *)((u8 *)dst + 0x48) = *(struct vec3 *)((u8 *)src + 0x48);

    *(unsigned short *)(dst + 0xAC) = *(unsigned short *)(src + 0xAC);

    efct08_mask_jmp_tbl__95[dst[4]](arg0);
}

void efct08_mask_int(PLW *wk);
void efct08_mask_int(PLW *wk) {
    PLW *temp_t2;

    temp_t2 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_t2->cd;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_t2->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_t2->disp_prio;
    wk->dir = temp_t2->dir;
    wk->timer = 0xB4;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->unk_022 = 0x10;
    efct08_mask_mov(wk);
}

static void mask_remove_ck();
void efct08_mask_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v0;
    u8 *base;
    u8 *p3;

    temp_s0 = wk->owner;
    wk->disp_on = 0;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    if (temp_s0->unk_3C0[1] != 0) {
        base = (u8 *)temp_s0 + 0x3C0;
        p3 = base + 3;
        if (base[3] != 0) {
            *p3 = 0;
            temp_v0 = wk->unk_022;
            if (temp_v0 == 0) {
                mask_remove_ck(wk);
            } else {
                wk->unk_022 = temp_v0 - 1;
            }
        }
        wk->disp_on = temp_s0->disp_on;
        wk->color_r = temp_s0->color_r;
        wk->color_g = temp_s0->color_g;
        wk->color_b = temp_s0->color_b;
    }
    mask_char_set(wk, temp_s0);
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->pos_x += temp_s0->shake_x;
}

extern void (*mask_jmp_tbl__133[])();
extern void (*mask_mov_jmp__150[2])();
extern void (*efct08_nail_jmp_tbl__207[])(void *);
extern void (*nail_jmp_tbl__247[])(PLW *);
extern void (*nail_mov_jmp__264[2])();
static void mask_char_set(PLW *wk, PLW *pl) {
    PL_FRAME *fr;
    u8 *hit;
    u8 *anim;
    struct { u16 a; u16 b; } *tbl;
    u16 hi;
    u16 idx;

    fr = pl->frame;
    hi = fr->eff_no << 8;
    idx = (s16)hi + fr->unk_13;
    hit = wk->cd->hit;
    anim = pl->cd->anim;
    tbl = (void *)(hit + *(s32 *)(hit + *(s32 *)(hit + 0x20) + 4));
    idx = tbl[idx].b;
    ef_char_set(wk, anim + *(s32 *)(anim + *(s32 *)(anim + 0x10) + 4), idx);
}

static void mask_remove_ck(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (!(Rnd() & 3)) {
        wk->unk_022 = 0x10;
        CpSnd_pl_vo_Req(temp_s0, 2);
        mask_set(temp_s0);
    }
}

static void mask_move(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->obj_prio = temp_v1->obj_prio;
    wk->sort_prio = temp_v1->sort_prio - 1;
    wk->disp_flags = temp_v1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if (special_req_ck() == 0) {
        mask_jmp_tbl__133[wk->routine_0](wk);
    }
}

void mask_mov();
static void mask_char_set2();
static void mask_char_set2();
s32 fptosi(f32);
void mask_int(PLW *wk);
void mask_int(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    temp_s0->unk_3C0[1] = 0;
    wk->cd = temp_s0->cd;
    mask_char_set2(wk, 0);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x + fptosi(10.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(10.0f * wk->scale_x);
    }
    wk->pos_y = wk->pos_y + fptosi(85.0f * wk->scale_y);
    wk->vel_x = 0x10000;
    wk->acc_x = 0;
    wk->vel_y = 0x40000;
    wk->acc_y = -0x2000;
    if (temp_s0->pos_x > 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    mask_mov(wk, 0x20, 0x10, 0xB4);
}

void mask_mov(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    mask_mov_jmp__150[wk->routine_1]();
    wk->disp_on = temp_s0->disp_on;
    if ((u8) temp_s0->unk_189[1] == 5) {
        wk->disp_on = 0;
    }
}

void mask_mv0();
void mask_mv0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    pl_rate_add();
    if (temp_s0->ground_y > wk->pos_y) {
        wk->routine_1 += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        mask_char_set2(wk, 1);
    }
    ef_char_move(wk);
}

void mask_mv1(PLW *wk);
void mask_mv1(PLW *wk) {
    PLW *temp_a0;
    int var_v0;
    s8 temp_v1;

    temp_a0 = wk->owner;
    if ((temp_a0->crouch == 0) && (temp_a0->air_flag == AIR_GROUND) && (temp_a0->routine_0 == ROUTINE_0_MOVE) && (temp_a0->routine_1 == 0) && ((temp_v1 = temp_a0->routine_2, (temp_v1 == 0)) || (temp_v1 == 2))) {
        var_v0 = temp_a0->pos_x - wk->pos_x;
        var_v0 = var_v0 < 0 ? -var_v0 : var_v0;
        if (((s16) var_v0 + 0x18) < 0x30) {
            wk->routine_0 += 1;
            wk->routine_1 = 0;
            temp_a0->unk_3C0[1] = 1;
            CpSnd_cm_vo_Req(temp_a0, 0x37);
            efct08_die(wk);
            return;
        }
        goto block_10;
    }
block_10:
    ef_char_move(wk);
}

static void mask_char_set2(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    ef_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), arg1 & 0xFFFF);
}

static void efct08_nail_move(void *arg0);
s32 efct08_nail_set();
s32 efct08_nail_set(PLW *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct08_nail_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
    return (s32) temp_v0;
}

static void nail_move(PLW *wk);
void nail_set();
void nail_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))nail_move;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->pl_slot = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->is_square = 0;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
    }
}

typedef struct {
    f32 x, y, z, w;
} NailVec4;
typedef struct {
    f32 x, y, z;
} NailVec3;
static void efct08_nail_move(void *arg0)
{
    u8 *self = (u8 *)arg0;
    u8 *src = *(u8 **)(self + 0x18);

    *(s8 *)(self + 0x24) = *(s8 *)(src + 0x24);
    *(s8 *)(self + 0x8B) = (s8)(*(s8 *)(src + 0x8B) - 2);
    *(u32 *)(self + 0x28) = *(u32 *)(src + 0x28);

    *(NailVec4 *)(self + 0x60) = *(NailVec4 *)(src + 0x60);
    *(NailVec3 *)(self + 0x48) = *(NailVec3 *)(src + 0x48);

    *(u16 *)(self + 0xAC) = *(u16 *)(src + 0xAC);

    efct08_nail_jmp_tbl__207[*(s8 *)(self + 0x4)](arg0);
}

void efct08_nail_int(PLW *wk);
void efct08_nail_int(PLW *wk) {
    PLW *temp_t3;

    temp_t3 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_t3->cd;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_t3->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_t3->disp_prio;
    wk->dir = temp_t3->dir;
    wk->timer = 0xB4;
    wk->disp_on = 2;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    wk->unk_022 = 8;
    efct08_nail_mov(wk);
}

static void nail_remove_ck(PLW *wk);
void efct08_nail_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_v0;

    temp_s0 = wk->owner;
    wk->disp_on = 0;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    if (temp_s0->unk_3C0[0] != 0) {
        if (M2C_FIELD(temp_s0->unk_3C0, u8 *, 2) != 0) {
            M2C_FIELD(temp_s0->unk_3C0, u8 *, 2) = 0;
            temp_v0 = wk->unk_022;
            if (temp_v0 == 0) {
                nail_remove_ck(wk);
            } else {
                wk->unk_022 = temp_v0 - 1;
            }
        }
        wk->disp_on = temp_s0->disp_on;
        wk->color_r = temp_s0->color_r;
        wk->color_g = temp_s0->color_g;
        wk->color_b = temp_s0->color_b;
    }
    nail_char_set(wk, temp_s0);
    wk->dir = temp_s0->dir;
    wk->pos_x = temp_s0->pos_x + temp_s0->shake_x;
    wk->pos_y = temp_s0->pos_y;
}

void nail_char_set(PLW *wk, PLW *pl) {
    PL_FRAME *fr;
    u8 *hit;
    u8 *anim;
    struct { u16 a; u16 b; } *tbl;
    u16 hi;
    u16 idx;
    fr = pl->frame;
    hi = fr->eff_no << 8;
    idx = (s16)hi + fr->unk_13;
    hit = wk->cd->hit;
    tbl = (void *)(hit + *(s32 *)(pl->cd->hit + *(s32 *)(hit + 0x20) + 4));
    idx = tbl[idx].a;
    anim = pl->cd->anim;
    ef_char_set(wk, anim + *(s32 *)(anim + *(s32 *)(anim + 0x10)), idx);
}

static void nail_remove_ck(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    if (!(Rnd() & 3)) {
        wk->unk_022 = 8;
        CpSnd_pl_vo_Req(temp_s0, 2);
        CpSnd_pl_vo_Req(temp_s0, 0x2D);
        temp_s0->unk_196[0] = 0;
        nail_set(temp_s0);
        temp_a0 = temp_s0->cd->hit;
        temp_a1 = &temp_a0[M2C_FIELD(&temp_a0[M2C_FIELD(temp_a0, s32 *, 0x20)], s32 *, 0)];
        temp_s0->hurt_tbl[0] = (HITBOX *) &temp_a0[M2C_FIELD(temp_a1, s32 *, 0)];
        temp_s0->hurt_tbl[1] = (HITBOX *) &temp_s0->cd->hit[M2C_FIELD(temp_a1, s32 *, 4)];
        temp_s0->hurt_tbl[2] = (HITBOX *) &temp_s0->cd->hit[M2C_FIELD(temp_a1, s32 *, 8)];
        temp_s0->box_tbl3 = (HITBOX *) &temp_s0->cd->hit[M2C_FIELD(temp_a1, s32 *, 0xC)];
        temp_s0->atk_tbl = (ATKBOX *) &temp_s0->cd->hit[M2C_FIELD(temp_a1, s32 *, 0x10)];
    }
}

static void nail_move(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->obj_prio = temp_v1->obj_prio;
    wk->sort_prio = temp_v1->sort_prio - 2;
    wk->disp_flags = temp_v1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if (special_req_ck() == 0) {
        nail_jmp_tbl__247[wk->routine_0](wk);
    }
}

void nail_mov();
static void nail_char_set2();
static void nail_char_set2();
void nail_int(PLW *wk);
void nail_int(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    temp_s0->unk_3C0[0] = 0;
    temp_s0->unk_196[0] = 0;
    wk->cd = temp_s0->cd;
    nail_char_set2(wk, 2);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir != 0) {
        wk->pos_x = wk->pos_x + fptosi(10.0f * wk->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi(10.0f * wk->scale_x);
    }
    wk->pos_y = wk->pos_y + fptosi(85.0f * wk->scale_y);
    wk->vel_x = 0x10000;
    wk->acc_x = 0;
    wk->vel_y = 0x40000;
    wk->acc_y = -0x2000;
    if (temp_s0->pos_x > 0) {
        wk->vel_x = -wk->vel_x;
        wk->acc_x = -wk->acc_x;
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->timer = 0xB4;
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_INVSRCALPHA;
    nail_mov(wk, 0x20, 0x10, 0xB4);
}

void nail_mov(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->char_id != temp_s0->char_id) {
        Push_work();
        return;
    }
    nail_mov_jmp__264[wk->routine_1]();
    wk->disp_on = temp_s0->disp_on;
    if ((u8) temp_s0->unk_189[1] == 5) {
        wk->disp_on = 0;
    }
}

void nail_mv0();
void nail_mv0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    pl_rate_add();
    if (temp_s0->ground_y > wk->pos_y) {
        wk->routine_1 += 1;
        wk->pos_y = temp_s0->ground_y;
        wk->pos_y_frac = 0;
        nail_char_set2(wk, 3);
    }
    ef_char_move(wk);
}

void nail_mv1(PLW *wk);
void nail_mv1(PLW *wk) {
    PLW *temp_s0;
    s32 var_v0;
    s16 d;
    s8 temp_v1;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    if (temp_s0->crouch == 0) {
        if (temp_s0->air_flag == AIR_GROUND) {
            if ((temp_s0->routine_0 == ROUTINE_0_MOVE) && (temp_s0->routine_1 == 0) && ((temp_v1 = temp_s0->routine_2, (temp_v1 == 0)) || (temp_v1 == 2))) {
                var_v0 = temp_s0->pos_x - wk->pos_x;
                d = (var_v0 < 0) ? -var_v0 : var_v0;
                if (d + 0x18 < 0x30) {
                    wk->routine_0 += 1;
                    wk->routine_1 = 0;
                    temp_s0->unk_3C0[0] = 1;
                    temp_s0->unk_196[0] = 1;
                    CpSnd_pl_vo_Req(temp_s0, 0xF);
                    CpSnd_pl_vo_Req(temp_s0, 0x2D);
                    efct08_die(wk);
                    temp_a0 = temp_s0->cd->hit;
                    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
                    temp_s0->hurt_tbl[0] = (HITBOX *) &temp_a0[M2C_FIELD(temp_a1, s32 *, 0)];
                    temp_s0->hurt_tbl[1] = (HITBOX *) &temp_s0->cd->hit[M2C_FIELD(temp_a1, s32 *, 4)];
                    temp_s0->hurt_tbl[2] = (HITBOX *) &temp_s0->cd->hit[M2C_FIELD(temp_a1, s32 *, 8)];
                    temp_s0->box_tbl3 = (HITBOX *) &temp_s0->cd->hit[M2C_FIELD(temp_a1, s32 *, 0xC)];
                    temp_s0->atk_tbl = (ATKBOX *) &temp_s0->cd->hit[M2C_FIELD(temp_a1, s32 *, 0x10)];
                    return;
                }
            }
        }
    }
    ef_char_move(wk);
}

static void nail_char_set2(PLW *arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = arg0->owner->cd->anim;
    ef_char_set(arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 8), arg1 & 0xFFFF);
}
