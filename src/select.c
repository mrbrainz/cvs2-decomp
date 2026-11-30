#include "common.h"
#include "plw.h"
#include "m2c.h"
extern struct { s32 f0; s32 f1; s32 f2; s32 f3; s32 f4; s32 f5; s32 f6; } hchar[];

s32 current_makedisp();
s32 first_makedisp(s32 arg0, s32 arg1, s32 arg2);
extern s32 cur_pos;
extern s32 cur_len;
s32 bunsetu_len(s32);
M2C_UNK change_kind(M2C_UNK *, s32, M2C_UNK);
extern u8 meanbuf[];
s32 disp_select(void);
s32 disp_select(void) {
    M2C_UNK *var_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;

    var_s0 = (void *)meanbuf;
    var_s3 = 0;
    var_s2 = 0;
    temp_v0 = bunsetu_len(0);
    var_s4 = temp_v0;
    if (temp_v0 != 0) {
        do {
            if (var_s3 == cur_pos) {
                var_s1 = current_makedisp(var_s3, var_s4, var_s0);
                cur_len = var_s4;
                change_kind(var_s0, var_s1, 7);
            } else {
                var_s1 = first_makedisp(var_s3, var_s4, (s32) var_s0);
                change_kind(var_s0, var_s1, 6);
            }
            var_s3 += var_s4;
            var_s0 = (M2C_UNK *)((u8 *)var_s0 + var_s1 * 2);
            var_s2 += var_s1;
            temp_v0_2 = bunsetu_len(var_s3);
            var_s4 = temp_v0_2;
        } while (temp_v0_2 != 0);
    }
    return var_s2;
}

extern s32 top_kh;
extern s32 gun_nkh;
M2C_UNK kouho_makedisp(s32, M2C_UNK, s32, M2C_UNK);
extern s32 func_mode;
extern s32 sel_job;
s32 current_makedisp(s32 arg0, M2C_UNK arg1, M2C_UNK arg2) {
    s32 var_v0;

    if ((sel_job == 1) || (func_mode >= 3)) {
        var_v0 = take_kouho(top_kh, gun_nkh);
    } else {
        var_v0 = take_kouho(hchar[arg0].f3, 0);
    }
    return kouho_makedisp(arg0, arg1, var_v0, arg2);
}

s32 first_makedisp(s32 arg0, s32 arg1, s32 arg2) {
    return kouho_makedisp(arg0, arg1, hchar[arg0].f3, arg2);
}

void unify_khmem(s32 arg0, s32 arg1);
void unify_khmem(s32 arg0, s32 arg1) {
    s32 *p;
    s32 kh;
    s32 next;
    s32 target;

    p = (s32 *)((u8 *)&hchar[0].f3 + arg0 * sizeof(hchar[0]));
    kh = *p;
    if (kh != 0) {
        if (arg1 == 1) {
            if ((sel_job == 1) || (func_mode >= 3)) {
                target = take_kouho(top_kh, gun_nkh);
                if (kh != 0) {
                    do {
                        if (kh == target) {
                            break;
                        }
                        next = kh_followed(kh);
                        free_mem(kh);
                        kh = next;
                    } while (kh != 0);
                }
                *p = kh;
            }
        }
        free_khmemlist(kh_skip(kh));
    }
}

M2C_UNK meantosjis();
extern u8 outbuf[];
M2C_UNK *select_tostr(void);
M2C_UNK *select_tostr(void)
{
  u8 *out = outbuf;
  meantosjis(meanbuf, (void *) out, disp_select());
  return (void *) outbuf;
}

extern u8 outbuf[];
M2C_UNK *select_subtostr(s32 arg0, s32 arg1);
M2C_UNK *select_subtostr(s32 arg0, s32 arg1) {
    u8 *var_s0;
    u8 *out;
    s32 temp_v0;
    s32 end;
    s32 temp_v0_2;
    s32 var_a2;
    s32 var_s3;
    s32 var_v0;

    var_s0 = meanbuf;
    end = arg0 + arg1;
    var_s3 = arg0;
    goto loop_check;

loop_body:
    if (var_s3 == cur_pos) {
        var_v0 = current_makedisp(var_s3, temp_v0, (s32)var_s0);
    } else {
        var_v0 = first_makedisp(var_s3, temp_v0, (s32)var_s0);
    }
    var_s0 += var_v0 * 2;
    var_s3 += temp_v0;

loop_check:
    if (var_s3 < end && (temp_v0 = bunsetu_len(var_s3)) != 0) {
        goto loop_body;
    }

    out = outbuf;
    temp_v0_2 = var_s0 - meanbuf;
    var_a2 = temp_v0_2 >> 1;
    if (temp_v0_2 < 0) {
        var_a2 = (s32)(temp_v0_2 + 1) >> 1;
    }
    meantosjis((M2C_UNK *)meanbuf, (M2C_UNK *)out, var_a2);
    return (M2C_UNK *)outbuf;
}

