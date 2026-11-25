#include "common.h"
#include "plw.h"
/* D16: data tables typed from asm load widths (try/scratch/d16/census2.py) and row strides; sizes from symbol_addrs */
extern f32 dm09_01_04_arrive[57];
#include "m2c.h"
extern void (*dm09_01_move_jp__38[])();
void dm09_01_move();

void dm09_01_move(PLW *wk) {
    dm09_01_move_jp__38[wk->unk_020]();
}

void dm09_01_0000();
void dm09_01_0000(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    struct { s8 p[0x28]; s32 v; } *fa_wk_28;
    struct { s8 p[0x50]; f32 v; } *fa_wk_50;
    struct { s8 p[0x5c]; f32 v; } *fa_wk_5C;
    struct { s8 p[0x64]; f32 v; } *fa_wk_64;
    struct { s8 p[0x68]; s32 v; } *fa_wk_68;
    struct { s8 p[0x6c]; s32 v; } *fa_wk_6C;
    struct { s8 p[0x70]; f32 v; } *fa_wk_70;
    s8 temp_a2;

    fa_wk_70 = (void *)wk;
    fa_wk_6C = (void *)wk;
    fa_wk_68 = (void *)wk;
    fa_wk_64 = (void *)wk;
    fa_wk_5C = (void *)wk;
    fa_wk_50 = (void *)wk;
    fa_wk_28 = (void *)wk;
    fa_wk_1E = (void *)wk;
    fa_wk_1C = (void *)wk;
    temp_a2 = wk->unk_004;
    switch (temp_a2) {                              /* irregular */
    case 0:
        wk->unk_004 = temp_a2 + 1;
        wk->unk_002 = 1;
        fa_wk_28->v = (s32) (fa_wk_28->v | 0x400);
        fa_wk_6C->v = 0;
        fa_wk_68->v = 0;
        fa_wk_64->v = 0.0f;
        fa_wk_1C->v = 0x64;
        fa_wk_1E->v = 0xA0;
        fa_wk_5C->v = (f32) ((wk->unk_078 - fa_wk_50->v) / (f32) fa_wk_1C->v);
        fa_wk_70->v = (f32) (0.15f / (f32) fa_wk_1C->v);
        break;
    case 1:
        fa_wk_1C->v = (s16) (fa_wk_1C->v - 1);
        fa_wk_1E->v = (s16) (fa_wk_1E->v - 1);
        if (fa_wk_1C->v <= 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            CpSnd_cm_sd_Req(0x6B, 8);
            break;
        }
        fa_wk_50->v = (f32) (fa_wk_50->v + fa_wk_5C->v);
        fa_wk_64->v = (f32) (fa_wk_64->v + fa_wk_70->v);
        break;
    case 2:
        fa_wk_1E->v = (s16) (fa_wk_1E->v - 1);
        if (fa_wk_1E->v <= 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            break;
        }
        break;
    case 3:
        Push_work();
        break;
    }
}

void dm09_01_0001(PLW *wk);
void dm09_01_0001(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    struct { s8 p[0x28]; s32 v; } *fa_wk_28;
    struct { s8 p[0x50]; f32 v; } *fa_wk_50;
    struct { s8 p[0x5c]; f32 v; } *fa_wk_5C;
    struct { s8 p[0x64]; f32 v; } *fa_wk_64;
    struct { s8 p[0x68]; f32 v; } *fa_wk_68;
    struct { s8 p[0x6c]; f32 v; } *fa_wk_6C;
    s8 temp_a1;

    fa_wk_6C = (void *)wk;
    fa_wk_68 = (void *)wk;
    fa_wk_64 = (void *)wk;
    fa_wk_5C = (void *)wk;
    fa_wk_50 = (void *)wk;
    fa_wk_28 = (void *)wk;
    fa_wk_1E = (void *)wk;
    fa_wk_1C = (void *)wk;
    temp_a1 = wk->unk_004;
    switch (temp_a1) {
    case 0:
        fa_wk_1C->v = (s16) (fa_wk_1C->v - 1);
        if (fa_wk_1C->v <= 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 1;
            fa_wk_1C->v = 0x3C;
            fa_wk_5C->v = (f32) ((wk->unk_078 - fa_wk_50->v) / (f32) fa_wk_1C->v);
        }
        break;
    case 1:
        fa_wk_1C->v = (s16) (fa_wk_1C->v - 1);
        if (fa_wk_1C->v <= 0) {
            wk->unk_004 += 1;
            fa_wk_28->v = (s32) (fa_wk_28->v | 0x400);
            fa_wk_64->v = 1.0f;
            fa_wk_68->v = 1.0f;
            fa_wk_6C->v = 1.0f;
            fa_wk_1E->v = 0x1E;
            fa_wk_5C->v = (f32) (1.0f / (f32) fa_wk_1E->v);
            break;
        }
        fa_wk_50->v = (f32) (fa_wk_50->v + fa_wk_5C->v);
        break;
    case 2:
        fa_wk_1E->v = (s16) (fa_wk_1E->v - 1);
        if (fa_wk_1E->v <= 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            break;
        }
        {
            f32 t = fa_wk_64->v - fa_wk_5C->v;
            fa_wk_64->v = t;
            fa_wk_6C->v = t;
            fa_wk_68->v = t;
        }
        break;
    case 3:
        Push_work();
        break;
    }
}

