#include "common.h"
#include "plw.h"
#include "m2c.h"

void ad_item20();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set20;
extern AdItemData_ad_demo_set20 ad_item20_data[];

void ad_demo_set20(void);
void ad_demo_set20(void) {
    s32 var_s0;
    AdItemData_ad_demo_set20 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item20_data;
    do {
        temp_v0 = (void *)Pull_work(0, 0, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item20;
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
    } while (var_s0 < 0xF);
}

void ad_item20();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set21;
extern AdItemData_ad_demo_set21 ad_item21_data[];

void ad_demo_set21(void);
void ad_demo_set21(void) {
    s32 var_s0;
    AdItemData_ad_demo_set21 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item21_data;
    do {
        temp_v0 = (void *)Pull_work(0, 4, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item20;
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
    } while (var_s0 < 0x4E);
}

extern void (*ad_item20_jmp__64[])(void);
void ad_item20(void *item);
void ad_item20(void *item) {
    ad_item20_jmp__64[*(signed char *)((char *)item + 0x20)]();
}

void ad_item20_00(PLW *arg0);
void ad_item20_00(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->pos3d_x = 0.0f;
        arg0->pos3d_y = 0.0f;
        arg0->pos3d_z = -3500.0f;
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

void Push_work(void);
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AdItemPos;
extern u32 *ad_item20_time_tbl[];
extern AdItemPos *ad_item20_pos_tbl[];
extern u32 ck_sec;
void ad_item20_01(PLW *arg0);
void ad_item20_01(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec >= ad_item20_time_tbl[(u8)arg0->unk_021][0]) {
            *(AdItemPos *)&arg0->pos3d_x = *ad_item20_pos_tbl[arg0->unk_023];
            arg0->disp_flags |= 1;
            if (arg0->vel_x == 1) {
                arg0->rot_x_bits = 0x42B40000;
                arg0->disp_flags |= 2;
            } else if (arg0->vel_x == 2) {
                arg0->rot_x_bits = 0xC2B40000;
                arg0->disp_flags |= 2;
            }
            arg0->scale_x_bits = 0x41200000;
            arg0->scale_y_bits = 0x41200000;
            arg0->scale_z_bits = 0x41200000;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->disp_flags |= 0x10;
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        if (ck_sec >= ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step]) {
            arg0->step += 1;
            if (ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step] == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work();
                return;
            }
        }
        arg0->pos3d_x = ad_item20_pos_tbl[arg0->unk_023][arg0->step - 1].x +
            ((f32)(u32)(ck_sec - ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step - 1]) *
             ((ad_item20_pos_tbl[arg0->unk_023][arg0->step].x - ad_item20_pos_tbl[arg0->unk_023][arg0->step - 1].x) /
              (f32)(u32)(ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step] - ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step - 1])));
        arg0->pos3d_y = ad_item20_pos_tbl[arg0->unk_023][arg0->step - 1].y +
            ((f32)(u32)(ck_sec - ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step - 1]) *
             ((ad_item20_pos_tbl[arg0->unk_023][arg0->step].y - ad_item20_pos_tbl[arg0->unk_023][arg0->step - 1].y) /
              (f32)(u32)(ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step] - ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step - 1])));
        arg0->pos3d_z = ad_item20_pos_tbl[arg0->unk_023][arg0->step - 1].z +
            ((f32)(u32)(ck_sec - ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step - 1]) *
             ((ad_item20_pos_tbl[arg0->unk_023][arg0->step].z - ad_item20_pos_tbl[arg0->unk_023][arg0->step - 1].z) /
              (f32)(u32)(ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step] - ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step - 1])));
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}

extern u32 *ad_item20_time_tbl[];
extern AdItemPos *ad_item20_pos_tbl[];
extern u32 ck_sec;
void ad_item20_02(PLW *arg0);
void ad_item20_02(PLW *arg0) {
    s8 step;

    switch (arg0->routine_0) {
    case 0:
        if (ck_sec >= ad_item20_time_tbl[(u8)arg0->unk_021][0]) {
            *(AdItemPos *)&arg0->pos3d_x = *ad_item20_pos_tbl[arg0->unk_023];
            arg0->routine_0 += 1;
            arg0->disp_flags |= 1;
            arg0->disp_on = 1;
            arg0->scale_x = 10.0f;
            arg0->scale_y = 10.0f;
            arg0->scale_z = 10.0f;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
            arg0->disp_flags |= 0x10;
        }
        break;
    case 1:
        if (ck_sec >= ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step]) {
            arg0->step = arg0->step + 1;
            if (ad_item20_time_tbl[(u8)arg0->unk_021][arg0->step] == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work();
            }
        }
        return;
    }
}

