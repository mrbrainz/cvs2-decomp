#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*eff_move_tbl__57[])();
void pl0e_eff_move();
void pl0e_eff_die();
s32 Push_work();
void pl0e_eff_erase();

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pl0e_eff_set);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pl0e_eff_main);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pl0e_eff_init);

void pl0e_eff_move(PLW *wk) {
    eff_move_tbl__57[wk->unk_01C[4]]();
}

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0000_00278A60);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pos_set_00);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0000);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0001);

void move_0002();
void move_0002(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        return;
    }
    ef_char_move();
}

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0004);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0400);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0401);

M2C_UNK pl_jump_sub();
void move_0402();
void move_0402(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        return;
    }
    pl_jump_sub();
    ef_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0005);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0006);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0600);

void move_0601();
void move_0601(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        return;
    }
    ef_char_move();
}

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0007);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0700);

extern void (*type_0008_jp__192[2])();
void type_0008();
void type_0008(PLW *wk) {
    type_0008_jp__192[wk->step]();
}

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0800);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", move_0801);

void pl0e_eff_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002[0] = 0;
}

void pl0e_eff_erase(PLW *wk) {
    Push_work();
}
