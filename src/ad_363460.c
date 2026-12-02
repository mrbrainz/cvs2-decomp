#include "common.h"
#include "plw.h"

void ad_item40();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set40;
extern AdItemData_ad_demo_set40 ad_item40_data[];

void ad_demo_set40(void);
void ad_demo_set40(void) {
    s32 var_s0;
    AdItemData_ad_demo_set40 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item40_data;
    do {
        temp_v0 = (void *)Pull_work(0, 0, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item40;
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

void ad_item40();
extern u8 model_work[];
typedef struct {
    u8 u0, u1, u2, u3, u4, u5, u6, u7;
} AdItemData_ad_demo_set41;
extern AdItemData_ad_demo_set41 ad_item41_data[];

void ad_demo_set41(void);
void ad_demo_set41(void) {
    s32 var_s0;
    AdItemData_ad_demo_set41 *var_s1;
    PLW *temp_v0;

    var_s0 = 0;
    var_s1 = ad_item41_data;
    do {
        temp_v0 = (void *)Pull_work(0, 1, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *)) ad_item40;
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
    } while (var_s0 < 0x22);
}

extern void (*ad_item40_jmp__64[])(void);
void ad_item40(void *item);
void ad_item40(void *item) {
    ad_item40_jmp__64[*(signed char *)((char *)item + 0x20)]();
}

void ad_item40_00(PLW *arg0);
void ad_item40_00(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->scale_x = 10.0f;
        arg0->scale_y = 10.0f;
        arg0->scale_z = 10.0f;
        arg0->disp_flags |= 0x10;
        break;
    case 1:
        break;
    }
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} AdItem40Pos;
typedef struct {
    u32 time;
    AdItem40Pos pos;
} AdItem40SetTbl;
extern AdItem40SetTbl ad_item40_data1_set_tbl[];
extern u32 ad_item40_data1_double_tbl[];
extern u32 ck_sec;
void ad_item40_01(PLW *arg0);
void ad_item40_01(PLW *arg0);
void ad_item40_01(PLW *arg0) {
    PLW *temp_v0;
    PLW *temp_v0_2;
    AdItem40Pos *p;

    switch (arg0->routine_0) {
    case 0:
        arg0->routine_0 += 1;
        arg0->step = 0;
        arg0->routine_2 = 0;
        arg0->disp_on = 0;
        /* fallthrough */
    case 1:
        if (ck_sec < ad_item40_data1_set_tbl[arg0->step].time) {
            return;
        }
        temp_v0 = (PLW *)Pull_work(0, 1, 1);
        if (temp_v0 == 0) {
            return;
        }
        temp_v0->move = (void (*)(PLW *))ad_item40;
        if (ad_item40_data1_double_tbl[arg0->routine_2] == ad_item40_data1_set_tbl[arg0->step].time) {
            temp_v0->unk_022 = 0xB;
        } else {
            temp_v0->unk_022 = 0x30;
        }
        temp_v0->model_id = temp_v0->unk_022;
        temp_v0->model = model_work + 0x40;
        temp_v0->unk_020 = 2;
        temp_v0->unk_021 = 0;
        temp_v0->unk_023 = 0;
        temp_v0->char_id = 0;
        temp_v0->vel_x = 0;
        temp_v0->vel_y = 0;
        temp_v0->acc_x = 0;
        temp_v0->timer = 0;
        p = (AdItem40Pos *)((u8 *)&ad_item40_data1_set_tbl[0].pos + arg0->step * 0x10);
        *(AdItem40Pos *)&temp_v0->pos3d_x = *p;
        temp_v0_2 = (PLW *)Pull_work(0, 1, 1);
        if (temp_v0_2 == 0) {
            return;
        }
        temp_v0_2->move = (void (*)(PLW *))ad_item40;
        if (ad_item40_data1_double_tbl[arg0->routine_2] == ad_item40_data1_set_tbl[arg0->step].time) {
            temp_v0_2->unk_022 = 0xC;
        } else {
            temp_v0_2->unk_022 = 0x31;
        }
        temp_v0_2->model_id = temp_v0_2->unk_022;
        temp_v0_2->model = model_work + 0x40;
        temp_v0_2->unk_020 = 2;
        temp_v0_2->unk_021 = 1;
        temp_v0_2->unk_023 = 0;
        temp_v0_2->char_id = 0;
        temp_v0_2->vel_x = 0;
        temp_v0_2->vel_y = 0;
        temp_v0_2->acc_x = 0;
        temp_v0_2->timer = 0;
        p = (AdItem40Pos *)((u8 *)&ad_item40_data1_set_tbl[0].pos + arg0->step * 0x10);
        *(AdItem40Pos *)&temp_v0_2->pos3d_x = *p;
        arg0->step += 1;
        if (ad_item40_data1_set_tbl[arg0->step].time == 0x270F) {
            Push_work(arg0);
        }
        return;
    }
}

typedef struct {
    u32 time;
    f32 x;
    f32 y;
    f32 z;
} AdItem40Honou;
typedef struct {
    f32 u;
    f32 v;
} AdItem40UV;
typedef struct {
    s8 pad[0x100];
    f32 u;
    f32 v;
} PLW_UV;
extern AdItem40Honou *ad_item04_honou_tbl[];
extern AdItem40UV ad_item40_uv_honou[];
void ad_item40_02(PLW *arg0);
void ad_item40_02(PLW *arg0);
void ad_item40_02(PLW *arg0) {
    PLW_UV *uv = (PLW_UV *)arg0;
    s16 timer;
    s32 idx;

    switch (arg0->routine_0) {
    case 0:
        while ((u32)arg0->timer > ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
        }
        arg0->disp_flags |= 0x111;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        switch (arg0->unk_022) {
        case 0xB:
        case 0xC:
            arg0->disp_flags |= 0x4000;
            uv->u = 0.0f;
            uv->v = 0.0f;
            break;
        }
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        /* fallthrough */
    case 1:
        timer = arg0->timer + 1;
        arg0->timer = timer;
        if ((u32)timer >= ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->scale_x = ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].x + ((f32)(u32)(arg0->timer - ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step].x - ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].x) / (f32)(u32)(ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->scale_y = ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].y + ((f32)(u32)(arg0->timer - ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step].y - ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].y) / (f32)(u32)(ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->scale_z = ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].z + ((f32)(u32)(arg0->timer - ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step].z - ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].z) / (f32)(u32)(ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item04_honou_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->scale_x *= 10.0f;
        arg0->scale_y *= 10.0f;
        arg0->scale_z *= 10.0f;
        switch (arg0->unk_022) {
        case 11:
            switch (arg0->routine_2) {
            case 0:
                if (arg0->timer >= 5) {
                    arg0->routine_2 += 1;
                    uv->u = 0.375f;
                }
                break;
            }
            break;
        case 12:
            switch (arg0->routine_2) {
            case 0:
                if (arg0->timer >= 7) {
                    arg0->routine_2 += 1;
                }
                break;
            case 1:
                idx = ((arg0->timer - 7) / 3) & 7;
                uv->u = ad_item40_uv_honou[idx].u;
                uv->v = ad_item40_uv_honou[idx].v;
                break;
            }
            break;
        }
        break;
    }
}

