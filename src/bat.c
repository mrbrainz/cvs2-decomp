#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*bat_400_jp__163[])();
void bat_400();
void pl0e_bat_die();
s32 Push_work();
void pl0e_bat_erase();

INCLUDE_ASM("asm/nonmatchings/bat", pl0e_bat_set);

void rate_add_nm();
void rate_add_nm(PLW *wk) {
    M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + wk->unk_090);
    wk->unk_090 += wk->unk_098;
    M2C_FIELD(wk, s32 *, 0x40) = (s32) (M2C_FIELD(wk, s32 *, 0x40) + wk->unk_094);
    wk->unk_094 += wk->unk_09C;
}

INCLUDE_ASM("asm/nonmatchings/bat", rate_add_sub);

INCLUDE_ASM("asm/nonmatchings/bat", pl0e_bat_main);

INCLUDE_ASM("asm/nonmatchings/bat", bat_prio_set);

void bat_000();
void bat_000(PLW *wk) {
    s8 temp_a1;

    temp_a1 = wk->unk_004;
    switch (temp_a1) {                              /* irregular */
    case 0:
        wk->unk_004 = temp_a1 + 1;
        wk->unk_002 = 0;
        break;
    case 1:
        bat_prio_set(wk);
        break;
    case 2:
        pl0e_bat_die();
        break;
    case 3:
        pl0e_bat_erase();
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/bat", bat_100);

INCLUDE_ASM("asm/nonmatchings/bat", bat_100_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_100_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_200);

INCLUDE_ASM("asm/nonmatchings/bat", bat_200_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_200_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_300);

INCLUDE_ASM("asm/nonmatchings/bat", bat_300_init);

void bat_400(PLW *wk) {
    bat_400_jp__163[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/bat", bat_400_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_400_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_500);

INCLUDE_ASM("asm/nonmatchings/bat", bat_500_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_500_move);

extern void (*bat_700_jp__208[])();
void bat_700();
void bat_700(PLW *wk) {
    bat_700_jp__208[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/bat", bat_700_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_700_move);

extern void (*bat_800_jp__223[])();
void bat_800();
void bat_800(PLW *wk) {
    bat_800_jp__223[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/bat", bat_800_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_800_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_800_die);

INCLUDE_ASM("asm/nonmatchings/bat", bat_900);

INCLUDE_ASM("asm/nonmatchings/bat", bat_900_init);

extern void (*bat_a00_jp__306[])();
void bat_a00();
void bat_a00(PLW *wk) {
    bat_a00_jp__306[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/bat", bat_a00_init);

void bat_a00_move();
void bat_a00_move(PLW *wk) {
    ef_char_move();
    bat_prio_set(wk);
}

extern void (*PRIO_BAT_FR00_jp__323[])();
void bat_b00();
void bat_b00(PLW *wk) {
    PRIO_BAT_FR00_jp__323[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/bat", bat_b00_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_b00_move);

void bat_b00_die();
void bat_b00_die(PLW *wk) {
    ef_char_move();
    bat_prio_set(wk);
}

extern void (*bat_c00_jp__346[])();
void bat_c00();
void bat_c00(PLW *wk) {
    bat_c00_jp__346[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/bat", bat_c00_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_c00_move);

extern void (*bat_d00_jp__366[])();
void bat_d00();
void bat_d00(PLW *wk) {
    bat_d00_jp__366[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/bat", bat_d00_init);

INCLUDE_ASM("asm/nonmatchings/bat", bat_d00_move);

INCLUDE_ASM("asm/nonmatchings/bat", bat_d00_die);

void pl0e_bat_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002 = 0;
}

void pl0e_bat_erase(PLW *wk) {
    Push_work();
}
