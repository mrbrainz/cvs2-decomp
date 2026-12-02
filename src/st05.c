#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void st05_00_move();
extern void (*st05_wk_jmp_tbl__38[])();
void st05_wk_move();
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;

void st05_wk_move(void *arg0) {
    st05_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st05_00_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
}

static void ship_se_req(PLW *wk);
static void ship_se_req(PLW *wk) {
    SYS *sys = Sys;
    if (wk->vel_y != sys->unk_03B[0xC6]) {
        wk->vel_y = sys->unk_03B[0xC6];
        CpSnd_sw_vo_Req(wk, 8);
        CpSnd_st_pan_Req(wk, 8, 8);
    }
}

static void st05_01_pull_sub(s32 arg0);
static void st05_01_pull_sub2(s32 arg0);
static void st05_01_pull_sub4(s32 arg0);
static void st05_01_pull_sub5(s32 arg0);
static void st05_01_pull_sub6(s32 arg0);
static void st05_01_pull_sub7(s32 arg0);
extern s16 scroll_work[];
void st05_01_move(PLW *arg0);
void st05_01_move(PLW *arg0) {
    s8 st;
    s16 t;

    st = arg0->routine_0;
    switch (st) {
    case 0:
        arg0->routine_0 = st + 1;
        arg0->scale_z = 0.1f;
        arg0->scale_y = 0.1f;
        arg0->scale_x = 0.1f;
        st05_01_pull_sub((s32)arg0);
        st05_01_pull_sub2((s32)arg0);
        st05_01_pull_sub4((s32)arg0);
        st05_01_pull_sub5((s32)arg0);
        st05_01_pull_sub6((s32)arg0);
        st05_01_pull_sub7((s32)arg0);
        arg0->unk_05C = -arg0->pos3d_z / 1020.0f;
        arg0->unk_058 = (1.0f - arg0->scale_x) / 1020.0f;
        arg0->timer2 = 0x3FC;
        arg0->timer = 0x7F;
        arg0->unk_08F = 0;
        arg0->vel_y = -1;
        break;
    case 1:
        if (scroll_work[0x20] < 0) {
            arg0->routine_0 = st + 1;
            ship_se_req(arg0);
        }
        break;
    case 2:
        ship_se_req(arg0);
        arg0->timer2--;
        arg0->scale_x = arg0->scale_x + arg0->unk_058;
        arg0->scale_y = arg0->scale_y + arg0->unk_058;
        arg0->scale_z = arg0->scale_z + arg0->unk_058;
        arg0->pos3d_z = arg0->pos3d_z + arg0->unk_05C;
        if (arg0->timer2 < 0x28F) {
            arg0->routine_0++;
            cam_shake_set(5);
            CpSnd_sw_vo_Req(arg0, 0xC);
        }
        t = arg0->timer - 1;
        arg0->timer = t;
        if (t < 0) {
            arg0->timer = 0x91;
            (*(u8 *)&arg0->unk_08F)++;
            CpSnd_st_pan_Req(arg0, 8, *(u8 *)&arg0->unk_08F + 8);
        }
        break;
    case 3:
        ship_se_req(arg0);
        arg0->timer2--;
        if (arg0->timer2 <= 0) {
            arg0->routine_0++;
            arg0->pos3d_z = 0.0f;
            arg0->scale_x = 1.0f;
            arg0->scale_y = 1.0f;
            arg0->scale_z = 1.0f;
        } else {
            arg0->pos3d_z = arg0->pos3d_z + arg0->unk_05C;
            arg0->scale_x = arg0->scale_x + arg0->unk_058;
            arg0->scale_y = arg0->scale_y + arg0->unk_058;
            arg0->scale_z = arg0->scale_z + arg0->unk_058;
        }
        t = arg0->timer - 1;
        arg0->timer = t;
        if (t < 0) {
            arg0->timer = 0x91;
            (*(u8 *)&arg0->unk_08F)++;
            CpSnd_st_pan_Req(arg0, 8, *(u8 *)&arg0->unk_08F + 8);
        }
        break;
    case 4:
        return;
    }
    if (!(arg0->timer2 & 7)) {
        f32 f = arg0->pos3d_z;
        CpSnd_st_vol_Req(arg0, 8, (u32)((f <= -1024.0f ? 0 : 1) ? (1023.0f - (f32)-f) / 8.0f : 0.0f));
    }
}

void st05_02_move(PLW *wk);
void st05_02_move(PLW *wk) {
    s8 temp_a2;
    PLW *temp_a3;

    temp_a3 = wk->owner;
    *(V3f *)((u8 *)wk + 0x30) = *(V3f *)((u8 *)temp_a3 + 0x30);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a3 + 0x48);
    temp_a2 = wk->routine_0;
    switch (temp_a2) {
    case 0:
        wk->routine_0 = temp_a2 + 1;
        wk->disp_on = 1;
    case 1:
        if (temp_a3->routine_0 >= 4) {
            wk->routine_0 += 1;
            if ((u8) wk->unk_021 != 0) {
                wk->disp_on = 0;
                wk->routine_0 += 1;
            }
        }
        break;
    case 2:
        break;
    case 3:
        Push_work(wk);
        break;
    }
}

static void st05_03_pull_sub(s32 arg0);
void st05_03_move(PLW *wk);
void st05_03_move(PLW *wk) {
    s8 step = wk->routine_0;
    PLW *owner = wk->owner;
    switch (step) {
    case 0:
        if (owner->routine_0 >= 4) {
            wk->routine_0 = step + 1;
            wk->disp_on = 1;
            wk->timer = 0xF0;
            wk->scale_x = (wk->unk_054 - wk->pos3d_x) / (f32)wk->timer;
            wk->scale_z = (wk->unk_05C - wk->pos3d_z) / (f32)wk->timer;
        }
        break;
    case 1:
        wk->timer--;
        if (wk->timer < 0) {
            wk->routine_0++;
            st05_03_pull_sub((s32)wk);
        } else {
            f32 v = wk->pos3d_x;
            wk->pos3d_x = v + wk->scale_x;
            v = wk->pos3d_z;
            wk->pos3d_z = v + wk->scale_z;
        }
    case 2:
        break;
    }
}

static s32 color_sub(f32 a, f32 b, void *arg0, s16 frames);
void st05_04_move(PLW *wk);
void st05_04_move(PLW *wk) {
    s8 step = wk->routine_0;
    PLW *owner = wk->owner;
    switch (step) {
    case 0:
        wk->routine_0 = step + 1;
        wk->disp_on = 1;
        break;
    case 1:
        if (owner->routine_0 > 0) {
            wk->routine_0 = step + 1;
            wk->unk_070_bits = 0x3F19999A;
            wk->unk_074_bits = 0x3F333333;
            wk->unk_078_bits = 0x3F666666;
        }
        break;
    case 2:
        if (color_sub(wk->unk_054, owner->pos3d_x, wk, 10)) {
            wk->routine_0++;
        }
    case 3:
        break;
    }
}

