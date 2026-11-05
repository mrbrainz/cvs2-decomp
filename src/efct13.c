#include "common.h"
#include "plw.h"
#include "m2c.h"
typedef struct { f32 x, y, z; } V3f;
void efct13_die();
s32 Push_work();
void efct13_ers();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
void efct13_main(PLW *wk);
s32 efct13_set();
s32 efct13_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct13_main;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 0;
        temp_v0->unk_000 = 1;
        temp_v0->unk_023 = (s8) M2C_FIELD(arg0, s8 *, 0x548);
    }
    return (s32) temp_v0;
}

typedef struct { f32 a, b, c, d; } V4f;
extern void (*efct13_jmp_tbl__44[])();
void efct13_main(PLW *wk) {
    PLW *temp_v1;

    temp_v1 = wk->owner;
    wk->unk_024 = temp_v1->unk_024;
    wk->unk_08B = temp_v1->unk_08B - 1;
    wk->disp_flags = temp_v1->disp_flags;
    *(V4f *)((u8 *)wk + 0x60) = *(V4f *)((u8 *)temp_v1 + 0x60);
    *(V3f *)((u8 *)wk + 0x48) = *(V3f *)((u8 *)temp_v1 + 0x48);
    if (special_req_ck() == 0) {
        efct13_jmp_tbl__44[wk->unk_004](wk);
    }
}

void efct13_int(PLW *wk);
void efct13_int(PLW *wk) {
    PLW *temp_t1;
    u8 *temp_t2;

    temp_t1 = wk->owner;
    wk->unk_004 += 1;
    wk->unk_002 = 0;
    wk->cd = temp_t1->cd;
    wk->unk_022 = 0;
    temp_t2 = temp_t1->cd->anim;
    M2C_FIELD(wk, u8 **, 0xC0) = &temp_t2[M2C_FIELD(temp_t2, s32 *, 0xC)];
    *(V3f *)&wk->pos_fx_x = *(V3f *)&temp_t1->pos_fx_x;
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_t1->disp_prio;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

extern void (*efct13_mov_jp__56[2])();
void efct13_mov();
void efct13_mov(PLW *wk) {
    if (wk->unk_001 != wk->owner->unk_001) {
        Push_work();
        return;
    }
    efct13_mov_jp__56[wk->unk_020]();
}

INCLUDE_ASM("asm/nonmatchings/efct13", type_0000_001815E0);

void efct13_die(PLW *wk) {
    wk->unk_004 += 1;
    wk->unk_002 = 0;
}

void efct13_ers(PLW *wk) {
    Push_work();
}
