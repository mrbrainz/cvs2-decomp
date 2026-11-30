#include "common.h"
#include "plw.h"
#include "m2c.h"

void score_wait_set();
void score_wait_wait();
void score_wait_wait(PLW *wk) {
    if ((s8) wk->frm_flags < 0) {
        score_wait_set();
    }
    pl_char_move(wk);
}

void score_wait_set(void *arg0) {

    if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
        if (M2C_FIELD(arg0, s8 *, 0x548) == 0) {
            Sys->unk_13F[1] = Sys->unk_13F[1] | 1;
        } else {
            Sys->unk_13F[1] = Sys->unk_13F[1] | 2;
        }
    }
}

extern s32 palette_timer;
extern s8 plt_ctr_work[8];
static void plt_chg(PLW *wk, s32 st);
static s32 plt_chg_check(PLW *wk);
static void plt_reset(PLW *wk);

void plt_move(void) {
    PLW *wk;
    s32 st;
    s32 i;

    palette_timer += 1;
    for (i = 0; i < 2; i++) {
        wk = &player_work[i];
        plt_ctr_work[wk->unk_548 * 4 + 1] = plt_ctr_work[wk->unk_548 * 4];
        if ((wk->unk_002 != 0) && ((u8)wk->opp->unk_1A4 == 0)) {
            st = plt_chg_check(wk);
            if (st == 0) {
                plt_reset(wk);
            } else {
                plt_chg(wk, st);
            }
        }
    }
}

static void plt_sub_reset(PLW *);
static void nml_col_set(u16 *src, s32 idx);
extern s32 palette_timer;
extern s8 plt_ctr_work[8];
void plt_init();
void plt_init(void) {
    plt_ctr_work[0] = 0;
    plt_ctr_work[1] = 0;
    plt_ctr_work[2] = 0;
    plt_ctr_work[3] = 0;
    plt_ctr_work[4] = 0;
    plt_ctr_work[5] = 0;
    plt_ctr_work[6] = 0;
    palette_timer = 0;
    plt_ctr_work[7] = 0;
    plt_sub_reset(player_work);
    plt_sub_reset(&player_work[1]);
}

static s32 plt_chg_check(PLW *wk) {
    s32 col;
    s8 tm;
    u8 st;
    struct { s8 p[0x1D8]; s8 v; } *fa;

    fa = (void *)wk;
    tm = 0;
    col = 0;
    st = M2C_FIELD(wk, u8 *, 0x18A);
    if (st == 5) {
        col = 0xB;
        plt_ctr_work[wk->unk_548 * 4] = col;
        plt_ctr_work[wk->unk_548 * 4 + 3] = col;
    } else if (wk->unk_15F == 1) {
        tm = 4;
        col = 5;
    } else if (st > 0 && st < 5) {
        col = st;
    } else if (fa->v == 1) {
        col = 6;
        tm = 6;
        if (Sys->unk_030 == 0x40) {
            fa->v = 0;
        }
    } else if (fa->v == -1) {
        col = 7;
        tm = 8;
        if (Sys->unk_030 == 0x40) {
            fa->v = 0;
        }
    } else if (M2C_FIELD(wk, u8 *, 0x1D5) == 1) {
        col = 0xD;
        tm = 8;
    } else if (st == 6) {
        col = 0xC;
    } else if (wk->unk_208 != 0 && wk->unk_1E9 == 5) {
        col = 9;
    } else if (wk->unk_208 != 0 && wk->unk_1E9 == 4) {
        col = 0xA;
    }
    plt_ctr_work[wk->unk_548 * 4 + 3] = col;
    if (plt_ctr_work[wk->unk_548 * 4 + 2] != 0) {
        plt_ctr_work[wk->unk_548 * 4 + 2]--;
        return plt_ctr_work[wk->unk_548 * 4];
    }
    plt_ctr_work[wk->unk_548 * 4] = col;
    plt_ctr_work[wk->unk_548 * 4 + 2] = tm;
    return col;
}

/* status_col_tbl 0x394370: 14 x 4 bytes; plt_chg reads +2 (fade_col_set type) and +3 (calc_col_tbl index),
   calc_col_00 returns +0 (u16 colour) */
typedef struct {
    u16 col;
    s8 set_type;
    s8 calc_type;
} STATUS_COL;
extern STATUS_COL status_col_tbl[14];
extern u16 (*calc_col_tbl[4])(PLW *, s32);
static void fade_col_set(u16 *src, s32 idx, s32 type, u16 arg);
static void plt_chg(PLW *wk, s32 st) {
    s32 col;
    s32 type;
    s32 pal;
    s8 id;
    u8 *src;

    type = status_col_tbl[st].set_type;
    col = calc_col_tbl[status_col_tbl[st].calc_type](wk, st);
    pal = wk->unk_025;
    if (pal > 7) {
        src = (u8 *)Sys + (wk->unk_548 << 5) + 0x184;
    } else {
        src = wk->cd->unk_00[2] + (pal * 0xC0);
    }
    fade_col_set((u16 *)src, wk->disp_prio, type, col);
    id = wk->unk_001;
    if ((id == 0x2A) || (id == 0x27) || (id == 8) || (id == 0x2B) || (id == 0x11) || (id == 0x1F)) {
        pal = wk->unk_025;
        if (pal > 7) {
            src = wk->cd->unk_00[2] + 0x20;
        } else {
            src = wk->cd->unk_00[2] + (pal * 0xC0) + 0x20;
        }
        fade_col_set((u16 *)src, wk->disp_prio + 1, type, col);
    }
}

