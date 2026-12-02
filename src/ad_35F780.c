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
    } while (var_s0 < 2);
}

extern void (*ad_item30_jmp__77[])(void);
void ad_item30(void *item);
void ad_item30(void *item) {
    ad_item30_jmp__77[*(signed char *)((char *)item + 0x20)]();
}

void ad_item30_00(PLW *arg0);
void ad_item30_00(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->pos3d_x = 0.0f;
        arg0->pos3d_y = -1.0f;
        arg0->pos3d_z = -1700.0f;
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        arg0->scale_x = 10.0f;
        arg0->scale_y = 10.0f;
        arg0->scale_z = 10.0f;
        arg0->disp_flags |= 0x11;
        break;
    case 1:
        break;
    }
}

void Push_work(PLW *wk);
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AdItem30Pos_ad_item30_01;
typedef struct {
    u32 time;
    f32 f1;
    AdItem30Pos_ad_item30_01 pos;
} AdItem30Data0000;
extern AdItem30Data0000 ad_item30_data0000[];
extern u32 ck_sec;
void ad_item30_01(PLW *arg0);
void ad_item30_01(PLW *arg0);
void ad_item30_01(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec < ad_item30_data0000[0].time) {
            return;
        }
        *(AdItem30Pos_ad_item30_01 *)&arg0->pos3d_x = ad_item30_data0000[0].pos;
        arg0->rot_x = ad_item30_data0000[0].f1;
        arg0->disp_flags |= 3;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->scale_x = 10.0f;
        arg0->scale_y = 10.0f;
        arg0->scale_z = 10.0f;
        arg0->disp_flags |= 0x10;
        break;
    case 1:
        if (ck_sec >= ad_item30_data0000[arg0->step].time) {
            arg0->pos3d_x = ad_item30_data0000[arg0->step].pos.x;
            arg0->pos3d_y = ad_item30_data0000[arg0->step].pos.y;
            arg0->pos3d_z = ad_item30_data0000[arg0->step].pos.z;
            arg0->rot_x = ad_item30_data0000[arg0->step].f1;
            arg0->step += 1;
            if (ad_item30_data0000[arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        } else {
            arg0->pos3d_x = ad_item30_data0000[arg0->step - 1].pos.x +
                (f32)(ck_sec - ad_item30_data0000[arg0->step - 1].time) *
                ((ad_item30_data0000[arg0->step].pos.x -
                  ad_item30_data0000[arg0->step - 1].pos.x) /
                 (f32)(ad_item30_data0000[arg0->step].time -
                       ad_item30_data0000[arg0->step - 1].time));
            arg0->pos3d_y = ad_item30_data0000[arg0->step - 1].pos.y +
                (f32)(ck_sec - ad_item30_data0000[arg0->step - 1].time) *
                ((ad_item30_data0000[arg0->step].pos.y -
                  ad_item30_data0000[arg0->step - 1].pos.y) /
                 (f32)(ad_item30_data0000[arg0->step].time -
                       ad_item30_data0000[arg0->step - 1].time));
            arg0->pos3d_z = ad_item30_data0000[arg0->step - 1].pos.z +
                (f32)(ck_sec - ad_item30_data0000[arg0->step - 1].time) *
                ((ad_item30_data0000[arg0->step].pos.z -
                  ad_item30_data0000[arg0->step - 1].pos.z) /
                 (f32)(ad_item30_data0000[arg0->step].time -
                       ad_item30_data0000[arg0->step - 1].time));
            arg0->rot_x = ad_item30_data0000[arg0->step - 1].f1 +
                (f32)(ck_sec - ad_item30_data0000[arg0->step - 1].time) *
                ((ad_item30_data0000[arg0->step].f1 -
                  ad_item30_data0000[arg0->step - 1].f1) /
                 (f32)(ad_item30_data0000[arg0->step].time -
                       ad_item30_data0000[arg0->step - 1].time));
        }
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AdItem30Pos_ad_item30_02;
typedef struct {
    u32 time;
    AdItem30Pos_ad_item30_02 pos;
} AdItem30Data1;
extern AdItem30Data1 *ad_item30_data1_tbl[];
extern AdItem30Pos_ad_item30_02 ad_item3001_pos__139;
void ad_item30_02(PLW *arg0);
void ad_item30_02(PLW *arg0);
void ad_item30_02(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec < ad_item30_data1_tbl[(u8)arg0->unk_021][0].time) {
            return;
        }
        *(AdItem30Pos_ad_item30_02 *)&arg0->pos3d_x = ad_item3001_pos__139;
        if (arg0->unk_023 == 1) {
            arg0->pos3d_z = -30.0f;
        }
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        arg0->scale_x = ad_item30_data1_tbl[(u8)arg0->unk_021][0].pos.x;
        arg0->scale_y = ad_item30_data1_tbl[(u8)arg0->unk_021][0].pos.y;
        arg0->scale_z = ad_item30_data1_tbl[(u8)arg0->unk_021][0].pos.z;
        arg0->disp_flags |= 0x11;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        break;
    case 1:
        if (ck_sec >= ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->scale_x = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.x;
            arg0->scale_y = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.y;
            arg0->scale_z = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.z;
            arg0->step += 1;
            if (ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
            }
        } else {
            arg0->scale_x = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x +
                (f32)(ck_sec - ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                ((ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.x -
                  ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x) /
                 (f32)(ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].time -
                       ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
            arg0->scale_y = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y +
                (f32)(ck_sec - ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                ((ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.y -
                  ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y) /
                 (f32)(ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].time -
                       ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
            arg0->scale_z = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z +
                (f32)(ck_sec - ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                ((ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.z -
                  ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z) /
                 (f32)(ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].time -
                       ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        }
        break;
    }
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AdItem30Pos_ad_item30_03;
typedef struct {
    u32 time;
    AdItem30Pos_ad_item30_03 pos;
} AdItem30Data1_ad_item30_03;
void ad_item30_03(PLW *arg0);
void ad_item30_03(PLW *arg0);
void ad_item30_03(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec < ad_item30_data1_tbl[(u8)arg0->unk_021][0].time) {
            return;
        }
        *(AdItem30Pos_ad_item30_03 *)&arg0->pos3d_x = *(AdItem30Pos_ad_item30_03 *)&ad_item30_data1_tbl[(u8)arg0->unk_021][0].pos;
        arg0->disp_flags |= 1;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->scale_x = 10.0f;
        arg0->scale_y = 10.0f;
        arg0->scale_z = 10.0f;
        arg0->disp_flags |= 0x10;
        break;
    case 1:
        if (ck_sec >= ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->pos3d_x = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.x;
            arg0->pos3d_y = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.y;
            arg0->pos3d_z = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.z;
            arg0->step += 1;
            if (ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        } else {
            arg0->pos3d_x = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x +
                (f32)(ck_sec - ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                ((ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.x -
                  ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x) /
                 (f32)(ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].time -
                       ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
            arg0->pos3d_y = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y +
                (f32)(ck_sec - ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                ((ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.y -
                  ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y) /
                 (f32)(ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].time -
                       ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
            arg0->pos3d_z = ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z +
                (f32)(ck_sec - ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                ((ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].pos.z -
                  ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z) /
                 (f32)(ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step].time -
                       ad_item30_data1_tbl[(u8)arg0->unk_021][arg0->step - 1].time));
        }
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}

typedef struct {
    f32 x, y, z;
} AdItem30Pos;
typedef struct {
    u32 time;
    f32 x;
    f32 y;
    f32 z;
} AdItem30Data1_ad_item30_04;
#define ad_item30_data1_tbl_04 ((AdItem30Data1_ad_item30_04 **)ad_item30_data1_tbl)
extern u32 ck_sec;
void ad_item30_04(PLW *arg0);
void ad_item30_04(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec >= ad_item30_data1_tbl_04[(u8)arg0->unk_021][0].time) {
            *(AdItem30Pos *)&arg0->pos3d_x = *(AdItem30Pos *)&ad_item30_data1_tbl_04[(u8)arg0->unk_021][0].x;
            arg0->disp_flags |= 1;
            if (arg0->model_id != 0x1B) {
                arg0->color_r = ad_item30_data1_tbl_04[arg0->unk_023][0].x;
                arg0->color_g = ad_item30_data1_tbl_04[arg0->unk_023][0].y;
                arg0->color_b = ad_item30_data1_tbl_04[arg0->unk_023][0].z;
                arg0->disp_flags |= 0x400;
            }
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
            arg0->scale_x_bits = 0x41200000;
            arg0->scale_y_bits = 0x41200000;
            arg0->scale_z_bits = 0x41200000;
            arg0->disp_flags |= 0x10;
        }
        break;
    case 1:
        if (ck_sec >= ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time) {
            arg0->pos3d_x = ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].x;
            arg0->pos3d_y = ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].y;
            arg0->pos3d_z = ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].z;
            arg0->step += 1;
            if (ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        } else {
            arg0->pos3d_x = ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].x +
                ((f32)(u32)(ck_sec - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].x - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].x) /
                  (f32)(u32)(ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->pos3d_y = ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].y +
                ((f32)(u32)(ck_sec - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].y - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].y) /
                  (f32)(u32)(ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->pos3d_z = ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].z +
                ((f32)(u32)(ck_sec - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].z - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].z) /
                  (f32)(u32)(ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time)));
        }
        if (arg0->model_id != 0x1B) {
            if (ck_sec >= ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2].time) {
                arg0->color_r = ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2].x;
                arg0->color_g = ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2].y;
                arg0->color_b = ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2].z;
                arg0->routine_2 += 1;
                if (ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2].time == 0x3B9AC9FF) {
                    arg0->disp_on = 0;
                    Push_work(arg0);
                    return;
                }
            } else {
                arg0->color_r = ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].x +
                    ((f32)(u32)(ck_sec - ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].time) *
                     ((ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2].x - ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].x) /
                      (f32)(u32)(ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2].time - ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].time)));
                arg0->color_g = ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].y +
                    ((f32)(u32)(ck_sec - ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].time) *
                     ((ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2].y - ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].y) /
                      (f32)(u32)(ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2].time - ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].time)));
                arg0->color_b = ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].z +
                    ((f32)(u32)(ck_sec - ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].time) *
                     ((ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2].z - ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].z) /
                      (f32)(u32)(ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2].time - ad_item30_data1_tbl_04[arg0->unk_023][arg0->routine_2 - 1].time)));
            }
        }
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}

