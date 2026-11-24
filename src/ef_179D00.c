#include "common.h"
#include "plw.h"
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void ef_piyo_die();
extern void (*ef_piyo_jmp_tbl__54[])();
static void ef_piyo_move();
#include "m2c.h"
s32 Push_work();
void ef_piyo_ers();

void ef_piyo_set(PLW *wk);
void ef_piyo_set(PLW *wk) {
    s32 i;
    PLW *ef;

    for (i = 0; i < 4; i++) {
        ef = (PLW *)Pull_work(0, 4, 0);
        if (ef == 0) {
            return;
        }
        ef->move = ef_piyo_move;
        ef->owner = wk;
        ef->unk_001 = wk->unk_001;
        ef->unk_08C = wk->unk_08C;
        ef->disp_flags = 0x11;
        ef->unk_023 = i;
        ef->dir = wk->dir;
        ef->unk_0AC = 0;
        ef->unk_024 = wk->unk_024;
        ef->unk_048 = 2.0f;
        ef->unk_04C = 2.0f;
        ef->unk_050 = 2.0f;
    }
}

static void ef_piyo_move(void *arg0) {
    ef_piyo_jmp_tbl__54[M2C_FIELD(arg0, s8 *, 4)]();
}

void pos_set(s32);
extern u8 model_work[];
extern struct { s16 x; s16 y; } piyo_pos_tbl[];
extern struct { u8 a; u8 b; u16 c; } sdt_tbl[];
void ef_piyo_int(void *arg0);
void ef_piyo_int(void *arg0) {
    s16 temp_a2;
    s32 temp_a1;
    s32 temp_a3;
    s32 var_v1;
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    M2C_FIELD(arg0, s32 *, 0x90) = sdt_tbl[M2C_FIELD(arg0, s8 *, 0x23)].a;
    temp_a2 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    M2C_FIELD(arg0, s16 *, 0x88) = temp_a2;
    M2C_FIELD(arg0, u8 **, 0x2C) = (u8 *) (model_work + 0x20);
    M2C_FIELD(arg0, u16 *, 0xAC) = sdt_tbl[M2C_FIELD(arg0, s8 *, 0x23)].c;
    if (M2C_FIELD(temp_v0, s8 *, 0xA4) == 0) {
        var_v1 = M2C_FIELD(temp_v0, s16 *, 0x3E) + piyo_pos_tbl[M2C_FIELD(temp_v0, s8 *, 1)].x;
        M2C_FIELD(arg0, s32 *, 0x94) = var_v1;
    } else {
        var_v1 = M2C_FIELD(temp_v0, s16 *, 0x3E) - piyo_pos_tbl[M2C_FIELD(temp_v0, s8 *, 1)].x;
        M2C_FIELD(arg0, s32 *, 0x94) = var_v1;
    }
    M2C_FIELD(arg0, s32 *, 0x98) = M2C_FIELD(temp_v0, s16 *, 0x42) + piyo_pos_tbl[M2C_FIELD(temp_v0, s8 *, 1)].y;
    pos_set((s32) arg0);
    M2C_FIELD(arg0, s8 *, 2) = 1;
}

void ef_piyo_mov(s32 a0);
void ef_piyo_mov(s32 a0) {
    s8 var_a1;
    void *temp_a2;

    temp_a2 = M2C_FIELD(a0, void **, 0x18);
    var_a1 = M2C_FIELD(a0, s8 *, 1);
    if (var_a1 != M2C_FIELD(temp_a2, s8 *, 1)) {
        M2C_FIELD(a0, s8 *, 2) = 0;
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        return;
    }
    if ((M2C_FIELD(temp_a2, u8 *, 0x19A) == 0) && ((M2C_FIELD(temp_a2, s8 *, 4) != 1) || (M2C_FIELD(temp_a2, s8 *, 5) != 1) || (M2C_FIELD(temp_a2, s8 *, 6) != 1) || (M2C_FIELD(temp_a2, u8 *, 0x186) != 6))) {
        M2C_FIELD(a0, s8 *, 2) = 0;
        M2C_FIELD(a0, s8 *, 4) = (s8) (M2C_FIELD(a0, s8 *, 4) + 1);
        return;
    }
    pos_set(a0);
}

INCLUDE_ASM("asm/nonmatchings/ef_179D00", pos_set);

void ef_piyo_die(void *arg0) {
    M2C_FIELD(arg0, s8 *, 4) = (s8) (M2C_FIELD(arg0, s8 *, 4) + 1);
    M2C_FIELD(arg0, s8 *, 2) = 0;
}

void ef_piyo_ers(void) {
    Push_work();
}
