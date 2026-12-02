#include "common.h"
#include "plw.h"
typedef struct { f32 x, y, z; } V3f;
extern void (*type00_jmp_tbl__133[])();
void type00_move_002875D0();
void ef_char_set(void *, void *, s32);
#include "m2c.h"

void type00_move_002875D0(void *arg0) {
    type00_jmp_tbl__133[M2C_FIELD(arg0, s8 *, 4)]();
}

void type00_int_002875F0(PLW *arg0) {
    u8 *temp_a3;
    u8 *temp_a1;
    PLW *temp_s0;

    temp_s0 = arg0->owner;
    temp_a3 = temp_s0->cd->anim;
    temp_a1 = temp_a3 + M2C_FIELD(temp_a3, s32 *, 0xC);
    arg0->routine_0++;
    arg0->disp_on = 1;
    arg0->cd = temp_s0->cd;
    arg0->unk_022 = 0;
    ef_char_set(arg0, temp_a1, 0x1C);
    *(V3f *)((u8 *)arg0 + 0x3C) = *(V3f *)((u8 *)temp_s0 + 0x3C);
    arg0->pos_y = (s16) (temp_s0->ground_y + 0x58);
    arg0->obj_prio = temp_s0->obj_prio;
    arg0->sort_prio = -1;
    M2C_FIELD(arg0, s8 *, 0xA5) = 1;
    arg0->disp_prio = (s16) temp_s0->disp_prio;
    arg0->dir = (s8) temp_s0->dir;
    M2C_FIELD(arg0, s8 *, 0xA9) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xA8) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xAB) = 0x20;
    M2C_FIELD(arg0, s8 *, 0xAA) = 0x20;
    arg0->blend_src = 4;
    arg0->blend_dst = 1;
}

void type00_mov_002876D0();
void type00_mov_002876D0(void *arg0) {
    ef_char_move();
    if (M2C_FIELD(arg0, s8 *, 0xB3) < 0) {
        M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    }
}

extern void (*type01_jmp_tbl__149[])();
void type01_move_00287710();
void type01_move_00287710(void *arg0) {
    type01_jmp_tbl__149[M2C_FIELD(arg0, s8 *, 4)]();
}

void type01_int_00287730(PLW *arg0) {
    u8 *temp_a3;
    u8 *temp_a1;
    PLW *temp_s0;

    temp_s0 = arg0->owner;
    temp_a3 = temp_s0->cd->anim;
    temp_a1 = temp_a3 + M2C_FIELD(temp_a3, s32 *, 0xC);
    arg0->routine_0++;
    arg0->routine_1 = 0;
    arg0->disp_on = 1;
    arg0->cd = temp_s0->cd;
    arg0->unk_022 = 0;
    ef_char_set(arg0, temp_a1, 0x1D);
    *(V3f *)((u8 *)arg0 + 0x3C) = *(V3f *)((u8 *)temp_s0 + 0x3C);
    arg0->obj_prio = temp_s0->obj_prio;
    arg0->sort_prio = -1;
    M2C_FIELD(arg0, s8 *, 0xA5) = 1;
    arg0->disp_prio = (s16) temp_s0->disp_prio;
    arg0->dir = (s8) temp_s0->dir;
    M2C_FIELD(arg0, s8 *, 0xA9) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xA8) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xAB) = 0x20;
    M2C_FIELD(arg0, s8 *, 0xAA) = 0x20;
    arg0->blend_src = 4;
    arg0->blend_dst = 1;
}

void type01_mov_00287800(PLW *arg0);
void type01_mov_00287800(PLW *arg0) {
    PLW *owner;
    s32 cond;
    u8 *temp_a1;
    u8 *anim;
    s32 eff_no;

    owner = arg0->owner;
    cond = (owner->routine_0 != 1);
    anim = owner->cd->anim;
    temp_a1 = anim + M2C_FIELD(anim, s32 *, 0xC);
    if (cond || owner->routine_1 != 0 || owner->routine_2 != 7) {
        arg0->routine_0++;
        arg0->routine_1 = 0;
        return;
    }
    *(V3f *)((u8 *)arg0 + 0x3C) = *(V3f *)((u8 *)owner + 0x3C);
    if (arg0->routine_1 == 0) {
        eff_no = owner->frame->eff_no;
        if (eff_no >= 0x15 && eff_no < 0x1B) {
            ef_char_move(arg0);
            return;
        }
        arg0->routine_1++;
        ef_char_set(arg0, temp_a1, 0x1E);
        return;
    }
    ef_char_move(arg0);
    if ((s8)arg0->frm_flags < 0) {
        arg0->routine_0++;
        arg0->routine_1 = 0;
    }
}
