#include "common.h"
#include "plw.h"
#include "m2c.h"

extern u8 hchar[];
void unify_bsmem(s32 arg0, s32 arg1);
void unify_bsmem(s32 arg0, s32 arg1) {
    void **var_s1;
    u8 *temp_v1;
    u8 *var_a0;

    temp_v1 = hchar + (arg0 * 0x1C);
    var_a0 = M2C_FIELD(temp_v1, void **, 8);
    var_s1 = (void *) (temp_v1 + 8);
    if (var_a0 != 0) {
        do {
            if (M2C_FIELD(var_a0, s16 *, 0) == arg1) {
                var_s1 = (void *) (var_a0 + 0xC);
            } else {
                *var_s1 = M2C_FIELD(var_a0, void **, 0xC);
                free_mem((s32) var_a0);
            }
            var_a0 = *var_s1;
        } while (var_a0 != 0);
    }
}

extern s32 kana_len;
extern u8 hchar[];
extern s32 im_state;
s32 bunsetu_len(s32 arg0);
s32 bunsetu_len(s32 arg0) {
    void *temp_a0;

    if (arg0 >= kana_len) {
        return 0;
    }
    temp_a0 = hchar + (arg0 * 0x1C);
    if ((im_state == 2) && (M2C_FIELD(temp_a0, s8 *, 0x14) == 0)) {
        return 0;
    }
    return (s32) M2C_FIELD(temp_a0, s8 *, 0x15);
}

extern u8 hchar[];
void save_fst_bslen(s32 arg0);
void save_fst_bslen(s32 arg0) {
    struct { s8 p[0x16]; s8 v; } *fa_temp_a0_16;
    void *temp_a0;

    temp_a0 = hchar + (arg0 * 0x1C);

    fa_temp_a0_16 = (void *)temp_a0;
    if ((fa_temp_a0_16->v == 0) && (M2C_FIELD(temp_a0, s8 *, 0x14) != 0)) {
        fa_temp_a0_16->v = (s8) M2C_FIELD(temp_a0, s8 *, 0x15);
    }
}

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 plus;
    u8 unk3;
} PWORD;
extern s32 henkan_mode;
extern u8 pluswd[];
extern PWORD pword[];
extern s16 pwordmap[];
PWORD *srch_pword(u8 *str, s32 len, s32 *maxlen);
PWORD *srch_pword(u8 *str, s32 len, s32 *maxlen) {
    PWORD *p;
    u8 *s;
    s32 n;
    s32 rem;
    PWORD *top;
    s32 cnt;
    u8 *w;
    s32 max;
    u8 c;

    max = 1;
    if (*str < 0xA0) {
        *maxlen = max;
        return 0;
    }
    c = *str - 0xA0;
    p = &pword[pwordmap[c + 1]] - 1;
    top = &pword[pwordmap[c]];
    for (; p >= top; p--) {
        w = &pluswd[p->plus];
        s = str + 1;
        rem = len - 1;
        cnt = 1;
        n = *w++ - 1;
        for (;;) {
            if (n == 0) {
                if (max < cnt) {
                    max = cnt;
                }
                *maxlen = max;
                return p;
            }
            if (rem == 0) {
                if (henkan_mode >= 3) {
                    return (PWORD *)-1;
                }
                break;
            }
            cnt++;
            if (*w != *s) {
                if (max < cnt) {
                    max = cnt;
                }
                break;
            }
            s++;
            w++;
            rem--;
            n--;
        }
    }
    *maxlen = max;
    return 0;
}

s32 not_bhead(u8 c);
s32 is_kuten(u8 arg0);
typedef struct PWLIST {
    s16 len;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    struct PWLIST *next;
} PWLIST;
extern u8 kana_ustr[];
s32 goku_connect(s32, s32, s32);
s32 setu_end(s32, s32);
void *alloc_mem(void);
void free_pwmemlist(void *);
PWLIST *pword_list(s32 pos, s32 end, s32 a, s32 b);
PWLIST *pword_list(s32 pos, s32 end, s32 a, s32 b) {
    PWORD *pw;
    PWLIST *list;
    s32 len;
    PWLIST *n;
    PWLIST *sub;
    PWORD **hp;

    list = 0;
    if (pos >= end) {
        return (henkan_mode < 3) ? 0 : (PWLIST *)-1;
    }
    hp = (PWORD **)(hchar + pos * 0x1C);
    pw = *hp;
    if (pw == (PWORD *)-1) {
        return (PWLIST *)-1;
    }
    if (pw == 0 && is_kuten(kana_ustr[pos]) && ((a & 0xFF) == 0 || setu_end(a, b))) {
        n = alloc_mem();
        n->len = 1;
        n->unk2 = n->unk4 = 0xFF;
        n->unk3 = n->unk5 = 0;
        n->next = 0;
        return n;
    }
    while (pw != 0) {
        if (setu_end(pw->unk0, pw->unk1) && ((a & 0xFF) == 0 || goku_connect(a, b, pw->unk0))) {
            len = pluswd[pw->plus];
            if (pos + len >= end || !not_bhead((&kana_ustr[pos])[len])) {
                n = alloc_mem();
                n->len = len;
                n->unk2 = n->unk4 = pw->unk0;
                n->unk3 = n->unk5 = pw->unk1;
                n->next = list;
                list = n;
            }
        }
        if ((s8)pw->unk3 == 0) {
            break;
        }
        pw -= (s8)pw->unk3;
    }
    pw = *hp;
    while (pw != 0) {
        if ((a & 0xFF) == 0 || goku_connect(a, b, pw->unk0)) {
            len = pluswd[pw->plus];
            sub = pword_list(pos + len, end, pw->unk0, pw->unk1);
            if (sub == (PWLIST *)-1) {
                free_pwmemlist(list);
                return (PWLIST *)-1;
            }
            if (sub != 0) {
                n = sub;
                for (;;) {
                    n->len += len;
                    n->unk2 = pw->unk0;
                    n->unk3 = pw->unk1;
                    if (n->next == 0) {
                        break;
                    }
                    n = n->next;
                }
                n->next = list;
                list = sub;
            }
        }
        if ((s8)pw->unk3 == 0) {
            break;
        }
        pw -= (s8)pw->unk3;
    }
    return list;
}

