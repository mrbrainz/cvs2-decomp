#include "common.h"
#include "plw.h"
void dm03_id05_init(PLW *wk); /* D16: a0 accesses fit PLW */
PLW *Pull_work(s32 parent, s32 kind, s32 mode); /* D16: object work (handler at PLW.move 0x10); pull.c returns it as void * */
/* D16: data tables typed from asm load widths (try/scratch/d16/census2.py) and row strides; sizes from symbol_addrs */
extern u16 stage_mdl_tbl__327[22];
#include "m2c.h"
void dm03_id0b_move(PLW *wk);
void dm03_id12_move(PLW *wk);
extern void (*dm03_id_jmp__168[])();
static void dm03_mv();

extern void (*dm03_id00_jmp__173[2])();
extern void (*dm03_id01_jmp__208[2])();
extern void (*dm03_id02_jmp__245[2])();
extern void (*dm03_id03_jmp__284[2])();
extern void (*dm03_id04_jmp__303[2])();
extern void (*dm03_id05_jmp__322[2])();
extern void (*dm03_id06_jmp__342[2])();
extern void (*dm03_id07_jmp__372[2])();
extern void (*dm03_id08_jmp__391[2])();
extern void (*dm03_id09_jmp__411[2])();
extern void (*dm03_id0a_jmp__429[2])();
extern void (*dm03_id0b_jmp__459[2])();
extern void (*dm03_id0c_jmp__480[2])();
extern void (*dm03_id0d_jmp__516[2])();
extern void (*dm03_id0e_jmp__554[2])();
extern void (*dm03_id0f_jmp__583[2])();
extern void (*dm03_id10_jmp__604[2])();
extern void (*dm03_id11_jmp__632[2])();
extern void (*dm03_id12_jmp__652[2])();
extern u8 dm03_00_tbl[];
extern u8 dm03_time_tbl[];
extern u8 model_work[];
void Dm03_set(PLW *wk);
void Dm03_set(PLW *wk) {
    struct Dm03Ent { u16 id; s8 a; u8 b; s8 t; s8 c; s16 d; };
    s32 i;
    struct Dm03Ent *ent;
    void *temp_v0;
    s16 temp_a0;

    sel_item00_set();
    ent = (struct Dm03Ent *)dm03_00_tbl;
    for (i = 0; (u32) i < 0x36U; i++) {
        temp_v0 = (void *) (Pull_work(0, 5, 1));
        if (temp_v0 == 0) {
            return;
        }
        M2C_FIELD(temp_v0, void (**)(), 0x10) = dm03_mv;
        M2C_FIELD(temp_v0, s8 *, 2) = 0;
        M2C_FIELD(temp_v0, u8 *, 7) = (u8) ent->id;
        M2C_FIELD(temp_v0, u16 *, 0x88) = ent->id;
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        M2C_FIELD(temp_v0, s8 *, 0x20) = ent->a;
        M2C_FIELD(temp_v0, u8 *, 0x21) = ent->b;
        temp_a0 = ent->d;
        M2C_FIELD(temp_v0, s16 *, 0x1C) = temp_a0;
        M2C_FIELD(temp_v0, s16 *, 0xA6) = temp_a0;
        M2C_FIELD(temp_v0, s8 *, 0x23) = ent->c;
        M2C_FIELD(temp_v0, s8 *, 0x22) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0xF);
        M2C_FIELD(temp_v0, s32 *, 0xA0) = ((s32 *)dm03_time_tbl)[ent->t];
        ent++;
    }
}

extern u8 model_work[];
void Dm03_set10(PLW *wk);
void Dm03_set10(PLW *wk) {
    s32 var_s0;
    s32 var_s1;
    void *temp_v0;

    var_s0 = 0;
    var_s1 = 0;
loop_1:
    temp_v0 = (void *) (Pull_work(0, 5, 1));
    if (temp_v0 == 0) return;
    {
        M2C_FIELD(temp_v0, void (**)(), 0x10) = dm03_mv;
        M2C_FIELD(temp_v0, s8 *, 2) = 0;
        M2C_FIELD(temp_v0, s8 *, 7) = (s8) (wk->slot + 0x63 + var_s1);
        var_s1 += 2;
        M2C_FIELD(temp_v0, s16 *, 0x88) = (s16) M2C_FIELD(temp_v0, s8 *, 7);
        M2C_FIELD(temp_v0, u8 **, 0x2C) = (u8 *) (model_work + 0x40);
        M2C_FIELD(temp_v0, s8 *, 0x23) = 0x10;
        M2C_FIELD(temp_v0, s8 *, 0x20) = var_s0;
        var_s0 += 1;
        M2C_FIELD(temp_v0, s8 *, 0x21) = (s8) wk->slot;
        M2C_FIELD(temp_v0, s32 *, 0x28) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x28) | 0x401);
        M2C_FIELD(temp_v0, s32 *, 0x6C) = 0x3F800000;
        M2C_FIELD(temp_v0, s32 *, 0x68) = 0x3F800000;
        M2C_FIELD(temp_v0, s32 *, 0x64) = 0x3F800000;
        if (var_s0 < 2) {
            goto loop_1;
        }
    }
}

