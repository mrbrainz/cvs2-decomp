#include "common.h"
#include "plw.h"
void pls07_ers();
void pls07_die();

void free_set_00276950(s32, s32);
void pls07_set();
void pls07_set(PLW *arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 & 0xFF;
    switch (temp_a1) {                              /* irregular */
    case 0:
        free_set_00276950((s32) arg0, 0x4E);
        break;
    case 1:
        free_set_00276950((s32) arg0, 0x48);
        break;
    case 2:
        free_set_00276950((s32) arg0, 0x49);
        break;
    case 3:
        free_set_00276950((s32) arg0, 0x4A);
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls07", free_set_00276950);

INCLUDE_ASM("asm/nonmatchings/pls07", pls07_move);

INCLUDE_ASM("asm/nonmatchings/pls07", pls07_int);

INCLUDE_ASM("asm/nonmatchings/pls07", pls07_mov);

void pls07_die(PLW *wk) {
    wk->unk_004 += 1;
    pls07_ers(wk);
}

void pls07_ers(PLW *wk) {
    Push_work();
}
