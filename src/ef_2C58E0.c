#include "common.h"
#include "plw.h"
#include "m2c.h"
void ef_pgcancel2_set(u8 *arg0, s16 arg1, s16 arg2);

static void ef_nagenuke_public(PLW *wk, s32 arg1, s32 arg2, s32 arg3);
void ef_nagenuke_set();
void ef_nagenuke_set(s32 arg0, s32 arg1, s32 arg2) {
    ef_nagenuke_public((PLW *) arg0, arg1, arg2, 0);
    ef_nagenuke_public((PLW *) arg0, arg1, arg2, 1);
}

extern u8 model_work[];
static void ef_nagenuke_move(PLW *wk);
static void ef_nagenuke_public(PLW *wk, s32 arg1, s32 arg2, s32 arg3) {
    struct { s8 p[0x18]; s32 v; } *fa_temp_v0_18;
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_temp_v0_1E;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x21]; u8 v; } *fa_temp_v0_21;
    struct { s8 p[0x22]; s8 v; } *fa_temp_v0_22;
    struct { s8 p[0x24]; s8 v; } *fa_temp_v0_24;
    struct { s8 p[0x26]; s8 v; } *fa_temp_v0_26;
    struct { s8 p[0x27]; s8 v; } *fa_temp_v0_27;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x3e]; s16 v; } *fa_temp_v0_3E;
    struct { s8 p[0x42]; s16 v; } *fa_temp_v0_42;
    struct { s8 p[0x48]; s32 v; } *fa_temp_v0_48;
    struct { s8 p[0x4c]; s32 v; } *fa_temp_v0_4C;
    struct { s8 p[0x50]; s32 v; } *fa_temp_v0_50;
    struct { s8 p[0x60]; s32 v; } *fa_temp_v0_60;
    struct { s8 p[0x64]; s32 v; } *fa_temp_v0_64;
    struct { s8 p[0x68]; s32 v; } *fa_temp_v0_68;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x8c]; s8 v; } *fa_temp_v0_8C;
    struct { s8 p[0xa4]; s8 v; } *fa_temp_v0_A4;
    struct { s8 p[0xac]; s16 v; } *fa_temp_v0_AC;
    struct { s8 p[0x1]; s8 v; } *fa_temp_v0_1;
    s32 var_a3;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));

    fa_temp_v0_1 = (void *)temp_v0;
    fa_temp_v0_AC = (void *)temp_v0;
    fa_temp_v0_A4 = (void *)temp_v0;
    fa_temp_v0_8C = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_68 = (void *)temp_v0;
    fa_temp_v0_64 = (void *)temp_v0;
    fa_temp_v0_60 = (void *)temp_v0;
    fa_temp_v0_50 = (void *)temp_v0;
    fa_temp_v0_4C = (void *)temp_v0;
    fa_temp_v0_48 = (void *)temp_v0;
    fa_temp_v0_42 = (void *)temp_v0;
    fa_temp_v0_3E = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_27 = (void *)temp_v0;
    fa_temp_v0_26 = (void *)temp_v0;
    fa_temp_v0_24 = (void *)temp_v0;
    fa_temp_v0_22 = (void *)temp_v0;
    fa_temp_v0_21 = (void *)temp_v0;
    fa_temp_v0_20 = (void *)temp_v0;
    fa_temp_v0_1E = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    fa_temp_v0_18 = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)ef_nagenuke_move;
        fa_temp_v0_18->v = (s32) wk;
        fa_temp_v0_1->v = wk->char_id;
        fa_temp_v0_8C->v = wk->slot;
        fa_temp_v0_28->v = 0x10;
        fa_temp_v0_20->v = (s8) arg3;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_1E->v = 0;
        if (arg3 != 0) {
            fa_temp_v0_22->v = 2;
            fa_temp_v0_1E->v = 0x10;
            fa_temp_v0_AC->v = 0;
            fa_temp_v0_21->v = 0x87U;
            fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 0x400);
            fa_temp_v0_60->v = 0x3F800000;
            fa_temp_v0_68->v = 0x3F800000;
            fa_temp_v0_64->v = 0x3F800000;
        } else {
            fa_temp_v0_22->v = 0;
            fa_temp_v0_1E->v = 0x10;
            fa_temp_v0_21->v = 0x88U;
        }
        fa_temp_v0_88->v = (s16) fa_temp_v0_21->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
        fa_temp_v0_24->v = (s8) ((arg3 != 0) ? 1 : 0);
        if (wk->dir != 0) {
            var_a3 = -(s16) arg1;
        } else {
            var_a3 = (s16) arg1;
        }
        fa_temp_v0_3E->v = (s16) (wk->pos_x + var_a3);
        fa_temp_v0_42->v = (s16) (wk->pos_y + arg2);
        fa_temp_v0_48->v = 0x40000000;
        fa_temp_v0_4C->v = 0x40000000;
        fa_temp_v0_50->v = 0x40000000;
        fa_temp_v0_A4->v = wk->dir;
        fa_temp_v0_AC->v = 0;
        fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 0x40);
        fa_temp_v0_26->v = 4;
        fa_temp_v0_27->v = 1;
    }
}

