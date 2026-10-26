#include "common.h"
#include "plw.h"
void pls1a_ers();
void pls1a_die();

void free_set_0027FF30(s32, s32);
void pls1a_set();
void pls1a_set(s32 arg0, s32 arg1) {
    u32 temp_s2;

    temp_s2 = arg1 & 0xFF;
    switch (temp_s2) {
    case 0:
        free_set_0027FF30(arg0, 1);
        break;
    case 1:
        free_set_0027FF30(arg0, 2);
        break;
    case 2:
        free_set_0027FF30(arg0, 3);
        break;
    case 3:
        free_set_0027FF30(arg0, 4);
        break;
    case 5:
        free_set_0027FF30(arg0, 5);
        break;
    case 6:
        free_set_0027FF30(arg0, 6);
        break;
    case 7:
        free_set_0027FF30(arg0, 7);
        break;
    case 8:
        free_set_0027FF30(arg0, 8);
        break;
    }
    if ((s32) temp_s2 >= 0x2B) {
        free_set_0027FF30(arg0, arg1);
    }
}

#include "m2c.h"
M2C_UNK pls1a_move(void *, s32);

void free_set_0027FF30(s32 arg0, s32 arg1) {
    s32 temp_a1;
    void *temp_v0;

    if ((temp_v0 = (void *) (Pull_work(0, 0, 0))) != 0) {
        M2C_FIELD(temp_v0, M2C_UNK (**)(void *, s32), 0x10) = pls1a_move;
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
    }
    temp_a1 = arg1 & 0xFF;
    if (temp_a1 == 5) {
        pls1a_move(temp_v0, temp_a1);
    }
}


INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_move);

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_mov);

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_int1);

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_mov1);

INCLUDE_ASM("asm/nonmatchings/pls1a", pls1a_int);

void pls1a_die(PLW *wk) {
    wk->unk_004 += 1;
    pls1a_ers(wk);
}

void pls1a_ers(PLW *wk) {
    Push_work();
}
