#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void st02_00_move();

extern void (*st02_wk_jmp_tbl__38[])();
void st02_wk_move();
void st02_wk_move(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 1;
    st02_wk_jmp_tbl__38[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void st02_00_move(void) {

}

void st02_01_move(void *arg0);
void st02_01_move(void *arg0) {
    struct { s8 p0[0x1c]; s16 v; s8 p1[0x34 - 0x1e]; f32 f34; f32 f38; s8 p2[0x58 - 0x3c]; f32 f58; f32 f5c; } *s;
    s16 temp_v1;

    s = (void *)arg0;
    temp_v1 = s->v + 1;
    s->v = temp_v1;
    if ((s16) temp_v1 >= 0x3A98) {
        s->v = 0;
    }
    s->f38 = s->f5c - ((1738.9f * (f32) s->v) / 15000.0f);
    s->f34 = s->f58 - ((60.73f * (f32) s->v) / 15000.0f);
}

INCLUDE_ASM("asm/nonmatchings/st02", st02_02_move);

extern s8 st02_car;
extern u8 model_work[];
void st02_03_move(PLW *wk);
void st02_03_move(PLW *wk) {
#pragma divbyzerocheck on
    s16 t;

    switch (wk->unk_004) {
    case 0:
        wk->unk_004 += 1;
        wk->disp_flags |= 0xA;
    case 1:
        if (st02_car != 0) {
            wk->unk_004 += 1;
            wk->unk_021 = 0;
        }
        break;
    case 2:
        t = wk->timer + 1;
        wk->timer = t;
        if (t >= wk->unk_022 * 3) {
            wk->timer = 0;
            M2C_FIELD(wk, u8 *, 0x21) += 1;
            if (M2C_FIELD(wk, u8 *, 0x21) >= 6) {
                wk->unk_004 = 1;
            }
        }
        wk->unk_088 = wk->unk_023 + wk->timer / wk->unk_022;
        wk->unk_02C = model_work;
        break;
    }
}
#pragma divbyzerocheck off

void stage_wk_move();
extern u8 st02_s007_pos[];
void st02_04_pull_sub(s32 arg0, s32 arg1);
void st02_04_pull_sub(s32 arg0, s32 arg1) {
    void *temp_v0;
    void *temp_v1;

    temp_v0 = (void *) (Pull_work(arg0, 7, 2));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = stage_wk_move;
        M2C_FIELD(temp_v0, s8 *, 0x23) = 7;
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s8 *, 0x23);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 5;
        temp_v1 = st02_s007_pos + (arg1 * 0xC);
        M2C_FIELD(temp_v0, s16 *, 0x1C) = 0;
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)temp_v0 + 0x54) = *(struct vec3 *)((char *)temp_v1 + 0); }
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)temp_v0 + 0x30) = *(struct vec3 *)((char *)temp_v0 + 0x54); }
        M2C_FIELD(temp_v0, s32 *, 0x28) = 0x1013;
        M2C_FIELD(temp_v0, s32 *, 0xBC) = (s32) (arg0 + 0xC0);
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
    }
}

INCLUDE_ASM("asm/nonmatchings/st02", st02_04_pull_sub2);

INCLUDE_ASM("asm/nonmatchings/st02", st02_04_pull_sub3);

INCLUDE_ASM("asm/nonmatchings/st02", st02_04_move);

void st02_05_move(PLW *wk);
void st02_05_move(PLW *wk) {
    s16 temp_v1_2;
    PLW *temp_v1;

    temp_v1 = wk->owner;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    wk->unk_030 = (f32) (M2C_FIELD(wk, f32 *, 0x54) * temp_v1->unk_048);
    wk->unk_034 = (f32) (M2C_FIELD(wk, f32 *, 0x58) * temp_v1->unk_04C);
    wk->unk_038 = (f32) (M2C_FIELD(wk, f32 *, 0x5C) * temp_v1->unk_050);
    temp_v1_2 = wk->timer + 1;
    wk->timer = temp_v1_2;
    if ((s16) temp_v1_2 >= 0x168) {
        wk->timer = 0;
    }
    M2C_FIELD(wk, f32 *, 0x7C) = (f32) (20.0f * (f32) wk->timer);
}

