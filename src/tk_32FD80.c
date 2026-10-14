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

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_tor_plate_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_tor_honsen_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_tor_number_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_tor_waku_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", tk_lose_mv);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", set_tournament);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", rest_time_move);

INCLUDE_ASM("asm/nonmatchings/tk_32FD80", set_rest_time);
