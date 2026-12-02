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
        temp_v0->model_id = temp_v0->unk_022;
        temp_v0->model = model_work + 0x40;
        temp_v0->unk_020 = var_s1->u1;
        temp_v0->unk_021 = var_s1->u2;
        temp_v0->unk_023 = var_s1->u3;
        temp_v0->char_id = var_s1->u4;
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
        temp_v0->model_id = temp_v0->unk_022;
        temp_v0->model = model_work + 0x40;
        temp_v0->unk_020 = var_s1->u1;
        temp_v0->unk_021 = var_s1->u2;
        temp_v0->unk_023 = var_s1->u3;
        temp_v0->char_id = var_s1->u4;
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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AdItemPos;
typedef struct {
    s32 time;
    AdItemPos pos;
} AdItem50Start;
extern AdItem50Start ad_item50_start_tbl[];
void ad_item50_00(PLW *arg0);
void ad_item50_00(PLW *arg0);
void ad_item50_00(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_start_tbl[(u8)arg0->unk_021].time) {
            *(AdItemPos *)&arg0->pos3d_x = ad_item50_start_tbl[(u8)arg0->unk_021].pos;
            arg0->disp_flags |= 1;
            if (arg0->model_id == 0) {
                arg0->rot_y = 36.0f;
                arg0->disp_flags |= 4;
            }
            if ((u8)arg0->unk_021 == 2 && Sys->unk_000[0x2F] != 0) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
            arg0->scale_x_bits = 0x41200000;
            arg0->scale_y_bits = 0x41200000;
            arg0->scale_z_bits = 0x41200000;
            arg0->disp_flags |= 0x10;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        if (arg0->model_id == 0) {
            arg0->rot_y -= 0.6f;
            if (arg0->rot_y <= 360.0f) {
                arg0->rot_y += 360.0f;
            }
        }
        break;
    }
}

typedef struct {
    s32 time;
    f32 sx;
    f32 sy;
    f32 sz;
} AdItem50Data16;
typedef struct {
    s32 time;
    f32 alpha;
} AdItem50Data8;
extern void *ad_item50_data_tbl[];
#define T16 (((AdItem50Data16 **)ad_item50_data_tbl)[(u8)arg0->unk_021])
#define T8 (((AdItem50Data8 **)ad_item50_data_tbl)[(u8)arg0->unk_021])
void ad_item50_01(PLW *arg0);
void ad_item50_01(PLW *arg0);
void ad_item50_01(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if ((u8)arg0->unk_021 == 0) {
            arg0->color_r = T16[0].sx;
            arg0->color_g = T16[0].sy;
            arg0->color_b = T16[0].sz;
            arg0->disp_flags |= 0x400;
            *(s32 *)&arg0->unk_0BC[0x44] = 0;
            *(s32 *)&arg0->unk_0BC[0x48] = 0;
            arg0->pos3d_x = 0.0f;
            arg0->pos3d_y_bits = 0xC25C0000;
            arg0->pos3d_z = 0.0f;
            arg0->disp_flags |= 0x4001;
        } else {
            arg0->alpha = T8[0].alpha;
            arg0->pos3d_x = 0.0f;
            arg0->pos3d_y_bits = 0x3F800000;
            arg0->pos3d_z = 0.0f;
            arg0->disp_flags |= 0x21;
        }
        arg0->scale_x_bits = 0x41200000;
        arg0->scale_y_bits = 0x41200000;
        arg0->scale_z_bits = 0x41200000;
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        arg0->disp_flags |= 0x10;
        arg0->rot_y_bits = 0x42100000;
        arg0->disp_flags |= 4;
        arg0->timer = 0;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        break;
    case 1:
        if ((u8)arg0->unk_021 == 0) {
            if (++arg0->timer >= T16[arg0->step].time) {
                arg0->step += 1;
                if (T16[arg0->step].time == -1) {
                    arg0->timer = 1;
                    arg0->step = 1;
                }
            }
            arg0->color_r = T16[arg0->step - 1].sx +
                (f32)(arg0->timer - T16[arg0->step - 1].time) *
                ((T16[arg0->step].sx - T16[arg0->step - 1].sx) /
                 (f32)(T16[arg0->step].time - T16[arg0->step - 1].time));
            arg0->color_g = T16[arg0->step - 1].sy +
                (f32)(arg0->timer - T16[arg0->step - 1].time) *
                ((T16[arg0->step].sy - T16[arg0->step - 1].sy) /
                 (f32)(T16[arg0->step].time - T16[arg0->step - 1].time));
            arg0->color_b = T16[arg0->step - 1].sz +
                (f32)(arg0->timer - T16[arg0->step - 1].time) *
                ((T16[arg0->step].sz - T16[arg0->step - 1].sz) /
                 (f32)(T16[arg0->step].time - T16[arg0->step - 1].time));
            *(f32 *)&arg0->unk_0BC[0x44] += 0.001953125f;
            if (*(f32 *)&arg0->unk_0BC[0x44] >= 1.0f) {
                *(f32 *)&arg0->unk_0BC[0x44] -= 1.0f;
            }
        } else {
            if (++arg0->timer >= T8[arg0->step].time) {
                arg0->step += 1;
                if (T8[arg0->step].time == -1) {
                    arg0->timer = 1;
                    arg0->step = 1;
                }
            }
            arg0->alpha = T8[arg0->step - 1].alpha +
                (f32)(arg0->timer - T8[arg0->step - 1].time) *
                ((T8[arg0->step].alpha - T8[arg0->step - 1].alpha) /
                 (f32)(T8[arg0->step].time - T8[arg0->step - 1].time));
        }
        arg0->rot_y -= 0.6f;
        if (arg0->rot_y <= 360.0f) {
            arg0->rot_y += 360.0f;
        }
        break;
    }
}

