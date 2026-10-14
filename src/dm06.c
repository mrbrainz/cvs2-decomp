#include "common.h"
#include "plw.h"
void dm06_id11_move();
void dm06_id11_init();
void dm06_id10_init();
void dm06_id03_move();
void dm06_id03_init();
s32 Push_work();
void dm06_id02_move();
void dm06_id01_move();

INCLUDE_ASM("asm/nonmatchings/dm06", Dm06_set);

INCLUDE_ASM("asm/nonmatchings/dm06", get_tbl_num_00168B70);

INCLUDE_ASM("asm/nonmatchings/dm06", get_seq_idx_00168BC0);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_tbl_set);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_pos_set);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_ang_set);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_scl_set);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_mv);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id00);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id00_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id00_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id01);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id01_init);

void dm06_id01_move(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id02);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id02_init);

void dm06_id02_move(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id03);

void dm06_id03_init(PLW *wk) {

}

void dm06_id03_move(PLW *wk) {

}

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id04);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id04_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id04_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id05);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id05_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id05_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id09);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id09_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id09_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0a);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0a_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0a_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0b);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0b_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0c);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0c_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0d);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0d_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0d_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0e);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0e_init);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0e_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0f);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id0f_init);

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
void dm06_id0f_move();
void dm06_id0f_move(PLW *wk) {
    M2C_FIELD(wk, f32 *, 0x30) = (f32) (M2C_FIELD(wk, f32 *, 0x30) + M2C_FIELD(wk, f32 *, 0x54));
}

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id10);

void dm06_id10_init(PLW *wk) {
    dm06_id00_init(wk);
}

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id10_move);

INCLUDE_ASM("asm/nonmatchings/dm06", dm06_id11);

void dm06_id11_init(PLW *wk) {

}

void dm06_id11_move(PLW *wk) {

}
