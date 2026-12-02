#include "common.h"
#include "plw.h"
#include "m2c.h"
s32 net_rule_set(void *arg0);
extern union { s32 w[0x3980 / 4]; u8 v_u8[0x3980 / 1]; } ReplayWork;
void gouki_mp_on();
void hibiki_mp_on0();
extern s32 CS_net_vsconf;
void get_net_vsconf();

extern CS_OPTION_WORK CS_Option_Work;
void CS_ConfigSet();
void CS_ConfigSet(void) {
    Sys->unk_03B[0] = CS_Option_Work.unk_00[0x5];
    Sys->unk_03B[1] = 1;
    Sys->unk_03B[3] = 1;
    Sys->unk_033[4] = CS_Option_Work.unk_00[0x0];
    Sys->unk_033[5] = 1;
    Sys->unk_033[6] = CS_Option_Work.unk_00[0x1];
    Sys->unk_03A = CS_Option_Work.unk_00[0x2];
    Sys->unk_03B[5] = 0;
    Sys->unk_03B[6] = 1;
    Sys->unk_03B[2] = CS_Option_Work.unk_00[0x3];
    Sys->unk_033[3] = 0;
    Sys->unk_03B[4] = 0;
    Sys->unk_03B[0x13] = 0;
    Sys->unk_033[2] = 0;
    Sys->unk_033[1] = 0;
    Sys->unk_03B[0xC] = CS_Option_Work.unk_18[0x5];
    AdjustScreen(1);
}