typedef struct {
    s32 time;
    f32 scale;
    AdItemPos pos;
} AdItem50Data0_ad_item50_02;
extern AdItem50Data0_ad_item50_02 *ad_item50_data0_tbl[];
void ad_item50_02(PLW *arg0);
void ad_item50_02(PLW *arg0);
void ad_item50_02(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_data0_tbl[(u8)arg0->unk_021][0].time) {
            arg0->alpha = ad_item50_data0_tbl[(u8)arg0->unk_021][0].scale;
            *(AdItemPos *)&arg0->pos3d_x = ad_item50_data0_tbl[(u8)arg0->unk_021][0].pos;
            arg0->disp_flags |= 0x21;
            arg0->scale_x = 10.0f;
            arg0->scale_y = 10.0f;
            arg0->scale_z = 10.0f;
            arg0->disp_flags |= 0x10;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step].time == -1) {
                arg0->disp_on = 0;
                Push_work(arg0);
                break;
            }
        }
        arg0->alpha = ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].scale +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step].scale - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].scale) /
             (f32)(ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->pos3d_x = ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step].pos.x - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x) /
             (f32)(ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->pos3d_y = ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step].pos.y - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y) /
             (f32)(ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->pos3d_z = ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step].pos.z - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z) /
             (f32)(ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data0_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}

