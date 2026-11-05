#include "common.h"
#include "plw.h"
#include "m2c.h"

void tk_eff_dummy();
extern s32 tk_dialog_mv04_0032E5A0[];
void tk_disp_dialog5(s32 arg0);
void tk_disp_dialog5(s32 arg0) {
    tk_bg_set();
    tk_eff_set(1, 0x41, (s32 *) tk_eff_dummy);
    tk_eff_set(1, 0xAE, (s32 *) tk_eff_dummy);
    M2C_FIELD(tk_eff_set(1, 0x1B, (s32 *) (void (*)()) tk_dialog_mv04_0032E5A0), s32 *, 0x14) = arg0;
}

INCLUDE_ASM("asm/nonmatchings/tk_32E530", tk_dialog_mv04_0032E5A0);

void nfDisp(f32, f32, f32, void *);
extern char anon_81_003E00F0[];
void tk_disp_user03(void);
void tk_disp_user03(void) {
    nfSetColor(0);
    nfDisp(30.0f, 402.0f, 2.0f, anon_81_003E00F0);
}

INCLUDE_ASM("asm/nonmatchings/tk_32E530", tk_side_vs);

extern s8 USER_PL_ID;
extern s8 USER_RANK;
extern s8 VS_USER_RANK;
extern u8 rank_set_tbl[];
extern f32 vs_rank_pos_tbl[][2];
void vs_rank_set(s64 arg0);
void vs_rank_set(s64 arg0) {
    s32 var_v1;
    void *temp_v0;

    if (USER_PL_ID == 0) {
        if (arg0 == 0) {
            var_v1 = USER_RANK;
        } else {
            var_v1 = VS_USER_RANK;
        }
    } else if (arg0 == 0) {
        var_v1 = VS_USER_RANK;
    } else {
        var_v1 = USER_RANK;
    }
    if ((s8) var_v1 >= 0x14) {
        var_v1 = 0x13;
    }
    temp_v0 = (void *) (tk_eff_set(2, *(s16 *)((u8 *)rank_set_tbl + ((s8) var_v1 * 2)), (s32 *) tk_eff_dummy));
    M2C_FIELD(temp_v0, f32 *, 0x30) = vs_rank_pos_tbl[(s8) arg0][0];
    M2C_FIELD(temp_v0, f32 *, 0x34) = vs_rank_pos_tbl[(s8) arg0][1];
    M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) arg0;
    M2C_FIELD(temp_v0, s8 *, 0x20) = 0;
}

INCLUDE_ASM("asm/nonmatchings/tk_32E530", re_rank_set);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", vs_char_set);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", tk_WinLose_re);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", tk_cursor_re);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", tk_plate_re);

INCLUDE_ASM("asm/nonmatchings/tk_32E530", result_char_set);
