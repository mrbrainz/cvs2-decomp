#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_demo_set20);

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_demo_set21);

extern void (*ad_item20_jmp__64[])(void);
void ad_item20(void *item);
void ad_item20(void *item) {
    ad_item20_jmp__64[*(signed char *)((char *)item + 0x20)]();
}

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_item20_00);

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_item20_01);

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_item20_02);

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_item20_03);

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_item20_04);
