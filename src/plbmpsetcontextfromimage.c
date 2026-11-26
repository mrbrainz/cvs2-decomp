#include "common.h"
#include "plw.h"

typedef struct {
    s32 unk00;
    s32 width;
    s32 height;
    s32 rowBytes;
    s32 unk10;
    s32 components;
    s32 rBits;
    s32 rShift;
    s32 rMask;
    s32 gBits;
    s32 gShift;
    s32 gMask;
    s32 bBits;
    s32 bShift;
    s32 bMask;
    s32 aBits;
    s32 aShift;
    s32 aMask;
} PL_BMP_CTX;
extern char anon_50[];
extern char anon_51[];
void plReport(const char *, ...);
s32 plBMPSetContextFromImage(PL_BMP_CTX *ctx, u16 *img);
s32 plBMPSetContextFromImage(PL_BMP_CTX *ctx, u16 *img) {
    if (img[0] != 0x4D42) {
        plReport(anon_50);
        return 0;
    }
    ctx->width = img[9] | (img[10] << 16);
    ctx->height = img[11] | (img[12] << 16);
    if (img[14] != 0x18) {
        plReport(anon_51);
        return 0;
    }
    ctx->components = 3;
    ctx->rowBytes = ctx->width * 3;
    ctx->rBits = 8;
    ctx->rShift = 0x10;
    ctx->rMask = 0xFF;
    ctx->gBits = 8;
    ctx->gShift = 8;
    ctx->gMask = 0xFF;
    ctx->bBits = 8;
    ctx->bShift = 0;
    ctx->bMask = 0xFF;
    ctx->aBits = 0;
    ctx->aShift = 0;
    ctx->aMask = 0;
    ctx->unk00 = 0;
    return 1;
}
