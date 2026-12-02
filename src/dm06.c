#include "common.h"
#include "plw.h"
void dm06_id05_move(PLW *wk); /* D16: a0 accesses fit PLW */
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
/* D16: data tables typed from asm load widths (try/scratch/d16/census2.py) and row strides; sizes from symbol_addrs */
extern f32 id05_pos[25][3];
#include "m2c.h"
void dm06_id09_move(PLW *wk);
void dm06_id11_move();
void dm06_id11_init();
void dm06_id10_init();
void dm06_id03_move();
void dm06_id03_init();
s32 Push_work();
void dm06_id02_move();
void dm06_id01_move();

extern void (*dm06_id_jmp__167[])();
static void dm06_mv();
extern void (*dm06_id00_jmp__180[2])();
extern void (*dm06_id01_jmp__201[2])();
extern void (*dm06_id02_jmp__216[2])();
extern void (*dm06_id03_jmp__231[2])();
extern void (*dm06_id04_jmp__244[2])();
extern void (*dm06_id05_jmp__272[2])();
extern void (*dm06_id09_jmp__348[2])();
extern void (*dm06_id0a_jmp__375[2])();
extern void (*dm06_id0b_jmp__401[2])();
extern void (*dm06_id0c_jmp__427[2])();
extern void (*dm06_id0d_jmp__486[2])();
extern void (*dm06_id0e_jmp__536[2])();
extern void (*dm06_id0f_jmp__553[2])();
extern void (*dm06_id10_jmp__570[2])();
extern void (*dm06_id11_jmp__598[2])();
extern u8 model_work[];
M2C_UNK rank_set_sub(s32, M2C_UNK);
extern u8 dm06_00_tbl[];
extern u8 dm06_time_tbl[];
void Dm06_set(PLW *wk);
void Dm06_set(PLW *wk) {
    s16 temp_a0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a1;
    s32 var_s0_2;
    u32 var_s0;
    u8 *var_s1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;

    var_s1 = (void *)dm06_00_tbl;
    var_s0 = 0;
    goto cond;
    {
body:
        temp_v0 = (void *) (Pull_work(0, 5, 1));
        M2C_FIELD(temp_v0, void (**)(), 0x10) = dm06_mv;
        M2C_FIELD(temp_v0, s8 *, 2) = 0;
        M2C_FIELD(temp_v0, u8 *, 7) = (u8) M2C_FIELD(var_s1, u8 *, 0);
        var_s0 += 1;
        M2C_FIELD(temp_v0, u16 *, 0x88) = M2C_FIELD(var_s1, u16 *, 0);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) M2C_FIELD(var_s1, s8 *, 2);
        M2C_FIELD(temp_v0, u8 *, 0x21) = (u8) M2C_FIELD(var_s1, u8 *, 3);
        temp_a0 = M2C_FIELD(var_s1, s16 *, 6);
        M2C_FIELD(temp_v0, s16 *, 0x1C) = temp_a0;
        M2C_FIELD(temp_v0, s16 *, 0xA6) = temp_a0;
        M2C_FIELD(temp_v0, s8 *, 0x23) = (s8) M2C_FIELD(var_s1, s8 *, 5);
        M2C_FIELD(temp_v0, s8 *, 0x22) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0xF);
        temp_v1 = *(s32 *)((u8 *)dm06_time_tbl + (M2C_FIELD(var_s1, s8 *, 4) * 4));
        var_s1 += 8;
        M2C_FIELD(temp_v0, s32 *, 0xA0) = temp_v1;
    }
cond:
    if (var_s0 < 0x37U) goto body;
    var_s0_2 = 0;
    do {
        temp_v0_2 = (void *) (Pull_work(0, 5, 1));
        M2C_FIELD(temp_v0_2, void (**)(), 0x10) = dm06_mv;
        M2C_FIELD(temp_v0_2, s8 *, 2) = 0;
        M2C_FIELD(temp_v0_2, s8 *, 0x23) = 4;
        var_a1 = var_s0_2 >> 3;
        if (var_s0_2 < 0) {
            var_a1 = (s32) (var_s0_2 + 7) >> 3;
        }
        M2C_FIELD(temp_v0_2, s8 *, 0x20) = (s8) var_a1;
        M2C_FIELD(temp_v0_2, u8 *, 0x21) = (u8) (var_s0_2 % 8);
        M2C_FIELD(temp_v0_2, s16 *, 0x1C) = (s16) ((var_a1 != 0) ? 0x28 : 0x2A);
        var_s0_2 += 1;
        M2C_FIELD(temp_v0_2, s16 *, 0x1C) += (M2C_FIELD(temp_v0_2, u8 *, 0x21) * 3);
        M2C_FIELD(temp_v0_2, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0_2, s32 *, 0x28) | 0x11);
    } while (var_s0_2 < 0x10);
    temp_v0_3 = (void *) (Pull_work(0, 5, 1));
    M2C_FIELD(temp_v0_3, void (**)(), 0x10) = dm06_mv;
    M2C_FIELD(temp_v0_3, s8 *, 2) = 0;
    M2C_FIELD(temp_v0_3, s8 *, 0x23) = 2;
    M2C_FIELD(temp_v0_3, s16 *, 0x1C) = 0x58;
    var_a0 = M2C_FIELD(&player_work[Sys->unk_03B[0xD6]], s32 *, 0x530);
    temp_v1 = var_a0 < 0;
    rank_set_sub(temp_v1 ? -var_a0 : var_a0, 7);
}

