#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 plmemRegisterAlign(void *arg0, s32 arg1, s32 arg2);

void Set_Interface_Type(void *arg0, s32 arg1);
void Set_Interface_Type(void *arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 & 0xFF;
    switch (temp_a1) {                              /* irregular */
    case 0x0:
        M2C_FIELD(arg0, u16 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 1) = 0;
block_19:;
        break;
    case 0x63:
        M2C_FIELD(arg0, u16 *, 2) = 8;
        M2C_FIELD(arg0, s8 *, 1) = 0;
        goto block_19;
    case 0x41:
        M2C_FIELD(arg0, u16 *, 2) = 1;
        M2C_FIELD(arg0, s8 *, 1) = 0;
        goto block_19;
    case 0x73:
        M2C_FIELD(arg0, u16 *, 2) = 1;
        M2C_FIELD(arg0, s8 *, 1) = 0x60;
        return;
    case 0x79:
        M2C_FIELD(arg0, u16 *, 2) = 1;
        M2C_FIELD(arg0, s8 *, 1) = 0x73;
        return;
    case 0x53:
    case 0x23:
    default:
        M2C_FIELD(arg0, u16 *, 2) = 0x8000;
        M2C_FIELD(arg0, s8 *, 1) = 0;
        goto block_19;
    }
}

typedef struct { s16 x; s16 y; s16 mag; s16 ang; f32 rad; } STK;
s32 fptosi(f32);
s32 atan2(s32, s32);
s32 dpadd(s32, s32);
f32 dptofp(s32);
s16 dptoli(s32);
s32 litodp(s32);
s32 sqrt(s32);
void update_pad_stick_dir(STK *p, s16 arg1);
void update_pad_stick_dir(STK *p, s16 arg1) {
    f32 f;
    s32 a;
    s32 b;
    s32 c;
    s16 y;
    s16 x;

    y = p->y;
    x = p->x;
    if ((y | x) == 0) {
        f = 0.0f;
    } else {
        a = litodp(-y);
        f = dptofp(atan2(a, litodp(x)));
        if (f < 0.0f) {
            f += 6.2831855f;
        }
    }
    p->rad = f;
    p->ang = fptosi(360.0f * (p->rad / 6.2831855f));
    a = litodp(p->x * p->x);
    b = litodp(p->y * p->y);
    p->mag = dptoli(sqrt(dpadd(a, b)));
    if (p->mag > 0x7F) {
        p->mag = 0x7F;
    }
    if (p->mag < arg1) {
        p->x = 0;
        p->y = 0;
        p->rad = 0.0f;
        p->ang = 0;
        p->mag = 0;
    }
}

extern u8 ps2lever_analog_to_digital[];
u8 lever_analog_to_digital(s16 arg0, s16 arg1);
u8 lever_analog_to_digital(s16 arg0, s16 arg1) {
    s32 var_v0;
    s32 var_v0_2;

    var_v0_2 = (arg1 + 0x7F) / 32;
    var_v0 = (arg0 + 0x7F) / 32;
    return *(var_v0 + (ps2lever_analog_to_digital + (var_v0_2 * 8)));
}

s32 fmsInitialize(void *arg0, s32 arg1, u32 arg2, s32 arg3);
s32 fmsInitialize(void *arg0, s32 arg1, u32 arg2, s32 arg3) {
    s32 temp_a3;
    s32 temp_t0;
    s32 tmp;

    tmp = arg2 + arg3 - 1;
    arg2 = ~(arg3 - 1) & tmp;
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 0x14) = arg3;
    temp_t0 = M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (~(temp_t0 - 1) & ((M2C_FIELD(arg0, s32 *, 0) + temp_t0) - 1));
    temp_a3 = M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(arg0, s32 *, 8) = (s32) (~(temp_a3 - 1) & ((temp_a3 + (M2C_FIELD(arg0, s32 *, 0) + arg2)) - 1));
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 8);
    return 1;
}

typedef struct { u32 x0, x4, x8, xc, x10, x14; } FMS_HEAP;
u32 fmsAllocMemory(FMS_HEAP *heap, s32 size, s32 top);
u32 fmsAllocMemory(FMS_HEAP *heap, s32 size, s32 top) {
    s32 align;
    u32 cur;
    u32 next;

    align = heap->x14;
    cur = heap->xc;
    size = ~(align - 1) & (size + align - 1);
    next = cur + size;
    if (heap->x10 < next) {
        return 0;
    }
    if (top != 0) {
        heap->x10 -= size;
        return heap->x10;
    }
    heap->xc = next;
    return cur;
}

typedef struct { s32 pad[3]; s32 frame[1]; } FMS_UNK;
s32 fmsGetFrame(FMS_UNK *arg0, s32 arg1, s32 *arg2);
s32 fmsGetFrame(FMS_UNK *arg0, s32 arg1, s32 *arg2) {
    arg2[0] = arg0->frame[arg1];
    arg2[1] = arg1;
    return 1;
}