typedef struct {
    s32 time;
    f32 alpha;
    f32 scale;
    f32 x;
    f32 y;
    f32 z;
} AdItem50Data4;
extern AdItem50Data4 *ad_item50_data4_tbl[];
void ad_item50_03(PLW *arg0);
void ad_item50_03(PLW *arg0);
void ad_item50_03(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_data4_tbl[(u8)arg0->unk_021][0].time) {
            arg0->alpha = ad_item50_data4_tbl[(u8)arg0->unk_021][0].alpha;
            arg0->color_r = ad_item50_data4_tbl[(u8)arg0->unk_021][0].scale;
            arg0->color_g = arg0->color_r;
            arg0->color_b = arg0->color_r;
            arg0->disp_flags |= 0x421;
            arg0->scale_x_bits = 0x41200000;
            arg0->scale_y_bits = 0x41200000;
            arg0->scale_z_bits = 0x41200000;
            arg0->disp_flags |= 0x10;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].time == -1) {
                arg0->disp_on = 0;
                Push_work(arg0);
                break;
            }
        }
        arg0->alpha = ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].alpha +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].alpha - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].alpha) /
             (f32)(ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->color_r = ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].scale +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].scale - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].scale) /
             (f32)(ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->color_g = arg0->color_r;
        arg0->color_b = arg0->color_r;
        arg0->pos3d_x = ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].x +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].x - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].x) /
             (f32)(ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->pos3d_y = ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].y +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].y - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].y) /
             (f32)(ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->pos3d_z = ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].z +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].z - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].z) /
             (f32)(ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data4_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}

typedef struct {
    s32 time;
    f32 alpha;
    f32 rx;
    f32 ry;
    f32 rz;
    AdItemPos pos;
} AdItem50Data3;
extern AdItem50Data3 *ad_item50_data3_tbl[];
void ad_item50_04(PLW *arg0);
void ad_item50_04(PLW *arg0);
void ad_item50_04(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_data3_tbl[(u8)arg0->unk_021][0].time) {
            if (arg0->acc_x != 0 && *(s8 *)((u8 *)Sys + 0x2F) != 0) {
                arg0->model_id = 7;
                arg0->model = model_work + 0x40;
                *(u8 *)&arg0->unk_021 += 6;
            }
            arg0->alpha = ad_item50_data3_tbl[(u8)arg0->unk_021][0].alpha;
            *(AdItemPos *)&arg0->pos3d_x = ad_item50_data3_tbl[(u8)arg0->unk_021][0].pos;
            arg0->scale_x = ad_item50_data3_tbl[(u8)arg0->unk_021][0].rx;
            arg0->scale_y = ad_item50_data3_tbl[(u8)arg0->unk_021][0].ry;
            arg0->scale_z = ad_item50_data3_tbl[(u8)arg0->unk_021][0].rz;
            arg0->disp_flags |= 0x31;
            arg0->scale_x *= 10.0f;
            arg0->scale_y *= 10.0f;
            arg0->scale_z *= 10.0f;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].time == -1) {
                arg0->disp_on = 0;
                Push_work(arg0);
                break;
            }
        }
        arg0->alpha = ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].alpha +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].alpha - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].alpha) /
             (f32)(ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->scale_x = ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].rx +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].rx - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].rx) /
             (f32)(ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->scale_y = ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].ry +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].ry - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].ry) /
             (f32)(ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->scale_z = ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].rz +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].rz - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].rz) /
             (f32)(ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->pos3d_x = ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].pos.x - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x) /
             (f32)(ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->pos3d_y = ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].pos.y - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y) /
             (f32)(ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->pos3d_z = ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
            ((ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].pos.z - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z) /
             (f32)(ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item50_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        arg0->scale_x *= 10.0f;
        arg0->scale_y *= 10.0f;
        arg0->scale_z *= 10.0f;
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}

typedef struct {
    s32 time;
    f32 alpha;
} AdItem50Alpha;
extern AdItem50Alpha ad_item50_d021_00[];
extern AdItem50Alpha ad_item50_d021_00[];
void ad_item50_05(PLW *arg0);
void ad_item50_05(PLW *arg0);
void ad_item50_05(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->alpha = ad_item50_d021_00[0].alpha;
        arg0->pos3d_x_bits = 0;
        arg0->pos3d_y_bits = 0;
        arg0->pos3d_z_bits = 0xC38BA000;
        arg0->disp_flags |= 1;
        arg0->disp_flags |= 0x20;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->pos3d_z *= 10.0f;
        arg0->scale_x_bits = 0x41200000;
        arg0->scale_y_bits = 0x41200000;
        arg0->scale_z_bits = 0x41200000;
        arg0->disp_flags |= 0x10;
        break;
    case 1:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_d021_00[arg0->step].time) {
            arg0->step += 1;
            if (ad_item50_d021_00[arg0->step].time == -1) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        /* ad_item50_d021_00[arg0->step - 1] resolves to ad_item50_d010_00 + 0x58 in the target TU */
        arg0->alpha = ad_item50_d021_00[arg0->step - 1].alpha +
            ((f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_d021_00[arg0->step - 1].time) *
             ((ad_item50_d021_00[arg0->step].alpha - ad_item50_d021_00[arg0->step - 1].alpha) /
              (f32)(ad_item50_d021_00[arg0->step].time - ad_item50_d021_00[arg0->step - 1].time)));
        break;
    }
}

