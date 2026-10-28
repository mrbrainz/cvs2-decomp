#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_demo_set50);

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_demo_set51);

extern void (*ad_item50_jmp__64[])(void);
void ad_item50(void *item);
void ad_item50(void *item) {
    ad_item50_jmp__64[*(signed char *)((char *)item + 0x20)]();
}

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_item50_00);

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_item50_01);

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_item50_02);

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_item50_03);

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_item50_04);

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_item50_05);

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_item50_06);

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_item50_07);

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_item50_08);

INCLUDE_ASM("asm/nonmatchings/ad_3654C0", ad_item50_09);
