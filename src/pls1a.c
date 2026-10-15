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

INCLUDE_ASM("asm/nonmatchings/pls1a", free_set_0027FF30);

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
