#include "common.h"
#include "plw.h"
#include "m2c.h"

typedef struct {
    s32 flags;
    s32 width;
    s32 height;
    s32 pitch;
    s32 ptr;
    s32 bytes;
    s32 rLen;
    s32 rPos;
    s32 rMask;
    s32 gLen;
    s32 gPos;
    s32 gMask;
    s32 bLen;
    s32 bPos;
    s32 bMask;
    s32 aLen;
    s32 aPos;
    s32 aMask;
} PLTEXCONTEXT;
typedef struct {
    s16 width;
    s16 height;
    s32 format;
    s32 ptr;
} THDHEAD;
typedef struct {
    s32 unk_00[2];
    s32 size;
    s32 unk_0C[3];
    s16 width;
    s16 height;
    s32 unk_1C[3];
    s32 sysMem;
    s32 unk_2C[5];
} FLTEXWORK;
extern FLTEXWORK flTexture[];
extern FLTEXWORK flPalette[];
s32 flPS2GetTextureHandle(void);
s32 flPS2GetPaletteHandle(void);
s32 flPS2GetSystemMemoryHandle(s32, s32);
s32 flPS2GetSystemBuffAdrs(s32);
s32 plMEMSetContextFromThd(PLTEXCONTEXT *ctx, THDHEAD *thd);
s32 plMEMSetPaletteContextFromThd(PLTEXCONTEXT *ctx, THDHEAD *thd);
s32 flCreateTextureFromMemory(THDHEAD *thd, s32 flag);
s32 flCreateTextureFromMemory(THDHEAD *thd, s32 flag) {
    PLTEXCONTEXT tex;
    PLTEXCONTEXT pal;
    s32 th;
    s32 ph;
    FLTEXWORK *work;
    FLTEXWORK *pwork;
    s32 dst;
    s32 src;
    s32 idx;
    s32 clut;

    ph = 0;
    th = flPS2GetTextureHandle();
    work = &flTexture[(u32)-1 + (th & 0xFFFF)];
    plMEMSetContextFromThd(&tex, thd);
    flPS2GetTextureInfoFromContext(&tex, th, flag);
    work->sysMem = flPS2GetSystemMemoryHandle(work->size, 2);
    switch (thd->format & 0xF0) {
    case 0:
        src = tex.ptr;
        dst = flPS2GetSystemBuffAdrs(work->sysMem);
        flMemcpy(dst, src, tex.pitch * tex.height);
        if ((thd->format & 0xF) == 4) {
            flPS2ConvertAlpha(dst, work->width, work->height);
        }
        break;
    case 0x10:
    case 0x20:
        idx = tex.ptr;
        dst = flPS2GetSystemBuffAdrs(work->sysMem);
        flMemcpy(dst, idx, tex.pitch * tex.height);
        ph = flPS2GetPaletteHandle();
        pwork = &flPalette[((ph & 0xFFFF0000) >> 16) - 1];
        plMEMSetPaletteContextFromThd(&pal, thd);
        flPS2GetPaletteInfoFromContext(&pal, ph, flag);
        pwork->sysMem = flPS2GetSystemMemoryHandle(pwork->size, 2);
        clut = pal.ptr;
        dst = flPS2GetSystemBuffAdrs(pwork->sysMem);
        PaletteConvertRECtoNATIVE(clut, dst, &pal);
        flPS2CreatePaletteHandle(ph, flag);
        break;
    }
    flPS2CreateTextureHandle(th, flag);
    return ph | th;
}

