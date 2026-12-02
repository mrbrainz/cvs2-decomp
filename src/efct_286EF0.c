#include "common.h"
#include "plw.h"
typedef struct { f32 a, b, c, d; } V4f;
typedef struct { f32 x, y, z; } V3f;

#define EFCT_ANIM_HDR_EFF_IDX 3
#define EFCT24_BOX_HALF_W 0x10
#define EFCT24_BOX_HALF_H 0x20
#define EFCT24_UNK_026_INIT 4
#define EFCT24_UNK_027_INIT 1

enum {
    EFCT24_INACTIVE = 0,
    EFCT24_ACTIVE = 1
};
PLW *Pull_work(s32, s32, s32);
void Push_work(PLW *wk);
s32 special_req_ck(void);
s32 ef_char_move(PLW *wk);
void ef_char_set(PLW *wk, u8 *anim, s32 eff_no);

void free_set_00286F20(PLW *owner);
void efct_set_00286F90(PLW *owner);
void efct_ers_002873B0(PLW *wk);
void efct_die_002873A0(PLW *wk);

void efct24_set(PLW *owner);
void efct24_set(PLW *owner) {
    free_set_00286F20(owner);
    efct_set_00286F90(owner);
}

static void free_move_00287000(PLW *wk);
void free_set_00286F20(PLW *owner) {
    PLW *wk;

    wk = Pull_work(0, 0, 0);
    if (wk != 0) {
        wk->move = free_move_00287000;
        wk->owner = owner;
        wk->unk_001 = owner->unk_001;
        wk->unk_08C = owner->unk_548;
        wk->unk_08E = 0;
        wk->unk_000 = EFCT24_ACTIVE;
    }
}

static void efct_move_00287090(PLW *wk);
void efct_set_00286F90(PLW *owner) {
    PLW *wk;

    wk = Pull_work(0, 0, 0);
    if (wk != 0) {
        wk->move = efct_move_00287090;
        wk->owner = owner;
        wk->unk_001 = owner->unk_001;
        wk->unk_08C = owner->unk_548;
        wk->unk_08E = 0;
        wk->unk_000 = EFCT24_ACTIVE;
    }
}

extern void (*free_jmp_tbl__54_00393610[])(PLW *);
static void free_move_00287000(PLW *wk) {
    PLW *owner;

    owner = wk->owner;
    *(V4f *)&wk->alpha = *(V4f *)&owner->alpha;
    wk->disp_flags = owner->disp_flags;
    wk->unk_048 = owner->unk_048;
    wk->unk_04C = owner->unk_04C;
    wk->unk_050 = owner->unk_050;
    if (special_req_ck() == 0) {
        free_jmp_tbl__54_00393610[wk->unk_004](wk);
    }
}

extern void (*efct_jmp_tbl__61[])(PLW *);
static void efct_move_00287090(PLW *wk) {
    PLW *owner;

    owner = wk->owner;
    *(V4f *)&wk->alpha = *(V4f *)&owner->alpha;
    wk->disp_flags = owner->disp_flags;
    wk->unk_048 = owner->unk_048;
    wk->unk_04C = owner->unk_04C;
    wk->unk_050 = owner->unk_050;
    if (special_req_ck() == 0) {
        efct_jmp_tbl__61[wk->unk_004](wk);
    }
}

static void free_char_set_002873C0(PLW *wk);
void free_int_00287120(PLW *wk);
void free_int_00287120(PLW *wk) {
    PLW *owner;

    owner = wk->owner;
    wk->unk_004 += 1;
    wk->cd = owner->cd;
    wk->unk_022 = 0;
    free_char_set_002873C0(wk);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&owner->pos_fx_x;
    wk->unk_024 = owner->unk_024;
    wk->unk_08B = -1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = owner->disp_prio;
    wk->dir = 0;
    wk->unk_0A8[1] = EFCT24_BOX_HALF_W;
    wk->unk_0A8[0] = EFCT24_BOX_HALF_W;
    wk->unk_0A8[3] = EFCT24_BOX_HALF_H;
    wk->unk_0A8[2] = EFCT24_BOX_HALF_H;
    wk->unk_026 = EFCT24_UNK_026_INIT;
    wk->unk_027 = EFCT24_UNK_027_INIT;
}

