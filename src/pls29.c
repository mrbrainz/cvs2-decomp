#include "common.h"
#include "plw.h"
#include "m2c.h"
static void type03_pos_set();
extern union { u8 v_u8[0x20 / 1]; f32 v_f32[0x20 / 4]; } pls2906_scale_tbl;
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
void type03_die();
extern void (*type02_mov_tbl__177[])();
void type02_mov_0028BCC0();
void pls29_die();
s32 Push_work();
void pls29_ers();

static void pls29_move(void *arg0);
s32 pls29_set();
s32 pls29_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->move = (void (*)(PLW *))pls29_move;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->owner = arg0;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->is_square = 0;
        M2C_FIELD(temp_v0, s8 *, 0xA5) = 1;
        temp_v0->disp_prio = (s16) arg0->disp_prio;
        temp_v0->obj_prio = 2;
        temp_v0->sort_prio = (s8) (arg0->sort_prio - 1);
    }
    return (s32) temp_v0;
}

s32 ef_delshl29_set(PLW *arg0) {
    PLW *temp_s0;
    void *temp_v0;

    temp_s0 = arg0->owner;
    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, void (**)(), 0x10) = (void (*)())pls29_move;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 7;
        M2C_FIELD(temp_v0, PLW **, 0x18) = temp_s0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) temp_s0->char_id;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) temp_s0->slot;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        *(V3f *)((u8 *)temp_v0 + 0x3C) = *(V3f *)((u8 *)arg0 + 0x3C);
        M2C_FIELD(temp_v0, s8 *, 0xA4) = (s8) arg0->dir;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(temp_v0, s8 *, 0x8B) = (s8) (temp_s0->sort_prio - 1);
    }
    return (s32) temp_v0;
}

extern void (*pls29_jmp_tbl__50[])();
static void pls29_move(void *arg0) {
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
        pls29_jmp_tbl__50[M2C_FIELD(arg0, s8 *, 0x20)](arg0, temp_a1, temp_a2);
    }
}

extern void (*type00_jmp_tbl__59[])();
void type00_move_0028B280(PLW *wk);
void type00_move_0028B280(PLW *wk) {
    PLW *temp_a2;
    s32 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = temp_a2->disp_flags;
    wk->disp_flags = temp_a1;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = temp_a2->sort_prio - 1;
    type00_jmp_tbl__59[wk->routine_0](wk);
}

static void pls29_char_set();
static void pls29_char_set(s32, s32);
void type00_int_0028B300(PLW *wk);
void type00_int_0028B300(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a2;

    temp_s0 = wk->owner;
    temp_a2 = wk->routine_0 + 1;
    wk->routine_0 = temp_a2;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    pls29_char_set((s32) wk, ((u8) wk->unk_021 != 0) ? 3 : 6);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type00_mov_0028B3E0(PLW *wk);
void type00_mov_0028B3E0(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    if ((temp_a2->routine_0 != ROUTINE_0_MOVE) || (temp_a2->routine_1 != 0) ||
        (temp_a1 = temp_a2->routine_2, temp_a1 != 7)) {
        wk->routine_0 += 1;
        return;
    }
    *(V3f *)((u8 *)wk + 0x3C) = *(V3f *)((u8 *)temp_a2 + 0x3C);
    ef_char_move(wk);
    if (M2C_FIELD(wk, s8 *, 0xB3) < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 0;
    }
}

extern void (*type01_jmp_tbl__81_003939D0[])();
void type01_move_0028B480(PLW *wk);
void type01_move_0028B480(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->disp_flags = temp_v1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if ((s32) (u8) wk->unk_021 < 3) {
        wk->obj_prio = 2;
        wk->sort_prio = temp_v1->sort_prio - 1;
    } else {
        wk->obj_prio = 5;
        wk->sort_prio = temp_v1->sort_prio + 1;
    }
    type01_jmp_tbl__81_003939D0[wk->routine_0]();
}

void type01_mov_0028B610(PLW *wk);
extern u8 type01_char_tbl__89[4];
void type01_int_0028B520(PLW *wk);
void type01_int_0028B520(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    pls29_char_set((s32) wk, type01_char_tbl__89[(u8)wk->unk_021]);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)&wk->alpha = *(V4f *)&temp_s0->alpha;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->timer = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type01_mov_0028B610(wk);
}

