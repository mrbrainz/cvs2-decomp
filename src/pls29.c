#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*type02_mov_tbl__177[])();
void type02_mov_0028BCC0();
void pls29_die();
s32 Push_work();
void pls29_ers();

void pls29_move();
s32 pls29_set();
s32 pls29_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls29_move;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0xA5) = 1;
        M2C_FIELD(temp_v0, s16 *, 0xA6) = (s16) M2C_FIELD(arg0, s16 *, 0xA6);
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(temp_v0, s8 *, 0x8B) = (s8) (arg0->unk_044[0x47] - 1);
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/pls29", ef_delshl29_set);

INCLUDE_ASM("asm/nonmatchings/pls29", pls29_move);

INCLUDE_ASM("asm/nonmatchings/pls29", type00_move_0028B280);

INCLUDE_ASM("asm/nonmatchings/pls29", type00_int_0028B300);

INCLUDE_ASM("asm/nonmatchings/pls29", type00_mov_0028B3E0);

INCLUDE_ASM("asm/nonmatchings/pls29", type01_move_0028B480);

INCLUDE_ASM("asm/nonmatchings/pls29", type01_int_0028B520);

INCLUDE_ASM("asm/nonmatchings/pls29", type01_mov_0028B610);

INCLUDE_ASM("asm/nonmatchings/pls29", ty01_m00_0028B6D0);

INCLUDE_ASM("asm/nonmatchings/pls29", ty01_m01_0028B7B0);

INCLUDE_ASM("asm/nonmatchings/pls29", ty01_m02);

INCLUDE_ASM("asm/nonmatchings/pls29", type02_move_0028B900);

INCLUDE_ASM("asm/nonmatchings/pls29", type02_int_0028B980);

INCLUDE_ASM("asm/nonmatchings/pls29", type02_target_set);

void type02_mov_0028BCC0(PLW *wk) {
    type02_mov_tbl__177[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls29", ty02_m00_0028BCE0);

void ty02_m01_0028BDC0();
void ty02_m01_0028BDC0(PLW *wk) {
    u8 *temp_s0;

    temp_s0 = wk->owner->unk_3C0;
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_005 += 1;
        M2C_FIELD(wk, s16 *, 0x1C) = 0xB4;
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
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) (M2C_FIELD(wk, s16 *, 0x1C) - 1);
}

INCLUDE_ASM("asm/nonmatchings/pls29", type03_move_0028BE30);

INCLUDE_ASM("asm/nonmatchings/pls29", type03_int_0028BEB0);

void type03_mov_0028BFA0();
void type03_mov_0028BFA0(PLW *wk) {
    PLW *temp_s1;

    temp_s1 = wk->owner;
    if ((u8) temp_s1->unk_190[2] != 0) {
        Push_work();
        return;
    }
    type03_pos_set(wk);
    ef_char_move(wk);
    if (temp_s1->frame->unk_0B[1] != wk->unk_01C[6]) {
        wk->unk_004 += 1;
        M2C_FIELD(wk, s16 *, 0x1C) = 8;
        M2C_FIELD(wk, s16 *, 0x1E) = 8;
        type03_die(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls29", type03_die);

INCLUDE_ASM("asm/nonmatchings/pls29", type03_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls29", type04_move_0028C1C0);

INCLUDE_ASM("asm/nonmatchings/pls29", type04_int_0028C240);

void type04_mov_0028C340();
void type04_mov_0028C340(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move();
    if ((s8) wk->frm_flags >= 0) {
        if ((temp_s0->unk_004 != 1) || (temp_s0->unk_005 != 0) || (temp_s0->unk_006 != 7)) {
            goto block_5;
        }
    } else {
block_5:
        Push_work(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls29", type05_move_0028C3C0);

INCLUDE_ASM("asm/nonmatchings/pls29", type05_int_0028C440);

void type05_mov_0028C580();
void type05_mov_0028C580(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move();
    if ((s8) wk->frm_flags >= 0) {
        if ((temp_s0->unk_004 != 1) || (temp_s0->unk_005 != 0) || (temp_s0->unk_006 != 7)) {
            goto block_5;
        }
    } else {
block_5:
        Push_work(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls29", type06_move_0028C600);

INCLUDE_ASM("asm/nonmatchings/pls29", type06_int_0028C680);

INCLUDE_ASM("asm/nonmatchings/pls29", type06_mov_0028C850);

INCLUDE_ASM("asm/nonmatchings/pls29", type07_move_0028C8F0);

void pls29_char_set(s32, s32);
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
    M2C_FIELD(wk, f32 *, 0x48) = (f32) (2.0f * M2C_FIELD(temp_s0, f32 *, 0x48));
    M2C_FIELD(wk, f32 *, 0x4C) = (f32) (2.0f * M2C_FIELD(temp_s0, f32 *, 0x4C));
    if ((s8) wk->frm_flags < 0) {
        Push_work(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls29", type08_move_0028CA70);

INCLUDE_ASM("asm/nonmatchings/pls29", type08_int_0028CAF0);

void type08_mov_0028CB80();
void type08_mov_0028CB80(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move();
    if ((s8) wk->frm_flags >= 0) {
        if ((temp_s0->unk_004 != 1) || (temp_s0->unk_005 != 0) || (temp_s0->unk_006 != 7)) {
            goto block_5;
        }
    } else {
block_5:
        Push_work(wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls29", type09_move_0028CC00);

INCLUDE_ASM("asm/nonmatchings/pls29", type0a_move_0028CCE0);

INCLUDE_ASM("asm/nonmatchings/pls29", type0a_int_0028CD60);

INCLUDE_ASM("asm/nonmatchings/pls29", type0a_mov_0028CDF0);

void pls29_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pls29_ers(PLW *wk) {
    Push_work();
}

void pls29_char_set(s32 arg0, s32 arg1) {
    u8 *temp_v1;

    temp_v1 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), void **, 0xA0), void **, 0x14);
    ef_char_set((PLW *) arg0, temp_v1 + M2C_FIELD(temp_v1, s32 *, 0xC), arg1);
}
