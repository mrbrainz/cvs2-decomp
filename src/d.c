#include "common.h"
#include "plw.h"
s32 _dpfge();
s32 dpcmp();
s32 _dpflt();

INCLUDE_ASM("asm/nonmatchings/d", _d_ulltod);

INCLUDE_ASM("asm/nonmatchings/d", _d_utod);

s32 _dpflt(void) {
    return dpcmp() < 0;
}

s32 _dpfle();
s32 _dpfle(void) {
    return dpcmp() <= 0;
}

s32 _dpfge(void) {
    return dpcmp() >= 0;
}
