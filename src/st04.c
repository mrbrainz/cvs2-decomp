#include "common.h"
#include "plw.h"
#include "m2c.h"

extern void (*st04_wk_jmp_tbl__38[])();
void st04_wk_move();
void st04_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st04_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st04_00_move();
void st04_00_move(void *arg0) {
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    s8 temp_a1;

    fa_arg0_4 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_28->v = 0x2000;
    temp_a1 = fa_arg0_4->v;
    switch (temp_a1) {                              /* irregular */
    case 0:
        fa_arg0_4->v = (s8) (temp_a1 + 1);
        /* fallthrough */
    case 1:
        break;
    }
}

void stage_wk_move();
struct stage_v3 { f32 x,y,z; };
extern u8 model_work[];
extern u8 st04_s026_ang[];
extern u8 st04_s026_pos[];
static void st04_01_pull_sub(s32 arg0, s32 arg1);
static void st04_01_pull_sub(s32 arg0, s32 arg1) {
    extern void stage_wk_move(void);
    void *temp_v0;
    void *temp_v1;

    temp_v0 = (void *) (Pull_work(arg0, 7, 2));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) (arg1 + 0x1A);
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s8 *, 0x23);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 5;
        temp_v1 = st04_s026_pos + (arg1 * 0xC);
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x54) = *(struct stage_v3 *)temp_v1;
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_v3 *)((u8 *)temp_v0 + 0x54);
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x70) = *(struct stage_v3 *)st04_s026_ang;
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x7C) = *(struct stage_v3 *)((u8 *)temp_v0 + 0x70);
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x3007;
        M2C_FIELD(temp_v0, s32 *, 0xBC) = (s32) (arg0 + 0xC0);
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
    }
}

void CpSnd_sw_vo_Req(PLW *wk, s32 arg1);
void CpSnd_st_pan_Req(PLW *wk, s32 arg1, s32 arg2);
void CpSnd_st_vol_Req(PLW *wk, s32 arg1, s32 arg2);
f32 stg_tblmove_calc(void *, s32, s32, s32);
extern s32 st04_s001_ang_y[];
extern s32 st04_s001_pos_x[];
extern s32 st04_s001_pos_z[];
extern s32 bus_wp;
void st04_01_move(PLW *wk);
void st04_01_move(PLW *wk) {
    f32 z;
    f32 vol;
    s32 t;
    s32 ok;

    if (Sys->unk_03B[0xC6] != 0) {
        wk->unk_023 = 0xC;
        wk->model_id = wk->unk_023;
        wk->model = model_work;
    }
    bus_wp = (s32)wk;
    if (wk->vel_x != Sys->unk_03B[0xC6]) {
        wk->vel_x = Sys->unk_03B[0xC6];
        CpSnd_sw_vo_Req(wk, 8);
        CpSnd_st_vol_Req(wk, 8, 0);
    }
    switch (wk->routine_0) {
    case 0:
        wk->routine_0++;
        wk->disp_flags = 0x2005;
        wk->pos3d_y = 2.5f;
        wk->pos3d_x = 144.0f;
        wk->pos3d_z = -19.0f;
        wk->rot_y = 180.0f;
        wk->vel_x = -1;
        st04_01_pull_sub((s32)wk, 0);
        st04_01_pull_sub((s32)wk, 1);
        break;
    case 1:
        wk->routine_0++;
        wk->timer = 0xF0;
        wk->unk_022 = 0;
        wk->pos3d_x = 144.0f;
        wk->pos3d_z = -19.0f;
        wk->rot_y = 180.0f;
        wk->unk_08F = 0;
        if (wk->vel_x != Sys->unk_03B[0xC6]) {
            wk->vel_x = Sys->unk_03B[0xC6];
            CpSnd_sw_vo_Req(wk, 8);
            CpSnd_st_vol_Req(wk, 8, 0);
        }
    case 2:
        wk->timer--;
        t = wk->timer;
        if (t == 0) {
            wk->routine_0++;
            wk->unk_08F = 8;
            break;
        }
        if (!((s16)t & 3)) {
            *(u8 *)&wk->unk_08F += 2;
            CpSnd_st_vol_Req(wk, 8, (u8)wk->unk_08F);
        }
        if (!(wk->timer & 0x1F)) {
            CpSnd_st_pan_Req(wk, 8, 16 - ((u8)wk->unk_08F >> 4));
        }
        break;
    case 3:
        t = wk->timer + 1;
        wk->timer = t;
        if ((s16)t >= 0x168) {
            wk->timer = 0;
        }
        t = wk->timer2 + 1;
        wk->timer2 = t;
        if ((s16)t >= 0x5DC) {
            wk->timer2 = 0;
            wk->unk_022 = 0;
            wk->routine_0 = 1;
        } else {
            wk->unk_022 = 1;
            wk->pos3d_x = stg_tblmove_calc(st04_s001_pos_x, 0x640, wk->timer2, 0x10);
            wk->pos3d_z = stg_tblmove_calc(st04_s001_pos_z, 0x640, wk->timer2, 0x10);
            wk->rot_y = stg_tblmove_calc(st04_s001_ang_y, 0x640, wk->timer2, 0x10);
        }
        if (!(wk->timer2 & 7)) {
            z = wk->pos3d_z;
            ok = (z >= -512.0f);
            if (ok != 0) {
                z = -z;
                vol = (512.0f - z) / 4.0f;
            } else {
                vol = 0.0f;
            }
            CpSnd_st_vol_Req(wk, 8, (u32)vol);
        }
        t = wk->timer2;
        if (!(t & 0xF)) {
            if (t >= 0x15E && t < 0x35F) {
                *(u8 *)&wk->unk_08F -= 1;
                if ((u8)wk->unk_08F & 0x80) {
                    wk->unk_08F = 0;
                }
            }
            CpSnd_st_pan_Req(wk, 8, (u8)wk->unk_08F);
        }
        break;
    }
}

