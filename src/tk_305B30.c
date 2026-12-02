#include "common.h"
#include "plw.h"
#include "m2c.h"
s8 win_player_ck();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK Push_work();
void tk_eff_release();
void tk_eff_dummy();

void tk_eff_dummy(void) {

}

typedef struct { f32 x, y, z; } V3f;
extern V3f dc20_model_pos_tbl__56[];
extern V3f dc21_model_pos_tbl__57[];
extern V3f dc22_model_pos_tbl__58[];
extern V3f dc23_model_pos_tbl__59[];
extern V3f dc25_model_pos_tbl__60[];
extern V3f dc26_model_pos_tbl__61[];
static void nwSet_ModelDefaultPos(PLW *wk, s8 arg1, s16 arg2);
static void nwSet_ModelDefaultPos(PLW *wk, s8 arg1, s16 arg2) {
    switch (arg1) {
    case 0:
        *(V3f *)&wk->pos3d_x = dc20_model_pos_tbl__56[arg2];
        break;
    case 1:
        *(V3f *)&wk->pos3d_x = dc21_model_pos_tbl__57[arg2];
        break;
    case 2:
        *(V3f *)&wk->pos3d_x = dc22_model_pos_tbl__58[arg2];
        break;
    case 3:
        *(V3f *)&wk->pos3d_x = dc23_model_pos_tbl__59[arg2];
        break;
    case 5:
        *(V3f *)&wk->pos3d_x = dc25_model_pos_tbl__60[arg2];
        break;
    case 6:
        *(V3f *)&wk->pos3d_x = dc26_model_pos_tbl__61[arg2];
        break;
    }
}

extern u8 model_work[];
void *tk_eff_set(s8 arg0, s16 arg1, void *arg2);
void *tk_eff_set(s8 arg0, s16 arg1, void *arg2) {
    PLW *wk;
    void *r;

    wk = r = (void *)Pull_work(0, 3, 1);
    if (r == 0) {
        return 0;
    }
    M2C_FIELD(wk, s8 *, 2) = 1;
    M2C_FIELD(wk, void **, 0x10) = arg2;
    M2C_FIELD(wk, s32 *, 0x28) = 1;
    M2C_FIELD(wk, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(wk, s32 *, 0x68) = 0x3F800000;
    M2C_FIELD(wk, s32 *, 0x6C) = 0x3F800000;
    M2C_FIELD(wk, s16 *, 0x88) = arg1;
    M2C_FIELD(wk, void **, 0x2C) = (void *) (model_work + 0x40);
    nwSet_ModelDefaultPos(wk, arg0, arg1);
    return r;
}

extern u8 model_work[];
void *tk_eff_set2(s16 arg0, s32 arg1);
void *tk_eff_set2(s16 arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));
    if (temp_v0 == 0) {
        return 0;
    }
    M2C_FIELD(temp_v0, s8 *, 2) = 1;
    M2C_FIELD(temp_v0, s32 *, 0x10) = arg1;
    M2C_FIELD(temp_v0, s32 *, 0x28) = 1;
    M2C_FIELD(temp_v0, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(temp_v0, s32 *, 0x68) = 0x3F800000;
    M2C_FIELD(temp_v0, s32 *, 0x6C) = 0x3F800000;
    M2C_FIELD(temp_v0, s16 *, 0x88) = arg0;
    M2C_FIELD(temp_v0, void **, 0x2C) = (void *) (model_work + 0x80);
    return temp_v0;
}

extern u8 model_work[];
void tk_eff_change();
void tk_eff_change(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s16 *, 0x88) = (s16) arg1;
    M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x40);
}

void tk_eff_change2(void *arg0, s16 arg1);
void tk_eff_change2(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0x88) = arg1;
    M2C_FIELD(arg0, void **, 0x2C) = (void *) (model_work + 0x80);
}

void tk_eff_release(void) {
    Push_work();
}

extern s16 rank_set_tbl[];
void *tk_eff_set(s8 arg0, s16 arg1, void *arg2);
void tk_rank_set(s8 rank, f32 x, f32 y);
void tk_rank_set(s8 rank, f32 x, f32 y) {
    void *eff;

    if (rank >= 20) {
        rank = 19;
    }

    eff = tk_eff_set(1, rank_set_tbl[rank], (void *)tk_eff_dummy);
    *(f32 *)((u8 *)eff + 0x30) = x;
    *(f32 *)((u8 *)eff + 0x34) = y;
}

