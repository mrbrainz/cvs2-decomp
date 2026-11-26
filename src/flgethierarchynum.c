#include "common.h"
#include "plw.h"
#include "m2c.h"

s32 flGetHierarchyNum(s32 arg0);
s32 flGetHierarchyNum(s32 arg0) {
    s32 temp_v0;

    temp_v0 = flPS2GetSystemBuffAdrs(arg0);
    if (temp_v0 != 0) {
        return (s32) M2C_FIELD(temp_v0, s16 *, 2);
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/flgethierarchynum", flpsAddQueue);

INCLUDE_ASM("asm/nonmatchings/flgethierarchynum", flps0600);

INCLUDE_ASM("asm/nonmatchings/flgethierarchynum", flps0D00);

INCLUDE_ASM("asm/nonmatchings/flgethierarchynum", flps0F00);