static void get_tbl_num(void *arg0, s16 *arg1);
static void get_tbl_num(void *arg0, s16 *arg1) {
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

static void get_seq_idx(void *arg0, s16 *arg1);
static void get_seq_idx(void *arg0, s16 *arg1) {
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

extern u8 dm03_ang_tbl[];
extern u8 dm03_pos_tbl[];
static void dm03_tbl_set(PLW *wk, s16 arg1);
static void dm03_tbl_set(PLW *wk, s16 arg1) {
    struct vec3 { f32 v[3]; };
    u32 temp_a2;
    u8 temp_a1_2;
    void *temp_a1;
    void *temp_v1;

    temp_a1 = (void *) (*((u32 *)((u8 *)dm03_pos_tbl + (((s8) wk->unk_020) << 2))) + ((arg1 * 3) << 2));
    *(struct vec3 *)((u8 *)wk + 0x30) = *(struct vec3 *)((u8 *)temp_a1 + 0);
    temp_a1_2 = M2C_FIELD(wk, u8 *, 0x21);
    if (temp_a1_2 != 0xFF) {
        temp_a2 = (u32) ((arg1 * 3) << 2);
        temp_v1 = (void *) (*((u32 *)((u8 *)dm03_ang_tbl + ((temp_a1_2 & 0xFF) << 2))));
        temp_v1 = (void *) ((u32) temp_v1 + temp_a2);
        *(struct vec3 *)((u8 *)wk + 0x7C) = *(struct vec3 *)((u8 *)temp_v1 + 0);
        return;
    }
    M2C_FIELD(wk, u32 *, 0x7C) = 0;
    M2C_FIELD(wk, u32 *, 0x80) = 0;
    M2C_FIELD(wk, u32 *, 0x84) = 0;
}

static void dm03_pos_set(void *arg0);
static void dm03_pos_set(void *arg0) {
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
    temp_t0 = *(void * *)(dm03_pos_tbl + (M2C_FIELD(arg0, s8 *, 0x20) * 4));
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

static void dm03_ang_set(void *arg0);
static void dm03_ang_set(void *arg0) {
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
        temp_t1 = *(void **)(dm03_ang_tbl + ((ang_idx & 0xFF) * 4));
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

static void dm03_scl_set(void *arg0);
static void dm03_scl_set(void *arg0) {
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
    temp_t0 = *(void * *)(dm03_ang_tbl + (M2C_FIELD(arg0, u8 *, 0x21) * 4));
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

extern u8 dm03_alp_tbl[];
static void dm03_alp_set(void *arg0);
static void dm03_alp_set(void *arg0) {
    f32 temp_f3;
    s32 temp_a3;

    
    temp_a3 = (((s32 *)dm03_alp_tbl)[M2C_FIELD(arg0, s16 *, 0xA8)]);
    temp_f3 = *(f32 *)(temp_a3 + (M2C_FIELD(arg0, s8 *, 0x22) * 4));
    M2C_FIELD(arg0, f32 *, 0x60) = (f32) (temp_f3 + (((f32) M2C_FIELD(arg0, s16 *, 0x1C) / (f32) M2C_FIELD(arg0, s16 *, 0x1E)) * (*(f32 *)(temp_a3 + ((M2C_FIELD(arg0, s8 *, 0x22) + 1) * 4)) - temp_f3)));
}

static void dm03_mv(PLW *wk) {
    dm03_id_jmp__168[wk->unk_023]();
}

void dm03_id00();
void dm03_id00(PLW *wk) {
    dm03_id00_jmp__173[wk->routine_0]();
}

void dm03_id00_init(PLW *wk);
void dm03_id00_init(PLW *wk) {
    s8 m;

    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        m = Sys->unk_03B[0xB];
        if ((m == 1 || m == 3 || m == 7 || (m == 0 && Sys->unk_03B[0x13] == 1) || (m == 2 && Sys->unk_03B[0x13] == 1)) && wk->model_id == 5) {
            Push_work();
            return;
        }
        get_tbl_num(wk, (s16 *)wk->cd);
        wk->disp_on = 1;
        wk->routine_0 = (s8) (wk->routine_0 + 1);
        get_seq_idx(wk, (s16 *)wk->cd);
        dm03_pos_set(wk);
        dm03_ang_set(wk);
    }
}

void dm03_id00_move(PLW *wk);
void dm03_id00_move(PLW *wk) {
    s16 *t;
    if (wk->model_id == 5 && M2C_FIELD(Sys, s16 *, 0xE) > 0xAF) {
        Push_work();
        return;
    }
    get_seq_idx(wk, (s16 *)wk->cd);
    dm03_pos_set(wk);
    dm03_ang_set(wk);
    wk->disp_on = 1;
    if (wk->timer == wk->timer2) {
        t = (s16 *)wk->cd;
        if (t[wk->unk_022 + 1] < 0) {
            Push_work();
        }
    }
}

void dm03_id01();
void dm03_id01(PLW *wk) {
    dm03_id01_jmp__208[wk->routine_0]();
}

void dm03_id01_move(PLW *wk);
void dm03_id01_init(PLW *wk);
void dm03_id01_init(PLW *wk) {
    s8 temp_a1;

    if (M2C_FIELD(Sys, s16 *, 0xE) < wk->timer) {
        return;
    }
    temp_a1 = Sys->unk_03B[0xB];
    if (temp_a1 == 1 || temp_a1 == 3 || temp_a1 == 7 ||
        (temp_a1 == 0 && Sys->unk_03B[0x13] == 1) ||
        (temp_a1 == 2 && Sys->unk_03B[0x13] == 1)) {
        Push_work(wk);
        return;
    }
    wk->disp_on = 1;
    wk->routine_0 += 1;
    wk->routine_1 = 0;
    wk->disp_flags &= ~0xE;
    wk->disp_flags |= 0x4000;
    wk->timer = M2C_FIELD(Sys, s16 *, 0xE) - 0x1C;
    wk->timer2 = 0xB;
    dm03_id01_move(wk);
}

void dm03_id01_move(PLW *wk) {
    s16 temp_a3;
    s8 temp_a2;

    temp_a3 = M2C_FIELD(Sys, s16 *, 0xE);
    if (temp_a3 > 0x36) {
        Push_work();
        return;
    }
    temp_a2 = wk->routine_1;
    switch (temp_a2) {
    case 0:
        if (temp_a3 >= 0x27) {
            wk->routine_1 = temp_a2 + 1;
            M2C_FIELD(wk, f32 *, 0x104) = 0.5f;
            break;
        }
        wk->timer = temp_a3 - 0x1C;
        M2C_FIELD(wk, f32 *, 0x104) = (f32) (0.5f * ((f32) wk->timer / (f32) wk->timer2));
        break;
    case 1:
        if (temp_a3 & 4) {
            wk->disp_on = 0;
            break;
        }
        wk->disp_on = 1;
        break;
    }
}

void dm03_id02();
void dm03_id02(PLW *wk) {
    dm03_id02_jmp__245[wk->routine_0]();
}

void dm03_id02_init(PLW *wk);
void dm03_id02_init(PLW *wk) {
    s8 temp_a3;
    s16 temp_a1;

    if (M2C_FIELD(Sys, s16 *, 0xE) < wk->timer) {
        return;
    }
    temp_a3 = Sys->unk_03B[0xB];
    if (temp_a3 == 1 || temp_a3 == 3 || temp_a3 == 7 ||
        (temp_a3 == 0 && Sys->unk_03B[0x13] == 1) ||
        (temp_a3 == 2 && Sys->unk_03B[0x13] == 1)) {
        temp_a1 = wk->model_id;
        if (temp_a1 == 7 || temp_a1 == 8 || (u32) (temp_a1 - 0x67) < 2U) {
            Push_work(wk);
            return;
        }
    }
    wk->disp_on = 1;
    wk->routine_0 += 1;
    dm03_tbl_set(wk, 0);
}

void dm03_id02_move(PLW *wk);
void dm03_id02_move(PLW *wk) {
    s16 temp_a1;

    temp_a1 = wk->model_id;
    if (((temp_a1 == 7) || (temp_a1 == 8) || ((u32) (temp_a1 - 0x67) < 2U)) && (M2C_FIELD(Sys, s16 *, 0xE) > 0xAF)) {
        Push_work(wk);
        return;
    }
}

void dm03_id03();
void dm03_id03(PLW *wk) {
    dm03_id03_jmp__284[wk->routine_0]();
}

void dm03_id03_init(PLW *wk);
void dm03_id03_init(PLW *wk) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        get_tbl_num(wk, (s16 *)wk->cd);
        wk->disp_on = 1;
        wk->routine_0 = wk->routine_0 + 1;
        wk->disp_flags &= ~0xE;
        wk->disp_flags |= 0x10;
        get_seq_idx(wk, (s16 *)wk->cd);
        dm03_pos_set(wk);
        dm03_scl_set(wk);
    }
}

void dm03_id03_move(PLW *wk);
void dm03_id03_move(PLW *wk) {
    s16 *t;
    get_seq_idx(wk, (s16 *)wk->cd);
    dm03_pos_set(wk);
    dm03_scl_set(wk);
    wk->disp_on = 1;
    if (wk->timer == wk->timer2) {
        t = (s16 *)wk->cd;
        if (t[wk->unk_022 + 1] < 0) {
            Push_work();
        }
    }
}

void dm03_id04();
void dm03_id04(PLW *wk) {
    dm03_id04_jmp__303[wk->routine_0]();
}

void dm03_id04_init(PLW *wk);
void dm03_id04_init(PLW *wk) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        get_tbl_num(wk, (s16 *)wk->cd);
        wk->disp_on = 1;
        wk->routine_0 = (s8) (wk->routine_0 + 1);
        wk->disp_flags = (s32) (wk->disp_flags & ~0xE);
        wk->disp_flags = (s32) (wk->disp_flags | 0x30);
        get_seq_idx(wk, (s16 *)wk->cd);
        dm03_pos_set(wk);
        dm03_scl_set(wk);
        dm03_alp_set(wk);
    }
}

