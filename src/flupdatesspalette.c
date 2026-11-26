#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flUpdateSSPalette);

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2DmaAddCntTag);

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2DmaAddNextTag);

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2DmaAddRefTag);

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2DmaAddEndTag);

void *flPS2VIF1CodeAddMscalf(void *arg0, s32 arg1);
void *flPS2VIF1CodeAddMscalf(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0) = (s32) (arg1 | 0x15000000);
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    return (u8 *)arg0 + 0x10;
}

void *flPS2VIF1CodeAddMscnt(void *arg0);
void *flPS2VIF1CodeAddMscnt(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0x17000000;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    return (u8 *)arg0 + 0x10;
}

void *flPS2VIF1CodeAddUnpack(void *arg0, s32 arg1, s32 arg2);
void *flPS2VIF1CodeAddUnpack(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0x01000404;
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (arg2 | (arg1 << 0x10) | 0x6C000000);
    return (u8 *)arg0 + 0x10;
}

void *flPS2VIF1CodeAddUnpackr(void *arg0, s32 arg1, s32 arg2);
void *flPS2VIF1CodeAddUnpackr(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0x01000404;
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (arg2 | 0x8000 | (arg1 << 0x10) | 0x6C000000);
    return (u8 *)arg0 + 0x10;
}

void *flPS2VIF1CodeAddDirectHL(void *arg0, s32 arg1);
void *flPS2VIF1CodeAddDirectHL(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (arg1 | 0x51000000);
    return (u8 *)arg0 + 0x10;
}

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2GIFSetDma);

u32 flPS2VIF1CalcLoadImageSize(u32 arg0);
u32 flPS2VIF1CalcLoadImageSize(u32 arg0) {
    u32 count;

    count = arg0 / 0x70000;
    if ((arg0 % 0x70000) != 0) {
        count++;
    }
    return count << 7;
}

s32 flPS2VIF1CalcEndLoadImageSize(void);
s32 flPS2VIF1CalcEndLoadImageSize(void) {
    return 0x40;
}

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2VIF1MakeLoadImage);

void flPS2DmaAddEndTag(void *, s32, s32, s32);
void flPS2VIF1MakeEndLoadImage(u64 *arg0, s32 arg1);
void flPS2VIF1MakeEndLoadImage(u64 *arg0, s32 arg1) {
    flPS2DmaAddEndTag(arg0, 3, arg1, 0);
    flPS2VIF1CodeAddDirectHL((u8 *)arg0 + 0x10, 2);
    arg0[4] = 0x1000000000008001UL;
    arg0[5] = 0xE;
    arg0[6] = 0;
    arg0[7] = 0x3F;
}

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2StoreImage);

s32 AddDmacHandler(s32, M2C_UNK, M2C_UNK);
M2C_UNK EnableDmac(s32);
void flPS2DmaInitControl(void *arg0, s32 arg1, M2C_UNK arg2);
void flPS2DmaInitControl(void *arg0, s32 arg1, M2C_UNK arg2) {
    s32 var_s0;
    u8 *var_s1;

    M2C_FIELD(arg0, s32 *, 4) = arg1;
    var_s0 = 0;
    var_s1 = arg0;
    do {
        M2C_FIELD(var_s1, s32 *, 0xC) = flPS2GetSystemMemoryHandle(arg1 * 4, 1);
        M2C_FIELD(var_s1, s32 *, 0x14) = 0;
        var_s0 += 1;
        M2C_FIELD(var_s1, s32 *, 0x1C) = 0;
        M2C_FIELD(var_s1, s32 *, 0x24) = 0;
        var_s1 += 4;
    } while (var_s0 < 2);
    M2C_FIELD(arg0, s32 *, 8) = AddDmacHandler(M2C_FIELD(arg0, s32 *, 0), arg2, 0);
    EnableDmac(M2C_FIELD(arg0, s32 *, 0));
}

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2DmaAddQueue);

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2DmaInterrupt);