s8 win_player_ck(void) {
    return Sys->unk_03B[0xD6];
}

#define M2C_MACROS_H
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
void netInit_Cursor();
void netInit_Cursor(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x92) = 0;
    M2C_FIELD(arg0, s16 *, 0x90) = 0;
}

typedef struct {
    s16 unk_00;
    s8 unk_02;
} TkBrightSub90;
f32 flSin(f32);
void tk_bright_sub(PLW *wk);
void tk_bright_sub(PLW *wk) {
    TkBrightSub90 *p = (TkBrightSub90 *)&wk->vel_x;
    f32 v;

    switch (p->unk_02) {
    case 0:
        p->unk_02++;
        p->unk_00 = 0;
        wk->disp_flags |= 0x400;
        wk->color_b = 0.5f;
        wk->color_g = 0.5f;
        wk->color_r = 0.5f;
        break;
    }
    p->unk_00++;
    v = 0.5f + 0.5f * flSin((3.1415927f * ((360.0f * (f32)(p->unk_00 << 11)) / 65536.0f)) / 180.0f);
    wk->color_b = v;
    wk->color_g = v;
    wk->color_r = v;
}

s32 tk_kettei_sub();
s32 tk_kettei_sub(void *arg0) {
    s32 var_v0;
    s32 var_v0_2;
    s8 temp_v1;
    void *temp_a1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0x92);
    temp_a1 = (u8 *)arg0 + 0x90;
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(temp_a1, s8 *, 2) = (s8) (M2C_FIELD(temp_a1, s8 *, 2) + 1);
        M2C_FIELD(arg0, s16 *, 0x90) = 0x10;
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) | 0x400);
block_16:
        break;
    case 1:
        M2C_FIELD(arg0, s16 *, 0x90) = (s16) (M2C_FIELD(arg0, s16 *, 0x90) - 1);
        var_v0 = 0x3F800000;
        if (M2C_FIELD(arg0, s16 *, 0x90) & 1) {
            var_v0 = 0x3F000000;
            M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F000000;
            M2C_FIELD(arg0, s32 *, 0x68) = 0x3F000000;
            M2C_FIELD(arg0, s32 *, 0x64) = var_v0;
        } else {
            M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
            M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
            M2C_FIELD(arg0, s32 *, 0x64) = var_v0;
        }
        if (M2C_FIELD(arg0, s16 *, 0x90) == 0) {
            M2C_FIELD(temp_a1, s8 *, 2) = (s8) (M2C_FIELD(temp_a1, s8 *, 2) + 1);
            return 1;
        }
        goto block_16;
    case 2:
        M2C_FIELD(arg0, s16 *, 0x90) = (s16) (M2C_FIELD(arg0, s16 *, 0x90) - 1);
        var_v0_2 = 0x3F800000;
        if (M2C_FIELD(arg0, s16 *, 0x90) & 1) {
            var_v0_2 = 0x3F000000;
            M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F000000;
            M2C_FIELD(arg0, s32 *, 0x68) = 0x3F000000;
            M2C_FIELD(arg0, s32 *, 0x64) = var_v0_2;
        } else {
            M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
            M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
            M2C_FIELD(arg0, s32 *, 0x64) = var_v0_2;
        }
        return 1;
    }
    return 0;
}