typedef struct {
    u32 time;
    AdItem30Pos scale;
    AdItem30Pos pos;
} AdItem30Data2_ad_item30_05;
extern AdItem30Data2_ad_item30_05 *ad_item30_data2_tbl[];
extern u32 ck_sec;
void ad_item30_05(PLW *arg0);
void ad_item30_05(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec >= ad_item30_data2_tbl[(u8)arg0->unk_021][0].time) {
            *(AdItem30Pos *)&arg0->pos3d_x = ad_item30_data2_tbl[(u8)arg0->unk_021][0].pos;
            arg0->scale_x = ad_item30_data2_tbl[(u8)arg0->unk_021][0].scale.x;
            arg0->scale_y = ad_item30_data2_tbl[(u8)arg0->unk_021][0].scale.y;
            arg0->scale_z = ad_item30_data2_tbl[(u8)arg0->unk_021][0].scale.z;
            arg0->rot_x_bits = 0x41700000;
            arg0->disp_flags |= 0x11;
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        if (ck_sec >= ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->pos3d_x = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].pos.x;
            arg0->pos3d_y = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].pos.y;
            arg0->pos3d_z = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].pos.z;
            arg0->scale_x = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].scale.x;
            arg0->scale_y = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].scale.y;
            arg0->scale_z = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].scale.z;
            arg0->step += 1;
            if (ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        } else {
            arg0->pos3d_x = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x +
                ((f32)(u32)(ck_sec - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].pos.x - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x) /
                  (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->pos3d_y = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y +
                ((f32)(u32)(ck_sec - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].pos.y - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y) /
                  (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->pos3d_z = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z +
                ((f32)(u32)(ck_sec - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].pos.z - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z) /
                  (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->scale_x = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.x +
                ((f32)(u32)(ck_sec - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].scale.x - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.x) /
                  (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->scale_y = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.y +
                ((f32)(u32)(ck_sec - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].scale.y - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.y) /
                  (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->scale_z = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.z +
                ((f32)(u32)(ck_sec - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].scale.z - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.z) /
                  (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        }
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AdItem30Pos_ad_item30_06;
typedef struct {
    u32 time;
    s16 timer;
    s16 pad;
    AdItem30Pos_ad_item30_06 pos;
} AdItem30Data1SetTbl;
extern AdItem30Data1SetTbl ad_item30_data1_set_tbl[];
void ad_item30_06(PLW *arg0);
void ad_item30_06(PLW *arg0);
void ad_item30_06(PLW *arg0) {
    PLW *temp_v0;

    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->step = 0;
        arg0->disp_on = 0;
        /* fallthrough */
    case 1:
        if (ck_sec < ad_item30_data1_set_tbl[arg0->step].time) {
            return;
        }
        temp_v0 = (PLW *)Pull_work(0, 0, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *))ad_item30;
        temp_v0->unk_022 = 0x20;
        temp_v0->model_id = temp_v0->unk_022;
        temp_v0->model = model_work + 0x40;
        temp_v0->unk_020 = 7;
        temp_v0->unk_021 = 0xB;
        temp_v0->unk_023 = 0;
        temp_v0->char_id = 0;
        temp_v0->vel_x = 0;
        temp_v0->vel_y = 0;
        temp_v0->acc_x = 0;
        temp_v0->timer = ad_item30_data1_set_tbl[arg0->step].timer;
        *(AdItem30Pos_ad_item30_06 *)&temp_v0->pos3d_x = ad_item30_data1_set_tbl[arg0->step].pos;

        temp_v0 = (PLW *)Pull_work(0, 0, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *))ad_item30;
        temp_v0->unk_022 = 0x21;
        temp_v0->model_id = temp_v0->unk_022;
        temp_v0->model = model_work + 0x40;
        temp_v0->unk_020 = 7;
        temp_v0->unk_021 = 0xC;
        temp_v0->unk_023 = 0;
        temp_v0->char_id = 0;
        temp_v0->vel_x = 0;
        temp_v0->vel_y = 0;
        temp_v0->acc_x = 0;
        temp_v0->timer = ad_item30_data1_set_tbl[arg0->step].timer;
        *(AdItem30Pos_ad_item30_06 *)&temp_v0->pos3d_x = ad_item30_data1_set_tbl[arg0->step].pos;

        temp_v0 = (PLW *)Pull_work(0, 0, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *))ad_item30;
        temp_v0->unk_022 = 0x22;
        temp_v0->model_id = temp_v0->unk_022;
        temp_v0->model = model_work + 0x40;
        temp_v0->unk_020 = 7;
        temp_v0->unk_021 = 0xD;
        temp_v0->unk_023 = 0;
        temp_v0->char_id = 0;
        temp_v0->vel_x = 0;
        temp_v0->vel_y = 0;
        temp_v0->acc_x = 0;
        temp_v0->timer = ad_item30_data1_set_tbl[arg0->step].timer;
        *(AdItem30Pos_ad_item30_06 *)&temp_v0->pos3d_x = ad_item30_data1_set_tbl[arg0->step].pos;

        temp_v0 = (PLW *)Pull_work(0, 0, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *))ad_item30;
        temp_v0->unk_022 = 0x23;
        temp_v0->model_id = temp_v0->unk_022;
        temp_v0->model = model_work + 0x40;
        temp_v0->unk_020 = 8;
        temp_v0->unk_021 = 2;
        temp_v0->unk_023 = 0;
        temp_v0->char_id = 0;
        temp_v0->vel_x = 0;
        temp_v0->vel_y = 0;
        temp_v0->acc_x = 0;
        temp_v0->timer = ad_item30_data1_set_tbl[arg0->step].timer;
        *(AdItem30Pos_ad_item30_06 *)&temp_v0->pos3d_x = ad_item30_data1_set_tbl[arg0->step].pos;

        arg0->step += 1;
        if (ad_item30_data1_set_tbl[arg0->step].time == 0x270F) {
            Push_work(arg0);
        }
        return;
    }
}

typedef struct {
    f32 u;
    f32 v;
} AdItem30UV;
extern AdItem30UV ad_item30_uv_honou[];
void ad_item30_07(PLW *arg0);
void ad_item30_07(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->timer = *(s16 *)((u8 *)Sys + 0xC) - arg0->timer;
        while (arg0->timer > (s16)ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        arg0->disp_flags |= 0x111;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        switch (arg0->unk_022) {
        case 33:
        case 34:
            arg0->disp_flags |= 0x4000;
            *(s32 *)((u8 *)arg0 + 0x100) = 0;
            *(s32 *)((u8 *)arg0 + 0x104) = 0;
            break;
        }
        /* fallthrough */
    case 1:
        if (++arg0->timer >= (s16)ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->scale_x = ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].x +
            ((f32)(u32)(arg0->timer - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].x - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].x) /
              (f32)(u32)(ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->scale_y = ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].y +
            ((f32)(u32)(arg0->timer - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].y - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].y) /
              (f32)(u32)(ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->scale_z = ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].z +
            ((f32)(u32)(arg0->timer - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].z - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].z) /
              (f32)(u32)(ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time - ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step - 1].time)));
        switch (arg0->unk_022) {
        case 33:
            switch (arg0->routine_2) {
            case 0:
                if (arg0->timer >= 5) {
                    arg0->routine_2 += 1;
                    *(s32 *)((u8 *)arg0 + 0x100) = 0x3EC00000;
                }
                break;
            }
            break;
        case 34:
            switch (arg0->routine_2) {
            case 0:
                if (arg0->timer >= 7) {
                    arg0->routine_2 += 1;
                }
                break;
            case 1:
                {
                    s32 idx = ((arg0->timer - 7) / 3) & 7;
                    *(f32 *)((u8 *)arg0 + 0x100) = ad_item30_uv_honou[idx].u;
                    *(f32 *)((u8 *)arg0 + 0x104) = ad_item30_uv_honou[idx].v;
                }
                break;
            }
            break;
        }
        break;
    }
}