typedef struct {
    u32 time;
    f32 scale[3];
    f32 pos[3];
} AdItem40Data2002;
extern AdItem40Data2002 ad_item40_data2002[];
void ad_item40_03(PLW *arg0);
void ad_item40_03(PLW *arg0);
void ad_item40_03(PLW *arg0) {
    s16 timer;

    switch (arg0->routine_0) {
    case 0:
        while ((u32)arg0->timer > ad_item40_data2002[arg0->step].time) {
            arg0->step += 1;
        }
        *(AdItem40Pos *)&arg0->unk_070 = *(AdItem40Pos *)&arg0->pos3d_x;
        arg0->disp_flags |= 0x111;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        /* fallthrough */
    case 1:
        timer = arg0->timer + 1;
        arg0->timer = timer;
        if ((u32)timer >= ad_item40_data2002[arg0->step].time) {
            arg0->step += 1;
            if (ad_item40_data2002[arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->unk_054 = ad_item40_data2002[arg0->step - 1].pos[0] + ((f32)(u32)(arg0->timer - ad_item40_data2002[arg0->step - 1].time) * ((ad_item40_data2002[arg0->step].pos[0] - ad_item40_data2002[arg0->step - 1].pos[0]) / (f32)(u32)(ad_item40_data2002[arg0->step].time - ad_item40_data2002[arg0->step - 1].time)));
        arg0->unk_058 = ad_item40_data2002[arg0->step - 1].pos[1] + ((f32)(u32)(arg0->timer - ad_item40_data2002[arg0->step - 1].time) * ((ad_item40_data2002[arg0->step].pos[1] - ad_item40_data2002[arg0->step - 1].pos[1]) / (f32)(u32)(ad_item40_data2002[arg0->step].time - ad_item40_data2002[arg0->step - 1].time)));
        arg0->unk_05C = ad_item40_data2002[arg0->step - 1].pos[2] + ((f32)(u32)(arg0->timer - ad_item40_data2002[arg0->step - 1].time) * ((ad_item40_data2002[arg0->step].pos[2] - ad_item40_data2002[arg0->step - 1].pos[2]) / (f32)(u32)(ad_item40_data2002[arg0->step].time - ad_item40_data2002[arg0->step - 1].time)));
        arg0->pos3d_x = arg0->unk_070 + arg0->unk_054;
        arg0->pos3d_y = arg0->unk_074 + arg0->unk_058;
        arg0->pos3d_z = arg0->unk_078 + arg0->unk_05C;
        arg0->scale_x = ad_item40_data2002[arg0->step - 1].scale[0] + ((f32)(u32)(arg0->timer - ad_item40_data2002[arg0->step - 1].time) * ((ad_item40_data2002[arg0->step].scale[0] - ad_item40_data2002[arg0->step - 1].scale[0]) / (f32)(u32)(ad_item40_data2002[arg0->step].time - ad_item40_data2002[arg0->step - 1].time)));
        arg0->scale_y = ad_item40_data2002[arg0->step - 1].scale[1] + ((f32)(u32)(arg0->timer - ad_item40_data2002[arg0->step - 1].time) * ((ad_item40_data2002[arg0->step].scale[1] - ad_item40_data2002[arg0->step - 1].scale[1]) / (f32)(u32)(ad_item40_data2002[arg0->step].time - ad_item40_data2002[arg0->step - 1].time)));
        arg0->scale_z = ad_item40_data2002[arg0->step - 1].scale[2] + ((f32)(u32)(arg0->timer - ad_item40_data2002[arg0->step - 1].time) * ((ad_item40_data2002[arg0->step].scale[2] - ad_item40_data2002[arg0->step - 1].scale[2]) / (f32)(u32)(ad_item40_data2002[arg0->step].time - ad_item40_data2002[arg0->step - 1].time)));
        arg0->scale_x *= 10.0f;
        arg0->scale_y *= 10.0f;
        arg0->scale_z *= 10.0f;
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        break;
    }
}

extern AdItem40SetTbl ad_item40_data1_set_tbl_00[];
void ad_item40_04(PLW *arg0);
void ad_item40_04(PLW *arg0);
void ad_item40_04(PLW *arg0) {
    PLW *temp_v0;
    AdItem40Pos *p;
    s32 var_s0;

    switch (arg0->routine_0) {
    case 0:
        p = (AdItem40Pos *)((u8 *)&ad_item40_data1_set_tbl_00[0].pos + (u8)arg0->unk_021 * 0x10);
        *(AdItem40Pos *)&arg0->pos3d_x = *p;
        arg0->scale_x = 1.0f;
        arg0->scale_y = 0.0f;
        arg0->scale_z = 1.0f;
        arg0->disp_flags |= 0x11;
        arg0->routine_0 += 1;
        arg0->timer = 0xA;
        arg0->disp_on = 1;
        arg0->scale_x *= 10.0f;
        arg0->scale_y *= 10.0f;
        arg0->scale_z *= 10.0f;
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        /* fallthrough */
    case 1:
        switch (arg0->routine_1) {
        case 0:
            if (ck_sec < ad_item40_data1_set_tbl_00[(u8)arg0->unk_021].time) {
                return;
            }
            arg0->routine_1 += 1;
            var_s0 = 0;
            do {
                temp_v0 = (PLW *)Pull_work(0, 1, 1);
                if (temp_v0 == 0) {
                    return;
                }
                temp_v0->move = (void (*)(PLW *))ad_item40;
                temp_v0->unk_022 = var_s0 + 6;
                temp_v0->model_id = temp_v0->unk_022;
                temp_v0->model = model_work + 0x40;
                temp_v0->unk_020 = 7;
                temp_v0->unk_021 = var_s0;
                temp_v0->unk_023 = 0;
                temp_v0->char_id = 0;
                temp_v0->vel_x = 0;
                temp_v0->vel_y = 0;
                temp_v0->acc_x = 0;
                temp_v0->timer = 0;
                *(AdItem40Pos *)&temp_v0->pos3d_x = ad_item40_data1_set_tbl_00[(u8)arg0->unk_021].pos;
                var_s0 += 1;
            } while (var_s0 < 5);
            break;
        case 1:
            if (--arg0->timer <= 0) {
                arg0->routine_1 += 1;
                arg0->timer = 0x14;
                arg0->scale_y = 0.7f;
                arg0->alpha = 1.0f;
                arg0->disp_flags |= 0x20;
            } else {
                arg0->scale_y += 0.07f;
            }
            arg0->scale_y *= 10.0f;
            break;
        case 2:
            if (--arg0->timer <= 0) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
            arg0->scale_y += 0.015000001f;
            arg0->alpha -= 0.05f;
            arg0->scale_y *= 10.0f;
            break;
        }
        break;
    }
}

typedef struct {
    u32 time;
    f32 x;
    f32 y;
    f32 z;
} AdItem40Data05_0;
typedef struct {
    u32 time;
    f32 a;
} AdItem40Data05_1;
typedef struct {
    s8 pad[0x100];
    f32 u;
    s32 v_bits;
} PLW_UV_ad_item40_05;
typedef union {
    AdItem40Data05_0 *t0;
    AdItem40Data05_1 *t1;
} AdItem40Data05Ptr;
extern AdItem40Data05Ptr ad_item40_data_tbl[];
void ad_item40_05(PLW *arg0);
void ad_item40_05(PLW *arg0);
void ad_item40_05(PLW *arg0) {
    PLW_UV_ad_item40_05 *uv = (PLW_UV_ad_item40_05 *)arg0;
    AdItem40Data05_0 *tbl0;
    AdItem40Data05_1 *tbl1;
    s16 timer;
    u8 idx;

    switch (arg0->routine_0) {
    case 0:
        if ((u8)arg0->unk_021 == 0) {
            tbl0 = ad_item40_data_tbl[(u8)arg0->unk_021].t0;
            arg0->color_r = tbl0->x;
            tbl0 = ad_item40_data_tbl[(u8)arg0->unk_021].t0;
            arg0->color_g = tbl0->y;
            tbl0 = ad_item40_data_tbl[(u8)arg0->unk_021].t0;
            arg0->color_b = tbl0->z;
            arg0->disp_flags |= 0x400;
            uv->u = 0.0f;
            uv->v_bits = 0;
            arg0->disp_flags |= 0x4000;
        } else {
            tbl1 = ad_item40_data_tbl[(u8)arg0->unk_021].t1;
            arg0->alpha = tbl1->a;
            arg0->disp_flags |= 0x21;
            arg0->pos3d_x = 0.0f;
            arg0->pos3d_y = -54.95f;
            arg0->pos3d_z = 0.0f;
            arg0->pos3d_x *= 10.0f;
            arg0->pos3d_y *= 10.0f;
            arg0->pos3d_z *= 10.0f;
        }
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        arg0->scale_x = 10.0f;
        arg0->scale_y = 10.0f;
        arg0->scale_z = 10.0f;
        arg0->disp_flags |= 0x10;
        arg0->timer = 0;
        return;
    case 1:
        idx = arg0->unk_021;
        if (idx == 0) {
            timer = arg0->timer + 1;
            arg0->timer = timer;
            if ((u32)timer >= ad_item40_data_tbl[idx].t0[arg0->step].time) {
                arg0->step += 1;
                if (ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step].time == 0x270F) {
                    arg0->disp_on = 0;
                    Push_work(arg0);
                    return;
                }
            }
            arg0->color_r = ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].x + ((f32)(u32)(arg0->timer - ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].time) * ((ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step].x - ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].x) / (f32)(u32)(ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step].time - ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].time)));
            arg0->color_g = ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].y + ((f32)(u32)(arg0->timer - ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].time) * ((ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step].y - ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].y) / (f32)(u32)(ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step].time - ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].time)));
            arg0->color_b = ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].z + ((f32)(u32)(arg0->timer - ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].time) * ((ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step].z - ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].z) / (f32)(u32)(ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step].time - ad_item40_data_tbl[(u8)arg0->unk_021].t0[arg0->step - 1].time)));
            uv->u += 0.001953125f;
            if (uv->u >= 1.0f) {
                uv->u -= 1.0f;
            }
        } else {
            timer = arg0->timer + 1;
            arg0->timer = timer;
            if ((u32)timer >= ad_item40_data_tbl[idx].t1[arg0->step].time) {
                arg0->step += 1;
                if (ad_item40_data_tbl[(u8)arg0->unk_021].t1[arg0->step].time == 0x270F) {
                    arg0->disp_on = 0;
                    Push_work(arg0);
                    return;
                }
            }
            arg0->alpha = ad_item40_data_tbl[(u8)arg0->unk_021].t1[arg0->step - 1].a + ((f32)(u32)(arg0->timer - ad_item40_data_tbl[(u8)arg0->unk_021].t1[arg0->step - 1].time) * ((ad_item40_data_tbl[(u8)arg0->unk_021].t1[arg0->step].a - ad_item40_data_tbl[(u8)arg0->unk_021].t1[arg0->step - 1].a) / (f32)(u32)(ad_item40_data_tbl[(u8)arg0->unk_021].t1[arg0->step].time - ad_item40_data_tbl[(u8)arg0->unk_021].t1[arg0->step - 1].time)));
        }
        break;
    }
}