void dm09_01_0002();
void dm09_01_0002(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x38]; f32 v; } *fa_wk_38;
    struct { s8 p[0x48]; f32 v; } *fa_wk_48;
    struct { s8 p[0x54]; f32 v; } *fa_wk_54;
    struct { s8 p[0x58]; f32 v; } *fa_wk_58;
    struct { s8 p[0x5c]; f32 v; } *fa_wk_5C;
    struct { s8 p[0x7c]; f32 v; } *fa_wk_7C;
    s8 temp_a2;

    fa_wk_7C = (void *)wk;
    fa_wk_5C = (void *)wk;
    fa_wk_58 = (void *)wk;
    fa_wk_54 = (void *)wk;
    fa_wk_48 = (void *)wk;
    fa_wk_38 = (void *)wk;
    fa_wk_1C = (void *)wk;
    temp_a2 = wk->unk_004;
    switch (temp_a2) {                              /* irregular */
    case 0:
        wk->unk_004 = temp_a2 + 1;
        wk->unk_002 = 1;
        fa_wk_1C->v = 0xA0;
        fa_wk_54->v = (f32) ((wk->unk_070 - fa_wk_7C->v) / (f32) fa_wk_1C->v);
        fa_wk_5C->v = (f32) ((wk->unk_078 - fa_wk_38->v) / (f32) fa_wk_1C->v);
        fa_wk_58->v = (f32) ((wk->unk_074 - fa_wk_48->v) / (f32) fa_wk_1C->v);
        break;
    case 1:
        fa_wk_1C->v = (s16) (fa_wk_1C->v - 1);
        if (fa_wk_1C->v <= 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            break;
        }
        fa_wk_7C->v = (f32) (fa_wk_7C->v + fa_wk_54->v);
        fa_wk_38->v = (f32) (fa_wk_38->v + fa_wk_5C->v);
        fa_wk_48->v = (f32) (fa_wk_48->v + fa_wk_58->v);
        break;
    case 2:
        Push_work();
        break;
    }
}

void dm09_01_0003(PLW *wk);
void dm09_01_0003(PLW *wk) {
    f32 *p_a0;
    f32 t0, t1, t2;
    s16 k;
    s16 n;
    s32 m;
    s8 st;

    st = wk->unk_004;
    p_a0 = (f32 *)((u8 *)wk + 0xA0);
    switch (st) {
    case 0:
        wk->unk_004 = st + 1;
        wk->timer = 0x64;
        wk->timer2 = 0xA0;
        wk->disp_flags = wk->disp_flags | 0x400;
        wk->scale_z_bits = 0;
        wk->scale_y_bits = 0;
        wk->scale_x_bits = 0;
        wk->unk_070 = 0.15f / (f32)wk->timer;
        break;
    case 1:
        wk->timer = wk->timer - 1;
        wk->timer2 = wk->timer2 - 1;
        if (wk->timer <= 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 1;
            wk->disp_flags = wk->disp_flags | 0x20;
            wk->scale_x = 0.15f;
            wk->alpha = 1.0f;
            wk->timer = 0x5A - wk->timer2;
            n = wk->timer;
            m = n * (n - 1);
            k = n + (m / 2);
            t0 = wk->unk_070;
            t0 = (t0 - wk->unk_030) / (f32)k;
            wk->unk_070 = t0;
            wk->unk_054 = t0;
            t1 = (wk->unk_074 - wk->unk_034) / (f32)k;
            wk->unk_074 = t1;
            wk->unk_058 = t1;
            t2 = (wk->unk_078 - wk->unk_050) / (f32)k;
            wk->unk_078 = t2;
            wk->unk_05C = t2;
            *p_a0 = 1.0f / (f32)wk->timer;
            break;
        }
        wk->scale_x = wk->scale_x + wk->unk_070;
        break;
    case 2:
        wk->timer = wk->timer - 1;
        if (wk->timer <= 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            break;
        }
        wk->unk_030 = wk->unk_030 + wk->unk_054;
        wk->unk_054 = wk->unk_054 + wk->unk_070;
        wk->unk_034 = wk->unk_034 + wk->unk_058;
        wk->unk_058 = wk->unk_058 + wk->unk_074;
        wk->unk_050 = wk->unk_050 + wk->unk_05C;
        wk->unk_05C = wk->unk_05C + wk->unk_078;
        wk->alpha = wk->alpha - *p_a0;
        break;
    case 3:
        Push_work();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/dm09_16EC20", dm09_spko_set);
