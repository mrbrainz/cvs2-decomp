#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*eff_move_tbl__57[])();
void pl0e_eff_move();
void pl0e_eff_die();
s32 Push_work();
void pl0e_eff_erase();

void pl0e_eff_main();
s32 pl0e_eff_set();
s32 pl0e_eff_set(PLW *arg0, s32 arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pl0e_eff_main;
        M2C_FIELD(temp_v0, PLW **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) arg0->unk_001;
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0->unk_548;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) arg2;
        M2C_FIELD(temp_v0, s8 *, 0xAF) = (s8) arg0->unk_0AF;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pl0e_eff_main);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pl0e_eff_init);

void pl0e_eff_move(PLW *wk) {
    eff_move_tbl__57[wk->unk_020[0]]();
}

INCLUDE_ASM("asm/nonmatchings/move_2788C0", type_0000_00278A60);

INCLUDE_ASM("asm/nonmatchings/move_2788C0", pos_set_00);

void move_0000();
void move_0000(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    wk->step += 1;
    temp_v1 = temp_s1->cd->anim;
    M2C_FIELD(wk, u8 **, 0xC0) = &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)];
    ef_char_set(wk, M2C_FIELD(wk, u8 **, 0xC0), 5);
    wk->dir = temp_s1->dir ^ 1;
    pos_set_00(wk);
}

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

void move_0401();
void move_0401(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x1C) = (s16) (M2C_FIELD(arg0, s16 *, 0x1C) - 1);
    if (M2C_FIELD(arg0, s16 *, 0x1C) <= 0) {
        M2C_FIELD(arg0, s8 *, 7) = (s8) (M2C_FIELD(arg0, s8 *, 7) + 1);
        ef_char_set(arg0, M2C_FIELD(arg0, void **, 0xC0), (void *)4);
    }
    pl_jump_sub(arg0);
    ef_char_move(arg0);
}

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
