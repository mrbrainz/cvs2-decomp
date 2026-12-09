#include "common.h"
#include "plw.h"
#include "m2c.h"

extern void **free_univ;
extern s32 mem_count;
void *alloc_mem(void);
void *alloc_mem(void) {
    void **temp_v0;

    temp_v0 = free_univ;
    if (temp_v0 == 0) {
        return 0;
    }
    free_univ = (void **) *temp_v0;
    mem_count -= 1;
    return temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/free_356B90", free_mem);

void free_pwmemlist(void *arg0);
void free_pwmemlist(void *arg0) {
    void *temp_s0;
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 != 0) {
        do {
            temp_s0 = M2C_FIELD(var_a0, void **, 8);
            free_mem((s32) var_a0);
            var_a0 = temp_s0;
        } while (temp_s0 != 0);
    }
}

typedef struct HINSI {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u64 unk_08;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ struct HINSI *unk_14;
} HINSI;
void dic_freeentid(u64);
void free_chmemlist(HINSI *list);
void free_chmemlist(HINSI *list) {
    HINSI *next;
    u64 id;

    id = 0xFFFFFFFFFFFFFFFFULL;
    while (list != 0) {
        next = list->unk_14;
        if (id == 0xFFFFFFFFFFFFFFFFULL || list->unk_08 != id) {
            if (list->unk_08 != 0xFFFFFFFFFFFFFFFFULL) {
                dic_freeentid(list->unk_08);
            }
        }
        id = list->unk_08;
        free_mem(list);
        list = next;
    }
}

void free_bsmemlist(void *arg0);
void free_bsmemlist(void *arg0) {
    void *temp_s0;
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 != 0) {
        do {
            temp_s0 = M2C_FIELD(var_a0, void **, 0xC);
            free_mem((s32) var_a0);
            var_a0 = temp_s0;
        } while (temp_s0 != 0);
    }
}

void free_khmemlist(s32 arg0);
void free_khmemlist(s32 arg0) {
    s32 temp_s0;
    s32 var_a0;

    var_a0 = arg0;
    if (var_a0 != 0) {
        do {
            temp_s0 = M2C_FIELD(var_a0, s32 *, 0x10);
            free_mem(var_a0);
            var_a0 = temp_s0;
        } while (temp_s0 != 0);
    }
}

void free_klmemlist(void *arg0);
void free_klmemlist(void *arg0) {
    void *temp_s0;
    void *var_a0;

    var_a0 = arg0;
    if (var_a0 != 0) {
        do {
            temp_s0 = M2C_FIELD(var_a0, void **, 0xC);
            free_mem((s32) var_a0);
            var_a0 = temp_s0;
        } while (temp_s0 != 0);
    }
}

INCLUDE_ASM("asm/nonmatchings/free_356B90", bs_prefer);

INCLUDE_ASM("asm/nonmatchings/free_356B90", calc_point);

INCLUDE_ASM("asm/nonmatchings/free_356B90", bs_point);

typedef struct BUNSETU {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ HINSI *unk_04;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ struct BUNSETU *unk_0C;
} BUNSETU;
typedef struct HCHAR {
    /* 0x00 */ s32 unk_00[2];
    /* 0x08 */ BUNSETU *unk_08;
    /* 0x0C */ s32 unk_0C[4];
} HCHAR;
extern HCHAR hchar[];
void bs_prefix(s32 pos);
void bs_prefix(s32 pos) {
    HCHAR *hc;
    BUNSETU *bs;

    hc = &hchar[pos];
    for (bs = hc->unk_08; bs != 0; bs = bs->unk_0C) {
        bs->unk_0A = 0;
        if (bs->unk_04 != 0 && bs->unk_04->unk_02 == 0x19 && bs->unk_04->unk_00 == 0) {
            bs->unk_0A = 10;
        }
    }
}

s32 ignore_syn(void *arg0);
extern HCHAR hchar[];
s32 setu_point(BUNSETU *, BUNSETU *);
void bs_ctd(BUNSETU *bs, s32 pos, s32 end);
void bs_ctd(BUNSETU *bs, s32 pos, s32 end) {
    BUNSETU *next;
    s32 point;
    s32 len;

    len = bs->unk_00;
    if (bs->unk_02 == 0xFF || pos + len >= end) {
        return;
    }
    next = hchar[pos + len].unk_08;
    if (next == 0) {
        return;
    }
    while (next != 0) {
        next->unk_0A = 0;
        if (!ignore_syn(next) && (point = setu_point(bs, next)) > 0) {
            next->unk_0A = point;
        }
        next = next->unk_0C;
    }
}

s32 ignore_syn(void *arg0) {
    u8 temp_v1;
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg0, void **, 4);
    if (temp_v0 != 0) {
        temp_v1 = M2C_FIELD(temp_v0, u8 *, 2);
        if (temp_v1 != 0x28) {
            if (temp_v1 == 0x29) {
                goto block_4;
            }
            goto block_5;
        }
block_4:
        return 1;
    }
block_5:
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/free_356B90", setu_point);

INCLUDE_ASM("asm/nonmatchings/free_356B90", ktu_match);

s32 syn_match(u8 a, u8 b, s32 point);
s32 syn_match(u8 a, u8 b, s32 point) {
    if (a >= 0x14 && a < 0x19) {
        if (b >= 0x14 && b < 0x19) {
            return point + 3;
        }
        return point;
    }
    if (a == 0x1F && b == 0x1F) {
        return point + 15;
    }
    if (a == 0x21 || (u32)(a - 0x26) < 2) {
        return point + 20;
    }
    if (a == 0x20 || a == 0x22) {
        return point + 15;
    }
    if (a == 0x1B && b == 0x1C) {
        return point + 20;
    }
    if (a == 0x1A && b == 0x1A) {
        return point + 5;
    }
    return point;
}

INCLUDE_ASM("asm/nonmatchings/free_356B90", josi_match);

INCLUDE_ASM("asm/nonmatchings/free_356B90", setu_match);
