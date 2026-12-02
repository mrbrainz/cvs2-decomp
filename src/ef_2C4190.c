#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 ef_zanzo_int();
void ef_zanzo_int01();
s32 Push_work();
void ef_zanzo_ers();

extern void (*ef_zanzo_jmp_tbl__66[])();
extern void (*ef_zanzo_jmp_tbl__74[])();
extern void (*ef_zanzo_jmp_tbl__82[])();
extern void (*ef_zanzo_jmp_tbl__90[])();
extern void (*ef_zanzo_jmp_tbl__98[])();
extern void (*ef_zanzo_jmp_tbl__106[])();
extern void (*ef_zanzo_jmp_tbl__114[])();
extern void (*ef_zanzo_jmp_tbl__122[])();
extern void (*ef_zanzo_jmp_tbl__130[])();
extern void (*ef_zanzo_jmp_tbl__138[])();
extern void (*ef_zanzo_jmp_tbl__146[])();
extern s32 add_tbl__38[];
void ef_zanzo_set(s32 arg0, s32 arg1);
void ef_zanzo_set(s32 arg0, s32 arg1) {
    PLW *wk = (PLW *) arg0;
    struct { s8 p[0x24]; s8 v; } *f24 = (void *) arg0;
    struct { s8 p[0x8e]; u8 v; } *f8e = (void *) arg0;
    s8 temp_v1;
    s32 var_s0;
    void *temp_v0;

    if ((wk->oricom_timer == 0) && (M2C_FIELD(wk, s8 *, 0x1F4) != 1)) {
        var_s0 = 0;
        do {
            temp_v0 = (void *) (Pull_work(0, 0, 0));
            if (temp_v0 == 0) {
                return;
            }
            M2C_FIELD(temp_v0, s32 *, 0x10) = add_tbl__38[arg1];
            M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
            M2C_FIELD(temp_v0, s8 *, 1) = (s8) wk->char_id;
            M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) wk->slot;
            M2C_FIELD(temp_v0, u8 *, 0x8E) = (u8) f8e->v;
            M2C_FIELD(temp_v0, s8 *, 2) = 0;
            M2C_FIELD(temp_v0, s32 *, 0x28) = 0;
            M2C_FIELD(temp_v0, s8 *, 0x23) = var_s0;
            M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
            M2C_FIELD(temp_v0, u8 *, 0x8F) = (u8) wk->strength;
            temp_v1 = wk->groove;
            switch (temp_v1) {
            case -1:
            case 0:
            case 1:
            case 2:
                M2C_FIELD(temp_v0, s8 *, 0x21) = 0;
                break;
            case 3:
            case 4:
            case 5:
                M2C_FIELD(temp_v0, s8 *, 0x21) = 1;
                break;
            }
            M2C_FIELD(temp_v0, s8 *, 0x26) = 4;
            M2C_FIELD(temp_v0, s8 *, 0x27) = 5;
            var_s0++;
            M2C_FIELD(temp_v0, s8 *, 0x24) = (s8) f24->v;
            M2C_FIELD(temp_v0, s8 *, 0x8B) = 1;
        } while (var_s0 < 2);
    }
}

void ef_zanzo_move00();
void ef_zanzo_move00(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_work();
        return;
    }
    ef_zanzo_jmp_tbl__66[M2C_FIELD(arg0, s8 *, 4)]();
}

void ef_zanzo_move01();
void ef_zanzo_move01(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_work();
        return;
    }
    ef_zanzo_jmp_tbl__74[M2C_FIELD(arg0, s8 *, 4)]();
}

void ef_zanzo_move02();
void ef_zanzo_move02(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_work();
        return;
    }
    ef_zanzo_jmp_tbl__82[M2C_FIELD(arg0, s8 *, 4)]();
}

void ef_zanzo_move03();
void ef_zanzo_move03(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_work();
        return;
    }
    ef_zanzo_jmp_tbl__90[M2C_FIELD(arg0, s8 *, 4)]();
}

void ef_zanzo_move04();
void ef_zanzo_move04(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_work();
        return;
    }
    ef_zanzo_jmp_tbl__98[M2C_FIELD(arg0, s8 *, 4)]();
}

