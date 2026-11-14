#include "common.h"
#include "plw.h"
#include "m2c.h"
void type03_mov(PLW *wk);
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_jmp_tbl__53[])();
void type00_move_0027D450();
void pls16_die();
s32 Push_work();
void pls16_ers();

static void pls16_move(PLW *wk);
s32 pls16_set();
s32 pls16_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls16_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->unk_000 = 1;
        temp_v0->unk_08E = 0;
    }
    return (s32) temp_v0;
}

extern void (*pls16_jmp_tbl__44[])();
static void pls16_move(PLW *wk) {
    s8 temp_a1;
    void *temp_a2;
    void *temp_a3;

    temp_a2 = M2C_FIELD(wk, void **, 0x18);
    temp_a1 = M2C_FIELD(wk, s8 *, 1);
    temp_a3 = M2C_FIELD(temp_a2, void **, 0x3B0);
    if (temp_a1 != M2C_FIELD(temp_a2, s8 *, 1)) {
        Push_work(wk);
        return;
    }
    M2C_FIELD(wk, f32 *, 0x60) = (f32) M2C_FIELD(temp_a2, f32 *, 0x60);
    M2C_FIELD(wk, s32 *, 0x28) = (s32) M2C_FIELD(temp_a2, s32 *, 0x28);
    M2C_FIELD(wk, s32 *, 0x28) = (s32) (M2C_FIELD(wk, s32 *, 0x28) | 0x20);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a2 + 0x48);
    M2C_FIELD(wk, s8 *, 0x24) = (s8) M2C_FIELD(temp_a2, s8 *, 0x24);
    M2C_FIELD(wk, s8 *, 0x8B) = (s8) (M2C_FIELD(temp_a2, s8 *, 0x8B) - 1);
    if (M2C_FIELD(temp_a3, u8 *, 0x1A4) == 0) {
        pls16_jmp_tbl__44[M2C_FIELD(wk, s8 *, 0x20)](wk);
    }
}

void type00_move_0027D450(PLW *wk) {
    type00_jmp_tbl__53[wk->unk_004]();
}

