#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void pls1e_die();
s32 Push_work();
void pls1e_ers();

void pls1e_move();
s32 pls1e_set();
s32 pls1e_set(PLW *arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))pls1e_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) arg0->unk_001;
        temp_v0->unk_08C = (s8) arg0->unk_548;
        temp_v0->unk_08E = 0;
        temp_v0->unk_020 = (s8) arg1;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = (s8) arg0->unk_024;
        temp_v0->unk_08B = -1;
    }
    return (s32) temp_v0;
}

extern void (*pls1e_jmp_tbl__44[])();
void pls1e_move();
void pls1e_move(PLW *wk) {
    if (wk->unk_001 != wk->owner->unk_001) {
        Push_work();
        return;
    }
    pls1e_jmp_tbl__44[wk->unk_020]();
}

INCLUDE_ASM("asm/nonmatchings/pls1e", type00_move_002831F0);

INCLUDE_ASM("asm/nonmatchings/pls1e", type00_int_00283270);

INCLUDE_ASM("asm/nonmatchings/pls1e", type00_mov_00283360);

INCLUDE_ASM("asm/nonmatchings/pls1e", ty00_m00_00283440);

void ty00_m01_002834D0();
void ty00_m01_002834D0(PLW *wk) {
    if ((s8) wk->owner->unk_3C4 != 0) {
        wk->unk_005 += 1;
        wk->timer = 0x28;
    }
}

void ty00_m02_00283500();
void ty00_m02_00283500(PLW *wk) {
    PLW *temp_a1;
    s16 temp_a1_2;

    temp_a1 = wk->owner;
    M2C_FIELD(wk, f32 *, 0x48) = (f32) (M2C_FIELD(wk, f32 *, 0x48) - (M2C_FIELD(temp_a1, f32 *, 0x48) / 40.0f)); /* keep M2C_FIELD */
    M2C_FIELD(wk, f32 *, 0x4C) = (f32) (M2C_FIELD(wk, f32 *, 0x4C) - (M2C_FIELD(temp_a1, f32 *, 0x4C) / 40.0f)); /* keep M2C_FIELD */
    temp_a1_2 = wk->timer;
    wk->timer = (s16) (temp_a1_2 - 1);
    if (temp_a1_2 == 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

extern void (*type01_jmp_tbl__98[])();
void type01_move_00283560();
void type01_move_00283560(PLW *wk) {
    if ((u8) wk->owner->opp->unk_1A4 == 0) {
        type01_jmp_tbl__98[wk->unk_004]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1e", type01_int_002835B0);

INCLUDE_ASM("asm/nonmatchings/pls1e", type01_mov_002836C0);

void ty01_m00_00283770();
void ty01_m00_00283770(PLW *wk) {
    if ((s8) wk->owner->unk_3C4 != 0) {
        wk->unk_005 += 1;
        wk->timer = 0x28;
    }
}

void ty01_m01_002837A0();
void ty01_m01_002837A0(PLW *wk) {
    s16 temp_a1;

    wk->unk_048 = (f32) (wk->unk_048 + ((wk->owner->unk_048 / 40.0f) / 2.0f));
    wk->alpha = (f32) (wk->alpha - 0.025f);
    temp_a1 = wk->timer;
    wk->timer = (s16) (temp_a1 - 1);
    if (temp_a1 == 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1e", type02_move_00283810);

INCLUDE_ASM("asm/nonmatchings/pls1e", type02_int_00283890);

void type02_mov_00283990(PLW *wk);
void type02_mov_00283990(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if ((temp_s0->frm_03 == 0) || ((u8) temp_s0->unk_190[2] != 0)) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
        return;
    }
    ef_char_move();
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
}

INCLUDE_ASM("asm/nonmatchings/pls1e", type03_move_00283A10);

INCLUDE_ASM("asm/nonmatchings/pls1e", type03_int_00283A90);

void type03_mov_00283B90(PLW *wk);
void type03_mov_00283B90(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if ((temp_s0->frm_03 == 0) || ((u8) temp_s0->unk_190[2] != 0)) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
        return;
    }
    ef_char_move();
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
}

extern void (*type04_jmp_tbl__173[])();
void type04_move_00283C10(PLW *wk);
void type04_move_00283C10(PLW *wk) {
    PLW *owner = wk->owner;

    if (wk->unk_001 != owner->unk_001) {
        Push_work();
    } else {
        wk->unk_024 = owner->unk_024;
        wk->unk_08B = -1;
        type04_jmp_tbl__173[wk->unk_004]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1e", type04_int_00283C80);

void type04_mov_00283DE0();
void type04_mov_00283DE0(PLW *wk) {
    ef_char_move();
    if (wk->frm_03 != 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    }
    if (screen_lr_ck(wk) == 0) {
        wk->unk_004 += 1;
    }
}

extern void (*type05_jmp_tbl__197[])();
void type05_move(PLW *wk);
void type05_move(PLW *wk) {
    PLW *owner = wk->owner;

    if (wk->unk_001 != owner->unk_001) {
        Push_work();
    } else {
        wk->unk_024 = owner->unk_024;
        wk->unk_08B = -1;
        type05_jmp_tbl__197[wk->unk_004]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1e", type05_int);

extern void (*type05_mov_tbl__213[2])();
void type05_mov();
void type05_mov(PLW *wk) {
    type05_mov_tbl__213[wk->unk_005]();
}

void ty05_m00();
void ty05_m00(PLW *wk) {
    PLW *temp_a1;
    s16 temp_v0;
    u8 *temp_v1;

    temp_a1 = wk->owner;
    temp_v0 = wk->timer - 1;
    wk->timer = temp_v0;
    if ((s16) temp_v0 == 0) {
        wk->unk_005 += 1;
        temp_a1->unk_3D7[6] = 1;
        temp_v1 = temp_a1->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x1B);
        return;
    }
    ef_char_move();
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
}

INCLUDE_ASM("asm/nonmatchings/pls1e", ty05_m01);

void pls1e_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002 = 0;
}

void pls1e_ers(PLW *wk) {
    Push_work();
}
