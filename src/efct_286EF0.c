#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
void free_set_00286F20();
void efct_set_00286F90();
void efct_ers_002873B0();
void efct_die_002873A0();

void efct24_set();
void efct24_set(PLW *arg0) {
    free_set_00286F20(arg0);
    efct_set_00286F90(arg0);
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void free_move_00287000(PLW *wk);
void free_set_00286F20(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)free_move_00287000;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
static void efct_move_00287090(PLW *wk);
void efct_set_00286F90(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)efct_move_00287090;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

extern void (*free_jmp_tbl__54_00393610[])();
static void free_move_00287000(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    wk->disp_flags = temp_v1->disp_flags;
    wk->unk_048 = temp_v1->unk_048;
    wk->unk_04C = temp_v1->unk_04C;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_v1, f32 *, 0x50);
    if (special_req_ck() == 0) {
        free_jmp_tbl__54_00393610[wk->unk_004](wk);
    }
}

extern void (*efct_jmp_tbl__61[])();
static void efct_move_00287090(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    wk->disp_flags = temp_v1->disp_flags;
    wk->unk_048 = temp_v1->unk_048;
    wk->unk_04C = temp_v1->unk_04C;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_v1, f32 *, 0x50);
    if (special_req_ck() == 0) {
        efct_jmp_tbl__61[wk->unk_004](wk);
    }
}

static void free_char_set_002873C0(PLW *wk);
void free_int_00287120(PLW *wk);
void free_int_00287120(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    free_char_set_002873C0(wk);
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

static void efct_char_set_00287440(PLW *wk);
void efct_int_002871D0(PLW *wk);
void efct_int_002871D0(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct_char_set_00287440(wk);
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
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void free_mov_00287280(void *arg0);
void free_mov_00287280(void *arg0) {
    struct pos3 { f32 x, y, z; };
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    if (M2C_FIELD(arg0, s8 *, 1) != M2C_FIELD(temp_s0, s8 *, 1)) {
        Push_work();
        return;
    }
    free_char_set_002873C0((PLW *)arg0);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(temp_s0, s8 *, 0xA4);
    *(struct pos3 *)((u8 *)arg0 + 0x3C) = *(struct pos3 *)((u8 *)temp_s0 + 0x3C);
    M2C_FIELD(arg0, s8 *, 0x24) = (s8) M2C_FIELD(temp_s0, s8 *, 0x24);
    M2C_FIELD(arg0, s8 *, 0x8B) = (s8) (M2C_FIELD(temp_s0, s8 *, 0x8B) - 1);
}

void efct_mov_00287310(void *arg0);
void efct_mov_00287310(void *arg0) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    if (M2C_FIELD(arg0, s8 *, 1) != M2C_FIELD(temp_s0, s8 *, 1)) {
        Push_work();
        return;
    }
    efct_char_set_00287440((PLW *)arg0);
    M2C_FIELD(arg0, s8 *, 0xA4) = (s8) M2C_FIELD(temp_s0, s8 *, 0xA4);
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_s0 + 0x3C); }
    M2C_FIELD(arg0, s8 *, 0x24) = (s8) M2C_FIELD(temp_s0, s8 *, 0x24);
    M2C_FIELD(arg0, s8 *, 0x8B) = (s8) (M2C_FIELD(temp_s0, s8 *, 0x8B) + 1);
}

void efct_die_002873A0(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_002873B0(wk);
}

void efct_ers_002873B0(PLW *wk) {
    Push_work();
}

static void free_char_set_002873C0(PLW *wk) {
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

static void efct_char_set_00287440(PLW *wk) {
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

static void pls24_move(void *arg0);
s32 pls24_set();
s32 pls24_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls24_move;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_08E = 0;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

extern void (*pls24_jmp_tbl__126[2])();
static void pls24_move(void *arg0) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg0, void **, 0x18);
    *(V4f *)((u8 *)arg0 + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) M2C_FIELD(temp_v1, s32 *, 0x28);
    *(V3f *)((u8 *)arg0 + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if (special_req_ck() == 0) {
        pls24_jmp_tbl__126[M2C_FIELD(arg0, s8 *, 0x20)](arg0);
    }
}