extern u8 model_work[];
static void st05_05_pull_sub(PLW *wk);
void st05_05_pull_sub2(void);
void st05_05_move(PLW *arg0);
void st05_05_move(PLW *arg0) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a1 = arg0->routine_0;
    temp_a2 = arg0->owner;
    switch (temp_a1) {
    case 0:
        arg0->routine_0 = temp_a1 + 1;
        arg0->disp_on = 1;
        /* fallthrough */
    case 1:
        if (temp_a2->routine_0 >= 4) {
            arg0->routine_0 += 1;
            arg0->pos3d_x = 61.884f;
            arg0->pos3d_y = 11.804f;
            arg0->pos3d_z = -107.959f;
            arg0->vel_x = 5;
            arg0->model_id = (s16) M2C_FIELD(arg0, s32 *, 0x90);
            arg0->model = model_work;
            arg0->timer = 0x168;
            arg0->unk_070 = 0.026013888f;
            arg0->unk_074 = -0.013888889f;
            arg0->unk_078 = 0.25666666f;
            st05_05_pull_sub(arg0);
            CpSnd_sw_vo_Req(arg0, 9);
            break;
        }
        *(V3f *)((u8 *)arg0 + 0x30) = *(V3f *)((u8 *)temp_a2 + 0x30);
        *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
        break;
    case 2:
        arg0->timer -= 1;
        if (arg0->timer < 0) {
            arg0->routine_0 += 1;
            st05_05_pull_sub2();
            CpSnd_sw_vo_Req(arg0, 0xA);
            break;
        }
        M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (M2C_FIELD(arg0, f32 *, 0x7C) + arg0->unk_070);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg0->unk_074);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg0->unk_078);
        break;
    case 3:
        break;
    }
}

static s32 color_add(f32 a, f32 b, void *arg0, s16 frames);
void st05_06_move(PLW *wk);
void st05_06_move(PLW *wk) {
    s8 step = wk->routine_0;
    PLW *owner = wk->owner;
    switch (step) {
    case 0:
        wk->routine_0 = step + 1;
        wk->disp_on = 1;
        wk->unk_070_bits = 0x3ECCCCCD;
        wk->unk_074_bits = 0x3F0CCCCD;
        wk->unk_078_bits = 0x3F400000;
    case 1:
        if (color_sub(owner->pos3d_z, wk->unk_05C, wk, 0x50)) {
            if ((u8)wk->unk_021 == 0) {
                wk->routine_0 = 3;
            } else {
                wk->routine_0++;
                wk->routine_1 = 0;
            }
        }
        break;
    case 2:
        if (color_add(owner->pos3d_z, wk->unk_058, wk, 0x50)) {
            wk->routine_0++;
        }
    case 3:
        break;
    }
}

void st05_07_move(PLW *wk);
void st05_07_move(PLW *wk) {
    s8 step = wk->routine_0;
    PLW *owner = wk->owner;
    switch (step) {
    case 0:
        wk->routine_0 = step + 1;
        wk->disp_on = 1;
        wk->unk_070_bits = 0x3ECCCCCD;
        wk->unk_074_bits = 0x3F0CCCCD;
        wk->unk_078_bits = 0x3F400000;
    case 1:
        if (owner->routine_0 >= 3) {
            wk->routine_0 += 1;
            wk->timer = 0x32;
            wk->unk_054 = (wk->unk_054 - wk->pos3d_x) / wk->timer;
            wk->unk_058 = (wk->unk_058 - wk->pos3d_y) / wk->timer;
            wk->unk_05C = (wk->unk_05C - wk->pos3d_z) / wk->timer;
        }
        break;
    case 2:
        if (color_sub(owner->pos3d_z, wk->scale_z, wk, 0x50)) {
            wk->routine_0 += 1;
        } else if (wk->timer != 0) {
            wk->timer -= 1;
            wk->pos3d_x = wk->pos3d_x + wk->unk_054;
            wk->pos3d_y = wk->pos3d_y + wk->unk_058;
            wk->pos3d_z = wk->pos3d_z + wk->unk_05C;
        }
        break;
    case 3:
        if ((u8)wk->unk_021 != 0) {
            wk->routine_0 = step + 1;
            wk->disp_on = 0;
        }
        break;
    case 4:
        Push_work();
        break;
    }
}

f32 stg_tblmove_calc(void *, s32, s32, s32);
extern s32 st05_s008_pos[];
void st05_08_move(PLW *wk);
void st05_08_move(PLW *wk) {
    s8 step = wk->routine_0;
    PLW *own = wk->owner;
    switch (step) {
    case 0:
        wk->routine_0++;
        wk->disp_on = 1;
    case 1:
        if (own->routine_0 >= 2) {
            wk->routine_0++;
            wk->timer = 0x154;
            wk->unk_054 = (wk->unk_054 - wk->pos3d_x) / (f32)wk->timer;
            wk->unk_058 = (wk->unk_058 - wk->pos3d_y) / (f32)wk->timer;
            wk->unk_05C = (wk->unk_05C - wk->pos3d_z) / (f32)wk->timer;
        }
        break;
    case 2:
        wk->timer--;
        if (wk->timer < 0) {
            wk->routine_0++;
            *(V3f *)((u8 *)wk + 0x54) = *(V3f *)((u8 *)wk + 0x30);
            wk->timer = 0;
            wk->timer2 = 0x50;
        } else {
            wk->pos3d_x = wk->pos3d_x + wk->unk_054;
            wk->pos3d_y = wk->pos3d_y + wk->unk_058;
            wk->pos3d_z = wk->pos3d_z + wk->unk_05C;
        }
        break;
    case 3:
        wk->timer2--;
        if (wk->timer2 < 0) {
            wk->routine_0++;
        } else {
            s32 tv = wk->timer + 1;
            wk->timer = tv;
            if ((s16)tv >= 0xC0) {
                wk->timer = 0;
            }
            { f32 wave = stg_tblmove_calc(st05_s008_pos, 0xC0, wk->timer, 8);
            wk->pos3d_y = wave + wk->unk_058; }
        }
        break;
    case 5:
        break;
    case 4:
        if (!(own->pos3d_z < wk->scale_z)) {
            wk->routine_0 = step + 1;
            wk->disp_on = 0;
        }
        break;
    }
}