static void get_tbl_num_00168B70(void *arg0, s16 *arg1);
static void get_tbl_num_00168B70(void *arg0, s16 *arg1) {
    s16 *var_a1;
    s16 temp_a2;
    s32 var_a3;

    var_a1 = arg1;
    var_a3 = 0;
loop_1:
    temp_a2 = *var_a1;
    if ((temp_a2 != 0) && (temp_a2 != -1)) {
        var_a1 += 1;
        var_a3 += 1;
        goto loop_1;
    }
    if (var_a3 == 0) {
loop_5:
        goto loop_5;
    }
    M2C_FIELD(arg0, s16 *, 0xA4) = (s16) (var_a3 - 1);
}

static void get_seq_idx_00168BC0(void *arg0, s16 *arg1);
static void get_seq_idx_00168BC0(void *arg0, s16 *arg1) {
    s16 first;
    s16 now;
    s16 n;
    s32 i;

    first = arg1[0];
    now = ((s16 *)Sys)[7];
    if (now < first) {
        M2C_FIELD(arg0, s16 *, 0x1E) = first - M2C_FIELD(arg0, s16 *, 0xA6);
        n = ((s16 *)Sys)[7] - M2C_FIELD(arg0, s16 *, 0xA6);
        M2C_FIELD(arg0, s16 *, 0x1C) = n;
        M2C_FIELD(arg0, s8 *, 0x22) = 0;
        return;
    }
    n = M2C_FIELD(arg0, s16 *, 0xA4);
    for (i = 0; i < n; i++) {
        if (((s16 *)Sys)[7] >= arg1[i] && ((s16 *)Sys)[7] < arg1[i + 1]) {
            M2C_FIELD(arg0, s16 *, 0x1C) = now - arg1[i];
            M2C_FIELD(arg0, s16 *, 0x1E) = arg1[i + 1] - arg1[i];
            M2C_FIELD(arg0, s8 *, 0x22) = i + 1;
            return;
        }
    }
    M2C_FIELD(arg0, s8 *, 0x22) = n;
    M2C_FIELD(arg0, s16 *, 0x1E) = ((s16 *)Sys)[7];
    M2C_FIELD(arg0, s16 *, 0x1C) = ((s16 *)Sys)[7];
}

extern u8 dm06_pos_tbl[], dm06_ang_tbl[];
static void dm06_tbl_set(PLW *wk, s16 arg1);
static void dm06_tbl_set(PLW *wk, s16 arg1) {
    struct vec3 { f32 v[3]; };
    u32 temp_a2;
    u8 temp_a1_2;
    void *temp_a1;
    void *temp_v1;

    temp_a1 = (void *) (*((u32 *)((u8 *)dm06_pos_tbl + (((s8) M2C_FIELD(wk, s8 *, 0x20)) << 2))) + ((arg1 * 3) << 2));
    *(struct vec3 *)((u8 *)wk + 0x30) = *(struct vec3 *)((u8 *)temp_a1 + 0);
    temp_a1_2 = M2C_FIELD(wk, u8 *, 0x21);
    if (temp_a1_2 != 0xFF) {
        temp_a2 = (u32) ((arg1 * 3) << 2);
        temp_v1 = (void *) (*((u32 *)((u8 *)dm06_ang_tbl + ((temp_a1_2 & 0xFF) << 2))));
        temp_v1 = (void *) ((u32) temp_v1 + temp_a2);
        *(struct vec3 *)((u8 *)wk + 0x7C) = *(struct vec3 *)((u8 *)temp_v1 + 0);
        return;
    }
    M2C_FIELD(wk, u32 *, 0x7C) = 0;
    M2C_FIELD(wk, u32 *, 0x80) = 0;
    M2C_FIELD(wk, u32 *, 0x84) = 0;
}

static void dm06_pos_set(void *arg0);
static void dm06_pos_set(void *arg0) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    void * temp_t0;
    s32 temp_a1;
    s32 temp_v1_i;
    s8 temp_a2;
    void *temp_a3;
    void *temp_v1;

    temp_a1 = M2C_FIELD(arg0, s16 *, 0x1C);
    temp_v1_i = M2C_FIELD(arg0, s16 *, 0x1E);
    temp_t0 = *(void * *)(dm06_pos_tbl + (M2C_FIELD(arg0, s8 *, 0x20) * 4));
    temp_a2 = M2C_FIELD(arg0, s8 *, 0x22);
    temp_f1 = (f32) temp_a1 / (f32) temp_v1_i;
    temp_a3 = (void *) ((s32)temp_t0 + (temp_a2 * 0xC));
    temp_v1 = (void *) ((s32)temp_t0 + ((temp_a2 + 1) * 0xC));
    temp_f2 = M2C_FIELD(temp_a3, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (temp_f2 + (temp_f1 * (M2C_FIELD(temp_v1, f32 *, 0) - temp_f2)));
    temp_f2_2 = M2C_FIELD(temp_a3, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) (temp_f2_2 + (temp_f1 * (M2C_FIELD(temp_v1, f32 *, 4) - temp_f2_2)));
    temp_f2_3 = M2C_FIELD(temp_a3, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) (temp_f2_3 + (temp_f1 * (M2C_FIELD(temp_v1, f32 *, 8) - temp_f2_3)));
}