void dm03_id04_move(PLW *wk);
void dm03_id04_move(PLW *wk) {
    s16 *t;
    get_seq_idx(wk, (s16 *)wk->cd);
    dm03_pos_set(wk);
    dm03_scl_set(wk);
    dm03_alp_set(wk);
    wk->disp_on = 1;
    if (wk->timer == wk->timer2) {
        t = (s16 *)wk->cd;
        if (t[wk->unk_022 + 1] < 0) {
            Push_work(wk);
        }
    }
}

void dm03_id05();
void dm03_id05(PLW *wk) {
    dm03_id05_jmp__322[wk->routine_0]();
}

extern s8 stage_type;
void dm03_id05_init(PLW *wk) {
    s32 i;

    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        get_tbl_num(wk, (s16 *)wk->cd);
        wk->disp_on = 1;
        wk->routine_0 = (s8) (wk->routine_0 + 1);
        wk->disp_flags = (s32) (wk->disp_flags & ~0xE);
        wk->disp_flags = (s32) (wk->disp_flags | 0x20);
        *(s16 *)wk->unk_0A8 = (u8)wk->unk_021;
        i = (u16)(wk->step - 0x4E);
        wk->pos3d_z_bits = 0xC1700419;
        wk->model_id = stage_mdl_tbl__327[i * 0xB + stage_type];
        wk->model = model_work + 0x40;
        get_seq_idx(wk, (s16 *)wk->cd);
        dm03_alp_set(wk);
    }
}

