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
    } while (var_s0 < 0x23);
}

extern void (*ad_item10_jmp__76[])(void);
void ad_item10(void *item);
void ad_item10(void *item) {
    ad_item10_jmp__76[*(signed char *)((char *)item + 0x20)]();
}

void ad_item10_00(PLW *arg0);
void ad_item10_00(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->pos3d_x = 0.0f;
        arg0->pos3d_y = 0.0f;
        arg0->pos3d_z = -6000.0f;
        arg0->disp_flags |= 1;
        arg0->scale_x = 10.0f;
        arg0->scale_y = 10.0f;
        arg0->scale_z = 10.0f;
        arg0->disp_flags |= 0x10;
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    case 1:
        break;
    }
}

typedef struct {
    f32 x, y, z;
} AdItemPos;
typedef struct {
    u32 time;
    f32 val;
} AdTimeVal;
typedef struct {
    u32 time;
    f32 sx, sy, sz, rot;
} AdTime01Entry;
extern AdItemPos ad_item10_pos[];
extern f32 ad_item10_pos0100[];
extern AdTimeVal *ad_time10_time_tbl[];
extern AdTime01Entry *ad_time10_time01_tbl[];
extern u32 ck_sec;
void ad_item10_01(PLW *arg0);
void ad_item10_01(PLW *arg0) {
    s8 state;

    state = arg0->routine_0;
    switch (state) {
    case 0:
        if (ck_sec >= ad_time10_time_tbl[(u8)arg0->unk_021][0].time) {
            arg0->routine_0 = state + 1;
            if ((u8)arg0->unk_021 >= 0x38) {
                *(AdItemPos *)&arg0->pos3d_x = ad_item10_pos[(u8)arg0->unk_021 - 0x38];
            } else {
                *(AdItemPos *)&arg0->pos3d_x = ad_item10_pos[(u8)arg0->unk_021];
            }
            arg0->color_r = ad_time10_time_tbl[(u8)arg0->unk_021][0].val;
            arg0->color_g = ad_time10_time_tbl[(u8)arg0->unk_021][0].val;
            arg0->color_b = ad_time10_time_tbl[(u8)arg0->unk_021][0].val;
            arg0->timer = 0;
            arg0->scale_x = ad_time10_time01_tbl[arg0->unk_023][0].sx;
            arg0->scale_y = ad_time10_time01_tbl[arg0->unk_023][0].sy;
            arg0->scale_z = ad_time10_time01_tbl[arg0->unk_023][0].sz;
            arg0->rot_y = ad_time10_time01_tbl[arg0->unk_023][0].rot;
            arg0->disp_flags |= 0x415;
            arg0->disp_on = 1;
            if ((u8)arg0->unk_021 == 0) {
                arg0->unk_074 = arg0->pos3d_y;
                arg0->unk_058 = ad_item10_pos0100[0];
                arg0->pos3d_y = arg0->unk_074 + arg0->unk_058;
            }
            arg0->scale_x *= 10.0f;
            arg0->scale_y *= 10.0f;
            arg0->scale_z *= 10.0f;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
        }
        break;
    case 1:
        if (ck_sec >= ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->color_r = ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].val + ((ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].val - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].val) / ((f32)(u32)(ck_sec - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * (f32)(u32)(ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->color_g = arg0->color_r;
        arg0->color_b = arg0->color_r;
        if ((u8)arg0->unk_021 == 0) {
            arg0->unk_058 = ad_item10_pos0100[arg0->step - 1] + ((ad_item10_pos0100[arg0->step] - ad_item10_pos0100[arg0->step - 1]) / ((f32)(u32)(ck_sec - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * (f32)(u32)(ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->pos3d_y = arg0->unk_074 + arg0->unk_058;
            arg0->pos3d_y *= 10.0f;
        }
        arg0->timer += 1;
        if ((u32)arg0->timer >= ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2].time) {
            arg0->routine_2 += 1;
            if (ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->rot_y = ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].rot + ((f32)(u32)(arg0->timer - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].time) * ((ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2].rot - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].rot) / (f32)(u32)(ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2].time - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].time)));
        arg0->scale_x = ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].sx + ((f32)(u32)(arg0->timer - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].time) * ((ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2].sx - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].sx) / (f32)(u32)(ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2].time - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].time)));
        arg0->scale_y = ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].sy + ((f32)(u32)(arg0->timer - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].time) * ((ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2].sy - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].sy) / (f32)(u32)(ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2].time - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].time)));
        arg0->scale_z = ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].sz + ((f32)(u32)(arg0->timer - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].time) * ((ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2].sz - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].sz) / (f32)(u32)(ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2].time - ad_time10_time01_tbl[arg0->unk_023][arg0->routine_2 - 1].time)));
        arg0->scale_x *= 10.0f;
        arg0->scale_y *= 10.0f;
        arg0->scale_z *= 10.0f;
        break;
    }
}