extern void (*type01_mov_tbl__94[])();
void type01_mov_0028B610(PLW *wk) {
    PLW *temp_a2;
    s8 var_a1;

    temp_a2 = wk->owner;
    if (((u8) temp_a2->unk_190[2] != 0) || (temp_a2->routine_0 != ROUTINE_0_MOVE) || (temp_a2->routine_1 != 0) || (var_a1 = temp_a2->routine_2, (var_a1 == 7)) || ((var_a1 == 8) && (((u16) temp_a2->sp_id != SP_ROK_RAISING_A_STORM) || (temp_a2->step < 2)))) {
        wk->routine_0 += 1;
        return;
    }
    if (temp_a2->hitstop2 == 0) {
        type01_mov_tbl__94[wk->routine_1]();
    }
}

void ty01_m01_0028B7B0(PLW *wk);
void ty01_m00_0028B6D0(PLW *arg0) {
    struct vec3 { f32 v[3]; };
    PLW *p = arg0->owner;
    u8 *a1;

    *(struct vec3 *)((u8 *)arg0 + 0x3C) = *(struct vec3 *)((u8 *)p + 0x3C);
    a1 = (u8 *)p + 0x3C0;
    if (arg0->timer < 4) {
        arg0->timer += 1;
        arg0->scale_x = (p->scale_x / 4.0f) * (f32)arg0->timer;
        arg0->scale_y = (p->scale_y / 4.0f) * (f32)arg0->timer;
    } else {
        *(struct vec3 *)((u8 *)arg0 + 0x48) = *(struct vec3 *)((u8 *)p + 0x48);
    }
    if (a1[5] == 1) {
        arg0->routine_1 += 1;
        ty01_m01_0028B7B0(arg0);
        return;
    }
    ef_char_move();
}

extern u8 type01_e_char_tbl__122[5];
void ty01_m01_0028B7B0(PLW *wk);
void ty01_m01_0028B7B0(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if ((temp_a1->routine_0 == ROUTINE_0_MOVE) && (temp_a1->routine_1 == 0) && (temp_a1->routine_2 == 8) && ((u16) temp_a1->sp_id == SP_ROK_RAISING_A_STORM)) {
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a1->pos_fx_x;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->routine_1 += 1;
        wk->timer = 0;
        pls29_char_set((s32) wk, type01_e_char_tbl__122[(u8) wk->unk_021]);
        return;
    }
    ef_char_move(wk);
}

void ty01_m02(PLW *wk);
void ty01_m02(PLW *wk) {
    PLW *temp_a0;

    temp_a0 = wk->owner;
    if ((temp_a0->routine_0 == ROUTINE_0_MOVE) && (temp_a0->routine_1 == 0) && (temp_a0->routine_2 == 8) && ((u16) temp_a0->sp_id == SP_ROK_RAISING_A_STORM)) {
        *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a0->pos_fx_x;
    }
    ef_char_move(wk);
    if ((s8) wk->frm_flags < 0) {
        Push_work(wk);
    }
}

extern void (*type02_jmp_tbl__146[])();
void type02_move_0028B900(PLW *wk);
void type02_move_0028B900(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    wk->disp_flags = temp_a2->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    temp_a1 = temp_a2->obj_prio;
    wk->obj_prio = temp_a1;
    wk->sort_prio = 1;
    type02_jmp_tbl__146[wk->routine_0](wk);
}

