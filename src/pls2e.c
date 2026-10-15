#include "common.h"
#include "plw.h"
#include "m2c.h"
extern void (*pls2e_jmp_tbl__100[])();
void pls2e_move00();
s32 Push_work();
void pls2e_ers();
void pls2e_die();

void free_set2_00290560(s32, s32);
void free_set_002904D0(s32, s32);
void pls2e_set();
void pls2e_set(PLW *arg0, s32 arg1) {
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {
    case 0:
        free_set2_00290560((s32) arg0, 0);
        return;
    case 1:
        free_set_002904D0((s32) arg0, 1);
        return;
    case 2:
        free_set_002904D0((s32) arg0, 2);
        return;
    case 3:
        free_set_002904D0((s32) arg0, 3);
        return;
    case 4:
        free_set_002904D0((s32) arg0, 4);
        return;
    case 5:
        free_set_002904D0((s32) arg0, 5);
        return;
    case 6:
        free_set_002904D0((s32) arg0, 6);
        /* fallthrough */
    default:
        return;
    }
}

void pls2e_move();
void free_set_002904D0(s32 arg0, s32 arg1) {
    PLW *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls2e_move;
        temp_v0->owner = (void *) (arg0);
        temp_v0->unk_001 = M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_044[0x48] = M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_01C[4] = (s8) arg1;
        temp_v0->unk_000 = 1;
        temp_v0->unk_044[0x4A] = 0;
        temp_v0->unk_01C[8] = 2;
    }
    pls2e_move(temp_v0);
}

void pls2e_fr4_move();
void free_set2_00290560(s32 arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 2, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, void (**)(PLW *), 0x10) = pls2e_fr4_move;
        M2C_FIELD(temp_v0, s32 *, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x20) = (s8) arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_fr4_move);

void pls2e_fr4_int();
void pls2e_fr4_int(PLW *wk) {
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s1 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s1->cd;
    wk->dir = 0;
    temp_v1 = temp_s1->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    M2C_FIELD(wk, s32 *, 0x54) = 0;
    M2C_FIELD(wk, s32 *, 0x58) = 0;
    wk->unk_0A5[0] = 1;
    M2C_FIELD(wk, s16 *, 0xA6) = (s16) M2C_FIELD(temp_s1, s16 *, 0xA6);
    wk->unk_002[0] = 1;
    M2C_FIELD(wk, s16 *, 0x1C) = 0xA;
    wk->unk_0A5[4] = 0x10;
    wk->unk_0A5[3] = 0x10;
    wk->unk_0A5[6] = 0x20;
    wk->unk_0A5[5] = 0x20;
    wk->unk_01C[0xA] = 4;
    wk->unk_01C[0xB] = 5;
}

void pls2e_fr4_mov();
void pls2e_fr4_mov(PLW *wk) {
    struct { s8 p[0x1c]; s16 v; } *fa_wk_1C;
    s16 temp_v1;

    fa_wk_1C = (void *)wk;
    temp_v1 = fa_wk_1C->v;
    if (temp_v1 == 0) {
        if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
            wk->unk_004 += 1;
            wk->unk_002[0] = 0;
        }
    } else {
        fa_wk_1C->v = (s16) (temp_v1 - 1);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_move);

void pls2e_move00(PLW *wk) {
    pls2e_jmp_tbl__100[wk->unk_004]();
}

extern void (*pls2e_jmp_tbl1__105[])();
void pls2e_move01();
void pls2e_move01(PLW *wk) {
    pls2e_jmp_tbl1__105[wk->unk_004]();
}

extern void (*pls2e_jmp_tbl2__110[])();
void pls2e_move02();
void pls2e_move02(PLW *wk) {
    pls2e_jmp_tbl2__110[wk->unk_004]();
}

extern void (*pls2e_jmp_tbl3__115[])();
void pls2e_move03();
void pls2e_move03(PLW *wk) {
    pls2e_jmp_tbl3__115[wk->unk_004]();
}

extern void (*pls2e_jmp_tbl4__120[])();
void pls2e_move04();
void pls2e_move04(PLW *wk) {
    pls2e_jmp_tbl4__120[wk->unk_004]();
}

