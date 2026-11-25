#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void st06_00_move();

extern void (*st06_wk_jmp_tbl__38[])();
void st06_wk_move();
void st06_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st06_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st06_00_move(void) {

}

void stage_wk_move();
extern u8 model_work[];
extern s8 st06_01_pull_type_tbl[8];
static void st06_01_pull_sub(s32 arg0, s32 arg1);
static void st06_01_pull_sub(s32 arg0, s32 arg1) {
    s32 temp_a1;
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(arg0, 7, 2));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        temp_a1 = arg1 * 2;
        M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) st06_01_pull_type_tbl[temp_a1];
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s8 *, 0x23);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) st06_01_pull_type_tbl[1 + temp_a1];
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x1000;
        M2C_FIELD(temp_v0, s32 *, 0xBC) = (s32) (arg0 + 0xC0);
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
    }
}

f32 stg_tblmove_calc(void *, s32, s32, s32);
extern u8 st06_s001_ang[];
void st06_01_move(u8 *work);
void st06_01_move(u8 *work) {
    if (*(s8 *)(work + 4) == 0) {
        *(s8 *)(work + 4) += 1;
        *(s32 *)(work + 0x28) = 5;
        st06_01_pull_sub((s32) work, 0);
        st06_01_pull_sub((s32) work, 1);
        st06_01_pull_sub((s32) work, 2);
    }

    if ((s16)(++*(s16 *)(work + 0x1C)) >= 0xA80) {
        *(s16 *)(work + 0x1C) = 0;
    }

    *(f32 *)(work + 0x80) = stg_tblmove_calc(st06_s001_ang, 0xA80, *(s16 *)(work + 0x1C), 0x40);
}

void st06_02_move(PLW *wk);
void st06_02_move(PLW *wk) {
    if (wk->timer2 != 0) {
        wk->timer2--;
        wk->unk_088 = wk->unk_023 + ((wk->timer2 / 8) & 1);
        wk->unk_02C = model_work;
    } else {
        s16 time = ++wk->timer;
        if (time >= 0x12C) {
            wk->timer = 0;
            wk->timer2 = 0x20;
        }
        wk->unk_088 = wk->unk_023;
        wk->unk_02C = model_work;
    }
}

struct stage_vec3 { f32 x,y,z; };
extern u8 st06_s007_pos[];
static void st06_03_pull_sub(s32 arg0, s32 arg1);
static void st06_03_pull_sub(s32 arg0, s32 arg1) {
    struct { s8 p[0x18]; s32 v; } *fa_temp_v0_18;
    struct { s8 p[0x20]; s8 v; } *fa_temp_v0_20;
    struct { s8 p[0x23]; s8 v; } *fa_temp_v0_23;
    struct { s8 p[0x28]; s32 v; } *fa_temp_v0_28;
    struct { s8 p[0x80]; s32 v; } *fa_temp_v0_80;
    struct { s8 p[0x88]; s16 v; } *fa_temp_v0_88;
    struct { s8 p[0xbc]; s32 v; } *fa_temp_v0_BC;
    void *temp_v0;

    temp_v0 = 0;

    if ((temp_v0 = (void *)Pull_work(arg0, 7, 2)) != 0) {
        fa_temp_v0_BC = (void *)temp_v0;

        fa_temp_v0_88 = (void *)temp_v0;

        fa_temp_v0_80 = (void *)temp_v0;

        fa_temp_v0_28 = (void *)temp_v0;

        fa_temp_v0_23 = (void *)temp_v0;

        fa_temp_v0_20 = (void *)temp_v0;

        fa_temp_v0_18 = (void *)temp_v0;
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        fa_temp_v0_23->v = (s8) (arg1 + 6);
        fa_temp_v0_88->v = (s16) fa_temp_v0_23->v;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        fa_temp_v0_20->v = (s8) (arg1 + 4);
        fa_temp_v0_28->v = 0x1014;
        if (arg1 != 0) {
            fa_temp_v0_28->v = 0x1017;
            fa_temp_v0_80->v = 0xC2B40000;
            *(struct stage_vec3 *)((u8 *)temp_v0 + 0x54) = *(struct stage_vec3 *)st06_s007_pos;
            *(struct stage_vec3 *)((u8 *)temp_v0 + 0x30) = *(struct stage_vec3 *)((u8 *)temp_v0 + 0x54);
        }
        fa_temp_v0_BC->v = (s32) (arg0 + 0xC0);
        fa_temp_v0_18->v = arg0;
    }
}

f32 stg_mtnmove_calc_l(void *tbl, s32 x, s32 n);
extern s8 st06_s005_cnt[8];
extern void *st06_s005_mot[];
void st06_03_move(PLW *wk);
void st06_03_move(PLW *wk) {
    s16 t;
    f32 f;
    void **mot;
    s8 *cnt;

    if (wk->unk_004 == 0) {
        wk->unk_004 += 1;
        wk->disp_flags = 0x1F;
        st06_03_pull_sub((s32)wk, 0);
        st06_03_pull_sub((s32)wk, 1);
        wk->vel_x = -1;
    }
    if (wk->vel_x != Sys->unk_03B[0xC6]) {
        wk->vel_x = Sys->unk_03B[0xC6];
        CpSnd_sw_vo_Req(wk, 8);
        CpSnd_st_vol_Req(wk, 8, 0);
    }
    mot = st06_s005_mot;
    cnt = st06_s005_cnt;
    t = wk->timer + 1;
    wk->timer = t;
    if (t >= 0x640) {
        wk->timer = 0;
    }
    wk->unk_07C = (360.0f * (4.0f * stg_mtnmove_calc_l(mot[0], wk->timer, cnt[0]))) / 65536.0f;
    wk->unk_080 = (360.0f * (4.0f * stg_mtnmove_calc_l(mot[1], wk->timer, cnt[1]))) / 65536.0f;
    wk->unk_084 = (360.0f * (4.0f * stg_mtnmove_calc_l(mot[2], wk->timer, cnt[2]))) / 65536.0f;
    wk->unk_030 = stg_mtnmove_calc_l(mot[3], wk->timer, cnt[3]) / 16.0f;
    wk->unk_034 = stg_mtnmove_calc_l(mot[4], wk->timer, cnt[4]) / 16.0f;
    wk->unk_038 = stg_mtnmove_calc_l(mot[5], wk->timer, cnt[5]) / 16.0f;
    wk->unk_048 = wk->unk_04C = wk->unk_050 = stg_mtnmove_calc_l(mot[6], wk->timer, cnt[6]) / 16.0f;
    if (!(wk->timer & 7)) {
        f = -(130.0f + wk->unk_038);
        f = 128.0f - f;
        if (f < 0.0f) {
            f = 0.0f;
        }
        CpSnd_st_vol_Req(wk, 8, (u32)f);
        CpSnd_st_pan_Req(wk, 8, get_2d_pan2(wk) & 0xFFFF);
    }
}