typedef struct {
    u32 time;
    u32 unk_04;
} AdTimeEntry;
extern AdItemPos *ad_time10_mv_pos_tbl[];
void ad_item10_02(PLW *arg0);
void ad_item10_02(PLW *arg0) {
    AdItemPos *pos;
    s8 state;

    state = arg0->routine_0;
    switch (state) {
    case 0:
        if (ck_sec >= ((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][0].time) {
            arg0->routine_0 = state + 1;
            if ((u8)arg0->unk_021 >= 0x38) {
                *(AdItemPos *)&arg0->pos3d_x = ad_item10_pos[(u8)arg0->unk_021 - 0x38];
            } else {
                *(AdItemPos *)&arg0->pos3d_x = ad_item10_pos[(u8)arg0->unk_021];
            }
            arg0->timer = 0;
            arg0->disp_flags |= 1;
            arg0->disp_on = 1;
            arg0->scale_x_bits = 0x41200000;
            arg0->scale_y_bits = 0x41200000;
            arg0->scale_z_bits = 0x41200000;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->disp_flags |= 0x10;
        }
        break;
    case 1:
        if (ck_sec >= ((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->pos3d_x = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].x + ((f32)(u32)(ck_sec - ((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].x - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].x) / (f32)(u32)(((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_y = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y + ((f32)(u32)(ck_sec - ((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].y - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y) / (f32)(u32)(((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_z = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].z + ((f32)(u32)(ck_sec - ((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].z - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].z) / (f32)(u32)(((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}

void ad_item10_03(PLW *arg0);
void ad_item10_03(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec >= ad_time10_time_tbl[(u8)arg0->unk_021][0].time) {
            f32 ten = 10.0f;
            arg0->routine_0 += 1;
            *(AdItemPos *)&arg0->pos3d_x = ad_time10_mv_pos_tbl[arg0->unk_023][0];
            arg0->timer = 0x78;
            arg0->rot_x_bits = 0x42B40000;
            arg0->rot_y = ad_time10_time_tbl[(u8)arg0->unk_021][0].val;
            arg0->disp_flags |= 7;
            arg0->disp_on = 1;
            arg0->scale_x = ten;
            arg0->scale_y = ten;
            arg0->scale_z = ten;
            arg0->pos3d_x *= ten;
            arg0->pos3d_y *= ten;
            arg0->pos3d_z *= ten;
            arg0->disp_flags |= 0x10;
        }
        return;
    case 1:
        if (ck_sec >= ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->rot_y = ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].val + ((f32)(u32)(ck_sec - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].val - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].val) / (f32)(u32)(ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_x = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].x + ((f32)(u32)(ck_sec - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].x - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].x) / (f32)(u32)(ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_y = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y + ((f32)(u32)(ck_sec - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].y - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y) / (f32)(u32)(ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_z = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].z + ((f32)(u32)(ck_sec - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].z - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].z) / (f32)(u32)(ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        switch (arg0->routine_2) {
        case 0:
            {
                s16 t = arg0->timer - 1;
                arg0->timer = t;
                if (t <= 0) {
                    arg0->disp_flags |= 0x20;
                    arg0->alpha = 1.0f;
                    arg0->routine_2 += 1;
                }
            }
            break;
        default:
            arg0->alpha -= 0.025f;
            if (arg0->alpha <= 0.0f) {
                arg0->disp_on = 0;
                Push_work(arg0);
            }
            break;
        }
        break;
    }
}

void ad_item10_04(PLW *arg0);
void ad_item10_04(PLW *arg0) {
    s8 state;

    state = arg0->routine_0;
    switch (state) {
    case 0:
        if (ck_sec >= ad_time10_time01_tbl[(u8)arg0->unk_021][0].time) {
            arg0->routine_0 = state + 1;
            *(AdItemPos *)&arg0->pos3d_x = ad_time10_mv_pos_tbl[arg0->unk_023][0];
            arg0->scale_x = ad_time10_time01_tbl[(u8)arg0->unk_021][0].sx;
            arg0->scale_y = ad_time10_time01_tbl[(u8)arg0->unk_021][0].sy;
            arg0->scale_z = ad_time10_time01_tbl[(u8)arg0->unk_021][0].sz;
            if (arg0->model_id == 0x27 || arg0->model_id == 0x28 || (u32)(arg0->model_id - 0x2D) < 2U) {
                arg0->disp_flags |= 0x111;
            } else {
                arg0->disp_flags |= 0x15;
                arg0->rot_y = ad_time10_time01_tbl[(u8)arg0->unk_021][0].rot;
            }
            arg0->disp_on = 1;
            arg0->scale_x *= 10.0f;
            arg0->scale_y *= 10.0f;
            arg0->scale_z *= 10.0f;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
        }
        break;
    case 1:
        if (ck_sec >= ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->scale_x = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sx;
            arg0->scale_y = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sy;
            arg0->scale_z = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sz;
            arg0->pos3d_x = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].x;
            arg0->pos3d_y = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].y;
            arg0->pos3d_z = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].z;
            arg0->step += 1;
            if (ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        } else {
            arg0->scale_x = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sx + ((f32)(u32)(ck_sec - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sx - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sx) / (f32)(u32)(ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->scale_y = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sy + ((f32)(u32)(ck_sec - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sy - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sy) / (f32)(u32)(ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->scale_z = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sz + ((f32)(u32)(ck_sec - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sz - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sz) / (f32)(u32)(ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->pos3d_x = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].x + ((f32)(u32)(ck_sec - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].x - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].x) / (f32)(u32)(ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->pos3d_y = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y + ((f32)(u32)(ck_sec - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].y - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y) / (f32)(u32)(ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->pos3d_z = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].z + ((f32)(u32)(ck_sec - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].z - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].z) / (f32)(u32)(ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        }
        arg0->scale_x *= 10.0f;
        arg0->scale_y *= 10.0f;
        arg0->scale_z *= 10.0f;
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}

void ad_item10_05(PLW *arg0);
void ad_item10_05(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec >= ad_time10_time01_tbl[(u8)arg0->unk_021][0].time) {
            arg0->routine_0 += 1;
            *(AdItemPos *)&arg0->pos3d_x = ad_item10_pos[arg0->unk_023];
            arg0->scale_x = ad_time10_time01_tbl[(u8)arg0->unk_021][0].sx;
            arg0->scale_x = ad_time10_time01_tbl[(u8)arg0->unk_021][0].sy;
            arg0->scale_x = ad_time10_time01_tbl[(u8)arg0->unk_021][0].sz;
            arg0->rot_y = ad_time10_time01_tbl[(u8)arg0->unk_021][0].rot;
            arg0->disp_flags |= 0x15;
            arg0->disp_on = 1;
            arg0->scale_x *= 10.0f;
            arg0->scale_y *= 10.0f;
            arg0->scale_z *= 10.0f;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
        }
        break;
    case 1:
        if (ck_sec >= ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->scale_x = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sx + ((f32)(u32)(ck_sec - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sx - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sx) / (f32)(u32)(ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->scale_y = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sy + ((f32)(u32)(ck_sec - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sy - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sy) / (f32)(u32)(ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->scale_z = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sz + ((f32)(u32)(ck_sec - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sz - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sz) / (f32)(u32)(ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        if (ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sx > ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sx) {
            if (arg0->scale_x > ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sx) {
                arg0->scale_x = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sx;
            } else if (arg0->scale_x < ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sx) {
                arg0->scale_x = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sx;
            }
        } else {
            if (arg0->scale_x < ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sx) {
                arg0->scale_x = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sx;
            } else if (arg0->scale_x > ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sx) {
                arg0->scale_x = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sx;
            }
        }
        if (ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sy > ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sy) {
            if (arg0->scale_y > ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sy) {
                arg0->scale_y = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sy;
            } else if (arg0->scale_y < ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sy) {
                arg0->scale_y = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sy;
            }
        } else {
            if (arg0->scale_y < ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sy) {
                arg0->scale_y = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sy;
            } else if (arg0->scale_y > ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sy) {
                arg0->scale_y = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sy;
            }
        }
        if (ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sz > ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sz) {
            if (arg0->scale_z > ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sz) {
                arg0->scale_z = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sz;
            } else if (arg0->scale_z < ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sz) {
                arg0->scale_z = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sz;
            }
        } else {
            if (arg0->scale_z < ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sz) {
                arg0->scale_z = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step].sz;
            } else if (arg0->scale_z > ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sz) {
                arg0->scale_z = ad_time10_time01_tbl[(u8)arg0->unk_021][arg0->step - 1].sz;
            }
        }
        arg0->scale_x *= 10.0f;
        arg0->scale_y *= 10.0f;
        arg0->scale_z *= 10.0f;
        break;
    }
}

void ad_item10_06(PLW *arg0);
void ad_item10_06(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec >= ad_time10_time_tbl[(u8)arg0->unk_021][0].time) {
            arg0->routine_0 += 1;
            *(AdItemPos *)&arg0->pos3d_x = ad_time10_mv_pos_tbl[arg0->unk_023][0];
            arg0->scale_x_bits = 0x3F800000;
            arg0->scale_y = ad_time10_time_tbl[(u8)arg0->unk_021][0].val;
            arg0->scale_z_bits = 0x3F800000;
            arg0->timer = 0;
            arg0->disp_flags |= 0x11;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        if (ck_sec >= ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->scale_y = ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].val;
            arg0->pos3d_x = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].x;
            arg0->pos3d_y = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].y;
            arg0->pos3d_z = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].z;
            arg0->step += 1;
            if (ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        } else {
            arg0->scale_y = ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].val + (((f32)(u32)(ck_sec - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * (ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].val - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].val)) / (f32)(u32)(ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
            arg0->pos3d_x = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].x + (((f32)(u32)(ck_sec - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * (ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].x - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].x)) / (f32)(u32)(ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
            arg0->pos3d_y = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y + (((f32)(u32)(ck_sec - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * (ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].y - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y)) / (f32)(u32)(ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
            arg0->pos3d_z = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].z + (((f32)(u32)(ck_sec - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * (ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].z - ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].z)) / (f32)(u32)(ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].time - ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
            if (ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].val > ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].val) {
                if (arg0->scale_y > ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].val) {
                    arg0->scale_y = ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].val;
                } else if (arg0->scale_y < ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].val) {
                    arg0->scale_y = ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].val;
                }
            } else {
                if (arg0->scale_y < ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].val) {
                    arg0->scale_y = ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step].val;
                } else if (arg0->scale_y > ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].val) {
                    arg0->scale_y = ad_time10_time_tbl[(u8)arg0->unk_021][arg0->step - 1].val;
                }
            }
            if (ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].y > ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y) {
                if (arg0->pos3d_y > ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].y) {
                    arg0->pos3d_y = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].y;
                } else if (arg0->pos3d_y < ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y) {
                    arg0->pos3d_y = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y;
                }
            } else {
                if (arg0->pos3d_y < ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].y) {
                    arg0->pos3d_y = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step].y;
                } else if (arg0->pos3d_y > ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y) {
                    arg0->pos3d_y = ad_time10_mv_pos_tbl[arg0->unk_023][arg0->step - 1].y;
                }
            }
        }
        break;
    }
}

typedef struct {
    u32 time;
    f32 sx, sy, sz, y_off;
} AdHonouEntry;
typedef struct {
    f32 u, v;
} AdItemUV;
extern AdHonouEntry *ad_item10_honou[];
extern AdItemUV ad_item10_uv_data[];
void ad_item10_07(PLW *arg0);
void ad_item10_07(PLW *arg0) {
    s8 state;

    state = arg0->routine_0;
    switch (state) {
    case 0:
        if (ck_sec >= ((AdTimeEntry * *)&ad_time10_time_tbl)[(u8)arg0->unk_021][0].time) {
            arg0->routine_0 = state + 1;
            if ((u8)arg0->unk_021 >= 0x38) {
                *(AdItemPos *)&arg0->pos3d_x = ad_item10_pos[(u8)arg0->unk_021 - 0x38];
            } else {
                *(AdItemPos *)&arg0->pos3d_x = ad_item10_pos[(u8)arg0->unk_021];
            }
            arg0->timer = 0;
            arg0->scale_x = ad_item10_honou[arg0->unk_023][0].sx;
            arg0->scale_y = ad_item10_honou[arg0->unk_023][0].sy;
            arg0->scale_z = ad_item10_honou[arg0->unk_023][0].sz;
            arg0->disp_on = 1;
            arg0->unk_074 = arg0->pos3d_y;
            arg0->unk_058 = ad_item10_honou[arg0->unk_023][0].y_off;
            arg0->pos3d_y = arg0->unk_074 + arg0->unk_058;
            arg0->disp_flags |= 0x11;
            if (arg0->unk_023 == 1 || arg0->unk_023 == 2) {
                arg0->disp_flags |= 0x4000;
                *(s32 *)((u8 *)arg0 + 0x100) = 0;
                *(s32 *)((u8 *)arg0 + 0x104) = 0;
            }
            arg0->scale_x *= 10.0f;
            arg0->scale_y *= 10.0f;
            arg0->scale_z *= 10.0f;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
        }
        break;
    case 1:
        arg0->timer += 1;
        if ((u32)arg0->timer >= ad_item10_honou[arg0->unk_023][arg0->routine_2].time) {
            arg0->routine_2 += 1;
            if (ad_item10_honou[arg0->unk_023][arg0->routine_2].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->unk_058 = ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].y_off + ((f32)(u32)(arg0->timer - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].time) * ((ad_item10_honou[arg0->unk_023][arg0->routine_2].y_off - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].y_off) / (f32)(u32)(ad_item10_honou[arg0->unk_023][arg0->routine_2].time - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].time)));
        arg0->pos3d_y = arg0->unk_074 + arg0->unk_058;
        arg0->scale_x = ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].sx + ((f32)(u32)(arg0->timer - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].time) * ((ad_item10_honou[arg0->unk_023][arg0->routine_2].sx - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].sx) / (f32)(u32)(ad_item10_honou[arg0->unk_023][arg0->routine_2].time - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].time)));
        arg0->scale_y = ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].sy + ((f32)(u32)(arg0->timer - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].time) * ((ad_item10_honou[arg0->unk_023][arg0->routine_2].sy - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].sy) / (f32)(u32)(ad_item10_honou[arg0->unk_023][arg0->routine_2].time - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].time)));
        arg0->scale_z = ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].sz + ((f32)(u32)(arg0->timer - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].time) * ((ad_item10_honou[arg0->unk_023][arg0->routine_2].sz - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].sz) / (f32)(u32)(ad_item10_honou[arg0->unk_023][arg0->routine_2].time - ad_item10_honou[arg0->unk_023][arg0->routine_2 - 1].time)));
        arg0->scale_x *= 10.0f;
        arg0->scale_y *= 10.0f;
        arg0->scale_z *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        switch (arg0->unk_023) {
        case 1:
            switch (arg0->step) {
            case 0:
                if (arg0->timer >= 5) {
                    arg0->step += 1;
                    *(s32 *)((u8 *)arg0 + 0x100) = 0x3EC00000;
                }
                break;
            }
            break;
        case 2:
            switch (arg0->step) {
            case 0:
                if (arg0->timer >= 7) {
                    arg0->step += 1;
                }
                break;
            case 1:
                {
                    s32 idx = ((arg0->timer - 7) / 3) & 7;
                    *(f32 *)((u8 *)arg0 + 0x100) = ad_item10_uv_data[idx].u;
                    *(f32 *)((u8 *)arg0 + 0x104) = ad_item10_uv_data[idx].v;
                }
                break;
            }
            break;
        }
        break;
    }
}