s32 fptosi(f32);
static M2C_UNK type02_target_set(PLW *wk, PLW *pl, M2C_UNK n);
void type02_int_0028B980(PLW *arg0);
void type02_int_0028B980(PLW *arg0) {
    PLW *temp_s0;
    PLW *temp_s1;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s3_3;
    s32 temp_a2;
    s8 temp_a0;
    s8 temp_v1;

    temp_s0 = arg0->owner;
    temp_s1 = temp_s0->opp;
    arg0->routine_0 += 1;
    arg0->disp_on = 1;
    arg0->unk_022 = 0;
    arg0->cd = temp_s0->cd;
    pls29_char_set((s32) arg0, 0x14);
    arg0->unk_0A5[0] = 1;
    arg0->disp_prio = temp_s0->disp_prio;
    arg0->dir = temp_s0->dir;
    arg0->unk_0A8[1] = 0x10;
    arg0->unk_0A8[0] = 0x10;
    arg0->unk_0A8[3] = 0x10;
    arg0->unk_0A8[2] = 0x10;
    type02_target_set(arg0, temp_s1, 0);
    arg0->pos_x = arg0->timer;
    arg0->pos_x_frac = 0;
    arg0->pos_y = arg0->timer2;
    arg0->pos_y_frac = 0;
    if (screen_lr_ck(arg0) == 0) {
        type02_target_set(arg0, temp_s1, 0x30);
    }
    if (temp_s0->dir == 0) {
        temp_s3 = temp_s0->pos_x;
        arg0->pos_x = temp_s3 - fptosi(44.0f * temp_s0->scale_x);
    } else {
        temp_s3_2 = temp_s0->pos_x;
        arg0->pos_x = temp_s3_2 + fptosi(44.0f * temp_s0->scale_x);
    }
    temp_s3_3 = temp_s0->pos_y;
    arg0->pos_y = temp_s3_3 + fptosi(92.0f * temp_s0->scale_y);
    temp_a0 = temp_s0->dir;
    if (((temp_a0 == 0) && (arg0->timer >= arg0->pos_x)) || ((temp_a0 != 0) && (arg0->timer <= arg0->pos_x))) {
        temp_v1 = temp_s1->char_id;
        if ((temp_v1 == 0x17) || (temp_v1 == 0x2A)) {
            type02_target_set(arg0, temp_s1, 0x30);
        } else {
            type02_target_set(arg0, temp_s1, 0);
        }
    }
    arg0->vel_y = 0x49000;
    arg0->acc_y = -0x3000;
    arg0->vel_x = arg0->timer << 0x10;
    temp_a2 = arg0->vel_x;
    arg0->vel_x = (s32) (temp_a2 - arg0->pos_fx_x) >> 6;
    arg0->acc_x = 0;
    arg0->disp_flags = temp_s0->disp_flags;
    *(V4f *)&arg0->alpha = *(V4f *)&temp_s0->alpha;
    *(V3f *)&arg0->scale_x = *(V3f *)&temp_s0->scale_x;
    arg0->blend_src = BLEND_SRCALPHA;
    arg0->blend_dst = BLEND_INVSRCALPHA;
    type02_mov_0028BCC0(arg0);
}

extern s8 pls2902_offset[][2];
static M2C_UNK type02_target_set(PLW *wk, PLW *pl, M2C_UNK n) {
    s32 k = n;

    n = (s16)fptosi(pl->scale_x * pls2902_offset[pl->char_id + k][0]);
    if (pl->dir != 0) {
        n = (s16)-n;
    }
    wk->timer = pl->pos_x + n;
    wk->timer2 = pl->pos_y + fptosi(pl->scale_y * pls2902_offset[pl->char_id + k][1]);
}

void type02_mov_0028BCC0(PLW *wk) {
    type02_mov_tbl__177[wk->routine_1]();
}

void ty02_m00_0028BCE0();
void ty02_m00_0028BCE0(PLW *wk) {
    PLW *temp_s0;
    s16 temp_a0;

    temp_s0 = wk->owner;
    ef_char_move();
    wk->pos_fx_x += wk->vel_x;
    wk->pos_fx_y += wk->vel_y;
    wk->vel_x += wk->acc_x;
    wk->vel_y += wk->acc_y;
    temp_a0 = wk->pos_y;
    if (temp_a0 < wk->timer2) {
        wk->routine_1 += 1;
        wk->pos_y = wk->timer2;
        wk->pos_y_frac = 0;
        pls29_char_set((s32) wk, 0x15);
        return;
    }
    if (temp_a0 < temp_s0->pos_y) {
        wk->routine_1 += 1;
        wk->pos_fx_y = temp_s0->pos_fx_y;
        pls29_char_set((s32) wk, 0x15);
    }
}