void dm03_id05_move(PLW *wk);
void dm03_id05_move(PLW *wk) {
    s16 *t;
    get_seq_idx(wk, (s16 *)wk->cd);
    dm03_alp_set(wk);
    wk->disp_on = 1;
    if (wk->timer == wk->timer2) {
        t = (s16 *)wk->cd;
        if (t[wk->unk_022 + 1] < 0) {
            Push_work(wk);
        }
    }
}

void dm03_id06();
void dm03_id06(PLW *wk) {
    dm03_id06_jmp__342[wk->routine_0]();
}

extern s8 stage_type;
f32 flSin(f32);
extern f32 id06_uv_tbl__347[];
static void id06_uv_set(PLW *wk);
static void id06_uv_set(PLW *wk) {
    f32 *temp_a1;
    f32 *temp_v1;
    f32 temp_f3;
    s8 temp_a2;

    temp_a2 = wk->unk_022;
    temp_a1 = id06_uv_tbl__347 + temp_a2;
    temp_v1 = id06_uv_tbl__347 + (temp_a2 + 1);
    if (temp_a2 == 0) {
        wk->vel_x += 0x200;
        M2C_FIELD(wk, f32 *, 0x100) = (f32) (0.00390625f * (16.0f * flSin((3.1415927f * (f32) wk->vel_x) / 180.0f)));
        M2C_FIELD(wk, f32 *, 0x104) = 0.6640625f;
        wk->model_id = 0x62;
        wk->model = model_work + 0x40;
    } else {
        temp_f3 = *temp_a1;
        M2C_FIELD(wk, f32 *, 0x100) = (f32) (temp_f3 + (((f32) wk->timer / (f32) wk->timer2) * (*temp_v1 - temp_f3)));
        M2C_FIELD(wk, f32 *, 0x104) = (f32) (0.00390625f * (85.0f * (f32) ((s8) stage_type % 3)));
        wk->model_id = (stage_type / 3) + 0x5F;
        wk->model = model_work + 0x40;
    }
}

static void id06_uv_set(PLW *wk);
void dm03_id06_init(PLW *arg0);
void dm03_id06_init(PLW *arg0) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= arg0->timer) {
        get_tbl_num(arg0, (s16 *)arg0->cd);
        arg0->disp_on = 1;
        arg0->routine_0 = (s8) (arg0->routine_0 + 1);
        arg0->disp_flags = (s32) (arg0->disp_flags & ~0xE);
        arg0->disp_flags = (s32) (arg0->disp_flags | 0x4030);
        M2C_FIELD(arg0, s16 *, 0xA8) = 1;
        arg0->vel_x = 0;
        get_seq_idx(arg0, (s16 *)arg0->cd);
        dm03_pos_set(arg0);
        dm03_alp_set(arg0);
        id06_uv_set(arg0);
    }
}

void dm03_id06_move(PLW *wk);
void dm03_id06_move(PLW *wk) {
    s16 *t;
    s16 sv;
    get_seq_idx(wk, M2C_FIELD(wk, s16 **, 0xA0));
    dm03_pos_set(wk);
    dm03_alp_set(wk);
    id06_uv_set(wk);
    sv = *(u8 *)&wk->unk_021;
    wk->unk_021 = 11;
    dm03_scl_set(wk);
    wk->unk_021 = sv;
    wk->disp_on = 1;
    if (wk->timer == wk->timer2) {
        t = (s16 *)wk->cd;
        if (t[wk->unk_022 + 1] < 0) {
            Push_work(wk);
        }
    }
}

void dm03_id07();
void dm03_id07(PLW *wk) {
    dm03_id07_jmp__372[wk->routine_0]();
}

void dm03_id07_init(PLW *arg0);
void dm03_id07_init(PLW *arg0) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= arg0->timer) {
        get_tbl_num(arg0, (s16 *)arg0->cd);
        arg0->disp_on = 1;
        arg0->routine_0 = (s8) (arg0->routine_0 + 1);
        arg0->disp_flags = (s32) (arg0->disp_flags & ~0xE);
        arg0->disp_flags = (s32) (arg0->disp_flags | 0x20);
        M2C_FIELD(arg0, s16 *, 0xA8) = (s16) M2C_FIELD(arg0, u8 *, 0x21);
        get_seq_idx(arg0, (s16 *)arg0->cd);
        dm03_pos_set(arg0);
        dm03_alp_set(arg0);
    }
}

