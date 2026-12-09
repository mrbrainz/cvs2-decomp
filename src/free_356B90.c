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

void free_mem(s32 mem);
void free_mem(s32 mem) {
    *(void ***)mem = free_univ;
    free_univ = (void **)mem;
    mem_count++;
}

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
        free_mem((s32) list);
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

typedef struct BUNSETU {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ HINSI *unk_04;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ struct BUNSETU *unk_0C;
} BUNSETU;
s32 bs_point(BUNSETU *bs, s32 pos, s32 end);
void bs_ctd(BUNSETU *bs, s32 pos, s32 end);
typedef struct HCHAR {
    /* 0x00 */ s32 unk_00[2];
    /* 0x08 */ BUNSETU *unk_08;
    /* 0x0C */ s32 unk_0C[4];
} HCHAR;
extern HCHAR hchar[];
s32 bs_prefer(s32 pos, s32 end, s32 len);
s32 bs_prefer(s32 pos, s32 end, s32 len) {
    BUNSETU *bs;
    BUNSETU *best;
    HCHAR *hc;

    hc = &hchar[pos];
    for (bs = hc->unk_08; bs != 0; bs = bs->unk_0C) {
        if (len < 0 || bs->unk_00 == len) {
            if (bs_point(bs, pos, end) == -1) {
                return -1;
            }
        }
    }
    best = hc->unk_08;
    for (bs = best->unk_0C; bs != 0; bs = bs->unk_0C) {
        if (bs->unk_08 > best->unk_08) {
            best = bs;
        }
    }
    bs_ctd(best, pos, end);
    return best->unk_00;
}

s32 setu_point(BUNSETU *bs, BUNSETU *next);
s32 calc_point(s32 pos, BUNSETU *bs, BUNSETU *next);
s32 calc_point(s32 pos, BUNSETU *bs, BUNSETU *next) {
    s32 len1;
    s32 len2;
    s32 last;

    if (next == 0) {
        len1 = 0;
        len2 = bs->unk_00;
        last = 1;
    } else {
        len1 = bs->unk_00;
        len2 = next->unk_00;
        last = 0;
    }
    return bs->unk_0A + (len1 * 16 + len2 * 17) + setu_point(bs, next) + last * 50;
}

s32 ignore_syn(void *arg0);
extern HCHAR hchar[];
s32 calc_point(s32 pos, BUNSETU *bs, BUNSETU *next);
extern s32 henkan_mode;
s32 bs_point(BUNSETU *bs, s32 pos, s32 end) {
    s32 len;
    u16 point;
    BUNSETU *next;
    u16 max;

    if (ignore_syn(bs) != 0) {
        bs->unk_08 = 0;
        return 0;
    }
    len = bs->unk_00;
    if (bs->unk_02 == 0xFF || pos + len >= end) {
        max = calc_point(pos, bs, 0);
    } else {
        next = hchar[pos + len].unk_08;
        if (next == 0 && henkan_mode >= 3) {
            return -1;
        }
        for (max = 0; next != 0; next = next->unk_0C) {
            point = calc_point(pos, bs, next);
            if (point > max) {
                max = point;
            }
        }
    }
    bs->unk_08 = max;
    return 0;
}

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

extern HCHAR hchar[];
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

s32 ktu_match(u8 kind, u8 ktu, u8 syn, s32 point);
s32 syn_match(u8 a, u8 b, s32 point);
s32 josi_match(BUNSETU *bs, u8 kind, u8 syn, s32 point);
s32 setu_match(u8 setu, u8 syn, u8 ktu, s32 point, s32 add);
s32 setu_point(BUNSETU *bs, BUNSETU *next) {
    u8 kind;
    s32 point;
    u8 syn;
    u8 ktu;
    HINSI *hinsi;
    u8 setu;

    point = 0;
    ktu = setu = 0;
    if ((kind = bs->unk_02) >= 0x2D && kind <= 0x38) {
        setu = bs->unk_03;
    } else {
        ktu = bs->unk_03;
    }
    if (next == 0) {
        syn = 0;
    } else if ((hinsi = next->unk_04) == 0) {
        syn = 0;
    } else {
        if ((syn = hinsi->unk_02) == 0x28) {
            return 0;
        }
        if (syn == 0x29 || (syn == 0x19 && hinsi->unk_00 > 0) || (syn == 0x1F && hinsi->unk_08 == 0xFFFFFFFFFFFFFFFFULL)) {
            point += 20;
        }
    }
    if ((hinsi = bs->unk_04) != 0) {
        if (hinsi->unk_02 == 0x19 && hinsi->unk_00 == 0) {
            point += 10;
        } else if ((u32)(hinsi->unk_02 - 0x1B) < 2) {
            point += 3;
        } else if (hinsi->unk_02 == 0x1A) {
            point += 2;
        } else if (hinsi->unk_02 <= 0x19 || hinsi->unk_02 >= 0x1F) {
            point += 1;
        }
    }
    if (ktu != 0 || kind == 0xD) {
        return ktu_match(kind, ktu, syn, point);
    }
    if (kind == 0x2D) {
        return setu_match(setu, syn, 0xFF, point, 0);
    }
    if (syn >= 0x32 && syn <= 0x38) {
        return setu_match(next->unk_04 ? next->unk_04->unk_03 : (u8)0, kind, ktu, point, 2);
    }
    if (kind >= 0x14 && kind < 0xC0) {
        return syn_match(kind, syn, point);
    }
    if (kind >= 0xC0) {
        return josi_match(bs, kind, syn, point);
    }
    return point;
}

