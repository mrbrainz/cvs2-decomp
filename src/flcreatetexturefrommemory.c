#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/flcreatetexturefrommemory", flCreateTextureFromMemory);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturefrommemory", plMEMSetContextFromThd);

INCLUDE_ASM("asm/nonmatchings/flcreatetexturefrommemory", plMEMSetPaletteContextFromThd);

void Palette_Init(void);
void Texture_Init(void);
extern s32 RAM_KEEP_WORK_START;
extern s32 RAM_FREE_WORK_START;
extern s32 RAM_NEC_FONT_START;
extern s32 RAM_COM_EFCT_START;
M2C_UNK AR_texture_work_start();
M2C_UNK Adx_init();
s32 flAllocMemory(M2C_UNK);
M2C_UNK mlPADFixedAnalogSelectSwitch(M2C_UNK);
M2C_UNK sdInitN();
extern M2C_UNK acr_frame;
extern u8 load_w[];
void CS_System_Init(void);
void CS_System_Init(void) {
    flGetFrame(&acr_frame);
    RAM_KEEP_WORK_START = flAllocMemory(0x80000);
    RAM_FREE_WORK_START = flAllocMemory(0x800000);
    RAM_NEC_FONT_START = flAllocMemory(0xF0000);
    RAM_COM_EFCT_START = flAllocMemory(0x10000);
    flSetRenderState(0x67, 1);
    AR_texture_work_start();
    AR_material_work_start();
    AR_model_work_start();
    AR_camera_init();
    AR_light_init();
    mlPADFixedAnalogSelectSwitch(1);
    System_Init();
    memset((s32) (void *)load_w, 0, 0x10);
    CS_ConfDefault();
    CS_TrainInit();
    Sys->unk_000[0x2F] = 1;
    Sys->unk_000[0x27] = 6;
    Sys->unk_031[0] = 1;
    CS_ConfigSet(1);
    Vib_init();
    Palette_Init();
    Texture_Init();
    Adx_init();
    sdInitN();
    Vms_init();
    CS_Network_init();
    nwInit_WorkReset();
}

extern u8 ColorRam[];
void Palette_Init(void) {
    s32 var_a1;
    u8 *var_a2;

    AR_free_palette_all();
    var_a2 = ColorRam;
    var_a1 = 0;
    do {
        M2C_FIELD(var_a2, s32 *, 0) = var_a1;
        M2C_FIELD(var_a2, s32 *, 4) = 0x10;
        M2C_FIELD(var_a2, s8 *, 8) = 0;
        var_a1 += 1;
        M2C_FIELD(var_a2, s8 *, 9) = 0;
        M2C_FIELD(var_a2, s8 *, 0xA) = 0;
        var_a2 += 0x30;
    } while (var_a1 < 0x10);
}

extern s8 FontON;
void Texture_Init(void) {
    flMeltTransTerminate();
    AR_free_material_all();
    AR_free_model_all();
    AR_free_texture_all();
    flCompact();
    FontON = 0;
    if (Sys->unk_030 == 0x60) {
        load_set(9);
        load_set(0x15);
    }
}

void begin_render(void);
void end_render(void);
extern s32 OverIntFlag;
void CS_System_Init(void);
s32 flInitialize(M2C_UNK, M2C_UNK);
M2C_UNK sdSoundServerN();
extern s32 FukaFlag;
extern s32 RenderEndFlag;
void main(void);
void main(void) {
    do {

    } while (flInitialize(0x280, 0x1E0) == 0);
    flSetRenderState(0x14, 0);
    CS_System_Init();
    CS_InitLoad();
loop_3:
    VBlankInIrq();
    SysTransReset();
    FukaFlag = 0;
    RenderEndFlag = 0;
    OverIntFlag = 0;
    Main_Loop();
    sdSoundServerN();
    begin_render();
    GameTrans();
    FukaFlag = 1;
    flClear(0, 0);
    SysTrans();
    Reload_set();
    end_render();
    LoadTask();
    flFlip(0);
    goto loop_3;
}

M2C_UNK flBeginRender();
void begin_render(void) {
    flBeginRender();
    flSetRenderState(0x5D, 0x32);
    flSetRenderState(0x61, 0);
}

M2C_UNK flEndRender();
void end_render(void) {
    flSetRenderState(0x5D, 1);
    flEndRender();
}
