#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
s32 Push_work();
void pls00_ers();

void oricom_atck_ck();
void oricom_atck_ck(PLW *wk) {
    PLW *temp_s0;
    s8 temp_a0;

    temp_s0 = wk->opp;
    if ((wk->unk_549 == 0) && (wk->unk_15A > 1) && (wk->unk_240[5] == 0) && ((wk->unk_153 != 0) || (wk->unk_194 != 0))) {
        temp_a0 = wk->unk_006;
        if ((temp_a0 != 9) && (wk->unk_157 == 0) && (special_req_ck(temp_a0) == 0) && (wk->alpha == 1.0f) && (wk->unk_15E == 0) && (temp_s0->unk_15E == 0) && (pl_atck_ck(wk) == 1)) {
            if (wk->unk_194 != 0) {
                wk->atck_btn = wk->lever_trg;
            }
            if (wk->unk_157 == 0) {
                pl_atck_set(wk);
            }
        }
    }
}

void oricom_jatck_ck();
void oricom_jatck_ck(PLW *wk) {
    PLW *temp_s0;

    temp_s0 = wk->opp;
    if ((wk->unk_549 == 0) && (wk->unk_15A > 1) && (wk->unk_240[5] == 0) && ((wk->unk_153 != 0) || (wk->unk_194 != 0)) && (special_req_ck() == 0) && (wk->alpha == 1.0f) && (wk->unk_15E == 0) && (temp_s0->unk_15E == 0) && (pl_atck_ck(wk) == 1)) {
        if (wk->unk_194 != 0) {
            wk->atck_btn = wk->lever_trg;
        }
        pl_jatck_set(wk);
    }
}

void free_set_00275410(void *arg0, s8 arg1);
void pls00_set(void *arg0, s32 arg1);
void pls00_set(void *arg0, s32 arg1) {
    switch (arg1 & 0xFF) {
    case 0:
        free_set_00275410(arg0, 0);
        break;
    default:
        break;
    }
}

extern u8 pls00_move[];
void free_set_00275410(void *arg0, s8 arg1) {
    void *temp_v0;

    temp_v0 = (void *) (Pull_work(0, 0, 0));
    if (temp_v0 != 0) {
        M2C_FIELD(temp_v0, M2C_UNK **, 0x10) = (void *)pls00_move;
        M2C_FIELD(temp_v0, void **, 0x18) = arg0;
        M2C_FIELD(temp_v0, s8 *, 1) = (s8) M2C_FIELD(arg0, s8 *, 1);
        M2C_FIELD(temp_v0, s8 *, 0x8C) = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        M2C_FIELD(temp_v0, s8 *, 0x8E) = 0;
        M2C_FIELD(temp_v0, s8 *, 0x24) = 2;
        M2C_FIELD(temp_v0, s8 *, 0x20) = arg1;
        M2C_FIELD(temp_v0, s8 *, 0) = 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/pls00", pls00_move);

void pls00_int(PLW *wk);
void pls00_int(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    temp_v1 = temp_s0->cd->anim;
    ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 0);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_s0->pos_fx_x;
    wk->pos_y = temp_s0->ground_y;
    wk->pos_y_frac = 0;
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

void pls00_mov();
void pls00_mov(PLW *wk) {
    PLW *temp_s0;
    u8 *temp_v1;

    temp_s0 = wk->owner;
    ef_char_move();
    wk->pos_x = temp_s0->pos_x;
    if ((u8) temp_s0->unk_190[2] != 0) {
        wk->unk_004 += 1;
        wk->unk_002 = 0;
        return;
    }
    if ((temp_s0->unk_004 != 1) || (temp_s0->unk_005 != 0) || (temp_s0->unk_006 != 8) || (temp_s0->step >= 5) || ((u16) temp_s0->unk_200 != 5)) {
        wk->unk_004 += 1;
        temp_v1 = temp_s0->cd->anim;
        ef_char_set(wk, &temp_v1[M2C_FIELD(temp_v1, s32 *, 0xC)], 1);
    }
}

void pls00_die();
void pls00_die(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        wk->unk_004 += 1;
        pls00_ers();
        return;
    }
    ef_char_move();
}

void pls00_ers(PLW *wk) {
    Push_work();
}
