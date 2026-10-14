#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 nfDisp_Sprite(s32, PLW *);
extern s32 np;
void nfDisp();

INCLUDE_ASM("asm/nonmatchings/check_19A440", nfStartUp);

INCLUDE_ASM("asm/nonmatchings/check_19A440", nfLoad);

INCLUDE_ASM("asm/nonmatchings/check_19A440", nfInit);

INCLUDE_ASM("asm/nonmatchings/check_19A440", SJisToJisindex);

INCLUDE_ASM("asm/nonmatchings/check_19A440", Sjis2Jis);

INCLUDE_ASM("asm/nonmatchings/check_19A440", ExpandFont);

INCLUDE_ASM("asm/nonmatchings/check_19A440", nfReload);

INCLUDE_ASM("asm/nonmatchings/check_19A440", nfCheck);

INCLUDE_ASM("asm/nonmatchings/check_19A440", nfSearch);

INCLUDE_ASM("asm/nonmatchings/check_19A440", check_code);

INCLUDE_ASM("asm/nonmatchings/check_19A440", check_ascii);

void nfSetColor();
void nfSetColor(PLW *wk) {
    M2C_FIELD(np, PLW **, 0x14C4) = wk;
}

INCLUDE_ASM("asm/nonmatchings/check_19A440", nfSetSize);

INCLUDE_ASM("asm/nonmatchings/check_19A440", nfSetScale);

INCLUDE_ASM("asm/nonmatchings/check_19A440", nfSetTrnsl);

void nfDisp(PLW *wk) {
    nfDisp_Sprite(np, wk);
}

INCLUDE_ASM("asm/nonmatchings/check_19A440", han2zen);