void ty02_m01_0028BDC0();
void ty02_m01_0028BDC0(PLW *wk) {
    u8 *temp_s0;

    temp_s0 = wk->owner->unk_3C0;
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->routine_1 += 1;
        wk->timer = 0xB4;
        M2C_FIELD(temp_s0, s8 *, 0xA) = 1;
    }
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
void ty02_m02();
void ty02_m02(PLW *wk) {
    wk->timer = (s16) (wk->timer - 1);
}

extern void (*type03_jmp_tbl__204[])();
void type03_move_0028BE30(PLW *wk);
void type03_move_0028BE30(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    wk->disp_flags = temp_a2->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    temp_a1 = temp_a2->obj_prio;
    wk->obj_prio = temp_a1;
    wk->sort_prio = -1;
    type03_jmp_tbl__204[wk->routine_0](wk, temp_a1, temp_a2);
}

void type03_mov_0028BFA0();
void type03_int_0028BEB0(PLW *wk);
void type03_int_0028BEB0(PLW *wk) {
    M2C_UNK var_a1;
    PLW *temp_s0;
    u8 temp_a1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->cd = temp_s0->cd;
    if ((u8) wk->unk_021 == 3) {
        var_a1 = 2;
    } else {
        var_a1 = 0x17;
    }
    pls29_char_set((s32) wk, var_a1);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    type03_pos_set(wk);
    temp_a1 = temp_s0->frame->unk_0B[1];
    wk->unk_022 = (s8) temp_a1;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type03_mov_0028BFA0(wk, temp_a1);
}

void type03_mov_0028BFA0(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if ((u8) temp_s1->unk_190[2] != 0) {
        Push_work();
        return;
    }
    type03_pos_set(wk);
    ef_char_move(wk);
    if (temp_s1->frame->unk_0B[1] != wk->unk_022) {
        wk->routine_0 += 1;
        wk->timer = 8;
        wk->timer2 = 8;
        type03_die(wk);
    }
}

void type03_die(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x60]; f32 v; } *fa_arg0_60;
    s16 temp_v0;

    fa_arg0_60 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), u8 *, 0x192) != 0) {
        Push_work();
        return;
    }
    type03_pos_set();
    temp_v0 = fa_arg0_1C->v - 1;
    fa_arg0_1C->v = temp_v0;
    if ((s16) temp_v0 <= 0) {
        Push_work(arg0);
        return;
    }
    ef_char_move(arg0);
    fa_arg0_28->v = (s32) (fa_arg0_28->v | 0x20);
    fa_arg0_60->v = (f32) ((f32) fa_arg0_1C->v * (1.0f / (f32) M2C_FIELD(arg0, s16 *, 0x1E)));
}

extern s8 pl2903_ofs_tbl__237[8];
static void type03_pos_set(PLW *wk) {
    PLW *owner;
    s16 dx;

    owner = wk->owner;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&owner->pos_fx_x;
    dx = (s16)(wk->scale_x * (f32) pl2903_ofs_tbl__237[(u8) wk->unk_021 * 2]);
    if (wk->dir != 0) {
        dx = -dx;
    }
    wk->pos_x += dx;
    wk->pos_y += (s16)(wk->scale_y * (f32) pl2903_ofs_tbl__237[(u8) wk->unk_021 * 2 + 1]);
}

extern void (*type04_jmp_tbl__244[])();
void type04_move_0028C1C0(PLW *wk);
void type04_move_0028C1C0(PLW *wk) {
    PLW *temp_a2;
    s32 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = temp_a2->disp_flags;
    wk->disp_flags = temp_a1;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = temp_a2->sort_prio - 1;
    type04_jmp_tbl__244[wk->routine_0](wk, temp_a1, temp_a2);
}