typedef struct {
    s32 time;
    f32 x;
    f32 y;
    f32 z;
} AdItem50D010;
#define ad_item50_d010_00_06 ((AdItem50D010 *)ad_item50_d010_00)
extern AdItem50D010 ad_item50_d010_00[];
void ad_item50_06(PLW *arg0);
void ad_item50_06(PLW *arg0);
void ad_item50_06(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_d010_00[0].time) {
            arg0->pos3d_x = 0.0f;
            arg0->pos3d_y = 0.0f;
            arg0->pos3d_z = -170.0f;
            arg0->scale_x = ad_item50_d010_00[0].x;
            arg0->scale_y = ad_item50_d010_00[0].y;
            arg0->scale_z = ad_item50_d010_00[0].z;
            arg0->rot_x = -90.0f;
            arg0->disp_flags |= 0x13;
            arg0->scale_x *= 10.0f;
            arg0->scale_y *= 10.0f;
            arg0->scale_z *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_d010_00[arg0->step].time) {
            arg0->step += 1;
            if (ad_item50_d010_00[arg0->step].time == -1) {
                arg0->disp_on = 0;
                Push_work(arg0);
                break;
            }
        }
        arg0->scale_x = ad_item50_d010_00[arg0->step - 1].x +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_d010_00[arg0->step - 1].time) *
            ((ad_item50_d010_00[arg0->step].x - ad_item50_d010_00[arg0->step - 1].x) /
             (f32)(ad_item50_d010_00[arg0->step].time - ad_item50_d010_00[arg0->step - 1].time));
        arg0->scale_y = ad_item50_d010_00[arg0->step - 1].y +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_d010_00[arg0->step - 1].time) *
            ((ad_item50_d010_00[arg0->step].y - ad_item50_d010_00[arg0->step - 1].y) /
             (f32)(ad_item50_d010_00[arg0->step].time - ad_item50_d010_00[arg0->step - 1].time));
        arg0->scale_z = ad_item50_d010_00[arg0->step - 1].z +
            (f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_d010_00[arg0->step - 1].time) *
            ((ad_item50_d010_00[arg0->step].z - ad_item50_d010_00[arg0->step - 1].z) /
             (f32)(ad_item50_d010_00[arg0->step].time - ad_item50_d010_00[arg0->step - 1].time));
        arg0->scale_x *= 10.0f;
        arg0->scale_y *= 10.0f;
        arg0->scale_z *= 10.0f;
        break;
    }
}

