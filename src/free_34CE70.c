#include "common.h"
#include "plw.h"
#include "m2c.h"

void clear_hchar(void *arg0);
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s8 unk_14;
    s8 unk_15;
    s8 unk_16;
    s8 unk_17;
    s8 unk_18;
    s8 unk_19;
} HCHAR_IN;
extern u8 hchar[0x8C0];
void init_hchar(void);
void init_hchar(void) {
    HCHAR_IN *p;

    p = (HCHAR_IN *)hchar;
    do {
        clear_hchar(p);
        p++;
    } while (p < (HCHAR_IN *)(hchar + sizeof(hchar)));
}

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

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
} BSMEM_BS;
typedef struct {
    s32 unk_00;
    s32 unk_04;
    BSMEM_BS *bsmem;
    s32 unk_0C;
    s32 unk_10;
    s8 unk_14;
    s8 unk_15;
    s8 unk_16;
    s8 unk_17;
    s8 unk_18;
    s8 unk_19;
} HCHAR_BS;
s32 concat_bslen(s32 arg0, s32 arg1);
s32 concat_bslen(s32 arg0, s32 arg1);
s32 concat_bslen(s32 arg0, s32 arg1) {
    s32 total;
    HCHAR_BS *hc;
    s32 bslen;
    BSMEM_BS *bs;

    hc = (HCHAR_BS *)(hchar + arg0 * 0x1C);
    total = 0;
    for (; arg0 < arg1; total += bslen, arg0 += bslen, hc += bslen) {
        bslen = hc->unk_15;
        if (bslen == 0) {
            return -1;
        }
        bs = hc->bsmem;
        if (bs != 0 && bs != (BSMEM_BS *)-1 && bs->unk_02 != 0x28) {
            break;
        }
    }
    if (total == 0 || arg0 >= arg1) {
        return total;
    }
    return total + bslen;
}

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

void *alloc_mem(void);
typedef struct {
    u8 unk_00;
    u8 unk_01;
    u16 unk_02;
    u16 unk_04;
} ENTSYN;
typedef struct {
    s16 unk_00;
    u8 pad_02[6];
    s64 unk_08;
    s8 unk_10;
    u8 pad_11[3];
    s16 unk_14;
    ENTSYN syn[1];
} ENTBUF;
typedef struct CHMEM_MK {
    s16 unk_00;
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
    s64 unk_08;
    u16 unk_10;
    struct CHMEM_MK *next;
} CHMEM_MK;
void *make_chmem(s32 arg0, ENTBUF *ent);
void *make_chmem(s32 arg0, ENTBUF *ent);
void *make_chmem(s32 arg0, ENTBUF *ent) {
    s32 len;
    s64 id;
    s32 n;
    ENTSYN *syn;
    CHMEM_MK *top;
    CHMEM_MK *prev;
    CHMEM_MK *p;

    n = ent->unk_14;
    len = ent->unk_00;
    id = ent->unk_08;
    syn = ent->syn;
    top = 0;
    prev = 0;
    while (n-- != 0) {
        if ((p = alloc_mem()) == 0) {
            break;
        }
        if (top == 0) {
            top = p;
        }
        p->unk_00 = len;
        p->unk_02 = syn->unk_00;
        p->unk_03 = syn->unk_01;
        p->unk_08 = id;
        p->unk_10 = syn->unk_04;
        p->next = 0;
        if (prev != 0) {
            prev->next = p;
        }
        prev = p;
        syn++;
    }
    return top;
}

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

typedef struct BSMEM_CK {
    s16 unk_00;
    u8 unk_02;
    u8 unk_03;
    s32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    struct BSMEM_CK *next;
} BSMEM_CK;
typedef struct {
    s32 unk_00;
    CHMEM_NODE *chmem;
    BSMEM_CK *bsmem;
    s32 unk_0C;
    s32 unk_10;
    s8 unk_14;
    s8 unk_15;
    s8 unk_16;
    s8 unk_17;
    s8 unk_18;
    s8 unk_19;
} HCHAR_CK;
extern u8 null_chmem[];
BSMEM_CK *make_bsmem(s32, s32, CHMEM_NODE *);
s32 bs_check(s32 arg0, s32 arg1);
s32 bs_check(s32 arg0, s32 arg1);
s32 bs_check(s32 arg0, s32 arg1) {
    HCHAR_CK *hc;
    CHMEM_NODE *ch;
    BSMEM_CK *bs;

    hc = (HCHAR_CK *)(hchar + arg0 * 0x1C);
    ch = hc->chmem;
    if (ch != (CHMEM_NODE *)-1) {
        for (; ch != 0; ch = ch->next) {
            bs = make_bsmem(arg0, arg1, ch);
            if (bs == (BSMEM_CK *)-1) {
                if (hc->bsmem != 0) {
                    free_bsmemlist((s32) hc->bsmem);
                    hc->bsmem = 0;
                }
                return 0;
            }
            if (bs != 0) {
                hchar_addbsmem(arg0, bs);
            }
        }
    }
    bs = make_bsmem(arg0, arg1, (CHMEM_NODE *)null_chmem);
    if (bs == (BSMEM_CK *)-1) {
        if (hc->bsmem != 0) {
            free_bsmemlist((s32) hc->bsmem);
            hc->bsmem = 0;
        }
        return 0;
    }
    if (bs != 0) {
        hchar_addbsmem(arg0, bs);
    }
    if (hc->bsmem == 0) {
        if ((bs = alloc_mem()) == 0) {
            return -1;
        }
        bs->unk_00 = muhenkan(arg0, arg1);
        bs->unk_02 = 0x28;
        bs->unk_03 = 0;
        bs->unk_04 = 0;
        bs->unk_08 = 0;
        bs->unk_0A = 0;
        bs->next = 0;
        hc->bsmem = bs;
        return 1;
    }
    return 1;
}