void type04_int_0028C240(PLW *wk);
void type04_int_0028C240(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    pls29_char_set((s32) wk, 9);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir == 0) {
        wk->pos_x = wk->pos_x - 0x20;
    } else {
        wk->pos_x = wk->pos_x + 0x20;
    }
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type04_mov_0028C340();
void type04_mov_0028C340(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move();
    if ((s8) wk->frm_flags >= 0) {
        if ((temp_s0->routine_0 != ROUTINE_0_MOVE) || (temp_s0->routine_1 != 0) || (temp_s0->routine_2 != 7)) {
            goto block_5;
        }
    } else {
block_5:
        Push_work(wk);
    }
}

extern void (*type05_jmp_tbl__265[])();
void type05_move_0028C3C0(PLW *wk);
void type05_move_0028C3C0(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    wk->disp_flags = temp_a2->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    temp_a1 = temp_a2->obj_prio;
    wk->obj_prio = temp_a1;
    wk->sort_prio = -1;
    type05_jmp_tbl__265[wk->routine_0](wk, temp_a1, temp_a2);
}

void type05_int_0028C440(PLW *wk);
void type05_int_0028C440(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    pls29_char_set((s32) wk, 0xA);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)&wk->alpha = *(V4f *)&temp_s0->alpha;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if ((u8) wk->unk_021 == 0) {
        wk->pos_x += (temp_s0->dir == 0) ? -0x10 : 0x10;
        wk->dir = temp_s0->dir;
    } else {
        wk->pos_x += (temp_s0->dir == 0) ? -0x20 : 0x20;
        wk->dir = temp_s0->dir ^ 1;
    }
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type05_mov_0028C580();
void type05_mov_0028C580(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move();
    if ((s8) wk->frm_flags >= 0) {
        if ((temp_s0->routine_0 != ROUTINE_0_MOVE) || (temp_s0->routine_1 != 0) || (temp_s0->routine_2 != 7)) {
            goto block_5;
        }
    } else {
block_5:
        Push_work(wk);
    }
}

extern void (*type06_jmp_tbl__292[])();
void type06_move_0028C600(PLW *wk);
void type06_move_0028C600(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    wk->disp_flags = temp_a2->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    temp_a1 = temp_a2->obj_prio;
    wk->obj_prio = temp_a1;
    wk->sort_prio = -1;
    type06_jmp_tbl__292[wk->routine_0](wk, temp_a1, temp_a2);
}

extern s8 pls2906_ofs_tbl__297[8];
void type06_int_0028C680(PLW *wk);
void type06_int_0028C680(PLW *wk) {
    PLW *temp_s0;
    u8 temp_a0;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_s0->cd;
    pls29_char_set((s32) wk, 0xB);
    wk->disp_flags = temp_s0->disp_flags;
    *(V4f *)&wk->alpha = *(V4f *)&temp_s0->alpha;
    *(V3f *)&wk->scale_x = *(V3f *)&temp_s0->scale_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    if ((u8) wk->unk_021 < 3) {
        wk->dir = temp_s0->dir;
    } else {
        wk->dir = temp_s0->dir ^ 1;
    }
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (temp_s0->dir == 0) {
        wk->pos_x = wk->pos_x + fptosi((f32) pls2906_ofs_tbl__297[(u8) wk->unk_021] * temp_s0->scale_x);
    } else {
        wk->pos_x = wk->pos_x - fptosi((f32) pls2906_ofs_tbl__297[(u8) wk->unk_021] * temp_s0->scale_x);
    }
    temp_a0 = (u8) wk->unk_021;
    if (temp_a0 & 7) {
        wk->scale_x = temp_s0->scale_x * pls2906_scale_tbl.v_f32[temp_a0];
        wk->scale_y = temp_s0->scale_y * pls2906_scale_tbl.v_f32[(u8) wk->unk_021];
    }
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}