extern s32 henkan_mode;
s32 not_bhead(u8 c) {
    if ((u32)(henkan_mode - 1) < 2) {
        return 0;
    }
    switch (c) {
    case 0x9D:
    case 0xA1:
    case 0xA3:
    case 0xA5:
    case 0xA7:
    case 0xA9:
    case 0xC3:
    case 0xE3:
    case 0xE5:
    case 0xE7:
    case 0xEE:
    case 0xF2:
    case 0xF3:
        return 1;
    default:
        return 0;
    }
    return 0;
}

s32 is_kuten(u8 arg0) {
    if (arg0 >= 0xA0) {
        return 0;
    }
    switch (arg0) {
    case 0x20:
    case 0x21:
    case 0x2C:
    case 0x2E:
    case 0x3A:
    case 0x3B:
    case 0x3F:
    case 0x98:
    case 0x9B:
    case 0x9C:
        return 1;
    default:
        return 0;
    }
    return 0;
}

extern s32 api_funcent(void *);
s32 apiask_19_Henkan(s32 arg0, s32 arg1, s32 arg2);
s32 apiask_19_Henkan(s32 arg0, s32 arg1, s32 arg2) {
    s32 args[4];

    args[0] = 0x13;
    args[1] = arg0;
    args[2] = arg1;
    args[3] = arg2;
    return api_funcent(args);
}