extern u8 model_work[];
void st05_09_move(PLW *wk);
void st05_09_move(PLW *wk) {
    s8 step = wk->routine_0;
    switch (step) {
    case 0:
        wk->routine_0 = step + 1;
        wk->disp_on = 1;
        wk->timer = 0x168;
    case 1:
        wk->timer--;
        if (wk->timer < 0) {
            wk->routine_0++;
            switch (wk->vel_x) {
            case 0x38:
                wk->vel_x = 0x36;
                wk->model_id = M2C_FIELD(wk, s16 *, 0x90);
                wk->model = model_work;
                break;
            case 0x39:
                wk->vel_x = 0x37;
                wk->model_id = M2C_FIELD(wk, s16 *, 0x90);
                wk->model = model_work;
                break;
            }
        } else {
            f32 v = wk->pos3d_x;
            wk->pos3d_x = v + wk->unk_054;
            v = wk->pos3d_y;
            wk->pos3d_y = v + wk->unk_058;
            v = wk->pos3d_z;
            wk->pos3d_z = v + wk->unk_05C;
        }
    case 2:
        break;
    }
}

void st05_0A_move(void *arg0);
void st05_0A_move(void *arg0) {
    s8 temp_a2;
    s8 *p = (s8 *)arg0;
    void *temp_a3;
    f32 v;

    temp_a2 = p[4];
    temp_a3 = *(void **)((u8 *)arg0 + 0x18);
    switch (temp_a2) {
    case 0:
        if (M2C_FIELD(temp_a3, f32 *, 0x30) <= M2C_FIELD(arg0, f32 *, 0x70)) {
            p[4] = (s8) (temp_a2 + 1);
            p[2] = 1;
            M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (M2C_FIELD(temp_a3, s16 *, 0x1C) - 1);
            v = M2C_FIELD(arg0, f32 *, 0x54);
            M2C_FIELD(arg0, f32 *, 0x54) = (v - M2C_FIELD(arg0, f32 *, 0x30)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C);
            v = M2C_FIELD(arg0, f32 *, 0x58);
            M2C_FIELD(arg0, f32 *, 0x58) = (v - M2C_FIELD(arg0, f32 *, 0x34)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C);
            v = M2C_FIELD(arg0, f32 *, 0x5C);
            M2C_FIELD(arg0, f32 *, 0x5C) = (v - M2C_FIELD(arg0, f32 *, 0x38)) / (f32) M2C_FIELD(arg0, s16 *, 0x1C);
        }
        break;
    case 1:
        M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (M2C_FIELD(arg0, s16 *, 0x1C) - 1);
        if (M2C_FIELD(arg0, s16 *, 0x1C) < 0) {
            p[4] = (s8) (p[4] + 1);
            return;
        }
        v = M2C_FIELD(arg0, f32 *, 0x30);
        M2C_FIELD(arg0, f32 *, 0x30) = v + M2C_FIELD(arg0, f32 *, 0x54);
        v = M2C_FIELD(arg0, f32 *, 0x34);
        M2C_FIELD(arg0, f32 *, 0x34) = v + M2C_FIELD(arg0, f32 *, 0x58);
        v = M2C_FIELD(arg0, f32 *, 0x38);
        M2C_FIELD(arg0, f32 *, 0x38) = v + M2C_FIELD(arg0, f32 *, 0x5C);
        break;
    case 2:
        if (((s8 *)temp_a3)[4] >= 2) {
            p[4] = (s8) (temp_a2 + 1);
            p[2] = 0;
        }
        break;
    case 3:
        Push_work();
        break;
    }
}

s64 stg_mdlmove_calc(void *, s32, s16, s32);
extern u8 st05_s00B_chr[8];
void st05_0B_move(PLW *wk);
void st05_0B_move(PLW *wk) {
    s8 step = wk->routine_0;
    f32 v;
    s16 value;
    switch (step) {
    case 0:
        wk->routine_0 = step + 1;
        wk->disp_on = 1;
        wk->timer = 0x14;
        v = M2C_FIELD(wk, f32 *, 0x54);
        M2C_FIELD(wk, f32 *, 0x54) = (v - wk->pos3d_x) / (f32)wk->timer;
        v = M2C_FIELD(wk, f32 *, 0x58);
        M2C_FIELD(wk, f32 *, 0x58) = (v - wk->pos3d_y) / (f32)wk->timer;
        v = M2C_FIELD(wk, f32 *, 0x5C);
        M2C_FIELD(wk, f32 *, 0x5C) = (v - wk->pos3d_z) / (f32)wk->timer;
        CpSnd_sw_vo_Req(wk, 0xB);
        break;
    case 1:
        wk->timer--;
        if (wk->timer < 0) {
            wk->routine_0++;
            wk->timer2 = 0;
            break;
        }
        v = wk->pos3d_x;
        wk->pos3d_x = v + M2C_FIELD(wk, f32 *, 0x54);
        v = wk->pos3d_y;
        wk->pos3d_y = v + M2C_FIELD(wk, f32 *, 0x58);
        v = wk->pos3d_z;
        wk->pos3d_z = v + M2C_FIELD(wk, f32 *, 0x5C);
        break;
    case 2:
        if (wk->timer2 != 0) {
            wk->routine_0 = step + 1;
            wk->timer = 0;
            if ((u8)wk->unk_021 == 1) {
                CpSnd_sw_vo_Req(wk, 0xD);
            }
        }
        break;
    case 3:
        if (wk->unk_022 != 0) {
            PLW *o = wk->owner;
            if (o->routine_0 >= 4) {
                wk->routine_0 = step + 1;
                break;
            }
            value = (u8)o->unk_08F;
            wk->model_id = value + (s16)wk->vel_x;
            wk->model = model_work;
        } else {
            if ((s16)++wk->timer >= 0x18) {
                wk->routine_0 += 1;
                break;
            }
            value = (s16)stg_mdlmove_calc(st05_s00B_chr, 0x18, wk->timer, 3);
            wk->unk_08F = value;
            wk->model_id = value + (s16)wk->vel_x;
            wk->model = model_work;
        }
        break;
    case 4:
        break;
    }
}

extern u8 st05_s00B_chr[8];
void st05_0C_move(PLW *wk);
void st05_0C_move(PLW *wk) {
    PLW *owner = wk->owner;
    PLW *o2 = owner->owner;
    s8 step = wk->routine_0;
    switch (step) {
    case 0:
        if (o2->routine_0 >= 2) {
            wk->routine_0 = step + 1;
            wk->disp_on = 1;
            wk->timer = 0x32;
            wk->unk_054 = (wk->unk_054 - wk->pos3d_x) / wk->timer;
            wk->unk_058 = (wk->unk_058 - wk->pos3d_y) / wk->timer;
            wk->unk_05C = (wk->unk_05C - wk->pos3d_z) / wk->timer;
        }
        break;
    case 1:
        color_add(wk->unk_070, wk->pos3d_x, wk, 10);
        wk->timer -= 1;
        if (wk->timer < 0) {
            wk->routine_0 += 1;
        } else {
            wk->pos3d_x = wk->pos3d_x + wk->unk_054;
            wk->pos3d_y = wk->pos3d_y + wk->unk_058;
            wk->pos3d_z = wk->pos3d_z + wk->unk_05C;
        }
        break;
    case 2: {
        s16 t = wk->timer + 1;
        wk->timer = t;
        if (t >= 0x18) {
            wk->routine_0 += 1;
        } else {
            s16 value = (s16)stg_mdlmove_calc(st05_s00B_chr, 0x18, wk->timer, 3);
            wk->model_id = value + (s16)wk->vel_x;
            wk->model = model_work;
        }
        break;
    }
    case 3:
        wk->rot_x = owner->rot_x;
        break;
    }
}