typedef struct { s32 pad[3]; s32 frame[1]; } FMS_REL_UNK;
void fmsReleaseFrame(FMS_REL_UNK *arg0, s32 *arg1);
void fmsReleaseFrame(FMS_REL_UNK *arg0, s32 *arg1) {
    arg0->frame[arg1[1]] = arg1[0];
}

s32 plmemGetFreeSpace();
typedef struct { u32 x0, x4, x8, xc, x10, x14, x18; } Pool;
s32 plmemCompact(void *arg0);
void *plmemTemporaryUse(Pool *pool, u32 size);
void *plmemTemporaryUse(Pool *pool, u32 size) {
    u32 align = pool->x18;
    { u32 sum = size + align; u32 mask = align; --mask; size = ~mask & (sum - 1); }
    if (plmemGetFreeSpace(pool) < size) {
        plmemCompact(pool);
        align = pool->x18;
        size = ~(align - 1) & (size + align - 1);
        if (plmemGetFreeSpace(pool) < size) return 0;
    }
    if (pool->xc)
        return (void *)(pool->x14 + pool->x4 - size);
    return (void *)(pool->x14 - pool->x4);
}

s32 plmemGetFreeSpace(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0xC) != 0) {
        return (M2C_FIELD(arg0, s32 *, 0x14) + M2C_FIELD(arg0, s32 *, 4)) - M2C_FIELD(arg0, s32 *, 0x10);
    }
    return M2C_FIELD(arg0, s32 *, 0x10) - (M2C_FIELD(arg0, s32 *, 0x14) - M2C_FIELD(arg0, s32 *, 4));
}

