#include "common.h"
#include "plw.h"
#include "m2c.h"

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
s32 AutoSaveInit();
s32 AutoSaveInit(void) {
    Sys->unk_000[6] = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    M2C_FIELD(Sys, s16 *, 8) = 0;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/ave", Ave_SifCallRpc);

extern u8 SifRPCBuffer[];
s16 Ave_TcpInitialize();
s16 Ave_TcpInitialize(void) {
    Ave_SifCallRpc(5, 0x20, 0x20);
    return M2C_FIELD(SifRPCBuffer, s16 *, 0x18);
}

extern u8 SifRPCBuffer[];
s16 Ave_TcpTerminate();
s16 Ave_TcpTerminate(void) {
    Ave_SifCallRpc(6, 0x20, 0x20);
    return M2C_FIELD(SifRPCBuffer, s16 *, 0x18);
}

INCLUDE_ASM("asm/nonmatchings/ave", Ave_TcpOpen);

s16 Ave_TcpClose(s16 arg0);
s16 Ave_TcpClose(s16 arg0) {
    M2C_FIELD(SifRPCBuffer, s16 *, 0x1C) = arg0;
    Ave_SifCallRpc(0xB, 0x22, 0x20);
    return M2C_FIELD(SifRPCBuffer, s16 *, 0x18);
}

INCLUDE_ASM("asm/nonmatchings/ave", Ave_TcpStat);

INCLUDE_ASM("asm/nonmatchings/ave", Ave_TcpSend);

INCLUDE_ASM("asm/nonmatchings/ave", Ave_TcpRecv);

extern u8 SifRPCBuffer[];
s16 Ave_PppInit();
s16 Ave_PppInit(void) {
    Ave_SifCallRpc(0x1F, 0x20, 0x20);
    return M2C_FIELD(SifRPCBuffer, s16 *, 0x18);
}

extern u8 SifRPCBuffer[];
s64 Ave_PppDisp();
s64 Ave_PppDisp(void) {
    Ave_SifCallRpc(0x20, 0x20, 0x20);
    return (s64) M2C_FIELD(SifRPCBuffer, s16 *, 0x18);
}

INCLUDE_ASM("asm/nonmatchings/ave", Ave_PppStart);

extern u8 SifRPCBuffer[];
s64 Ave_PppFinish();
s64 Ave_PppFinish(void) {
    Ave_SifCallRpc(0x22, 0x20, 0x20);
    return (s64) M2C_FIELD(SifRPCBuffer, s16 *, 0x18);
}

INCLUDE_ASM("asm/nonmatchings/ave", Ave_PppStatus);

M2C_UNK Ave_SifCallRpc(M2C_UNK, M2C_UNK, M2C_UNK);
s16 Ave_DnsInit(s32 arg0, s32 arg1, s32 arg2);
s16 Ave_DnsInit(s32 arg0, s32 arg1, s32 arg2) {
    struct { s8 p[0x100]; s32 v; } *fa_temp_s0_100;
    struct { s8 p[0x104]; s32 v; } *fa_temp_s0_104;
    u8 *temp_s0;
    u32 buffer;

    buffer = (u32)SifRPCBuffer;
    buffer += 0x1C;
    temp_s0 = (u8 *)buffer;

    fa_temp_s0_104 = (void *)temp_s0;
    fa_temp_s0_100 = (void *)temp_s0;
    if (arg0 != 0) {
        strcpy((s32 *)temp_s0, arg0);
    } else {
        *temp_s0 = 0;
    }
    fa_temp_s0_100->v = arg1;
    fa_temp_s0_104->v = arg2;
    Ave_SifCallRpc(0x38, 0x128, 0x20);
    return M2C_FIELD(SifRPCBuffer, s16 *, 0x18);
}

extern u8 SifRPCBuffer[];
s16 Ave_DnsDisp();
s16 Ave_DnsDisp(void) {
    Ave_SifCallRpc(0x39, 0x20, 0x20);
    return M2C_FIELD(SifRPCBuffer, s16 *, 0x18);
}

M2C_UNK strncpy(void *, s32, M2C_UNK);
extern u8 SifRPCBuffer[];
s16 Ave_DnsGetTicket();
s16 Ave_DnsGetTicket(s32 arg0) {
    void *temp_s0;

    temp_s0 = (u8 *)SifRPCBuffer + 0x1C;
    strncpy(temp_s0, arg0, 0x200);
    M2C_FIELD(temp_s0, s8 *, 0x1FF) = 0;
    Ave_SifCallRpc(0x3A, 0x220, 0x20);
    return M2C_FIELD((void *)SifRPCBuffer, s16 *, 0x18);
}

s16 Ave_DnsLookUp(s16 arg0, s32 *arg1);
s16 Ave_DnsLookUp(s16 arg0, s32 *arg1) {
    M2C_FIELD((void *)SifRPCBuffer, s16 *, 0x1C) = arg0;
    Ave_SifCallRpc(0x3C, 0x28, 0x28);
    *arg1 = M2C_FIELD(((u8 *)SifRPCBuffer + 0x1C), s32 *, 4);
    return M2C_FIELD((void *)SifRPCBuffer, s16 *, 0x18);
}