void st05_0D_move(void *arg0);
void st05_0D_move(void *arg0) {
    s8 temp_a2;
    s8 *p = (s8 *)arg0;
    s8 *temp_a3;

    temp_a2 = p[4];
    temp_a3 = *(s8 **)((u8 *)arg0 + 0x18);
    switch (temp_a2) {
    case 0:
        p[4] = (s8) (temp_a2 + 1);
        p[2] = 1;
        /* fallthrough */
    case 1:
        if (temp_a3[4] >= 4) {
            p[4] = (s8) (p[4] + 1);
            if (*((u8 *)arg0 + 0x21) != 0) {
                p[2] = 0;
                p[4] = (s8) (p[4] + 1);
                return;
            }
        }
    case 2:
        break;
    case 3:
        Push_work();
        break;
    }
}

extern s32 st05_0c01_mx[];
extern void *st05_0c01_ang_adrs[];
void st05_0E_move(PLW *wk);
void st05_0E_move(PLW *wk) {
    s8 step = wk->routine_0;
    PLW *p = M2C_FIELD(wk, PLW **, 0x18);

    switch (step) {
    case 0:
        if (p->routine_0 >= 2) {
            wk->routine_0 = step + 1;
            wk->disp_on = 0;
            wk->timer = 0x32;
        }
        break;
    case 1:
        wk->timer--;
        if (wk->timer < 0) {
            wk->routine_0++;
            p->timer2 = 1;
            if (wk->unk_023 != 2) {
                M2C_FIELD(M2C_FIELD(wk, PLW **, 0x14), s16 *, 0x1E) = 1;
            }
            wk->timer = 0x18;
        }
        break;
    case 2:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->routine_0++;
        } else {
            break;
        }
    case 3:
        wk->routine_0++;
        wk->timer = 0;
    case 4: {
        s32 a1;
        if (++wk->timer >= st05_0c01_mx[wk->unk_023]) {
            wk->routine_0--;
        } else {
            M2C_FIELD(wk, f32 *, 0x7C) = stg_tblmove_calc(st05_0c01_ang_adrs[wk->unk_023], st05_0c01_mx[wk->unk_023], wk->timer, 0x10);
        }
        break;
    }
    }
}

extern s16 *st05_0f_adrs[1];
static void st05_0f_model_move(void *arg0);
static void st05_0f_model_move(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_arg0_1E;
    struct { s8 p[0x88]; s16 v; } *fa_arg0_88;
    struct { s8 p[0x90]; s32 v; } *fa_arg0_90;
    s16 *temp_a2;

    fa_arg0_90 = (void *)arg0;
    fa_arg0_88 = (void *)arg0;
    fa_arg0_1E = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    fa_arg0_1C->v = (s16) (fa_arg0_1C->v - 1);
    if (fa_arg0_1C->v <= 0) {
        fa_arg0_1E->v = (s16) (fa_arg0_1E->v + 1);
        if (fa_arg0_1E->v >= M2C_FIELD(arg0, s8 *, 7)) {
            fa_arg0_1E->v = 0;
        }
        temp_a2 = (s16 *) ((u8 *) st05_0f_adrs[M2C_FIELD(arg0, s8 *, 0x22)] + (fa_arg0_1E->v * 4));
        fa_arg0_1C->v = temp_a2[0];
        fa_arg0_90->v = (s32) temp_a2[1];
        fa_arg0_88->v = (s16) fa_arg0_90->v;
        M2C_FIELD(arg0, u8 **, 0x2C) = model_work;
    }
}

extern s8 st05_0f_num[4];
void st05_0F_move(PLW *arg0);
void st05_0F_move(PLW *arg0) {
    s8 temp_v1;

    temp_v1 = arg0->routine_0;
    switch (temp_v1) {
    case 0:
        arg0->routine_0 = (s8) (temp_v1 + 1);
        arg0->disp_on = 1;
        arg0->routine_2 = 0;
        arg0->timer2 = 0;
        arg0->timer = 0;
        arg0->step = st05_0f_num[arg0->unk_022];
        /* fallthrough */
    case 1:
        st05_0f_model_move(arg0);
        break;
    }
}

static void st05_10_pull_sub(void);
extern u8 st05_s215_pos[];
void st05_10_move(PLW *arg0);
void st05_10_move(PLW *arg0) {
    s8 temp_a1;
    f32 wave;

    temp_a1 = arg0->routine_0;
    switch (temp_a1) {                              /* irregular */
    case 0:
        arg0->routine_2 = (s8) (arg0->routine_2 - 1);
        if (arg0->routine_2 <= 0) {
            arg0->routine_0 = (s8) (arg0->routine_0 + 1);
            arg0->disp_on = 1;
            arg0->timer2 = 0;
            arg0->unk_054 = (f32) ((arg0->unk_054 - arg0->pos3d_x) / (f32) arg0->timer);
            arg0->unk_05C = (f32) ((arg0->unk_05C - arg0->pos3d_z) / (f32) arg0->timer);
        case 1:
            arg0->timer = (s16) (arg0->timer - 1);
            if (arg0->timer <= 0) {
                arg0->routine_0 = (s8) (arg0->routine_0 + 1);
                if (M2C_FIELD(arg0, u8 *, 0x21) == 0) {
                    st05_10_pull_sub();
                    return;
                }
            } else {
                arg0->pos3d_x = (f32) (arg0->pos3d_x + arg0->unk_054);
                arg0->pos3d_z = (f32) (arg0->pos3d_z + arg0->unk_05C);
                arg0->timer2 = (s16) (arg0->timer2 + 1);
                if (arg0->timer2 >= 0x10) {
                    arg0->timer2 = 0;
                }
                wave = stg_tblmove_calc((void *)st05_s215_pos, 0x10, arg0->timer2, 4);
                arg0->pos3d_y = wave + arg0->unk_058;
            }
        } else {
        case 2:
            return;
        }
        break;
    }
}

extern u8 st05_s216_ang[];
void st05_11_move(PLW *wk);
void st05_11_move(PLW *wk) {
    s8 step = wk->routine_0;
    switch (step) {
    case 0:
        wk->routine_0 = step + 1;
        wk->disp_on = 1;
        wk->timer = 0x78;
        wk->timer2 = 0;
        wk->unk_058 = (wk->unk_058 - wk->pos3d_y) / (f32)wk->timer;
        break;
    case 1:
        wk->timer--;
        if (wk->timer <= 0) {
            wk->routine_0++;
        } else {
            f32 v = wk->pos3d_y;
            wk->pos3d_y = v + wk->unk_058;
        }
        break;
    case 2:
        wk->timer2++;
        if (wk->timer2 >= 0xA8) {
            wk->timer2 = 0;
        }
        {
            f32 v = stg_tblmove_calc(st05_s216_ang, 0xA8, wk->timer2, 7);
            wk->rot_x = v + wk->unk_058;
        }
        break;
    }
}

