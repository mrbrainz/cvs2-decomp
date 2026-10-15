#include "common.h"
#include "plw.h"
#include "m2c.h"
void pls2f_mv_com00();
extern void (*ef2f_fire_jmp_tbl__416[])();
void ef2f_fire_move();
void type04_mov_002924E0();
s32 ef_char_move();
void type03_mv01();
s32 Push_work();
void pls2f_die();
void efct_die_00293360();
void ef2f_fire_die();

INCLUDE_ASM("asm/nonmatchings/pls2f", pl2f_wire_efct);

INCLUDE_ASM("asm/nonmatchings/pls2f", pls2f_set);

INCLUDE_ASM("asm/nonmatchings/pls2f", pls2f_move);

INCLUDE_ASM("asm/nonmatchings/pls2f", type00_move_00291BE0);

INCLUDE_ASM("asm/nonmatchings/pls2f", type00_int_00291C60);

extern void (*type00_mv_jmp__85[2])();
void type00_mov_00291D40();
void type00_mov_00291D40(PLW *wk) {
    if (screen_lr_ck(wk) == 0) {
        wk->unk_004 += 1;
        wk->unk_000 = 2;
        return;
    }
    type00_mv_jmp__85[wk->unk_005](wk);
}

void type00_mv00();
void type00_mv00(void *a0) {
    if (M2C_FIELD(M2C_FIELD(a0, void **, 0x18), u8 *, 0x3DC) == 1) {
        M2C_FIELD(a0, s8 *, 5) = (s8) (M2C_FIELD(a0, s8 *, 5) + 1);
        pls2f_char_set(a0, (void *)0x57);
        return;
    }
    ef_char_move();
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type01_move_00291DF0);

INCLUDE_ASM("asm/nonmatchings/pls2f", type01_int_00291E70);

s32 screen_lr_ck();
void type01_mov_00291EB0();
void type01_mov_00291EB0(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->unk_004 += 1;
        wk->unk_000 = 2;
        return;
    }
    pls2f_mv_com00(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type02_move_00291F00);

void pls2f_init_comn(s32, s32);
void type02_int_00291FD0();
void type02_int_00291FD0(void *arg0) {
    s32 temp_a2;
    s32 temp_a3;
    void *temp_s0;
    void *temp_s1;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    temp_s1 = M2C_FIELD(temp_s0, void **, 0x3B0);
    pls2f_init_comn((s32) arg0, (s32) temp_s0);
    M2C_FIELD(arg0, s8 *, 0x22) = 0;
    if (M2C_FIELD(temp_s0, s8 *, 0xA4) == 0) {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) - 0x33;
    } else {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) + 0x33;
    }
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (M2C_FIELD(temp_s0, s16 *, 0x20E) + 0x3B);
    temp_a3 = M2C_FIELD(temp_s1, s32 *, 0x3C);
    temp_a2 = (s32) (temp_a3 - M2C_FIELD(temp_s0, s32 *, 0x3C)) >> 6;
    M2C_FIELD(arg0, s32 *, 0x90) = temp_a2;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0x30000;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0xFFFF6000;
    pls2f_char_set((s32) arg0, 0x4F, temp_a2, temp_a3);
}

extern void (*type02_mv_jmp__128[])();
void type02_mov_00292080();
void type02_mov_00292080(PLW *wk) {
    if (screen_lr_ck(wk) == 0) {
        wk->unk_004 += 1;
        wk->unk_000 = 2;
        return;
    }
    type02_mv_jmp__128[wk->unk_005](wk);
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type02_mv00);

INCLUDE_ASM("asm/nonmatchings/pls2f", type02_mv01);

INCLUDE_ASM("asm/nonmatchings/pls2f", type02_mv02);

INCLUDE_ASM("asm/nonmatchings/pls2f", type03_move_002922B0);

INCLUDE_ASM("asm/nonmatchings/pls2f", type03_int_00292330);

void type03_mov_00292370();
void type03_mov_00292370(PLW *wk) {
    if (wk->unk_005 == 0) {
        type03_mv00(wk);
        return;
    }
    type03_mv01();
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type03_mv00);

void type03_mv01(PLW *wk) {
    ef_char_move();
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type04_move_00292420);

INCLUDE_ASM("asm/nonmatchings/pls2f", type04_int_002924A0);

void type04_mov_002924E0(PLW *wk) {
    ef_char_move();
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type05_move_002924F0);

INCLUDE_ASM("asm/nonmatchings/pls2f", type05_int_002925C0);

extern void (*type05_mv_jmp__209[])();
void type05_mov_00292690();
void type05_mov_00292690(PLW *wk) {
    if (screen_lr_ck(wk) == 0) {
        wk->unk_004 += 1;
        return;
    }
    wk->unk_002 = 1;
    type05_mv_jmp__209[wk->unk_005](wk);
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type05_mv00);

