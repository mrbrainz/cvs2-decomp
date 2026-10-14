#include "common.h"
#include "plw.h"
extern void (*tk_eff_mv_jmp__123[])();
void tk_eff_mv_003300D0();
#include "m2c.h"
void tk_eff_mv_00();

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_tournament_entrance);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_tournament_lobby);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_tournament_gallery);

void tk_eff_mv_003300D0(void *arg0) {
    tk_eff_mv_jmp__123[M2C_FIELD(arg0, s8 *, 0x20)]();
}

void tk_eff_mv_00(void) {

}

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_eff_mv_01);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_eff_mv_02);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_eff_mv_03);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_eff_mv_04);

extern void (*tk_cursor_mv_jmp__241[2])();
void tk_cursor_mv();
void tk_cursor_mv(void *arg0) {
    tk_cursor_mv_jmp__241[M2C_FIELD(arg0, s8 *, 0x20)]();
}

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_cursor_mv_00);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_cursor_mv_01);

extern void (*tk_string_mv_jmp__286[])();
void tk_string_mv();
void tk_string_mv(void *arg0) {
    tk_string_mv_jmp__286[M2C_FIELD(arg0, s8 *, 0x20)]();
}

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_string_mv_00);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_string_mv_01);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_string_mv_02);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", Set_disp_tour_info);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_mask_mv_00);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tournament_uv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_tournament_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_block_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_number_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_dummy_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_medal_mv);

s32 GetMaxLevel();
M2C_UNK tk_eff_change(void *, M2C_UNK);
extern u8 DispBlockLevel;
extern u8 Tr_matching_chat;
void tk_tor_plate_mv();
void tk_tor_plate_mv(void *arg0) {
    u8 temp_s0;

    if (Tr_matching_chat != 0) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        return;
    }
    M2C_FIELD(arg0, s8 *, 2) = 1;
    temp_s0 = DispBlockLevel;
    if (temp_s0 == (GetMaxLevel() & 0xFF)) {
        if (temp_s0 != 1) {
            tk_eff_change(arg0, 0x8C);
            return;
        }
        goto block_6;
    }
block_6:
    tk_eff_change(arg0, 0x74);
}

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_tor_honsen_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_tor_number_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_tor_waku_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_lose_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", set_tournament);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", rest_time_move);

void *tk_eff_set(M2C_UNK, M2C_UNK, M2C_UNK *);
extern u8 rest_time_move[];
void set_rest_time();
void set_rest_time(void) {
    void *temp_v0;

    temp_v0 = tk_eff_set(1, 0x2B, (void *)rest_time_move);
    M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x10);
    M2C_FIELD(temp_v0, s32 *, 0x30) = 0x41E00000;
    M2C_FIELD(temp_v0, s32 *, 0x34) = 0xC34F0000;
    M2C_FIELD(temp_v0, s32 *, 0x48) = 0x4009999A;
    M2C_FIELD(temp_v0, s32 *, 0x50) = 0x3F800000;
    M2C_FIELD(temp_v0, s32 *, 0x4C) = 0x3F800000;
}