typedef struct {
    u32 time;
    f32 u;
    f32 v;
} AdUvKey;
typedef struct {
    u8 pad[0x100];
    f32 u;
    f32 v;
} AdUvWork;
extern AdUvKey *ad_item20_uv_tbl[];
extern AdItemPos ad_item20_uv_pos[];
void ad_item20_03(PLW *arg0);
void ad_item20_03(PLW *arg0) {
    AdUvWork *uv = (AdUvWork *)arg0;

    switch (arg0->routine_0) {
    case 0:
        if (ck_sec >= ad_item20_uv_tbl[(u8)arg0->unk_021][0].time) {
            *(AdItemPos *)&arg0->pos3d_x = ad_item20_uv_pos[(u8)arg0->unk_021];
            arg0->disp_flags |= 1;
            if (arg0->acc_x == 0) {
                M2C_FIELD(arg0, f32 *, 0x100) = ad_item20_uv_tbl[(u8)arg0->unk_021][0].u;
                M2C_FIELD(arg0, f32 *, 0x104) = ad_item20_uv_tbl[(u8)arg0->unk_021][0].v;
                arg0->disp_flags |= 0x4000;
            }
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        if (ck_sec >= ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].time) {
            if (arg0->acc_x == 0) {
                M2C_FIELD(arg0, f32 *, 0x100) = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].u;
                M2C_FIELD(arg0, f32 *, 0x104) = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v;
            }
            arg0->step += 1;
            if (ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work();
            }
        } else if (arg0->acc_x == 0) {
            M2C_FIELD(arg0, f32 *, 0x100) = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].u;
            M2C_FIELD(arg0, f32 *, 0x104) = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v +
                ((f32)(u32)(ck_sec - ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v - ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v) /
                  (f32)(u32)(ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            if (ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v > ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v) {
                if (uv->v > ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v) {
                    uv->v = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v;
                } else if (uv->v < ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v) {
                    uv->v = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v;
                }
            } else {
                if (uv->v < ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v) {
                    uv->v = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v;
                } else if (uv->v > ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v) {
                    uv->v = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v;
                }
            }
        }
        break;
    }
}

typedef struct {
    u32 time;
    AdItemPos pos;
} AdPostKey;
extern AdPostKey *ad_item20_post_tbl[];
void ad_item20_04(PLW *arg0);
void ad_item20_04(PLW *arg0) {
    AdUvWork *uv = (AdUvWork *)arg0;

    switch (arg0->routine_0) {
    case 0:
        if (ck_sec >= ad_item20_uv_tbl[(u8)arg0->unk_021][0].time) {
            *(AdItemPos *)&arg0->pos3d_x = ad_item20_post_tbl[arg0->unk_023][0].pos;
            arg0->disp_flags |= 1;
            if (arg0->acc_x == 0) {
                uv->u = ad_item20_uv_tbl[(u8)arg0->unk_021][0].u;
                uv->v = ad_item20_uv_tbl[(u8)arg0->unk_021][0].v;
                arg0->disp_flags |= 0x4000;
            }
            arg0->routine_0 += 1;
            arg0->disp_on = 1;
        }
        break;
    case 1:
        if (ck_sec >= ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].time) {
            if (arg0->acc_x == 0) {
                uv->u = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].u;
                uv->v = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v;
            }
            arg0->step += 1;
            if (ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work();
                return;
            }
        } else if (arg0->acc_x == 0) {
            uv->u = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].u;
            uv->v = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v +
                ((f32)(u32)(ck_sec - ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].time) *
                 ((ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v - ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v) /
                  (f32)(u32)(ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
            if (ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v > ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v) {
                if (uv->v > ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v) {
                    uv->v = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v;
                } else if (uv->v < ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v) {
                    uv->v = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v;
                }
            } else {
                if (uv->v < ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v) {
                    uv->v = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step].v;
                } else if (uv->v > ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v) {
                    uv->v = ad_item20_uv_tbl[(u8)arg0->unk_021][arg0->step - 1].v;
                }
            }
        }
        if (ck_sec >= ad_item20_post_tbl[arg0->unk_023][arg0->routine_2].time) {
            arg0->routine_2 += 1;
            if (ad_item20_post_tbl[arg0->unk_023][arg0->routine_2].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work();
                return;
            }
        }
        arg0->pos3d_x = ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].pos.x +
            ((f32)(u32)(ck_sec - ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].time) *
             ((ad_item20_post_tbl[arg0->unk_023][arg0->routine_2].pos.x - ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].pos.x) /
              (f32)(u32)(ad_item20_post_tbl[arg0->unk_023][arg0->routine_2].time - ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].time)));
        arg0->pos3d_y = ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].pos.y +
            ((f32)(u32)(ck_sec - ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].time) *
             ((ad_item20_post_tbl[arg0->unk_023][arg0->routine_2].pos.y - ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].pos.y) /
              (f32)(u32)(ad_item20_post_tbl[arg0->unk_023][arg0->routine_2].time - ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].time)));
        arg0->pos3d_z = ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].pos.z +
            ((f32)(u32)(ck_sec - ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].time) *
             ((ad_item20_post_tbl[arg0->unk_023][arg0->routine_2].pos.z - ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].pos.z) /
              (f32)(u32)(ad_item20_post_tbl[arg0->unk_023][arg0->routine_2].time - ad_item20_post_tbl[arg0->unk_023][arg0->routine_2 - 1].time)));
        break;
    }
}