void dm03_id07_move(PLW *wk);
void dm03_id07_move(PLW *wk) {
    s16 *t;
    get_seq_idx(wk, (s16 *)wk->cd);
    dm03_pos_set(wk);
    dm03_alp_set(wk);
    wk->disp_on = 1;
    if (wk->timer == wk->timer2) {
        t = (s16 *)wk->cd;
        if (t[wk->unk_022 + 1] < 0) {
            Push_work(wk);
        }
    }
}

void dm03_id08();
void dm03_id08(PLW *wk) {
    dm03_id08_jmp__391[wk->routine_0]();
}

extern u8 id08_pos_tbl__396[];
void dm03_id08_init(PLW *wk);
void dm03_id08_init(PLW *wk) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        get_tbl_num(wk, (s16 *)wk->cd);
        wk->disp_on = 1;
        wk->routine_0 = (s8) (wk->routine_0 + 1);
        wk->disp_flags = (s32) (wk->disp_flags | 0x10);
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)wk + 0x30) = *(struct vec3 *)((u8 *)id08_pos_tbl__396 + wk->unk_020 * 0xC); }
        get_seq_idx(wk, (s16 *)wk->cd);
        dm03_ang_set(wk);
        {
            s16 s = M2C_FIELD(wk, u8 *, 0x21);
            wk->unk_021 = 7;
            dm03_scl_set(wk);
            wk->unk_021 = s;
        }
    }
}

void dm03_id08_move(PLW *wk);
void dm03_id08_move(PLW *wk) {
    s16 *t;
    s16 prev;
    get_seq_idx(wk, (s16 *)wk->cd);
    dm03_ang_set(wk);
    prev = *(u8 *)&wk->unk_021;
    wk->unk_021 = 7;
    dm03_scl_set(wk);
    wk->unk_021 = prev;
    wk->disp_on = 1;
    if (wk->timer == wk->timer2) {
        t = (s16 *)wk->cd;
        if (t[wk->unk_022 + 1] < 0) {
            Push_work();
        }
    }
}

void dm03_id09();
void dm03_id09(PLW *wk) {
    dm03_id09_jmp__411[wk->routine_0]();
}

extern s8 stage_type;
extern u8 model_work[];
extern u8 stage_mdl_no__416[];
void dm03_id09_move();
void dm03_id09_init();
void dm03_id09_init(PLW *wk) {
    s32 temp_a2;

    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        wk->disp_on = 1;
        wk->routine_0 += 1;
        temp_a2 = wk->disp_flags;
        wk->disp_flags = (s32) (temp_a2 & ~0xE);
        wk->model_id = (s16) *(stage_mdl_no__416 + stage_type);
        wk->model = (void *) (model_work + 0x40);
        dm03_id09_move();
    }
}

void dm03_id09_move();
void dm03_id09_move(PLW *wk) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= 0x14A) {
        Push_work();
    }
}

void dm03_id0a();
void dm03_id0a(PLW *wk) {
    dm03_id0a_jmp__429[wk->routine_0]();
}

void dm03_id0a_move(void *arg0);
void dm03_id0a_init(s32 a0);
void dm03_id0a_init(s32 a0) {
    PLW *wk = (void *)a0;
    f32 temp_f1;
    s16 temp_a1;
    s32 temp_a2;

    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        M2C_FIELD(a0, s8 *, 2) = 1;
        wk->routine_0 = (s8) (wk->routine_0 + 1);
        temp_a2 = wk->disp_flags;
        wk->disp_flags = (s32) (temp_a2 & ~0xE);
        wk->disp_flags = (s32) (wk->disp_flags | 0x4400);
        M2C_FIELD(a0, s32 *, 0x64) = 0x3F800000;
        M2C_FIELD(a0, s32 *, 0x68) = 0x3F800000;
        M2C_FIELD(a0, s32 *, 0x6C) = 0x3F800000;
        M2C_FIELD(a0, s16 *, 0x1E) = 0xA;
        wk->timer = (s16) (M2C_FIELD(Sys, s16 *, 0xE) - 0xF0);
        if (M2C_FIELD(a0, s8 *, 0x22) != 0) {
            M2C_FIELD(a0, s32 *, 0x34) = 0;
            M2C_FIELD(a0, s32 *, 0x30) = 0;
            M2C_FIELD(a0, s32 *, 0x38) = 0x3FA00000;
            wk->timer = 5;
        } else {
            wk->timer = 0xA;
        }
        temp_a1 = wk->timer;
        temp_f1 = 0.5f / (f32)(s16)(temp_a1 + (temp_a1 * (temp_a1 - 1)) / 2);
        M2C_FIELD(a0, f32 *, 0x70) = temp_f1;
        M2C_FIELD(a0, f32 *, 0x54) = (f32) (temp_f1 * (f32) wk->timer);
        M2C_FIELD(a0, f32 *, 0x70) = (f32) -M2C_FIELD(a0, f32 *, 0x70);
        dm03_id0a_move((void *) a0);
    }
}