void net_patch_init(void);
extern s32 UsePlayer[2];
extern u8 CS_Groove_Work[];
extern s32 ColPlayer[2];
extern u8 NET_NETRULE_WORK[];
void CS_GameConfigSet(void);
void CS_GameConfigSet(void) {
    s32 i;
    s8 *g;

    Sys->unk_126[4] = 0;
    if (Sys->unk_03B[0x13] == 1) {
        Sys->unk_126[4] = 2;
        Sys->unk_126[5] = 1;
        M2C_FIELD(Sys, s8 *, 0x175) = 2;
    }
    if (Sys->unk_03B[0x13] == 2) {
        Sys->unk_126[4] = 0;
        Sys->unk_126[5] = 3;
        M2C_FIELD(Sys, s8 *, 0x175) = 2;
    }
    Sys->unk_126[2] = CS_Option_Work.unk_00[0x8];
    Sys->unk_126[3] = CS_Option_Work.unk_00[0x9];
    Sys->unk_134[0] = 0;
    Sys->unk_137[3] = CS_Option_Work.unk_40[0xD];
    Sys->unk_137[0] = CS_Option_Work.unk_40[0xC];
    Sys->unk_137[2] = CS_Option_Work.unk_00[0xA];
    Sys->unk_137[1] = 1;
    Sys->unk_152[0] = 0;
    Sys->unk_152[1] = 0;
    M2C_FIELD(Sys, s8 *, 0x179) = CS_Option_Work.unk_1F;
    M2C_FIELD(Sys, s8 *, 0x163) = 0;
    M2C_FIELD(Sys, s8 *, 0x1E1) = 0;
    M2C_FIELD(Sys, s8 *, 0x1E2) = 0;
    Sys->unk_03B[0x19] = Sys->unk_033[4];
    Sys->unk_03B[0xDC] = 0;
    if (Sys->unk_03B[2] == 1) {
        Sys->unk_03B[0xDC] = 3;
    }
    if (Sys->unk_03B[2] == 2) {
        Sys->unk_03B[0xDC] = 5;
    }
    if (Sys->unk_03B[2] == 3) {
        Sys->unk_03B[0xDC] = 6;
    }
    if (Sys->unk_03B[2] == 4) {
        Sys->unk_03B[0xDC] = 7;
    }
    Sys->unk_136 = 0;
    for (i = 0; i < 2; i++) {
        Sys->unk_126[6 + i] = 0;
        Sys->unk_12E[i] = 0;
        Sys->unk_130[i] = 0;
        Sys->unk_132[i] = 0;
        M2C_FIELD(&Sys->unk_000[i], s8 *, 0x182) = 0;
        Sys->unk_158[i] = 0;
    }
    if (Sys->unk_03B[0xB] != 5) {
        Sys->unk_132[0] = CS_Option_Work.unk_40[0x4];
        Sys->unk_132[1] = CS_Option_Work.unk_40[0x5];
        Sys->unk_12E[0] = CS_Option_Work.unk_40[0x6];
        Sys->unk_12E[1] = CS_Option_Work.unk_40[0x7];
        Sys->unk_130[0] = CS_Option_Work.unk_40[0x8];
        Sys->unk_130[1] = CS_Option_Work.unk_40[0x9];
        Sys->unk_158[0] = CS_Option_Work.unk_40[0xA];
        Sys->unk_158[1] = CS_Option_Work.unk_40[0xB];
    }
    for (i = 0; i < 2; i++) {
        M2C_FIELD(&Sys->unk_000[i * 4], s32 *, 0x164) = UsePlayer[i];
        M2C_FIELD(&Sys->unk_000[i * 4], s32 *, 0x16C) = ColPlayer[i];
    }
    if (Sys->unk_137[2] != 0) {
        g = (s8 *)CS_Groove_Work;
        for (i = 0; i < 2; i++) {
            M2C_FIELD(&Sys->unk_000[i * 2], s16 *, 0x1D4) = g[4] | (g[5] << 1) | (g[6] << 2) | (g[7] << 3) | (g[8] << 4) | (g[9] << 5) | (g[10] << 6) | (g[11] << 7) | (g[12] << 8) | (g[13] << 9) | (g[14] << 10) | (g[15] << 11) | (g[16] << 12) | (g[17] << 13) | (g[18] << 14) | (g[19] << 15);
            M2C_FIELD(&Sys->unk_000[i], s8 *, 0x1DC) = g[3];
            g += 0x14;
        }
    } else {
        for (i = 0; i < 2; i++) {
            M2C_FIELD(&Sys->unk_000[i * 2], s16 *, 0x1D4) = 0;
            M2C_FIELD(&Sys->unk_000[i], s8 *, 0x1DC) = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        M2C_FIELD(&Sys->unk_000[i * 2], s16 *, 0x1D8) = M2C_FIELD(&Sys->unk_000[i * 2], s16 *, 0x1D4);
        M2C_FIELD(&Sys->unk_000[i], s8 *, 0x1DE) = M2C_FIELD(&Sys->unk_000[i], s8 *, 0x1DC);
    }
    if (Sys->unk_03B[0xB] == 1) {
        Sys->unk_033[6] = 2;
    } else if (Sys->unk_03B[0xB] == 3) {
        Sys->unk_033[6] = 3;
    } else {
        Sys->unk_033[6] = CS_Option_Work.unk_00[0x1];
    }
    net_patch_init();
    if (Sys->unk_03B[0xB] == 5) {
        net_rule_set(NET_NETRULE_WORK);
    }
}

extern s32 UsePlayer[2];
void CS_SecretOpen();
void CS_SecretOpen(void) {
    UsePlayer[0] = -1;
    UsePlayer[1] = 0xFFFF;
    CS_Option_Work.unk_40[0xE] = 1;
    CS_Option_Work.unk_40[0xF] = 1;
    CS_Option_Work.unk_40[0x10] = 1;
    CS_Option_Work.unk_00[0xD] = 3;
    CS_Option_Work.unk_1F = 3;
}

extern u8 NET_EDITCOL_WORK[];
extern u8 EditColor[];
void send_col_setbuffer(s32 arg0, s32 arg1, s32 arg2);
void send_col_setbuffer(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    u16 *src;
    u16 *dst;
    PLW *pl;

    if (Sys->unk_03B[0xB] == 5) {
        dst = (u16 *)(NET_EDITCOL_WORK + ((arg1 + (arg0 * 3)) << 5));
        pl = &player_work[arg0];
        if (arg2 < 8) {
            i = 0;
            do {
                i += 2;
                dst[0] = 0x8000;
                dst[1] = 0x8000;
                dst += 2;
            } while (i < 0x10);
            return;
        }
        i = 0;
        src = (u16 *)(EditColor + (pl->char_id << 5));
        do {
            i += 2;
            dst[0] = src[0];
            dst[1] = src[1];
            src += 2;
            dst += 2;
        } while (i < 0x10);
    }
}

void copy_col_setbuffer(s32 arg0);
void copy_col_setbuffer(s32 arg0) {
    u16 *s;
    u16 *dst;
    s32 i;
    u16 *src;

    if (Sys->unk_03B[0xB] != 5) {
        return;
    }
    if (Sys->unk_03B[0x13] != 1) {
        return;
    }
    dst = (u16 *)(NET_EDITCOL_WORK + ((1 + arg0 * 3) << 5));
    src = (u16 *)(NET_EDITCOL_WORK + arg0 * 0x60);
    s = src;
    i = 0;
    do {
        i += 2;
        dst[0] = s[0];
        dst[1] = s[1];
        s += 2;
        dst += 2;
    } while (i < 0x10);
    i = 0;
    do {
        i += 2;
        dst[0] = src[0];
        dst[1] = src[1];
        src += 2;
        dst += 2;
    } while (i < 0x10);
}

extern u8 NET_EDITCOL_WORK[];
extern s8 USER_PL_ID;
extern M2C_UNK *editcol_rx_ptr;
extern s8 editcol_tx_left;
extern M2C_UNK *editcol_tx_ptr;
void trading_data_set();
void trading_data_set(void) {

    if (Sys->unk_03B[0xB] == 5) {
        if (USER_PL_ID == 0) {
            editcol_tx_left = 0x60;
            editcol_tx_ptr = (void *)NET_EDITCOL_WORK;
            editcol_rx_ptr = (void *) (NET_EDITCOL_WORK + 0x60);
        } else {
            editcol_tx_left = 0x60;
            editcol_tx_ptr = (void *) (NET_EDITCOL_WORK + 0x60);
            editcol_rx_ptr = (void *)NET_EDITCOL_WORK;
        }
    }
}

void CS_SecretOpen();

void download_data_set();
void download_data_set(s32 arg0, s32 *arg1) {
    switch (arg0) {                                 /* irregular */
    case 0:
        CS_SecretOpen();
        return;
    case 1:
        memcpy(ReplayWork.w, arg1, 0x3980);
        return;
    }
}

extern s32 ColPlayer[2];
extern s32 PlayerName[];
extern s32 SerifuWork[];
extern u8 CS_Groove_Work[];
void set_net_vsconf(u8 *arg0);
void set_net_vsconf(u8 *arg0) {
    s32 i;
    s16 *dst;
    s16 *src;
    s32 i2;
    s16 *dst2;
    s16 *src2;
    s32 i3;
    s16 *dst3;
    s16 *src3;
    s16 t0;
    s16 t1;

    CS_net_vsconf = (s32) arg0;
    memcpy((s32 *) arg0, SerifuWork, 0x60);
    memcpy((s32 *) (arg0 + 0x60), PlayerName, 0x180);
    *(s32 *) (arg0 + 0x1E0) = ColPlayer[0];
    *(s32 *) (arg0 + 0x1E4) = ColPlayer[1];
    *(s32 *) (arg0 + 0x1E8) = UsePlayer[0];
    *(s32 *) (arg0 + 0x1EC) = UsePlayer[1];
    src = (s16 *) CS_Option_Work.unk_20;
    dst = (s16 *) (arg0 + 0x1F0);
    i = 4;
    do {
        i -= 1;
        t0 = src[0];
        t1 = src[1];
        dst[0] = t0;
        dst[1] = t1;
        src += 2;
        dst += 2;
    } while (i > 0);
    src2 = (s16 *) CS_Groove_Work;
    dst2 = (s16 *) (arg0 + 0x200);
    i2 = 5;
    do {
        i2 -= 1;
        t0 = src2[0];
        t1 = src2[1];
        dst2[0] = t0;
        dst2[1] = t1;
        src2 += 2;
        dst2 += 2;
    } while (i2 > 0);
    src3 = (s16 *) (CS_Groove_Work + 0x14);
    dst3 = (s16 *) (arg0 + 0x214);
    i3 = 5;
    do {
        i3 -= 1;
        t0 = src3[0];
        t1 = src3[1];
        dst3[0] = t0;
        dst3[1] = t1;
        src3 += 2;
        dst3 += 2;
    } while (i3 > 0);
    if (CS_Option_Work.unk_00[0xA] != 0) {
        arg0[0x202] = 2;
        arg0[0x216] = 2;
    }
    arg0[0x228] = CS_Option_Work.unk_1F;
}

void get_net_vsconf(s32 arg0) {
    CS_net_vsconf = arg0;
}

typedef struct {
    u8 b[0x20];
    s32 w[4];
} NET_RULE;
extern NET_RULE *CS_net_rule;

void net_rule_default(NET_RULE *r) {
    NET_RULE *w;

    CS_net_rule = w = (NET_RULE *)NET_NETRULE_WORK;
    r->b[0] = 1;
    r->b[1] = 1;
    r->b[2] = 2;
    r->b[3] = 2;
    r->b[4] = 0;
    r->b[5] = 0;
    r->b[6] = 0;
    r->b[7] = 0;
    r->b[8] = 0;
    r->b[9] = 0;
    r->b[0xA] = 0;
    r->b[0xB] = 0;
    r->b[0xC] = 0;
    r->b[0x10] = 0;
    r->b[0x11] = 0;
    r->b[0x12] = 0;
    r->b[0x1A] = 0;
    r->b[0x1B] = 0xB;
    r->b[0x1C] = 7;
    r->b[0x1D] = 0x10;
    r->b[0x1E] = 0x1C;
    r->b[0x1F] = 0x28;
    r->w[0] = -1;
    r->w[1] = 0x9FFF;
    r->w[2] = -1;
    r->w[3] = 0x9FFF;
    *w = *r;
}


s32 net_rule_set(void *arg0) {
    NET_RULE *r = arg0;
    s32 i;
    s32 v;
    s32 u;
    s32 off;
    s32 k;
    s32 *up;
    s8 *g;
    s8 *b;
    NET_RULE *w;

    w = (NET_RULE *)NET_NETRULE_WORK;
    *w = *r;
    CS_net_rule = w;
    b = (s8 *)r;
    Sys->unk_03A = b[0];
    Sys->unk_033[5] = b[1];
    Sys->unk_033[6] = b[2];
    Sys->unk_03B[2] = b[3];
    Sys->unk_137[0] = b[5];
    Sys->unk_137[1] = b[6];
    Sys->unk_137[2] = b[7];
    Sys->unk_152[0] = b[8];
    Sys->unk_137[3] = 0;
    Sys->unk_126[5] = b[9];
    Sys->unk_126[4] = b[0xA];
    M2C_FIELD(Sys, s8 *, 0x174) = b[0xB];
    M2C_FIELD(Sys, s8 *, 0x175) = b[0xC];
    M2C_FIELD(Sys, s8 *, 0x163) = b[0x10];
    M2C_FIELD(Sys, s8 *, 0x1E1) = b[0x11];
    M2C_FIELD(Sys, s8 *, 0x1E2) = b[0x12];
    Sys->unk_03B[0x19] = 2;
    Sys->unk_03B[0x13] = 0;
    if (Sys->unk_126[5] == 1 && Sys->unk_126[4] != 0) {
        Sys->unk_03B[0x13] = 1;
    }
    if (Sys->unk_126[5] != 0 && Sys->unk_126[4] == 0) {
        Sys->unk_03B[0x13] = 2;
    }
    for (i = 0; i < 2; i++) {
        Sys->unk_126[6 + i] = 0;
        Sys->unk_12E[i] = 0;
        Sys->unk_130[i] = b[4];
        Sys->unk_132[i] = 0;
        M2C_FIELD(&Sys->unk_000[i], s8 *, 0x182) = 0;
        Sys->unk_158[i] = 0;
    }
    up = UsePlayer;
    M2C_FIELD(Sys, s8 *, 0x179) = CS_Option_Work.unk_1F | ((s8 *)CS_net_vsconf)[0x228];
    for (i = 0; i < 2; i++) {
        v = *(s32 *)(CS_net_vsconf + i * 4 + 0x1E8);
        u = *up++;
        M2C_FIELD(&Sys->unk_000[i * 4], s32 *, 0x164) = r->w[i] & (r->w[i + 2] | (v | u));
    }
    for (i = 0, off = 0, k = 0; i < 2; i++, off += 0x14, k += 2) {
        g = (s8 *)CS_net_vsconf + off;
        M2C_FIELD((u8 *)Sys + (1 - USER_PL_ID) * 4 + k, s16 *, 0x1D4) = (g[0x213] << 15) | ((g[0x212] << 14) | ((g[0x211] << 13) | ((g[0x210] << 12) | ((g[0x20F] << 11) | ((g[0x20E] << 10) | ((g[0x20D] << 9) | ((g[0x20C] << 8) | ((g[0x20B] << 7) | ((g[0x20A] << 6) | ((g[0x209] << 5) | ((g[0x208] << 4) | ((g[0x207] << 3) | ((g[0x206] << 2) | (g[0x204] | (g[0x205] << 1)))))))))))))));
        g = (s8 *)CS_net_vsconf + off;
        M2C_FIELD((u8 *)Sys + (1 - USER_PL_ID) * 2 + i, s8 *, 0x1DC) = g[0x203];
    }
}

void net_patch_start(void);
void net_patch_start(void) {
    extern u8 PATCH_AREA[];
    u8 *pa;
    u8 *p;
    s32 n;

    pa = (u8 *)&PATCH_AREA;
    Sys->unk_03B[0x21] = pa[2];
    Sys->unk_03B[0x22] = pa[3];
    p = pa + (pa[0] << 8) + pa[1];
    n = (p[0] << 8) + p[1];
    if (n != 0) {
        n -= 2;
        while (n > 0) {
            if (p[2] == 2) {
                ((u8 *)((p[3] << 16) + (p[4] << 8)))[p[5]] = (u32)p[9] + (((u32)p[8] << 8) + (((u32)p[6] << 24) + ((u32)p[7] << 16)));
            }
            n -= 8;
        }
    }
}

extern u8 PATCH_AREA[];
extern s8 GAM_PATCH_AREA[];
void net_patch_init(void) {
    if (Sys->unk_03B[0xB] == 7) {
        memcpy(GAM_PATCH_AREA, ReplayWork.v_u8 + 0x1F4, 0x200);
        M2C_FIELD(Sys, s8 *, 0x1E4) = GAM_PATCH_AREA[2];
        M2C_FIELD(Sys, s8 *, 0x1E5) = GAM_PATCH_AREA[3];
        return;
    }
    memcpy(GAM_PATCH_AREA, PATCH_AREA, 0x200);
    M2C_FIELD(Sys, s8 *, 0x1E4) = (s8) (*(u8 *)&Sys->unk_03B[0x21]);
    M2C_FIELD(Sys, s8 *, 0x1E5) = (s8) (*(u8 *)&Sys->unk_03B[0x22]);
}

void net_patch_overlay_tbl(u8 *base, s32 id);
void net_patch_overlay_tbl(u8 *base, s32 id) {
    u8 *p;
    s32 k;
    s32 n;

    p = (u8 *)GAM_PATCH_AREA;
    n = (p[0] << 8) + p[1];
    if (n == 0) {
        return;
    }
    n -= 4;
    p += 4;
    if (n > 0) {
        k = (s8)id;
        do {
            if (p[0] == 1 && p[1] == k) {
                *(base + (p[3] << 16) + (p[4] << 8) + p[5]) = p[2];
            }
            n -= 6;
            p += 6;
        } while (n > 0);
    }
}

typedef struct {
    s16 v;
    s16 t;
} MOTION_KEY;
f32 motion_float_liner(MOTION_KEY *k, s32 t, s32 n);
f32 motion_float_liner(MOTION_KEY *k, s32 t, s32 n) {
    s32 i;
    MOTION_KEY *p;
    f32 r;

    for (i = 0; i < n; i++) {
        if (k[i].t > t) {
            break;
        }
    }
    if (i == n) {
        return k[i - 1].v;
    }
    if (i == 0) {
        return k[0].v;
    }
    p = &k[i - 1];
    r = (f32)(t - p->t) / (f32)(k[i].t - p->t);
    return (f32)p->v + r * ((f32)k[i].v - (f32)p->v);
}

extern u8 ColorRam[];
M2C_UNK cpSetPaletteData(s32, u16 *, s32);
extern u8 ColorRam1[];
void cpsprsyc(void);
void cpsprsyc(void) {
    u8 *src;
    u16 *dst;
    u32 j;
    u16 *s;
    u16 *p;
    s32 i;

    src = ColorRam;
    dst = (u16 *)ColorRam1;
    for (i = 0; i < 0x10; i++) {
        if (*(s8 *)(src + 8) != 0) {
            *(s8 *)(src + 8) = 0;
            s = (u16 *)(src + 0x10);
            p = dst;
            for (j = 0; j < 0x10; j += 2) {
                p[0] = s[0];
                p[1] = s[1];
                s += 2;
                p += 2;
            }
            cpSetPaletteData(*(s32 *)src, dst, *(u32 *)(src + 4));
        }
        src += 0x30;
        dst += 0x10;
    }
}

extern u8 ColorRam[];
void cpsprpltset(u16 *arg0, s32 arg1, s32 arg2);
void cpsprpltset(u16 *arg0, s32 arg1, s32 arg2) {
    u8 *pal;
    u16 *dst;
    s32 i;
    u32 j;

    pal = ColorRam + (arg1 * 0x30);
    for (i = 0; i < arg2; i++) {
        dst = (u16 *)(pal + 0x10);
        pal[8] = 1;
        *dst++ = 0;
        arg0++;
        j = 1;
        goto loop_test;
    loop_body:
        *dst = *arg0++;
        *dst++ |= 0x8000;
        j++;
    loop_test:
        if (j < 0x10U) {
            goto loop_body;
        }
        pal += 0x30;
    }
}

extern u8 ColorRam[];
void netcpsprpltset(u16 *arg0, s32 arg1, s32 arg2);
void netcpsprpltset(u16 *arg0, s32 arg1, s32 arg2) {
    u8 *var_t0;
    u16 *var_t1;
    s32 var_t2;
    u16 *var_a0;
    u32 var_t3;
    u16 temp_a1;

    var_t0 = ColorRam + (arg1 * 0x30);
    var_a0 = arg0;
    for (var_t2 = 0; var_t2 < arg2; var_t2++) {
        var_t1 = (u16 *)(var_t0 + 0x10);
        var_t0[8] = 1;
        var_t3 = 0;
        goto loop_test;

    loop_body:
        temp_a1 = *var_a0;
        if (temp_a1 & 0x8000) {
            *var_t1 = temp_a1;
        } else {
            *var_t1 = 0;
        }
        var_a0 += 1;
        var_t1 += 1;
        var_t3 += 1;

    loop_test:
        if (var_t3 < 0x10U) {
            goto loop_body;
        }
        var_t0 += 0x30;
    }
}

void char_set3();
s32 char_move(void *arg0);
s32 char_move(void *arg0) {
    char *p = (char *) arg0;
    s8 temp_v0;
    void *temp_a1;

    if ((*(s8 *) (*(char **) (p + 0xB8) + 1) & 0x40) != 0x40) {
        temp_v0 = *(s8 *) (p + 0xB2) - 1;
        *(s8 *) (p + 0xB2) = temp_v0;
        if (temp_v0 == 0) {
            *(s32 *) (p + 0xB8) += 0x14;
            if (*(s8 *) (p + 0xB3) & 0x80) {
                *(s32 *) (p + 0xB8) = *(s32 *) (*(char **) (p + 0xA0) + 0x14) + **(s32 **) (p + 0xB8);
                char_set3(arg0, *(void **) (p + 0xB8));
            } else {
                temp_a1 = *(void **) (p + 0xB8);
                if ((*(s8 *) ((char *) temp_a1 + 1) & 0x40) == 0x40) {
                    char_set3(arg0, temp_a1);
                    *(s8 *) (p + 0xB3) = -1;
                } else {
                    char_set3(arg0, temp_a1);
                }
            }
        }
    } else {
        *(s8 *) (p + 0xB3) = -1;
    }
    return *(s8 *) (p + 0xB3) & 0x80;
}

void wk_chr_tbl_sd(PLW *, u16);
s32 shell_char_move(PLW *w);
s32 shell_char_move(PLW *w) {
    s8 t;
    u16 snd;

    if ((*(s8 *) ((u8 *) w->frame + 1) & 0x40) != 0x40) {
        t = w->frm_time - 1;
        w->frm_time = t;
        if (t == 0) {
            w->frame = (PL_FRAME *) ((u8 *) w->frame + 0x14);
            if (*(s8 *) &w->frm_flags & 0x80) {
                w->frame = (PL_FRAME *) ((u8 *) w->cd->anim + *(s32 *) w->frame);
                w->frm_02 = *(s8 *) ((u8 *) w->frame + 2);
                w->frm_03 = *(s8 *) ((u8 *) w->frame + 3);
                w->frm_time = *(s8 *) ((u8 *) w->frame + 0);
                w->frm_flags = *(s8 *) ((u8 *) w->frame + 1);
                w->frm_sprite = *(s16 *) ((u8 *) w->frame + 4);
                w->hurt_idx = w->hurt_sets + (*(u8 *) ((u8 *) w->frame + 8) * 8);
            } else if ((*(s8 *) ((u8 *) w->frame + 1) & 0x40) == 0x40) {
                w->frm_02 = *(s8 *) ((u8 *) w->frame + 2);
                w->frm_03 = *(s8 *) ((u8 *) w->frame + 3);
                w->frm_time = *(s8 *) ((u8 *) w->frame + 0);
                *(s8 *) &w->frm_flags = -1;
                w->frm_sprite = *(s16 *) ((u8 *) w->frame + 4);
                w->hurt_idx = w->hurt_sets + (*(u8 *) ((u8 *) w->frame + 8) * 8);
            } else {
                w->frm_02 = *(s8 *) ((u8 *) w->frame + 2);
                w->frm_03 = *(s8 *) ((u8 *) w->frame + 3);
                w->frm_time = *(s8 *) ((u8 *) w->frame + 0);
                w->frm_flags = *(s8 *) ((u8 *) w->frame + 1);
                w->frm_sprite = *(s16 *) ((u8 *) w->frame + 4);
                w->hurt_idx = w->hurt_sets + (*(u8 *) ((u8 *) w->frame + 8) * 8);
            }
            snd = *(u16 *) ((u8 *) w->frame + 6);
            if ((s16) snd != -1) {
                wk_chr_tbl_sd(w, snd);
            }
        }
    } else {
        *(s8 *) &w->frm_flags = -1;
    }
    return *(s8 *) &w->frm_flags & 0x80;
}

s32 ef_char_move(PLW *w);
s32 ef_char_move(PLW *w) {
    u8 *f;
    u16 snd;
    s8 t;

    f = (u8 *) w->frame;
    if ((*(s8 *) (f + 1) & 0x40) != 0x40) {
        t = w->frm_time - 1;
        w->frm_time = t;
        if (t == 0) {
            f += 8;
            if (*(s8 *) &w->frm_flags & 0x80) {
                f = w->cd->anim + *(s32 *) f;
                w->frm_02 = *(s8 *) (f + 2);
                w->frm_03 = *(s8 *) (f + 3);
                w->frm_time = *(s8 *) (f + 0);
                w->frm_flags = *(s8 *) (f + 1);
                w->frm_sprite = *(s16 *) (f + 4);
            } else if ((*(s8 *) (f + 1) & 0x40) == 0x40) {
                w->frm_02 = *(s8 *) (f + 2);
                w->frm_03 = *(s8 *) (f + 3);
                w->frm_time = *(s8 *) (f + 0);
                *(s8 *) &w->frm_flags = -1;
                w->frm_sprite = *(s16 *) (f + 4);
            } else {
                w->frm_02 = *(s8 *) (f + 2);
                w->frm_03 = *(s8 *) (f + 3);
                w->frm_time = *(s8 *) (f + 0);
                w->frm_flags = *(s8 *) (f + 1);
                w->frm_sprite = *(s16 *) (f + 4);
            }
            w->frame = (PL_FRAME *) f;
            snd = *(u16 *) ((u8 *) w->frame + 6);
            if ((s16) snd != -1) {
                wk_chr_tbl_sd(w, snd);
            }
        }
    } else {
        *(s8 *) &w->frm_flags = -1;
    }
    return *(s8 *) &w->frm_flags & 0x80;
}

s32 hs_char_move();
s32 hs_char_move(PLW *arg0) {
    if (M2C_FIELD(arg0->frame_attr, s8 *, 1) & 1) {
        pl_char_move(arg0);
    }
    return (s8) arg0->frm_flags & 0x80;
}

s32 hs_char_move2();
s32 hs_char_move2(PLW *arg0) {
    if (M2C_FIELD(arg0->frame_attr, s8 *, 1) & 2) {
        pl_char_move(arg0);
    }
    return (s8) arg0->frm_flags & 0x80;
}

s32 pl_char_move(PLW *arg0) {
    char *p = (char *) arg0;
    s8 temp_v0;
    void *temp_a1;

    if ((*(s8 *) (*(char **) (p + 0xB8) + 1) & 0x40) != 0x40) {
        temp_v0 = *(s8 *) (p + 0xB2) - 1;
        *(s8 *) (p + 0xB2) = temp_v0;
        if (temp_v0 == 0) {
            *(s32 *) (p + 0xB8) += 0x14;
            if (*(s8 *) (p + 0xB3) & 0x80) {
                *(s32 *) (p + 0xB8) = *(s32 *) (*(char **) (p + 0xA0) + 0x14) + **(s32 **) (p + 0xB8);
                char_set3(arg0, *(void **) (p + 0xB8));
            } else {
                temp_a1 = *(void **) (p + 0xB8);
                if ((*(s8 *) ((char *) temp_a1 + 1) & 0x40) == 0x40) {
                    char_set3(arg0, temp_a1);
                    *(s8 *) (p + 0xB3) = -1;
                } else {
                    char_set3(arg0, temp_a1);
                }
            }
        }
    } else {
        *(s8 *) (p + 0xB3) = -1;
    }
    return *(s8 *) (p + 0xB3) & 0x80;
}

void pl_char_set(PLW *wk, s32 a1, s32 a2);
void pl_char_set(PLW *wk, s32 a1, s32 a2) {
    u32 *kinds;
    u8 *anim;
    u32 *p;
    u32 *new_var;

    wk->anim_kind = a1;
    wk->anim_no = a2;
    new_var = wk->anim_kinds;
    kinds = new_var;
    anim = wk->cd->anim;
    p = (u32 *)(anim + kinds[a1]);
    wk->frame = (PL_FRAME *)(anim + p[a2]);
    char_set3((PL_FRAME *) wk, (CHAR_DATA *) wk->frame);
}

void shell_char_set(PLW *arg0, s32 *arg1, s32 arg2);
void shell_char_set(PLW *arg0, s32 *arg1, s32 arg2) {
    u16 sound;

    arg0->frame = (PL_FRAME *) ((u8 *) arg0->cd->anim + arg1[arg2]);
    arg0->frm_02 = (s8) arg0->frame->unk_02;
    arg0->frm_03 = (s8) arg0->frame->unk_03;
    arg0->frm_time = *(s8 *) ((u8 *) arg0->frame + 0);
    arg0->frm_flags = *(s8 *) ((u8 *) arg0->frame + 1);
    arg0->frm_sprite = arg0->frame->sprite;
    arg0->hurt_idx = arg0->hurt_sets + (arg0->frame->hurt_set * 8);
    sound = arg0->frame->sound;
    if ((s16) sound != -1) {
        wk_chr_tbl_sd(arg0, sound);
    }
}

void ef_char_set(PLW *arg0, s32 *arg1, s32 arg2);
void ef_char_set(PLW *arg0, s32 *arg1, s32 arg2) {
    u16 sound;

    arg0->frame = (PL_FRAME *) &arg0->cd->anim[arg1[arg2]];
    arg0->frm_02 = (s8) arg0->frame->unk_02;
    arg0->frm_03 = (s8) arg0->frame->unk_03;
    arg0->frm_time = (s8) arg0->frame->time;
    arg0->frm_flags = *((s8 *) ((u8 *) arg0->frame + 1));
    arg0->frm_sprite = arg0->frame->sprite;
    sound = arg0->frame->sound;
    if ((s16) sound != -1) {
        wk_chr_tbl_sd(arg0, sound);
    }
}

void catch_char_set(s32 a0, s32 a1);
void catch_char_set(s32 a0, s32 a1) {
    void *temp_a3;
    void *temp_a2;
    s32 temp_a1;
    s32 v1;

    M2C_FIELD(a0, s16 *, 0x210) = 1;
    M2C_FIELD(a0, s32 *, 0x23C) = a1;

    temp_a3 = M2C_FIELD(a0, void **, 0x3A0);
    temp_a2 = M2C_FIELD(a0, void **, 0xA0);

    v1 = a1 * 20;

    temp_a1 = M2C_FIELD(temp_a2, s32 *, 0x14);
    M2C_FIELD(a0, s32 *, 0xB8) = *(s32 *)(temp_a1 + M2C_FIELD(temp_a3, s32 *, 0x4)) + temp_a1;
    M2C_FIELD(a0, s32 *, 0xB8) = M2C_FIELD(a0, s32 *, 0xB8) + v1;

    char_set3(a0, M2C_FIELD(a0, s32 *, 0xB8), (s32)temp_a2, (s32)temp_a3);
}

void pl_chr_tbl_sd(void *, u16);
void char_set3(arg0, arg1)
void *arg0;
void *arg1;
{
    u16 sound;

    M2C_FIELD(arg0, void **, 0xB8) = arg1;
    M2C_FIELD(arg0, s32 *, 0x178) = (s32) (M2C_FIELD(arg0, s32 *, 0x174) + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xB8), u8 *, 8) * 8));
    M2C_FIELD(arg0, s32 *, 0x3A4) = (s32) (M2C_FIELD(arg0, s32 *, 0x3A8) + (M2C_FIELD(M2C_FIELD(arg0, void **, 0xB8), u8 *, 0xA) * 4));
    M2C_FIELD(arg0, s8 *, 0xB1) = (s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xB8), s8 *, 2);
    M2C_FIELD(arg0, s8 *, 0xB0) = (s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xB8), s8 *, 3);
    M2C_FIELD(arg0, s8 *, 0xB2) = (s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xB8), s8 *, 0);
    M2C_FIELD(arg0, s8 *, 0xB3) = (s8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xB8), s8 *, 1);
    M2C_FIELD(arg0, s16 *, 0xB4) = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0xB8), s16 *, 4);
    M2C_FIELD(arg0, u8 *, 0xB6) = (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0xB8), u8 *, 0xE);
    sound = M2C_FIELD(M2C_FIELD(arg0, void **, 0xB8), u16 *, 6);
    if ((s16) sound != -1) {
        pl_chr_tbl_sd(arg0, sound);
    }
}

