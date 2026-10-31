#include "common.h"
#include "plw.h"
extern void (*staff_mv_jmp__243[])();
void staff_mv();
#include "m2c.h"
void staff_mv03();

void draw_dm29();
extern void (*staff_roll_jmp__38[])();
s32 StaffrollMain();
s32 StaffrollMain(void) {
    staff_roll_jmp__38[Sys->unk_000[4]]();
    Work_move(4);
    Work_move(5);
    Work_move(3);
    return GameTransSet((s32 *) draw_dm29);
}

INCLUDE_ASM("asm/nonmatchings/staff", staff_roll00);

INCLUDE_ASM("asm/nonmatchings/staff", staff_roll01);

INCLUDE_ASM("asm/nonmatchings/staff", staff_roll02);

M2C_UNK Work_init_all();
void staff_roll03();
void staff_roll03(void) {
    if (screen_fade_ck() == 0) {
        Work_init_all();
        Sys->unk_000[3] += 1;
        Sys->unk_000[4] = 0;
    }
}

M2C_UNK screen_fade_set(M2C_UNK, M2C_UNK, M2C_UNK);
void staff_end();
void staff_end(void) {
    Sys->unk_000[4] = 3;
    Sys->unk_000[5] = 0;
    screen_fade_set(0xFF000000, 0x1E, 1);
    sdStreamFadeOutN(0x3C);
}

void staff_model_sub4(s8 arg0, s8 arg1, s8 arg2, s16 arg3);
void staff_model_set(void);
void staff_model_set(void) {
    void *temp_v0;
    void *temp_v0_2;

    if (Sys->unk_03B[0xCE] > 0) {
        staff_model_sub4(0, 0, 0, 0);
        staff_model_sub4(0, 1, 0, 0);
        staff_model_sub4(0, 2, 0, 0);
        staff_model_sub4(2, 0, 0, 0);
    }
    if (Sys->unk_03B[0xCE] >= 3) {
        if ((temp_v0 = (void *) Pull_work(0, 3, 0)) != 0) {
            M2C_FIELD(temp_v0, void (**)(), 0x10) = staff_mv;
            M2C_FIELD(temp_v0, s8 *, 0x23) = 5;
            temp_v0_2 = (void *) Pull_work((s32) temp_v0, 3, 2);
            if (temp_v0_2 != 0) {
                M2C_FIELD(temp_v0_2, void (**)(), 0x10) = staff_mv;
                M2C_FIELD(temp_v0_2, s8 *, 0x23) = 9;
                M2C_FIELD(temp_v0_2, void **, 0x18) = temp_v0;
            }
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/staff", staff_model_set2);

INCLUDE_ASM("asm/nonmatchings/staff", thunder_set0);

INCLUDE_ASM("asm/nonmatchings/staff", thunder_set1);

void staff_model_sub(s8 arg0, s8 arg1, s8 arg2, s16 arg3);
void staff_model_sub(s8 arg0, s8 arg1, s8 arg2, s16 arg3) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = staff_mv;
        M2C_FIELD(temp_v0, s8 *, 0x23) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = arg3;
    }
}

void staff_model_sub2(s8 arg0, s8 arg1, s8 arg2, s16 arg3);
void staff_model_sub2(s8 arg0, s8 arg1, s8 arg2, s16 arg3) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 3, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = staff_mv;
        M2C_FIELD(temp_v0, s8 *, 0x23) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = arg3;
    }
}

INCLUDE_ASM("asm/nonmatchings/staff", staff_model_sub3);

void staff_model_sub4(s8 arg0, s8 arg1, s8 arg2, s16 arg3) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 4, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = staff_mv;
        M2C_FIELD(temp_v0, s8 *, 0x23) = arg0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = arg2;
        M2C_FIELD(temp_v0, s16 *, 0x1E) = arg3;
    }
}

INCLUDE_ASM("asm/nonmatchings/staff", staff_name_set);

void staff_mv(void *arg0) {
    staff_mv_jmp__243[M2C_FIELD(arg0, s8 *, 0x23)]();
}

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv00);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv01);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv02);

void staff_mv03(void) {

}

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv04);

INCLUDE_ASM("asm/nonmatchings/staff", work_pos_calc);

INCLUDE_ASM("asm/nonmatchings/staff", eplogue_mv);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv06);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv07);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv08);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv09);

INCLUDE_ASM("asm/nonmatchings/staff", staff_mv0a);