static void dm06_ang_set(void *arg0);
static void dm06_ang_set(void *arg0) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    void *temp_t1;
    s32 temp_a1;
    s32 temp_v1_i;
    s8 temp_a3;
    void *temp_t0;
    void *temp_a1_p;
    u8 ang_idx = M2C_FIELD(arg0, u8 *, 0x21);

    if (ang_idx != 0xFF) {
        temp_t1 = *(void **)(dm06_ang_tbl + ((ang_idx & 0xFF) * 4));
        temp_a3 = M2C_FIELD(arg0, s8 *, 0x22);
        temp_a1 = M2C_FIELD(arg0, s16 *, 0x1C);
        temp_v1_i = M2C_FIELD(arg0, s16 *, 0x1E);
        temp_t0 = (void *)((s32)temp_t1 + (temp_a3 * 0xC));
        temp_a1_p = (void *)((s32)temp_t1 + ((temp_a3 + 1) * 0xC));
        temp_f1 = (f32)temp_a1 / (f32)temp_v1_i;

        temp_f2 = M2C_FIELD(temp_t0, f32 *, 0);
        M2C_FIELD(arg0, f32 *, 0x7C) = (f32)(temp_f2 + (temp_f1 * (M2C_FIELD(temp_a1_p, f32 *, 0) - temp_f2)));
        temp_f2_2 = M2C_FIELD(temp_t0, f32 *, 4);
        M2C_FIELD(arg0, f32 *, 0x80) = (f32)(temp_f2_2 + (temp_f1 * (M2C_FIELD(temp_a1_p, f32 *, 4) - temp_f2_2)));
        temp_f2_3 = M2C_FIELD(temp_t0, f32 *, 8);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32)(temp_f2_3 + (temp_f1 * (M2C_FIELD(temp_a1_p, f32 *, 8) - temp_f2_3)));
    } else {
        M2C_FIELD(arg0, s32 *, 0x7C) = 0;
        M2C_FIELD(arg0, s32 *, 0x80) = 0;
        M2C_FIELD(arg0, s32 *, 0x84) = 0;
    }
}

static void dm06_scl_set(void *arg0);
static void dm06_scl_set(void *arg0) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    void * temp_t0;
    s32 temp_a1;
    s32 temp_v1_i;
    s8 temp_a2;
    void *temp_a3;
    void *temp_v1;

    temp_a1 = M2C_FIELD(arg0, s16 *, 0x1C);
    temp_v1_i = M2C_FIELD(arg0, s16 *, 0x1E);
    temp_t0 = *(void * *)(dm06_ang_tbl + (M2C_FIELD(arg0, u8 *, 0x21) * 4));
    temp_a2 = M2C_FIELD(arg0, s8 *, 0x22);
    temp_f1 = (f32) temp_a1 / (f32) temp_v1_i;
    temp_a3 = (void *) ((s32)temp_t0 + (temp_a2 * 0xC));
    temp_v1 = (void *) ((s32)temp_t0 + ((temp_a2 + 1) * 0xC));
    temp_f2 = M2C_FIELD(temp_a3, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (temp_f2 + (temp_f1 * (M2C_FIELD(temp_v1, f32 *, 0) - temp_f2)));
    temp_f2_2 = M2C_FIELD(temp_a3, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (temp_f2_2 + (temp_f1 * (M2C_FIELD(temp_v1, f32 *, 4) - temp_f2_2)));
    temp_f2_3 = M2C_FIELD(temp_a3, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x50) = (f32) (temp_f2_3 + (temp_f1 * (M2C_FIELD(temp_v1, f32 *, 8) - temp_f2_3)));
}

static void dm06_mv(PLW *wk) {
    s16 temp_v0;
    s8 temp_v1;

    temp_v0 = M2C_FIELD(Sys, s16 *, 0xE);
    if (temp_v0 < 0) {
        Push_work();
        return;
    }
    temp_v1 = wk->unk_023;
    if ((temp_v1 < 0xD) && (temp_v0 > 0x12C)) {
        Push_work();
        return;
    }
    dm06_id_jmp__167[temp_v1]();
}

void dm06_id00();
void dm06_id00(PLW *wk) {
    dm06_id00_jmp__180[wk->routine_0]();
}

void dm06_id00_init(PLW *arg0);
void dm06_id00_init(PLW *arg0) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= arg0->timer) {
        get_tbl_num_00168B70(arg0, (s16 *)arg0->cd);
        M2C_FIELD(arg0, s8 *, 2) = 1;
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        get_seq_idx_00168BC0(arg0, (s16 *)arg0->cd);
        dm06_pos_set(arg0);
        dm06_ang_set(arg0);
    }
}

