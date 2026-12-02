#include "common.h"
#include "plw.h"
#include "m2c.h"
void st08_00_move();

extern void (*st08_wk_jmp_tbl__38[])();
void st08_wk_move();
void st08_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st08_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st08_00_move(void) {

}

extern u8 model_work[];
s32 fptodp(f32);
void st08_01_move_002D28A0(void *arg0);
void st08_01_move_002D28A0(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x30]; f32 v; } *fa_arg0_30;
    struct { s8 p[0x34]; f32 v; } *fa_arg0_34;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    s16 temp_v1;

    fa_arg0_88 = (void *)arg0;
    fa_arg0_34 = (void *)arg0;
    fa_arg0_30 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    if (_dpfle(fptodp(fa_arg0_34->v), -40.0) != 0) {
        fa_arg0_30->v = (f32) M2C_FIELD(arg0, f32 *, 0x54);
        fa_arg0_34->v = 40.0f;
    }
    fa_arg0_30->v = (f32) (0.1f + fa_arg0_30->v);
    fa_arg0_34->v = (f32) (fa_arg0_34->v - 2.0f);
    fa_arg0_88->v = (s16) (((s32) (M2C_FIELD(arg0, s8 *, 0x23) + fa_arg0_1C->v) % 5) + 1);
    M2C_FIELD(arg0, u8 **, 0x2C) = model_work;
    temp_v1 = fa_arg0_1C->v + 1;
    fa_arg0_1C->v = temp_v1;
    if ((s16) temp_v1 >= 5) {
        fa_arg0_1C->v = 0;
    }
}

extern s8 scroll_work[];
extern u8 model_work[];
void st08_02_move(u8 *arg0);
void st08_02_move(u8 *arg0) {
    s16 temp_v1;
    s32 var_a2;

    *(s32 *)(arg0 + 0x28) = 0;
    if (scroll_work[0x3D] != 0) {
        *(s32 *)(arg0 + 0x28) = 0x400;
        *(s32 *)(arg0 + 0x6C) = 0x3DCCCCCD;
        *(s32 *)(arg0 + 0x68) = 0x3DCCCCCD;
        *(s32 *)(arg0 + 0x64) = 0x3DCCCCCD;
    }

    temp_v1 = *(s16 *)(arg0 + 0x1C) + 1;
    *(s16 *)(arg0 + 0x1C) = temp_v1;
    if (temp_v1 >= 0x18) {
        *(s16 *)(arg0 + 0x1C) = 0;
    }

    var_a2 = *(s16 *)(arg0 + 0x1C) / 4;

    *(s16 *)(arg0 + 0x88) = *(s8 *)(arg0 + 0x23) + var_a2;
    *(u8 **)(arg0 + 0x2C) = model_work;
}

extern s8 scroll_work[];
void st08_03_move();
void st08_03_move(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x64]; s32 v; } *fa_arg0_64;
    struct { s8 p[0x68]; s32 v; } *fa_arg0_68;
    struct { s8 p[0x6c]; s32 v; } *fa_arg0_6C;
    fa_arg0_6C = (void *)arg0;
    fa_arg0_68 = (void *)arg0;
    fa_arg0_64 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_28->v = 0;
    if (scroll_work[0x3d] != 0) {
        fa_arg0_28->v = 0x400;
        fa_arg0_6C->v = 0x3DCCCCCD;
        fa_arg0_68->v = 0x3DCCCCCD;
        fa_arg0_64->v = 0x3DCCCCCD;
    }
}

void st08_04_move(PLW *wk);
void st08_04_move(PLW *wk) {
    wk->model_id = wk->unk_023;
    wk->model = model_work;
    if (scroll_work[0x3D] != 0) {
        wk->model_id = wk->unk_023 + 1;
        wk->model = model_work;
    }
}

M2C_UNK CpSnd_st_pan_Req(PLW *, s32, s8);
extern s8 st08_s006_chr[];
extern s8 st08_s006_pos[];
void st08_05_move(PLW *arg0);
void st08_05_move(PLW *arg0) {
    s16 temp_v1_3;
    s32 temp_s1;
    s32 temp_s1_2;
    s8 temp_v1;
    s32 temp_v1_2;

    if (arg0->routine_0 == 0) {
        arg0->disp_on = 0;
        if (scroll_work[0x3d] != 0) {
            arg0->routine_0 += 1;
            arg0->timer = (arg0->timer + 1) & 0xF;
            arg0->timer2 = 0;
            arg0->disp_flags = 1;
            arg0->pos3d_x = 15.0f * (f32) (*((s8 *)st08_s006_pos + arg0->timer) - 5);
            temp_v1 = arg0->unk_022;
            if (temp_v1 == 0) {
                temp_s1 = (!(Rnd() & 1) ? 8 : 9) & 0xFF;
                CpSnd_sw_vo_Req(arg0, temp_s1);
                CpSnd_st_pan_Req(arg0, temp_s1, *((s8 *)st08_s006_pos + arg0->timer));
                return;
            }
            if ((s8) temp_v1 == 1) {
                temp_s1_2 = (!(Rnd() & 1) ? 0xA : 0xB) & 0xFF;
                CpSnd_sw_vo_Req(arg0, temp_s1_2);
                CpSnd_st_pan_Req(arg0, temp_s1_2, *((s8 *)st08_s006_pos + arg0->timer));
            }
        }
    } else {
        if (arg0->unk_022 != 0) {
            if (!(arg0->timer & 1)) {
            } else {
                arg0->disp_on = 0;
            }
        } else if (arg0->timer & 1) {
        } else {
            arg0->disp_on = 0;
        }
        temp_v1_2 = *(s8 *)(arg0->unk_022 * 8 + (st08_s006_chr + arg0->timer2));
        if (temp_v1_2 == 0) {
            arg0->disp_on = 0;
        } else {
            arg0->model_id = temp_v1_2;
            arg0->model = model_work;
        }
        temp_v1_3 = arg0->timer2 + 1;
        arg0->timer2 = temp_v1_3;
        if ((s16) temp_v1_3 >= 8) {
            arg0->routine_0 = 0;
        }
    }
}

void st08_06_move(PLW *wk);
void st08_06_move(PLW *wk) {
    s16 time = ++wk->timer;
    if (time >= wk->unk_022 * 2) {
        wk->timer = 0;
    }
    wk->model_id = wk->unk_023 + wk->timer / 2;
    wk->model = model_work;
}

void st08_07_move(PLW *wk);
void st08_07_move(PLW *wk) {
    s16 time = ++wk->timer;
    s32 frame;
    if (time >= wk->unk_022 * 4) {
        wk->timer = 0;
    }
    frame = wk->timer / 2;
    if (frame & 1) {
        wk->disp_on = 0;
    } else {
        wk->model_id = wk->unk_023 + frame / 2;
        wk->model = model_work;
    }
}

s64 stg_mdlmove_calc(M2C_UNK *, M2C_UNK, s16, M2C_UNK);
extern u8 st08_s060_chr[];
void st08_08_move(void *arg0);
void st08_08_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    s16 temp_v0;
    s32 value;

    fa_arg0_88 = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    temp_v0 = fa_arg0_1C->v + 1;
    fa_arg0_1C->v = temp_v0;
    if ((s16) temp_v0 >= 0xC0) {
        fa_arg0_1C->v = 0;
    }
    value = (s16) stg_mdlmove_calc((void *)st08_s060_chr, 0xC0, fa_arg0_1C->v, 6);
    fa_arg0_88->v = value + M2C_FIELD(arg0, s8 *, 0x23);
    M2C_FIELD(arg0, u8 **, 0x2C) = model_work;
}
