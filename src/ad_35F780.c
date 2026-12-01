#include "common.h"
#include "plw.h"

void ad_item30();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set30;
extern AdItemData_ad_demo_set30 ad_item30_data[];

void ad_demo_set30(void);
void ad_demo_set30(void) {
    s32 var_s0;
    AdItemData_ad_demo_set30 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item30_data;
    do {
        temp_v0 = (void *)Pull_work(0, 0, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item30;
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
    } while (var_s0 < 0x12);
}

void ad_item30();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set31;
extern AdItemData_ad_demo_set31 ad_item31_data[];

void ad_demo_set31(void);
void ad_demo_set31(void) {
    s32 var_s0;
    AdItemData_ad_demo_set31 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item31_data;
    do {
        temp_v0 = (void *)Pull_work(0, 1, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item30;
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

void ad_item30();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set32;
extern AdItemData_ad_demo_set32 ad_item32_data[];

void ad_demo_set32(void);
void ad_demo_set32(void) {
    s32 var_s0;
    AdItemData_ad_demo_set32 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item32_data;
    do {
        temp_v0 = (void *)Pull_work(0, 3, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item30;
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
    } while (var_s0 < 2);
}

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