typedef AdItem30Data2_ad_item30_05 AdItem30Data2;
void ad_item30_08(PLW *arg0);
void ad_item30_08(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->timer = *(s16 *)((u8 *)Sys + 0xC) - arg0->timer;
        while (arg0->timer > (s16)ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_item30_data1_tbl_04[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        *(AdItem30Pos *)&arg0->unk_070 = *(AdItem30Pos *)&arg0->pos3d_x;
        arg0->disp_flags |= 0x11;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        /* fallthrough */
    case 1:
        if (++arg0->timer >= (s16)ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->unk_054 = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x +
            ((f32)(u32)(arg0->timer - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].pos.x - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.x) /
              (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->unk_058 = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y +
            ((f32)(u32)(arg0->timer - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].pos.y - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.y) /
              (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->unk_05C = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z +
            ((f32)(u32)(arg0->timer - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].pos.z - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].pos.z) /
              (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_x = arg0->unk_070 + arg0->unk_054;
        arg0->pos3d_y = arg0->unk_074 + arg0->unk_058;
        arg0->pos3d_z = arg0->unk_078 + arg0->unk_05C;
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        arg0->scale_x = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.x +
            ((f32)(u32)(arg0->timer - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].scale.x - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.x) /
              (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->scale_y = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.y +
            ((f32)(u32)(arg0->timer - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].scale.y - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.y) /
              (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->scale_z = ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.z +
            ((f32)(u32)(arg0->timer - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
             ((ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].scale.z - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].scale.z) /
              (f32)(u32)(ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item30_data2_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        break;
    }
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AdItem31Pos;
typedef struct {
    u32 time;
    f32 f1;
    f32 f2;
} AdItem31Data3;
extern AdItem31Pos ad_item31_pos[];
extern AdItem31Data3 *ad_item31_data3_tbl[];
void ad_item30_09(PLW *arg0);
void ad_item30_09(PLW *arg0);
void ad_item30_09(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec < ad_item31_data3_tbl[(u8)arg0->unk_021][0].time) {
            return;
        }
        *(AdItem31Pos *)&arg0->pos3d_x = ad_item31_pos[arg0->unk_023];
        arg0->pos3d_z = ad_item31_data3_tbl[(u8)arg0->unk_021][0].f2;
        arg0->scale_x = 1.0f;
        arg0->scale_z = ad_item31_data3_tbl[(u8)arg0->unk_021][0].f1;
        arg0->scale_y = 1.0f;
        arg0->disp_flags |= 0x11;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        break;
    case 1:
        if (ck_sec >= ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].time) {
            do {
                arg0->pos3d_z = ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f2;
                arg0->scale_z = ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f1;
                arg0->step += 1;
                if (ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                    arg0->disp_on = 0;
                    Push_work(arg0);
                    return;
                }
            } while (ck_sec >= ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].time);
        } else {
            arg0->pos3d_z = ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].f2 +
                ((f32)(ck_sec - ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                 (ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f2 -
                  ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].f2)) /
                (f32)(ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].time -
                      ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time);
            arg0->scale_z = ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].f1 +
                ((f32)(ck_sec - ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                 (ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f1 -
                  ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].f1)) /
                (f32)(ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].time -
                      ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time);
            if (ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f2 >
                ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].f2) {
                if (arg0->pos3d_z > ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f2) {
                    arg0->pos3d_z = ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f2;
                }
            } else {
                if (arg0->pos3d_z < ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f2) {
                    arg0->pos3d_z = ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f2;
                }
            }
            if (ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f1 >
                ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].f1) {
                if (arg0->scale_z > ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f1) {
                    arg0->scale_z = ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f1;
                }
            } else {
                if (arg0->scale_z < ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f1) {
                    arg0->scale_z = ad_item31_data3_tbl[(u8)arg0->unk_021][arg0->step].f1;
                }
            }
        }
        break;
    }
}