extern u8 model_work[];
extern u8 st05_s00B_chr[8];
void st05_12_move(PLW *wk);
void st05_12_move(PLW *wk) {
    PLW *owner = wk->owner;
    s8 step = wk->routine_0;
    switch (step) {
    case 0:
        wk->routine_0 = step + 1;
        wk->disp_on = 1;
    case 1: {
        s16 value;
        wk->rot_x = owner->rot_x;
        if (wk->unk_022 != 0) {
            if ((s16)++wk->timer >= 0x1E) wk->timer = 0;
            value = (s16)stg_mdlmove_calc(st05_s00B_chr, 0x1E, wk->timer, 3);
        } else {
            if ((s16)++wk->timer >= 0x28) wk->timer = 0;
            value = (s16)stg_mdlmove_calc(st05_s00B_chr, 0x28, wk->timer, 4);
        }
        wk->model_id = value + (s16)wk->vel_x;
        wk->model = model_work;
        break;
    }
    }
}

static s32 color_add(f32 a, f32 b, void *arg0, s16 frames) {
    PLW *wk = arg0;
    f32 v;
    s32 var_v0;
    s8 temp_a2;

    temp_a2 = wk->routine_1;
    var_v0 = 0;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (!(a < b)) {
            wk->routine_1 = (s8) (temp_a2 + 1);
            wk->timer2 = frames;
            M2C_FIELD(arg0, f32 *, 0x70) = (f32) ((1.0f - M2C_FIELD(arg0, f32 *, 0x68)) / (f32) wk->timer2);
            M2C_FIELD(arg0, f32 *, 0x74) = (f32) ((1.0f - M2C_FIELD(arg0, f32 *, 0x68)) / (f32) wk->timer2);
            M2C_FIELD(arg0, f32 *, 0x78) = (f32) ((1.0f - M2C_FIELD(arg0, f32 *, 0x6C)) / (f32) wk->timer2);
            break;
        }
        break;
    case 1:
        wk->timer2 = (s16) (wk->timer2 - 1);
        if (wk->timer2 < 0) {
            wk->routine_1 = (s8) (wk->routine_1 + 1);
            break;
        }
        v = M2C_FIELD(arg0, f32 *, 0x64);
        M2C_FIELD(arg0, f32 *, 0x64) = v + M2C_FIELD(arg0, f32 *, 0x70);
        v = M2C_FIELD(arg0, f32 *, 0x68);
        M2C_FIELD(arg0, f32 *, 0x68) = v + M2C_FIELD(arg0, f32 *, 0x74);
        v = M2C_FIELD(arg0, f32 *, 0x6C);
        M2C_FIELD(arg0, f32 *, 0x6C) = v + M2C_FIELD(arg0, f32 *, 0x78);
        break;
    case 2:
        var_v0 = 1;
        /* Duplicate return node #10. Try simplifying control flow for better match */
        break;
    default:
        break;
    }
    return var_v0;
}

static s32 color_sub(f32 a, f32 b, void *arg0, s16 frames) {
    PLW *wk = arg0;
    f32 v;
    s32 var_v0;
    s8 temp_a2;

    temp_a2 = wk->routine_1;
    var_v0 = 0;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (!(a < b)) {
            wk->routine_1 = (s8) (temp_a2 + 1);
            wk->timer2 = frames;
            M2C_FIELD(arg0, f32 *, 0x70) = (f32) ((1.0f - M2C_FIELD(arg0, f32 *, 0x70)) / (f32) wk->timer2);
            M2C_FIELD(arg0, f32 *, 0x74) = (f32) ((1.0f - M2C_FIELD(arg0, f32 *, 0x74)) / (f32) wk->timer2);
            M2C_FIELD(arg0, f32 *, 0x78) = (f32) ((1.0f - M2C_FIELD(arg0, f32 *, 0x78)) / (f32) wk->timer2);
            break;
        }
        break;
    case 1:
        wk->timer2 = (s16) (wk->timer2 - 1);
        if (wk->timer2 < 0) {
            wk->routine_1 = (s8) (wk->routine_1 + 1);
            break;
        }
        v = M2C_FIELD(arg0, f32 *, 0x64);
        M2C_FIELD(arg0, f32 *, 0x64) = v - M2C_FIELD(arg0, f32 *, 0x70);
        v = M2C_FIELD(arg0, f32 *, 0x68);
        M2C_FIELD(arg0, f32 *, 0x68) = v - M2C_FIELD(arg0, f32 *, 0x74);
        v = M2C_FIELD(arg0, f32 *, 0x6C);
        M2C_FIELD(arg0, f32 *, 0x6C) = v - M2C_FIELD(arg0, f32 *, 0x78);
        break;
    case 2:
        var_v0 = 1;
        /* Duplicate return node #10. Try simplifying control flow for better match */
        break;
    default:
        break;
    }
    return var_v0;
}

void stage_wk_move();
struct sub1_vec3 { f32 x,y,z; };
struct sub1_obj { u8 pad[0x28]; s32 flags; u8 pad2[4]; struct sub1_vec3 pos; };
extern u8 model_work[];
extern u8 st05_01_model_tbl[];
extern u8 st05_def_tbl[];
static void st05_01_pull_sub(s32 arg0) {
    extern void stage_wk_move(void);
    s32 var_s0;
    u8 *var_s1;
    void *temp_v0;

    var_s1 = (void *)st05_01_model_tbl;
    var_s0 = 0;
loop_1:
    temp_v0 = (void *)(Pull_work(arg0, 7, 2));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        M2C_FIELD(temp_v0, s32 *, 0x90) = (s32)M2C_FIELD(var_s1, s8 *, 0);
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16)M2C_FIELD(temp_v0, s32 *, 0x90);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8)M2C_FIELD(var_s1, s8 *, 1);
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
        ((struct sub1_obj *)temp_v0)->flags = 0x11;
        ((struct sub1_obj *)temp_v0)->pos = ((struct sub1_obj *)arg0)->pos;
        if (var_s0 == 1) {
            M2C_FIELD(temp_v0, s8 *, 0x20) = 5;
            M2C_FIELD(temp_v0, s32 *, 0x28) = (s32)(M2C_FIELD(temp_v0, s32 *, 0x28) | 0xE);
            *(struct sub1_vec3 *)((u8 *)temp_v0 + 0x7C) = *(struct sub1_vec3 *)st05_def_tbl;
        } else {
            M2C_FIELD(temp_v0, s8 *, 0x20) = 2;
            M2C_FIELD(temp_v0, s32 *, 0x54) = 0;
            M2C_FIELD(temp_v0, s32 *, 0x58) = 0;
            M2C_FIELD(temp_v0, s32 *, 0x5C) = 0;
        }
        var_s0 += 1;
        var_s1 += 2;
        if (var_s0 < 0xA) {
            goto loop_1;
        }
    }
}