M2C_UNK *raw_newwd(s32 arg0, s32 arg1, M2C_UNK arg2);
typedef struct KN { s32 f0; struct KN *w; s32 pad; struct KN *next; } KN;
typedef struct { s32 p0; s32 p1; s64 *p; u16 h; } KS;
M2C_UNK dic_learn(s64, u16, void *, s32);
M2C_UNK dic_newlearn(void *, void *, s32);
extern s64 wdsbuf[];
void kh_learn(s32 a0, s32 a1, KS *a2, KN *a3);
void kh_learn(s32 a0, s32 a1, KS *a2, KN *a3) {
    s64 *s0;
    u64 prev;
    u64 v;
    s32 n;
    s64 *w;
    s64 *t0;

    if (a2->h == -1U) {
        t0 = 0;
    } else {
        t0 = a2->p;
        if (t0 == 0) return;
    }
    s0 = wdsbuf;
    if (a3 == 0 || a3 == (KN *)-1) {
        if (t0 != 0) {
            *s0 = t0[1];
            s0 += 1;
        }
    } else {
        prev = 0xFFFFFFFFFFFFFFFFLL;
        do {
            w = *(s64 **)((u8 *)a3 + 4);
            if (w != 0) {
                v = w[1];
                if (v != -1 && v != prev) {
                    *s0 = v;
                    s0++;
                    prev = v;
                }
            }
            a3 = *(KN **)((u8 *)a3 + 0xC);
        } while (a3 != 0);
    }
    if (t0 == 0) {
        dic_newlearn(raw_newwd(a0, a1, (M2C_UNK)a2), wdsbuf, s0 - wdsbuf);
    } else {
        dic_learn(t0[1], a2->h, wdsbuf, s0 - wdsbuf);
    }
}

typedef struct {
    s8 *yomi;
    s16 len;
    s8 f6;
    u8 f7;
    u8 f8;
    u8 pad9[3];
    void *tango;
} PrevLearnWork;
extern s8 prev_yomi[];
M2C_UNK dic_tmptouroku(s8 **);
extern u8 prev_tango[];
void prev_learn(void *arg0);
void prev_learn(void *arg0) {
    PrevLearnWork w;
    void *temp_v1;

    if ((u8) *prev_yomi != 0) {
        w.yomi = prev_yomi;
        w.len = strlen((s32 *) prev_yomi);
        w.f6 = 0;
        if ((arg0 == 0) || (temp_v1 = M2C_FIELD(arg0, void **, 8), (temp_v1 == 0))) {
            w.f7 = 0x28;
            w.f8 = 0;
        } else {
            w.f7 = M2C_FIELD(temp_v1, u8 *, 2);
            w.f8 = M2C_FIELD(temp_v1, u8 *, 3);
        }
        w.tango = (void *)prev_tango;
        dic_tmptouroku((s8 **) &w);
    }
}

void clear_prevwd();
static void add_prevwd(s32 arg0, s32 arg1, void *arg2, s32 arg3);
extern s32 im_state;
void kh_learn(s32 a0, s32 a1, KS *a2, KN *a3);
void wd_learn(s32 arg0, s32 arg1);
void wd_learn(s32 arg0, s32 arg1) {
    u8 *e;
    s32 k;
    s32 len;
    s8 t;

    while (arg0 < arg1 && (len = bunsetu_len(arg0)) != 0) {
        e = (u8 *)&hchar[arg0];
        if ((arg0 == cur_pos) && ((sel_job == 1) || (func_mode >= 3))) {
            k = take_kouho(top_kh, gun_nkh);
        } else {
            k = take_kouho(*(s32 *)(e + 0xC), 0);
        }
        if ((im_state != 3) && (func_mode < 3)) {
        block_8:
            kh_learn(arg0, len, (KS *) k, (KN *)(*(s32 *)(e + 8)));
            arg0 += len;
        } else {
            if (((t = e[0x16]) != 0) && ((s8)t != (s8)e[0x15])) {
                add_prevwd(arg0, len, (void *)k, 1);
                kh_learn(arg0, len, (KS *) k, (KN *)(*(s32 *)(e + 8)));
                goto block_14;
            }
            if ((u8)prev_yomi[0] == 0) {
                goto block_8;
            }
            add_prevwd(arg0, len, (void *)k, 0);
            prev_learn((void *)k);
            clear_prevwd();
        block_14:
            arg0 += len;
        }
    }
}

extern s8 prev_yomi[];
void clear_prevwd(void) {
    prev_yomi[0] = 0;
}

extern u8 kana_ustr[];
static void add_prevwd(s32 arg0, s32 arg1, void *arg2, s32 arg3) {
    s8 *yomi;
    u8 *tango;

    yomi = prev_yomi;
    tango = prev_tango;
    if (arg3 == 0) {
        yomi += strlen((s32 *)prev_yomi);
        tango += strlen((s32 *)prev_tango);
        arg1 = M2C_FIELD(arg2, u8 *, 6);
    }
    strncpy(yomi, (s32)(kana_ustr + arg0), arg1);
    yomi[arg1] = 0;
    if (arg1 != strlen((s32 *)yomi)) {
        clear_prevwd();
        return;
    }
    meantosjis(meanbuf, tango, kouho_makedisp(arg0, arg1, (s32)arg2, (s32)meanbuf));
}

extern u8 kana_ustr[];
extern struct { u8 *yomi; s16 len; s8 f6; u8 f7; u8 f8; u8 pad9[3]; void *tango; } newwd__154;
extern u8 tango_buf[];
extern u8 yomi_buf[];
M2C_UNK *raw_newwd(s32 arg0, s32 arg1, M2C_UNK arg2)
{
  u8 *tb;
  strncpy((void *) yomi_buf, (s32) (kana_ustr - (-arg0)), arg1);
  arg1 = arg1;
  yomi_buf[arg1] = 0;
  tb = tango_buf;
  if (yomi_buf)
  {
  }
  meantosjis(meanbuf, (void *) tb, kouho_makedisp(arg0, arg1, arg2, (M2C_UNK) meanbuf));
  newwd__154.yomi = yomi_buf;
  newwd__154.len = (s16) arg1;
  newwd__154.f6 = 0;
  newwd__154.f7 = 0x19;
  newwd__154.f8 = 0;
  newwd__154.tango = tango_buf;
  return (void *) (&newwd__154);
}
