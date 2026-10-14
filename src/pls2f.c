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

INCLUDE_ASM("asm/nonmatchings/pls2f", type02_int_00291FD0);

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
    wk->unk_002[0] = 1;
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

INCLUDE_ASM("asm/nonmatchings/pls2f", type06_int_00292AC0);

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

    wk->unk_002[0] = 0;
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1C) - 1;
    M2C_FIELD(wk, s16 *, 0x1C) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2f", type07_move_00292E10);

INCLUDE_ASM("asm/nonmatchings/pls2f", type07_int_00292EE0);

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
    M2C_FIELD(wk, s32 *, 0x3C) = (s32) (M2C_FIELD(wk, s32 *, 0x3C) + wk->unk_090);
    wk->unk_090 += wk->unk_098;
    M2C_FIELD(wk, s32 *, 0x40) = (s32) (M2C_FIELD(wk, s32 *, 0x40) + wk->unk_094);
    wk->unk_094 += wk->unk_09C;
}

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
extern u8 free_move_002931F0[];
s32 efct2f_set();
s32 efct2f_set(void *arg0) {
    void *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)free_move_002931F0;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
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
    wk->unk_002[0] = 0;
    pls2f_ers(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls2f", ef2f_fire_sub_ini);
