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

INCLUDE_ASM("asm/nonmatchings/st05", st05_0D_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_0E_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_0f_model_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_0F_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_10_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_11_move);

INCLUDE_ASM("asm/nonmatchings/st05", st05_12_move);

INCLUDE_ASM("asm/nonmatchings/st05", color_add);

INCLUDE_ASM("asm/nonmatchings/st05", color_sub);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub2);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub3);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub4);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub5);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub6);

INCLUDE_ASM("asm/nonmatchings/st05", st05_01_pull_sub7);

INCLUDE_ASM("asm/nonmatchings/st05", st05_05_pull_sub);

INCLUDE_ASM("asm/nonmatchings/st05", st05_05_pull_sub2);

INCLUDE_ASM("asm/nonmatchings/st05", st05_03_pull_sub);

INCLUDE_ASM("asm/nonmatchings/st05", st05_10_pull_sub);