void st06_04_move(PLW *arg0);
void st06_04_move(PLW *arg0) {
    s16 temp_v1_2;
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x18);
    *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    temp_v1_2 = arg0->timer + 1;
    arg0->timer = temp_v1_2;
    if ((s16) temp_v1_2 >= 0x168) {
        arg0->timer = (s16) (arg0->timer - 0x168);
    }
    arg0->unk_080 = (f32) (50.0f * (f32) arg0->timer);
}

void st06_05_move(PLW *arg0);
void st06_05_move(PLW *arg0) {
    s16 temp_v1_2;
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x18);
    *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    temp_v1_2 = arg0->timer + 1;
    arg0->timer = temp_v1_2;
    if ((s16) temp_v1_2 >= 0x168) {
        arg0->timer = (s16) (arg0->timer - 0x168);
    }
    arg0->unk_07C = (f32) (50.0f * (f32) arg0->timer);
}

extern u8 st06_s002_ang[];
void st06_06_move(u8 *work);
void st06_06_move(u8 *work) {
    if (*(s8 *)(work + 4) == 0) {
        *(s8 *)(work + 4) += 1;
        *(s32 *)(work + 0x28) |= 2;
        st06_01_pull_sub((s32) work, 3);
    }
    if ((s16)(++*(s16 *)(work + 0x1C)) >= 0xA80) {
        *(s16 *)(work + 0x1C) = 0;
    }
    *(f32 *)(work + 0x7C) = stg_tblmove_calc(st06_s002_ang, 0xA80, *(s16 *)(work + 0x1C), 0x40);
}

extern u8 st06_s009_ang[];
void st06_07_move(PLW *wk);
void st06_07_move(PLW *wk) {
    if (wk->unk_004 == 0) {
        wk->unk_004++;
        wk->disp_flags |= 7;
        wk->unk_030 = 21.0f;
        wk->unk_034 = 2.0f;
        wk->unk_038 = 0.0f;
        wk->unk_07C = 90.0f;
    }
    if ((s16)++wk->timer >= 0x100) {
        wk->timer = 0;
    }
    wk->unk_080 = stg_tblmove_calc(st06_s009_ang, 0x100, wk->timer, 0x10);
}

typedef struct {
    s8 p0[4];
    s8 b4;
    s8 p5[0x1c - 5];
    s16 v1c;
    s8 p1e[0x28 - 0x1e];
    s32 w28;
    s8 p2c[0x7c - 0x2c];
    f32 f7c;
    f32 f80;
} St06Work;
extern u8 st06_s010_ang[];
extern u8 st06_s010_angx[];
void st06_08_move(void *arg0);
void st06_08_move(void *arg0) {
    St06Work *w = (St06Work *)arg0;
    s16 count;

    if (w->b4 == 0) {
        w->b4 = w->b4 + 1;
        w->w28 = w->w28 | 6;
    }
    count = w->v1c + 1;
    w->v1c = count;
    if (count >= 0xA80) {
        w->v1c = 0;
    }
    w->f80 = stg_tblmove_calc((void *)st06_s010_ang, 0xA80, w->v1c, 0x40);
    w->f7c = stg_tblmove_calc((void *)st06_s010_angx, 0xA80, w->v1c, 0x40);
}

typedef struct {
    u8 p0[4];
    s8 f4;
    u8 p5[0x17];
    s16 f1C;
    u8 p1E[4];
    u8 f22;
    u8 p23[5];
    s32 f28;
    u8 p2C[4];
    s32 f30;
    s32 f34;
    s32 f38;
    u8 p3C[0x40];
    f32 f7C;
    u8 p80[4];
    f32 f84;
} St06_09Work;
extern u8 st06_s008_ang[];
extern u8 st06_s008_angz[];
void st06_09_move(void *arg0);
void st06_09_move(void *arg0) {
    St06_09Work *w = (St06_09Work *)arg0;
    s16 count;

    if (w->f4 == 0) {
        w->f4 = w->f4 + 1;
        w->f28 = w->f28 | 0xB;
        w->f30 = 0xC1D80000;
        w->f34 = 0x3F5C28F6;
        w->f38 = 0x41E33333;
        w->f22 = 0;
    }
    count = w->f1C + 1;
    w->f1C = count;
    if (count >= 0xA80) {
        w->f1C = 0;
    }
    w->f7C = stg_tblmove_calc((void *)st06_s008_ang, 0xA80, w->f1C, 0x40);
    w->f84 = stg_tblmove_calc((void *)st06_s008_angz, 0xA80, w->f1C, 0x40);
}