static void efct_char_set_00287440(PLW *wk);
void efct_int_002871D0(PLW *wk);
void efct_int_002871D0(PLW *wk) {
    PLW *owner;

    owner = wk->owner;
    wk->unk_004 += 1;
    wk->cd = owner->cd;
    wk->unk_022 = 0;
    efct_char_set_00287440(wk);
    *(V3f *)&wk->pos_fx_x = *(V3f *)&owner->pos_fx_x;
    wk->unk_024 = owner->unk_024;
    wk->unk_08B = 1;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = owner->disp_prio;
    wk->dir = 0;
    wk->unk_0A8[1] = EFCT24_BOX_HALF_W;
    wk->unk_0A8[0] = EFCT24_BOX_HALF_W;
    wk->unk_0A8[3] = EFCT24_BOX_HALF_H;
    wk->unk_0A8[2] = EFCT24_BOX_HALF_H;
    wk->unk_026 = EFCT24_UNK_026_INIT;
    wk->unk_027 = EFCT24_UNK_027_INIT;
}

void free_mov_00287280(PLW *wk);
void free_mov_00287280(PLW *wk) {
    PLW *owner;

    owner = wk->owner;
    if (wk->unk_001 != owner->unk_001) {
        Push_work(wk);
        return;
    }
    free_char_set_002873C0(wk);
    wk->dir = owner->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&owner->pos_fx_x;
    wk->unk_024 = owner->unk_024;
    wk->unk_08B = owner->unk_08B - 1;
}

void efct_mov_00287310(PLW *wk);
void efct_mov_00287310(PLW *wk) {
    PLW *owner;

    owner = wk->owner;
    if (wk->unk_001 != owner->unk_001) {
        Push_work(wk);
        return;
    }
    efct_char_set_00287440(wk);
    wk->dir = owner->dir;
    *(V3f *)&wk->pos_fx_x = *(V3f *)&owner->pos_fx_x;
    wk->unk_024 = owner->unk_024;
    wk->unk_08B = owner->unk_08B + 1;
}

void efct_die_002873A0(PLW *wk) {
    wk->unk_004 += 1;
    efct_ers_002873B0(wk);
}

void efct_ers_002873B0(PLW *wk) {
    Push_work(wk);
}

static void free_char_set_002873C0(PLW *wk) {
    PLW *owner;
    u8 *eff_anim;
    u8 *anim;

    owner = wk->owner;
    anim = owner->cd->anim;
    eff_anim = &anim[((s32 *)anim)[EFCT_ANIM_HDR_EFF_IDX]];
    if (owner->frame->eff_no != 0) {
        wk->unk_002 = EFCT24_ACTIVE;
        if (wk->unk_022 == owner->frame->eff_no) {
            ef_char_move(wk);
            return;
        }
        wk->unk_022 = owner->frame->eff_no;
        ef_char_set(wk, eff_anim, owner->frame->eff_no);
        return;
    }
    wk->unk_002 = EFCT24_INACTIVE;
    wk->unk_022 = 0;
}

static void efct_char_set_00287440(PLW *wk) {
    PLW *owner;
    u8 *eff_anim;
    u8 *anim;

    owner = wk->owner;
    anim = owner->cd->anim;
    eff_anim = &anim[((s32 *)anim)[EFCT_ANIM_HDR_EFF_IDX]];
    if (owner->frame->unk_13 != 0) {
        wk->unk_002 = EFCT24_ACTIVE;
        if (wk->unk_022 == owner->frame->unk_13) {
            ef_char_move(wk);
            return;
        }
        wk->unk_022 = owner->frame->unk_13;
        ef_char_set(wk, eff_anim, owner->frame->unk_13);
        return;
    }
    wk->unk_002 = EFCT24_INACTIVE;
    wk->unk_022 = 0;
}

static void pls24_move(PLW *wk);
PLW *pls24_set(PLW *owner, s32 kind);
PLW *pls24_set(PLW *owner, s32 kind) {
    PLW *wk;

    wk = Pull_work(0, 0, 0);
    if (wk != 0) {
        wk->move = pls24_move;
        wk->unk_020 = kind;
        wk->owner = owner;
        wk->unk_001 = owner->unk_001;
        wk->unk_08C = owner->unk_548;
        wk->unk_08E = 0;
        wk->unk_000 = EFCT24_ACTIVE;
    }
    return wk;
}

extern void (*pls24_jmp_tbl__126[2])(PLW *);
static void pls24_move(PLW *wk) {
    PLW *owner;

    owner = wk->owner;
    *(V4f *)&wk->alpha = *(V4f *)&owner->alpha;
    wk->disp_flags = owner->disp_flags;
    *(V3f *)&wk->unk_048 = *(V3f *)&owner->unk_048;
    if (special_req_ck() == 0) {
        pls24_jmp_tbl__126[wk->unk_020](wk);
    }
}