void sel_spark_set(s32);
void dm03_id0a_move(void *arg0) {
    struct {
        s8 p0[5];
        s8 f5;
        s8 p6[0x16];
        s16 timer;
        s16 timer2;
        s8 p20[0x34];
        f32 f54;
        s8 p58[0xC];
        f32 f64, f68, f6C;
        f32 f70;
        s8 p74[0x90];
        f32 f104;
    } *w = arg0;
    f32 temp_f0;
    s16 temp_v1;
    s16 temp_v1_2;
    s8 temp_a1;

    temp_a1 = w->f5;
    switch (temp_a1) {
    case 0:
        temp_v1 = w->timer2 - 1;
        w->timer2 = temp_v1;
        if ((s16) temp_v1 <= 0) {
            w->f5 = (s8) (w->f5 + 1);
            w->timer = 0xA;
            return;
        }
        sel_spark_set((s32) arg0);
        w->f104 = (f32) (w->f104 - w->f54);
        w->f54 = (f32) (w->f54 + w->f70);
        return;
    case 1:
        temp_v1_2 = w->timer - 1;
        w->timer = temp_v1_2;
        if ((s16) temp_v1_2 < 0) {
            Push_work();
            return;
        }
        temp_f0 = 0.1f * (f32) w->timer;
        w->f64 = temp_f0;
        w->f6C = temp_f0;
        w->f68 = temp_f0;
        return;
    }
}

void dm03_id0b();
void dm03_id0b(PLW *wk) {
    dm03_id0b_jmp__459[wk->routine_0]();
}

void dm03_id0b_init();
void dm03_id0b_init(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    struct { s8 p[0x28]; s32 v; } *fa_wk_28;
    fa_wk_28 = (void *)wk;
    fa_wk_1C = (void *)wk;
    if (M2C_FIELD(Sys, s16 *, 0xE) >= fa_wk_1C->v) {
        wk->disp_on = 1;
        wk->routine_0 += 1;
        fa_wk_28->v = (s32) (fa_wk_28->v & ~0xE);
        fa_wk_1C->v = 1;
        CpSnd_cm_sd_Req(0x51, 8);
        dm03_id0b_move(wk);
    }
}

void dm03_id0b_move(PLW *wk) {
    s16 temp_a2;

    if (M2C_FIELD(Sys, s16 *, 0xE) >= 0xAF) {
        Push_work();
        return;
    }
    temp_a2 = wk->timer;
    if (temp_a2 > 0x13) {
        wk->model_id = (s16) (u8) wk->step;
        wk->model = model_work + 0x40;
        return;
    }
    wk->model_id = (u8) wk->step + temp_a2;
    wk->model = model_work + 0x40;
    wk->timer += 1;
}

void dm03_id0c();
void dm03_id0c(PLW *wk) {
    dm03_id0c_jmp__480[wk->routine_0]();
}

void dm03_id0c_init(PLW *wk);
void dm03_id0c_init(PLW *wk) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        s32 t;
        s64 q;
        s32 r;
        get_tbl_num(wk, (s16 *)wk->cd);
        wk->disp_on = 1;
        wk->routine_0 = (s8) (wk->routine_0 + 1);
        wk->disp_flags = (s32) (wk->disp_flags | 0x10);
        get_seq_idx(wk, (s16 *)wk->cd);
        dm03_pos_set(wk);
        if (wk->step >= 0x47) {
            wk->pos3d_z = wk->pos3d_z - 0.001f;
        } else {
            t = wk->unk_020 - 0xF;
            q = (s16)(t / 3);
            r = (s16)(t % 3);
            switch (r) {
            case 0:
                if (player_work[(s16)q].unk_518[0x15] == 1) {
                    wk->model_id = wk->unk_020 + 0x4A;
                    wk->model = model_work + 0x40;
                }
                break;
            case 1:
                if (player_work[(s16)q].unk_518[0x15] == 2) {
                    wk->model_id = wk->unk_020 + 0x4A;
                    wk->model = model_work + 0x40;
                }
                break;
            case 2:
                if (player_work[(s16)q].unk_518[0x15] == 1) {
                    wk->model_id = wk->unk_020 + 0x4A;
                    wk->model = model_work + 0x40;
                }
                break;
            }
        }
        dm03_ang_set(wk);
        {
            s16 s = M2C_FIELD(wk, u8 *, 0x21);
            wk->unk_021 = 2;
            dm03_scl_set(wk);
            wk->unk_021 = s;
        }
    }
}

void dm03_id0c_move(PLW *wk);
void dm03_id0c_move(PLW *wk) {
    s16 *t;
    s16 prev;
    get_seq_idx(wk, (s16 *)wk->cd);
    dm03_pos_set(wk);
    if (wk->step >= 0x47) {
        wk->pos3d_z -= 0.1f;
    }
    dm03_ang_set(wk);
    prev = *(u8 *)&wk->unk_021;
    wk->unk_021 = 2;
    dm03_scl_set(wk);
    wk->unk_021 = prev;
    wk->disp_on = 1;
    if (wk->timer == wk->timer2) {
        t = (s16 *)wk->cd;
        if (t[wk->unk_022 + 1] < 0) {
            Push_work();
        }
    }
}