struct stage_v3 { f32 x,y,z; };
extern u8 model_work[];
static M2C_UNK st05_01_pull_sub3(M2C_UNK arg0, void *arg1);
extern u8 st05_01_pull_tbl2[];
static void st05_01_pull_sub2(s32 arg0) {
    void *temp_v0;

    temp_v0 = 0;
    if ((temp_v0 = (void *)Pull_work(arg0, 7, 2)) != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        M2C_FIELD(temp_v0, s32 *, 0x90) = 0xC;
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s32 *, 0x90);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 3;
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_v3 *)st05_01_pull_tbl2;
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x54) = *(struct stage_v3 *)&st05_01_pull_tbl2[0xC];
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
        st05_01_pull_sub3(0, temp_v0);
    }
}

struct sub3_v4 { f32 a, r, g, b; };
extern struct { struct stage_v3 a, b, c, d; } st05_01_pull_tbl3[];
extern u8 st05_argb_tbl[];
static M2C_UNK st05_01_pull_sub3(M2C_UNK arg0, void *arg1) {
    PLW *temp_v0;
    PLW *temp_v0_2;
    s8 s0;

    temp_v0 = (PLW *)Pull_work((s32)arg1, 7, 2);
    if (temp_v0 != 0) {
        s0 = arg0;
        temp_v0->move = (void (*)(PLW *))stage_wk_move;
        temp_v0->vel_x = s0 + 0xD;
        temp_v0->model_id = (s16)temp_v0->vel_x;
        temp_v0->model = model_work;
        temp_v0->timer = 0;
        temp_v0->disp_flags = 0x401;
        temp_v0->unk_020 = 4;
        *(struct stage_v3 *)&temp_v0->pos3d_x = st05_01_pull_tbl3[s0].a;
        *(struct stage_v3 *)&temp_v0->unk_054_bits = st05_01_pull_tbl3[s0].b;
        temp_v0->owner = arg1;
        *(struct sub3_v4 *)&temp_v0->alpha = *(struct sub3_v4 *)st05_argb_tbl;
        temp_v0_2 = (PLW *)Pull_work((s32)arg1, 7, 2);
        if (temp_v0_2 != 0) {
            temp_v0_2->move = (void (*)(PLW *))stage_wk_move;
            temp_v0_2->vel_x = s0 + 0xE;
            temp_v0_2->model_id = (s16)temp_v0_2->vel_x;
            temp_v0_2->model = model_work;
            temp_v0_2->timer = 0;
            temp_v0_2->disp_flags = 0x401;
            temp_v0_2->unk_020 = 4;
            *(struct stage_v3 *)&temp_v0_2->pos3d_x = st05_01_pull_tbl3[s0].c;
            *(struct stage_v3 *)&temp_v0_2->unk_054_bits = st05_01_pull_tbl3[s0].d;
            temp_v0_2->owner = arg1;
            *(struct sub3_v4 *)&temp_v0_2->alpha = *(struct sub3_v4 *)st05_argb_tbl;
        }
    }
}

struct loop4_v4 { f32 x,y,z,w; };
extern f32 st05_01_tbl4[];
extern f32 st05_01_tbl4_1[];
extern u8 st05_argb_tbl[];
extern u8 st05_def_tbl[];
static void st05_01_pull_sub4(s32 arg0) {
    struct { s8 p[0x18]; s32 v; } *fa_temp_v0_18;
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x21]; s8 v; } *fa_temp_v0_21;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x58]; f32 v; } *fa_temp_v0_58;
    struct { s8 p[0x5c]; f32 v; } *fa_temp_v0_5C;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    u32 var_s0;
    f32 *var_s1;
    f32 *var_s2;
    void *temp_v0;

    var_s1 = st05_01_tbl4;
    var_s2 = st05_01_tbl4_1;
    var_s0 = 0;
    goto check;
loop:
    temp_v0 = (void *) (Pull_work(arg0, 7, 2));
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_5C = (void *)temp_v0;
    fa_temp_v0_58 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_21 = (void *)temp_v0;
    fa_temp_v0_20 = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    fa_temp_v0_18 = (void *)temp_v0;
    if (temp_v0 == 0) return;
    {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        fa_temp_v0_90->v = (s32) (var_s0 + 0xF);
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_28->v = 0x401;
        fa_temp_v0_20->v = 6;
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_v3 *)st05_def_tbl;
        fa_temp_v0_5C->v = (f32) *var_s1;
        if (fa_temp_v0_90->v >= 0x14) {
            fa_temp_v0_21->v = 0;
        } else {
            fa_temp_v0_58->v = (f32) *var_s2;
            fa_temp_v0_21->v = 1;
        }
        fa_temp_v0_18->v = arg0;
        var_s1 += 1;
        var_s2 += 1;
        var_s0 += 1;
        *(struct loop4_v4 *)((u8 *)temp_v0 + 0x60) = *(struct loop4_v4 *)st05_argb_tbl;
    }
check:
    if (var_s0 < 0xAU) goto loop;
}

struct stage_loop5_v4 { f32 x,y,z,w; };
extern u8 st05_01_tbl5[];
extern u8 st05_argb_tbl[];
static void st05_01_pull_sub5(s32 arg0) {
    struct { s8 p[0x18]; s32 v; } *fa_temp_v0_18;
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x21]; u8 v; } *fa_temp_v0_21;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x50]; f32 v; } *fa_temp_v0_50;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    u32 var_s0;
    u8 *var_s1;
    void *temp_v0;

    var_s1 = (void *)st05_01_tbl5;
    var_s0 = 0;
    goto check;
loop:
    temp_v0 = (void *) (Pull_work(arg0, 7, 2));
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_50 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_21 = (void *)temp_v0;
    fa_temp_v0_20 = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    fa_temp_v0_18 = (void *)temp_v0;
    if (temp_v0 == 0) return;
    {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        fa_temp_v0_90->v = (s32) (var_s0 + 0x19);
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_28->v = 0x401;
        fa_temp_v0_20->v = 7;
        var_s0 += 1;
        fa_temp_v0_21->v = (u8) M2C_FIELD(var_s1, u8 *, 0);
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_v3 *)(var_s1 + 4);
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x54) = *(struct stage_v3 *)(var_s1 + 0x10);
        fa_temp_v0_50->v = (f32) M2C_FIELD(var_s1, f32 *, 0x1C);
        fa_temp_v0_18->v = arg0;
        var_s1 += 0x20;
        *(struct stage_loop5_v4 *)((u8 *)temp_v0 + 0x60) = *(struct stage_loop5_v4 *)st05_argb_tbl;
    }
