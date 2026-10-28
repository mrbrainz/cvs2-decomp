#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/ad_3591B0", ad_demo_set00);

INCLUDE_ASM("asm/nonmatchings/ad_3591B0", ad_demo_set01);

INCLUDE_ASM("asm/nonmatchings/ad_3591B0", ad_demo_set02);

INCLUDE_ASM("asm/nonmatchings/ad_3591B0", ad_demo_set03);

extern void (*ad_item00_jmp__90[])(void);
void ad_item00(void *item);
void ad_item00(void *item) {
    ad_item00_jmp__90[*(signed char *)((char *)item + 0x20)]();
}

INCLUDE_ASM("asm/nonmatchings/ad_3591B0", ad_item00_00);

INCLUDE_ASM("asm/nonmatchings/ad_3591B0", ad_item00_01);

INCLUDE_ASM("asm/nonmatchings/ad_3591B0", ad_item00_02);

INCLUDE_ASM("asm/nonmatchings/ad_3591B0", ad_item00_03);

INCLUDE_ASM("asm/nonmatchings/ad_3591B0", ad_item00_04);

INCLUDE_ASM("asm/nonmatchings/ad_3591B0", ad_item00_05);

INCLUDE_ASM("asm/nonmatchings/ad_3591B0", ad_item00_06);
