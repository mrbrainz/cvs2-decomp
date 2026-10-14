#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 ef_zanzo_int();
void ef_zanzo_int01();
s32 Push_work();
void ef_zanzo_ers();

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_set);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_move00);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_move01);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_move02);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_move03);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_move04);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_move05);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_move06);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_move07);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_move08);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_move09);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_move0A);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_int00);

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

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_int08);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_int);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_mov00);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_mov01);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_mov02);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_mov03);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_mov04);

M2C_UNK ef_zanzo_mov();
void ef_zanzo_mov05();
void ef_zanzo_mov05(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s16 *, 0x15A) == 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    ef_zanzo_mov();
}

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_mov06);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_mov07);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_mov08);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_mov09);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_mov0A);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_zanzo_mov);

void ef_zanzo_die();
void ef_zanzo_die(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 0;
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
}

void ef_zanzo_ers(void) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", ef_get_pl_data);

INCLUDE_ASM("asm/nonmatchings/ef_2C4190", init_pl_bak_data);
