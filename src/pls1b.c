#include "common.h"
#include "plw.h"
void pls1b_mov7_04();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void pls1b_mov7_01();
void pls1b_die();
#include "m2c.h"
s32 Push_work();
void pls1b_ers();

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_set);

INCLUDE_ASM("asm/nonmatchings/pls1b", free_set_00280B50);

INCLUDE_ASM("asm/nonmatchings/pls1b", efct_set_00280BF0);

INCLUDE_ASM("asm/nonmatchings/pls1b", efct_set_k);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move);

void pls1b_int();
void pls1b_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_01C[6] = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_01C[4]);
    M2C_FIELD(wk, s32 *, 0x54) = 0;
    M2C_FIELD(wk, s32 *, 0x58) = 0;
    pls1b_pos_set(wk);
    wk->unk_0A5[0] = 1;
    M2C_FIELD(wk, s16 *, 0xA6) = (s16) M2C_FIELD(temp_s0, s16 *, 0xA6);
    wk->dir = temp_s0->dir;
    wk->unk_002[0] = 1;
    wk->unk_0A5[4] = 0x10;
    wk->unk_0A5[3] = 0x10;
    wk->unk_0A5[6] = 0x20;
    wk->unk_0A5[5] = 0x20;
    wk->unk_01C[0xA] = 4;
    wk->unk_01C[0xB] = 1;
    M2C_FIELD(wk, s16 *, 0x1C) = (s16) M2C_FIELD(temp_s0, s16 *, 0x23C);
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move1);

void pls1b_int1();
void pls1b_int1(PLW *wk) {
    pls1b_int(wk);
    M2C_FIELD(wk, s16 *, 0xAC) = 0xB4;
    wk->dir ^= 1;
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move2);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov2);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_movea);

void pls1b_mova();
void pls1b_mova(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v1;

    temp_v1 = wk->owner;
    temp_s0 = temp_v1->opp;
    if (temp_v1->unk_15E != 0) {
        ef_char_move();
    } else {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
    wk->pos_x = temp_s0->pos_x;
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move3);

extern void (*pls1b_mov3_tbl__185[2])();
void pls1b_mov3();
void pls1b_mov3(PLW *wk) {
    pls1b_mov3_tbl__185[wk->unk_005]();
}

void pls1b_mov3_00();
void pls1b_mov3_00(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move();
    if (temp_s0->frm_02 != 0) {
        wk->unk_005 += 1;
    }
}

void pls1b_mov3_01();
void pls1b_mov3_01(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    ef_char_move();
    if (temp_s0->frm_02 == 0) {
        wk->unk_004 += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move4);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_int4);

void pls1b_mov4();
void pls1b_mov4(PLW *wk) {
    s16 temp_v1;

    ef_char_move();
    pl_rate_add(wk);
    temp_v1 = M2C_FIELD(wk, s16 *, 0x1E) - 1;
    M2C_FIELD(wk, s16 *, 0x1E) = temp_v1;
    if ((s16) temp_v1 <= 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move5);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_int5);

extern void (*pls1b_jmp_tbl6__249[])();
void pls1b_move6();
void pls1b_move6(PLW *wk) {
    PLW *temp_a3;
    s32 temp_a2;

    temp_a3 = wk->owner;
    if (wk->unk_001 != temp_a3->unk_001) {
        Push_work();
        return;
    }
    M2C_FIELD(wk, f32 *, 0x60) = (f32) (0.4f * M2C_FIELD(temp_a3, f32 *, 0x60));
    temp_a2 = M2C_FIELD(temp_a3, s32 *, 0x28) | 0x420;
    M2C_FIELD(wk, s32 *, 0x28) = temp_a2;
    M2C_FIELD(wk, s32 *, 0x48) = 0x3F3D70A4;
    M2C_FIELD(wk, s32 *, 0x4C) = 0xBD75C28F;
    M2C_FIELD(wk, f32 *, 0x50) = (f32) M2C_FIELD(temp_a3, f32 *, 0x50);
    wk->unk_01C[8] = 7;
    wk->unk_044[0x47] = 1;
    if (special_req_ck(0xBD75C28F, 0x3F3D70A4, temp_a2, temp_a3) == 0) {
        pls1b_jmp_tbl6__249[wk->unk_004](wk);
    }
}

void pls1b_int6();
void pls1b_int6(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    pls1b_int(wk);
    wk->dir = 0;
    wk->unk_01C[0xA] = 4;
    wk->unk_01C[0xB] = 5;
    M2C_FIELD(wk, s32 *, 0x64) = 0;
    M2C_FIELD(wk, s32 *, 0x68) = 0;
    M2C_FIELD(wk, s32 *, 0x6C) = 0;
    wk->step = 0x16;
    temp_v1 = temp_s1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->step);
    daimon_pos_init(wk);
    daimon_pos_set(wk);
    wk->unk_002[0] = temp_s1->unk_002[0];
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov6);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move7);

