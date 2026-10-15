#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item00_set);

extern u8 model_work[];
extern u8 sel_item00[];
void net_item00_set();
void net_item00_set(void) {
    void *temp_v0;
    void *temp_v0_2;

    temp_v0 = (void *) (Pull_work(0, 5, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)sel_item00;
        M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
        M2C_FIELD(temp_v0, s16 *, 0x88) = 0;
        M2C_FIELD(temp_v0, void **, 0x2C) = (void *) (model_work + 0x60);
        temp_v0_2 = (void *) (Pull_work(0, 5, 0));
        if (temp_v0_2 != 0) {
            M2C_FIELD(temp_v0_2, M2C_UNK **, 0x10) = (void *)sel_item00;
            M2C_FIELD(temp_v0_2, s8 *, 0x20) = 3;
            M2C_FIELD(temp_v0_2, s16 *, 0x88) = 1;
            M2C_FIELD(temp_v0_2, void **, 0x2C) = (void *) (model_work + 0x60);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item01_set);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item02_set);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item03_set);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item04_set);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item14_set);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item05_set);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item00);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item01);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item02);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item03);

INCLUDE_ASM("asm/nonmatchings/sel_1B97E0", sel_item04);
