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

typedef struct {
    u32 time;
    f32 alpha;
} AdFadeKey;
extern AdFadeKey *ad_item00_d000_fade[];
extern u32 ck_sec;
void ad_item00_00(PLW *arg0);
void ad_item00_00(PLW *arg0) {
    AdFadeKey *fade;

    switch (arg0->unk_004) {
    case 0:
        arg0->scale_x = ad_item00_d000_fade[(u8)arg0->unk_021][0].alpha;
        arg0->scale_y = arg0->scale_x;
        arg0->scale_z = arg0->scale_x;
        arg0->disp_flags |= 0x400;
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        if ((u8)arg0->unk_021 == 1) {
            arg0->disp_flags |= 4;
            arg0->unk_080_bits = 0xC1F00000;
        } else if ((u8)arg0->unk_021 == 2) {
            arg0->unk_030_bits = 0;
            arg0->unk_034_bits = 0x4019999A;
            arg0->unk_038_bits = 0x43BE0000;
            arg0->disp_flags |= 1;
            arg0->unk_030 *= 10.0f;
            arg0->unk_034 *= 10.0f;
            arg0->unk_038 *= 10.0f;
        }
        arg0->unk_048_bits = 0x41200000;
        arg0->unk_04C_bits = 0x41200000;
        arg0->unk_050_bits = 0x41200000;
        arg0->disp_flags |= 0x10;
        break;
    case 1:
        switch (arg0->unk_005) {
        case 0:
            if (ck_sec >= ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step].time) {
                arg0->step += 1;
                if (ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                    arg0->unk_005 += 1;
                }
            }
            arg0->scale_x = ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step - 1].alpha + ((f32)(u32)(ck_sec - ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step].alpha - ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step - 1].alpha) / (f32)(u32)(ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step].time - ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->scale_y = arg0->scale_x;
            arg0->scale_z = arg0->scale_x;
            if (arg0->disp_flags & 4) {
                arg0->unk_080 = (0.000003f * (f32)ck_sec) - 30.0f;
                if (arg0->unk_080 >= 0.0f) {
                    arg0->unk_080 = 0.0f;
                    arg0->disp_flags &= ~4;
                }
            }
            break;
        }
        break;
    }
}

typedef struct {
    f32 x, y, z;
} AdVec3;
extern AdVec3 ad_item00_pos[];
extern AdVec3 ad_item00_rot[];
extern AdFadeKey *ad_time_tbl[];
extern u32 ck_sec;
void ad_item00_01(PLW *arg0);
void ad_item00_01(PLW *arg0) {
    AdFadeKey *fade;
    s8 state;

    state = arg0->unk_004;
    switch (state) {
    case 0:
        if (ck_sec >= ad_time_tbl[(u8)arg0->unk_021][0].time) {
            arg0->unk_004 = state + 1;
            arg0->disp_flags |= 0x11;
            *(AdVec3 *)&arg0->unk_030 = ad_item00_pos[(u8)arg0->unk_021];
            arg0->timer = ad_time_tbl[(u8)arg0->unk_021][1].time;
            arg0->unk_048_bits = 0x3F800000;
            arg0->unk_04C = ad_time_tbl[(u8)arg0->unk_021][0].alpha;
            arg0->unk_050_bits = 0x3F800000;
            if (arg0->unk_023 != 0) {
                *(AdVec3 *)&arg0->unk_07C = ad_item00_rot[arg0->unk_023];
                arg0->disp_flags |= 0xE;
            }
            arg0->step = 1;
            arg0->unk_002 = 1;
            arg0->unk_048 *= 10.0f;
            arg0->unk_04C *= 10.0f;
            arg0->unk_050 *= 10.0f;
            arg0->unk_030 *= 10.0f;
            arg0->unk_034 *= 10.0f;
            arg0->unk_038 *= 10.0f;
        }
        break;
    case 1:
        if (ck_sec >= ad_time_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_time_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->unk_002 = 0;
                Push_work((void *)arg0);
                return;
            }
        }
        arg0->unk_04C = ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].alpha + ((f32)(u32)(ck_sec - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time_tbl[(u8)arg0->unk_021][arg0->step].alpha - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].alpha) / (f32)(u32)(ad_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->unk_04C *= 10.0f;
        break;
    }
}

