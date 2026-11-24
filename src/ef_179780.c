#include "common.h"
#include "plw.h"
static void ef_fire_pl_die();
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void ef_fire_die();
extern void (*ef_fire_jmp_tbl__65[])();
static void ef_fire_move();
#include "m2c.h"
s32 Push_work();
void ef_fire_ers();

typedef struct { u8 pad[0x18a]; u8 first; u8 pad2[10]; u8 second; } StatusW;
static s32 status_check(StatusW *arg0);
void *Pull_work(s32 arg0, s32 arg1, s32 arg2);
void ef_fire_set(PLW *wk);
void ef_fire_set(PLW *wk) {
    s32 i;
    PLW *ef;

    if (status_check((void *)wk) == -1) {
        return;
    }
    for (i = 0; i < 4; i++) {
        ef = (PLW *)Pull_work(0, 3, 0);
        if (ef == 0) {
            ef_fire_pl_die(wk);
            return;
        }
        ef->move = (void (*)(struct PLW *))ef_fire_move;
        ef->owner = wk;
        ef->unk_001 = wk->unk_001;
        ef->disp_flags = 1;
        ef->unk_023 = i;
        ef->unk_08D[0] = 0;
        ef->vel_x = ((u8 *)wk)[0x18A];
        ef->unk_020 = 0;
        ef->timer = 0;
        ef->timer2 = 0;
        ef->unk_026 = 4;
        ef->unk_027 = 1;
        ef->unk_024 = wk->unk_024;
        ef->unk_08B = -1;
    }
}

static s32 status_check(StatusW *arg0) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = arg0->first;
    if (temp_v1 == 0) {
        arg0->first = (u8) arg0->second;
        return 0;
    }
    temp_v0 = arg0->second;
    if (temp_v1 == temp_v0) {
        return -1;
    }
    arg0->first = temp_v0;
    return 0;
}

static void ef_fire_move(void *arg0) {
    ef_fire_jmp_tbl__65[M2C_FIELD(arg0, s8 *, 4)]();
}

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_int);

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_mov);

static void ef_fire_pl_die(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x64) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x68) = 0x3F800000;
    M2C_FIELD(arg0, s32 *, 0x6C) = 0x3F800000;
}

void ef_fire_die(void *arg0) {
    M2C_FIELD(arg0, s8 *, 2) = 0;
    ef_fire_ers();
}

void ef_fire_ers(void) {
    Push_work();
}

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_sub_ini);