static void plt_reset(PLW *wk) {
    if (plt_ctr_work[wk->unk_548 * 4 + 1] == plt_ctr_work[wk->unk_548 * 4]) {
        return;
    }
    plt_sub_reset(wk);
}

static void plt_sub_reset(PLW *wk) {
    s32 pal;
    s8 id;
    u8 *src;

    pal = wk->unk_025;
    if (pal > 7) {
        src = (u8 *)Sys + (wk->unk_548 << 5) + 0x184;
    } else {
        src = wk->cd->unk_00[2] + (pal * 0xC0);
    }
    nml_col_set((u16 *)src, wk->disp_prio);
    id = wk->unk_001;
    if ((id == 0x2A) || (id == 0x27) || (id == 8) || (id == 0x2B) || (id == 0x11) || (id == 0x1F)) {
        pal = wk->unk_025;
        if (pal > 7) {
            src = wk->cd->unk_00[2] + 0x20;
        } else {
            src = wk->cd->unk_00[2] + (pal * 0xC0) + 0x20;
        }
        nml_col_set((u16 *)src, wk->disp_prio + 1);
    }
}

u16 calc_col_00(PLW *wk, s32 st) {
    return status_col_tbl[st].col;
}

extern u16 (*set_col_tbl[7])(u16, u16);
extern f32 anon_162_003F1178;
u16 calc_col_01(void);
u16 calc_col_01(void) {
    u16 col;
    s32 odd;
    s32 rem;
    s32 i;
    u8 *p;
    s32 sh;
    s32 lo;
    s32 hi;
    s32 v;
    u8 tbl[4];

    *(f32 *)tbl = anon_162_003F1178;
    odd = (palette_timer / 40) % 2;
    p = tbl;
    rem = palette_timer % 40;
    col = 0x8000;
    for (i = 0; i < 3; i++) {
        sh = *p;
        hi = (0xF2B3 >> sh) & 0x1F;
        lo = (0xF127 >> sh) & 0x1F;
        v = (u32)((f32) rem * ((f32) (hi - lo) / 40.0f)) & 0xFF;
        if (odd == 0) {
            v = (lo + (v & 0xFF)) & 0x1F;
        } else {
            v = (hi - (v & 0xFF)) & 0x1F;
        }
        col |= (u16)((u8)v << sh);
        p++;
    }
    return col;
}

u16 calc_col_02(void) {
    u16 colors[2] = {0xB184, 0x8000};
    return colors[(palette_timer / 8) % 2];
}

u16 calc_col_03(PLW *wk, s32 st);
u16 calc_col_03(PLW *wk, s32 st) {
    u16 color;
    s16 level;
    if (plt_ctr_work[wk->unk_548 * 4 + 3] != 0) {
        return 0x8000;
    }
    level = plt_ctr_work[wk->unk_548 * 4 + 2];
    color = (u32)(1.9375f * (f32)(s16)(16 - level)) & 31;
    return (color | ((color << 10) | 0x8000 | (color << 5))) & 0xFFFF;
}

extern u8 ColorRam[];
static void nml_col_set(u16 *src, s32 idx) {
    u8 *p;
    u16 *d;
    u32 i;

    p = ColorRam + idx * 0x30;
    i = 1;
    d = (u16 *)(p + 0x10);
    p[8] = 1;
    d++;
    src++;
    *(u16 *)(p + 0x10) = 0;
    goto check;
body:
    *d = *src;
    i++;
    src++;
    *d |= 0x8000;
    d++;
check:
    if (i < 0x10) goto body;
}

static void fade_col_set(u16 *src, s32 idx, s32 type, u16 arg) {
    u8 *p;
    u16 *s;
    u16 *d;
    u32 i;

    s = src;
    p = ColorRam + idx * 0x30;
    i = 1;
    p[8] = 1;
    d = (u16 *)(p + 0x10);
    *d = 0;
    d++;
    s++;
    goto check;
body:
    *d = set_col_tbl[type](*s, arg);
    s++;
    i++;
    *d |= 0x8000;
    d++;
check:
    if (i < 0x10) goto body;
}

struct sc00 { f32 f; };
extern struct sc00 anon_237_003F1180;
u16 set_col_00(u16 dst, u16 src);
u16 set_col_00(u16 dst, u16 src) {
    u8 d[4];
    u8 s[4];
    u8 o[4];
    u8 sh[4];
    f32 avg;
    s32 i;
    u16 col;

    *(struct sc00 *)sh = anon_237_003F1180;
    for (i = 0; i < 3; i++) {
        d[i] = (dst >> sh[i]) & 0x1F;
        s[i] = (src >> sh[i]) & 0x1F;
    }
    avg = (f32)(d[0] + d[1] + d[2]) / 3.0f;
    col = 0x8000;
    for (i = 0; i < 3; i++) {
        o[i] = avg * ((f32)(0x1F - s[i]) / 31.0f);
        o[i] += s[i];
        col |= o[i] << sh[i];
    }
    return col;
}

