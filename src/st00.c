#include "common.h"
#include "plw.h"
#include "m2c.h"
void st00_00_move();
s32 _isdip();

s32 _isdip(s32 a0, s32 a1) {
    return 0;
}

extern void (*st00_wk_jmp_tbl__38[])();
void st00_wk_move();
void st00_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st00_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st00_00_move(void) {

}

f32 stg_tblmove_calc(M2C_UNK *, M2C_UNK, s16, M2C_UNK);
extern u8 st00_s001_pos[];
void st00_01_move(void *arg0);
void st00_01_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x34]; f32 v; } *fa_arg0_34;
    s16 temp_v0;
    f32 result;

    fa_arg0_34 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_v0 = fa_arg0_1C->v + 1;
    fa_arg0_1C->v = temp_v0;
    if ((s16) temp_v0 >= 0x40) {
        fa_arg0_1C->v = 0;
    }
    result = stg_tblmove_calc((void *)st00_s001_pos, 0x40, fa_arg0_1C->v, 8);
    result += M2C_FIELD(arg0, f32 *, 0x58);
    fa_arg0_34->v = result;
}

void st00_02_move();
void st00_02_move(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x38]; f32 v; } *fa_arg0_38;
    f32 temp_f1;

    fa_arg0_38 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_28->v = 1;
    temp_f1 = fa_arg0_38->v - 0.4f;
    fa_arg0_38->v = temp_f1;
    if (temp_f1 <= -2600.0f) {
        fa_arg0_38->v = 154.0f;
    }
}

typedef struct {
    s8 p0[0x1c];
    s16 v1c;
    s8 p1[0x28 - 0x1e];
    s32 v28;
    s8 p2[0x34 - 0x2c];
    f32 v34;
    s8 p3[0x7c - 0x38];
    f32 v7c;
    s32 v80;
} St00Move;
extern u8 st00_s005_ang[];
extern u8 st00_s005_pos[];
void st00_03_move(void *arg0);
void st00_03_move(void *arg0) {
    St00Move *p = (St00Move *)arg0;
    s16 temp_v0;

    p->v28 = 7;
    p->v80 = 0xC2B40000;
    temp_v0 = p->v1c + 1;
    p->v1c = temp_v0;
    if ((s16) temp_v0 >= 0x96) {
        p->v1c = 0;
    }
    p->v34 = stg_tblmove_calc((void *)st00_s005_pos, 0x96, p->v1c, 0x19);
    p->v7c = stg_tblmove_calc((void *)st00_s005_ang, 0x96, p->v1c, 0x19);
}

extern u8 model_work[];
s64 stg_mdlmove_calc(M2C_UNK *, M2C_UNK, s16, M2C_UNK);
extern u8 st00_s007_chr[];
void st00_04_move(void *arg0);
void st00_04_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    s32 temp_v0;
    s32 calc_res;

    fa_arg0_88 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_v0 = (s16)(fa_arg0_1C->v + 1);
    fa_arg0_1C->v = temp_v0;
    if (temp_v0 >= 0x60) {
        fa_arg0_1C->v = 0;
    }
    calc_res = (s16)stg_mdlmove_calc((void *)st00_s007_chr, 0x60, fa_arg0_1C->v, 8);
    fa_arg0_88->v = calc_res + *(s8 *)((u8 *)arg0 + 0x23);
    *(u8 **)((u8 *)arg0 + 0x2C) = model_work;
}

extern u8 st00_s011_ang[];
extern u8 st00_s011_pos[];
void st00_05_move(void *arg0);
void st00_05_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x34]; f32 v; } *fa_arg0_34;
    struct { s8 p[0x7c]; f32 v; } *fa_arg0_7C;
    struct { s8 p[0x80]; s32 v; } *fa_arg0_80;
    s16 temp_v0;
    f32 pos;

    fa_arg0_80 = (void *)arg0;
    fa_arg0_7C = (void *)arg0;
    fa_arg0_34 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    fa_arg0_28->v = 7;
    fa_arg0_80->v = 0xC2B40000;
    temp_v0 = fa_arg0_1C->v + 1;
    fa_arg0_1C->v = temp_v0;
    if ((s16) temp_v0 >= 0xB0) {
        fa_arg0_1C->v = 0;
    }
    pos = stg_tblmove_calc((void *)st00_s011_pos, 0xB0, fa_arg0_1C->v, 0x16) - -54.0f;
    pos += M2C_FIELD(arg0, f32 *, 0x58);
    fa_arg0_34->v = pos;
    fa_arg0_7C->v = stg_tblmove_calc((void *)st00_s011_ang, 0xB0, fa_arg0_1C->v, 0x16);
}