void dm03_id0d();
void dm03_id0d(PLW *wk) {
    dm03_id0d_jmp__516[wk->routine_0]();
}

struct V3 { f32 x, y, z; };
extern u8 id11_pos0_tbl__521[];
extern u8 id11_pos1_tbl__522[];
void dm03_id0d_init(PLW *wk);
void dm03_id0d_init(PLW *wk) {
    s16 temp_a1;
    s32 temp_a2;
    s8 temp_a1_2;
    s8 temp_v1;

    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->timer = 0;
        wk->disp_flags &= ~0xE;
        wk->model_id = wk->unk_020 + ((u8) wk->unk_021 * 3 + 0x17);
        wk->model = model_work + 0x40;
        wk->disp_on = 0;
        temp_v1 = wk->unk_020;
        switch (temp_v1) {                          /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            wk->disp_on = 1;
            if (*(&player_work->unk_518[0x15] + ((u8) wk->unk_021 * 0x5D0)) == 1) {
                *(struct V3 *)&wk->pos3d_x = *(struct V3 *)id11_pos0_tbl__521;
                if ((u8) wk->unk_021 != 0) {
                    wk->pos3d_x = -wk->pos3d_x;
                    return;
                }
            }
            break;
        case 1:                                     /* switch 1 */
            temp_a1_2 = *(&player_work->unk_518[0x15] + ((u8) wk->unk_021 * 0x5D0));
            if (temp_a1_2 == 2) {
                *(struct V3 *)&wk->pos3d_x = *(struct V3 *)id11_pos1_tbl__522;
                if ((u8) wk->unk_021 != 0) {
                    wk->pos3d_x = -wk->pos3d_x;
                }
                wk->disp_on = 1;
                return;
            }
            if (temp_a1_2 == 3) {
                wk->disp_on = 1;
                return;
            }
            break;
        case 2:                                     /* switch 1 */
            if (*(&player_work->unk_518[0x15] + ((u8) wk->unk_021 * 0x5D0)) == 3) {
                wk->disp_on = 1;
                return;
            }
            break;
        default:                                    /* switch 1 */
            Push_work();
            break;
        }
    }
}

void dm03_id0d_move();
void dm03_id0d_move(PLW *wk) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= 0xB0) {
        Push_work();
    }
}

void dm03_id0e();
void dm03_id0e(PLW *wk) {
    dm03_id0e_jmp__554[wk->routine_0]();
}

extern u8 id0e_pos[];
void dm03_id0e_init(PLW *wk);
void dm03_id0e_init(PLW *wk) {
    struct { s8 p[0x30]; f32 v; } *fa_wk_30;
    struct { s8 p[0x34]; s64 v; } *fa_wk_34;
    void *temp_v1;

    fa_wk_34 = (void *)wk;
    fa_wk_30 = (void *)wk;
    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        wk->routine_0 += 1;
        wk->routine_1 = 0;
        wk->disp_on = 0;
        temp_v1 = (u8 *)id0e_pos + (stage_type * 0xC);
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)wk + 0x30) = *(struct vec3 *)((char *)temp_v1 + 0); }
        wk->timer2 = 0;
    }
}

void dm03_id0e_move(PLW *wk);
void dm03_id0e_move(PLW *wk)
{
  s16 temp_v1;
  s32 var_s0;
  s32 var_s1;
  void *temp_v0;
  if ((*((s16 *) (((s8 *) Sys) + 0xE))) >= 0x1E0)
  {
    Push_work();
    return;
  }
  temp_v1 = wk->timer2 - 1;
  wk->timer2 = temp_v1;
  if (((s16) temp_v1) < 0)
  {
    wk->disp_on ^= 1;
    if (wk->disp_on)
    {
      CpSnd_st_vo_Req(3);
      var_s0 = 0;
      var_s1 = 0;
      do
      {
        temp_v0 = (void *) Pull_work(0, 5, 1);
        *((void (**)()) (((s8 *) temp_v0) + 0x10)) = dm03_mv;
        *((s8 *) (((s8 *) temp_v0) + 0x23)) = 0xF;
        *((s32 *) (((s8 *) temp_v0) + 0x28)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0x28))) | 0x411);
        *((PLW **) (((s8 *) temp_v0) + 0x18)) = (PLW *) wk->owner;
        var_s0 += 1;
        *((s16 *) (((s8 *) temp_v0) + 0x88)) = (s16) (((u8) wk->step) + 1);
        *((u8 **) (((s8 *) temp_v0) + 0x2C)) = (u8 *) (model_work + 0x40);
        *((s16 *) (((s8 *) temp_v0) + 0x1C)) = var_s1;
        var_s1 += 0xC;
      }
      while (var_s0 < 2);
    }
    wk->timer2 = 0x18;
  }
}

void dm03_id0f();
void dm03_id0f(PLW *wk) {
    dm03_id0f_jmp__583[wk->routine_0]();
}