void ad_item50_07(PLW *arg0);
void ad_item50_07(PLW *arg0);
void ad_item50_07(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_start_tbl[(u8)arg0->unk_021].time) {
            *(AdItemPos *)&arg0->pos3d_x = ad_item50_start_tbl[(u8)arg0->unk_021].pos;
            arg0->disp_flags |= 1;
            if (arg0->model_id == 4 && Sys->unk_000[0x2F] != 0) {
                arg0->model_id = 3;
                arg0->model = model_work + 0x40;
            }
            arg0->blend_src = 4;
            arg0->blend_dst = 1;
            arg0->color_r_bits = 0x3F666666;
            arg0->color_g_bits = 0x3F666666;
            arg0->color_b_bits = 0x3F666666;
            arg0->disp_flags |= 0x440;
            arg0->timer = 0x3C;
            arg0->scale_x_bits = 0x41200000;
            arg0->scale_y_bits = 0x41200000;
            arg0->scale_z_bits = 0x41200000;
            arg0->disp_flags |= 0x10;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        switch (arg0->routine_1) {
        case 0:
            if (--arg0->timer <= 0) {
                arg0->timer = 0x3C;
                arg0->routine_1 += 1;
                arg0->color_r_bits = 0;
            } else {
                arg0->color_r -= 1.0f / 60.0f;
            }
            break;
        case 1:
            if (--arg0->timer <= 0) {
                arg0->timer = 0x3C;
                arg0->routine_1 = 0;
                arg0->color_r_bits = 0x3F7D70A4;
            } else {
                arg0->color_r += 1.0f / 60.0f;
            }
            break;
        }
        arg0->color_g = arg0->color_b = arg0->color_r;
        break;
    }
}

void ad_item50_08(PLW *arg0);
void ad_item50_08(PLW *arg0);
void ad_item50_08(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_start_tbl[(u8)arg0->unk_021].time) {
            *(AdItemPos *)&arg0->pos3d_x = ad_item50_start_tbl[(u8)arg0->unk_021].pos;
            arg0->disp_flags |= 1;
            arg0->blend_src = 4;
            arg0->blend_dst = 1;
            arg0->color_b_bits = arg0->color_g_bits = arg0->color_r_bits = 0x3F666666;
            arg0->disp_flags |= 0x440;
            arg0->unk_054_bits = 0x40400000;
            arg0->scale_x = 10.0f * arg0->unk_054;
            arg0->scale_y = 10.0f * arg0->unk_054;
            arg0->scale_z = 10.0f * arg0->unk_054;
            arg0->disp_flags |= 0x10;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
            arg0->timer = 8;
        }
        break;
    case 1:
        switch (arg0->routine_1) {
        case 0:
            if (--arg0->timer <= 0) {
                arg0->unk_054_bits = 0x3F4CCCCD;
                arg0->timer = 8;
                arg0->routine_1 += 1;
                return;
            }
            arg0->unk_054 -= 0.1375f;
            return;
        case 1:
            if (--arg0->timer <= 0) {
                arg0->routine_1 += 1;
                arg0->unk_054_bits = 0x3F800000;
            } else {
                arg0->unk_054 += 0.025f;
            }
            arg0->scale_x = 10.0f * arg0->unk_054;
            arg0->scale_y = 10.0f * arg0->unk_054;
            arg0->scale_z = 10.0f * arg0->unk_054;
            break;
        }
        break;
    }
}

typedef struct {
    s32 time;
    s32 unk_04;
    AdItemPos pos;
} AdItem50Data0;
#define ad_item50_data0_tbl_09 ((AdItem50Data0 **)ad_item50_data0_tbl)
void ad_item50_09(PLW *arg0);
void ad_item50_09(PLW *arg0);
void ad_item50_09(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_data0_tbl_09[(u8)arg0->unk_021][0].time) {
            *(AdItemPos *)&arg0->pos3d_x = ad_item50_data0_tbl_09[(u8)arg0->unk_021][0].pos;
            arg0->disp_flags |= 1;
            arg0->scale_x = 10.0f;
            arg0->scale_y = 10.0f;
            arg0->scale_z = 10.0f;
            arg0->disp_flags |= 0x10;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        if (*(s16 *)((u8 *)Sys + 0xC) >= ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step].time == -1) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->pos3d_x = ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].pos.x +
            ((f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step].pos.x - ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].pos.x) /
              (f32)(ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step].time - ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_y = ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].pos.y +
            ((f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step].pos.y - ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].pos.y) /
              (f32)(ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step].time - ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_z = ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].pos.z +
            ((f32)(*(s16 *)((u8 *)Sys + 0xC) - ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step].pos.z - ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].pos.z) /
              (f32)(ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step].time - ad_item50_data0_tbl_09[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}