extern AdItem40SetTbl *ad_item40_data1_hinoko[];
void ad_item40_06(PLW *arg0);
void ad_item40_06(PLW *arg0);
void ad_item40_06(PLW *arg0) {
    switch (arg0->routine_0) {
    case 0:
        if (ck_sec >= ad_item40_data1_hinoko[(u8)arg0->unk_021]->time) {
            *(AdItem40Pos *)&arg0->pos3d_x = ad_item40_data1_hinoko[(u8)arg0->unk_021]->pos;
            arg0->rot_z = 0.0f;
            arg0->disp_flags |= 0x1A1;
            arg0->timer = 0x28;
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
        if (ck_sec >= ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step].time == 0x270F) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->pos3d_x = ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].pos.x + ((f32)(u32)(ck_sec - ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step].pos.x - ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].pos.x) / (f32)(u32)(ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step].time - ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_y = ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].pos.y + ((f32)(u32)(ck_sec - ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step].pos.y - ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].pos.y) / (f32)(u32)(ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step].time - ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_z = ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].pos.z + ((f32)(u32)(ck_sec - ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step].pos.z - ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].pos.z) / (f32)(u32)(ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step].time - ad_item40_data1_hinoko[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        arg0->rot_z += 1.4f;
        switch (arg0->routine_1) {
        case 0:
            if (--arg0->timer <= 0) {
                arg0->timer = 0xA;
                arg0->routine_1 += 1;
            }
            break;
        case 1:
            if (--arg0->timer <= 0) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
            arg0->alpha -= 0.1f;
            break;
        }
        break;
    }
}

