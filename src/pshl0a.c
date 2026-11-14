#include "common.h"
#include "plw.h"
#include "m2c.h"
void pshl0a_mov(void *arg0);
typedef struct { f32 x, y, z; } V3f;
void pshl0a_die();
s32 Push_hitck();
void pshl0a_ers();

static void pshl0a_move();
s32 pshl0a_set();
s32 pshl0a_set(PLW *arg0) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl0a_move;
        temp_v0->unk_020 = 0;
        temp_v0->unk_021 = 0;
        temp_v0->unk_142 = (u8) arg0->unk_142;
        temp_v0->unk_08E = 0;
        temp_v0->owner = arg0;
        temp_v0->unk_0AF = (s8) arg0->unk_0AF;
        temp_v0->unk_15A = (s16) arg0->unk_15A;
        temp_v0->unk_15C = (u8) arg0->unk_15C;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl0a_move_jmp_tbl__44[])();
static void pshl0a_move();
static void pshl0a_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0a_move_jmp_tbl__44[wk->unk_004]();
}

void pshl0a_int(PLW *wk);
void pshl0a_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    M2C_FIELD(wk, s16 *, 0x146) = 0;
    wk->unk_144 = 0;
    pshl_tbl_set((s32) wk, 0);
    wk->unk_154[0] = 0;
    wk->unk_155 = 0;
    wk->unk_156 = 0;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->disp_flags = 0;
    wk->scale_z = 0x3F800000;
    wk->scale_y = 0x3F800000;
    wk->scale_x = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0;
    wk->unk_0A8[0] = 0;
    wk->unk_0A8[3] = 0;
    wk->unk_0A8[2] = 0;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
    pshl0a_mov(wk);
}

void pshl0a_mov(void *arg0) {
    void *temp_a3;

    temp_a3 = M2C_FIELD(arg0, void **, 0x18);
    if ((M2C_FIELD(temp_a3, s8 *, 4) != 1) || (M2C_FIELD(temp_a3, s8 *, 5) != 0) || (M2C_FIELD(temp_a3, s8 *, 6) != 7)) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 0) = 2;
        return;
    }
    if (M2C_FIELD(temp_a3, s8 *, 0xB0) != 1) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 0) = 2;
        return;
    }
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_a3 + 0x3C); }
}

void pshl0a_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002 = 0;
}

void pshl0a_ers(PLW *wk) {
    Push_hitck();
}