s32 plMEMSetContextFromThd(PLTEXCONTEXT *ctx, THDHEAD *thd) {
    ctx->flags = 0;
    ctx->width = thd->width;
    ctx->height = thd->height;
    ctx->ptr = thd->ptr;
    switch (thd->format & 0xF0) {
    case 0:
        switch (thd->format & 0xF) {
        case 2:
            ctx->bytes = 2;
            ctx->pitch = ctx->bytes * ctx->width;
            ctx->rLen = 5;
            ctx->rPos = 10;
            ctx->rMask = 0x1F;
            ctx->gLen = 5;
            ctx->gPos = 5;
            ctx->gMask = 0x1F;
            ctx->bLen = 5;
            ctx->bPos = 0;
            ctx->bMask = 0x1F;
            ctx->aLen = 1;
            ctx->aPos = 15;
            ctx->aMask = 1;
            ctx->rPos = 0;
            ctx->bPos = 10;
            break;
        case 3:
            ctx->bytes = 3;
            ctx->pitch = ctx->bytes * ctx->width;
            ctx->rLen = 8;
            ctx->rPos = 16;
            ctx->rMask = 0xFF;
            ctx->gLen = 8;
            ctx->gPos = 8;
            ctx->gMask = 0xFF;
            ctx->bLen = 8;
            ctx->bPos = 0;
            ctx->bMask = 0xFF;
            ctx->aLen = 0;
            ctx->aPos = 0;
            ctx->aMask = 0;
            ctx->rPos = 0;
            ctx->bPos = 16;
            break;
        case 4:
            ctx->bytes = 4;
            ctx->pitch = ctx->bytes * ctx->width;
            ctx->rLen = 8;
            ctx->rPos = 16;
            ctx->rMask = 0xFF;
            ctx->gLen = 8;
            ctx->gPos = 8;
            ctx->gMask = 0xFF;
            ctx->bLen = 8;
            ctx->bPos = 0;
            ctx->bMask = 0xFF;
            ctx->aLen = 8;
            ctx->aPos = 24;
            ctx->aMask = 0xFF;
            ctx->rPos = 0;
            ctx->bPos = 16;
            break;
        default:
            return 0;
        }
        break;
    case 0x10:
        ctx->flags |= 4;
        ctx->bytes = 0;
        ctx->pitch = ctx->width >> 1;
        ctx->rLen = 0;
        ctx->rPos = 0;
        ctx->rMask = 0;
        ctx->gLen = 0;
        ctx->gPos = 0;
        ctx->gMask = 0;
        ctx->bLen = 0;
        ctx->bPos = 0;
        ctx->bMask = 0;
        ctx->aLen = 0;
        ctx->aPos = 0;
        ctx->aMask = 0;
        break;
    case 0x20:
        ctx->flags |= 4;
        ctx->bytes = 1;
        ctx->pitch = ctx->bytes * ctx->width;
        ctx->rLen = 0;
        ctx->rPos = 0;
        ctx->rMask = 0;
        ctx->gLen = 0;
        ctx->gPos = 0;
        ctx->gMask = 0;
        ctx->bLen = 0;
        ctx->bPos = 0;
        ctx->bMask = 0;
        ctx->aLen = 0;
        ctx->aPos = 0;
        ctx->aMask = 0;
        break;
    default:
        return 0;
    }
    return 1;
}

s32 plMEMSetPaletteContextFromThd(PLTEXCONTEXT *ctx, THDHEAD *thd) {
    ctx->flags = 0;
    switch (thd->format & 0xF0) {
    case 0x10:
        ctx->width = 16;
        ctx->height = 1;
        ctx->ptr = thd->ptr + thd->width * thd->height / 2;
        break;
    case 0x20:
        ctx->width = 256;
        ctx->height = 1;
        ctx->ptr = thd->ptr + thd->width * thd->height;
        break;
    default:
        return 0;
    }
    switch (thd->format & 0xF) {
    case 2:
        ctx->bytes = 2;
        ctx->rLen = 5;
        ctx->rPos = 10;
        ctx->rMask = 0x1F;
        ctx->gLen = 5;
        ctx->gPos = 5;
        ctx->gMask = 0x1F;
        ctx->bLen = 5;
        ctx->bPos = 0;
        ctx->bMask = 0x1F;
        ctx->aLen = 1;
        ctx->aPos = 15;
        ctx->aMask = 1;
        ctx->rPos = 0;
        ctx->bPos = 10;
        break;
    case 3:
        ctx->bytes = 3;
        ctx->rLen = 8;
        ctx->rPos = 16;
        ctx->rMask = 0xFF;
        ctx->gLen = 8;
        ctx->gPos = 8;
        ctx->gMask = 0xFF;
        ctx->bLen = 8;
        ctx->bPos = 0;
        ctx->bMask = 0xFF;
        ctx->aLen = 0;
        ctx->aPos = 0;
        ctx->aMask = 0;
        ctx->rPos = 0;
        ctx->bPos = 16;
        break;
    case 4:
        ctx->bytes = 4;
        ctx->rLen = 8;
        ctx->rPos = 16;
        ctx->rMask = 0xFF;
        ctx->gLen = 8;
        ctx->gPos = 8;
        ctx->gMask = 0xFF;
        ctx->bLen = 8;
        ctx->bPos = 0;
        ctx->bMask = 0xFF;
        ctx->aLen = 8;
        ctx->aPos = 24;
        ctx->aMask = 0xFF;
        ctx->rPos = 0;
        ctx->bPos = 16;
        break;
    default:
        return 0;
    }
    ctx->pitch = ctx->bytes * ctx->width;
    return 1;
}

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
