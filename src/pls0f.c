#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 Push_work();
void pls0f_ers();
void pls0f_die();

extern u8 aaSin_tbl[];
s32 aaSin();
s32 aaSin(s32 arg0) {
    return (((s32 *)aaSin_tbl)[((s32) (arg0 & 0xFF00) >> 8)]);
}

s32 aaCos();
s32 aaCos(s32 arg0) {
    return (((s32 *)aaSin_tbl)[((s32) ((arg0 + 0x4000) & 0xFF00) >> 8)]);
}

void free_set_00341BB0(void *arg0, s8 arg1);
void pls0f_set(void *arg0, s32 arg1);
void pls0f_set(void *arg0, s32 arg1) {
    switch (arg1 & 0xFF) {
    case 0:
        free_set_00341BB0(arg0, 0);
        break;
    default:
        break;
    }
}

static void pls0f_fr4_move(PLW *wk);
void free_set_00341BB0(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 2, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls0f_fr4_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;
extern s16 scroll_work[];
extern void (*pls0f_fr4_jmp_tbl__50[])();
static void pls0f_fr4_move(PLW *wk) {
    s32 temp_a1_2;
    PLW *temp_a1;

    temp_a1 = wk->owner;
    if (wk->unk_001 != temp_a1->unk_001) {
        Push_work(wk);
        return;
    }
    M2C_FIELD(wk, s8 *, 0x24) = 7;
    M2C_FIELD(wk, s8 *, 0x8B) = (s8) (M2C_FIELD(temp_a1, s8 *, 0x8B) - 1);
    M2C_FIELD(wk, s32 *, 0x28) = (s32) M2C_FIELD(temp_a1, s32 *, 0x28);
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_a1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_a1 + 0x48);
    M2C_FIELD(wk, s16 *, 0x3E) = (s16) scroll_work[0x3];
    temp_a1_2 = M2C_FIELD(temp_a1, s16 *, 0x20E) + 0x51;
    wk->pos_y = temp_a1_2 + scroll_work[0x2a] / 2;
    pls0f_fr4_jmp_tbl__50[M2C_FIELD(wk, s8 *, 4)](wk, temp_a1_2);
}

void pls0f_fr4_int();
void pls0f_fr4_int(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s1->cd;
    wk->dir = 0;
    temp_v1 = temp_s1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = (s16) temp_s1->disp_prio;
    wk->unk_002 = 1;
    wk->timer = 0xA;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 5;
}

void pls0f_fr4_mov();
void pls0f_fr4_mov(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    temp_v1 = fa_wk_1C->v;
    if (temp_v1 == 0) {
        if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
            wk->unk_004 += 1;
            wk->unk_002 = 0;
        }
    } else {
        fa_wk_1C->v = (s16) (temp_v1 - 1);
    }
}

void pls0f_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls0f_ers(PLW *wk) {
    Push_work();
}