M2C_UNK plMemset(s32, M2C_UNK, s32);
void plmemInit(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void plmemInit(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u32 n;
    M2C_FIELD(arg0, s32 *, 0) = arg2;
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    n = arg2;
    plMemset(arg1, 0, n * 0x10);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (arg4 - n * 2);
    M2C_FIELD(arg0, s32 *, 0xC) = arg6;
    M2C_FIELD(arg0, s32 *, 0x18) = arg5;
    if (arg6 != 0) {
        M2C_FIELD(arg0, s32 *, 0x14) = (s32) (~(arg5 - 1) & ((arg5 + (arg3 + n * 2)) - 1));
        M2C_FIELD(arg0, s32 *, 0x10) = M2C_FIELD(arg0, s32 *, 0x14);
    } else {
        M2C_FIELD(arg0, s32 *, 0x14) = (s32) (~(arg5 - 1) & ((arg3 + arg4) - n * 2));
        M2C_FIELD(arg0, s32 *, 0x10) = M2C_FIELD(arg0, s32 *, 0x14);
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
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
s32 plmemRegister();
s32 plmemRegister(void *a0, void *a1) {
    return plmemRegisterAlign(a0, (s32)a1, (s32)M2C_FIELD(a0, void **, 0x18));
}

typedef struct { s32 addr; s32 size; s32 unk8; s32 xc; } PMEnt;
typedef struct { s32 n; s32 x4; PMEnt *ent; s32 dir; s32 cur; s32 x14; s32 x18; s32 tot; } PMPool;
s32 plmemRegisterAlign(void *arg0, s32 arg1, s32 arg2) {
    PMPool *p = arg0;
    s32 i;
    s32 t;
    if (p->dir != 0) {
        t = p->cur + arg1;
        if ((u32) (t + arg2) >= (u32) (p->x14 + p->x4)) {
            return 0;
        }
    } else {
        if ((u32) (p->cur - arg1 - arg2) <= (u32) (p->x14 - p->x4)) {
            return 0;
        }
    }
    for (i = 0; i < p->n; i++) {
        if (p->ent[i].size == 0) break;
    }
    if (i == p->n) {
        return 0;
    }
    p->ent[i].xc = 0;
    p->ent[i].size = arg1;
    p->ent[i].unk8 = p->x18;
    if (p->dir != 0) {
        p->ent[i].addr = ~(arg2 - 1) & (p->cur + arg2 - 1);
        t = p->ent[i].addr;
        p->cur = t + arg1;
    } else {
        p->ent[i].addr = ~(arg2 - 1) & (p->cur - arg1);
        p->cur = p->ent[i].addr;
    }
    p->tot += arg1;
    return i + 1;
}

s32 plmemRetrieve(s32 *arg0, s32 arg1);
s32 plmemRetrieve(s32 *arg0, s32 arg1) {
    s32 index = arg1 - 1;
    if (index < *arg0) {
        if (arg1 != 0) goto found;
    }
    return 0;
found:
    return *(s32 *)(arg0[2] + index * 16);
}

s32 plmemRelease(s32 *arg0, s32 arg1);
s32 plmemRelease(s32 *arg0, s32 arg1) {
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v1;

    temp_v1 = arg1 - 1;
    if (temp_v1 >= M2C_FIELD(arg0, s32 *, 0)) {
        return 0;
    }
    temp_a2 = temp_v1 * 0x10;
    temp_a1 = M2C_FIELD((temp_a2 + arg0[2]), s32 *, 4);
    if (temp_a1 == 0) {
        return 0;
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) - temp_a1);
    M2C_FIELD((temp_a2 + arg0[2]), s32 *, 4) = 0;
    *(s32 *)(arg0[2] + temp_a2) = 0;
    return 1;
}

void plMemmove(u32 arg0, u32 arg1, s32 arg2);
s32 plmemCompact(void *arg0) {
    typedef struct { u32 addr; u32 size; u32 unk8; u32 xc; } PMEntU;
    typedef struct { s32 n; s32 x4; PMEntU *ent; s32 dir; s32 cur; s32 x14; s32 x18; s32 tot; } PMPoolU;
    PMPoolU *p = arg0;
    u16 b;
    s32 addr;
    PMEntU *prev;
    s32 k;
    s32 n;
    u16 a;
    u16 *idx;
    s32 i;
    PMEntU *e;
    s32 cnt;

    if (p->dir != 0) {
        idx = (u16 *)(p->x14 - p->n * 2);
    } else {
        idx = (u16 *)p->x14;
    }
    n = 0;
    for (i = 0; i < p->n; i++) {
        if (p->ent[i].size != 0) {
            idx[n] = i;
            n++;
        }
    }
    if (n == 0) {
        p->cur = p->x14;
        return p->cur;
    }
    cnt = n;
    if (p->dir != 0) {
        for (k = 0; k < cnt; k++, n--) {
            for (i = 0; i < n - 1; i++) {
                if (p->ent[idx[i]].addr > p->ent[idx[i + 1]].addr) {
                    a = idx[i + 1];
                    idx[i + 1] = idx[i];
                    idx[i] = a;
                }
            }
        }
        { s32 base; e = (PMEntU *)((idx[0] << 4) + (base = (s32)p->ent)); }
        { s32 tmp = p->x14 + e->unk8 - 1; addr = tmp & ~(e->unk8 - 1); }
        if (addr != e->addr) {
            plMemmove(addr, e->addr, e->size);
            p->ent[idx[0]].addr = addr;
        }
        if (cnt < 2) {
            p->cur = p->ent[idx[0]].addr + p->ent[idx[0]].size;
        } else {
            for (k = 1; k < cnt; k++) {
                e = &p->ent[idx[k]];
                prev = &p->ent[idx[k - 1]];
                addr = ~(e->unk8 - 1) & (s32)(e->unk8 + (prev->addr + prev->size) - 1);
                if (addr != e->addr) {
                    plMemmove(addr, e->addr, e->size);
                    p->ent[idx[k]].addr = addr;
                }
            }
            p->cur = p->ent[idx[k - 1]].addr + p->ent[idx[k - 1]].size;
        }
    } else {
        for (k = 0; k < cnt; k++, n--) {
            for (i = 0; i < n - 1; i++) {
                if (p->ent[idx[i]].addr < p->ent[idx[i + 1]].addr) {
                    a = idx[i + 1];
                    idx[i + 1] = idx[i];
                    idx[i] = a;
                }
            }
        }
        { s32 base; e = (PMEntU *)((idx[0] << 4) + (base = (s32)p->ent)); }
        { s32 tmp = p->x14 - e->size; addr = tmp & ~(e->unk8 - 1); }
        if (addr != e->addr) {
            plMemmove(addr, e->addr, e->size);
            p->ent[idx[0]].addr = addr;
        }
        if (cnt < 2) {
            p->cur = p->ent[idx[0]].addr;
        } else {
            for (k = 1; k < cnt; k++) {
                addr = p->ent[idx[k - 1]].addr;
                e = &p->ent[idx[k]];
                { s32 tmp = addr - e->size; addr = tmp & ~(e->unk8 - 1); }
                if (addr != e->addr) {
                    plMemmove(addr, e->addr, e->size);
                    p->ent[idx[k]].addr = addr;
                }
            }
            p->cur = p->ent[idx[k - 1]].addr;
        }
    }
    return p->cur;
}

extern u8 anon_12[];
extern u8 anon_13[];
extern u8 anon_14[];
extern s32 bMSGFirst;
s32 fopen(void *, void *);
s32 fclose(s32);
s32 vsprintf(char *, char *, void *);
s32 fputs(char *, s32);
s32 fputc(s32, s32);
void MMSG(char *fmt, ...);
void MMSG(char *fmt, ...) {
    char buf[0x800];
    s32 fp;
    char *ap;

    if (bMSGFirst != 0) {
        bMSGFirst = 0;
        fclose(fopen(anon_12, anon_13));
    }
    fp = fopen(anon_12, anon_14);
    ap = (char *)__builtin_next_arg(fmt) - ((__builtin_args_info(2) >= 8) ? 0 : ((8 - __builtin_args_info(2)) << 3));
    vsprintf(buf, fmt, ap);
    fputs(buf, fp);
    fputc(0xA, fp);
    fclose(fp);
}
