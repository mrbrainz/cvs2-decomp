#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_demo_set10);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_demo_set11);

extern void (*ad_item10_jmp__76[])(void);
void ad_item10(void *item);
void ad_item10(void *item) {
    ad_item10_jmp__76[*(signed char *)((char *)item + 0x20)]();
}

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_00);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_01);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_02);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_03);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_04);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_05);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_06);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_07);