void dm06_id00_move(PLW *wk);
void dm06_id00_move(PLW *wk) {
    s16 *t;
    if (M2C_FIELD(wk, s8 *, 5) == 0) {
        get_seq_idx_00168BC0(wk, (s16 *)wk->cd);
        dm06_pos_set(wk);
        dm06_ang_set(wk);
        wk->disp_on = 1;
        if (wk->timer == wk->timer2) {
            t = (s16 *)wk->cd;
            if (t[wk->unk_022 + 1] < 0) {
                wk->disp_on = 0;
            }
        }
    }
}

void dm06_id01();
void dm06_id01(PLW *wk) {
    dm06_id01_jmp__201[wk->routine_0]();
}

extern s32 a0;
void dm06_id01_init(s32 a0);
void dm06_id01_init(s32 a0) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= M2C_FIELD(a0, s16 *, 0x1C)) {
        M2C_FIELD(a0, s8 *, 2) = 1;
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        dm06_tbl_set((PLW *) a0, 0);
    }
}

void dm06_id01_move(PLW *wk) {

}

void dm06_id02();
void dm06_id02(PLW *wk) {
    dm06_id02_jmp__216[wk->routine_0]();
}

void dm06_id02_init();
void dm06_id02_init(PLW *wk) {
    s16 temp_a0;

    temp_a0 = M2C_FIELD(Sys, s16 *, 0xE);
    if (temp_a0 >= wk->timer) {
        sel_item00_set();
        wk->routine_0 += 1;
    }
}

void dm06_id02_move(PLW *wk) {
    Push_work();
}

void dm06_id03();
void dm06_id03(PLW *wk) {
    dm06_id03_jmp__231[wk->routine_0]();
}

void dm06_id03_init(PLW *wk) {

}

void dm06_id03_move(PLW *wk) {

}

void dm06_id04();
void dm06_id04(PLW *wk) {
    dm06_id04_jmp__244[wk->routine_0]();
}

extern u8 dm06_id04_posx__250[];
extern u8 dm06_id04_posy__249[];
void dm06_id04_init(PLW *wk);
void dm06_id04_init(PLW *wk) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        wk->disp_on = 1;
        wk->routine_0 += 1;
        if (wk->unk_020 == 0) {
            wk->pos3d_x = 3.0f;
            wk->pos3d_y = ((f32 *)dm06_id04_posy__249)[(u8)wk->unk_021];
            wk->pos3d_z = -5.0f;
            wk->timer2 = 0x43 - wk->timer;
            wk->timer = 0x43;
        } else {
            wk->pos3d_x = ((f32 *)dm06_id04_posx__250)[(u8)wk->unk_021];
            wk->pos3d_y = -2.0f;
            wk->pos3d_z = -5.0f;
            wk->timer2 = 0x41 - wk->timer;
            wk->timer = 0x41;
        }
        wk->scale_x = 1.0f;
        wk->scale_y = 1.0f;
        wk->scale_z = 1.0f;
        M2C_FIELD(wk, f32 *, 0x54) = -1.0f / (f32) wk->timer2;
        wk->model_id = wk->unk_020 + 0x3F;
        wk->model = model_work + 0x40;
    }
}

void dm06_id04_move(void *arg0, s16 arg1);
void dm06_id04_move(void *arg0, s16 arg1) {
    s16 temp_v1;
    s16 var_a1;

    var_a1 = arg1;
    if (M2C_FIELD(arg0, s8 *, 0x20) == 0) {
        M2C_FIELD(arg0, f32 *, 0x4C) = (f32) (M2C_FIELD(arg0, f32 *, 0x4C) + M2C_FIELD(arg0, f32 *, 0x54));
    } else {
        M2C_FIELD(arg0, f32 *, 0x48) = (f32) (M2C_FIELD(arg0, f32 *, 0x48) + M2C_FIELD(arg0, f32 *, 0x54));
    }
    temp_v1 = M2C_FIELD(arg0, s16 *, 0x1E) - 1;
    M2C_FIELD(arg0, s16 *, 0x1E) = temp_v1;
    if (((s16) temp_v1 < 0) || (var_a1 = M2C_FIELD(arg0, s16 *, 0x1C), var_a1 <= M2C_FIELD(Sys, s16 *, 0xE))) {
        Push_work(arg0);
    }
}

void dm06_id05();
void dm06_id05(PLW *wk) {
    dm06_id05_jmp__272[wk->routine_0]();
}