typedef struct {
    u32 time;
    f32 a;
    f32 b;
} AdItem40Data3;
typedef struct {
    u32 time;
    u8 unk_04[0x18];
} AdItem40Data2002_ad_item40_07;
extern AdItem40Data3 *ad_item40_data3_tbl[];
void ad_item40_07(PLW *arg0);
void ad_item40_07(PLW *arg0);
void ad_item40_07(PLW *arg0) {
    AdItem40Data3 *tbl;
    u8 *base;
    s16 timer;

    switch (arg0->routine_0) {
    case 0:
        *(AdItem40Pos *)&arg0->unk_070 = *(AdItem40Pos *)&arg0->pos3d_x;
        arg0->alpha = 1.0f;
        arg0->disp_flags |= 0x21;
        arg0->pos3d_x *= 10.0f;
        arg0->pos3d_y *= 10.0f;
        arg0->pos3d_z *= 10.0f;
        arg0->scale_x = 10.0f;
        arg0->scale_y = 10.0f;
        arg0->scale_z = 10.0f;
        arg0->disp_flags |= 0x10;
        arg0->routine_0 += 1;
        arg0->disp_on = 1;
        /* fallthrough */
    case 1:
        timer = arg0->timer + 1;
        arg0->timer = timer;
        if ((u32)timer >= ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step].time) {
            arg0->step += 1;
            if (ad_item40_data2002[arg0->step].time == 0x3B9AC9FF) {
                arg0->disp_on = 0;
                Push_work(arg0);
                return;
            }
        }
        arg0->unk_058 = ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].b + ((f32)(u32)(arg0->timer - ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step].b - ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].b) / (f32)(u32)(ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->alpha = ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].a + ((f32)(u32)(arg0->timer - ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time) * ((ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step].a - ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].a) / (f32)(u32)(ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step].time - ad_item40_data3_tbl[(u8)arg0->unk_021][arg0->step - 1].time)));
        arg0->pos3d_y = arg0->unk_074 + arg0->unk_058;
        arg0->pos3d_y *= 10.0f;
        break;
    }
}