void type06_mov_0028C850(PLW *wk);
void type06_mov_0028C850(PLW *wk) {
    PLW *temp_s0;
    u8 temp_a0;

    temp_s0 = wk->owner;
    ef_char_move();
    temp_a0 = (u8) wk->unk_021;
    if (temp_a0 & 7) {
        wk->scale_x = temp_s0->scale_x * (((f32 *)pls2906_scale_tbl.v_u8)[(temp_a0 & 0xFF)]);
        wk->scale_y = temp_s0->scale_y * (((f32 *)pls2906_scale_tbl.v_u8)[(u8) wk->unk_021]);
    }
    if ((s8) wk->frm_flags < 0) {
        Push_work(wk);
    }
}

extern void (*type07_jmp_tbl__320[])();
void type07_move_0028C8F0(PLW *wk);
void type07_move_0028C8F0(PLW *wk) {
    PLW *temp_a2;
    s32 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = temp_a2->disp_flags;
    wk->disp_flags = temp_a1;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a2 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    wk->obj_prio = 2;
    wk->sort_prio = temp_a2->sort_prio - 1;
    type07_jmp_tbl__320[wk->routine_0](wk, temp_a1, temp_a2);
}

void type07_int_0028C970();
void type07_int_0028C970(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s8 *, 0x22) = 0;
    M2C_FIELD(arg0, s32 *, 0xA0) = (s32) M2C_FIELD(temp_s0, s32 *, 0xA0);
    pls29_char_set((s32) arg0, 0x21);
    M2C_FIELD(arg0, s8 *, 0xA5) = 1;
    M2C_FIELD(arg0, s16 *, 0xA6) = (s16) M2C_FIELD(temp_s0, s16 *, 0xA6);
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (2.0f * M2C_FIELD(temp_s0, f32 *, 0x48));
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (2.0f * M2C_FIELD(temp_s0, f32 *, 0x4C));
    M2C_FIELD(arg0, s8 *, 0x26) = 4;
    M2C_FIELD(arg0, s8 *, 0x27) = 1;
}

void type07_mov_0028CA00();
void type07_mov_0028CA00(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move();
    wk->scale_x = (f32) (2.0f * temp_s0->scale_x);
    wk->scale_y = (f32) (2.0f * temp_s0->scale_y);
    if ((s8) wk->frm_flags < 0) {
        Push_work(wk);
    }
}

extern void (*type08_jmp_tbl__339[])();
void type08_move_0028CA70(PLW *wk);
void type08_move_0028CA70(PLW *wk) {
    struct { s8 p[0x4c]; s64 v; } *fa_wk_4C;
    struct { s8 p[0x60]; s64 v; } *fa_wk_60;
    struct { s8 p[0x68]; s64 v; } *fa_wk_68;
    PLW *temp_a1;

    fa_wk_68 = (void *)wk;
    fa_wk_60 = (void *)wk;
    fa_wk_4C = (void *)wk;
    temp_a1 = wk->owner;
    wk->disp_flags = temp_a1->disp_flags;
    { struct vec4 { f32 x,y,z,w; }; *(struct vec4 *)((u8 *)wk + 0x60) = *(struct vec4 *)((u8 *)temp_a1 + 0x60); }
    { struct vec3 { f32 x,y,z; }; *(struct vec3 *)((u8 *)wk + 0x48) = *(struct vec3 *)((u8 *)temp_a1 + 0x48); }
    wk->obj_prio = temp_a1->obj_prio;
    wk->sort_prio = temp_a1->sort_prio - 1;
    type08_jmp_tbl__339[wk->routine_0](wk, temp_a1);
}