u16 set_col_01(u16 arg0, u16 arg1) {
    u8 a[3];
    u8 b[3];
    u8 c[3];
    u8 sh[4] = {10, 5, 0, 0};
    s32 i;
    u16 v0;
    f32 avg;

    for (i = 0; i < 3; i++) {
        a[i] = (arg0 >> sh[i]) & 0x1F;
        b[i] = (arg1 >> sh[i]) & 0x1F;
    }
    avg = (f32)(a[0] + a[1] + a[2]) / 3.0f;
    v0 = 0x8000;
    for (i = 0; i < 3; i++) {
        c[i] = (s32)(b[i] * (avg / 31.0f)) & 0x1F;
        v0 |= (u16)(c[i] << sh[i]);
    }
    return v0;
}

u16 set_col_02(u16 arg0, u16 arg1) {
    u8 a[3];
    u8 b[3];
    u8 c[3];
    u8 sh[4] = {10, 5, 0, 0};
    s32 i;
    u16 v0;
    f32 avg;
    u32 bb;
    u8 t;
    f32 k;
    u32 r;

    for (i = 0; i < 3; i++) {
        a[i] = (arg0 >> sh[i]) & 0x1F;
        b[i] = (arg1 >> sh[i]) & 0x1F;
    }
    avg = (f32)(a[0] + a[1] + a[2]) / 3.0f;
    v0 = 0x8000;
    for (i = 0; i < 3; i++) {
        bb = b[i];
        r = (u32)(avg * ((f32)(s32)(0x1F - bb) / (k = 31.0f)));
        t = r;
        t += b[i];
        c[i] = (t + ((s32)(bb * (avg / 31.0f)) & 0x1F)) / 2;
        v0 |= (u16)(c[i] << sh[i]);
    }
    return v0;
}


extern f32 anon_343_003F118C;
u16 set_col_03(u16 arg0, u16 arg1);
u16 set_col_03(u16 arg0, u16 arg1) {
    u8 a[3];
    u8 b[3];
    u8 c[3];
    u8 sh[4];
    s32 i;
    u16 v0;

    *(f32 *)sh = anon_343_003F118C;
    for (i = 0; i < 3; i++) {
        a[i] = (arg0 >> sh[i]) & 0x1F;
        b[i] = (arg1 >> sh[i]) & 0x1F;
    }
    v0 = 0x8000;
    for (i = 0; i < 3; i++) {
        c[i] = (s32)(b[i] * (a[i] / 31.0f)) & 0x1F;
        v0 |= (u16)(c[i] << sh[i]);
    }
    return v0;
}

extern f32 anon_382_003F1190;
u16 set_col_04(u16 arg0, u16 arg1);
u16 set_col_04(u16 arg0, u16 arg1) {
    u8 a[3];
    u8 b[3];
    u8 c[3];
    u8 sh[4];
    s32 i;
    u16 v0;

    *(f32 *)sh = anon_382_003F1190;
    for (i = 0; i < 3; i++) {
        a[i] = (arg0 >> sh[i]) & 0x1F;
        b[i] = (arg1 >> sh[i]) & 0x1F;
    }
    v0 = 0x8000;
    for (i = 0; i < 3; i++) {
        c[i] = (u32)(a[i] * ((f32)(0x1F - b[i]) / 31.0f));
        c[i] += b[i];
        v0 |= (u16)(c[i] << sh[i]);
    }
    return v0;
}

extern f32 anon_419_003F1194;
u16 set_col_05(s32 arg0);
u16 set_col_05(s32 arg0) {
    u8 sh[4];
    s32 i;
    u8 *p;
    u16 c;
    u16 v0;

    *(f32 *)sh = anon_419_003F1194;
    c = (u16)arg0;
    v0 = 0x8000;
    i = 0;
    p = sh;

    do {
        u8 s = *p;
        u8 value = 0x1F - ((c >> s) & 0x1F);
        v0 |= (u16)(value << s);
        p++;
        i++;
    } while (i < 3);

    return v0;
}

extern f32 anon_435_003F1198;
u16 set_col_06(u16 arg0, u16 arg1);
u16 set_col_06(u16 arg0, u16 arg1) {
    u8 a[3];
    u8 b[3];
    u8 c[3];
    u8 sh[4];
    s32 i;
    u16 v0;
    f32 avg;

    *(f32 *)sh = anon_435_003F1198;
    for (i = 0; i < 3; i++) {
        a[i] = (arg0 >> sh[i]) & 0x1F;
        b[i] = (arg1 >> sh[i]) & 0x1F;
    }
    avg = (f32)(a[0] + a[1] + a[2]) / 3.0f;
    v0 = 0x8000;
    for (i = 0; i < 3; i++) {
        c[i] = (u32)(avg + b[i] * ((a[i] - avg) / 31.0f));
        v0 |= (u16)(c[i] << sh[i]);
    }
    return v0;
}