extern s16 mes_kind;
void dm06_id05_init(PLW *wk);
void dm06_id05_init(PLW *wk) {
    struct dm06_v3 { f32 a, b, c; };
    PLW *p;
    s8 k;
    s8 n;
    s32 add;

    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        if (Sys->unk_03B[0xD6] == 0) {
            p = player_work;
        } else {
            p = &player_work[1];
        }
        k = p->unk_518[0x15];
        add = 0;
        if (k == 1 || Sys->unk_03B[0x13] == 1) {
            if (wk->unk_023 != 5) {
                Push_work();
                return;
            }
        } else if (mes_kind != 0) {
            n = wk->unk_023;
            if (n == 8) {
                Push_work();
                return;
            }
            if (n != 5) {
                if (k == 2) {
                if (n == 7) {
                    Push_work();
                    return;
                }
                add = 2;
                wk->unk_020++;
            } else if (k == 3) {
                if (n == 6) {
                    Push_work();
                    return;
                }
                add = 3;
                wk->unk_020++;
            }
            } else if (wk->unk_020 != 2) {
                Push_work();
                return;
            }
        } else {
            n = wk->unk_023;
            if (n == 5) {
                Push_work();
                return;
            }
            if (n != 8) {
                if (k == 2) {
                    if (n == 7) {
                        Push_work();
                        return;
                    }
                } else if (k == 3) {
                    if (n == 6) {
                        Push_work();
                        return;
                    }
                }
            }
        }
        get_tbl_num_00168B70(wk, (s16 *)wk->cd);
        get_seq_idx_00168BC0(wk, (s16 *)wk->cd);
        wk->timer2 = ((s16 *)wk->cd)[(n = wk->unk_022)] - wk->timer;
        wk->timer = 0;
        wk->disp_on = 1;
        wk->routine_0++;
        wk->disp_flags &= ~0xE;
        wk->disp_flags |= 0x10;
        wk->model_id = wk->step + add;
        wk->model = model_work + 0x40;
        *(struct dm06_v3 *)&wk->pos3d_x = *(struct dm06_v3 *)id05_pos[wk->unk_020];
        dm06_scl_set(wk);
    }
}

void dm06_id05_move(PLW *wk) {
    s16 *cd;
    s32 t;
    s16 u;

    if (wk->routine_1 != 0) {
        return;
    }
    wk->timer++;
    get_seq_idx_00168BC0(wk, (s16 *)wk->cd);
    dm06_scl_set(wk);
    if (wk->timer < wk->timer2) {
        return;
    }
    wk->unk_022++;
    wk->timer = 0;
    cd = (s16 *)wk->cd;
    wk->timer2 = cd[wk->unk_022];
    t = wk->timer2;
    if (t == 0) {
        wk->routine_1++;
        return;
    }
    u = t;
    if (u < 0) {
        Push_work(wk);
        return;
    }
    wk->timer2 = u - cd[wk->unk_022 - 1];
}

void dm06_id09();
void dm06_id09(PLW *wk) {
    dm06_id09_jmp__348[wk->routine_0]();
}

void dm06_id09_init();
void dm06_id09_init(PLW *wk) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        wk->routine_0 += 1;
        wk->disp_on = 1;
        wk->disp_flags = (s32) (wk->disp_flags & ~0xE);
        wk->disp_flags = (s32) (wk->disp_flags | 0x4000);
        dm06_id09_move(wk);
    }
}

extern M2C_UNK time_tbl__359;
void dm06_id09_move(PLW *wk) {
    s16 temp_v1_2;
    s8 temp_a1;
    s8 temp_a1_2;
    u32 temp_v1;

    temp_a1 = wk->unk_020;
    if (temp_a1 != 4) {
        temp_v1 = *((u8 *)&time_tbl__359 + temp_a1);
        M2C_FIELD(wk, f32 *, 0x104) = 0.0625f * (f32) temp_v1;
        return;
    }
    temp_a1_2 = wk->routine_1;
    switch (temp_a1_2) {                            /* irregular */
    case 0:
        wk->timer = 0x14;
        wk->routine_1 += 1;
        break;
    case 1:
        temp_v1_2 = wk->timer - 1;
        wk->timer = temp_v1_2;
        if ((s16) temp_v1_2 < 0) {
            wk->disp_on ^= 1;
            wk->timer = 0x14;
        }
        break;
    }
}

void dm06_id0a();
void dm06_id0a(PLW *wk) {
    dm06_id0a_jmp__375[wk->routine_0]();
}

extern s16 mes_kind;
void dm06_id0a_init(PLW *arg0);
void dm06_id0a_init(PLW *arg0) {
    s8 temp_a2;

    if (Sys->unk_03B[0xC8] == 0) {
        Push_work();
        return;
    }
    if (M2C_FIELD(Sys, s16 *, 0xE) >= arg0->timer) {
        temp_a2 = M2C_FIELD(arg0, s8 *, 4) + 1;
        M2C_FIELD(arg0, s8 *, 4) = temp_a2;
        M2C_FIELD(arg0, s8 *, 2) = 1;
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) (M2C_FIELD(arg0, s32 *, 0x28) & ~0xE);
        if (mes_kind == 0) {
            M2C_FIELD(arg0, s8 *, 0x20) = (s8) (M2C_FIELD(arg0, s8 *, 0x20) + 1);
        }
        get_tbl_num_00168B70(arg0, (s16 *)arg0->cd);
        get_seq_idx_00168BC0(arg0, (s16 *)arg0->cd);
        dm06_pos_set(arg0);
    }
}

