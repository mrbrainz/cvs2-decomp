#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/ad_363460", ad_demo_set40);

INCLUDE_ASM("asm/nonmatchings/ad_363460", ad_demo_set41);

extern void (*ad_item40_jmp__64[])(void);
void ad_item40(void *item);
void ad_item40(void *item) {
    ad_item40_jmp__64[*(signed char *)((char *)item + 0x20)]();
}

INCLUDE_ASM("asm/nonmatchings/ad_363460", ad_item40_00);

INCLUDE_ASM("asm/nonmatchings/ad_363460", ad_item40_01);

INCLUDE_ASM("asm/nonmatchings/ad_363460", ad_item40_02);

INCLUDE_ASM("asm/nonmatchings/ad_363460", ad_item40_03);

INCLUDE_ASM("asm/nonmatchings/ad_363460", ad_item40_04);

INCLUDE_ASM("asm/nonmatchings/ad_363460", ad_item40_05);

INCLUDE_ASM("asm/nonmatchings/ad_363460", ad_item40_06);

INCLUDE_ASM("asm/nonmatchings/ad_363460", ad_item40_07);
