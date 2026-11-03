#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", CommonTextureReloadA);

M2C_UNK flMemcpy(M2C_UNK, s32, s32, s32);
M2C_UNK flPS2ConvertAlpha(M2C_UNK, s32, s32);
void PaletteConvertRECtoNATIVE(s32 arg0, M2C_UNK arg1, void *arg2);
void PaletteConvertRECtoNATIVE(s32 arg0, M2C_UNK arg1, void *arg2) {
    s32 *p = (s32 *)arg2;
    s32 temp_a3;

    temp_a3 = p[1];
    flMemcpy(arg1, arg0, p[5] * (temp_a3 * p[2]), temp_a3);
    if (p[5] == 4) {
        flPS2ConvertAlpha(arg1, p[1], p[2]);
    }
}

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_stage_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_player_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_demo_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_ad_demo_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_net_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_gauge_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_cockpit_grid);

INCLUDE_ASM("asm/nonmatchings/camera_142AB0", camera_set_on_cockpit2_grid);
