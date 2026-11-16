#include "common.h"
#include "plw.h"
#include "m2c.h"

void poladrs_change(void *arg0, void *arg1);
void poladrs_change(void *arg0, void *arg1) {
    s32 temp_a2;
    s32 temp_a3;
    u8 *var_a1;

    var_a1 = arg1;
    temp_a3 = (s32) arg1;
    temp_a2 = (s32) ((u8 *)arg0 - (M2C_FIELD(arg0, s32 *, 8) - 0x20));
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) + temp_a2);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + temp_a2);
    M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) + temp_a2);
    goto loop_check;
loop_body:
    M2C_FIELD(var_a1, s32 *, 8) = (s32) (M2C_FIELD(var_a1, s32 *, 8) + temp_a3);
    var_a1 += 0x10;
loop_check:
    if (M2C_FIELD(var_a1, s16 *, 0) > 0) {
        goto loop_body;
    }
}

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_player);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_sub);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_req);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_set);

M2C_UNK AR_load_texture_memory(M2C_UNK, s32);
M2C_UNK AR_set_material(u8 *, s32, M2C_UNK);
void poladrs_change(void *arg0, void *arg1);
M2C_UNK Meltw(s32, s32);
M2C_UNK Meltw(s32, s32);
extern s32 RAM_FREE_WORK_START;
extern u8 model_work[];
extern s8 stage_type;
M2C_UNK AR_set_model();
static void load_tex_stage(void);
static void load_tex_stage(void) {
    light_set_stage();
    Meltw((s32)((u8 *)RAM_FREE_WORK_START + 0x670000), RAM_FREE_WORK_START);
    poladrs_change((void *)((s32)((u8 *)RAM_FREE_WORK_START + 0x500000)), (void *) RAM_FREE_WORK_START);
    AR_load_texture_memory(0x810, RAM_FREE_WORK_START);
    AR_set_material(model_work, (s32)((u8 *)RAM_FREE_WORK_START + 0x500000), 0x810);
    if (stage_type == 4) {
        flSetRenderState(1, 1);
    }
    AR_set_model(model_work, (s32)((u8 *)RAM_FREE_WORK_START + 0x500000));
    flSetRenderState(1, 0);
}

extern s32 RAM_FREE_WORK_START;
extern u8 model_work[];
M2C_UNK AR_set_effect_model(u8 *, s32, s32, M2C_UNK);
extern s32 RAM_COM_EFCT_START;
static void load_tex_effect();
static void load_tex_effect(void *arg0) {
    light_set(0);
    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    poladrs_change((void *)(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 0)), (void *) RAM_FREE_WORK_START);
    AR_load_texture_memory(0x850, RAM_FREE_WORK_START);
    AR_set_material(model_work + 0x20, RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 0), 0x850);
    AR_set_effect_model(model_work + 0x20, RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 0), RAM_COM_EFCT_START, 0x10000);
}

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm00);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm01);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm02);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm03);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm04);

extern s32 RAM_KEEP_WORK_START;
static void load_tex_dm05(void);
static void load_tex_dm05(void) {
    light_set(0);
    AR_load_texture_memory(0x8B0, (s32)((u8 *)RAM_KEEP_WORK_START + 0x10500));
    AR_set_material(model_work + 0x60, (s32)((u8 *)RAM_KEEP_WORK_START + 0x41440), 0x8B0);
    AR_set_model(model_work + 0x60, (s32)((u8 *)RAM_KEEP_WORK_START + 0x41440));
}

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm06);

static void load_tex_dm07(void);
static void load_tex_dm07(void) {
    light_set(0);
    AR_load_texture_memory(0x910, (s32)((u8 *)RAM_KEEP_WORK_START + 0x54DC0));
    AR_set_material(model_work + 0xC0, (s32)((u8 *)RAM_KEEP_WORK_START + 0x56300), 0x910);
    AR_set_model(model_work + 0xC0, (s32)((u8 *)RAM_KEEP_WORK_START + 0x56300));
}

static void load_tex_dm18(void);
static void load_tex_dm18(void) {
    light_set(0);
    AR_load_texture_memory(0x8D0, (s32)((u8 *)RAM_KEEP_WORK_START + 0x43F80));
    AR_set_material(model_work + 0x80, (s32)((u8 *)RAM_KEEP_WORK_START + 0x484C0), 0x8D0);
    AR_set_model(model_work + 0x80, (s32)((u8 *)RAM_KEEP_WORK_START + 0x484C0));
}

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm20);

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dm29);