void type05_mv01();
void type05_mv01(PLW *wk) {
    if ((s8) wk->frm_flags >= 0) {
        ef_char_move();
        return;
    }
    wk->unk_004 += 1;
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type05_mv02);

INCLUDE_ASM("asm/nonmatchings/pls2f", type05_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls2f", type05_rate_set);

INCLUDE_ASM("asm/nonmatchings/pls2f", type06_move_00292A10);

void pls2f_init_comn(s32, s32);
void type06_int_00292AC0();
void type06_int_00292AC0(void *arg0) {
    void *temp_s0;
    void *temp_s2;

    temp_s0 = M2C_FIELD(arg0, void **, 0x18);
    temp_s2 = M2C_FIELD(temp_s0, void **, 0x3B0);
    pls2f_init_comn((s32) arg0, (s32) temp_s0);
    M2C_FIELD(arg0, s8 *, 0x22) = 0;
    pls2f_char_set((s32) arg0, 0x4F);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) ((s32) (M2C_FIELD(temp_s2, s32 *, 0x3C) - M2C_FIELD(temp_s0, s32 *, 0x3C)) >> 7);
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0x30000;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0xFFFF6000;
    if (M2C_FIELD(temp_s0, s8 *, 0xA4) == 0) {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) - 0x33;
    } else {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) + 0x33;
    }
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (M2C_FIELD(temp_s0, s16 *, 0x20E) + 0x3B);
}

extern void (*type06_mv_jmp__274[])();
void type06_mov_00292B70();
void type06_mov_00292B70(PLW *wk) {
    if (screen_lr_ck(wk) == 0) {
        wk->unk_004 += 1;
        wk->unk_000 = 2;
        return;
    }
    if (special_req_ck() == 0) {
        type06_mv_jmp__274[wk->unk_005](wk);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type06_mv00);

INCLUDE_ASM("asm/nonmatchings/pls2f", type06_mv01);

INCLUDE_ASM("asm/nonmatchings/pls2f", type06_mv02);

void type06_mv03();
void type06_mv03(PLW *wk) {
    s16 temp_v1;

    wk->unk_002 = 0;
    temp_v1 = wk->timer - 1;
    wk->timer = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type07_move_00292E10);

void pls2f_init_comn(s32, s32);
void type07_int_00292EE0();
void type07_int_00292EE0(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x18);
    pls2f_init_comn((s32) arg0, temp_s0);
    M2C_FIELD(arg0, s8 *, 0x22) = 0;
    pls2f_char_set((s32) arg0, 0x4F);
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0x94) = 0x60000;
    M2C_FIELD(arg0, s32 *, 0x9C) = 0xFFFF6000;
    if (M2C_FIELD(temp_s0, s8 *, 0xA4) == 0) {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) - 0x33;
    } else {
        M2C_FIELD(arg0, s16 *, 0x3E) = M2C_FIELD(temp_s0, s16 *, 0x3E) + 0x33;
    }
    M2C_FIELD(arg0, s16 *, 0x42) = (s16) (M2C_FIELD(temp_s0, s16 *, 0x20E) + 0x3B);
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type07_mov_00292F80);

void pls2f_die(PLW *wk) {
    Push_work();
}

void pls2f_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls2f", pls2f_char_set);

INCLUDE_ASM("asm/nonmatchings/pls2f", pls2f_init_comn);

void pls2f_mv_com00(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
    }
    ef_char_move();
}

void pls2f_rate_sub();
void pls2f_rate_sub(PLW *wk) {
    wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    wk->vel_x += wk->acc_x;
    wk->pos_fx_y = (s32) (wk->pos_fx_y + wk->vel_y);
    wk->vel_y += wk->acc_y;
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 free_move_002931F0[];
s32 efct2f_set();
s32 efct2f_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))free_move_002931F0;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 1;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/pls2f", free_move_002931F0);

INCLUDE_ASM("asm/nonmatchings/pls2f", free_int_00293290);

INCLUDE_ASM("asm/nonmatchings/pls2f", free_mov_002932F0);

void efct_die_00293360(PLW *wk) {
    wk->unk_004 += 1;
    pls2f_ers(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls2f", free_char_set_00293370);

INCLUDE_ASM("asm/nonmatchings/pls2f", Rolent_fire_pull);

void ef2f_fire_move(PLW *wk) {
    ef2f_fire_jmp_tbl__416[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls2f", ef2f_fire_int);

INCLUDE_ASM("asm/nonmatchings/pls2f", ef2f_fire_mov);

void ef2f_fire_die(PLW *wk) {
    wk->unk_002 = 0;
    pls2f_ers(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls2f", ef2f_fire_sub_ini);