extern u8 st00_s013_chr[];
void st00_06_move(void *arg0);
void st00_06_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    s16 temp_v0;
    s32 value;

    fa_arg0_88 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_v0 = fa_arg0_1C->v + 1;
    fa_arg0_1C->v = temp_v0;
    if ((s16) temp_v0 >= 0x38) {
        fa_arg0_1C->v = 0;
    }
    value = (s16) stg_mdlmove_calc((void *)st00_s013_chr, 0x38, fa_arg0_1C->v, 0xE);
    fa_arg0_88->v = value + M2C_FIELD(arg0, s8 *, 0x23);
    M2C_FIELD(arg0, u8 **, 0x2C) = model_work;
}

struct stage_v3 { f32 x,y,z; };
void stage_wk_move();
static void st00_07_check_sub();
static void st00_07_check_sub(void *arg0, void *arg1) {
    if ((M2C_FIELD(arg1, u8 *, 0x192) != 0) && (M2C_FIELD(arg1, s8 *, 0x157) != 0)) {
        M2C_FIELD(arg0, s8 *, 4) = 1;
        M2C_FIELD(arg0, s16 *, 0x1C) = 0;
        M2C_FIELD(arg0, void **, 0x18) = arg1;
    }
}

static void st00_07_pull_sub(PLW *wk);
static void st00_07_pull_sub(PLW *wk) {
    s8 i;
    PLW *p;

    for (i = 0; i < 3; i++) {
        p = (PLW *)Pull_work(wk, 7, 2);
        if (p == 0) {
            return;
        }
        *(void (**)())((u8 *)p + 0x10) = stage_wk_move;
        *(s8 *)((u8 *)p + 0x23) = i + 0x24;
        *(s16 *)((u8 *)p + 0x88) = *(s8 *)((u8 *)p + 0x23);
        *(u8 **)((u8 *)p + 0x2C) = model_work;
        *(s8 *)((u8 *)p + 0x20) = 8;
        *(s8 *)((u8 *)p + 0x22) = i;
        *(s16 *)((u8 *)p + 0x1C) = 0;
        *(s32 *)((u8 *)p + 0x28) = 1;
        *(struct stage_v3 *)&p->unk_054 = *(struct stage_v3 *)&wk->pos3d_x;
        *(struct stage_v3 *)&p->pos3d_x = *(struct stage_v3 *)&p->unk_054;
    }
}

extern s16 scroll_work[];
extern f32 st00_s030_pos[];
f32 flSin(f32);
void st00_07_move(PLW *arg0);
void st00_07_move(PLW *arg0) {
    PLW *temp_a1_2;
    PLW *temp_v1;
    s16 temp_v0;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 var_a1;
    s8 temp_a0;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {
    case 0:
        st00_07_check_sub(arg0, &player_work[0]);
        st00_07_check_sub(arg0, &player_work[1]);
        break;
    case 1:
        temp_v1 = arg0->owner;
        if (temp_v1->ground_y >= temp_v1->pos_y) {
            break;
        }
        arg0->routine_0 = temp_a1 + 1;
        /* fallthrough */
    case 2:
        temp_a1_2 = arg0->owner;
        if (temp_a1_2->ground_y >= temp_a1_2->pos_y) {
            arg0->routine_0 = 3;
            if ((scroll_work[3] < -0x81) && ((u8)temp_a1_2->wall_edge == 1) && (arg0->unk_023 == 0x1F)) {
                arg0->routine_0 = 4;
                st00_07_pull_sub(arg0);
                CpSnd_sw_vo_Req(arg0, 8);
                CpSnd_st_pan_Req(arg0, 8, 2);
            }
        }
        break;
    case 3:
        arg0->pos3d_y = *(f32 *)&arg0->unk_058_bits + st00_s030_pos[arg0->timer];
        temp_v1_2 = arg0->timer + 1;
        arg0->timer = temp_v1_2;
        if (temp_v1_2 >= 0xE) {
            arg0->routine_0 = 0;
            arg0->timer = 0;
            arg0->pos3d_y = *(f32 *)&arg0->unk_058_bits;
        }
        break;
    case 4:
        temp_v0 = arg0->timer;
        var_a1 = temp_v0 >> 3;
        if (temp_v0 < 0) {
            var_a1 = (s32)(temp_v0 + 7) >> 3;
        }
        temp_a0 = arg0->unk_023;
        arg0->model_id = temp_a0 + var_a1 + 1;
        arg0->model = model_work;
        arg0->pos3d_y = *(f32 *)&arg0->unk_058_bits + (4.0f * flSin((3.1415927f * (5.625f * (f32)arg0->timer)) / 180.0f));
        temp_v1_3 = arg0->timer + 1;
        arg0->timer = temp_v1_3;
        if (temp_v1_3 >= 0x20) {
            arg0->routine_0 += 1;
            arg0->timer = 0;
            arg0->disp_on = 0;
            arg0->model_id = (s16)arg0->unk_023;
            arg0->model = model_work;
        }
        break;
    case 5:
        arg0->disp_on = 0;
        if (scroll_work[3] > -0x64) {
            arg0->routine_0 = 0;
        }
        break;
    }
}

