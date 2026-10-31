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

INCLUDE_ASM("asm/nonmatchings/mflinit", flpad_ram_clear);

INCLUDE_ASM("asm/nonmatchings/mflinit", mlPADInitialize);

M2C_UNK flpad_ram_clear(M2C_UNK *, M2C_UNK);
extern u8 flpad_conf[];
extern u8 flpad_root[];
void flPADWorkClear();
void flPADWorkClear(void) {
    flpad_ram_clear((void *)flpad_root, 0x220);
    flpad_ram_clear((void *)flpad_conf, 0x220);
}

INCLUDE_ASM("asm/nonmatchings/mflinit", mlPADConfigSet);

INCLUDE_ASM("asm/nonmatchings/mflinit", mlPADGetALL);

INCLUDE_ASM("asm/nonmatchings/mflinit", flPADACRConf);
