#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flUpdateSSPalette);

typedef unsigned __int128 u128;
void *flPS2DmaAddCntTag(void *tag, s32 qwc, s32 irq, s32 spr);
void *flPS2DmaAddCntTag(void *tag, s32 qwc, s32 irq, s32 spr);
void *flPS2DmaAddCntTag(void *tag, s32 qwc, s32 irq, s32 spr) {
    *(u128 *)tag = 0;
    ((u32 *)tag)[0] = qwc + 0x10000000;
    if (irq == 1) {
        ((u32 *)tag)[0] |= 0x80000000;
    }
    return (u8 *)tag + 0x10;
}

void *flPS2DmaAddNextTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4);
void *flPS2DmaAddNextTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4);
void *flPS2DmaAddNextTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4) {
    u32 phys;
    u32 spr;

    phys = adr & 0x0FFFFFFF;
    spr = 0;
    if ((adr & 0x70000000) == 0x70000000) {
        spr = 0x80000000;
    }
    *(u128 *)tag = 0;
    ((u32 *)tag)[0] = qwc + 0x20000000;
    ((u32 *)tag)[1] = phys | spr;
    if (irq == 1) {
        ((u32 *)tag)[0] |= 0x80000000;
    }
    return (u8 *)tag + 0x10;
}

void *flPS2DmaAddRefTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4);
void *flPS2DmaAddRefTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4);
void *flPS2DmaAddRefTag(void *tag, s32 qwc, u32 adr, s32 irq, s32 arg4) {
    u32 phys;
    u32 spr;

    phys = adr & 0x0FFFFFFF;
    spr = 0;
    if ((adr & 0x70000000) == 0x70000000) {
        spr = 0x80000000;
    }
    *(u128 *)tag = 0;
    ((u32 *)tag)[0] = qwc + 0x30000000;
    ((u32 *)tag)[1] = phys | spr;
    if (irq == 1) {
        ((u32 *)tag)[0] |= 0x80000000;
    }
    return (u8 *)tag + 0x10;
}

void *flPS2DmaAddEndTag(void *tag, s32 qwc, s32 irq, s32 spr);
void *flPS2DmaAddEndTag(void *tag, s32 qwc, s32 irq, s32 spr);
void *flPS2DmaAddEndTag(void *tag, s32 qwc, s32 irq, s32 spr) {
    *(u128 *)tag = 0;
    ((u32 *)tag)[0] = qwc + 0x70000000;
    if (irq == 1) {
        ((u32 *)tag)[0] |= 0x80000000;
    }
    return (u8 *)tag + 0x10;
}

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

void *flPS2DmaAddEndTag(void *tag, s32 qwc, s32 irq, s32 spr);
void flPS2VIF1MakeEndLoadImage(u64 *arg0, s32 arg1);
void flPS2VIF1MakeEndLoadImage(u64 *arg0, s32 arg1) {
    flPS2DmaAddEndTag(arg0, 3, arg1, 0);
    flPS2VIF1CodeAddDirectHL((u8 *)arg0 + 0x10, 2);
    arg0[4] = 0x1000000000008001UL;
    arg0[5] = 0xE;
    arg0[6] = 0;
    arg0[7] = 0x3F;
}

void flPS2DmaWait(void);
void FlushCache(s32);
s32 sceGsSyncPath(s32, u16);
s32 sceGsSetDefStoreImage(void *, s16, s16, s16, s16, s16, s16, s16);
s32 sceGsExecStoreImage(void *, void *);
void flPS2StoreImage(void *buf, s32 size, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h);
void flPS2StoreImage(void *buf, s32 size, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h);
void flPS2StoreImage(void *buf, s32 size, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h) {
    u64 image[14];

    flPS2DmaWait();
    sceGsSyncPath(0, 0);
    sceGsSetDefStoreImage(image, sbp, sbw, spsm, x, y, w, h);
    FlushCache(0);
    sceGsExecStoreImage(image, buf);
    sceGsSyncPath(0, 0);
}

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

typedef struct FLPS2VIF1CONTROL {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04[2];
    /* 0x0C */ s32 unk_0C[2];
    /* 0x14 */ s32 unk_14[2];
    /* 0x1C */ s32 unk_1C[2];
    /* 0x24 */ s32 unk_24[2];
    /* 0x2C */ u32 unk_2C;
} FLPS2VIF1CONTROL;
extern s32 flPs2State[];
u32 *flPS2GetSystemBuffAdrs(s32);
s32 flPS2DmaAddQueue(u32 tag, FLPS2VIF1CONTROL *ctrl);
s32 flPS2DmaAddQueue(u32 tag, FLPS2VIF1CONTROL *ctrl);
s32 flPS2DmaAddQueue(u32 tag, FLPS2VIF1CONTROL *ctrl) {
    s32 ret;
    s32 bank;
    u32 *buf;

    ret = -1;
    DIntr();
    bank = flPs2State[246];
    if ((u32)ctrl->unk_14[bank] <= ctrl->unk_04[0] - 1) {
        ret = 0;
        buf = flPS2GetSystemBuffAdrs(ctrl->unk_0C[bank]);
        ctrl->unk_14[bank]++;
        buf[ctrl->unk_1C[bank]++] = tag;
        if (ctrl->unk_1C[bank] == ctrl->unk_04[0]) {
            ctrl->unk_1C[bank] = 0;
        }
    }
    EIntr();
    return ret;
}

INCLUDE_ASM("asm/nonmatchings/flupdatesspalette", flPS2DmaInterrupt);
