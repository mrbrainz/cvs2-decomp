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

INCLUDE_ASM("asm/nonmatchings/ef_179780", ef_fire_set);

typedef struct { u8 pad[0x18a]; u8 first; u8 pad2[10]; u8 second; } StatusW;
static s32 status_check(StatusW *arg0);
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
