#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/load_140750", poladrs_change);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_player);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_sub);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_req);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_set);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_stage);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_effect);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm00);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm01);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm02);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm03);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm04);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm05);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm06);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm07);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm18);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm20);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm29);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm30);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dc09);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dc13);

extern s32 RAM_FREE_WORK_START;
M2C_UNK Meltw(s32, s32);
M2C_UNK load_nml_texture(s32, void *, M2C_UNK);
void load_arc_texture();
void load_arc_texture(s32 arg0, void *arg1, M2C_UNK arg2) {
    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg1, s32 *, 4), RAM_FREE_WORK_START);
    load_nml_texture(arg0, arg1, arg2);
}

INCLUDE_ASM("asm/nonmatchings/load_140750", load_nml_texture);

extern s32 RAM_FREE_WORK_START;
M2C_UNK Meltw(s32, s32);
M2C_UNK load_nml_sprite(s32, s32);
void load_arc_sprite();
void load_arc_sprite(s32 arg0, s32 *arg1) {
    Meltw(RAM_FREE_WORK_START + *arg1, RAM_FREE_WORK_START);
    load_nml_sprite(arg0, RAM_FREE_WORK_START);
}

INCLUDE_ASM("asm/nonmatchings/load_140750", load_nml_sprite);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_plface_set);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_modface_set);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_selface_set);

INCLUDE_ASM("asm/nonmatchings/load_140750", Reload_set);

INCLUDE_ASM("asm/nonmatchings/load_140750", sel_face_reload);

INCLUDE_ASM("asm/nonmatchings/load_140750", mod_face_reload);

INCLUDE_ASM("asm/nonmatchings/load_140750", pit_face_reload);

INCLUDE_ASM("asm/nonmatchings/load_140750", end_face_reload);