void ef_zanzo_move05();
void ef_zanzo_move05(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_work();
        return;
    }
    ef_zanzo_jmp_tbl__106[M2C_FIELD(arg0, s8 *, 4)]();
}

void ef_zanzo_move06();
void ef_zanzo_move06(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_work();
        return;
    }
    ef_zanzo_jmp_tbl__114[M2C_FIELD(arg0, s8 *, 4)]();
}

void ef_zanzo_move07();
void ef_zanzo_move07(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_work();
        return;
    }
    ef_zanzo_jmp_tbl__122[M2C_FIELD(arg0, s8 *, 4)]();
}

void ef_zanzo_move08();
void ef_zanzo_move08(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_work();
        return;
    }
    ef_zanzo_jmp_tbl__130[M2C_FIELD(arg0, s8 *, 4)]();
}

void ef_zanzo_move09();
void ef_zanzo_move09(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_work();
        return;
    }
    ef_zanzo_jmp_tbl__138[M2C_FIELD(arg0, s8 *, 4)]();
}

void ef_zanzo_move0A();
void ef_zanzo_move0A(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s8 *, 1) != M2C_FIELD(arg0, s8 *, 1)) {
        Push_work();
        return;
    }
    ef_zanzo_jmp_tbl__146[M2C_FIELD(arg0, s8 *, 4)]();
}

extern u32 level_col_tbl[];
void ef_zanzo_int00(void *arg0);
void ef_zanzo_int00(void *arg0) {
    struct { s8 p[0x8f]; u8 v; } *f8f = arg0;
    ef_zanzo_int();
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 0x400);
    M2C_FIELD(arg0, f32 *, 0x64) = (f32) ((u32) ((level_col_tbl[f8f->v] >> 16) & 0xFF) / 255.0f);
    M2C_FIELD(arg0, f32 *, 0x68) = (f32) ((u32) ((level_col_tbl[f8f->v] >> 8) & 0xFF) / 255.0f);
    M2C_FIELD(arg0, f32 *, 0x6C) = (f32) ((u32) *(u8 *) &level_col_tbl[f8f->v] / 255.0f);
}

void ef_zanzo_int01(void) {
    ef_zanzo_int();
}

void ef_zanzo_int05();
void ef_zanzo_int05(void *arg0) {
    ef_zanzo_int();
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 0x400);
    M2C_FIELD(arg0, s32 *, 0x64) = 0;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F2DADAE;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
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
void ef_zanzo_int06();
void ef_zanzo_int06(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1C) = 0x1E;
    ef_zanzo_int();
}

void ef_zanzo_int07();
void ef_zanzo_int07(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1C) = 8;
    ef_zanzo_int();
}

void ef_zanzo_int08(void *arg0);
void ef_zanzo_int08(void *arg0) {
    ef_zanzo_int();
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 0x400);
    M2C_FIELD(arg0, f32 *, 0x64) = (f32) ((u32) ((level_col_tbl[1] >> 16) & 0xFF) / 255.0f);
    M2C_FIELD(arg0, f32 *, 0x68) = (f32) ((u32) ((level_col_tbl[1] >> 8) & 0xFF) / 255.0f);
    M2C_FIELD(arg0, f32 *, 0x6C) = (f32) ((u32) (u8) level_col_tbl[1] / 255.0f);
}

void init_pl_bak_data(u16 pl, s32 dt);
s32 ef_zanzo_int(arg0)
    PLW *arg0;
{
    extern struct { s32 n; s32 b; s32 c; } dt_tbl[];
    struct zv3 { f32 x; f32 y; f32 z; };
    PLW *own;

    own = arg0->owner;
    arg0->routine_0++;
    arg0->routine_1 = 0;
    arg0->cd = own->cd;
    arg0->frame = own->frame;
    arg0->frm_sprite = own->frm_sprite;
    M2C_FIELD(arg0, struct zv3 *, 0x3C) = M2C_FIELD(own, struct zv3 *, 0x3C);
    arg0->disp_flags = 0x20;
    arg0->alpha = *(f32 *)(arg0->unk_023 * 4 + (s32)((f32 *)&dt_tbl->b + arg0->unk_020 * 3));
    M2C_FIELD(arg0, struct zv3 *, 0x48) = M2C_FIELD(own, struct zv3 *, 0x48);
    M2C_FIELD(arg0, s8 *, 0xA5) = 1;
    arg0->disp_prio = own->disp_prio;
    arg0->dir = own->dir;
    arg0->frm_time = (2 - arg0->unk_023) * dt_tbl[arg0->unk_020].n;
    arg0->disp_on = 0;
    init_pl_bak_data(own->slot, arg0->unk_020);
}