void st04_02_move(PLW *wk);
void st04_02_move(PLW *wk) {
    PLW *o;
    if (Sys->unk_03B[0xC6] != 0) {
        wk->disp_on = 0;
        Push_work(wk);
        return;
    }
    o = wk->owner;
    switch (wk->routine_0) {
    case 0:
        if (o->unk_022 != 0 && o->pos3d_x <= 0.77) {
            wk->routine_0++;
        }
        break;
    case 1:
        if (o->unk_022 == 0) {
            wk->routine_0++;
        }
        break;
    case 2:
        if (M2C_FIELD(wk, u8 *, 0x21) == 3) {
            if (o->unk_022 != 0 && o->pos3d_x <= 25.0f) {
                wk->routine_0 = 6;
            }
        } else if (o->unk_022 != 0 && o->pos3d_x <= -5.0f) {
            wk->routine_0++;
            wk->disp_flags |= 0x20;
            wk->timer = 10;
            wk->unk_070 = 1.0f / wk->timer;
        }
        break;
    case 3:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->alpha = 0;
            wk->routine_0++;
            wk->timer = 10;
            wk->unk_023 = wk->unk_021 + 13;
            wk->model_id = wk->unk_023;
            wk->model = model_work;
        } else {
            wk->alpha = wk->alpha - wk->unk_070;
        }
        break;
    case 4:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->routine_0++;
            wk->alpha = 1.0f;
            wk->disp_flags &= ~0x20;
        } else {
            wk->alpha = wk->alpha + wk->unk_070;
        }
        break;
    case 6:
        wk->disp_on = 0;
        break;
    }
}

void st04_03_move();
void st04_03_move(void *arg0) {
    if (Sys->unk_03B[0xC6] == 0) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x28) = 0x2000;
}

void st04_04_move(PLW *wk);
void st04_04_move(PLW *wk) {
    s16 time;
    if (wk->unk_022 == 0 && Sys->unk_03B[0xC6] != 0) {
        wk->disp_on = 0;
        Push_work(wk);
        return;
    }
    wk->disp_flags = 0x2000;
    time = ++wk->timer;
    if (time >= 0x20) {
        wk->timer = 0;
    }
    wk->model_id = wk->unk_023 + wk->timer / 16;
    wk->model = model_work;
}

void st04_05_move();
void st04_05_move(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (4.0f * (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x18), s16 *, 0x1C));
}

void st04_06_move();
void st04_06_move(void *arg0) {
    if (Sys->unk_03B[0xC6] == 0) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x28) = 0x2000;
}

void st04_07_move();
void st04_07_move(void *arg0) {
    if (Sys->unk_03B[0xC6] != 0) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        Push_work();
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x28) = 0x2000;
}

extern u8 model_work[];
extern s32 bus_wp;
static void st04_08_pull_sub2(s32 arg0);
static void st04_08_pull_sub2(s32 arg0) {
    u8 i;
    void *temp_v0;

    for (i = 0; i < 4; i++) {
        temp_v0 = (void *) (Pull_work(arg0, 7, 2));
        if (temp_v0 == 0) {
            break;
        }
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) (((s8) i) + 5);
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s8 *, 0x23);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 2;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) i;
        M2C_FIELD(temp_v0, s8 *, 0x22) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x30) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x34) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x38) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x2021;
        M2C_FIELD(temp_v0, s32 *, 0x60) = 0x3F800000;
        M2C_FIELD(temp_v0, s32 *, 0x18) = (s32) bus_wp;
    }
}

void st04_08_move(PLW *wk);
void st04_08_move(PLW *wk) {
    s8 step;
    wk->disp_on = 0;
    step = wk->routine_0;
    switch (step) {
    case 0:
        wk->routine_0 = step + 1;
        bus_wp = 0;
        break;
    case 1:
        if (bus_wp != 0) {
            st04_08_pull_sub2((s32)wk);
            Push_work(wk);
        }
        break;
    }
}

void st04_09_move(PLW *wk);
void st04_09_move(PLW *wk) {
    PLW *bw;

    switch (wk->routine_0) {
    case 0:
        wk->disp_on = 0;
        if (Sys->unk_03B[0xC6] != 0) {
            wk->routine_0 += 1;
            wk->disp_on = 1;
            break;
        }
        bw = (PLW *)bus_wp;
        if (bw != 0 && bw->unk_022 != 0 && (double)bw->pos3d_x <= 0.77) {
            wk->routine_0 += 1;
            wk->disp_on = 1;
        }
        break;
    case 1:
        break;
    }
}
