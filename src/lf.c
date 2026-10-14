#include "common.h"

INCLUDE_ASM("asm/nonmatchings/lf", _lf_bind);

INCLUDE_ASM("asm/nonmatchings/lf", _lf_version);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadFileReset);

INCLUDE_ASM("asm/nonmatchings/lf", _sceSifLoadModuleBuffer);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifStopModule);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifUnloadModule);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifSearchModuleByName);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifSearchModuleByAddress);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadModuleBuffer);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadStartModuleBuffer);

INCLUDE_ASM("asm/nonmatchings/lf", _sceSifLoadModule);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadModule);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadStartModule);

INCLUDE_ASM("asm/nonmatchings/lf", _sceSifLoadElfPart);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadElfPart);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifLoadElf);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifGetIopAddr);

INCLUDE_ASM("asm/nonmatchings/lf", sceSifSetIopAddr);
