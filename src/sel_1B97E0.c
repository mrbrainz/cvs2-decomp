#include "common.h"
#include "plw.h"
#include "m2c.h"

extern u8 sel_item00[];
extern u8 model_work[];
s32 sel_item00_set(void);
s32 sel_item00_set(void) {
    s32 var_s0;
    void *temp_v0;

    var_s0 = 2;
loop_1:
    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, u8 **, 0x10) = sel_item00;
        M2C_FIELD(temp_v0, s8 *, 0x20) = var_s0;
        M2C_FIELD(temp_v0, s16 *, 0x88) = var_s0;
        var_s0 -= 1;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x60);
        if (var_s0 >= 0) {
            goto loop_1;
        }
    }
    return (s32) temp_v0;
}

extern u8 model_work[];
extern u8 sel_item00[];
void net_item00_set();
void net_item00_set(void) {
    PLW *temp_v0;
    PLW *temp_v0_2;

    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))sel_item00;
        temp_v0->unk_020 = 0;
        temp_v0->unk_088 = 0;
        temp_v0->unk_02C = (void *) (model_work + 0x60);
        temp_v0_2 = (void *) (Pull_work(0, 5, 0));
        if (temp_v0_2 != 0) {
            temp_v0_2->move = (void (*)(PLW *))sel_item00;
            temp_v0_2->unk_020 = 3;
            temp_v0_2->unk_088 = 1;
            temp_v0_2->unk_02C = (void *) (model_work + 0x60);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item01_set);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item02_set);

extern u8 sel_item03[];
void sel_item03_set(void);
void sel_item03_set(void) {
    int var_s0;
    void *temp_v0;

    for (var_s0 = 0; var_s0 < 4; var_s0++) {
        temp_v0 = (void *) (Pull_work(0, 5, 1));
        if (temp_v0 == 0) {
            return;
        }
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)sel_item03;
        if (var_s0 < 2) {
            M2C_FIELD(temp_v0, s16 *, 0x88) = 0x12;
            M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work + 0x40;
        } else {
            M2C_FIELD(temp_v0, s16 *, 0x88) = 0x67;
            M2C_FIELD(temp_v0, u8 **, 0x2C) = model_work + 0x40;
        }
        M2C_FIELD(temp_v0, s8 *, 0x20) = var_s0;
    }
}

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item04_set);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item14_set);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item05_set);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item00);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item01);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item02);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item03);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item04);