extern u32 *ad_item32_time_tbl[];
void ad_item30_0a(PLW *arg0);
void ad_item30_0a(PLW *arg0);
void ad_item30_0a(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec < ad_item32_time_tbl[(u8)arg0->unk_021][arg0->unk_023]) {
            return;
        }
        *(AdItem31Pos *)&arg0->pos3d_x = ad_item31_pos[arg0->unk_023];
        arg0->disp_flags |= 0x11;
        if ((u8)arg0->unk_021 != 0) {
            arg0->scale_x = 1.0f;
            arg0->scale_y = 1.0f;
            arg0->scale_z = 1.0f;
            arg0->color_r = 1.0f;
            arg0->color_g = 1.0f;
            arg0->color_b = 1.0f;
            arg0->disp_flags |= 0x400;
            arg0->pos3d_z -= 0.1f;
        } else {
            arg0->scale_x = 0.8f;
            arg0->scale_y = 0.8f;
            arg0->scale_z = 0.8f;
            arg0->pos3d_z += 0.1f;
        }
        arg0->timer = 5;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        break;
    case 1:
        switch ((u8)arg0->unk_021) {
        case 0:
            if (--arg0->timer < 0) {
                arg0->disp_on = 0;
                Push_work(arg0);
            } else {
                arg0->scale_x += 0.04f;
                arg0->scale_y += 0.04f;
                arg0->scale_z += 0.04f;
            }
            break;
        case 1:
            switch (arg0->routine_2) {
            case 0:
                if (--arg0->timer <= 0) {
                    arg0->timer = 0xA;
                    arg0->routine_2 += 1;
                }
                break;
            case 1:
                if (--arg0->timer < 0) {
                    arg0->disp_on = 0;
                    Push_work(arg0);
                } else {
                    arg0->scale_x += 0.1f;
                    arg0->scale_y += 0.1f;
                    arg0->scale_z += 0.1f;
                    arg0->color_r -= 0.1f;
                    arg0->color_g = arg0->color_r;
                    arg0->color_b = arg0->color_r;
                }
                break;
            }
            break;
        }
        break;
    }
}

