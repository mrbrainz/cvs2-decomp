#include "common.h"
#include "plw.h"
void to_over_sub();
void to_continue_sub();
extern void (*pl_move_jmp__149[])();
void pl_move();
void ne_flash_reset();
#include "m2c.h"
void pl_move00();

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", com_load_set);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", ret_lobby_init);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", PlOverMove);

extern void (*pl_over_jmp__102[])();
void pl_over_main();
void pl_over_main(PLW *wk) {
    pl_over_jmp__102[wk->unk_3C2[0x10A]]();
}

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_wait);

void pl_move(PLW *wk) {
    pl_move_jmp__149[wk->unk_3C2[0x10B]]();
}

void pl_move00(PLW *wk) {
    wk->unk_3C2[0x10B] += 1;
}

void pl_move01();
void pl_move01(PLW *wk) {
    if (!(wk->unk_3C2[0x116] & (Sys->unk_03B[0xC8] | Sys->unk_03B[0xC9])) || (Sys->unk_03B[0xCD] != 0)) {
        wk->unk_3C2[0x10B] += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_move02);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_continue);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry_init);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry_mv);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", name_time_limit);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", ne_flash_sub);

void ne_flash_reset(PLW *wk) {
    M2C_FIELD(wk, s16 *, 0x4D6) = 0x28;
    wk->unk_3C2[0x10D] = 1;
}

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", ne_to_end);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", rename_sub);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", rename_sub2);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", slang_check);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry_mv00);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry_mv01);

void pl_entry_mv02();
void pl_entry_mv02(PLW *wk) {
    if (wk->unk_550[3] != 0) {
        slang_check(wk);
    } else {
        rename_sub(wk);
    }
    ne_to_end(wk);
}

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_entry_mv03);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", pl_over);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", to_game_init);

INCLUDE_ASM("asm/nonmatchings/pl_19DC50", to_continue_init);

void to_attend_sub();
void to_attend_sub(PLW *wk) {
    Sys->unk_000[0x2C] |= wk->unk_3C2[0x116];
    Sys->unk_03B[0xC9] |= wk->unk_3C2[0x116];
    Sys->unk_03B[0xCF] = 1;
    Sys->unk_033[0] = 0;
    Sys->unk_032 = 1;
    wk->unk_3C2[0x10A] = 1;
    wk->unk_3C2[0x10B] = 0;
}

void to_continue_sub(PLW *wk) {
    wk->unk_3C2[0x10A] = 2;
    wk->unk_3C2[0x10B] = 0;
    M2C_FIELD(wk, s16 *, 0x4D0) = 0xA;
    M2C_FIELD(wk, s16 *, 0x4D2) = 0x50;
}

void to_over_sub(PLW *wk) {
    wk->unk_3C2[0x10A] = 3;
    wk->unk_3C2[0x10B] = 0;
    wk->unk_3C2[0x117] = 0;
    wk->unk_550[1] = 0xA;
    wk->unk_550[2] = 0xA;
}