extern void (*pls2e_jmp_tbl5__125[])();
void pls2e_move05();
void pls2e_move05(PLW *wk) {
    pls2e_jmp_tbl5__125[wk->unk_004]();
}

extern void (*pls2e_jmp_tbl6__130[])();
void pls2e_move06();
void pls2e_move06(PLW *wk) {
    pls2e_jmp_tbl6__130[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int);

extern void (*pls2e_mjmp_tbl0__145[2])();
void pls2e_mov();
void pls2e_mov(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls2e_mjmp_tbl0__145[wk->unk_005]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov00);

s32 screen_lr_ck();
void pls2e_mov01();
void pls2e_mov01(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->unk_004 += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int1);

extern void (*pls2e_mjmp_tbl0__181[2])();
void pls2e_mov1();
void pls2e_mov1(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls2e_mjmp_tbl0__181[wk->unk_005]();
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov10);

void pls2e_mov11();
void pls2e_mov11(PLW *wk) {
    if (screen_lr_ck() == 0) {
        wk->unk_004 += 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int2);

extern void (*pls2e_mjmp_tbl2__216[])();
void pls2e_mov2();
void pls2e_mov2(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls2e_mjmp_tbl2__216[wk->unk_005]();
    }
}

void pls2e_mov20();
void pls2e_mov20(PLW *wk) {
    PLW *temp_a1;
    u8 *temp_v1;

    temp_a1 = wk->owner;
    if ((temp_a1->unk_004 != 1) && (temp_a1->unk_005 != 1)) {
        wk->unk_005 += 1;
    } else {
        M2C_FIELD(wk, s16 *, 0x1C) = (s16) (M2C_FIELD(wk, s16 *, 0x1C) - 1);
        if (M2C_FIELD(wk, s16 *, 0x1C) == 0) {
            wk->unk_005 += 1;
            temp_v1 = temp_a1->cd->anim;
            ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0xE);
        }
    }
    ef_char_move(wk);
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov21);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov22);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int3);

extern void (*pls2e_mjmp_tbl0__261[])();
void pls2e_mov3();
void pls2e_mov3(PLW *wk) {
    if (Sys->unk_13F[3] == 0) {
        pls2e_mjmp_tbl0__261[wk->unk_005]();
    }
}

void pls2e_mov30();
void pls2e_mov30(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    if ((temp_s0->unk_004 != 1) && (temp_s0->unk_005 != 1)) {
        wk->unk_005 += 1;
    } else {
        M2C_FIELD(wk, s16 *, 0x1C) = (s16) (M2C_FIELD(wk, s16 *, 0x1C) - 1);
        if (M2C_FIELD(wk, s16 *, 0x1C) == 0) {
            wk->unk_005 += 1;
            temp_v1 = temp_s0->cd->anim;
            ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x10);
        }
    }
    ef_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        CpSnd_pl_vo_Req(temp_s0, 0x27);
    }
}

void pls2e_mov31();
void pls2e_mov31(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->unk_005 += 1;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0xF);
    }
    ef_char_move(wk);
    if (wk->frm_03 == 2) {
        wk->frm_03 = 0;
        CpSnd_pl_vo_Req(temp_s0, 0x27);
    }
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov32);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int4);

extern void (*pls2e_mjmp_tbl4__307[2])();
void pls2e_mov4();
void pls2e_mov4(PLW *wk) {
    pls2e_mjmp_tbl4__307[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov40);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int5);

extern void (*pls2e_mjmp_tbl5__330[2])();
void pls2e_mov5();
void pls2e_mov5(PLW *wk) {
    pls2e_mjmp_tbl5__330[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov50);

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_int6);

extern void (*pls2e_mjmp_tbl6__358[2])();
void pls2e_mov6();
void pls2e_mov6(PLW *wk) {
    pls2e_mjmp_tbl6__358[wk->unk_005]();
}

INCLUDE_ASM("asm/nonmatchings/pls2e", pls2e_mov60);

void pls2e_die(PLW *wk) {
    wk->unk_004 += 1;
}

void pls2e_ers(PLW *wk) {
    Push_work();
}
