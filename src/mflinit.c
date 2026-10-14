#include "common.h"
#include "plw.h"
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

INCLUDE_ASM("asm/nonmatchings/mflinit", mflInit);

INCLUDE_ASM("asm/nonmatchings/mflinit", mflRegister);

INCLUDE_ASM("asm/nonmatchings/mflinit", mflTemporaryUse);

INCLUDE_ASM("asm/nonmatchings/mflinit", mflRetrieve);

INCLUDE_ASM("asm/nonmatchings/mflinit", mflRelease);

void mflCompact(void) {
    plmemCompact((void *)sysmemmgr);
}

INCLUDE_ASM("asm/nonmatchings/mflinit", flpad_ram_clear);

INCLUDE_ASM("asm/nonmatchings/mflinit", mlPADInitialize);

INCLUDE_ASM("asm/nonmatchings/mflinit", flPADWorkClear);

INCLUDE_ASM("asm/nonmatchings/mflinit", mlPADConfigSet);

INCLUDE_ASM("asm/nonmatchings/mflinit", mlPADGetALL);

INCLUDE_ASM("asm/nonmatchings/mflinit", flPADACRConf);
