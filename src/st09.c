#include "common.h"
#include "plw.h"
#include "m2c.h"
void st09_00_move();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK flUpdateSSSystem();
void flMeltTransUpdate();

s32 flCreateSSHandle(s32, M2C_UNK);
void flMeltTransInitialize(void *arg0);
void flMeltTransInitialize(void *arg0) {
    struct { s8 p[0x10]; s32 v; } *fa_arg0_10;
    fa_arg0_10 = (void *)arg0;
    if (fa_arg0_10->v == 0) {
        fa_arg0_10->v = flCreateSSHandle(*(s32 *)fa_arg0_10, 1);
    }
}

void flMeltTransChangeData();
void flMeltTransChangeData(void *arg0) {
    struct { s8 p[0x10]; s32 v; } *fa_arg0_10;
    s32 temp_a0;

    fa_arg0_10 = (void *)arg0;
    temp_a0 = fa_arg0_10->v;
    if (temp_a0 != 0) {
        flReleaseSSHandle(temp_a0);
        fa_arg0_10->v = 0;
    }
    fa_arg0_10->v = flCreateSSHandle(M2C_FIELD(arg0, s32 *, 0), 1);
}

M2C_UNK flReleaseSSHandle(s32);
extern s32 pl_mt[];
void flMeltTransTerminate();
void flMeltTransTerminate(void) {
    flReleaseSSHandle(pl_mt[4]);
    flReleaseSSHandle(pl_mt[9]);
    pl_mt[4] = 0;
    pl_mt[9] = 0;
}

void flMeltTransUpdate(void) {
    flUpdateSSSystem();
}

