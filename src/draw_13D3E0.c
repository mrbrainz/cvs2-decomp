#include "common.h"
#include "plw.h"
#include "m2c.h"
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

s32 cpSetTrnslMode(s32 arg0, s32 arg1);
s32 cpSetTrnslMode(s32 arg0, s32 arg1) {
    s32 var_a2;
    s32 var_s0;

    var_s0 = 1;
    var_a2 = 0;
    switch (arg0) {
    case 1:
        switch (arg1) {
        case 0:
            var_s0 = 0x32;
            break;
        case 1:
            var_s0 = 0x11;
            break;
        case 4:
            var_s0 = 0x21;
            break;
        }
        break;
    case 3:
        switch (arg1) {
        case 0:
            var_a2 = 0x400;
            var_s0 = 0x11;
            break;
        }
        break;
    case 4:
        switch (arg1) {
        case 1:
            var_s0 = 0x12;
            break;
        case 5:
            var_s0 = 0x32;
            break;
        }
        break;
    }
    flSetRenderState(0xD, var_a2);
    return flSetRenderState(0x5D, var_s0);
}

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

f32 calc_2d_zpos(f32);
void flps0D00(void *);
void draw_reverse_screen(void);
void draw_reverse_screen(void) {
    struct {
        f32 x0, y0, z0, w0;
        f32 x1, y1, z1, w1;
        s32 color;
    } r;
    f32 z;

    z = calc_2d_zpos(-110.0f);
    r.x0 = 0;
    r.y0 = 0;
    r.z0 = z;
    r.x1 = 640.0f;
    r.y1 = 448.0f;
    r.z1 = z;
    r.color = -1;
    cpSetTrnslMode(3, 0);
    flps0D00(&r);
    cpSetTrnslMode(4, 5);
}

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cptrans_shd);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_fade_screen);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_work_sprite_sub);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_work_board_sub);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", draw_work_board_sub2);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cpSprPut);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", cpBeta);

INCLUDE_ASM("asm/nonmatchings/draw_13D3E0", calc_2d_zpos);