void st00_08_move(PLW *arg0);
void st00_08_move(PLW *arg0) {
    s16 t;
    f32 s = flSin((3.1415927f * (6.5625f * (f32) arg0->timer)) / 180.0f);
    arg0->pos3d_x = *(f32 *)&arg0->unk_054_bits + (0.3f * (f32) (arg0->unk_022 * arg0->timer));
    arg0->pos3d_y = *(f32 *)&arg0->unk_058_bits + ((10.0f + (3.0f * (f32) arg0->unk_022)) * s);
    arg0->pos3d_z = *(f32 *)&arg0->unk_05C + (-0.4f * (f32) (arg0->unk_022 * arg0->timer));
    t = arg0->timer + 1;
    arg0->timer = t;
    if (t >= 0x20) {
        arg0->disp_on = 0;
        Push_work(arg0);
    }
}

extern u8 st00_09_pull_type_pos[];
extern u8 st00_09_pull_type_tbl[];
static void *st00_09_pull_sub(s32 arg0, s32 arg1);
static void *st00_09_pull_sub(s32 arg0, s32 arg1) {
    void *temp_a1;
    void *temp_s0;
    void *temp_v0;

    temp_s0 = st00_09_pull_type_tbl + (arg1 * 2);
    temp_v0 = (void *) (Pull_work(arg0, 7, 2));
    if (temp_v0 == 0) {
        return 0;
    }
    M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
    M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) M2C_FIELD(temp_s0, s8 *, 0);
    temp_a1 = st00_09_pull_type_pos + (arg1 * 0xC);
    M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s8 *, 0x23);
    M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
    M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) (M2C_FIELD(temp_s0, s8 *, 1) & 0x3F);
    M2C_FIELD(temp_v0, s8 *, 0x22) = (s8) (M2C_FIELD(temp_s0, s8 *, 1) & 0x40);
    M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
    *(struct stage_v3 *)((u8 *)temp_v0 + 0x54) = *(struct stage_v3 *)temp_a1;
    *(struct stage_v3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_v3 *)((u8 *)temp_v0 + 0x54);
    M2C_FIELD(temp_v0, s32 *, 0x28) = 0x1001;
    M2C_FIELD(temp_v0, s32 *, 0xBC) = (s32) (arg0 + 0xC0);
    M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
    return temp_v0;
}

