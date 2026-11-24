#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
void free_set_0028CF20();
void efct_set_0028D020();
extern void (*pls2a_ty00_tbl__106[])();
void type00_move_0028D4B0();
void efct_ers_0028DBF0();
void efct_die_0028DBE0();

void efct2a_set();
void efct2a_set(PLW *arg0) {
    free_set_0028CF20(arg0);
    efct_set_0028D020(arg0);
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void free_move_0028D090(PLW *wk);
void free_set_0028CF20(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)free_move_0028D090;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

static void pls2a_move(PLW *wk);
s32 pls2a_set();
s32 pls2a_set(PLW *arg0, s32 arg1, s32 arg2) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls2a_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_08E = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_021 = (s8) arg2;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

static void efct_move_0028D120(PLW *wk);
void efct_set_0028D020(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct_move_0028D120;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

extern void (*free_jmp_tbl__60[])();
static void free_move_0028D090(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    wk->disp_flags = temp_v1->disp_flags;
    wk->unk_048 = temp_v1->unk_048;
    wk->unk_04C = temp_v1->unk_04C;
    wk->unk_050 = (f32) temp_v1->unk_050;
    if (special_req_ck() == 0) {
        free_jmp_tbl__60[wk->unk_004](wk);
    }
}

extern void (*efct_jmp_tbl__67[])();
static void efct_move_0028D120(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    wk->disp_flags = temp_v1->disp_flags;
    wk->unk_048 = temp_v1->unk_048;
    wk->unk_04C = temp_v1->unk_04C;
    wk->unk_050 = (f32) temp_v1->unk_050;
    if (special_req_ck() == 0) {
        efct_jmp_tbl__67[wk->unk_004](wk);
    }
}

static void free_char_set_0028DC00(PLW *wk);
void free_int_0028D1B0(PLW *wk);
void free_int_0028D1B0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    free_char_set_0028DC00(wk);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_024 = temp_s0->unk_024;
    wk->unk_08B = -1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

static void efct_char_set_0028DC80(PLW *wk);
void efct_int_0028D260(PLW *wk);
void efct_int_0028D260(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct_char_set_0028DC80(wk);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_024 = temp_s0->unk_024;
    wk->unk_08B = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = 0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->disp_flags |= 0x400;
    wk->scale_x_bits = 0x3F000000;
    wk->scale_y_bits = 0x3F000000;
    wk->scale_z_bits = 0x3F000000;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void free_mov_0028D320(void *arg0);
void free_mov_0028D320(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    if (M2C_FIELD(arg0, s8 *, 1) != M2C_FIELD(temp_s0, s8 *, 1)) {
        Push_work();
        return;
    }
    free_char_set_0028DC00((PLW *)arg0);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(temp_s0, s8 *, 0xA4);
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_s0 + 0x3C); }
    M2C_FIELD(arg0, s8 *, 0x24) = (s8) M2C_FIELD(temp_s0, s8 *, 0x24);
    M2C_FIELD(arg0, s8 *, 0x8B) = (s8) (M2C_FIELD(temp_s0, s8 *, 0x8B) - 1);
}

void efct_mov_0028D3B0(void *arg0);
void efct_mov_0028D3B0(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    if (M2C_FIELD(arg0, s8 *, 1) != M2C_FIELD(temp_s0, s8 *, 1)) {
        Push_work();
        return;
    }
    efct_char_set_0028DC80((PLW *)arg0);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(temp_s0, s8 *, 0xA4);
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_s0 + 0x3C); }
    M2C_FIELD(arg0, s8 *, 0x24) = (s8) M2C_FIELD(temp_s0, s8 *, 0x24);
    M2C_FIELD(arg0, s8 *, 0x8B) = (s8) (M2C_FIELD(temp_s0, s8 *, 0x8B) + 1);
}

extern void (*pls2a_jmp_tbl__96[])();
static void pls2a_move(PLW *wk) {
    PLW *temp_a2;
    PLW *temp_a3;
    s8 temp_a1;

    temp_a2 = wk->owner;
    temp_a1 = wk->unk_001;
    temp_a3 = temp_a2->opp;
    if ((temp_a1 != temp_a2->unk_001) || ((u8) temp_a2->unk_190[2] != 0)) {
        Push_work(wk);
        return;
    }
    if ((u8) temp_a3->unk_1A3[1] == 0) {
        pls2a_jmp_tbl__96[wk->unk_020](wk);
    }
}

void type00_move_0028D4B0(PLW *wk) {
    pls2a_ty00_tbl__106[wk->unk_004]();
}

void type00_int_0028D4D0(PLW *wk);
void type00_int_0028D4D0(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x37);
    wk->unk_048 = temp_s0->unk_048;
    wk->unk_04C = temp_s0->unk_04C;
    wk->unk_050 = (f32) temp_s0->unk_050;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->unk_024 = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 5;
}

