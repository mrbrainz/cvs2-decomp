#ifndef PLW_H
#define PLW_H
#include "common.h"

/* Player work struct. Layout is PARTIAL; see NOTES.md "PLW evidence log".
 * Unknown regions are padding; field names marked UNVERIFIED are guesses. */
typedef struct PLW {
    /* 0x000 */ s8 unk_000[7];
    /* 0x007 */ s8 step; /* UNVERIFIED name: sub-state index, pl22_win switches on it */
} PLW;

/* System work. PARTIAL. */
typedef struct SYS {
    /* 0x000 */ s8 unk_000[0x125];
    /* 0x125 */ s8 unk_125; /* non-zero blocks pl22_win1 step advance; meaning unknown */
} SYS;

extern SYS *Sys; /* 0x3F2570, gp-relative */

void pl_char_move(PLW *wk);

#endif