check:
    if (var_s0 < 0x18U) goto loop;
}

struct stage_loop_v4 { f32 x,y,z,w; };
extern u8 st05_01_tbl6[];
extern u8 st05_argb_tbl[];
static void st05_01_pull_sub6(s32 arg0) {
    struct { s8 p[0x18]; s32 v; } *fa_temp_v0_18;
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x50]; f32 v; } *fa_temp_v0_50;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    u32 var_s0;
    u8 *var_s1;
    void *temp_v0;

    var_s1 = (void *)st05_01_tbl6;
    var_s0 = 0;
    goto check;
loop:
    temp_v0 = (void *) (Pull_work(arg0, 7, 2));
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_50 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_20 = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    fa_temp_v0_18 = (void *)temp_v0;
    if (temp_v0 == 0) return;
    {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        fa_temp_v0_90->v = (s32) (var_s0 + 0x31);
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_28->v = 0x401;
        fa_temp_v0_20->v = 8;
        var_s0 += 1;
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_v3 *)(var_s1 + 0);
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x54) = *(struct stage_v3 *)(var_s1 + 0xC);
        fa_temp_v0_50->v = (f32) M2C_FIELD(var_s1, f32 *, 0x18);
        fa_temp_v0_18->v = arg0;
        var_s1 += 0x1C;
        *(struct stage_loop_v4 *)((u8 *)temp_v0 + 0x60) = *(struct stage_loop_v4 *)st05_argb_tbl;
    }
check:
    if (var_s0 < 3U) goto loop;
}

struct stage_v4 { f32 x,y,z,w; };
extern u8 st05_argb_tbl[];
extern u8 st05_def_tbl[];
static void st05_01_pull_sub7(s32 arg0) {
    struct { s8 p[0x18]; s32 v; } *fa_temp_v0_18;
    struct { s8 p[0x1c]; s16 v; } *fa_temp_v0_1C;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x21]; s8 v; } *fa_temp_v0_21;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0x90]; s32 v; } *fa_temp_v0_90;
    s32 var_s0;
    void *temp_v0;

    var_s0 = 0;
loop_1:
    temp_v0 = (void *) (Pull_work(arg0, 7, 2));
    fa_temp_v0_90 = (void *)temp_v0;
    fa_temp_v0_88 = (void *)temp_v0;
    fa_temp_v0_28 = (void *)temp_v0;
    fa_temp_v0_21 = (void *)temp_v0;
    fa_temp_v0_20 = (void *)temp_v0;
    fa_temp_v0_1C = (void *)temp_v0;
    fa_temp_v0_18 = (void *)temp_v0;
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        fa_temp_v0_90->v = (s32) (var_s0 + 0x68);
        fa_temp_v0_21->v = var_s0;
        fa_temp_v0_88->v = (s16) fa_temp_v0_90->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        fa_temp_v0_1C->v = 0;
        fa_temp_v0_28->v = 1;
        fa_temp_v0_20->v = 0xD;
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_v3 *)st05_def_tbl;
        fa_temp_v0_18->v = arg0;
        if (var_s0 != 0) {
            fa_temp_v0_28->v = (s32) (fa_temp_v0_28->v | 0x400);
            *(struct stage_v4 *)((u8 *)temp_v0 + 0x60) = *(struct stage_v4 *)&st05_argb_tbl[0x40];
        }
        var_s0 += 1;
        if (var_s0 < 2) {
            goto loop_1;
        }
    }
}

extern struct { struct stage_v3 a, b; } st05_05_tbl6[];
extern struct { struct stage_v3 a, b; } st05_05_tbl6_1[];
extern struct { struct stage_v3 a, b, c; } st05_05_tbl6_2[];
static void st05_05_pull_sub(PLW *wk) {
    PLW *w;
    PLW *c;
    s32 i;
    s32 j;
    f32 k;
    f32 k2;

    for (j = 0; j < 2; j++) {
        w = (PLW *)Pull_work((s32)wk, 7, 2);
        if (w == 0) {
            return;
        }
        w->move = (void (*)(PLW *))stage_wk_move;
        w->vel_x = j + 0x34;
        w->model_id = (s16)w->vel_x;
        w->model = model_work;
        w->timer = 0;
        w->disp_flags = 1;
        w->unk_020 = 9;
        *(struct stage_v3 *)&w->pos3d_x = st05_05_tbl6[j].a;
        *(struct stage_v3 *)&w->unk_054_bits = st05_05_tbl6[j].b;
        w->owner = wk;
        w->unk_054 = (w->unk_054 - w->pos3d_x) / (k = 360.0f);
        w->unk_058 = (w->unk_058 - w->pos3d_y) / k;
        w->unk_05C = (w->unk_05C - w->pos3d_z) / k;
    }
    for (i = 0; i < 2; i++) {
        if ((w = (PLW *)Pull_work((s32)wk, 7, 2)) == 0) {
            return;
        }
        w->move = (void (*)(PLW *))stage_wk_move;
        w->vel_x = i + 0x38;
        w->model_id = (s16)w->vel_x;
        w->model = model_work;
        w->timer = 0;
        w->disp_flags = 1;
        w->unk_020 = 9;
        *(struct stage_v3 *)&w->pos3d_x = st05_05_tbl6_1[i].a;
        *(struct stage_v3 *)&w->unk_054_bits = st05_05_tbl6_1[i].b;
        w->owner = wk;
        w->timer = 0x167;
        w->unk_054 = (w->unk_054 - w->pos3d_x) / (k2 = 359.0f);
        w->unk_058 = (w->unk_058 - w->pos3d_y) / k2;
        w->unk_05C = (w->unk_05C - w->pos3d_z) / k2;
        for (j = 0; j < 2; j++) {
            c = (PLW *)Pull_work((s32)w, 7, 2);
            if (c == 0) {
                return;
            }
            c->move = (void (*)(PLW *))stage_wk_move;
            c->vel_x = i + 0x3A + j * 2;
            c->model_id = (s16)c->vel_x;
            c->model = model_work;
            c->timer = 0;
            c->disp_flags = 1;
            c->unk_020 = 0xA;
            *(struct stage_v3 *)&c->unk_070 = st05_05_tbl6_2[i * 2 + j].a;
            *(struct stage_v3 *)&c->pos3d_x = st05_05_tbl6_2[i * 2 + j].b;
            *(struct stage_v3 *)&c->unk_054_bits = st05_05_tbl6_2[i * 2 + j].c;
            c->owner = w;
        }
    }
}