static s32 load_nml_texture(s32 arg0, s32 *arg1, s32 arg2);
static M2C_UNK load_plface_set();
extern s8 dm30_tex_conv[8];
static void load_tex_dm30(void *arg0);
static void load_tex_dm30(void *arg0) {
    s32 temp_s0;
    s32 var_v1;
    s32 var_v1_2;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    temp_s0 = RAM_FREE_WORK_START;
    if (Sys->unk_03B[0xC8] == 1) {
        var_v1 = 0;
    } else {
        var_v1 = 1;
    }
    load_plface_set(temp_s0 + M2C_FIELD(((dm30_tex_conv[0] << 4) + temp_s0), s32 *, 8), var_v1 * 3, 2);
    if (Sys->unk_03B[0xC8] != 1) {
        var_v1_2 = 0;
    } else {
        var_v1_2 = 1;
    }
    load_plface_set(temp_s0 + M2C_FIELD(((dm30_tex_conv[1] << 4) + temp_s0), s32 *, 8), var_v1_2 * 3, 2);
    load_nml_texture(0x890, arg0, 2);
}

INCLUDE_ASM("asm/nonmatchings/load_140750", load_tex_dc09);

extern s8 dc13_tex_conv;
static void load_tex_dc13(void *arg0);
static void load_tex_dc13(void *arg0) {
    s32 var_a0;
    s32 base;
    s32 offset;

    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg0, s32 *, 4), RAM_FREE_WORK_START);
    base = RAM_FREE_WORK_START;
    var_a0 = !(Sys->unk_000[0x2D] & 1) ? 0 : 1;
    if ((Sys->unk_03B[0xCD] != 0) || (Sys->unk_03B[0xC8] == 0)) {
        var_a0 ^= 1;
    }
    offset = dc13_tex_conv * 0x10;
    offset += base;
    load_plface_set(base + M2C_FIELD(offset, s32 *, 8), var_a0 * 3, 1, base);
    load_nml_texture(0x890, arg0, 2);
}

extern s32 RAM_FREE_WORK_START;
static void load_arc_texture();
static void load_arc_texture(s32 arg0, void *arg1, M2C_UNK arg2) {
    Meltw(RAM_FREE_WORK_START + M2C_FIELD(arg1, s32 *, 4), RAM_FREE_WORK_START);
    load_nml_texture(arg0, arg1, arg2);
}

static s32 load_nml_texture(s32 arg0, s32 *arg1, s32 arg2) {
    void *temp_s1;

    light_set(0);
    poladrs_change((void *)(RAM_FREE_WORK_START + *arg1), (void *) RAM_FREE_WORK_START);
    AR_load_texture_memory(arg0, RAM_FREE_WORK_START);
    temp_s1 = model_work + (arg2 << 5);
    AR_set_material(temp_s1, RAM_FREE_WORK_START + *arg1, arg0);
    return AR_set_model(temp_s1, RAM_FREE_WORK_START + *arg1);
}

extern s32 RAM_FREE_WORK_START;
s32 load_nml_sprite(s32 arg0, s32 arg1);
void load_arc_sprite();
void load_arc_sprite(s32 arg0, s32 *arg1) {
    Meltw(RAM_FREE_WORK_START + *arg1, RAM_FREE_WORK_START);
    load_nml_sprite(arg0, RAM_FREE_WORK_START);
}

s32 load_nml_sprite(s32 arg0, s32 arg1) {
    s32 temp_v1;
    s32 var_a1;

    var_a1 = arg1;
    temp_v1 = var_a1;
    while (*(volatile s32 *)(var_a1 + 8) > 0) {
        *(volatile s32 *)(var_a1 + 8) += temp_v1;
        var_a1 += 0x10;
    }
    return AR_load_texture_memory(arg0, RAM_FREE_WORK_START);
}

static M2C_UNK load_plface_set(arg0, arg1, arg2)
s32 arg0;
s32 arg1;
s32 arg2;
{
    u8 *t = (u8 *)RAM_FREE_WORK_START + arg1 * 0x15000 + 0x758000; Meltw((s32)(t + *(s32 *)(t + arg2 * 4)), arg0);
}

static void load_modface_set(s32 arg0, s32 arg1);
static void load_modface_set(s32 arg0, s32 arg1) {
    s32 *temp_v1 = (s32 *)RAM_FREE_WORK_START + 0x8D800;

    Meltw((s32)temp_v1 + temp_v1[arg1], arg0);
}

static void load_selface_set(s32 arg0, s32 arg1);
static void load_selface_set(s32 arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = (s32)((u8 *)RAM_FREE_WORK_START + 0x2E9000);
    Meltw(temp_v1 + *(s32 *)(temp_v1 + (arg1 * 4)), arg0);
}