typedef long long s64;
typedef unsigned long long u64;
#define M2C_MACROS_H
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_LWL(expr) (expr)
#define M2C_FIRST3BYTES(expr) (expr)
#define M2C_UNALIGNED32(expr) (expr)
#define M2C_ERROR(desc) (0)
#define M2C_TRAP_IF(cond) (0)
#define M2C_BREAK() (0)
#define M2C_SYNC() (0)
#define M2C_DCACHE_CLEAN(addr) (0)
#define M2C_DCACHE_INVALIDATE(addr) (0)
#define M2C_DCACHE_CLEAN_INVALIDATE(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO(addr) (0)
#define M2C_DCACHE_BLOCK_SETZERO_LOCKED(addr) (0)
#define M2C_ICACHE_INVALIDATE(addr) (0)
#define M2C_PREFETCH(addr) (0)
#define M2C_PREFETCH_STORE(addr) (0)
#define GLUE_F64(a, b) (0.0)
#define MULT_HI(a, b) (0)
#define MULTU_HI(a, b) (0)
#define DMULT_HI(a, b) (0)
#define DMULTU_HI(a, b) (0)
#define CLZ(x) (0)
#define REVERSE_BITS(x) (0)
#define ROTATE_RIGHT(x, shift) (0)
#define ARM_RRX(x, carry) (0)
#define BSWAP32(x) (0)
#define BSWAP16(x) (0)
#define BSWAP16X2(x) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#define M2C_MEMCPY_ALIGNED memcpy
#define M2C_MEMCPY_UNALIGNED memcpy
#define M2C_STRUCT_COPY memcpy
#define M2C_LOAD_SR() (0)
#define M2C_LOAD_GBR() (0)
#define M2C_LOAD_VBR() (0)
#define M2C_STORE_SR(a)
#define M2C_STORE_GBR(a)
#define M2C_STORE_VBR(a)
#define M2C_CMP_STR(a, b) (0)
#define M2C_TAS_B(a) (0)
void gouki_mp_on(void) {
    M2C_FIELD(Sys, s16 *, 0x11C) = -1;
    player_work->disp_on = 0;
    player_work[1].disp_on = 0;
}

