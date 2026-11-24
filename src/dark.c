#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_hitck();
void dark_ers();

void *Pull_hitck(M2C_UNK, M2C_UNK, M2C_UNK);
static void dark_move(void *arg0);
void darkness_set();
void darkness_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_hitck(0, 0x80, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))dark_move;
        temp_v0->owner = arg0;
        temp_v0->unk_0AF = (s8) M2C_FIELD(arg0, s8 *, 0xAF);
        temp_v0->unk_15A = (s16) M2C_FIELD(arg0, s16 *, 0x15A);
        temp_v0->unk_15C = (u8) M2C_FIELD(arg0, u8 *, 0x15C);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 1;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_000 = 1;
        M2C_FIELD(temp_v0, s8 *, 0x14A) = 1;
        temp_v0->unk_024 = 2;
    }
}

extern void (*dark_jmp_tbl__44[])(void *);
static void dark_move(void *arg0) {
    u8 *s0 = (u8 *)arg0;
    u8 *a1 = *(u8 **)((u8 *)arg0 + 0x18);

    if (*(s8 *)(a1 + 1) != *(s8 *)(s0 + 1) ||
        *(s8 *)(a1 + 6) != 8 ||
        *(u16 *)(a1 + 0x200) != 6) {
        Push_hitck(s0);
    } else {
        dark_jmp_tbl__44[*(s8 *)(s0 + 4)](s0);
        *(u32 *)(s0 + 0x178) = *(u32 *)(s0 + 0x174);
    }
}

static void dark_set_pos(void *arg0);
void dark_int(PLW *wk);
void dark_int(PLW *wk) {
    PLW *ow;

    ow = wk->owner;
    wk->unk_004++;
    wk->dir = ow->dir;
    wk->cd = ow->cd;
    wk->frame = ow->frame;
    wk->frm_sprite = ow->frm_sprite;
    pshl_tbl_set(wk, 1);
    wk->unk_022 = wk->frame->atk_idx;
    dark_set_pos(wk);
    wk->disp_flags = 0;
    wk->scale_z = 1.0f;
    wk->scale_y = 1.0f;
    wk->scale_x = 1.0f;
    wk->alpha = 0.0f;
    *(struct vec3 { f32 x, y, z; } *)&wk->unk_048 = *(struct vec3 *)&ow->unk_048;
    M2C_FIELD(wk, s8 *, 0xA5) = 1;
    wk->disp_prio = ow->disp_prio;
    M2C_FIELD(wk, s8 *, 0xA9) = 0x10;
    M2C_FIELD(wk, s8 *, 0xA8) = 0x10;
    M2C_FIELD(wk, s8 *, 0xAB) = 0x10;
    M2C_FIELD(wk, s8 *, 0xAA) = 0x10;
    wk->unk_026 = 4;
    wk->unk_027 = 5;
    M2C_FIELD(wk, s8 *, 0x154) = 0;
    wk->unk_155 = 0;
    wk->unk_156 = 0;
}

void *darkness_eff_set(void *arg0, void *arg1, s8 arg2);
void dark_mov(PLW *wk);
void dark_mov(PLW *wk) {
    PLW *ow;
    u8 *p;

    ow = wk->owner;
    wk->unk_14C = 0;
    p = ow->unk_3C0;
    switch (wk->unk_006) {
    case 0:
        wk->unk_006++;
        wk->timer2 = 0;
        wk->unk_002 = 1;
        /* fallthrough */
    case 1:
        wk->disp_flags = 0x20;
        wk->alpha = (f32)wk->timer2 / 40.0f;
        wk->timer2++;
        if (wk->timer2 >= 0x28) {
            wk->unk_006++;
        }
        break;
    case 2:
        if (ow->frm_02 != 0) {
            wk->unk_006++;
            if (((s8 *)p)[0xC] == 0x1D) {
                darkness_eff_set(wk, ow, 0);
            } else {
                darkness_eff_set(wk, ow, 1);
            }
        }
        break;
    case 3:
        if (((s8 *)p)[0xD] == 0) {
            wk->unk_006++;
            wk->timer2 = 0x14;
        }
        break;
    case 4:
        wk->disp_flags = 0x20;
        wk->alpha = (f32)wk->timer2 / 20.0f;
        wk->timer2--;
        if (wk->timer2 <= 0) {
            wk->unk_002 = 0;
            wk->unk_004++;
        }
        break;
    }
    wk->frame = ow->frame;
    wk->frm_sprite = ow->frm_sprite;
    dark_set_pos(wk);
    if (wk->unk_022 != wk->frame->atk_idx) {
        wk->unk_000 = 1;
        wk->unk_022 = wk->frame->atk_idx;
    }
}

static void dark_set_pos(void *arg0) {
    void *temp_a2;
    void *temp_a1p;
    s16 temp_a1;
    s32 diff;

    temp_a2 = M2C_FIELD(arg0, void **, 0x18);
    temp_a1p = M2C_FIELD(temp_a2, void **, 0x3B0);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) (M2C_FIELD(temp_a2, s8 *, 0xA4) ^ 1);
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) M2C_FIELD(temp_a2, s16 *, 0x42);
    temp_a1 = M2C_FIELD(temp_a1p, s16 *, 0x3E);
    diff = (s16) (M2C_FIELD(temp_a2, s16 *, 0x3E) - temp_a1);
    M2C_FIELD(arg0, s16 *, 0x3E) = (s16) (temp_a1 - diff);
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
void dark_die();
void dark_die(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 0;
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
}

void dark_ers(void) {
    Push_hitck();
}