extern u8 st00_s019mas_pos[];
extern u8 st00_s019mas_ang[];
extern u8 st00_s019trn_ang_x[];
extern u8 st00_s019trn_ang_y[];
f32 stg_tblrevs_calc(M2C_UNK *, M2C_UNK, s16, M2C_UNK);
void st00_09_move(void *arg0);
void st00_09_move(void *arg0) {
    PLW *wk = (PLW *)arg0;
    s32 s1;
    s16 t;
    f32 r;

    if (wk->routine_0 == 0) {
        wk->routine_0 += 1;
        wk->disp_flags = 7;
        if (wk->unk_022 == 0) {
            s1 = (s32)st00_09_pull_sub((s32)wk, 0);
            st00_09_pull_sub((s32)st00_09_pull_sub(s1, 1), 2);
            st00_09_pull_sub((s32)st00_09_pull_sub(s1, 3), 4);
        } else {
            s1 = (s32)st00_09_pull_sub((s32)wk, 5);
            st00_09_pull_sub((s32)st00_09_pull_sub(s1, 6), 7);
            st00_09_pull_sub(s1, 8);
        }
    }
    t = wk->timer + 1;
    wk->timer = t;
    if (t >= 0xA0) {
        wk->timer = 0;
    }
    r = stg_tblmove_calc((void *)st00_s019mas_pos, 0xA0, wk->timer, 0x10);
    r += wk->unk_058;
    wk->pos3d_y = r;
    wk->rot_x = stg_tblmove_calc((void *)st00_s019mas_ang, 0xA0, wk->timer, 0x10);
    switch (wk->routine_1) {
    case 0:
        wk->routine_1 += 1;
        wk->routine_2 = 1 - wk->unk_022;
        wk->timer2 = 0x12C;
    case 1:
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if (t == 0) {
            wk->routine_1 = (wk->routine_2 & 1) ? 5 : 2;
            wk->routine_2 = 1 - wk->routine_2;
        }
        break;
    case 2:
        wk->rot_x = stg_tblmove_calc((void *)st00_s019trn_ang_x, 0x168, wk->timer2, 0x12);
        wk->rot_y = stg_tblmove_calc((void *)st00_s019trn_ang_y, 0x168, wk->timer2, 0x12);
        if (wk->unk_022 & 1) {
            wk->rot_x = -wk->rot_x;
            wk->rot_y = -wk->rot_y;
        }
        t = wk->timer2 + 1;
        wk->timer2 = t;
        if (t >= 0x154) {
            wk->routine_1 += 1;
            wk->timer2 = 0x12C;
        }
        break;
    case 3:
        wk->rot_x = 0.0f;
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if (t != 0) {
            break;
        }
        wk->routine_1 += 1;
    case 4:
        wk->rot_x = stg_tblrevs_calc((void *)st00_s019trn_ang_x, 0x168, wk->timer2, 0x12);
        wk->rot_y = stg_tblrevs_calc((void *)st00_s019trn_ang_y, 0x168, wk->timer2, 0x12);
        if (wk->unk_022 & 1) {
            wk->rot_x = -wk->rot_x;
            wk->rot_y = -wk->rot_y;
        }
        t = wk->timer2 + 1;
        wk->timer2 = t;
        if (t >= 0x154) {
            wk->routine_1 = 1;
            wk->timer2 = 0x12C;
        }
        break;
    case 5:
        if (wk->unk_022 & 1) {
            wk->pos3d_x += 0.1f;
        } else {
            wk->pos3d_x -= 0.1f;
        }
        t = wk->timer2 + 1;
        wk->timer2 = t;
        if (t >= 0x154) {
            wk->routine_1 += 1;
            wk->timer2 = 0x12C;
        }
        break;
    case 6:
        wk->rot_x = 0.0f;
        t = wk->timer2 - 1;
        wk->timer2 = t;
        if (t != 0) {
            break;
        }
        wk->routine_1 += 1;
    case 7:
        if (wk->unk_022 & 1) {
            wk->pos3d_x -= 0.1f;
        } else {
            wk->pos3d_x += 0.1f;
        }
        t = wk->timer2 + 1;
        wk->timer2 = t;
        if (t >= 0x154) {
            wk->routine_1 = 1;
            wk->timer2 = 0x12C;
            wk->pos3d_x = wk->unk_054;
        }
        break;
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
void st00_0a_move();
void st00_0a_move(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1C) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s16 *, 0x1C);
}

extern u8 st00_s021_ang[];
void st00_0b_move(void *arg0);
void st00_0b_move(void *arg0) {
    St00Move *p = (St00Move *)arg0;
    volatile s16 *q = &p->v1c;
    s32 t;
    p->v1c = M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s16 *, 0x1C);
    p->v28 = 0x1003;
    t = *q;
    p->v7c = stg_tblmove_calc((void *)st00_s021_ang, 0xA0, t, 0x20);
    if (M2C_FIELD(arg0, s8 *, 0x22) != 0) {
        p->v7c = -p->v7c;
    }
}

extern u8 st00_s022_ang[];
void st00_0c_move(void *arg0);
void st00_0c_move(void *arg0) {
    St00Move *p = (St00Move *)arg0;
    volatile s16 *q = &p->v1c;
    s32 t;
    p->v1c = M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s16 *, 0x1C);
    p->v28 = 0x1003;
    t = *q;
    p->v7c = stg_tblmove_calc((void *)st00_s022_ang, 0xA0, t, 0x20);
    if (M2C_FIELD(arg0, s8 *, 0x22) != 0) {
        p->v7c = -p->v7c;
    }
}

s32 fptodp(f32);
void st00_0d_move(void *arg0);
void st00_0d_move(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x38]; f32 v; } *fa_arg0_38;
    f32 temp_f12;

    fa_arg0_38 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_28->v = 1;
    temp_f12 = fa_arg0_38->v - 0.4f;
    fa_arg0_38->v = temp_f12;
    if (_dpfle(fptodp(temp_f12), -3832.0) != 0) {
        fa_arg0_38->v = (f32) M2C_FIELD(arg0, f32 *, 0x5C);
    }
}

void st00_0e_move();
void st00_0e_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x22]; s8 v; } *fa_arg0_22;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    s16 temp_v1;

    fa_arg0_2 = (void *)arg0;
    fa_arg0_22 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    fa_arg0_2->v = (s8) fa_arg0_22->v;
    temp_v1 = fa_arg0_1C->v + 1;
    fa_arg0_1C->v = temp_v1;
    if ((s16) temp_v1 > 0x3C) {
        fa_arg0_1C->v = 0;
        fa_arg0_22->v = (s8) (1 - fa_arg0_22->v);
    }
}
