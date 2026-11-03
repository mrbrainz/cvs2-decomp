#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void pls17_ers();
void pls17_die();

void efct_set_0027DE20(void *arg0, s8 arg1);
void efct_set2(void *arg0, s8 arg1);
void free_set2_0027E340(void *arg0, s8 arg1);
void free_set3(void *arg0, u8 arg1);
void efct_set3(void *arg0, s8 arg1);
void free_set4(void *arg0, s8 arg1);
void pls17_set(PLW *arg0, s32 arg1);
void pls17_set(PLW *arg0, s32 arg1) {
    u32 temp_v1;

    temp_v1 = arg1 & 0xFF;
    switch (temp_v1) {
    case 0:
        free_set2_0027E340(arg0, 0x11);
        efct_set3(arg0, 0x12);
        return;
    case 1:
        efct_set_0027DE20(arg0, 0x12);
        return;
    case 2:
        free_set2_0027E340(arg0, 0x13);
        return;
    case 3:
        efct_set2(arg0, 0x1C);
        return;
    case 4:
        free_set3(arg0, (arg0->unk_142 + 0x32) & 0xFF);
        return;
    case 5:
        free_set4(arg0, 0x30);
        /* fallthrough */
    default:
        return;
    }
}

extern u8 pls17_move[];
void efct_set_0027DE20(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move);

void pls17_int(PLW *wk);
void pls17_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], (s32) wk->unk_020);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    M2C_FIELD(wk, s16 *, 0x46) = (s16) (M2C_FIELD(wk, s16 *, 0x46) - 4);
    wk->alpha = 1.0f;
    wk->disp_flags = temp_s0->disp_flags;
    wk->disp_flags |= 0x20;
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_002 = 1;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void pls17_mov();
void pls17_mov(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_s0 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    } else if ((temp_s0->unk_004 != 1) || (temp_s0->unk_005 != 0) || (temp_a1 = temp_s0->unk_006, (temp_a1 != 7))) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    } else {
        ef_char_move(wk);
        wk->pos_x = temp_s0->pos_x;
    }
    wk->disp_flags = temp_s0->disp_flags;
}

extern u8 pls17_move2[];
void efct_set2(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move2;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8D) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move2);

void pls17_int2();
void pls17_int2(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    pls17_int(wk);
    wk->disp_flags = (s32) temp_s0->disp_flags;
}

void pls17_mov2();
void pls17_mov2(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a1;

    temp_s0 = wk->owner;
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    } else if ((temp_s0->unk_004 != 1) || (temp_s0->unk_005 != 0) || (temp_a1 = temp_s0->unk_006, (temp_a1 != 7))) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    } else {
        ef_char_move(wk);
        wk->pos_x = temp_s0->pos_x;
    }
    wk->disp_flags = temp_s0->disp_flags;
}

extern u8 pls17_move5[];
void free_set2_0027E340(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move5;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move3);

void pls17_int3();
void pls17_int3(PLW *wk) {
    pls17_int(wk);
    wk->unk_026 = 4;
    wk->unk_027 = 1;
    M2C_FIELD(wk, s32 *, 0x60) = 0x3F333333;
    wk->disp_flags = (s32) (wk->disp_flags | 0x20);
}

void free_set3(void *arg0, u8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(arg0, s8 *, 0x21) = 0;
    }
}

extern u8 pls17_move3[];
void efct_set3(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move3;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 1;
    }
}

extern u8 pls17_move4[];
void free_set4(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls17_move4;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x21) = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move4);

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_int4);

extern void (*pls17_jmp_mv4_tbl__181[])();
void pls17_mov4();
void pls17_mov4(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->unk_001 != temp_s0->unk_001) {
        Push_work();
        return;
    }
    pls17_jmp_mv4_tbl__181[wk->unk_005]();
    wk->disp_flags = (s32) temp_s0->disp_flags;
}

M2C_UNK CpSnd_wk_vo_Req(PLW *, M2C_UNK);
void pls17_mv40();
void pls17_mv40(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s2;

    temp_s0 = wk->owner;
    temp_s2 = temp_s0->opp;
    if ((s8) wk->frm_flags < 0) {
        wk->unk_005 += 1;
    }
    ef_char_move(wk);
    if (wk->frm_02 != 0) {
        wk->frm_02 = 0;
        wk->unk_08C = temp_s2->unk_548;
        wk->unk_001 = temp_s2->unk_001;
        CpSnd_wk_vo_Req(wk, 0x2C);
        wk->unk_08C = temp_s0->unk_548;
        wk->unk_001 = temp_s0->unk_001;
    }
    if (wk->frm_03 != 0) {
        wk->pos_fx_x = (s32) (wk->pos_fx_x + wk->vel_x);
    }
}

M2C_UNK CpSnd_wk_vo_Req(PLW *, M2C_UNK);
void pls17_mv41();
void pls17_mv41(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_s1;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    temp_s1 = temp_s0->opp;
    if (temp_s1->frm_03 != 0) {
        wk->unk_005 += 1;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0x31);
        wk->unk_08C = temp_s1->unk_548;
        wk->unk_001 = temp_s1->unk_001;
        CpSnd_wk_vo_Req(wk, 0x2C);
        wk->unk_08C = temp_s0->unk_548;
        wk->unk_001 = temp_s0->unk_001;
    }
}

void pls17_mv42();
void pls17_mv42(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
    }
    ef_char_move();
}

INCLUDE_ASM("asm/nonmatchings/pls17", pls17_move5);

void pls17_die(PLW *wk) {
    wk->unk_004 += 1;
    pls17_ers(wk);
}

void pls17_ers(PLW *wk) {
    Push_work();
}