INCLUDE_ASM("asm/nonmatchings/st02", st02_06_move);

struct sample_vec3 { f32 x,y,z; };
void st02_07_move(void *arg0);
void st02_07_move(void *arg0) {
    s16 temp_v1;
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x18);
    *(struct sample_vec3 *)((u8 *)arg0 + 0x48) = *(struct sample_vec3 *)((u8 *)temp_a1 + 0x48);
    M2C_FIELD(arg0, f32 *, 0x104) = (f32) (0.02f * (f32) M2C_FIELD(arg0, s16 *, 0x1E));
    temp_v1 = M2C_FIELD(arg0, s16 *, 0x1E) + 1;
    M2C_FIELD(arg0, s16 *, 0x1E) = temp_v1;
    if ((s16) temp_v1 >= 0x32) {
        ((struct { s8 p[0x1e]; s16 v; } *)arg0)->v = 0;
    }
}

extern u8 st02_08_timer[];
void st02_08_move(PLW *wk);
void st02_08_move(PLW *wk) {
    s16 temp_a1;
    s16 temp_v1;
    s8 temp_a2_2;
    PLW *temp_a2;

    temp_a1 = wk->timer;
    temp_a2 = wk->owner;
    M2C_FIELD(wk, f32 *, 0x104) = (f32) (0.01f * (f32) temp_a1);
    temp_v1 = wk->timer + 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 >= 0x64) {
        wk->timer = 0;
    }
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    *(V3f *)((u8 *)wk + 0x7C) = *(V3f *)((u8 *)temp_a2 + 0x7C);
    temp_a2_2 = wk->unk_004;
    switch (temp_a2_2) {                            /* irregular */
    case 0:
        wk->unk_004 = temp_a2_2 + 1;
        wk->unk_002 = 1;
        wk->timer2 = (s16) ((s16 *)st02_08_timer)[wk->unk_023];
        wk->unk_070 = 0.024f;
        wk->unk_074 = (f32) (1.0f / (f32) wk->timer2);
        wk->alpha = 1.0f;
        wk->unk_078 = 0.0f;
        /* fallthrough */
    case 1:
        wk->timer2 -= 1;
        if (wk->timer2 <= 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
            break;
        }
        wk->unk_078 = (f32) (wk->unk_078 + wk->unk_070);
        wk->unk_048 = (f32) (wk->unk_048 + wk->unk_078);
        wk->unk_04C = wk->unk_04C + wk->unk_078;
        wk->alpha = (f32) (wk->alpha - wk->unk_074);
        break;
    case 2:
        Push_work(wk);
        break;
    }
}

void st02_09_move(PLW *wk);
void st02_09_move(PLW *wk) {
#pragma divbyzerocheck on
    s16 t;

    switch (wk->unk_004) {
    case 0:
        wk->unk_004 += 1;
        wk->disp_flags |= 0xA;
        wk->timer = 0;
    case 1:
        if (st02_car != 0) {
            wk->unk_004 += 1;
            wk->unk_021 = 0;
        } else {
            t = wk->timer + 1;
            wk->timer = t;
            if (t >= wk->unk_022 * 3) {
                wk->timer = 0;
            }
            wk->unk_088 = 0x18 + wk->timer / wk->unk_022;
            wk->unk_02C = model_work;
        }
        break;
    case 2:
        t = wk->timer + 1;
        wk->timer = t;
        if (t >= wk->unk_022 * 3) {
            wk->timer = 0;
            M2C_FIELD(wk, u8 *, 0x21) += 1;
            if (M2C_FIELD(wk, u8 *, 0x21) >= 6) {
                wk->unk_004 = 1;
            }
        } else {
            wk->unk_088 = 0xA + wk->timer / wk->unk_022;
            wk->unk_02C = model_work;
        }
        break;
    }
}
#pragma divbyzerocheck off

INCLUDE_ASM("asm/nonmatchings/st02", st02_10_move);

INCLUDE_ASM("asm/nonmatchings/st02", st02_11_move);