extern u16 wait__143;
s32 tk_lever_ck(u8 *arg0, u8 arg1, s32 arg2);
s32 tk_lever_ck(u8 *arg0, u8 arg1, s32 arg2) {
    M2C_UNK var_s3;
    M2C_UNK var_s4;
    s32 temp_s0;

    temp_s0 = arg2 & 0xFF;
    if (((temp_s0 == 0) | (temp_s0 == 2)) != 0) {
        var_s3 = 1;
        var_s4 = 2;
    } else {
        var_s3 = 4;
        var_s4 = 8;
    }
    if (tk_sw_on_ck(var_s3) != 0) {
        wait__143 = 0x14;
        goto dec;
    }
    if (tk_sw_on_ck(var_s4) != 0) {
        wait__143 = 0x14;
        goto inc;
    }
    if (wait__143 != 0) {
        wait__143 -= 1;
        return 0;
    }
    if (tk_sw_new_ck(var_s3) != 0) {
        wait__143 = 0xA;
        goto dec;
    }
    if (tk_sw_new_ck(var_s4) != 0) {
        wait__143 = 0xA;
        goto inc;
    }
    return 0;
inc:
    if (temp_s0 < 2) {
        if (*arg0 == (arg1 & 0xFF)) {
            *arg0 = 0;
        } else {
            *arg0 = *arg0 + 1;
        }
    } else {
        if (*arg0 == (arg1 & 0xFF)) {
            return 0;
        }
        *arg0 = *arg0 + 1;
    }
    if (temp_s0 & 1) {
        Sound_Heart_SYSTEM(0, 0x90);
    } else {
        Sound_Heart_SYSTEM(0, 0x90);
    }
    return 1;
dec:
    if (temp_s0 < 2) {
        if (*arg0 == 0) {
            *arg0 = arg1;
        } else {
            *arg0 = *arg0 - 1;
        }
    } else {
        if (*arg0 == 0) {
            return 0;
        }
        *arg0 = *arg0 - 1;
    }
    if (temp_s0 & 1) {
        Sound_Heart_SYSTEM(0, 0x90);
    } else {
        Sound_Heart_SYSTEM(0, 0x90);
    }
    return 1;
}

extern u16 wait__190;
s32 tk_ns_lever_ck(u8 *arg0, u8 arg1, s32 arg2);
s32 tk_ns_lever_ck(u8 *arg0, u8 arg1, s32 arg2) {
    M2C_UNK var_s3;
    M2C_UNK var_s4;
    s32 temp_s0;

    temp_s0 = arg2 & 0xFF;
    if (((temp_s0 == 0) | (temp_s0 == 2)) != 0) {
        var_s3 = 1;
        var_s4 = 2;
    } else {
        var_s3 = 4;
        var_s4 = 8;
    }
    if (tk_sw_on_ck(var_s3) != 0) {
        wait__190 = 0x14;
        goto dec;
    }
    if (tk_sw_on_ck(var_s4) != 0) {
        wait__190 = 0x14;
        goto inc;
    }
    if (wait__190 != 0) {
        wait__190 -= 1;
        return 0;
    }
    if (tk_sw_new_ck(var_s3) != 0) {
        wait__190 = 0xA;
        goto dec;
    }
    if (tk_sw_new_ck(var_s4) != 0) {
        wait__190 = 0xA;
        goto inc;
    }
    return 0;
inc:
    if (temp_s0 < 2) {
        if (*arg0 == (arg1 & 0xFF)) {
            *arg0 = 0;
        } else {
            *arg0 = *arg0 + 1;
        }
    } else {
        if (*arg0 == (arg1 & 0xFF)) {
            return 0;
        }
        *arg0 = *arg0 + 1;
    }
    return 1;
dec:
    if (temp_s0 < 2) {
        if (*arg0 == 0) {
            *arg0 = arg1;
        } else {
            *arg0 = *arg0 - 1;
        }
    } else {
        if (*arg0 == 0) {
            return 0;
        }
        *arg0 = *arg0 - 1;
    }
    return 1;
}

