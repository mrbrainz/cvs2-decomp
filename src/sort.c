#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/sort", sort_score);

INCLUDE_ASM("asm/nonmatchings/sort", sort_win);

extern s8 option_init_tbl[];
static s32 ex_option_ck();
static s32 ex_option_ck(void *arg0) {
    if (Sys->unk_132[0] == option_init_tbl[68]) {
        if ((Sys->unk_12E[0] == option_init_tbl[70]) && (Sys->unk_130[0] == option_init_tbl[72]) && (Sys->unk_158[0] == option_init_tbl[74]) && (Sys->unk_132[1] == option_init_tbl[69]) && (Sys->unk_12E[1] == option_init_tbl[71]) && (Sys->unk_130[1] == option_init_tbl[73]) && (Sys->unk_158[1] == option_init_tbl[75])) {
            return 0;
        }
        goto block_10;
    }
block_10:
    M2C_FIELD(arg0, s32 *, 0x57C) = 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/sort", sort_survival);

INCLUDE_ASM("asm/nonmatchings/sort", sv_rank_ck);