static s32 end_face_reload(void);
static s32 mod_face_reload(s32 arg0);
M2C_UNK pit_face_reload();
static void sel_face_reload(s32 arg0);
extern s8 reload_flag;
void Reload_set();
void Reload_set(void) {
    switch (reload_flag) {
    case 1:
        sel_face_reload(0);
        break;
    case 2:
        sel_face_reload(1);
        break;
    case 3:
        sel_face_reload(0);
        reload_flag = 2;
        return;
    case 5:
        mod_face_reload(0);
        break;
    case 6:
        mod_face_reload(1);
        break;
    case 7:
        mod_face_reload(0);
        reload_flag = 6;
        return;
    case 8:
        pit_face_reload();
        break;
    case 9:
        end_face_reload();
        break;
    }
    reload_flag = 0;
    return;
}

s32 CommonTextureReloadA(s32, s32, s32);
s32 plTIM2GetPaletteAddressFromImage(s32);
s32 plTIM2GetPixelAddressFromImage(s32);
extern struct { u8 pad[6]; u8 f6[10]; } SelectWork;
extern s8 dm01_tex_conv[6];
static void sel_face_reload(s32 arg0) {
    PLW *temp_a0;
    s32 temp_s0;
    s32 var_a1;
    s8 temp_a2;
    s8 temp_a3;
    s32 temp_s1_2;

    temp_a0 = &player_work[arg0];
    temp_a3 = temp_a0->unk_518[0x25];
    temp_a2 = temp_a0->unk_001;
    var_a1 = temp_a2 + (temp_a3 * 0x30);
    if (var_a1 < 0x60) {
        if (temp_a0->unk_548 == 1) {
            if (temp_a2 == 8) {
                var_a1 = temp_a3 + 0x60;
            }
            if (temp_a2 == 9) {
                var_a1 = temp_a3 + 0x62;
            }
            if (temp_a2 == 0x12) {
                var_a1 = temp_a3 + 0x64;
            }
            if (temp_a2 == 0x19) {
                var_a1 = temp_a3 + 0x66;
            }
            if (temp_a2 == 0x23) {
                var_a1 = temp_a3 + 0x68;
            }
            if (temp_a2 == 0x2F) {
                var_a1 = temp_a3 + 0x6A;
            }
        }
        if (SelectWork.f6[arg0] < 3) {
            load_selface_set(RAM_FREE_WORK_START, var_a1);
            temp_s1_2 = *((arg0 * 3) + (dm01_tex_conv + SelectWork.f6[arg0]));
            temp_s0 = plTIM2GetPixelAddressFromImage(RAM_FREE_WORK_START);
            CommonTextureReloadA(temp_s1_2 + 0x890, temp_s0, plTIM2GetPaletteAddressFromImage(RAM_FREE_WORK_START));
        }
    }
}

extern s8 dm00_tex_conv[2];
static s32 mod_face_reload(s32 arg0) {
    PLW *temp_a2;
    s32 temp_s0;
    s32 temp_s1;
    s8 temp_v0;
    s32 var_a1;

    temp_a2 = &player_work[arg0];
    var_a1 = 6;
    if (temp_a2->unk_4B3[0x25] & (Sys->unk_03B[0xC9] | Sys->unk_03B[0xC8])) {
        temp_v0 = temp_a2->unk_518[0x14];
        if (temp_v0 < 6) {
            var_a1 = temp_v0;
        }
    }
    load_modface_set(RAM_FREE_WORK_START, var_a1);
    temp_s1 = dm00_tex_conv[arg0];
    temp_s0 = plTIM2GetPixelAddressFromImage(RAM_FREE_WORK_START);
    return CommonTextureReloadA(temp_s1 + 0x890, temp_s0, plTIM2GetPaletteAddressFromImage(RAM_FREE_WORK_START));
}

INCLUDE_ASM("asm/nonmatchings/load_140750", pit_face_reload);

extern s8 dm20_tex_conv[8];
static s32 end_face_reload(void) {
    s32 temp_s0;
    u32 temp_s0_2;

    temp_s0_2 = RAM_FREE_WORK_START;
    load_plface_set(temp_s0_2, M2C_FIELD(Sys, s8 *, 0x162), 0);
    temp_s0 = plTIM2GetPixelAddressFromImage(temp_s0_2);
    return CommonTextureReloadA(dm20_tex_conv[3] + 0x890, temp_s0, plTIM2GetPaletteAddressFromImage(temp_s0_2));
}
