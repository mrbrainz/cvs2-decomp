#include "common.h"
#include "plw.h"
#include "m2c.h"
void efct0a_ers();
void efct0a_die();

void *Pull_work(M2C_UNK, M2C_UNK, M2C_UNK);
void efct0a_move(void *a0);
s32 efct0a_set();
s32 efct0a_set(void *arg0) {
    PLW *temp_v0;

    temp_v0 = Pull_work(0, 0, 0);
    if (temp_v0 != 0) {
        temp_v0->move = (void (*)(PLW *))efct0a_move;
        temp_v0->owner = arg0;
        temp_v0->unk_001 = (s8) M2C_FIELD(arg0, s8 *, 1);
        temp_v0->unk_08C = (s8) M2C_FIELD(arg0, s8 *, 0x548);
        temp_v0->unk_08E = 0;
        temp_v0->unk_000 = 1;
    }
    return (s32) temp_v0;
}

extern s32 special_req_ck(void *obj);
extern void (*efct0a_jmp_tbl__44[])(void *obj);
void efct0a_move(void *a0) {
    struct pos3 { f32 x, y, z; };
    u8 *obj = (u8 *)a0;
    u8 *src = *(u8 **)(obj + 0x18);
    s32 type;

    *(s8 *)(obj + 0x24) = *(s8 *)(src + 0x24);
    *(s8 *)(obj + 0x8B) = *(s8 *)(src + 0x8B) - 1;

    *(struct pos3 *)((u8 *)obj + 0x48) = *(struct pos3 *)((u8 *)src + 0x48);

    if (special_req_ck(obj) == 0) {
        type = *(s8 *)(obj + 0x4);
        efct0a_jmp_tbl__44[type](obj);
    }
}

void efct0a_int(PLW *wk);
void efct0a_int(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    wk->unk_004 += 1;
    wk->cd = temp_s0->cd;
    wk->unk_022 = 0;
    efct0a_char_set(wk);
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
    wk->unk_0A5[0] = 1;
    wk->disp_prio = temp_s0->disp_prio;
    wk->dir = temp_s0->dir;
    wk->unk_0A8[1] = 0x10;
    wk->unk_0A8[0] = 0x10;
    wk->unk_0A8[3] = 0x20;
    wk->unk_0A8[2] = 0x20;
    wk->unk_026 = 4;
    wk->unk_027 = 1;
}

void efct0a_mov(PLW *wk);
void efct0a_mov(PLW *wk) {
    typedef struct { float x, y, z; } EffectPosition;
    PLW *temp_s0;

    temp_s0 = wk->owner;
    if (wk->unk_001 != temp_s0->unk_001) {
        Push_work();
        return;
    }
    efct0a_char_set(wk);
    wk->dir = temp_s0->dir;
    *(EffectPosition *)((char *)wk + 0x3C) = *(EffectPosition *)((char *)temp_s0 + 0x3C);
}

void efct0a_die(PLW *wk) {
    wk->unk_004 += 1;
    efct0a_ers(wk);
}

void efct0a_ers(PLW *wk) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/efct0a", efct0a_char_set);