void flmatrLoad(void *, s32);
void flTransSS(s32, s32, void *, s32, s32, s32);
void flMeltTrans(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void flMeltTrans(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 mtx[16];

    flmatrLoad(mtx, 0);
    flTransSS(M2C_FIELD(arg0, s32 *, 0x10), arg1, mtx, arg3, arg2, 0);
}

extern void (*st09_wk_jmp_tbl__38[])();
void st09_wk_move();
void st09_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st09_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st09_00_move(void) {

}

f32 flSin(f32);
void st09_01_move(PLW *wk);
void st09_01_move(PLW *wk) {
    f32 s;
    s16 t;
    s32 c;

    if (wk->routine_0 == 0) {
        wk->routine_0 += 1;
        wk->vel_x = -1;
    }
    if (wk->vel_x != Sys->unk_03B[0xC6]) {
        wk->vel_x = Sys->unk_03B[0xC6];
        CpSnd_st_vo_Req(8);
    }
    t = wk->timer + 1;
    wk->timer = t;
    if (t >= 0x168) {
        wk->timer = 0;
    }
    s = 0.75f + 0.25f * flSin((3.1415927f * (f32) (wk->timer * 4)) / 180.0f);
    wk->disp_flags = 0x4400;
    wk->color_b = s;
    wk->color_g = s;
    wk->color_r = s;
    M2C_FIELD(wk, f32 *, 0x100) = 0.0005f * (f32) wk->timer2;
    M2C_FIELD(wk, s32 *, 0x104) = 0;
    t = wk->timer2 + 1;
    wk->timer2 = t;
    if (t >= 0x3E8) {
        wk->timer2 = 0;
    }
    c = ((u8 *)wk)[0x8F] + 1;
    ((u8 *)wk)[0x8F] = c;
    if ((c & 0xFF) >= 0x78) {
        wk->unk_08F = 0;
        CpSnd_st_vol_Req(wk, 8, 0x7F);
    }
}

f32 stg_tblmove_calc(void *, s32, s32, s32);
extern u8 st09_s030_pos[];
void st09_02_move(PLW *wk);
void st09_02_move(PLW *wk) {
    extern s8 scroll_work[];
    f32 s;

    wk->timer += wk->unk_022;
    if (wk->timer >= 0x168) {
        wk->timer = 0;
    }
    s = 0.9f + 0.1f * flSin((3.1415927f * (f32) (wk->timer * 4)) / 180.0f);
    wk->disp_flags = 0x400;
    wk->color_b = s;
    wk->color_g = s;
    wk->color_r = s;
    wk->disp_flags |= 1;
    if ((s8)++wk->step >= 0x10) {
        wk->step = 0;
    }
    wk->pos3d_y = stg_tblmove_calc(st09_s030_pos, 0x10, wk->step, 4);
    if (scroll_work[0x3D] != 0) {
        f32 value = wk->pos3d_y;
        wk->pos3d_y = 4.0f * value;
    }
}

void st09_03_move(PLW *wk);
void st09_03_move(PLW *wk) {
#pragma divbyzerocheck on
    typedef struct { f32 x, y, z; } V3f;
    extern V3f st09_s018_scl[];
    extern u8 model_work[];
    extern s16 scroll_work[];
    void CpSnd_st_vol_Req(PLW *, s32, u8);
    s32 v;
    s16 t;
    s32 c;
    u8 vol;

    if (wk->routine_0 == 0) {
        wk->routine_0 += 1;
        wk->vel_x = -1;
    }
    if (wk->vel_x != Sys->unk_03B[0xC6]) {
        if (wk->unk_022 == 4) {
            wk->vel_x = Sys->unk_03B[0xC6];
            CpSnd_st_vo_Req(9);
            vol = (0x180 - (scroll_work[3] + 0xC0)) / 48 * 8 + 0x40;
            if (vol & 0x80) {
                vol = 0x7F;
            }
            CpSnd_st_vol_Req(wk, 9, vol);
        }
    }
    wk->disp_flags = 0x11;
    v = stg_get_initpos(M2C_FIELD(wk, u8 *, 0x21));
    *(V3f *)((u8 *)wk + 0x48) = st09_s018_scl[v];
    t = wk->timer + 1;
    wk->timer = t;
    if (t >= wk->unk_022 * 16) {
        wk->timer = 0;
    }
    wk->model_id = wk->unk_023 + wk->timer / wk->unk_022;
    wk->model = model_work;
    if (wk->unk_022 == 4) {
        c = ((u8 *)wk)[0x8F] + 1;
        ((u8 *)wk)[0x8F] = c;
        if ((c & 0xFF) >= 0x78) {
            wk->unk_08F = 0;
            vol = (0x180 - (scroll_work[3] + 0xC0)) / 48 * 8 + 0x40;
            if (vol & 0x80) {
                vol = 0x7F;
            }
            CpSnd_st_vol_Req(wk, 9, vol);
        }
    }
}

typedef struct { f32 x, y, z; } V3f;
extern V3f st09_s018_scl[];
extern u8 model_work[];
void st09_04_move(PLW *wk);
void st09_04_move(PLW *wk) {
#pragma divbyzerocheck on
    s32 v;
    s16 t;

    wk->disp_flags = 0x11;
    v = stg_get_initpos(M2C_FIELD(wk, u8 *, 0x21));
    *(V3f *)((u8 *)wk + 0x48) = st09_s018_scl[v];
    t = wk->timer + 1;
    wk->timer = t;
    if (t >= wk->unk_022 * 12) {
        wk->timer = 0;
    }
    wk->model_id = wk->unk_023 + wk->timer / wk->unk_022;
    wk->model = model_work;
}
#pragma divbyzerocheck off

extern s8 scroll_work[];
extern u8 st09_s030_pos[];
void st09_05_move(PLW *wk);
void st09_05_move(PLW *wk) {
    wk->disp_flags = 1;
    if ((s8)++wk->step >= 0x10) {
        wk->step = 0;
    }
    wk->pos3d_y = stg_tblmove_calc(st09_s030_pos, 0x10, wk->step, 4);
    if (scroll_work[0x3D] != 0) {
        f32 value = wk->pos3d_y;
        wk->pos3d_y = 4.0f * value;
    }
}