void type08_int_0028CAF0(PLW *wk);
void type08_int_0028CAF0(PLW *wk) {
    PLW *temp_a2;

    temp_a2 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_a2->cd;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
    wk->dir = temp_a2->dir;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_a2->disp_prio;
    pls29_char_set((s32) wk, 0xD);
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type08_mov_0028CB80();
void type08_mov_0028CB80(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move();
    if ((s8) wk->frm_flags >= 0) {
        if ((temp_s0->routine_0 != ROUTINE_0_MOVE) || (temp_s0->routine_1 != 0) || (temp_s0->routine_2 != 7)) {
            goto block_5;
        }
    } else {
block_5:
        Push_work(wk);
    }
}

void type09_move_0028CC00(PLW *wk);
void type09_move_0028CC00(PLW *wk) {
    PLW *temp_a2;
    s16 temp_v1_2;
    s8 temp_v1;
    s32 var_a1;

    temp_a2 = wk->owner;
    if (temp_a2->hitstop2 == 0) {
        temp_v1 = wk->routine_0;
        if (temp_v1 == 0) {
            wk->routine_0 = temp_v1 + 1;
            wk->timer = 0x5A;
        }
        wk->disp_on = 0;
        var_a1 = temp_a2->routine_0;
        if ((var_a1 != 1) || (temp_a2->routine_1 != 0) || (var_a1 = temp_a2->routine_2, (var_a1 != 8)) || (var_a1 = (u16) temp_a2->sp_id, (var_a1 != 9)) || (var_a1 = temp_a2->frm_03, (var_a1 == 2)) || ((u8) temp_a2->unk_190[2] != 0) || (temp_v1_2 = wk->timer - 1, wk->timer = temp_v1_2, ((s16) temp_v1_2 <= 0))) {
            if (M2C_FIELD(Sys, s16 *, 0x11C) <= -1) {
                M2C_FIELD(Sys, s16 *, 0x11C) = 0;
            }
            Push_work();
        }
    }
}

extern void (*type0a_jmp_tbl__376[])();
void type0a_move_0028CCE0(PLW *wk);
void type0a_move_0028CCE0(PLW *wk) {
    struct { s8 p[0x4c]; s64 v; } *fa_wk_4C;
    struct { s8 p[0x60]; s64 v; } *fa_wk_60;
    struct { s8 p[0x68]; s64 v; } *fa_wk_68;
    PLW *temp_a1;

    fa_wk_68 = (void *)wk;
    fa_wk_60 = (void *)wk;
    fa_wk_4C = (void *)wk;
    temp_a1 = wk->owner;
    wk->disp_flags = temp_a1->disp_flags;
    { struct vec4 { f32 x,y,z,w; }; *(struct vec4 *)((u8 *)wk + 0x60) = *(struct vec4 *)((u8 *)temp_a1 + 0x60); }
    { struct vec3 { f32 x,y,z; }; *(struct vec3 *)((u8 *)wk + 0x48) = *(struct vec3 *)((u8 *)temp_a1 + 0x48); }
    wk->obj_prio = temp_a1->obj_prio;
    wk->sort_prio = temp_a1->sort_prio - 1;
    type0a_jmp_tbl__376[wk->routine_0](wk, temp_a1);
}

void type0a_int_0028CD60(PLW *wk);
void type0a_int_0028CD60(PLW *wk) {
    PLW *temp_a2;

    temp_a2 = wk->owner;
    wk->routine_0 += 1;
    wk->disp_on = 1;
    wk->unk_022 = 0;
    wk->cd = temp_a2->cd;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
    wk->dir = temp_a2->dir;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_a2->disp_prio;
    pls29_char_set((s32) wk, 0x12);
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
}

void type0a_mov_0028CDF0(PLW *wk);
void type0a_mov_0028CDF0(PLW *wk) {
    PLW *temp_a2;
    u8 temp_a1;

    temp_a2 = wk->owner;
    if (((s8) wk->frm_flags < 0) || ((u8) temp_a2->unk_190[2] != 0) || (temp_a2->routine_0 != ROUTINE_0_MOVE) || (temp_a2->routine_1 != 0) || (temp_a2->routine_2 != 8)) {
        Push_work(wk);
        return;
    }
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
    if ((temp_a2->hitstop2 == 0) && ((temp_a1 = (u8) wk->unk_021, (temp_a1 == 2)) || (temp_a2->hitstop == 0))) {
        ef_char_move(wk);
    }
}

void pls29_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pls29_ers(PLW *wk) {
    Push_work();
}

static void pls29_char_set(s32 arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), void **, 0xA0), void **, 0x14);
    ef_char_set((PLW *) arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 0xC), arg1);
}
