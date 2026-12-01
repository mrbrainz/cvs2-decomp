#include "common.h"
#include "plw.h"

void ad_item50();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set50;
extern AdItemData_ad_demo_set50 ad_item50_data[];

void ad_demo_set50(void);
void ad_demo_set50(void) {
    s32 var_s0;
    AdItemData_ad_demo_set50 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item50_data;
    do {
        temp_v0 = (void *)Pull_work(0, 0, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item50;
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
    } while (var_s0 < 3);
}

void ad_item50();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set51;
extern AdItemData_ad_demo_set51 ad_item51_data[];

void ad_demo_set51(void);
void ad_demo_set51(void) {
    s32 var_s0;
    AdItemData_ad_demo_set51 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item51_data;
    do {
        temp_v0 = (void *)Pull_work(0, 1, 0);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item50;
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
    } while (var_s0 < 0x10);
}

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