void dm06_id0a_move(PLW *wk);
void dm06_id0a_move(PLW *wk) {
    s16 *t;
    get_seq_idx_00168BC0(wk, (s16 *)wk->cd);
    dm06_pos_set(wk);
    if (M2C_FIELD(wk, s8 *, 0x23) != 0xC) {
        wk->disp_on = 1;
    }
    if (wk->timer == wk->timer2) {
        t = (s16 *)wk->cd;
        if (t[wk->unk_022 + 1] < 0) {
            wk->disp_on = 0;
        }
    }
}

void dm06_id0b();
void dm06_id0b(PLW *wk) {
    dm06_id0b_jmp__401[wk->routine_0]();
}

extern u8 model_work[];
void dm06_id0b_init();
void dm06_id0b_init(PLW *wk) {
    PLW *var_v1;

    if (Sys->unk_03B[0xC8] == 0) {
        Push_work();
        return;
    }
    dm06_id0a_init(wk);
    if ((M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) && (Sys->unk_03B[0xD5] != 0)) {
        if (Sys->unk_03B[0xD6] == 0) {
            var_v1 = player_work;
        } else {
            var_v1 = &player_work[1];
        }
        if (var_v1->unk_4B3[0x28] > 1) {
            wk->step = 0x45;
        } else {
            wk->step = wk->step + 1;
        }
        wk->model_id = (s16) (u8) wk->step;
        wk->model = model_work + 0x40;
    }
}

void dm06_id0c();
void dm06_id0c(PLW *wk) {
    dm06_id0c_jmp__427[wk->routine_0]();
}

s8 get_gp_pts(s8 arg0);
void dm06_id0c_init(PLW *wk);
void dm06_id0c_init(PLW *wk) {
    PLW *pl;
    s8 n;

    if (Sys->unk_03B[0xC8] == 0) {
        Push_work(wk);
        return;
    }
    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        wk->routine_0 += 1;
        wk->disp_on = 1;
        wk->disp_flags &= ~0xE;
        wk->disp_flags |= 0x4000;
        if (mes_kind == 0) {
            wk->unk_020 += 1;
        }
        get_tbl_num_00168B70(wk, (s16 *)wk->cd);
        get_seq_idx_00168BC0(wk, (s16 *)wk->cd);
        dm06_pos_set(wk);
        if (Sys->unk_03B[0xD5] == 0) {
            pl = &player_work[Sys->unk_03B[0xD6]];
            switch ((u8)wk->unk_021) {
            case 0:
                if (M2C_FIELD(pl, s32 *, 0x530) < 0) {
                    M2C_FIELD(wk, f32 *, 0x104) = 0.546875f;
                    break;
                }
                Push_work(wk);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                n = get_gp_pts((u8)wk->unk_021 - 1);
                if (n < 0) {
                    wk->disp_on = 0;
                    break;
                }
                M2C_FIELD(wk, f32 *, 0x104) = 0.0546875f * (f32)n;
                break;
            }
        } else {
            if (Sys->unk_03B[0xD6] == 0) {
                pl = player_work;
            } else {
                pl = &player_work[1];
            }
            switch ((u8)wk->unk_021) {
            case 0:
                if (pl->unk_4D2[9] < 100) {
                    wk->disp_on = 0;
                }
                M2C_FIELD(wk, f32 *, 0x104) = 0.0546875f * (f32)(s8)(pl->unk_4D2[9] / 100);
                break;
            case 1:
                if (pl->unk_4D2[9] < 10) {
                    wk->disp_on = 0;
                }
                M2C_FIELD(wk, f32 *, 0x104) = 0.0546875f * (f32)(s8)((pl->unk_4D2[9] % 100) / 10);
                break;
            case 2:
                M2C_FIELD(wk, f32 *, 0x104) = 0.0546875f * (f32)(s8)(pl->unk_4D2[9] % 10);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                Push_work(wk);
                break;
            }
        }
    }
}

void dm06_id0d();
void dm06_id0d(PLW *wk) {
    dm06_id0d_jmp__486[wk->routine_0]();
}

