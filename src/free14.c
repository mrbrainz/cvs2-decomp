#include "common.h"
#include "plw.h"
#include "m2c.h"
static void free14_ps_char_set(PLW *wk);
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
void free14_ers();
void free14_die();

static void free14_move(PLW *wk);
s32 efct14_set();
s32 efct14_set(void *arg0) {
    PLW *temp_v0;
    PLW *temp_v0_2;

    temp_v0_2 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0_2 != 0) {
        temp_v0_2->move = (void (*)(PLW *))free14_move;
        temp_v0_2->owner = arg0;
        temp_v0_2->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0_2->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0_2->unk_08E = 0;
        temp_v0_2->unk_020 = 0;
        temp_v0_2->unk_000 = 1;
    }
    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))free14_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 0;
        temp_v0->unk_020 = 1;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

static void free14_ps_move(PLW *wk);
void free14_ps_set();
void free14_ps_set(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v0;

    temp_s0 = wk->owner;
    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))free14_ps_move;
        temp_v0->owner = temp_s0;
        temp_v0->link = wk;
        temp_v0->unk_001 = (s8) temp_s0->unk_001;
        temp_v0->unk_08C = (s8) temp_s0->unk_548;
        temp_v0->unk_08E = 0;
        temp_v0->unk_000 = 1;
    }
}

extern void (*free14_jmp_tbl__53[])();
static void free14_move(PLW *wk) {
    PLW *temp_a1;

    temp_a1 = wk->owner;
    wk->unk_024 = (s8) temp_a1->unk_024;
    if (wk->unk_020 == 0) {
        wk->unk_08B = temp_a1->unk_08B - 1;
    } else {
        wk->unk_08B = temp_a1->unk_08B + 1;
    }
    wk->disp_flags = temp_a1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a1 + 0x48);
    wk->unk_048 *= 2.0f;
    wk->unk_04C *= 2.0f;
    if (special_req_ck() == 0) {
        free14_jmp_tbl__53[wk->unk_004](wk);
    }
}

extern void (*free14_ps_jmp_tbl__65[])();
static void free14_ps_move(PLW *wk) {
    PLW *temp_v1;
    PLW *temp_a1;

    temp_a1 = M2C_FIELD(wk, void **, 0x14);
    temp_v1 = M2C_FIELD(wk, void **, 0x18);
    wk->unk_024 = (s8) temp_a1->unk_024;
    wk->unk_08B = (s8) (temp_a1->unk_08B - 1);
    wk->disp_flags = (s32) temp_v1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    wk->unk_048 *= 2.0f;
    wk->unk_04C *= 2.0f;
    if (special_req_ck() == 0) {
        free14_ps_jmp_tbl__65[wk->unk_004](wk);
    }
}

static void free14_char_set(PLW *wk);
static void efct14_char_set(PLW *wk);
void free14_int(PLW *wk);
void free14_int(PLW *wk) {
    struct copyvec { f32 v[3]; };
    PLW *temp_s0;
    f32 x;
    f32 y;
    f32 z;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    if (wk->unk_020 == 0) {
        free14_char_set(wk);
    } else {
        efct14_char_set(wk);
    }

    *(struct copyvec *)((u8 *)wk + 0x3C) = *(struct copyvec *)((u8 *)temp_s0 + 0x3C);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    M2C_FIELD(wk, u8 *, 0x26) = 4;
    M2C_FIELD(wk, u8 *, 0x27) = 1;
}

void free14_ps_int(PLW *wk);
void free14_ps_int(PLW *wk) {
    PLW *temp_s1;
    PLW *temp_s2;

    temp_s1 = wk->owner;
    temp_s2 = wk->link;
    wk->unk_004 += 1;
    wk->cd = temp_s1->cd;
    wk->unk_022 = 0;
    free14_ps_char_set(wk);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s2->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s1->disp_prio;
    wk->dir = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void free14_mov(PLW *wk);
void free14_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_s0 = wk->owner;
    temp_a1 = wk->unk_001;
    if (temp_a1 != temp_s0->unk_001) {
        Push_work();
        return;
    }
    if (temp_s0->unk_004 >= 2) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    } else if (wk->unk_020 == 0) {
        free14_char_set(wk);
    } else {
        efct14_char_set(wk);
    }
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
}

void free14_ps_mov(PLW *wk);
void free14_ps_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_a1 = wk->unk_001;
    temp_s0 = wk->link;
    if (temp_a1 != wk->owner->unk_001) {
        Push_work();
        return;
    }
    if (temp_s0->unk_004 >= 2) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    } else {
        free14_ps_char_set(wk);
    }
    wk->dir = temp_s0->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
}

void free14_die(PLW *wk) {
    wk->unk_004 += 1;
    free14_ers(wk);
}

void free14_ers(PLW *wk) {
    Push_work();
}

static void free14_char_set(PLW *wk) {
    PLW *temp_a3;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 temp_v1;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->eff_no != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == (temp_v1 = temp_a3->frame->eff_no)) {
            if (temp_a3->unk_14E == 0) {
                ef_char_move();
            }
        } else {
            wk->unk_022 = (s8) temp_v1;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->eff_no);
        }
    } else {
        wk->unk_002 = 0;
        wk->unk_022 = 0;
    }
}

static void efct14_char_set(PLW *wk) {
    PLW *temp_a3;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 temp_v1;

    temp_a3 = wk->owner;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];
    if (temp_a3->frame->unk_13 != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == (temp_v1 = temp_a3->frame->unk_13)) {
            if (temp_a3->unk_14E == 0) {
                ef_char_move();
            }
        } else {
            wk->unk_022 = (s8) temp_v1;
            ef_char_set(wk, temp_a1, (s32) temp_a3->frame->unk_13);
        }
    } else {
        wk->unk_002 = 0;
        wk->unk_022 = 0;
    }
}

static void free14_ps_char_set(PLW *wk) {
    PLW *temp_a3;
    PLW *temp_t0;
    u8 *temp_a2;
    u8 *temp_a1;
    s8 current;
    u8 eff;

    temp_a3 = wk->owner;
    temp_t0 = wk->link;
    temp_a2 = temp_a3->cd->anim;
    temp_a1 = &temp_a2[M2C_FIELD(temp_a2, s32 *, 0xC)];

    if (temp_t0->frame->eff_no != 0) {
        wk->unk_002 = 1;
        current = wk->unk_022;
        eff = temp_t0->frame->eff_no;
        if (current == eff) {
            if (temp_a3->unk_14E == 0) {
                ef_char_move(wk);
            }
        } else {
            wk->unk_022 = temp_t0->frame->eff_no;
            ef_char_set(wk, temp_a1, (s32)temp_t0->frame->eff_no);
        }
    } else {
        wk->unk_002 = 0;
        wk->unk_022 = 0;
    }
}