void type00_mov_0028D5D0();
void type00_mov_0028D5D0(PLW *wk) {
    ef_char_move();
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

extern void (*pls2a_ty01_tbl__122[])();
void type01_move_0028D610();
void type01_move_0028D610(PLW *wk) {
    pls2a_ty01_tbl__122[wk->unk_004]();
}

void type01_int_0028D630(PLW *wk) {
    struct { s16 x, y; } ofs[7] = {
        {0x26, 0x1E}, {0x2C, 0x10}, {0x18, 0x1A}, {0x18, 0x1A},
        {0x05, 0x2E}, {0x0E, 0x26}, {0x04, 0x27}
    };
    s16 chr[7] = {0x38, 0x38, 0x38, 0x39, 0x39, 0x3A, 0x39};
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], chr[(u8)wk->unk_021]);
    wk->unk_048 = temp_s0->unk_048;
    wk->unk_04C = temp_s0->unk_04C;
    wk->unk_050 = temp_s0->unk_050;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->unk_024 = 2;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    if (wk->dir == 0) {
        wk->pos_x -= ofs[(u8)wk->unk_021].x;
    } else {
        wk->pos_x += ofs[(u8)wk->unk_021].x;
    }
    wk->pos_y += ofs[(u8)wk->unk_021].y;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

extern void (*pls2a_ty02_tbl__139[])();
void type02_move_0028D7F0();
void type02_move_0028D7F0(PLW *wk) {
    pls2a_ty02_tbl__139[wk->unk_004]();
}

extern s16 scroll_work[];
void type02_int_0028D810(PLW *wk);
void type02_int_0028D810(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x3D);
    wk->unk_048 = temp_s0->unk_048;
    wk->unk_04C = temp_s0->unk_04C;
    wk->unk_050 = (f32) temp_s0->unk_050;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->unk_024 = 4;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = 0;
    wk->unk_002 = 1;
    wk->unk_048 = 64.0f;
    wk->unk_04C = 32.0f;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->pos_x = scroll_work[0x3] - 0xE0;
    wk->pos_y = scroll_work[0x5] + 0xE0;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 5;
}

void type02_mov_0028D940();
void type02_mov_0028D940(PLW *wk) {
    if ((u8) wk->owner->unk_189[1] == 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

extern void (*pls2a_ty03_tbl__155[])();
void type03_move_0028D970();
void type03_move_0028D970(PLW *wk) {
    pls2a_ty03_tbl__155[wk->unk_004]();
}

extern u8 type03_tbl__160[];
void type03_int_0028D990(PLW *wk);
void type03_int_0028D990(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x3E);
    wk->unk_048 = temp_s0->unk_048;
    wk->unk_04C = temp_s0->unk_04C;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_s0, f32 *, 0x50);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_s0 + 0x60);
    wk->disp_flags = temp_s0->disp_flags;
    wk->unk_024 = 2;
    wk->unk_0A5[0] = 1;
    M2C_FIELD(wk, s16 *, 0xA6) = M2C_FIELD(temp_s0, s16 *, 0xA6);
    wk->dir = temp_s1->dir;
    wk->unk_002 = 1;
    wk->unk_048 = temp_s0->unk_048;
    wk->unk_04C = temp_s0->unk_04C;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s1->pos_fx_x;
    if (temp_s1->dir == 0) {
        wk->pos_x += (s16)(temp_s0->unk_048 * (f32) *(s16 *)(type03_tbl__160 + temp_s1->unk_001 * 4));
    } else {
        wk->pos_x -= (s16)(temp_s0->unk_048 * (f32) *(s16 *)(type03_tbl__160 + temp_s1->unk_001 * 4));
    }
    wk->pos_y += (s16)(temp_s0->unk_04C * (f32) ((s16 *)&type03_tbl__160[2])[temp_s1->unk_001 * 2]);
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void type03_mov_0028DB70();
void type03_mov_0028DB70(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner->opp;
    ef_char_move();
    if (wk->frm_03 != 0) {
        temp_s0->frm_time = 0x20;
    }
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

void efct_die_0028DBE0(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_0028DBF0(wk);
}

void efct_ers_0028DBF0(PLW *wk) {
    Push_work();
}

static void free_char_set_0028DC00(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a1;
    u8 *temp_a3;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->cd->anim;
    temp_a1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 0xC)];
    if (temp_a2->frame->eff_no != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == temp_a2->frame->eff_no) {
            ef_char_move();
            return;
        }
        wk->unk_022 = (s8) temp_a2->frame->eff_no;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->eff_no);
        return;
    }
    wk->unk_002 = 0;
    wk->unk_022 = 0;
}

static void efct_char_set_0028DC80(PLW *wk) {
    PLW *temp_a2;
    u8 *temp_a1;
    u8 *temp_a3;

    temp_a2 = wk->owner;
    temp_a3 = temp_a2->cd->anim;
    temp_a1 = &temp_a3[M2C_FIELD(temp_a3, s32 *, 0xC)];
    if (temp_a2->frame->unk_13 != 0) {
        wk->unk_002 = 1;
        if (wk->unk_022 == temp_a2->frame->unk_13) {
            ef_char_move();
            return;
        }
        wk->unk_022 = (s8) temp_a2->frame->unk_13;
        ef_char_set(wk, temp_a1, (s32) temp_a2->frame->unk_13);
        return;
    }
    wk->unk_002 = 0;
    wk->unk_022 = 0;
}