extern u8 id0d_pos_tbl__491[];
void dm06_id0d_init();
void dm06_id0d_init(void *arg0) {
    struct { s8 p[0x1c]; s16 v; } *fa_arg0_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_arg0_1E;
    struct { s8 p[0x28]; s32 v; } *fa_arg0_28;
    struct { s8 p[0x38]; f32 v; } *fa_arg0_38;
    struct { s8 p[0x54]; s32 v; } *fa_arg0_54;
    struct { s8 p[0x58]; s32 v; } *fa_arg0_58;
    struct { s8 p[0x2]; s8 v; } *fa_arg0_2;
    struct { s8 p[0x4]; s8 v; } *fa_arg0_4;
    fa_arg0_4 = (void *)arg0;
    fa_arg0_2 = (void *)arg0;
    fa_arg0_58 = (void *)arg0;
    fa_arg0_54 = (void *)arg0;
    fa_arg0_38 = (void *)arg0;
    fa_arg0_28 = (void *)arg0;
    fa_arg0_1E = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    if (M2C_FIELD(Sys, s16 *, 0xE) >= fa_arg0_1C->v) {
        fa_arg0_4->v = (s8) (fa_arg0_4->v + 1);
        fa_arg0_1C->v = 4;
        fa_arg0_1E->v = 0;
        fa_arg0_28->v = (s32) (fa_arg0_28->v & ~0xE);
        fa_arg0_28->v = (s32) (fa_arg0_28->v | 0x4001);
        fa_arg0_2->v = 1;
        fa_arg0_54->v = 0x3B800000;
        fa_arg0_58->v = 0x3B800000;
        fa_arg0_38->v = *(f32 *)(id0d_pos_tbl__491 + (M2C_FIELD(arg0, s8 *, 0x20) * 4));
    }
}

f32 flCos(f32);
f32 flSin(f32, s8);
void dm06_id0d_move(PLW *wk);
void dm06_id0d_move(PLW *wk) {
    s16 temp_v1;
    s16 temp_v1_2;
    s8 temp_a0;

    temp_a0 = wk->routine_1;
    switch (temp_a0) {                              /* irregular */
    case 0:
        M2C_FIELD(wk, f32 *, 0x100) = M2C_FIELD(wk, f32 *, 0x54) * (16.0f * flSin((3.1415927f * (f32) wk->timer2) / 180.0f, temp_a0));
        M2C_FIELD(wk, f32 *, 0x104) = M2C_FIELD(wk, f32 *, 0x58) * (16.0f * flCos((3.1415927f * (f32) wk->timer2) / 180.0f));
        wk->timer2 += 0x200;
        temp_v1 = wk->timer - 1;
        wk->timer = temp_v1;
        if ((s16) temp_v1 < 0) {
            wk->disp_on = 0;
            wk->routine_1 += 1;
            wk->timer = 0x10;
            break;
        }
        break;
    case 1:
        if (M2C_FIELD(Sys, s16 *, 0xE) >= 0x134) {
            wk->routine_1 = temp_a0 + 1;
        case 2:
            M2C_FIELD(wk, f32 *, 0x100) = M2C_FIELD(wk, f32 *, 0x54) * (16.0f * flSin((3.1415927f * (f32) wk->timer2) / 180.0f, temp_a0));
            M2C_FIELD(wk, f32 *, 0x104) = M2C_FIELD(wk, f32 *, 0x58) * (16.0f * flCos((3.1415927f * (f32) wk->timer2) / 180.0f));
            wk->timer2 += 0x200;
            if (!(Rnd() & 3)) {
                wk->disp_on = 1;
            } else {
                wk->disp_on = 0;
            }
            temp_v1_2 = wk->timer - 1;
            wk->timer = temp_v1_2;
            if ((s16) temp_v1_2 < 0) {
                wk->routine_1 += 1;
                wk->timer = 0;
                wk->disp_on = 1;
                break;
            }
        }
        break;
    case 3:
        M2C_FIELD(wk, f32 *, 0x100) = M2C_FIELD(wk, f32 *, 0x54) * (16.0f * flSin((3.1415927f * (f32) wk->timer2) / 180.0f, temp_a0));
        M2C_FIELD(wk, f32 *, 0x104) = M2C_FIELD(wk, f32 *, 0x58) * (16.0f * flCos((3.1415927f * (f32) wk->timer2) / 180.0f));
        wk->timer2 += 0x200;
        break;
    }
}

void dm06_id0e();
void dm06_id0e(PLW *wk) {
    dm06_id0e_jmp__536[wk->routine_0]();
}

void dm06_id0e_init();
void dm06_id0e_init(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x1e]; s16 v; } *fa_wk_1E;
    struct { s8 p[0x28]; s32 v; } *fa_wk_28;
    struct { s8 p[0x38]; s32 v; } *fa_wk_38;
    struct { s8 p[0x54]; s32 v; } *fa_wk_54;
    struct { s8 p[0x58]; s32 v; } *fa_wk_58;
    fa_wk_58 = (void *)wk;
    fa_wk_54 = (void *)wk;
    fa_wk_38 = (void *)wk;
    fa_wk_28 = (void *)wk;
    fa_wk_1E = (void *)wk;
    fa_wk_1C = (void *)wk;
    if (M2C_FIELD(Sys, s16 *, 0xE) >= fa_wk_1C->v) {
        wk->routine_0 += 1;
        fa_wk_1C->v = 0;
        fa_wk_1E->v = 0;
        fa_wk_28->v = (s32) (fa_wk_28->v & ~0xE);
        fa_wk_28->v = (s32) (fa_wk_28->v | 1);
        fa_wk_38->v = 0xC1200000;
        wk->disp_on = 1;
        fa_wk_58->v = 0x3D000000;
        fa_wk_54->v = 0x3DF00000;
    }
}

