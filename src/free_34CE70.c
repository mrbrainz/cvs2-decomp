#include "common.h"
#include "plw.h"
#include "m2c.h"

INCLUDE_ASM("asm/nonmatchings/free_34CE70", init_hchar);

void clear_hchar(void *arg0);
void clear_hchar(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = -1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s8 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x15) = 0;
    M2C_FIELD(arg0, s8 *, 0x16) = 0;
    M2C_FIELD(arg0, s8 *, 0x17) = -1;
    M2C_FIELD(arg0, s8 *, 0x18) = -1;
    M2C_FIELD(arg0, s8 *, 0x19) = -1;
}

extern u8 hchar[];
void free_hchar_one(void *arg0, s32 arg1);
void free_hchar(s32 arg0, s32 arg1, M2C_UNK arg2);
void free_hchar(s32 arg0, s32 arg1, M2C_UNK arg2) {
    void *temp_s2;
    u8 *var_s1;

    temp_s2 = hchar + (arg1 * 0x1C);
    var_s1 = hchar + (arg0 * 0x1C);
    if ((u32) var_s1 < (u32) temp_s2) {
        do {
            free_hchar_one((void *)((u32) var_s1), arg2);
            var_s1 += 0x1C;
        } while ((u32) var_s1 < (u32) temp_s2);
    }
}

M2C_UNK free_bsmemlist(s32);
M2C_UNK free_chmemlist(s32);
void free_hchar_one(void *arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;

    if (arg1 == 0) {
        M2C_FIELD(arg0, s32 *, 0) = -1;
        ((struct { s8 p[0x18]; s8 v; } *)arg0)->v = -1;
        temp_a0 = M2C_FIELD(arg0, s32 *, 4);
        if (temp_a0 != -1) {
            free_chmemlist(temp_a0);
        }
        ((struct { s8 p[0x4]; s32 v; } *)arg0)->v = 0;
        ((struct { s8 p[0x17]; s8 v; } *)arg0)->v = -1;
        ((struct { s8 p[0x19]; s8 v; } *)arg0)->v = -1;
        ((struct { s8 p[0x16]; s8 v; } *)arg0)->v = 0;
    }
    temp_a0_2 = M2C_FIELD(arg0, s32 *, 8);
    if ((temp_a0_2 != 0) && (temp_a0_2 != -1)) {
        free_bsmemlist(temp_a0_2);
    }
    ((struct { s8 p[0x8]; s32 v; } *)arg0)->v = 0;
    temp_a0_3 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_a0_3 != 0) {
        free_khmemlist(temp_a0_3);
    }
    ((struct { s8 p[0xc]; s32 v; } *)arg0)->v = 0;
    ((struct { s8 p[0x10]; s32 v; } *)arg0)->v = 0;
    ((struct { s8 p[0x14]; s8 v; } *)arg0)->v = 0;
    ((struct { s8 p[0x15]; s8 v; } *)arg0)->v = 0;
}

INCLUDE_ASM("asm/nonmatchings/free_34CE70", henkan);

INCLUDE_ASM("asm/nonmatchings/free_34CE70", concat_bslen);

extern u8 kana_ustr[];
s32 not_bhead(u8);
s32 muhenkan(s32 arg0, s32 arg1);
s32 muhenkan(s32 arg0, s32 arg1) {
    s32 i;

    for (i = arg0 + 1; i < arg1; i++) {
        if (not_bhead(kana_ustr[i]) == 0) {
            break;
        }
    }
    return i - arg0;
}

INCLUDE_ASM("asm/nonmatchings/free_34CE70", fl_check);

INCLUDE_ASM("asm/nonmatchings/free_34CE70", ch_check);

INCLUDE_ASM("asm/nonmatchings/free_34CE70", make_chmem);

typedef struct CHMEM_NODE {
    u8 pad[0x14];
    struct CHMEM_NODE *next;
} CHMEM_NODE;
void hchar_addchmem(s32 arg0, void *arg1);
void hchar_addchmem(s32 arg0, void *arg1);
void hchar_addchmem(s32 arg0, void *arg1) {
    CHMEM_NODE **pp;

    for (pp = (CHMEM_NODE **)(hchar + arg0 * 0x1C + 4); *pp != 0; pp = &(*pp)->next) {
    }
    *pp = (CHMEM_NODE *)arg1;
}

typedef struct {
    s16 unk_00;
    s8 unk_02;
    s8 unk_03;
    s32 unk_04;
    u64 unk_08;
    s16 unk_10;
    s16 unk_12;
    s32 unk_14;
} CHMEM_DM;
void *alloc_mem(void);
void add_dummy_chmem(s32 arg0, s32 arg1, s32 arg2);
void add_dummy_chmem(s32 arg0, s32 arg1, s32 arg2) {
    CHMEM_DM *p;

    if ((p = (CHMEM_DM *)alloc_mem()) != 0) {
        p->unk_00 = arg1;
        p->unk_02 = arg2;
        p->unk_03 = 0;
        p->unk_08 = 0xFFFFFFFFFFFFFFFFULL;
        p->unk_10 = 0;
        p->unk_14 = 0;
        hchar[arg0 * 0x1C + 0x17] = arg1 + 1;
        hchar_addchmem(arg0, p);
    }
}

INCLUDE_ASM("asm/nonmatchings/free_34CE70", bs_check);