s32 apiask_20_PrevKouho(s32 arg0, s32 arg1);
s32 apiask_20_PrevKouho(s32 arg0, s32 arg1)
{
    s32 args[3];

    args[0] = 0x14;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_21_NextKouho(void *arg0, void *arg1);
s32 apiask_21_NextKouho(void *arg0, void *arg1)
{
    u32 api_args[3];

    api_args[0] = 0x15;
    api_args[1] = (u32)arg0;
    api_args[2] = (u32)arg1;
    return api_funcent(api_args);
}

s32 apiask_24_AllKakutei(s32 arg0);
s32 apiask_24_AllKakutei(s32 arg0) {
    s32 args[2];

    args[0] = 0x18;
    args[1] = arg0;
    return api_funcent(args);
}

s32 apiask_25_FirstKakutei(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 apiask_25_FirstKakutei(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 args[6];

    args[0] = 0x19;
    args[1] = arg0;
    args[2] = arg1;
    args[3] = arg2;
    args[4] = arg3;
    args[5] = arg4;
    return api_funcent(args);
}

s32 apiask_28_OpenDic(void);
s32 apiask_28_OpenDic(void) {
    s32 sp1C;

    sp1C = 0x1C;
    return api_funcent(&sp1C);
}

s32 apiask_33_LongerKouho(s32 arg0, s32 arg1);
s32 apiask_33_LongerKouho(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x21;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_34_ShorterKouho(s32 arg0, s32 arg1);
s32 apiask_34_ShorterKouho(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x22;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_35_PrevBunsetu(s32 arg0, s32 arg1);
s32 apiask_35_PrevBunsetu(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x23;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_36_NextBunsetu(s32 arg0, s32 arg1);
s32 apiask_36_NextBunsetu(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x24;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_37_FirstHenkanToKata(s32 arg0, s32 arg1);
s32 apiask_37_FirstHenkanToKata(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x25;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 apiask_38_FirstHenkanToHira(s32 arg0, s32 arg1);
s32 apiask_38_FirstHenkanToHira(s32 arg0, s32 arg1) {
    s32 args[3];

    args[0] = 0x26;
    args[1] = arg0;
    args[2] = arg1;
    return api_funcent(args);
}

s32 kwin_length(void);
s32 kwin_length(void)
{
    return 0x48;
}

s32 nwin_length(void);
s32 nwin_length(void) {
    return 0x48;
}

extern void *ekana_buf;
extern u8 kana_buf[];
extern void *pkana_buf;
extern void *e_ustr;
extern u8 kana_ustr[];
extern void *p_ustr;
extern void *cinpc_buf;
extern void *einpc_buf;
extern u8 inpc_buf[];
extern void *pinpc_buf;
extern void *qinpc_buf;
void init_roman(void);
void init_roman(void) {
    pinpc_buf = qinpc_buf = cinpc_buf = einpc_buf = inpc_buf;
    pkana_buf = ekana_buf = kana_buf;
    kana_len = 0;
    p_ustr = e_ustr = kana_ustr;
}

M2C_UNK free_hchar(M2C_UNK, M2C_UNK, M2C_UNK);
void init_roman(void);
void init_edit0(void);
void init_edit0(void) {
    init_roman();
    free_hchar(0, 0x50, 0);
    clear_prevwd();
}

INCLUDE_ASM("asm/nonmatchings/apiask", trans_roman);

extern s32 kana_buf_size;
extern s32 learn_on;
s32 dic_getgaku(void);
void init_univmem(void);
void init_hchar(void);
void into_editing(s32 arg0);
void into_editing(s32 arg0) {
    learn_on = dic_getgaku();
    init_univmem();
    init_hchar();
    init_edit0();
    if (arg0 == 1) {
        kana_buf_size = (nwin_length() - 1) / 2;
        im_state = 1;
    }
}

typedef struct {
    u16 ch;
    u8 pad[6];
} KANA;
s32 setmean(u16 *, u16, u16);
u16 to_zenkaku(s32);
s32 roman_makedisp(s32 pos, s32 len, u16 *out, s32 cur);
s32 roman_makedisp(s32 pos, s32 len, u16 *out, s32 cur) {
    KANA *p;
    u16 *o;
    KANA *end;
    u16 *q;
    s32 f;
    u16 c;
    s32 n;

    o = out;
    f = 0;
    p = (KANA *)kana_buf + pos;
    end = (KANA *)kana_buf + (pos + len);
    for (o = out; p < end; p++) {
        if (p == pkana_buf) {
            for (q = qinpc_buf; q < (u16 *)pinpc_buf; q++) {
                if (*q & 0x4000) {
                    c = to_zenkaku(*q);
                } else {
                    c = *q & 0xFF;
                }
                if (cur && q == cinpc_buf) {
                    n = setmean(o, c, 8);
                    cur = 0;
                } else {
                    n = setmean(o, c, 4);
                }
                o += n;
            }
            f = 1;
        }
        if (p >= (KANA *)ekana_buf) {
            break;
        }
        if (cur && f) {
            n = setmean(o, p->ch, 8);
            cur = 0;
        } else {
            n = setmean(o, p->ch, 4);
        }
        o += n;
        f = 0;
    }
    if (cur) {
        o += setmean(o, 0x20, 8);
    }
    return o - out;
}

typedef struct {
    s64 size;
    u8 *ptr;
} ASKROM;
extern ASKROM gAskRom;
extern u8 *RAM_FREE_WORK_START;
s32 FAskRom_Open(void);
s32 FAskRom_Open(void) {
    gAskRom.size = 0x94C00;
    gAskRom.ptr = RAM_FREE_WORK_START + 0x470000;
    return 1;
}

s32 FAskRom_Close(void);
s32 FAskRom_Close(void) {
    return 0;
}

s32 FAskRom_Read(s32 fd, void *buf, s32 len);
s32 FAskRom_Read(s32 fd, void *buf, s32 len) {
    s32 n;

    n = gAskRom.size;
    if (n >= len) {
        n = len;
    }
    memcpy((u8 *)buf, (void *)gAskRom.ptr, n);
    gAskRom.size -= n;
    gAskRom.ptr += n;
    return n;
}

s32 FAskRom_Write(s32 fd, void *buf, s32 len);
s32 FAskRom_Write(s32 fd, void *buf, s32 len) {
    s32 n;

    n = gAskRom.size;
    if (len < n) {
        n = len;
    }
    memcpy(gAskRom.ptr, buf, len);
    gAskRom.size -= n;
    gAskRom.ptr += n;
    return n;
}

s64 FAskRom_Seek(s32 fd, s64 off, s32 whence);
s64 FAskRom_Seek(s32 fd, s64 off, s32 whence) {
    s64 t;

    switch (whence) {
    case 0:
        if (off < 0) {
            return -1;
        }
        gAskRom.size = 0x94C00 - off;
        gAskRom.ptr = (u8 *)(RAM_FREE_WORK_START + 0x470000) + (s32)off;
        break;
    case 1:
        t = gAskRom.size - off;
        if (t < 0 || t > 0x94C00) {
            return -1;
        }
        gAskRom.size = t;
        gAskRom.ptr += (s32)off;
        break;
    case 2:
        if (off > 0) {
            return -1;
        }
        gAskRom.size = 0 - off;
        gAskRom.ptr = (u8 *)(RAM_FREE_WORK_START + 0x470000) + (s32)off + 0x94BFF;
        break;
    }
    return gAskRom.ptr - (u8 *)(RAM_FREE_WORK_START + 0x470000);
}
