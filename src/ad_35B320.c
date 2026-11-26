#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_demo_set10);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_demo_set11);

extern void (*ad_item10_jmp__76[])(void);
void ad_item10(void *item);
void ad_item10(void *item) {
    ad_item10_jmp__76[*(signed char *)((char *)item + 0x20)]();
}

void ad_item10_00(PLW *arg0);
void ad_item10_00(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        arg0->unk_030 = 0.0f;
        arg0->unk_034 = 0.0f;
        arg0->unk_038 = -6000.0f;
        arg0->disp_flags |= 1;
        arg0->unk_048 = 10.0f;
        arg0->unk_04C = 10.0f;
        arg0->unk_050 = 10.0f;
        arg0->disp_flags |= 0x10;
        arg0->unk_030 *= 10.0f;
        arg0->unk_034 *= 10.0f;
        arg0->unk_038 *= 10.0f;
        break;
    case 1:
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_01);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_02);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_03);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_04);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_05);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_06);

INCLUDE_ASM("asm/nonmatchings/ad_35B320", ad_item10_07);
