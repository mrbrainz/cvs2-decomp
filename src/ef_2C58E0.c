#include "common.h"
#include "plw.h"
#include "m2c.h"

void ef_nagenuke_public(s32, s32, s32, s32);
void ef_nagenuke_set();
void ef_nagenuke_set(s32 arg0, s32 arg1, s32 arg2) {
    ef_nagenuke_public(arg0, arg1, arg2, 0);
    ef_nagenuke_public(arg0, arg1, arg2, 1);
}

INCLUDE_ASM("asm/nonmatchings/ef_2C58E0", ef_nagenuke_public);

INCLUDE_ASM("asm/nonmatchings/ef_2C58E0", ef_nagenuke_move);

INCLUDE_ASM("asm/nonmatchings/ef_2C58E0", ef_blocking_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C58E0", ef_blocking_move);

INCLUDE_ASM("asm/nonmatchings/ef_2C58E0", ef_power_max_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C58E0", ef_power_max_move);

INCLUDE_ASM("asm/nonmatchings/ef_2C58E0", ef_tame_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C58E0", ef_tame_move);

extern struct { s16 x; s16 y; } pl_tame_pos_tbl[];
static void ef_tame_pos_set(void *arg0);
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
void ef_gcancel_set();
void ef_gcancel_set(void *a0) {
    ef_pgcancel2_set(a0, (void *) M2C_FIELD(a0, s16 *, 0x24C), (void *) M2C_FIELD(a0, s16 *, 0x24E));
}

INCLUDE_ASM("asm/nonmatchings/ef_2C58E0", ef_pgcancel_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C58E0", ef_pgcancel2_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C58E0", ef_gcancel_move);
