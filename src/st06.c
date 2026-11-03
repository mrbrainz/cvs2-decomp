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
void st06_01_pull_sub(s32 arg0, s32 arg1);
void st06_01_pull_sub(s32 arg0, s32 arg1) {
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

INCLUDE_ASM("asm/nonmatchings/st06", st06_02_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_03_pull_sub);

INCLUDE_ASM("asm/nonmatchings/st06", st06_03_move);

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
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (50.0f * (f32) arg0->timer);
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
    M2C_FIELD(arg0, f32 *, 0x7C) = (f32) (50.0f * (f32) arg0->timer);
}

INCLUDE_ASM("asm/nonmatchings/st06", st06_06_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_07_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_08_move);

INCLUDE_ASM("asm/nonmatchings/st06", st06_09_move);