s32 ktu_match(u8 kind, u8 ktu, u8 syn, s32 point) {
    if (kind == 0xD && ktu == 0) {
        if (syn > 0 && syn < 0x18) {
            return point + 3;
        }
    } else if (ktu >= 4 && ktu < 7 && syn > 0 && syn < 0x18) {
        if (kind == 0x8D || (kind == 0x8E && ktu == 6)) {
            return point + 10;
        }
        if (kind < 0x8D) {
            return point + 3;
        }
    } else if (ktu == 8 && syn >= 0x14 && syn < 0x19) {
        if ((kind >= 0x80 && kind <= 0x8E) || kind == 0x92 || kind == 0x94 || kind == 0xA0 || kind == 0xA2 ||
            (u32)(kind - 0xAE) <= 1 || kind == 0xB1 || kind == 1 || (kind >= 0xA && kind <= 0xC)) {
            return point + 15;
        }
        return point + 3;
    }
    return point;
}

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

s32 josi_match(BUNSETU *bs, u8 kind, u8 syn, s32 point) {
    s32 n;
    HINSI *hinsi;

    n = 0;
    hinsi = bs->unk_04;
    if (hinsi != 0 && ((hinsi->unk_02 >= 0x14 && hinsi->unk_02 <= 0x19) || hinsi->unk_02 == 0x32)) {
        n++;
        if (hinsi->unk_00 + 1 == bs->unk_00) {
            n++;
        }
    }
    if (kind == 0xC7) {
        return (syn > 0 && syn <= 0xD) ? point + 30 : point + 25;
    }
    if (kind == 0xC8) {
        if (syn == 0) {
            return point;
        }
        return (n == 2) ? point + 20 : point + 5;
    }
    if (kind == 0xC1 || kind == 0xE1) {
        return (n == 2) ? point + 5 : point;
    }
    if ((u32)(kind - 0xC4) <= 1 || (kind >= 0xCE && kind <= 0xD1)) {
        if ((syn > 0 && syn <= 0xD) || (syn >= 0x16 && syn <= 0x17)) {
            return point + 5;
        }
        return point;
    }
    if (kind == 0xC2) {
        if (syn == 0) {
            return point;
        }
        if (n == 2) {
            point += 3;
        }
        return point;
    }
    if (kind >= 0xFC && kind <= 0xFD && syn > 0 && syn <= 0x17) {
        return point + 18;
    }
    if ((kind == 0xFA || kind == 0xFE) && syn >= 0x14 && syn <= 0x18) {
        return point + 18;
    }
    return point;
}

s32 setu_match(u8 setu, u8 syn, u8 ktu, s32 point, s32 add) {
    s32 n;

    n = 0;
    switch (setu) {
    case 0:
        if ((syn >= 0x14 && syn <= 0x19) || syn == 0x32) {
            n = 15;
        }
        break;
    case 1:
        if (syn == 0x1A) {
            n = 15;
        }
        break;
    case 2:
        if (syn == 0x1B || syn == 0x1C) {
            n = 20;
        }
        break;
    case 3:
        if (syn == 0x1F || syn == 0x38) {
            n = 20;
        }
        break;
    case 4:
        if (syn == 0x16) {
            n = 20;
        }
        break;
    case 5:
        if (ktu == 0xFF) {
            if (syn > 0 && syn <= 0xD) {
                n = 15;
            }
        } else if ((syn >= 0x80 && syn <= 0x8B && ktu == 4) || (syn == 0xD && ktu == 0)) {
            n = 15;
        }
        break;
    case 6:
        if (syn >= 0x14 && syn <= 0x19) {
            n = 15;
        } else if (syn == 0x1F || syn == 0x38) {
            n = 20;
        }
        break;
    case 7:
        if (syn == 0x1D) {
            n = 15;
        }
        break;
    case 8:
        if ((syn >= 0x14 && syn <= 0x19) || (syn > 0 && syn <= 0xD)) {
            n = 20;
        }
        break;
    }
    if (n == 0) {
        return point;
    }
    point = point + n + add;
    return point;
}