extern u8 kbd[8];
extern u16 wait__278[2];
s32 tk_lever_ck3(u8 *arg0, u8 arg1, s32 arg2);
s32 tk_lever_ck3(u8 *arg0, u8 arg1, s32 arg2) {
    M2C_UNK var_s7;
    u16 *var_s0;
    M2C_UNK var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 temp_s4;

    temp_s4 = arg2 & 0xFF;
    if (((temp_s4 == 0) | (temp_s4 == 2)) != 0) {
        var_s7 = 1;
        var_s1 = 2;
        var_s2 = 0x52;
        var_s3 = 0x51;
        var_s0 = &wait__278[0];
    } else {
        var_s7 = 4;
        var_s1 = 8;
        var_s2 = 0x50;
        var_s3 = 0x4F;
        var_s0 = &wait__278[1];
    }
    if (tk_sw_on_ck(var_s7) != 0 || kbd[2] == var_s2) {
        *var_s0 = 0x14;
        goto dec;
    }
    if (tk_sw_on_ck(var_s1) != 0 || kbd[2] == var_s3) {
        *var_s0 = 0x14;
        goto inc;
    }
    if (*var_s0 != 0) {
        *var_s0 = (s16) *var_s0 - 1;
        return 0;
    }
    if (tk_sw_new_ck(var_s7) != 0 || kbd[0] == var_s2) {
        *var_s0 = 0xA;
        goto dec;
    }
    if (tk_sw_new_ck(var_s1) != 0 || kbd[0] == var_s3) {
        *var_s0 = 0xA;
        goto inc;
    }
    return 0;
inc:
    if (temp_s4 < 2) {
        if (*arg0 == (arg1 & 0xFF)) {
            *arg0 = 0;
        } else {
            *arg0 = *arg0 + 1;
        }
    } else {
        if (*arg0 == (arg1 & 0xFF)) {
            return 0;
        }
        *arg0 = *arg0 + 1;
    }
    if (temp_s4 & 1) {
        Sound_Heart_SYSTEM(0, 0x90);
    } else {
        Sound_Heart_SYSTEM(0, 0x90);
    }
    return 1;
dec:
    if (temp_s4 < 2) {
        if (*arg0 == 0) {
            *arg0 = arg1;
        } else {
            *arg0 = *arg0 - 1;
        }
    } else {
        if (*arg0 == 0) {
            return 0;
        }
        *arg0 = *arg0 - 1;
    }
    if (temp_s4 & 1) {
        Sound_Heart_SYSTEM(0, 0x90);
    } else {
        Sound_Heart_SYSTEM(0, 0x90);
    }
    return 1;
}

extern u16 wait__369[4];
s32 tk_lever_ck_tou(u8 *x, u8 *y, u8 w, u8 h, s8 *tbl);
s32 tk_lever_ck_tou(u8 *x, u8 *y, u8 w, u8 h, s8 *tbl) {
    s32 i;
    u8 pos;
    u8 start;
    s32 max;

    if (kbd[2] == 0x2B && (kbd[3] & 0x22)) {
        wait__369[0] = 0x14;
        goto prev;
    }
    if (kbd[2] == 0x2B) {
        wait__369[0] = 0x14;
        goto next;
    }
    if (wait__369[0] != 0) {
        wait__369[0] -= 1;
    } else {
        if (kbd[0] == 0x2B && (kbd[3] & 0x22)) {
            wait__369[0] = 0xA;
            goto prev;
        }
        if (kbd[0] == 0x2B) {
            wait__369[0] = 0xA;
            goto next;
        }
    }
    if (tk_sw_on_ck(1) != 0 || kbd[2] == 0x52) {
        wait__369[1] = 0x14;
        goto ydec;
    }
    if (tk_sw_on_ck(2) != 0 || kbd[2] == 0x51) {
        wait__369[1] = 0x14;
        goto yinc;
    }
    if (wait__369[1] != 0) {
        wait__369[1] -= 1;
    } else {
        if (tk_sw_new_ck(1) != 0 || kbd[0] == 0x52) {
            wait__369[1] = 0xA;
            goto ydec;
        }
        if (tk_sw_new_ck(2) != 0 || kbd[0] == 0x51) {
            wait__369[1] = 0xA;
            goto yinc;
        }
    }
    if (tk_sw_on_ck(4) != 0 || kbd[2] == 0x50) {
        wait__369[2] = 0x14;
        goto xdec;
    }
    if (tk_sw_on_ck(8) != 0 || kbd[2] == 0x4F) {
        wait__369[2] = 0x14;
        goto xinc;
    }
    if (wait__369[2] != 0) {
        wait__369[2] -= 1;
        return 0;
    }
    if (tk_sw_new_ck(4) != 0 || kbd[0] == 0x50) {
        wait__369[2] = 0xA;
        goto xdec;
    }
    if (tk_sw_new_ck(8) != 0 || kbd[0] == 0x4F) {
        wait__369[2] = 0xA;
        goto xinc;
    }
    return 0;
next:
    pos = (s8)*x + (s8)*y * 2;
    max = w * h - 1;
    i = 0;
    start = pos;
    do {
        if (pos >= max) {
            pos = 0;
        } else {
            pos++;
        }
        if (tbl[pos] == 0) {
            break;
        }
        i++;
    } while (i <= max);
    if (start == pos) {
        return 0;
    }
    *x = pos & 1;
    *y = pos / 2;
    Sound_Heart_SYSTEM(0, 0x90);
    return 1;
prev:
    pos = (s8)*x + (s8)*y * 2;
    max = w * h - 1;
    i = 0;
    start = pos;
    do {
        if (!pos) {
            pos = max;
        } else {
            pos--;
        }
        if (tbl[pos] == 0) {
            break;
        }
        i++;
    } while (i <= max);
    if (start == pos) {
        return 0;
    }
    *x = pos & 1;
    *y = pos / 2;
    Sound_Heart_SYSTEM(0, 0x90);
    return 1;
yinc:
    if (*y == h - 1) {
        *y = 0;
    } else {
        *y = *y + 1;
        if (tbl[(u8)(*x + *y * 2)] != 0) {
            *x = 0;
        }
    }
    Sound_Heart_SYSTEM(0, 0x90);
    return 1;
ydec:
    if (*y == 0) {
        *y = h - 1;
    } else {
        *y = *y - 1;
        if (tbl[(u8)(*x + *y * 2)] != 0) {
            *x = 0;
        }
    }
    Sound_Heart_SYSTEM(0, 0x90);
    return 1;
xinc:
    if (*x == w - 1) {
        *x = 0;
    } else {
        *x = *x + 1;
        if (tbl[(u8)(*x + *y * 2)] != 0) {
            *x = 0;
        }
    }
    Sound_Heart_SYSTEM(0, 0x90);
    return 1;
xdec:
    if (*x == 0) {
        *x = w - 1;
    } else {
        *x = *x - 1;
    }
    Sound_Heart_SYSTEM(0, 0x90);
    return 1;
}