void type00_int_0027D470(PLW *wk);
void type00_int_0027D470(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

extern void (*type00_mov_tbl__63_003F0FB8[2])();
void type00_mov_0027D510(PLW *wk);
void type00_mov_0027D510(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    if ((temp_a2->unk_004 != 1) || (temp_a2->unk_005 != 0) || (temp_a1 = temp_a2->unk_006, (temp_a1 != 7))) {
        wk->unk_004 += 1;
        return;
    }
    type00_mov_tbl__63_003F0FB8[wk->unk_005]();
}

void ty00_m00_0027D580(PLW *wk);
void ty00_m00_0027D580(PLW *wk) {
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Position;

    PLW *temp_v0;

    temp_v0 = wk->owner;
    *(Position *)((u8 *)wk + 0x3C) = *(Position *)((u8 *)temp_v0 + 0x3C);
    ef_char_move(wk);
    if ((s8)wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

extern void (*type01_jmp_tbl__78[])();
void type01_move_0027D5E0();
void type01_move_0027D5E0(PLW *wk) {
    if ((u8) wk->unk_021 != 0) {
        wk->unk_024 = wk->owner->unk_024;
        wk->unk_08B = wk->owner->unk_08B + 1;
    }
    type01_jmp_tbl__78[wk->unk_004]();
}

void type01_int_0027D630(PLW *wk);
void type01_int_0027D630(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_a1;
    u8 *temp_a1_2;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_a1 = temp_s0->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 0xC)];
    if ((u8) wk->unk_021 == 0) {
        ef_char_set(wk, temp_a1_2, 3);
    } else {
        ef_char_set(wk, temp_a1_2, 2);
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

typedef struct {
    f32 x, y, z;
} V3f_local;
void type01_mov_0027D6F0(PLW *wk);
void type01_mov_0027D6F0(PLW *wk) {
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    if ((temp_a2->unk_004 != 1) || (temp_a2->unk_005 != 0) ||
        (temp_a1 = temp_a2->unk_006, temp_a1 != 7)) {
        wk->unk_004 += 1;
        return;
    }
    *(V3f_local *)((u8 *)wk + 0x3C) = *(V3f_local *)((u8 *)temp_a2 + 0x3C);
    ef_char_move(wk);
    if (M2C_FIELD(wk, s8 *, 0xB3) < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

extern void (*type02_jmp_tbl__103[])();
void type02_move_0027D790();
void type02_move_0027D790(PLW *wk) {
    if ((u8) wk->unk_021 != 0) {
        wk->unk_024 = wk->owner->unk_024;
        wk->unk_08B = wk->owner->unk_08B + 1;
    }
    type02_jmp_tbl__103[wk->unk_004]();
}

void type02_int_0027D7E0(PLW *wk);
void type02_int_0027D7E0(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_a1;
    u8 *temp_a1_2;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_a1 = temp_s0->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 0xC)];
    if ((u8) wk->unk_021 == 0) {
        ef_char_set(wk, temp_a1_2, 4);
    } else {
        ef_char_set(wk, temp_a1_2, 5);
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void type02_mov_0027D8A0(PLW *wk);
void type02_mov_0027D8A0(PLW *wk) {
    struct pos3 { f32 x, y, z; };
    PLW *temp_a2;
    s8 temp_a1;

    temp_a2 = wk->owner;
    if ((temp_a2->unk_004 != 1) || (temp_a2->unk_005 != 0) || (temp_a1 = temp_a2->unk_006, (temp_a1 != 7))) {
        wk->unk_004 += 1;
        return;
    }
    *(struct pos3 *)((u8 *)wk + 0x3C) = *(struct pos3 *)((u8 *)temp_a2 + 0x3C);
    ef_char_move(wk);
    if (*(s8 *)((u8 *)wk + 0xB3) < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

extern void (*type03_jmp_tbl__128[])();
void type03_move();
void type03_move(PLW *wk) {
    if ((u8) wk->unk_021 != 0) {
        wk->unk_024 = wk->owner->unk_024;
        wk->unk_08B = wk->owner->unk_08B + 1;
    }
    type03_jmp_tbl__128[wk->unk_004]();
}

void type03_int(PLW *wk);
void type03_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_a1;
    u8 *temp_a1_2;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_a1 = temp_s0->cd->anim;
    temp_a1_2 = &temp_a1[M2C_FIELD(temp_a1, s32 *, 0xC)];
    if ((u8) wk->unk_021 == 0) {
        ef_char_set(wk, temp_a1_2, 6);
    } else {
        ef_char_set(wk, temp_a1_2, 8);
    }
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
    type03_mov(wk);
}

extern void (*type03_mov_tbl__143[2])();
void type03_mov(PLW *wk) {
    PLW *temp_a2;
    u16 temp_a1;

    temp_a2 = wk->owner;
    if ((temp_a2->unk_004 != 1) || (temp_a2->unk_005 != 0) || (temp_a2->unk_006 != 8) || (temp_a1 = (u16) temp_a2->unk_200, (temp_a1 != 3))) {
        wk->unk_004 += 1;
        return;
    }
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a2->pos_fx_x;
    if (temp_a2->unk_14E == 0) {
        type03_mov_tbl__143[wk->unk_005](wk);
    }
}

void ty03_m00();
void ty03_m00(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s1 = wk->owner;
    ef_char_move();
    if (temp_s1->unk_3C0[0] != 0) {
        wk->unk_005 += 1;
        temp_a0 = temp_s1->cd->anim;
        temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 0xC)];
        if ((u8) wk->unk_021 == 0) {
            ef_char_set(wk, temp_a1, 7);
            return;
        }
        ef_char_set(wk, temp_a1, 9);
    }
}

void ty03_m01();
void ty03_m01(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

extern void (*type04_jmp_tbl__172[])();
void type04_move();
void type04_move(PLW *wk) {
    wk->unk_024 = wk->owner->unk_024;
    wk->unk_08B = wk->owner->unk_08B + 1;
    type04_jmp_tbl__172[wk->unk_004]();
}

void type04_mov();
void type04_int(PLW *wk);
void type04_int(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a2;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0xA);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_a2 = temp_s0->dir;
    wk->dir = temp_a2;
    wk->unk_002 = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_026 = 4;
    wk->unk_027 = 5;
    wk->timer = 0x1E;
    type04_mov(wk, 4, temp_a2, 1);
}

extern void (*type04_mov_tbl__182[2])();
void type04_mov(PLW *wk) {
    type04_mov_tbl__182[wk->unk_005]();
}

void ty04_m00(PLW *wk) {
    PLW *temp_a1;
    s16 temp_a1_2;

    temp_a1 = wk->owner;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_a1->pos_fx_x;
    wk->alpha -= 0.033333335f;
    temp_a1_2 = wk->timer;
    wk->timer = temp_a1_2 - 1;
    if (temp_a1_2 == 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

void pls16_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002 = 0;
}

void pls16_ers(PLW *wk) {
    Push_work();
}