void dm06_id0e_move(void *arg0);
void dm06_id0e_move(void *arg0) {
    f32 flSin(f32);
    struct { s8 p[0x1e]; s16 v; } *fa_arg0_1E;
    struct { s8 p[0x34]; f32 v; } *fa_arg0_34;
    fa_arg0_34 = (void *)arg0;
    fa_arg0_1E = (void *)arg0;

    switch (M2C_FIELD(arg0, s8 *, 5)) {
    case 0:
        fa_arg0_34->v += M2C_FIELD(arg0, f32 *, 0x54);
        fa_arg0_34->v += (16.0f * flSin((3.1415927f * (f32) fa_arg0_1E->v) / 180.0f)) * M2C_FIELD(arg0, f32 *, 0x58);
        fa_arg0_1E->v += 0x200;
        return;
    default: break;
    }
}

void dm06_id0f();
void dm06_id0f(PLW *wk) {
    dm06_id0f_jmp__553[wk->routine_0]();
}

extern u8 dm06_id04_posy__249[];
void dm06_id0f_init(void *arg0);
void dm06_id0f_init(void *arg0) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= M2C_FIELD(arg0, s16 *, 0x1C)) {
        M2C_FIELD(arg0, s8 *, 2) = 1;
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s16 *, 0x1E) = 0x1E0;
        {
            f32 *p = (f32 *) (dm06_id04_posy__249 + 0xC);
            f32 denominator = (f32) M2C_FIELD(arg0, s16 *, 0x1E);
            f32 numerator = p[M2C_FIELD(arg0, s8 *, 0x20)];
            M2C_FIELD(arg0, f32 *, 0x54) = numerator / denominator;
        }
        {
            f32 *q = (f32 *) (dm06_id04_posy__249 + 0x1C);
            M2C_FIELD(arg0, f32 *, 0x38) = q[M2C_FIELD(arg0, s8 *, 0x20)];
        }
    }
}

typedef long long s64;
typedef unsigned long long u64;
#define M2C_MACROS_H
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)
#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)
#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)
void dm06_id0f_move();
void dm06_id0f_move(PLW *wk) {
    M2C_FIELD(wk, f32 *, 0x30) = (f32) (M2C_FIELD(wk, f32 *, 0x30) + M2C_FIELD(wk, f32 *, 0x54));  /* keep M2C_FIELD: member form swaps operand order */
}

void dm06_id10();
void dm06_id10(PLW *wk) {
    dm06_id10_jmp__570[wk->routine_0]();
}

void dm06_id10_init(PLW *wk) {
    dm06_id00_init(wk);
}

void dm06_id10_move(PLW *wk);
void dm06_id10_move(PLW *wk) {
    s16 *t;
    s8 temp_a1;

    get_seq_idx_00168BC0(wk, (s16 *)wk->cd);
    dm06_pos_set(wk);
    dm06_ang_set(wk);
    wk->disp_on = 1;
    if (wk->timer == wk->timer2) {
        t = (s16 *)wk->cd;
        if (t[wk->unk_022 + 1] < 0) {
            wk->disp_on = 0;
        }
    }
    temp_a1 = wk->routine_1;
    if (temp_a1 == 0) {
        if (M2C_FIELD(Sys, s16 *, 0xE) >= 0x3B) {
            wk->routine_1 = (s8) (temp_a1 + 1);
            M2C_FIELD(wk, s32 *, 0x54) = 0x3B5A7411;
            M2C_FIELD(wk, s32 *, 0x58) = 0x3CBF258C;
            M2C_FIELD(wk, s32 *, 0x5C) = 0x3D088889;
            M2C_FIELD(wk, s32 *, 0x90) = 0x1E;
            wk->disp_flags |= 0x400;
            M2C_FIELD(wk, s32 *, 0x6C) = 0x3F800000;
            M2C_FIELD(wk, s32 *, 0x68) = 0x3F800000;
            M2C_FIELD(wk, s32 *, 0x64) = 0x3F800000;
        }
    } else if ((s8) temp_a1 == 1) {
        s32 v = M2C_FIELD(wk, s32 *, 0x90) - 1;
        M2C_FIELD(wk, s32 *, 0x90) = v;
        if (v < 0) {
            wk->routine_1 = (s8) (wk->routine_1 + 1);
            return;
        }
        M2C_FIELD(wk, f32 *, 0x64) = M2C_FIELD(wk, f32 *, 0x64) - M2C_FIELD(wk, f32 *, 0x54);
        M2C_FIELD(wk, f32 *, 0x68) = M2C_FIELD(wk, f32 *, 0x68) - M2C_FIELD(wk, f32 *, 0x58);
        M2C_FIELD(wk, f32 *, 0x6C) = M2C_FIELD(wk, f32 *, 0x6C) - M2C_FIELD(wk, f32 *, 0x5C);
    }
}

void dm06_id11();
void dm06_id11(PLW *wk) {
    dm06_id11_jmp__598[wk->routine_0]();
}

void dm06_id11_init(PLW *wk) {

}

void dm06_id11_move(PLW *wk) {

}
