#ifndef PLW_H
#define PLW_H
#include "common.h"

/* Player work struct. Layout is PARTIAL; see NOTES.md "PLW evidence log".
 * Unknown regions are padding; field names marked UNVERIFIED are guesses. */
typedef struct PLW {
    /* 0x000 */ s8 unk_000[7];
    /* 0x007 */ s8 step; /* UNVERIFIED name: sub-state index, pl22_win switches on it */
    /* 0x008 */ s8 unk_008[0xA4 - 0x8];
    /* 0x0A4 */ u8 unk_0A4; /* pl22_win0: set from unk_1B6 */
    /* 0x0A5 */ s8 unk_0A5[0x1AF - 0xA5];
    /* 0x1AF */ u8 unk_1AF; /* cmd_sp_upper_ck: set to 1 on super */
    /* 0x1B0 */ s8 unk_1B0[0x1B6 - 0x1B0];
    /* 0x1B6 */ u8 unk_1B6;
    /* 0x1B7 */ s8 unk_1B7[0x1D6 - 0x1B7];
    /* 0x1D6 */ u8 unk_1D6; /* cmd_sp_upper_ck: must be 0 to allow super */
    /* 0x1D7 */ s8 unk_1D7[0x1D9 - 0x1D7];
    /* 0x1D9 */ u8 unk_1D9; /* pl22_win2: index into win_chr_tbl */
    /* 0x1DA */ s8 unk_1DA[0x200 - 0x1DA];
    /* 0x200 */ s16 unk_200; /* cmd_sp_upper_ck: set to 3 (sh) */
    /* 0x202 */ s8 unk_202[0x2D8 - 0x202];
    /* 0x2D8 */ s8 unk_2D8[4]; /* cmd_sp_upper_ck: passed to cmd_236236p_check/combo_punch; size unknown */
} PLW;

/* System work. PARTIAL. */
typedef struct SYS {
    /* 0x000 */ s8 unk_000[0x125];
    /* 0x125 */ s8 unk_125; /* non-zero blocks pl22_win1 step advance; meaning unknown */
} SYS;

extern SYS *Sys; /* 0x3F2570, gp-relative */

void pl_char_move(PLW *wk);
s32 cmd_236236p_check(PLW *wk, s8 *cmd); /* UNVERIFIED signatures below */
s32 super_ck(PLW *wk);
s32 super_ok_ck(PLW *wk);
void pl_super_set(PLW *wk);
void combo_punch(PLW *wk, s8 *cmd);
void pl_char_set(PLW *wk, s32 a1, s32 a2); /* UNVERIFIED arg types */

#endif