f32 motion_float_liner(s32, s32, s32);
extern s8 set07_cnt_tbl[8];
extern s32 set07_mot_tbl[];
static void ef_nagenuke_move(PLW *wk) {
    f32 temp_f0;
    s8 idx;
    s32 *m;
    s8 *c;

    if (wk->timer >= wk->timer2) {
        wk->disp_on = 0;
        Push_work();
        return;
    }
    wk->disp_on = 1;
    idx = wk->unk_022;
    m = &set07_mot_tbl[idx];
    c = &set07_cnt_tbl[idx];
    wk->scale_x = (f32) (motion_float_liner(m[0], wk->timer, c[0]) / 16.0f);
    wk->scale_y = (f32) (motion_float_liner(m[1], wk->timer, c[1]) / 16.0f);
    if (wk->unk_020 != 0) {
        temp_f0 = motion_float_liner(m[2], wk->timer, c[2]) / 16.0f;
        wk->alpha = temp_f0;
        M2C_FIELD(wk, f32 *, 0x68) = temp_f0;
        M2C_FIELD(wk, f32 *, 0x64) = temp_f0;
        wk->ang_z = (s32)(0.5f + ((65536.0f * (4096.0f * (motion_float_liner(m[3], wk->timer, c[3]) / 16.0f))) / 360.0f));
    }
    wk->timer = (s16) (wk->timer + 1);
}

static void ef_blocking_move(void *arg0);
typedef struct { s16 x, y; } BLK_POS;
extern BLK_POS pl_blocking_pos_air[];
extern BLK_POS pl_blocking_pos_sit[];
extern BLK_POS pl_blocking_pos_stand[];
void ef_blocking_set(PLW *wk);
void ef_blocking_set(PLW *wk) {
    PLW *p;
    s32 i;
    s32 j;
    s16 x;
    s16 y;

    for (i = 0, j = 0; ((i << 0x18) >> 0x18) < 3; i = ((i + 1) << 0x18) >> 0x18, j += 2) {
        if ((p = (PLW *)Pull_work(0, 3, 0)) == 0) {
            return;
        }
        M2C_FIELD(p, void **, 0x10) = (void *)ef_blocking_move;
        M2C_FIELD(p, void **, 0x18) = wk;
        p->char_id = wk->char_id;
        p->pl_slot = wk->slot;
        p->disp_flags = 0x10;
        p->unk_020 = (s8)i;
        p->timer = 0;
        p->timer2 = 0;
        p->timer2 = 0x16;
        p->ang_z = 0;
        if (i != 0) {
            p->obj_prio = 0;
        } else {
            p->obj_prio = 1;
        }
        p->disp_flags |= 0x400;
        p->color_b_bits = 0x3F800000;
        p->color_g_bits = 0x3F800000;
        p->color_r_bits = 0x3F800000;
        switch ((i << 0x18) >> 0x18) {
        case 0:
            p->obj_prio = 0;
            M2C_FIELD(p, u8 *, 0x21) = 0x7D;
            p->unk_022 = j;
            break;
        case 1:
            p->obj_prio = 1;
            M2C_FIELD(p, u8 *, 0x21) = 0x7E;
            p->unk_022 = j;
            break;
        case 2:
            p->obj_prio = 1;
            M2C_FIELD(p, u8 *, 0x21) = 0x8A;
            p->unk_022 = 5;
            break;
        }
        p->model_id = M2C_FIELD(p, u8 *, 0x21);
        M2C_FIELD(p, u8 **, 0x2C) = model_work + 0x20;
        if (wk->air_flag != 0) {
            x = pl_blocking_pos_air[wk->char_id].x;
            y = pl_blocking_pos_air[wk->char_id].y;
        } else if (wk->crouch != 0) {
            x = pl_blocking_pos_sit[wk->char_id].x;
            y = pl_blocking_pos_sit[wk->char_id].y;
        } else {
            x = pl_blocking_pos_stand[wk->char_id].x;
            y = pl_blocking_pos_stand[wk->char_id].y;
        }
        if (wk->dir != 0) {
            p->pos_x = wk->pos_x - x;
        } else {
            p->pos_x = wk->pos_x + x;
        }
        p->pos_y = wk->pos_y + y;
        p->scale_x_bits = 0x3F800000;
        p->scale_y_bits = 0x3F800000;
        p->scale_z_bits = 0x3F800000;
        p->dir = wk->dir;
        p->disp_flags |= 0x40;
        p->blend_src = 4;
        p->blend_dst = 1;
    }
}