void st05_05_pull_sub2(void) {
    extern void stage_wk_move(void);
    typedef struct { s16 id; s16 pad; V3f a; V3f b; } T2;
    typedef struct { s16 id; s16 pad; V3f a; } TF;
    typedef struct { f32 a, r, g, b; } V4f;
    extern T2 st05_05_tbl2[];
    extern TF st05_05_flag[];
    extern V3f st05_05_start_pos[];
    extern V3f st05_05_col_chg[];
    extern u8 st05_05_lp_cnt[4];
    PLW *a;
    PLW *b;
    PLW *c;
    PLW *d;
    u8 i;
    u8 j;
    s8 t;

    for (i = 0; i < 3; i++) {
        if ((a = (PLW *)Pull_work(0, 7, 1)) == 0) return;
        a->move = (void (*)(PLW *))stage_wk_move;
        *(u8 *)&a->unk_021 = i;
        a->timer = 0;
        a->disp_flags = 1;
        a->unk_020 = 0xB;
        a->vel_x = st05_05_tbl2[i].id;
        a->model_id = a->vel_x;
        a->model = model_work;
        *(V3f *)&a->pos3d_x = st05_05_tbl2[i].a;
        *(V3f *)&a->unk_054_bits = st05_05_tbl2[i].b;
        a->unk_022 = 0;
        if (i != 2) {
            if ((b = (PLW *)Pull_work((s32)a, 7, 2)) == 0) return;
            b->move = (void (*)(PLW *))stage_wk_move;
            b->timer = 0;
            b->disp_flags = 1;
            *(V4f *)&b->alpha = *(V4f *)st05_argb_tbl;
            b->unk_020 = 0xB;
            *(u8 *)&b->unk_021 = i;
            b->vel_x = st05_05_tbl2[i + 3].id;
            b->model_id = b->vel_x;
            b->model = model_work;
            *(V3f *)&b->pos3d_x = st05_05_tbl2[i + 3].a;
            *(V3f *)&b->unk_054_bits = st05_05_tbl2[i + 3].b;
            b->unk_022 = 1;
            b->owner = a;
        }
        if ((c = (PLW *)Pull_work((s32)a, 7, 2)) == 0) return;
        c->move = (void (*)(PLW *))stage_wk_move;
        c->unk_020 = 0xE;
        c->unk_023 = i;
        *(V3f *)&c->rot_x_bits = ((V3f *)st05_def_tbl)[i + 1];
        c->owner = a;
        if (i != 2) {
            c->link = b;
        }
        for (j = 0; j < st05_05_lp_cnt[i]; j++) {
            if ((d = (PLW *)Pull_work(c, 7, 2)) == 0) return;
            d->move = (void (*)(PLW *))stage_wk_move;
            d->vel_x = st05_05_flag[i * 4 + j].id;
            d->model_id = d->vel_x;
            d->model = model_work;
            *(V3f *)&d->unk_054_bits = st05_05_flag[i * 4 + j].a;
            d->unk_020 = 0xC;
            d->unk_021 = j;
            d->unk_023 = i;
            d->disp_flags = 0x40F;
            *(V3f *)&d->pos3d_x = st05_05_start_pos[i];
            *(V3f *)&d->unk_070_bits = st05_05_col_chg[i];
            *(V3f *)&d->rot_x_bits = ((V3f *)st05_def_tbl)[i + 1];
            *(V4f *)&d->alpha = ((V4f *)st05_argb_tbl)[i + 1];
            d->owner = c;
        }
    }
}

struct stage_copy3 { f32 x,y,z; };
extern u8 st05_03_pull_pos[];
static void st05_03_pull_sub(s32 arg0) {
    s32 var_s0;
    u8 *var_s1;
    s32 var_s2;
    s32 var_s3;
    void *temp_v0;

    var_s1 = (void *)st05_03_pull_pos;
    var_s2 = 0x12C;
    var_s3 = 0x3C;
    var_s0 = 0;
loop_1:
    temp_v0 = (void *) (Pull_work(0, 7, 1));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        M2C_FIELD(temp_v0, s32 *, 0x90) = (s32) (var_s0 + 0x6B);
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s32 *, 0x90);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = var_s0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0x10;
        var_s0 += 1;
        *(struct stage_copy3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_copy3 *)var_s1;
        *(struct stage_copy3 *)((u8 *)temp_v0 + 0x54) = *(struct stage_copy3 *)((u8 *)var_s1 + 0xC);
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = var_s2;
        M2C_FIELD(temp_v0, s8 *, 6) = var_s3;
        var_s1 += 0x18;
        var_s2 += 0x28;
        var_s3 += 0x28;
        if (var_s0 < 2) {
            goto loop_1;
        }
    }
}

static void st05_10_pull_sub(void) {
    u8 *temp_v0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    void *temp_v0_2;

    temp_v0 = 0;
    if ((temp_v0 = (void *)Pull_work(0, 7, 1)) != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        M2C_FIELD(temp_v0, s32 *, 0x90) = 0x6D;
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s32 *, 0x90);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 3;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0x11;
        var_s2 = 0x6E;
        var_s3 = 0x12C;
        var_s1 = 0;
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_v3 *)&st05_def_tbl[0x30];
        *(struct stage_v3 *)((u8 *)temp_v0 + 0x54) = *(struct stage_v3 *)((u8 *)temp_v0 + 0x30);
        M2C_FIELD(temp_v0, f32 *, 0x34) += 30.0f;
        M2C_FIELD(temp_v0, s32 *, 0x7C) = 0x3F800000;
loop_2:
        temp_v0_2 = (void *) (Pull_work(0, 7, 1));
        if (temp_v0_2 != 0) {
            M2C_FIELD(temp_v0_2, void (**)(), 0x10) = stage_wk_move;
            M2C_FIELD(temp_v0_2, s32 *, 0x90) = var_s2;
            M2C_FIELD(temp_v0_2, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0_2, s32 *, 0x90);
            M2C_FIELD(temp_v0_2, u8 **, 0x2C) = model_work;
            M2C_FIELD(temp_v0_2, s16 *, 0x1C) = 0;
            M2C_FIELD(temp_v0_2, s8 *, 0x21) = var_s1;
            M2C_FIELD(temp_v0_2, s32 *, 0x28) = 0x1003;
            M2C_FIELD(temp_v0_2, s8 *, 0x20) = 0x12;
            var_s2 += 4;
            *(struct stage_v3 *)((u8 *)temp_v0_2 + 0x30) = *(struct stage_v3 *)st05_def_tbl;
            M2C_FIELD(temp_v0_2, void **, 0x18) = temp_v0;
            M2C_FIELD(temp_v0_2, void **, 0xBC) = (void *) (temp_v0 + 0xC0);
            M2C_FIELD(temp_v0_2, s16 *, 0x1C) = var_s3;
            M2C_FIELD(temp_v0_2, s8 *, 0x22) = var_s1;
            var_s1 += 1;
            var_s3 += 0x28;
            if (var_s1 < 2) {
                goto loop_2;
            }
        }
    }
}
