#include "common.h"
#include "plw.h"
void nfReload_Init();

INCLUDE_ASM("asm/nonmatchings/nfreload", FcloseForce);

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadBin);

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadBinReq);

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadBusyCheck);

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadBusyCheckOnce);

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadReqKill);

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadTask);

INCLUDE_ASM("asm/nonmatchings/nfreload", nfInit_Texture);

void nfReload_Init(void) {

}

INCLUDE_ASM("asm/nonmatchings/nfreload", nfReload_Texture);

INCLUDE_ASM("asm/nonmatchings/nfreload", nfDisp_Sprite);

INCLUDE_ASM("asm/nonmatchings/nfreload", cpSetPaletteData);

INCLUDE_ASM("asm/nonmatchings/nfreload", cpChangePaletteFromMemory);

INCLUDE_ASM("asm/nonmatchings/nfreload", cpConvertPaletteNative);