extern s8 set07_cnt_tbl2[8];
extern s32 set07_mot_tbl2[];
static void ef_blocking_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *a1c = arg0;
    struct { s8 p[0x48]; f32 a; f32 b; } *f = arg0;
    f32 var_f0;
    s8 idx;
    s32 *m;
    s8 *c;

    if (a1c->v >= 0x16) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        Push_work();
        return;
    }
    M2C_FIELD(arg0, s8 *, 2) = 1;
    idx = M2C_FIELD(arg0, s8 *, 0x22);
    m = &set07_mot_tbl2[idx];
    c = &set07_cnt_tbl2[idx];
    f->a = (f32) (motion_float_liner(m[0], a1c->v, c[0]) / 16.0f);
    f->b = (f32) (motion_float_liner(m[0], a1c->v, c[0]) / 16.0f);
    if (M2C_FIELD(arg0, s8 *, 0x20) == 1) {
        M2C_FIELD(arg0, s16 *, 0xAC) = (s16)(0.5f + ((65536.0f * (4096.0f * (motion_float_liner(m[1], a1c->v, c[1]) / 16.0f))) / 360.0f));
        var_f0 = motion_float_liner(m[2], a1c->v, c[2]) / 16.0f;
        M2C_FIELD(arg0, f32 *, 0x6C) = var_f0;
        M2C_FIELD(arg0, f32 *, 0x68) = var_f0;
        M2C_FIELD(arg0, f32 *, 0x64) = var_f0;
    } else {
        var_f0 = motion_float_liner(m[1], a1c->v, c[1]) / 16.0f;
        M2C_FIELD(arg0, f32 *, 0x6C) = var_f0;
        M2C_FIELD(arg0, f32 *, 0x68) = var_f0;
        M2C_FIELD(arg0, f32 *, 0x64) = var_f0;
    }
    a1c->v = (s16) (a1c->v + 1);
    f->a *= 0.6f;
    f->b *= 0.6f;
}

static void ef_power_max_move(PLW *wk);
extern u8 pms_tbl[];
void ef_power_max_set(PLW *wk, s32 arg1, s32 arg2);
void ef_power_max_set(PLW *wk, s32 arg1, s32 arg2) {
    PLW *p;
    s32 i;
    u8 *t;

    t = pms_tbl;
    for (i = 0; ((i << 0x18) >> 0x18) < 3; i = ((i + 1) << 0x18) >> 0x18) {
        if ((p = (PLW *)Pull_work(0, 3, 0)) == 0) {
            return;
        }
        M2C_FIELD(p, void **, 0x10) = (void *)ef_power_max_move;
        M2C_FIELD(p, void **, 0x18) = wk;
        p->char_id = wk->char_id;
        p->pl_slot = wk->slot;
        p->disp_flags = 0;
        p->unk_020 = (s8)i;
        p->timer = 0;
        M2C_FIELD(p, u8 *, 0x21) = t[0];
        M2C_FIELD(p, u8 *, 0x22) = t[1];
        M2C_FIELD(p, u8 *, 0x24) = t[2];
        p->timer2 = 0xB;
        p->ang_z = 0;
        p->model_id = M2C_FIELD(p, u8 *, 0x21);
        M2C_FIELD(p, u8 **, 0x2C) = model_work + 0x20;
        switch ((i << 0x18) >> 0x18) {
        case 1:
            p->ang_z = 0x4000;
            break;
        case 2:
            p->alpha_bits = 0x3F800000;
            p->disp_flags |= 0x20;
            break;
        }
        p->pos_x = wk->pos_x + ((wk->dir != 0) ? -(s16)arg1 : (s16)arg1);
        p->pos_y = wk->pos_y + (s16)arg2;
        p->scale_x_bits = 0x3F800000;
        p->scale_y_bits = 0x3F800000;
        p->scale_z_bits = 0x3F800000;
        p->dir = wk->dir;
        p->disp_flags |= 0x40;
        p->blend_src = 4;
        p->blend_dst = 1;
        t += 3;
    }
}