extern u16 wait__477;
s32 tk_lever_ck4(u8 *arg0, u8 arg1, s32 arg2, s8 *arg3);
s32 tk_lever_ck4(u8 *arg0, u8 arg1, s32 arg2, s8 *arg3) {
    s32 cnt;
    u8 v;
    u8 old;
    M2C_UNK var_s4;
    M2C_UNK var_s5;
    s32 temp_s0;

    old = arg2;
    temp_s0 = old & 0xFF;
    if (((temp_s0 == 0) | (temp_s0 == 2)) != 0) {
        var_s4 = 1;
        var_s5 = 2;
    } else {
        var_s4 = 4;
        var_s5 = 8;
    }
    if (tk_sw_on_ck(var_s4) != 0) {
        wait__477 = 0x14;
        goto dec;
    }
    if (tk_sw_on_ck(var_s5) != 0) {
        wait__477 = 0x14;
        goto inc;
    }
    if (wait__477 != 0) {
        wait__477 -= 1;
        return 0;
    }
    if (tk_sw_new_ck(var_s4) != 0) {
        wait__477 = 0xA;
        goto dec;
    }
    if (tk_sw_new_ck(var_s5) != 0) {
        wait__477 = 0xA;
        goto inc;
    }
    return 0;
inc:
    old = *arg0;
    cnt = 0;
    v = old;
    if (temp_s0 < 2) {
        while (1) {
            if (v == arg1) {
                v = 0;
            } else {
                v++;
            }
            if (arg3[v] == 0) {
                break;
            }
            cnt++;
            if (cnt > arg1) {
                break;
            }
        }
    } else {
        while (1) {
            if (v == arg1) {
                v = arg1;
            } else {
                v++;
            }
            if (arg3[v] == 0) {
                break;
            }
            cnt++;
            if (cnt > arg1) {
                break;
            }
        }
    }
    if (old == v) {
        return 0;
    }
    *arg0 = v;
    if (temp_s0 & 1) {
        Sound_Heart_SYSTEM(0, 0x90);
    } else {
        Sound_Heart_SYSTEM(0, 0x90);
    }
    return 1;
dec:
    old = *arg0;
    cnt = 0;
    v = old;
    if (temp_s0 < 2) {
        while (1) {
            if (!v) {
                v = arg1;
            } else {
                v--;
            }
            if (arg3[v] == 0) {
                break;
            }
            cnt++;
            if (cnt > arg1) {
                break;
            }
        }
    } else {
        while (1) {
            if (!v) {
                return 0;
            }
            v--;
            if (arg3[v] == 0) {
                break;
            }
            cnt++;
            if (cnt > arg1) {
                break;
            }
        }
    }
    if (old == v) {
        return 0;
    }
    *arg0 = v;
    if (temp_s0 & 1) {
        Sound_Heart_SYSTEM(0, 0x90);
    } else {
        Sound_Heart_SYSTEM(0, 0x90);
    }
    return 1;
}