static void ef_zanzo_mov();
void ef_zanzo_mov00(s32 a0) {
    s8 temp_a1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    if ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 0) || (temp_a1 = M2C_FIELD(temp_a2, s8 *, 6), (temp_a1 != 8))) {
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        M2C_FIELD(a0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov(a0, (s32) temp_a1, (s32) temp_a2);
}

static void ef_zanzo_mov();
void ef_zanzo_mov01(s32 a0, s32 a1) {
    s8 temp_a1;
    void *temp_a3;

    temp_a3 = M2C_FIELD(a0, void **, 0x18);
    if ((M2C_FIELD(temp_a3, s8 *, 4) != 1) || (M2C_FIELD(temp_a3, s8 *, 5) != 0) || (temp_a1 = M2C_FIELD(temp_a3, s8 *, 6), (temp_a1 != 3)) || (M2C_FIELD(temp_a3, s8 *, 7) != 1)) {
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        M2C_FIELD(a0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov(a0, (s32) temp_a1, 1, (s32) temp_a3);
}

static void ef_zanzo_mov();
void ef_zanzo_mov02(s32 a0) {
    s8 temp_a1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    if ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 0) || (temp_a1 = M2C_FIELD(temp_a2, s8 *, 6), (temp_a1 != 0xA))) {
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        M2C_FIELD(a0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov(a0, (s32) temp_a1, (s32) temp_a2);
}

static void ef_zanzo_mov();
void ef_zanzo_mov03(s32 a0) {
    s8 temp_a1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    if ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 0) || (temp_a1 = M2C_FIELD(temp_a2, s8 *, 6), (temp_a1 != 7))) {
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        M2C_FIELD(a0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov(a0, (s32) temp_a1, (s32) temp_a2);
}

static void ef_zanzo_mov();
void ef_zanzo_mov04(void *arg0) {
    s8 temp_a2;
    s8 var_a1;
    void *temp_a3;

    temp_a3 = M2C_FIELD(arg0, void **, 0x18);
    if ((M2C_FIELD(temp_a3, u8 *, 0x186) != 4) || (temp_a2 = M2C_FIELD(temp_a3, s8 *, 7), ((temp_a2 < 3) != 0)) || (temp_a2 >= 6) || ((var_a1 = 1, (M2C_FIELD(temp_a3, s8 *, 4) == 1)) && (M2C_FIELD(temp_a3, s8 *, 5) == 1) && (var_a1 = M2C_FIELD(temp_a3, s8 *, 6), (var_a1 == 2)) && (temp_a2 == 0))) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov((s32) arg0);
}

static void ef_zanzo_mov();
void ef_zanzo_mov05();
void ef_zanzo_mov05(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s16 *, 0x15A) == 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov();
}

void ef_zanzo_mov06();
void ef_zanzo_mov06(s32 a0) {
    s8 temp_a1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    if ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 0) || (temp_a1 = M2C_FIELD(temp_a2, s8 *, 6), (temp_a1 != 7))) {
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        M2C_FIELD(a0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov(a0, (s32) temp_a1, (s32) temp_a2);
}

void ef_zanzo_mov07();
void ef_zanzo_mov07(s32 a0) {
    s16 temp_v1;
    s8 temp_a1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    if ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 0) || (temp_a1 = M2C_FIELD(temp_a2, s8 *, 6), (temp_a1 != 0xE)) || (temp_v1 = M2C_FIELD(a0, s16 *, 0x1C) - 1, M2C_FIELD(a0, s16 *, 0x1C) = temp_v1, ((s16) temp_v1 < 0))) {
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        M2C_FIELD(a0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov(a0, (s32) temp_a1, (s32) temp_a2);
}

void ef_zanzo_mov08();
void ef_zanzo_mov08(s32 a0) {
    s16 temp_a1;
    s16 temp_v1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    if ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 0) || (M2C_FIELD(temp_a2, s8 *, 6) != 7) || (temp_a1 = M2C_FIELD(a0, s16 *, 0xB4), temp_v1 = M2C_FIELD(temp_a2, s16 *, 0x1E), (temp_a1 == temp_v1)) || (temp_v1 == 0) || (M2C_FIELD(temp_a2, s16 *, 0x15A) != 0)) {
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        M2C_FIELD(a0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov(a0, (s32) temp_a1, (s32) temp_a2);
}

void ef_zanzo_mov09();
void ef_zanzo_mov09(s32 a0) {
    s8 temp_a1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    if ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 0) || (temp_a1 = M2C_FIELD(temp_a2, s8 *, 6), (temp_a1 != 9))) {
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        M2C_FIELD(a0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov(a0, (s32) temp_a1, (s32) temp_a2);
}

void ef_zanzo_mov0A();
void ef_zanzo_mov0A(s32 a0) {
    s8 temp_a1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    if ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 0) || (temp_a1 = M2C_FIELD(temp_a2, s8 *, 6), (temp_a1 != 0x13))) {
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        M2C_FIELD(a0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov(a0, (s32) temp_a1, (s32) temp_a2);
}

typedef struct { f32 x, y, z; } ZV3f;
static void ef_get_pl_data(PLW *wk);
static void ef_zanzo_mov(arg0)
PLW *arg0;
{
    PLW *temp_a1;
    s8 temp_v0;

    temp_a1 = arg0->owner;
    temp_v0 = arg0->frm_time - 1;
    arg0->frm_time = temp_v0;
    if (temp_v0 < 0) {
        arg0->disp_on = temp_a1->disp_on;
        arg0->frm_time = -1;
    }
    arg0->obj_prio = temp_a1->obj_prio;
    arg0->sort_prio = temp_a1->sort_prio + 1;
    *(ZV3f *)&arg0->scale_x = *(ZV3f *)&temp_a1->scale_x;
    ef_get_pl_data(arg0);
}

void ef_zanzo_die();
void ef_zanzo_die(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 0;
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
}

void ef_zanzo_ers(void) {
    Push_work();
}

typedef struct PB { s16 x, y, z, d; struct PB *next; } PB;
extern PB *pl_bak_ptr[][2];
static void ef_get_pl_data(PLW *wk) {
    PLW *own = wk->owner;
    u16 p = own->slot;
    if (wk->unk_023 == 0) {
        pl_bak_ptr[p & 0xFFFF][wk->unk_023]->x = own->pos_x;
        pl_bak_ptr[p & 0xFFFF][wk->unk_023]->y = own->pos_y;
        pl_bak_ptr[p & 0xFFFF][wk->unk_023]->z = own->frm_sprite;
        pl_bak_ptr[p & 0xFFFF][wk->unk_023]->d = own->dir;
    }
    pl_bak_ptr[p & 0xFFFF][wk->unk_023] = pl_bak_ptr[p & 0xFFFF][wk->unk_023]->next;
    wk->pos_x = pl_bak_ptr[p & 0xFFFF][wk->unk_023]->x;
    wk->pos_y = pl_bak_ptr[p & 0xFFFF][wk->unk_023]->y;
    wk->frm_sprite = pl_bak_ptr[p & 0xFFFF][wk->unk_023]->z;
    wk->dir = *(s8 *)&pl_bak_ptr[p & 0xFFFF][wk->unk_023]->d;
}

void *memset(void *, s32, u32);
extern struct { s32 n; s32 b; s32 c; } dt_tbl[];
extern PB pl_bak_tbl[2][24];

void init_pl_bak_data(u16 pl, s32 dt) {
    PB *tbl;
    s32 n;
    s32 i;

    tbl = pl_bak_tbl[pl];
    memset(tbl, 0, sizeof(pl_bak_tbl[0]));
    n = dt_tbl[dt].n;
    for (i = 0; i < n * 2 - 1; i++) {
        tbl[i].next = &tbl[i + 1];
    }
    pl_bak_tbl[pl][n * 2 - 1].next = tbl;
    for (i = 0; i < 2; i++) {
        pl_bak_ptr[pl][i] = &tbl[n * i];
    }
}