extern s8 set07_cnt_tbl3[8];
extern s32 set07_mot_tbl3[];
static void ef_power_max_move(PLW *wk) {
    s8 idx;
    s32 *m;
    s8 *c;

    if (wk->timer >= wk->timer2) {
        wk->disp_on = 0;
        Push_work();
        return;
    }
    wk->disp_on = 1;
    idx = wk->unk_022;
    m = &set07_mot_tbl3[idx];
    c = &set07_cnt_tbl3[idx];
    wk->scale_x = (f32) (motion_float_liner(m[0], wk->timer, c[0]) / 16.0f);
    wk->scale_y = (f32) (motion_float_liner(m[1], wk->timer, c[1]) / 16.0f);
    if (wk->unk_020 == 2) {
        wk->alpha = (f32) (motion_float_liner(m[2], wk->timer, c[2]) / 16.0f);
    } else {
        wk->ang_z = (s32)(0.5f + ((65536.0f * (4096.0f * (motion_float_liner(m[2], wk->timer, c[2]) / 16.0f))) / 360.0f));
    }
    wk->timer = (s16) (wk->timer + 1);
}

static void ef_tame_pos_set(void *arg0);
static void ef_tame_move(PLW *wk);
void ef_tame_set(PLW *wk);
void ef_tame_set(PLW *wk) {
    PLW *p;
    s32 i;

    for (i = 0; ((i << 0x18) >> 0x18) < 2; i = ((i + 1) << 0x18) >> 0x18) {
        if ((p = (PLW *)Pull_work(0, 3, 0)) == 0) {
            return;
        }
        M2C_FIELD(p, void **, 0x10) = (void *)ef_tame_move;
        M2C_FIELD(p, void **, 0x18) = wk;
        p->char_id = wk->char_id;
        p->pl_slot = wk->slot;
        p->disp_flags = 0x10;
        p->unk_020 = (s8)i;
        p->unk_023 = (s8)i;
        p->timer = 0;
        p->timer2 = 8;
        p->scale_x = 6.0f;
        p->scale_y = 6.0f;
        p->scale_z = 6.0f;
        p->scale_x *= 1.5f;
        if (i != 0) {
            p->obj_prio = wk->obj_prio;
            p->sort_prio = 1;
            M2C_FIELD(p, u8 *, 0x21) = 0xBA;
        } else {
            p->obj_prio = wk->obj_prio;
            p->sort_prio = -1;
            M2C_FIELD(p, u8 *, 0x21) = 0xB2;
        }
        p->model_id = M2C_FIELD(p, u8 *, 0x21);
        M2C_FIELD(p, u8 **, 0x2C) = model_work + 0x20;
        ef_tame_pos_set(p);
        p->dir = 0;
        p->ang_z = 0;
        p->alpha_bits = 0x3F800000;
        p->disp_flags |= 0x40;
        p->blend_src = 4;
        p->blend_dst = 1;
    }
}

