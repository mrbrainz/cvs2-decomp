#include "common.h"
#include "plw.h"

void ad_item00();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set00;
extern AdItemData_ad_demo_set00 ad_item00_data[];

void ad_demo_set00(void);
void ad_demo_set00(void) {
    s32 var_s0;
    AdItemData_ad_demo_set00 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item00_data;
    do {
        temp_v0 = (void *)Pull_work(0, 0, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item00;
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

void ad_item00();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set01;
extern AdItemData_ad_demo_set01 ad_item01_data[];

void ad_demo_set01(void);
void ad_demo_set01(void) {
    s32 var_s0;
    AdItemData_ad_demo_set01 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item01_data;
    do {
        temp_v0 = (void *)Pull_work(0, 4, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item00;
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
    } while (var_s0 < 0x2B);
}

void ad_item00();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set02;
extern AdItemData_ad_demo_set02 ad_item02_data[];

void ad_demo_set02(void);
void ad_demo_set02(void) {
    s32 var_s0;
    AdItemData_ad_demo_set02 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item02_data;
    do {
        temp_v0 = (void *)Pull_work(0, 3, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item00;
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
    } while (var_s0 < 0x1B);
}

void ad_item00();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set03;
extern AdItemData_ad_demo_set03 ad_item03_data[];

void ad_demo_set03(void);
void ad_demo_set03(void) {
    s32 var_s0;
    AdItemData_ad_demo_set03 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item03_data;
    do {
        temp_v0 = (void *)Pull_work(0, 1, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item00;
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
    } while (var_s0 < 0x1B);
}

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