typedef struct {
    u32 time;
    f32 a;
    f32 b;
} AdTimeKey2;
extern AdVec3 *ad_item00_pos_tbl[];
void ad_item00_02(PLW *arg0);
void ad_item00_02(PLW *arg0) {
    s8 state;

    state = arg0->unk_004;
    switch (state) {
    case 0:
        if (ck_sec >= ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][0].time) {
            arg0->unk_004 = state + 1;
            arg0->disp_flags |= 0x11;
            *(AdVec3 *)&arg0->unk_030 = ad_item00_pos[(u8)arg0->unk_021];
            arg0->timer = ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][1].time;
            arg0->unk_048 = ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][0].a;
            arg0->unk_04C = ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][0].b;
            arg0->unk_050_bits = 0x3F800000;
            if (arg0->unk_023 != 0) {
                *(AdVec3 *)&arg0->unk_07C = ad_item00_rot[arg0->unk_023];
                arg0->disp_flags |= 0xE;
            }
            if (arg0->vel_x != 0) {
                *(AdVec3 *)&arg0->unk_030 = ad_item00_pos_tbl[arg0->vel_x][arg0->step];
            }
            arg0->step = 1;
            arg0->unk_002 = 1;
            arg0->unk_048 *= 10.0f;
            arg0->unk_04C *= 10.0f;
            arg0->unk_050 *= 10.0f;
            arg0->unk_030 *= 10.0f;
            arg0->unk_034 *= 10.0f;
            arg0->unk_038 *= 10.0f;
        }
        break;
    case 1:
        if (ck_sec >= ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->unk_002 = 0;
                Push_work((void *)arg0);
                return;
            }
        }
        if (arg0->vel_x != 0) {
            arg0->unk_030 = ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].x + ((f32)(u32)(ck_sec - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item00_pos_tbl[arg0->vel_x][arg0->step].x - ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].x) / (f32)(u32)(((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->unk_034 = ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].y + ((f32)(u32)(ck_sec - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item00_pos_tbl[arg0->vel_x][arg0->step].y - ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].y) / (f32)(u32)(((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->unk_038 = ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].z + ((f32)(u32)(ck_sec - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item00_pos_tbl[arg0->vel_x][arg0->step].z - ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].z) / (f32)(u32)(((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->unk_030 *= 10.0f;
            arg0->unk_034 *= 10.0f;
            arg0->unk_038 *= 10.0f;
        }
        arg0->unk_048 = ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].a + ((f32)(u32)(ck_sec - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) * ((((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step].a - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].a) / (f32)(u32)(((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->unk_04C = ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].b + ((f32)(u32)(ck_sec - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) * ((((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step].b - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].b) / (f32)(u32)(((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdTimeKey2 * *)&ad_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->unk_048 *= 10.0f;
        arg0->unk_04C *= 10.0f;
        break;
    }
}

void ad_item00_03(PLW *arg0);
void ad_item00_03(PLW *arg0) {
    AdVec3 *pos;
    s8 state;

    state = arg0->unk_004;
    switch (state) {
    case 0:
        if (ck_sec >= ((u32 **)&ad_time_tbl)[(u8)arg0->unk_021][0]) {
            arg0->unk_004 = state + 1;
            pos = &ad_item00_pos[(u8)arg0->unk_021];
            *(AdVec3 *)&arg0->unk_030 = *pos;
            arg0->timer = ((u32 **)&ad_time_tbl)[(u8)arg0->unk_021][2];
            arg0->alpha_bits = 0;
            arg0->unk_070 = 1.0f / (f32)(u32)(arg0->timer - ck_sec);
            arg0->disp_flags |= 0x21;
            arg0->step = 1;
            arg0->unk_002 = 1;
        }
        break;
    case 1:
        switch (arg0->unk_005) {
        case 0:
            if (ck_sec >= ((u32 **)&ad_time_tbl)[(u8)arg0->unk_021][2]) {
                arg0->alpha_bits = 0x3F800000;
                arg0->disp_flags &= ~0x20;
                arg0->unk_005 += 1;
            } else {
                arg0->alpha += arg0->unk_070;
            }
            break;
        }
        break;
    }
}

extern AdVec3 *ad_item00_pos_tbl[];
extern u32 *sub_time_tbl[];
void ad_item00_04(PLW *arg0);
void ad_item00_04(PLW *arg0) {
    s8 state;
    s8 substate;

    state = arg0->unk_004;
    switch (state) {
    case 0:
        if (ck_sec >= ad_time_tbl[(u8)arg0->unk_021][0].time) {
            arg0->unk_004 = state + 1;
            *(AdVec3 *)&arg0->unk_030 = ad_item00_pos_tbl[arg0->vel_x][0];
            arg0->timer = ad_time_tbl[(u8)arg0->unk_021][1].time;
            arg0->timer2 = sub_time_tbl[arg0->vel_y][0];
            arg0->unk_048_bits = 0x3F800000;
            arg0->unk_04C = ad_time_tbl[(u8)arg0->unk_021][0].alpha;
            arg0->unk_050_bits = 0x3F800000;
            arg0->alpha_bits = 0;
            arg0->disp_flags |= 0x31;
            arg0->step = 1;
            arg0->unk_002 = 1;
        }
        break;
    case 1:
        switch (arg0->unk_005) {
        case 0:
            if (ck_sec >= ad_time_tbl[(u8)arg0->unk_021][arg0->step].time) {
                arg0->step += 1;
                if (ad_time_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                    arg0->unk_002 = 0;
                    Push_work((void *)arg0);
                    return;
                }
            }
            if (arg0->vel_x != 0) {
                arg0->unk_030 = ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].x + ((f32)(u32)(ck_sec - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item00_pos_tbl[arg0->vel_x][arg0->step].x - ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].x) / (f32)(u32)(ad_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
                arg0->unk_034 = ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].y + ((f32)(u32)(ck_sec - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item00_pos_tbl[arg0->vel_x][arg0->step].y - ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].y) / (f32)(u32)(ad_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
                arg0->unk_038 = ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].z + ((f32)(u32)(ck_sec - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item00_pos_tbl[arg0->vel_x][arg0->step].z - ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].z) / (f32)(u32)(ad_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            }
            arg0->unk_04C = ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].alpha + ((f32)(u32)(ck_sec - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time_tbl[(u8)arg0->unk_021][arg0->step].alpha - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].alpha) / (f32)(u32)(ad_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            break;
        }
        substate = arg0->unk_006;
        switch (substate) {
        case 0:
            if (ck_sec >= sub_time_tbl[arg0->vel_y][0]) {
                arg0->unk_006 = substate + 1;
                arg0->unk_070 = 1.0f / (f32)(u32)(sub_time_tbl[arg0->vel_y][2] - ck_sec);
            }
            break;
        case 1:
            if (ck_sec >= sub_time_tbl[arg0->vel_y][2]) {
                arg0->alpha_bits = 0x3F800000;
                arg0->disp_flags &= ~0x20;
                arg0->unk_006 += 1;
            } else {
                arg0->alpha += arg0->unk_070;
            }
            break;
        }
        break;
    }
}

void ad_item00_05(PLW *arg0);
void ad_item00_05(PLW *arg0) {
    s8 state;
    s8 substate;

    state = arg0->unk_004;
    switch (state) {
    case 0:
        if (ck_sec >= ad_time_tbl[(u8)arg0->unk_021][0].time) {
            arg0->unk_004 = state + 1;
            *(AdVec3 *)&arg0->unk_030 = ad_item00_pos_tbl[arg0->vel_x][0];
            arg0->timer = ad_time_tbl[(u8)arg0->unk_021][1].time;
            arg0->timer2 = sub_time_tbl[arg0->vel_y][0];
            arg0->unk_048_bits = 0x3F800000;
            arg0->unk_04C = ad_time_tbl[(u8)arg0->unk_021][0].alpha;
            arg0->unk_050 = arg0->unk_04C;
            arg0->alpha_bits = 0;
            arg0->disp_flags |= 0x31;
            arg0->step = 1;
            arg0->unk_002 = 1;
        }
        break;
    case 1:
        switch (arg0->unk_005) {
        case 0:
            if (ck_sec >= ad_time_tbl[(u8)arg0->unk_021][arg0->step].time) {
                arg0->step += 1;
                if (ad_time_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                    arg0->unk_002 = 0;
                    Push_work((void *)arg0);
                    return;
                }
            }
            if (arg0->vel_x != 0) {
                arg0->unk_030 = ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].x + ((f32)(u32)(ck_sec - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item00_pos_tbl[arg0->vel_x][arg0->step].x - ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].x) / (f32)(u32)(ad_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
                arg0->unk_034 = ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].y + ((f32)(u32)(ck_sec - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item00_pos_tbl[arg0->vel_x][arg0->step].y - ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].y) / (f32)(u32)(ad_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
                arg0->unk_038 = ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].z + ((f32)(u32)(ck_sec - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item00_pos_tbl[arg0->vel_x][arg0->step].z - ad_item00_pos_tbl[arg0->vel_x][arg0->step - 1].z) / (f32)(u32)(ad_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            }
            arg0->unk_04C = ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].alpha + ((f32)(u32)(ck_sec - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time_tbl[(u8)arg0->unk_021][arg0->step].alpha - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].alpha) / (f32)(u32)(ad_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->unk_050 = arg0->unk_04C;
            break;
        }
        substate = arg0->unk_006;
        switch (substate) {
        case 0:
            if (ck_sec >= sub_time_tbl[arg0->vel_y][0]) {
                arg0->unk_006 = substate + 1;
                arg0->unk_070 = 1.0f / (f32)(u32)(sub_time_tbl[arg0->vel_y][2] - ck_sec);
            }
            break;
        case 1:
            if (ck_sec >= sub_time_tbl[arg0->vel_y][2]) {
                arg0->alpha_bits = 0x3F800000;
                arg0->disp_flags &= ~0x20;
                arg0->unk_006 += 1;
            } else {
                arg0->alpha += arg0->unk_070;
            }
            break;
        }
        break;
    }
}

void ad_item00_06(PLW *arg0);
void ad_item00_06(PLW *arg0) {
    AdFadeKey *fade;
    f32 prev_alpha;
    u32 prev_time;

    switch (arg0->unk_004) {
    case 0:
        arg0->alpha = ad_item00_d000_fade[(u8)arg0->unk_021][0].alpha;
        arg0->disp_flags |= 0x20;
        arg0->unk_004 += 1;
        arg0->unk_002 = 1;
        if ((u8)arg0->unk_021 == 1) {
            arg0->disp_flags |= 4;
            arg0->unk_080_bits = 0xC1F00000;
        } else if ((u8)arg0->unk_021 == 2) {
            arg0->unk_030_bits = 0;
            arg0->unk_034_bits = 0x4019999A;
            arg0->unk_038_bits = 0x43BE0000;
            arg0->disp_flags |= 1;
            if (arg0->unk_003 == 0) {
                arg0->unk_030 *= 10.0f;
                arg0->unk_034 *= 10.0f;
                arg0->unk_038 *= 10.0f;
            }
        }
        if (arg0->unk_003 == 0) {
            arg0->unk_048_bits = 0x41200000;
            arg0->unk_04C_bits = 0x41200000;
            arg0->unk_050_bits = 0x41200000;
            arg0->disp_flags |= 0x10;
        }
        break;
    case 1:
        switch (arg0->unk_005) {
        case 0:
            if (ck_sec >= ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step].time) {
                arg0->step += 1;
                if (ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                    arg0->unk_005 += 1;
                }
            }
            arg0->alpha = ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step - 1].alpha + ((f32)(u32)(ck_sec - ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step].alpha - ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step - 1].alpha) / (f32)(u32)(ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step].time - ad_item00_d000_fade[(u8)arg0->unk_021][arg0->step - 1].time)));
            if (arg0->disp_flags & 4) {
                arg0->unk_080 += 0.045941807f;
                if (arg0->unk_080 >= 0.0f) {
                    arg0->unk_080 = 0.0f;
                    arg0->disp_flags &= ~4;
                }
            }
            break;
        }
        break;
    }
}
