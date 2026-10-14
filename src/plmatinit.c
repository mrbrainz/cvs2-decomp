#include "common.h"

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatInit);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatRotX33);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatRotY33);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatRotZ33);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatRotXYZ33);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatMul);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plmatInvert);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plvecRotX);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plvecRotY);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plvecRotZ);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plPICSetContextFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plPICGetPixelAddressFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plTIM2SetContextFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plTIM2SetPaletteContextFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plTIM2GetPixelAddressFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", plTIM2GetPaletteAddressFromImage);

INCLUDE_ASM("asm/nonmatchings/plmatinit", CheckTIM2FileHeader);

INCLUDE_ASM("asm/nonmatchings/plmatinit", InputTim2AlignRegulation);

INCLUDE_ASM("asm/nonmatchings/plmatinit", GetTim2PictureHead);

INCLUDE_ASM("asm/nonmatchings/plmatinit", GetTim2PictureData);

INCLUDE_ASM("asm/nonmatchings/plmatinit", GetTim2ClutData);
