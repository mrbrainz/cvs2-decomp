#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
s32 Push_hitck();
void pshl0e_000_ers();

void pshl0e_000_move();
s32 pshl0e_00_set(PLW *arg0);
s32 pshl0e_00_set(PLW *arg0) {
    PLW *temp_v0;

    if ((temp_v0 = (void *) (Pull_hitck(0, 0x80, 0))) != 0) {
        temp_v0->move = pshl0e_000_move;
        temp_v0->unk_142 = arg0->unk_142;
        temp_v0->owner = arg0;
        temp_v0->unk_0AF = arg0->unk_0AF;
        temp_v0->unk_15A = arg0->unk_15A;
        temp_v0->unk_15C = arg0->unk_15C;
        temp_v0->unk_08C = arg0->unk_548;
        temp_v0->unk_08E = 1;
        temp_v0->unk_001 = arg0->unk_001;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = 2;
        efct0e_set(temp_v0, 1);
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

void pshl0e_es_move();
s32 pshl0e_es_set(PLW *arg0);
s32 pshl0e_es_set(PLW *arg0) {
    PLW *temp_v0;

    if ((temp_v0 = (void *) (Pull_hitck(0, 0x80, 0))) != 0) {
        temp_v0->move = pshl0e_es_move;
        temp_v0->unk_142 = arg0->unk_142;
        temp_v0->owner = arg0;
        temp_v0->unk_0AF = arg0->unk_0AF;
        temp_v0->unk_15A = arg0->unk_15A;
        temp_v0->unk_15C = arg0->unk_15C;
        temp_v0->unk_08C = arg0->unk_548;
        temp_v0->unk_08E = 1;
        temp_v0->unk_001 = arg0->unk_001;
        temp_v0->unk_000 = 1;
        temp_v0->unk_024 = 2;
        efct0e_set(temp_v0, 1);
    }
    arg0->shell = temp_v0;
    return (s32) temp_v0;
}

extern void (*pshl0e_000_jmp_tbl__50[])();
void pshl0e_000_move();
void pshl0e_000_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0e_000_jmp_tbl__50[wk->unk_004]();
}

extern void (*pshl0e_es_jmp_tbl__58[])();
void pshl0e_es_move();
void pshl0e_es_move(PLW *wk) {
    if (wk->owner->unk_001 != wk->unk_001) {
        Push_hitck();
        return;
    }
    pshl0e_es_jmp_tbl__58[wk->unk_004]();
}

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_000_int);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_int);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_000_mov);

INCLUDE_ASM("asm/nonmatchings/pshl0e_2A0D80", pshl0e_es_mov);

extern void (*pshl0e_000_die_tbl__126[2])();
void pshl0e_000_die();
void pshl0e_000_die(PLW *wk) {
    pshl0e_000_die_tbl__126[wk->unk_005]();
}

void pshl0e_000_die0(PLW *wk);
void pshl0e_000_die0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v1;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    temp_v1 = temp_s0->opp;
    wk->unk_005 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_v1->unk_1D6 -= 1;
        if (temp_v1->shell == wk) {
            temp_v1->shell = 0;
        }
    } else {
        temp_s0->unk_1D6 -= 1;
        temp_s0->shell = 0;
    }
    wk->unk_08E = 0;
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (wk->timer2 == 0) {
        shell_char_set(wk, temp_a1, 9);
    } else {
        shell_char_set(wk, temp_a1, 0x13);
    }
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
    wk->unk_048 *= 0.8f;
    wk->unk_04C *= 0.8f;
}

M2C_UNK shell_char_move();
void pshl0e_000_die1();
void pshl0e_000_die1(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        wk->unk_005 = 0;
        wk->unk_002 = 0;
    }
    shell_char_move();
}

extern void (*pshl0e_es_die_tbl__152[2])();
void pshl0e_es_die();
void pshl0e_es_die(PLW *wk) {
    pshl0e_es_die_tbl__152[wk->unk_005]();
}

void pshl0e_es_die0(PLW *wk);
void pshl0e_es_die0(PLW *wk) {
    PLW *temp_s0;
    PLW *temp_v1;
    u8 *temp_a0;
    u8 *temp_a1;

    temp_s0 = wk->owner;
    temp_v1 = temp_s0->opp;
    wk->unk_005 += 1;
    if (wk->unk_14F[2] != 0) {
        temp_v1->unk_1D6 -= 1;
        if (temp_v1->shell == wk) {
            temp_v1->shell = 0;
        }
    } else {
        temp_s0->unk_1D6 -= 1;
        temp_s0->shell = 0;
    }
    wk->unk_08E = 0;
    temp_a0 = temp_s0->cd->anim;
    temp_a1 = &temp_a0[M2C_FIELD(temp_a0, s32 *, 8)];
    if (wk->timer2 == 0) {
        shell_char_set(wk, temp_a1, 0xE);
    } else {
        shell_char_set(wk, temp_a1, 0x14);
    }
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_s0 + 0x48);
}

void pshl0e_000_ers(PLW *wk) {
    Push_hitck();
}
