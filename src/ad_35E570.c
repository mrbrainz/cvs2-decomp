#include "common.h"
#include "plw.h"

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_demo_set20);

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_demo_set21);

extern void (*ad_item20_jmp__64[])(void);
void ad_item20(void *item);
void ad_item20(void *item) {
    ad_item20_jmp__64[*(signed char *)((char *)item + 0x20)]();
}

void ad_item20_00(PLW *arg0);
void ad_item20_00(PLW *arg0) {
    switch (arg0->unk_004) {
    case 0:
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        arg0->unk_030 = 0.0f;
        arg0->unk_034 = 0.0f;
        arg0->unk_038 = -3500.0f;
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

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_item20_01);

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_item20_02);

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_item20_03);

INCLUDE_ASM("asm/nonmatchings/ad_35E570", ad_item20_04);
