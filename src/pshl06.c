#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_mov_jp__62[])();
void type00_mov_0029E860();
void pshl06_die();
void move_damg();
s32 Push_hitck();
void pshl06_ers();

static void pshl06_move();
s32 pshl06_set();
s32 pshl06_set(PLW *arg0) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_hitck(0, 0x80, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pshl06_move;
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

extern void (*pshl06_move_jmp_tbl__44[2])();
static void pshl06_move();
static void pshl06_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl06_move_jmp_tbl__44[wk->unk_020]();
}

extern void (*type00_move_jmp_tbl__52_00394500[])();
void type00_move_0029E750();
void type00_move_0029E750(PLW *wk) {
    type00_move_jmp_tbl__52_00394500[wk->unk_004]();
}

void type00_int_0029E770(PLW *wk);
void type00_int_0029E770(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    M2C_FIELD(wk, s16 *, 0x146) = 0;
    wk->unk_144 = 0;
    pshl_tbl_set((s32) wk, 0);
    wk->unk_144 = 0xFF;
    wk->unk_154[0] = 0;
    wk->unk_155 = 0;
    wk->unk_156 = 0;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_a1 = temp_s0->dir;
    wk->dir = temp_a1;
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
    type00_mov_0029E860(wk, temp_a1, 1);
}

void type00_mov_0029E860(PLW *wk) {
    type00_mov_jp__62[wk->unk_005]();
}

void move_free(void *arg0);
void move_free(void *arg0) {
    void *temp_a2;

    temp_a2 = M2C_FIELD(arg0, void **, 0x18);
    if ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 0) || (M2C_FIELD(temp_a2, s8 *, 6) != 8)) {
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 0) = 2;
        return;
    }
    if (M2C_FIELD(temp_a2, s8 *, 0xB0) == 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
        M2C_FIELD(arg0, s8 *, 2) = 0;
        M2C_FIELD(arg0, s8 *, 0) = 2;
        return;
    }
    { struct vec3 { f32 x, y, z; }; *(struct vec3 *)((char *)arg0 + 0x3C) = *(struct vec3 *)((char *)temp_a2 + 0x3C); }
}

void move_damg(PLW *wk) {
    wk->unk_000 = 1;
    wk->unk_144 = 0xFF;
    wk->unk_005 = 0;
}

void pshl06_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002 = 0;
}

void pshl06_ers(PLW *wk) {
    Push_hitck();
}
