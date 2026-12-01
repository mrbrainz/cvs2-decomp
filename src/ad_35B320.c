#include "common.h"
#include "plw.h"

void ad_item10();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set10;
extern AdItemData_ad_demo_set10 ad_item10_data[];

void ad_demo_set10(void);
void ad_demo_set10(void) {
    s32 var_s0;
    AdItemData_ad_demo_set10 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item10_data;
    do {
        temp_v0 = (void *)Pull_work(0, 0, 1);
        if (temp_v0 == 0) {
            while (1) {}
        }
        temp_v0->move = (void (*)(PLW *)) ad_item10;
        var_s0 += 1;
        temp_v0->unk_022 = var_s1->u0;
        temp_v0->unk_088 = temp_v0->unk_022;
        temp_v0->unk_02C = model_work + 0x40;
        temp_v0->unk_020 = var_s1->u1;
        temp_v0->unk_021 = var_s1->u2;
        temp_v0->unk_023 = var_s1->u3;
        temp_v0->unk_001 = var_s1->u4;
        temp_v0->vel_x = var_s1->u5;
        temp_v0->vel_y = var_s1->u6;
        temp_v0->acc_x = var_s1->u7;
        var_s1++;
    } while (var_s0 < 0x96);
}

void ad_item10();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set11;
extern AdItemData_ad_demo_set11 ad_item11_data[];

void ad_demo_set11(void);
void ad_demo_set11(void) {
    s32 var_s0;
    AdItemData_ad_demo_set11 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item11_data;
    do {
        temp_v0 = (void *)Pull_work(0, 1, 1);
        if (temp_v0 == 0) {
            while (1) {}
        }
        temp_v0->move = (void (*)(PLW *)) ad_item10;
        var_s0 += 1;
        temp_v0->unk_022 = var_s1->u0;
        temp_v0->unk_088 = temp_v0->unk_022;
        temp_v0->unk_02C = model_work + 0x40;
        temp_v0->unk_020 = var_s1->u1;
        temp_v0->unk_021 = var_s1->u2;
        temp_v0->unk_023 = var_s1->u3;
        temp_v0->unk_001 = var_s1->u4;
        temp_v0->vel_x = var_s1->u5;
        temp_v0->vel_y = var_s1->u6;
        temp_v0->acc_x = var_s1->u7;
        var_s1++;
    } while (var_s0 < 0x23);
}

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
