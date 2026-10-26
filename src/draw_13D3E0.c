#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK flSetRenderState(M2C_UNK, M2C_UNK);
void draw_ambience_set();

void draw_ambience_set(void) {
    flSetRenderState(0xE, 0);
}

s32 draw_bilinear_set(s32 arg0);
s32 draw_bilinear_set(s32 arg0) {
    return flSetRenderState(0x61, (arg0 != 0) ? 0 : 0x10000);
}

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cpSetTrnslMode);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_work_model_sub);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_work_model_exec);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_work_model_fade);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_work_model_atrb);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cptrans_player);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cptrans_bdogef);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cptrans_sub);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cptrans_pos_calc);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cptrans_effect);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_work_efct_model_exec);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cpExecuteClay);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_reverse_screen);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cptrans_shd);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_fade_screen);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_work_sprite_sub);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_work_board_sub);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_work_board_sub2);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cpSprPut);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cpBeta);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", calc_2d_zpos);
