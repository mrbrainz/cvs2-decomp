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

s32 check_ascii();
s32 check_ascii(s32 arg0) {
    s32 temp_v1;
    s32 var_v0;

    temp_v1 = arg0 & 0xFF;
    if (temp_v1 < 0x60) {
        var_v0 = temp_v1 + 0x7FFF + 0x520;
        return var_v0 & 0xFFFF;
    }
    if (temp_v1 < 0x80) {
        var_v0 = temp_v1 + 0x7FFF + 0x521;
        return var_v0 & 0xFFFF;
    }
    if (temp_v1 == 0xA5) {
        return 0x85A3;
    }
    var_v0 = temp_v1 + 0x7FFF + 0x4FF;
    return var_v0 & 0xFFFF;
}

void nfSetColor();
void nfSetColor(PLW *wk) {
    M2C_FIELD(np, PLW **, 0x14C4) = wk;
}

void nfSetSize(f32 arg0);
void nfSetSize(f32 arg0) {
    M2C_FIELD(np, f32 *, 0x14B8) = (f32) (arg0 * M2C_FIELD(np, f32 *, 0x14CC));
    M2C_FIELD(np, f32 *, 0x14BC) = (f32) (arg0 * M2C_FIELD(np, f32 *, 0x14CC));
}

void nfSetScale(f32 arg0, f32 arg1);
void nfSetScale(f32 arg0, f32 arg1) {
    M2C_FIELD(np, f32 *, 0x14B8) = (f32) (arg0 * M2C_FIELD(np, f32 *, 0x14CC));
    M2C_FIELD(np, f32 *, 0x14BC) = (f32) (arg1 * M2C_FIELD(np, f32 *, 0x14CC));
}

void nfSetTrnsl(f32 arg0);
void nfSetTrnsl(f32 arg0) {
    M2C_FIELD(np, f32 *, 0x14C0) = arg0;
}

void nfDisp(PLW *wk) {
    nfDisp_Sprite(np, wk);
}

INCLUDE_ASM("asm/nonmatchings/check_19A440", han2zen);