void pls1b_int7();
void pls1b_int7(PLW *wk) {
    pls1b_int(wk);
    wk->dir = 0;
    wk->unk_01C[0xA] = 4;
    wk->unk_01C[0xB] = 5;
    wk->unk_005 = 1;
    wk->unk_01C[5] = 0;
    wk->unk_01C[4] = 0;
    M2C_FIELD(wk, s16 *, 0x1C) = 0xB4;
    M2C_FIELD(wk, s16 *, 0x1E) = 1;
    daimon_char_set(wk);
    daimon_pos_init(wk);
    daimon_pos_set(wk);
    M2C_FIELD(wk, s32 *, 0x6C) = 0x3F800000;
    M2C_FIELD(wk, s32 *, 0x68) = 0x3F800000;
    M2C_FIELD(wk, s32 *, 0x64) = 0x3F800000;
}

extern void (*pls1b_mov7_tbl__300[])();
void pls1b_mov7();
void pls1b_mov7(PLW *wk) {
    daimon_pos_set(wk);
    pls1b_mov7_tbl__300[wk->unk_005](wk);
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov7_00);

void pls1b_mov7_01(void *a0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(a0, void **, 0x18);
    pls1b_mov7_sub(a0, temp_a1, M2C_FIELD(temp_a1, void **, 0x3B0));
}

void pls1b_mov7_02();
void pls1b_mov7_02(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_01C[4] = 0;
        if (wk->unk_005 == 2) {
            daimon_char_set(wk);
        } else {
            s_daimon_char_set(wk);
        }
        wk->unk_005 -= 1;
    }
    ef_char_move(wk);
}

void pls1b_mov7_03();
void pls1b_mov7_03(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_005 = 4;
        wk->unk_006 = 0;
        wk->unk_01C[4] = 0;
        s_daimon_char_set(wk);
    }
    ef_char_move(wk);
}

void pls1b_mov7_04(void *a0) {
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    pls1b_mov7_sub(a0, M2C_FIELD(temp_a2, void **, 0x3B0), temp_a2);
}

void pls1b_mov7_05();
void pls1b_mov7_05(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_005 = 1;
        wk->unk_006 = 0;
        wk->unk_01C[4] = 0;
        daimon_char_set(wk);
    }
    ef_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_mov7_sub);

INCLUDE_ASM("asm/nonmatchings/pls1b", daimon_char_set);

INCLUDE_ASM("asm/nonmatchings/pls1b", s_daimon_char_set);

INCLUDE_ASM("asm/nonmatchings/pls1b", daimon_rl_set);

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move8);

void pls1b_int8();
void pls1b_int8(PLW *wk) {
    pls1b_int(wk);
    wk->unk_01C[0xA] = 4;
    wk->unk_01C[0xB] = 5;
    wk->unk_044[0x47] = -0x14;
}

void pls1b_mov8();
void pls1b_mov8(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002[0] = 0;
    }
    pls1b_pos_set(wk);
    ef_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_move9);

void pls1b_int9();
void pls1b_int9(PLW *wk) {
    pls1b_int(wk);
    raijin_pos(wk);
}

void pls1b_mov9();
void pls1b_mov9(PLW *wk) {
    PLW *temp_a0;
    s8 temp_a0_2;

    temp_a0 = wk->owner;
    if ((temp_a0->unk_005 != 0) || ((temp_a0_2 = temp_a0->unk_006, (temp_a0_2 != 7)) && (temp_a0_2 != 8))) {
        wk->unk_002[0] = 0;
        wk->unk_004 += 1;
        return;
    }
    raijin_pos(wk);
    ef_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls1b", raijin_pos);

void pls1b_die(PLW *wk) {
    wk->unk_004 += 1;
    M2C_FIELD(wk, s32 *, 0x84) = 0;
    pls1b_ers();
}

void pls1b_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/pls1b", pls1b_pos_set);

INCLUDE_ASM("asm/nonmatchings/pls1b", daimon_pos_init);

INCLUDE_ASM("asm/nonmatchings/pls1b", daimon_pos_set);
