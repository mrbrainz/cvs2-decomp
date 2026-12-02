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
        temp_v0->strength = (u8) arg0->strength;
        temp_v0->is_square = 0;
        temp_v0->owner = arg0;
        temp_v0->side = (s8) arg0->side;
        temp_v0->oricom_timer = (s16) arg0->oricom_timer;
        temp_v0->ratio = (u8) arg0->ratio;
        temp_v0->pl_slot = (s8) arg0->slot;
        temp_v0->char_id = (s8) arg0->char_id;
        temp_v0->work_status = WORK_STATUS_ACTIVE;
        temp_v0->obj_prio = 2;
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl06_move_jmp_tbl__44[2])();
static void pshl06_move();
static void pshl06_move(PLW *wk) {
    if (wk->owner->char_id != wk->char_id) {
        Push_hitck();
        return;
    }
    pshl06_move_jmp_tbl__44[wk->unk_020]();
}

extern void (*type00_move_jmp_tbl__52_00394500[])();
void type00_move_0029E750();
void type00_move_0029E750(PLW *wk) {
    type00_move_jmp_tbl__52_00394500[wk->routine_0]();
}

void type00_int_0029E770(PLW *wk);
void type00_int_0029E770(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->routine_0 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_146 = 0;
    wk->vital = 0;
    pshl_tbl_set((s32) wk, 0);
    wk->vital = 0xFF;
    wk->unk_154[0] = 0;
    wk->shl_kaesi_ok = 0;
    wk->shl_golf_ok = 0;
    temp_v1 = temp_s0->cd->anim;
    shell_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 8)], 0);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    temp_a1 = temp_s0->dir;
    wk->dir = temp_a1;
    wk->disp_flags = 0;
    wk->color_b_bits = 0x3F800000;
    wk->color_g_bits = 0x3F800000;
    wk->color_r_bits = 0x3F800000;
    wk->alpha = 1.0f;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->disp_on = 1;
    wk->unk_0A8[1] = 0;
    wk->unk_0A8[0] = 0;
    wk->unk_0A8[3] = 0;
    wk->unk_0A8[2] = 0;
    wk->blend_src = BLEND_SRCALPHA;
    wk->blend_dst = BLEND_ONE;
    type00_mov_0029E860(wk, temp_a1, 1);
}

void type00_mov_0029E860(PLW *wk) {
    type00_mov_jp__62[wk->routine_1]();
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
    wk->work_status = WORK_STATUS_ACTIVE;
    wk->vital = 0xFF;
    wk->routine_1 = 0;
}

void pshl06_die(PLW *wk) {
    wk->routine_0 += 1;
    wk->disp_on = 0;
}

void pshl06_ers(PLW *wk) {
    Push_hitck();
}