static void ef_tame_move(PLW *wk) {
    PLW *own;
    s16 temp_a0;
    s8 st;

    st = wk->routine_0;
    own = wk->owner;
    switch (st) {
    case 0:
        wk->routine_0 = st + 1;
        wk->disp_on = 1;
        /* fallthrough */
    case 1:
        if (own->char_id != wk->char_id) {
            wk->routine_0 = wk->routine_0 + 1;
            wk->disp_on = 0;
            break;
        }
        if (wk->unk_023 != 0) {
            wk->obj_prio = own->obj_prio;
            wk->sort_prio = 1;
        } else {
            wk->obj_prio = own->obj_prio;
            wk->sort_prio = -1;
        }
        wk->timer = wk->timer + 1;
        if (wk->timer >= wk->timer2) {
            wk->timer = 0;
        }
        ef_tame_pos_set(wk);
        if ((own->routine_0 == 1) && (own->routine_1 == 0) && (own->routine_2 == 0xB)) {
            if (wk->unk_023 == 0) {
                temp_a0 = own->sp_gauge;
                if (temp_a0 >= 0x50) {
                    wk->scale_y = 4.0f;
                } else if (temp_a0 >= 0x28) {
                    wk->scale_y = 2.0f;
                } else if (temp_a0 >= 0x14) {
                    wk->scale_y = 1.0f;
                } else if (temp_a0 >= 0xA) {
                    wk->scale_y = 0.5f;
                } else {
                    wk->scale_y = 0.0f;
                }
                wk->scale_y *= 1.4f;
            }
            wk->model_id = (u8) wk->unk_021 + wk->timer;
            M2C_FIELD(wk, u8 **, 0x2C) = model_work + 0x20;
            break;
        }
        wk->routine_0 = wk->routine_0 + 1;
        wk->disp_on = 0;
        break;
    case 2:
        CpSnd_cm_vo_Req(own, 0x43);
        Push_work(wk);
        break;
    }
}

extern struct { s16 x; s16 y; } pl_tame_pos_tbl[];
static void ef_tame_pos_set(void *arg0) {
    void *temp_a3;

    temp_a3 = M2C_FIELD(arg0, void **, 0x18);
    if (M2C_FIELD(temp_a3, s8 *, 0xA4) == 0) {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_a3, s16 *, 0x3E) + pl_tame_pos_tbl[M2C_FIELD(temp_a3, s8 *, 1)].x;
    } else {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_a3, s16 *, 0x3E) - pl_tame_pos_tbl[M2C_FIELD(temp_a3, s8 *, 1)].x;
    }
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (M2C_FIELD(temp_a3, s16 *, 0x42) + pl_tame_pos_tbl[M2C_FIELD(arg0, s8 *, 1)].y);
}

typedef long long s64;
typedef unsigned long long u64;
#define M2C_MACROS_H
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)
#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)
#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)
static void ef_gcancel_move(void *arg0);
void ef_gcancel_set();
void ef_gcancel_set(void *a0) {
    ef_pgcancel2_set(a0, M2C_FIELD(a0, s16 *, 0x24C), M2C_FIELD(a0, s16 *, 0x24E));
}

static void ef_gcancel_move(void *arg0);
void ef_pgcancel_set(PLW *wk, s32 arg1, s32 arg2);
void ef_pgcancel_set(PLW *wk, s32 arg1, s32 arg2) {
    s16 x;
    s16 y;
    s32 i;
    s32 j;
    PLW *n;

    pl_gd_cancel_sd(wk);
    x = arg1;
    y = arg2;
    i = 0;
    j = 0;
    while ((s8) i < 3) {
        n = (PLW *) Pull_work(0, 3, 0);
        if (n == 0) {
            return;
        }
        M2C_FIELD(n, void **, 0x10) = (void *) ef_gcancel_move;
        n->owner = wk;
        n->char_id = wk->char_id;
        n->pl_slot = wk->slot;
        n->disp_flags = 0x10;
        n->unk_020 = i;
        n->unk_023 = i;
        n->timer = 0;
        n->unk_022 = j;
        n->obj_prio = 0;
        if (i != 0) {
            n->timer2 = 0xB;
            M2C_FIELD(n, u8 *, 0x21) = 0xD5;
        } else {
            n->timer2 = 0xB;
            M2C_FIELD(n, u8 *, 0x21) = 0x8A;
        }
        n->model_id = M2C_FIELD(n, u8 *, 0x21);
        M2C_FIELD(n, u8 **, 0x2C) = model_work + 0x20;
        n->pos_x = wk->pos_x + ((wk->dir != 0) ? -x : x);
        n->pos_y = wk->pos_y + y;
        n->scale_x_bits = 0x3F800000;
        n->scale_y_bits = 0x3F800000;
        n->scale_z_bits = 0x3F800000;
        n->dir = wk->dir;
        n->disp_flags = n->disp_flags | 0x400;
        n->color_b_bits = 0x3F800000;
        n->color_g_bits = 0x3F800000;
        n->color_r_bits = 0x3F800000;
        n->disp_flags = n->disp_flags | 0x40;
        n->blend_src = 4;
        n->blend_dst = 1;
        if ((s8) i == 2) {
            n->ang_z = 0x2000;
        } else {
            n->ang_z = 0;
        }
        i = (s8) (i + 1);
        j += 2;
    }
}

