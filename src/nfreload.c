#include "common.h"
#include "plw.h"
extern s8 load_w[];
s8 LoadBusyCheck();
void nfReload_Init();

INCLUDE_ASM("asm/nonmatchings/nfreload", FcloseForce);

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadBin);

INCLUDE_ASM("asm/nonmatchings/nfreload", LoadBinReq);

s8 LoadBusyCheck(void) {
    return load_w[5];
}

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