void gouki_mp_off();
void gouki_mp_off(arg0)
void *arg0;
{
    s16 *p = (s16 *)((u8 *)Sys + 0x11C);
    if (*p <= -1) {
        if (M2C_FIELD(arg0, s16 *, 0x144) >= 0) {
            *p = 0;
        }
    }
    player_work->disp_on = 1;
    player_work[1].disp_on = 1;
}

void hibiki_mp_on0(void) {
    gouki_mp_on();
}

void hibiki_mp_on1();
void hibiki_mp_on1(void) {
    flSetRenderState(0x14, -1);
    player_work->disp_on = 1;
    player_work[1].disp_on = 1;
}

M2C_UNK bg_set(s32);
void gouki_mp_off();
extern s32 bg_type;
void hibiki_mp_off();
void hibiki_mp_off(void) {
    gouki_mp_off();
    bg_set(bg_type);
}

M2C_UNK dm09_akebono_set();
M2C_UNK dm09_spko_set();
void akebono_pull(void);
void akebono_pull(void) {
    s8 temp_v1;

    if ((Sys->unk_03B[0xCC] != 0) && (Sys->unk_03B[0xE0] != 0) && (Sys->unk_03B[0xD6] != -1) && (M2C_FIELD(Sys, s16 *, 0x11C) <= 0)) {
        M2C_FIELD(Sys, s16 *, 0x11C) = 0x6E;
        temp_v1 = Sys->unk_03B[0xE0];
        switch (temp_v1) {
        case 0:
        default:
            M2C_FIELD(Sys, s16 *, 0x11C) = 0;
            return;
        case 1:
            dm09_spko_set();
            CpSnd_cm_sd_Req(0x6A, 8);
            sdStrVolumeSetN(0);
            return;
        case 2:
            dm09_akebono_set();
            CpSnd_cm_sd_Req(0x69, 8);
            CpSnd_cm_sd_Req(0x68, 8);
            return;
        case 3:
            sdStrVolumeSetN(0);
            CpSnd_cm_sd_Req(0x68, 8);
            dm09_akebono_set2();
            return;
        case 4:
        case 5:
            CpSnd_cm_sd_Req(0x6C, 8);
            CpSnd_cm_sd_Req(0x9D, 8);
            sdStrVolumeSetN(0);
            break;
        }
    }
}

void draw_here();
s16 akebono_move();
s16 akebono_move(void) {
    if (M2C_FIELD(Sys, s16 *, 0x11C) > 0) {
        M2C_FIELD(Sys, s16 *, 0x11C) -= 1;
        if (M2C_FIELD(Sys, s16 *, 0x11C) == 0) {
            sdStreamFadeInN(0x78);
        }
    }
    Work_move(8);
    GameTransSet((s32 *) draw_here);
    return M2C_FIELD(Sys, s16 *, 0x11C);
}