void ef_pgcancel2_set(u8 *arg0, s16 arg1, s16 arg2) {
    s32 i;
    s32 off;
    u8 *e;

    pl_gd_cancel_sd(arg0);
    for (i = 0, off = 0; (s8) i < 3; i = (s8) (i + 1)) {
        e = (u8 *)Pull_work(0, 3, 0);
        if (e == 0) {
            return;
        }
        *(u8 **)(e + 0x10) = (u8 *)ef_gcancel_move;
        *(u8 **)(e + 0x18) = arg0;
        *(s8 *)(e + 1) = *(s8 *)(arg0 + 1);
        *(s8 *)(e + 0x8C) = *(s8 *)(arg0 + 0x548);
        *(s32 *)(e + 0x28) = 0x10;
        *(s8 *)(e + 0x20) = i;
        *(s8 *)(e + 0x23) = i;
        *(s16 *)(e + 0x1C) = 0;
        *(s8 *)(e + 0x22) = off;
        *(s8 *)(e + 0x24) = 0;
        if (i != 0) {
            *(s16 *)(e + 0x1E) = 0xB;
            *(u8 *)(e + 0x21) = 0xD5;
        } else {
            *(s16 *)(e + 0x1E) = 0xB;
            *(u8 *)(e + 0x21) = 0x8A;
        }
        *(s16 *)(e + 0x88) = *(u8 *)(e + 0x21);
        *(u8 **)(e + 0x2C) = model_work + 0x20;
        *(s16 *)(e + 0x3E) = arg1;
        *(s16 *)(e + 0x42) = arg2;
        *(s32 *)(e + 0x48) = 0x3F800000;
        *(s32 *)(e + 0x4C) = 0x3F800000;
        *(s32 *)(e + 0x50) = 0x3F800000;
        *(s8 *)(e + 0xA4) = *(s8 *)(arg0 + 0xA4);
        *(s32 *)(e + 0x28) |= 0x400;
        *(s32 *)(e + 0x6C) = 0x3F800000;
        *(s32 *)(e + 0x68) = 0x3F800000;
        *(s32 *)(e + 0x64) = 0x3F800000;
        *(s32 *)(e + 0x28) |= 0x40;
        *(s8 *)(e + 0x26) = 4;
        *(s8 *)(e + 0x27) = 1;
        if ((s8) i == 2) {
            *(s16 *)(e + 0xAC) = 0x2000;
        } else {
            *(s16 *)(e + 0xAC) = 0;
        }
        off += 2;
    }
}

extern s8 set07_cnt_tbl5[8];
extern s32 set07_mot_tbl5[];
static void ef_gcancel_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *a1c = arg0;
    struct { s8 p[0x1e]; s16 v; } *a1e = arg0;
    f32 temp_f0;
    s8 idx;
    s32 *m;
    s8 *c;

    if (a1c->v >= a1e->v) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        Push_work();
        return;
    }
    M2C_FIELD(arg0, s8 *, 2) = 1;
    idx = M2C_FIELD(arg0, s8 *, 0x22);
    m = &set07_mot_tbl5[idx];
    c = &set07_cnt_tbl5[idx];
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (motion_float_liner(m[0], a1c->v, c[0]) / 16.0f);
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (motion_float_liner(m[0], a1c->v, c[0]) / 16.0f);
    temp_f0 = motion_float_liner(m[1], a1c->v, c[1]) / 16.0f;
    M2C_FIELD(arg0, f32 *, 0x6C) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0x68) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0x64) = temp_f0;
    a1c->v = (s16) (a1c->v + 1);
}
