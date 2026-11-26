#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_demo_set30);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_demo_set31);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_demo_set32);

extern void (*ad_item30_jmp__77[])(void);
void ad_item30(void *item);
void ad_item30(void *item) {
    ad_item30_jmp__77[*(signed char *)((char *)item + 0x20)]();
}

void ad_item30_00(PLW *arg0);
void ad_item30_00(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        arg0->unk_030 = 0.0f;
        arg0->unk_034 = -1.0f;
        arg0->unk_038 = -1700.0f;
        arg0->unk_030 *= 10.0f;
        arg0->unk_034 *= 10.0f;
        arg0->unk_038 *= 10.0f;
        arg0->unk_048 = 10.0f;
        arg0->unk_04C = 10.0f;
        arg0->unk_050 = 10.0f;
        arg0->disp_flags |= 0x11;
        break;
    case 1:
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_item30_01);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_item30_02);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_item30_03);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_item30_04);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_item30_05);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_item30_06);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_item30_07);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_item30_08);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_item30_09);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_item30_0a);

INCLUDE_ASM("asm/nonmatchings/ad_35F780", ad_item30_0b);