typedef struct {
    u32 time;
    AdItem30Pos scale;
    AdItem30Pos pos;
} AdItem30Data2_ad_item30_0b;
void ad_item30_0b(PLW *arg0);
void ad_item30_0b(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec >= ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][0].time) {
            *(AdItem30Pos *)&arg0->pos3d_x = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][0].pos;
            *(AdItem30Pos *)&arg0->scale_x = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][0].scale;
            *(AdItem30Pos *)&arg0->unk_070 = *(AdItem30Pos *)&arg0->pos3d_x;
            arg0->disp_flags |= 0x11;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
            arg0->timer = 0;
        }
        break;
    case 1:
        if (ck_sec >= ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].time) {
            arg0->pos3d_x = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].pos.x;
            arg0->pos3d_y = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].pos.y;
            arg0->pos3d_z = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].pos.z;
            arg0->scale_x = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].scale.x;
            arg0->scale_y = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].scale.y;
            arg0->scale_z = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].scale.z;
            arg0->step += 1;
            if (((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        } else {
            arg0->pos3d_x = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].pos.x +
                ((f32)(u32)(arg0->timer - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].pos.x - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].pos.x) /
                  (f32)(u32)(((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->pos3d_y = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].pos.y +
                ((f32)(u32)(arg0->timer - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].pos.y - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].pos.y) /
                  (f32)(u32)(((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->pos3d_z = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].pos.z +
                ((f32)(u32)(arg0->timer - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].pos.z - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].pos.z) /
                  (f32)(u32)(((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->scale_x = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].scale.x +
                ((f32)(u32)(arg0->timer - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].scale.x - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].scale.x) /
                  (f32)(u32)(((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->scale_y = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].scale.y +
                ((f32)(u32)(arg0->timer - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].scale.y - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].scale.y) /
                  (f32)(u32)(((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
            arg0->scale_z = ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].scale.z +
                ((f32)(u32)(arg0->timer - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].scale.z - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].scale.z) /
                  (f32)(u32)(((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step].time - ((AdItem30Data2_ad_item30_0b * *)&ad_item30_data2_tbl)[(u8)arg0->unk_021][arg0->step - 1].time)));
        }
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}
