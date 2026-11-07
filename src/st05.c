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

INCLUDE_ASM("asm/nonmatchings/st05", ship_se_req);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_move);

void st05_02_move(PLW *wk);
void st05_02_move(PLW *wk) {
    s8 temp_a2;
    PLW *temp_a3;

    temp_a3 = wk->owner;
    *(V3f *)((u8 *)wk + 0x30) = *(V3f *)((u8 *)temp_a3 + 0x30);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a3 + 0x48);
    temp_a2 = wk->unk_004;
    switch (temp_a2) {
    case 0:
        wk->unk_004 = temp_a2 + 1;
        wk->unk_002 = 1;
    case 1:
        if (temp_a3->unk_004 >= 4) {
            wk->unk_004 += 1;
            if ((u8) wk->unk_021 != 0) {
                wk->unk_002 = 0;
                wk->unk_004 += 1;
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

INCLUDE_ASM("asm/nonmatchings/st05", st05_03_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_04_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_05_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_06_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_07_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_08_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_09_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_0A_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_0B_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_0C_move);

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

INCLUDE_ASM("asm/nonmatchings/st05", st05_0E_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_0f_model_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_0F_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_10_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_11_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_12_move);

s32 color_add(f32 a, f32 b, void *arg0, s16 frames);
s32 color_add(f32 a, f32 b, void *arg0, s16 frames) {
    PLW *wk = arg0;
    f32 v;
    s32 var_v0;
    s8 temp_a2;

    temp_a2 = wk->unk_005;
    var_v0 = 0;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (!(a < b)) {
            wk->unk_005 = (s8) (temp_a2 + 1);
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
            wk->unk_005 = (s8) (wk->unk_005 + 1);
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

s32 color_sub(f32 a, f32 b, void *arg0, s16 frames);
s32 color_sub(f32 a, f32 b, void *arg0, s16 frames) {
    PLW *wk = arg0;
    f32 v;
    s32 var_v0;
    s8 temp_a2;

    temp_a2 = wk->unk_005;
    var_v0 = 0;
    switch (temp_a2) {                              /* irregular */
    case 0:
        if (!(a < b)) {
            wk->unk_005 = (s8) (temp_a2 + 1);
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
            wk->unk_005 = (s8) (wk->unk_005 + 1);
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

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub);

struct stage_v3 { f32 x,y,z; };
void stage_wk_move();
extern u8 model_work[];
M2C_UNK st05_01_pull_sub3(M2C_UNK, void *);
extern u8 st05_01_pull_tbl2[];
void st05_01_pull_sub2(s32 arg0);
void st05_01_pull_sub2(s32 arg0) {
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

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub3);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub4);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub5);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub6);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub7);

INCLUDE_ASM("asm/nonmatchings/st05", st05_05_pull_sub);

INCLUDE_ASM("asm/nonmatchings/st05", st05_05_pull_sub2);

INCLUDE_ASM("asm/nonmatchings/st05", st05_03_pull_sub);

INCLUDE_ASM("asm/nonmatchings/st05", st05_10_pull_sub);