extern u8 id0e_pos[];
void dm03_id0f_init(PLW *wk);
void dm03_id0f_init(PLW *wk) {
    s16 temp_v1;
    void *temp_v1_2;

    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 < 0) {
        wk->routine_0 += 1;
        wk->disp_on = 1;
        temp_v1_2 = (u8 *)id0e_pos + (stage_type * 0xC);
        { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)wk + 0x30) = *(struct vec3 *)((char *)temp_v1_2 + 0); }
        wk->pos3d_z_bits = 0xC1500000;
        wk->color_r_bits = 0x3F800000;
        wk->color_g_bits = 0x3F800000;
        wk->color_b_bits = 0x3F800000;
        wk->scale_z_bits = 0;
        wk->scale_y = 0.0f;
        wk->scale_x = 0.0f;
        wk->timer = 0x18;
        wk->unk_054_bits = 0xBD2AAAAB;
        wk->unk_070_bits = 0x3DAAAAAB;
    }
}

void dm03_id0f_move(void *arg0);
void dm03_id0f_move(void *arg0) {
    struct {
        s8 p0[0x1C];
        s16 timer;
        s8 p1E[0x2A];
        f32 s0, s1, s2;
        f32 d0;
        s8 p58[0xC];
        f32 c0, c1, c2;
        f32 d1;
    } *w = arg0;
    if (M2C_FIELD(Sys, s16 *, 0xE) >= 0x1E0) {
        Push_work();
        return;
    }
    w->c0 += w->d0;
    w->c1 += w->d0;
    w->c2 += w->d0;
    w->s0 += w->d1;
    w->s1 += w->d1;
    w->s2 += w->d1;
    if (--w->timer < 0) {
        Push_work();
    }
}

void dm03_id10();
void dm03_id10(PLW *wk) {
    dm03_id10_jmp__604[wk->routine_0]();
}

void dm03_id10_move(PLW *wk);
typedef struct { f32 x, y, z; } id10_v3;
extern u8 pos_tbl__609[];
void dm03_id10_init(PLW *wk);
void dm03_id10_init(PLW *wk) {
    s16 temp_v1;
    s8 temp_a2;

    temp_a2 = wk->routine_0 + 1;
    wk->routine_0 = temp_a2;
    wk->disp_on = 1;
    wk->timer = 0x10;
    *(id10_v3 *)&wk->pos3d_x = *(id10_v3 *)pos_tbl__609;
    if (*(u8 *)&wk->unk_021 != 0) {
        wk->pos3d_x = -wk->pos3d_x;
    }
    if (wk->unk_020 != 0) {
        wk->color_b_bits = 0;
        wk->color_g_bits = 0;
        wk->color_r_bits = 0;
        temp_v1 = wk->timer;
        wk->unk_054 = 1.0f / (f32)(temp_v1 / 2);
    }
    dm03_id10_move(wk);
}

s32 fptodp(f32);
s32 _dpflt(s32, s32);
void dm03_id10_move(PLW *wk) {
    f32 *fwork = (f32 *)wk;

    if (--wk->timer < 0) {
        Push_work(wk);
        return;
    }

    if (((PLW *)fwork)->unk_020 != 0) {
        if (((PLW *)fwork)->timer == 8) {
            fwork[0x54 / sizeof(f32)] = -fwork[0x54 / sizeof(f32)];
        }
        fwork[0x64 / sizeof(f32)] += fwork[0x54 / sizeof(f32)];
        if (fwork[0x64 / sizeof(f32)] < 0.0) {
            *(s32 *)&fwork[0x64 / sizeof(f32)] = 0;
        }
        { f32 v = fwork[0x64 / sizeof(f32)]; fwork[0x6C / sizeof(f32)] = v; fwork[0x68 / sizeof(f32)] = v; }
    }
}

void dm03_id11();
void dm03_id11(PLW *wk) {
    dm03_id11_jmp__632[wk->routine_0]();
}

void dm03_id11_move(PLW *wk);
void dm03_id11_move(PLW *wk) {
    s8 temp_a2;
    s8 temp_a1;

    dm03_id00_move(wk);
    temp_a2 = wk->routine_1;
    if (temp_a2 == 0) {
        temp_a1 = wk->step;
        if (M2C_FIELD(Sys, s16 *, 0x16) & (1 << (s8)(temp_a1 - 0xF))) {
            wk->routine_1 = temp_a2 + 1;
            wk->unk_08F = 0x10;
        }
    } else {
        wk->disp_on = 0;
        if (--*(u8 *)&wk->unk_08F == 0) {
            wk->disp_on = 1;
            wk->routine_1 = 0;
        }
    }
}

void dm03_id12();
void dm03_id12(PLW *wk) {
    dm03_id12_jmp__652[wk->routine_0]();
}

void dm03_id12_init();
void dm03_id12_init(PLW *wk) {
    if (M2C_FIELD(Sys, s16 *, 0xE) >= wk->timer) {
        wk->routine_0 += 1;
        wk->disp_on = 1;
        wk->disp_flags = (s32) (wk->disp_flags & ~0xE);
        wk->disp_flags = (s32) (wk->disp_flags | 0x4000);
        dm03_id12_move(wk);
    }
}

extern M2C_UNK time_tbl__663;
void dm03_id12_move(PLW *wk) {
    s16 temp_v1_2;
    s8 temp_a1;
    s8 temp_a1_2;
    u32 temp_v1;

    temp_a1 = wk->unk_020;
    if (temp_a1 != 4) {
        temp_v1 = *((u8 *)&time_tbl__663 + temp_a1);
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
