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

INCLUDE_ASM("asm/nonmatchings/st02", st02_03_move);

INCLUDE_ASM("asm/nonmatchings/st02", st02_04_pull_sub);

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

INCLUDE_ASM("asm/nonmatchings/st02", st02_07_move);

INCLUDE_ASM("asm/nonmatchings/st02", st02_08_move);

INCLUDE_ASM("asm/nonmatchings/st02", st02_09_move);

INCLUDE_ASM("asm/nonmatchings/st02", st02_10_move);

INCLUDE_ASM("asm/nonmatchings/st02", st02_11_move);
