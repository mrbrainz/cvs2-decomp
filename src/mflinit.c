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
M2C_UNK plmemCompact(M2C_UNK *);
extern u8 sysmemmgr[];
void mflCompact();

extern u8 sysmemblock[];
void plmemInit(s32, s32, s32, s32, M2C_UNK, M2C_UNK, s32);
void mflInit(s32 arg0, M2C_UNK arg1, M2C_UNK arg2);
void mflInit(s32 arg0, M2C_UNK arg1, M2C_UNK arg2) {
    plmemInit((s32) sysmemmgr, (s32) (void *)sysmemblock, 0x3000, arg0, arg1, arg2, 1);
}

M2C_UNK plmemRegister(M2C_UNK *, s32);
void mflRegister();
void mflRegister(s32 arg0) {
    plmemRegister((void *)sysmemmgr, arg0);
}

M2C_UNK plmemTemporaryUse(M2C_UNK *, s32);
void mflTemporaryUse();
void mflTemporaryUse(s32 arg0) {
    plmemTemporaryUse((void *)sysmemmgr, arg0);
}

M2C_UNK plmemRetrieve(M2C_UNK *, s32);
void mflRetrieve();
void mflRetrieve(s32 arg0) {
    plmemRetrieve((void *)sysmemmgr, arg0);
}

M2C_UNK plmemRelease(M2C_UNK *, s32);
void mflRelease();
void mflRelease(s32 arg0) {
    plmemRelease((void *)sysmemmgr, arg0);
}

void mflCompact(void) {
    plmemCompact((void *)sysmemmgr);
}

void flpad_ram_clear(s32 *arg0, s32 arg1);
void flpad_ram_clear(s32 *arg0, s32 arg1) {
    s32 i;
    s32 rest;
    u8 *b;

    rest = arg1 & 3;
    for (i = 0; i < arg1 / 4; i++) {
        *arg0++ = 0;
    }
    if (rest != 0) {
        b = (u8 *)arg0;
        for (i = 0; i < rest; i++) {
            *b++ = 0;
        }
    }
}

void flPADWorkClear();
extern u8 flpad_root[];
extern u8 flpad_conf[];
void mlPADConfigSet(s16 *arg0, s32 arg1);
s32 tarPADInit();
extern struct { u8 *root; u8 *conf; } flpad_adr;
extern u8 fltpad_config_basic[];
s32 mlPADInitialize(void);
s32 mlPADInitialize(void) {
    s32 temp_s0;
    s32 var_s1;

    temp_s0 = tarPADInit();
    flPADWorkClear();
    flpad_adr.root = flpad_root;
    flpad_adr.conf = flpad_conf;
    var_s1 = 0;
    do {
        mlPADConfigSet((void *)fltpad_config_basic, var_s1);
        var_s1 += 1;
    } while (var_s1 < 4);
    return temp_s0;
}

void flpad_ram_clear(s32 *arg0, s32 arg1);
extern u8 flpad_conf[];
extern u8 flpad_root[];
void flPADWorkClear(void) {
    flpad_ram_clear((void *)flpad_root, 0x220);
    flpad_ram_clear((void *)flpad_conf, 0x220);
}

M2C_UNK mlPADConfigSetACRtoXX(s32, s16, s16, s16);
extern u8 flpad_config[];
void mlPADConfigSet(s16 *arg0, s32 arg1) {
    struct pad_pair {
        s16 a;
        s16 b;
    };
    s32 n;
    struct pad_pair *src;
    struct pad_pair *dst;
    s32 off;
    off = arg1 * 0x2C;
    src = (struct pad_pair *)arg0;
    dst = (struct pad_pair *)(flpad_config + off);
    n = 0xB;
    do {
        n -= 1;
        *dst = *src;
        src++;
        dst++;
    } while (n > 0);
    mlPADConfigSetACRtoXX(arg1, *(s16 *)((s32)&flpad_config[0x24] + off), *(s16 *)((s32)&flpad_config[0x26] + off), *(s16 *)((s32)&flpad_config[0x28] + off));
}

void tarPADRead(void);
void flupdate_pad_button_data(s32, s32);
void flupdate_pad_on_cnt(s32);
M2C_UNK flPADACRConf();
extern u8 NumOfValidPads;
extern u8 tarpad_root[];
void mlPADGetALL(void);
void mlPADGetALL(void) {
    struct V3 { f32 x, y, z; };
    struct B16 { s8 b[16]; };
    s16 i;
    u8 *src;
    s32 off;
    tarPADRead();
    src = tarpad_root;
    NumOfValidPads = 0;
    for (i = 0, off = 0; i < 4; i++, src += 0x34, off += 0x88) {
        u8 *d;
        *(u8 *)(flpad_adr.root + off) = src[0];
        *(u8 *)(flpad_adr.root + off + 1) = src[1];
        *(u16 *)(flpad_adr.root + off + 2) = *(u16 *)(src + 2);
        *(f32 *)(flpad_adr.root + off + 4) = *(f32 *)(src + 4);
        d = flpad_adr.root + off;
        if (*(u16 *)(d + 2) != 0 && *(u16 *)(d + 2) != 0x8000) {
            NumOfValidPads += 1;
        }
        *(struct V3 *)(d + 0x2C) = *(struct V3 *)(src + 0x1C);
        d = flpad_adr.root + off;
        *(struct V3 *)(d + 0x38) = *(struct V3 *)(src + 0x28);
        *(struct B16 *)(flpad_adr.root + off + 0x1C) = *(struct B16 *)(src + 0xC);
        flupdate_pad_button_data((s32)(flpad_adr.root + off), *(s32 *)(src + 8));
        flupdate_pad_on_cnt((s32)(flpad_adr.root + off));
        d = flpad_adr.root + off;
        *(s32 *)(d + 0x44) = *(s32 *)(d + 0x10);
    }
    flPADACRConf();
}

INCLUDE_ASM("asm/nonmatchings/mflinit", flPADACRConf);
