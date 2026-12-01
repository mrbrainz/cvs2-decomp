#include "common.h"
#include "plw.h"
#include "m2c.h"
extern CS_OPTION_WORK CS_Option_Work;
extern f32 CS_Adjust_X;
extern f32 CS_Adjust_Y;

void AdjustScreen();

s32 vsprintf(char *, char *, void *);
extern char plReportMessage[];
s32 plReport(char *fmt, ...);
s32 plReport(char *fmt, ...) {
    char *ap;

    ap = (char *)__builtin_next_arg(fmt) - ((__builtin_args_info(2) >= 8) ? 0 : ((8 - __builtin_args_info(2)) << 3));
    vsprintf(plReportMessage, fmt, ap);
    return 1;
}

void plMemset(s8 *arg0, s8 arg1, s32 arg2);
void plMemset(s8 *arg0, s8 arg1, s32 arg2) {
    s32 i;

    for (i = 0; i < arg2; i++) {
        *arg0++ = arg1;
    }
}

void plMemcpy(u32 arg0, u32 arg1, s32 arg2);
void plMemcpy(u32 arg0, u32 arg1, s32 arg2) {
    s32 var_t0;
    s8 *var_a0;
    s8 *var_a1;
    s8 temp_a3;

    var_t0 = 0;
    if (var_t0 < arg2) {
        do {
            var_a1 = (s8 *) arg1;
            temp_a3 = *var_a1;
            arg1 = (u32) (var_a1 + 1);
            var_t0 += 1;
            var_a0 = (s8 *) arg0;
            *var_a0 = temp_a3;
            arg0 = (u32) (var_a0 + 1);
        } while (var_t0 < arg2);
    }
}

void plMemmove(u32 arg0, u32 arg1, s32 arg2);
void plMemmove(u32 arg0, u32 arg1, s32 arg2) {
    s32 temp_v1;
    s32 var_t0;
    s32 var_t0_2;
    s8 *var_a0_2;
    s8 *var_a1_2;
    s8 *var_a0_3;
    s8 *var_a1_3;
    s8 temp_a3;
    s8 temp_a3_2;
    u32 var_a0;
    u32 var_a1;

    var_a0 = arg0;
    var_a1 = arg1;
    if (var_a1 < var_a0) {
        if (var_a0 < (u32) (var_a1 + arg2)) {
            temp_v1 = arg2 - 1;
            var_a0 += temp_v1;
            var_a1 += temp_v1;
            var_t0 = 0;
            if (var_t0 < arg2) {
                do {
                    var_a1_2 = (s8 *) var_a1;
                    temp_a3 = *var_a1_2;
                    var_a1 = (u32) (var_a1_2 - 1);
                    var_t0 += 1;
                    var_a0_2 = (s8 *) var_a0;
                    *var_a0_2 = temp_a3;
                    var_a0 = (u32) (var_a0_2 - 1);
                } while (var_t0 < arg2);
            }
        } else {
            goto block_6;
        }
    } else {
block_6:
        var_t0_2 = 0;
        if (var_t0_2 < arg2) {
            do {
                var_a1_3 = (s8 *) var_a1;
                temp_a3_2 = *var_a1_3;
                var_a1 = (u32) (var_a1_3 + 1);
                var_t0_2 += 1;
                var_a0_3 = (s8 *) var_a0;
                *var_a0_3 = temp_a3_2;
                var_a0 = (u32) (var_a0_3 + 1);
            } while (var_t0_2 < arg2);
        }
    }
}

void *plCalcAddress(s32 arg0, s32 arg1, s32 *arg2);
void *plCalcAddress(s32 arg0, s32 arg1, s32 *arg2) {
    u8 *row; u8 *q; void *r;
    if (arg0 < 0 || arg1 < 0 || arg0 >= arg2[1] || arg1 >= arg2[2]) {
        return 0;
    }
    if (arg2[5] == 0) {
 if (arg2[0] & 0x40) { row = ((u8 **)arg2)[4]; q = row + arg2[3] * arg1; r = q + arg0; } else { row = ((u8 **)arg2)[4]; q = row + arg2[3] * arg1; r = q + arg0 / 2; }
 return r; }
 row = ((u8 **)arg2)[4]; q = row + arg2[3] * arg1; return q + arg0 * arg2[5];
}

void *plCalcAddress(s32 arg0, s32 arg1, s32 *arg2);
s32 plDrawPixel(s32 arg0, void *arg1);
s32 plDrawPixel(s32 arg0, void *arg1) {
    typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; s32 x14; s32 x18; s32 x1C; s32 x20; s32 x24; s32 x28; s32 x2C; s32 x30; s32 x34; s32 x38; s32 x3C; s32 x40; s32 x44; } PF;
    PF *f = (PF *)arg0;
    u8 *p;
    s32 flags;
    u32 col;
    s32 k8;
    u32 val;
    s32 lo;
    s32 c;

    p = plCalcAddress(M2C_FIELD(arg1, s16 *, 0), M2C_FIELD(arg1, s16 *, 2), (s32 *)arg0);
    if (p == 0) {
        return 0;
    }
    flags = M2C_FIELD(arg0, s32 *, 0);
    if (flags & 4) {
        switch (M2C_FIELD(arg0, s32 *, 0x14)) {
        case 4:
            *(u32 *)p = M2C_FIELD(arg1, u32 *, 4);
            break;
        case 2:
            *(u16 *)p = M2C_FIELD(arg1, u32 *, 4);
            break;
        case 1:
            *p = M2C_FIELD(arg1, u32 *, 4);
            break;
        case 0:
            if (flags & 0x40) {
                *p = M2C_FIELD(arg1, u32 *, 4);
            } else {
                col = M2C_FIELD(arg1, u32 *, 4);
                c = *p;
                if (((M2C_FIELD(arg1, s16 *, 0) & 1) ^ (flags & 0x10)) != 0) {
                    lo = c & 0xF0;
                    col = col & 0xF;
                } else {
                    lo = c & 0xF;
                    col = (col & 0xF) << 4;
                }
                *p = (lo & 0xFF) | col;
            }
            break;
        }
    } else {
        col = M2C_FIELD(arg1, u32 *, 4);
        k8 = 8;
        flags = (s32)((col >> 16) & 0xFF);
        val = ((f->x44 & ((s32)((col >> 24) & 0xFF) >> (8 - f->x3C))) << f->x40) | (((f->x38 & ((s32)(col & 0xFF) >> (8 - f->x30))) << f->x34) | (((f->x2C & ((s32)((col >> k8) & 0xFF) >> (k8 - f->x24))) << f->x28) | ((f->x20 & (flags >> (8 - f->x18))) << f->x1C)));
        switch (M2C_FIELD(arg0, s32 *, 0x14)) {
        case 2:
            *(u16 *)p = val;
            break;
        case 3:
            p[0] = val;
            p[1] = val >> 8;
            p[2] = val >> 16;
            break;
        case 4:
            *(u32 *)p = val;
            break;
        }
    }
    return 1;
}

s32 plDrawPixel(s32 arg0, void *arg1);
void plDrawPixel_3(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void plDrawPixel_3(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct { s16 x; s16 y; s32 color; } pixel;
    pixel.x = arg1;
    pixel.y = arg2;
    pixel.color = arg3;
    plDrawPixel(arg0, &pixel);
}

u32 plGetColor(s32 arg0, s32 arg1, void *arg2);
u32 plGetColor(s32 arg0, s32 arg1, void *arg2) {
    u32 var_s0;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a1;
    u32 temp_a0_2;
    void *temp_v0;

    temp_v0 = plCalcAddress(arg0, arg1, arg2);
    if (temp_v0 == 0) {
        return 0U;
    }
    temp_a1 = M2C_FIELD(arg2, s32 *, 0);
    if (temp_a1 & 4) {
        temp_a0 = M2C_FIELD(arg2, s32 *, 0x14);
        switch (temp_a0) {
        case 0:
            if (temp_a1 & 0x40) {
                var_s0 = M2C_FIELD(temp_v0, u8 *, 0);
            } else {
                temp_a0_2 = M2C_FIELD(temp_v0, u8 *, 0);
                if (((arg0 & 1) ^ (temp_a1 & 0x10)) != 0) {
                    var_s0 = temp_a0_2 & 0xF;
                } else {
                    var_s0 = (temp_a0_2 >> 4) & 0xF;
                }
            }
            break;
        case 1:
            var_s0 = M2C_FIELD(temp_v0, u8 *, 0);
            break;
        case 2:
            var_s0 = M2C_FIELD(temp_v0, u16 *, 0);
            break;
        case 4:
            var_s0 = M2C_FIELD(temp_v0, u32 *, 0);
            break;
        }
        return var_s0;
    }
    temp_a0_3 = M2C_FIELD(arg2, s32 *, 0x14);
    switch (temp_a0_3) {
    case 2:
        var_s0 = M2C_FIELD(temp_v0, u16 *, 0);
        break;
    case 3:
        var_s0 = M2C_FIELD(temp_v0, u8 *, 0) | ((M2C_FIELD(temp_v0, u8 *, 2) << 0x10) | (M2C_FIELD(temp_v0, u8 *, 1) << 8));
        break;
    case 4:
        var_s0 = M2C_FIELD(temp_v0, u32 *, 0);
        break;
    }
    return ((M2C_FIELD(arg2, s32 *, 0x38) & (var_s0 >> M2C_FIELD(arg2, s32 *, 0x34))) << (8 - M2C_FIELD(arg2, s32 *, 0x30))) | ((((M2C_FIELD(arg2, s32 *, 0x2C) & (var_s0 >> M2C_FIELD(arg2, s32 *, 0x28))) << (8 - M2C_FIELD(arg2, s32 *, 0x24))) << 8) | ((((M2C_FIELD(arg2, s32 *, 0x44) & (var_s0 >> M2C_FIELD(arg2, s32 *, 0x40))) << (8 - M2C_FIELD(arg2, s32 *, 0x3C))) << 0x18) | (((M2C_FIELD(arg2, s32 *, 0x20) & (var_s0 >> M2C_FIELD(arg2, s32 *, 0x1C))) << (8 - M2C_FIELD(arg2, s32 *, 0x18))) << 0x10)));
}

u32 plGetColor(s32 arg0, s32 arg1, void *arg2);
s32 plConvertContext(s32 *arg0, M2C_UNK arg1);
s32 plConvertContext(s32 *arg0, M2C_UNK arg1) {
    s32 var_s0;
    s32 var_s1;

    for (var_s1 = 0; var_s1 < arg0[2]; var_s1++) {
        for (var_s0 = 0; var_s0 < arg0[1]; var_s0++) {
            plDrawPixel_3((s32) arg0, var_s0, var_s1, plGetColor(var_s0, var_s1, (void *)arg1));
        }
    }
    return 1;
}

void CS_key_repeat(void *arg0);
extern s8 CS_PadInfo[];
extern u16 Psw[];
M2C_UNK mlPADGetALL();
extern u8 *flpad_adr;
static void CS_IORead(s32 arg0);
static void CS_IORead(s32 arg0) {
    s32 temp_v0;
    u16 *var_s0;
    u16 var_v1;
    s32 var_a1;
    s32 var_s1;
    s32 var_s2;
    s8 *var_a2;
    void *temp_a1;
    void *temp_v1;
    u8 *var_a3;

    mlPADGetALL();
    var_a3 = flpad_adr;
    var_a2 = CS_PadInfo;
    var_a1 = 0;
    do {
        M2C_FIELD(var_a2, s8 *, 1) = (s8) M2C_FIELD(var_a2, s8 *, 0);
        if (M2C_FIELD(var_a3, u8 *, 0) == 1) {
            M2C_FIELD(var_a2, s8 *, 0) = !(M2C_FIELD(var_a3, u16 *, 2) & 3) ? 0 : 1;
        } else {
            M2C_FIELD(var_a2, s8 *, 0) = 0;
        }
        var_a1 += 1;
        M2C_FIELD(var_a2, s8 *, 2) = 0;
        var_a2 += 4;
        var_a3 += 0x88;
    } while (var_a1 < 4);
    var_s0 = Psw;
    var_s2 = 0;
    var_s1 = 0;
    do {
        var_s0[6] = 0;
        var_s0[7] = 0;
        if (*(flpad_adr + var_s1) == 1) {
            var_s0[1] = var_s0[0];
            temp_v1 = flpad_adr + var_s1;
            if (M2C_FIELD(temp_v1, u8 *, 1) & 0x30) {
                var_s0[6] = (s16) M2C_FIELD(temp_v1, s16 *, 0x2C);
                var_s0[7] = (s16) M2C_FIELD((flpad_adr + var_s1), s16 *, 0x2E);
            }
            temp_a1 = flpad_adr + var_s1;
            temp_v0 = M2C_FIELD(temp_a1, s32 *, 8);
            var_v1 = 0;
            if (temp_v0 & 1) var_v1 |= 1;
            if (temp_v0 & 2) var_v1 |= 2;
            if (temp_v0 & 4) var_v1 |= 4;
            if (temp_v0 & 8) var_v1 |= 8;
            if (M2C_FIELD(temp_a1, u8 *, 1) & 0x30) {
                if (!var_v1) {
                    if (temp_v0 & 0x10000) var_v1 |= 1;
                    if (temp_v0 & 0x20000) var_v1 |= 2;
                    if (temp_v0 & 0x40000) var_v1 |= 4;
                    if (temp_v0 & 0x80000) var_v1 |= 8;
                }
            }
            if (temp_v0 & 0x100) var_v1 |= 0x100;
            if (temp_v0 & 0x200) var_v1 |= 0x200;
            if (temp_v0 & 0x400) var_v1 |= 0x400;
            if (temp_v0 & 0x10) var_v1 |= 0x10;
            if (temp_v0 & 0x20) var_v1 |= 0x20;
            if (temp_v0 & 0x40) var_v1 |= 0x40;
            if (temp_v0 & 0x800) var_v1 |= 0x800;
            if (temp_v0 & 0x80) var_v1 |= 0x80;
            if (temp_v0 & 0x8000) var_v1 |= 0x8000;
            if (temp_v0 & 0x4000) var_v1 |= 0x4000;
            var_s0[0] = var_v1;
        } else {
            var_s0[0] = 0;
        }
        var_s0[2] = ~var_s0[1] & var_s0[0];
        var_s0[3] = var_s0[1] & ~var_s0[0];
        CS_key_repeat(var_s0);
        var_s2 += 1;
        var_s0 += 10;
        var_s1 += 0x88;
    } while (var_s2 < 2);
}

void CS_key_repeat(void *arg0) {
    struct { s8 p[0x10]; u16 v; } *fa_arg0_10;
    struct { s8 p[0x12]; u16 v; } *fa_arg0_12;
    u16 temp_v1;

    fa_arg0_12 = (void *)arg0;
    fa_arg0_10 = (void *)arg0;
    fa_arg0_10->v = 0U;
    if (M2C_FIELD(arg0, u16 *, 2) == M2C_FIELD(arg0, u16 *, 0)) {
        fa_arg0_12->v += 1;
        temp_v1 = fa_arg0_12->v;
        if (((s32) temp_v1 > 0x1E) && ((s32) temp_v1 > 0x23)) {
            fa_arg0_12->v = 0x1EU;
            fa_arg0_10->v = (u16) M2C_FIELD(arg0, u16 *, 0);
        }
    } else {
        fa_arg0_12->v = 0U;
    }
}

extern s32 acr_timer;
extern s32 SystemSleep;
static void CS_IORead(s32 arg0);
M2C_UNK flPS2SetDispalyXY(s32, s32);
s32 fptosi(f32);
extern s32 OverIntFlag;
s32 VBlankInIrq();
s32 VBlankInIrq(void) {
    s32 temp_a0;
    s32 temp_s0;

    temp_s0 = fptosi(CS_Adjust_X);
    flPS2SetDispalyXY(temp_s0, fptosi(CS_Adjust_Y));
    M2C_FIELD(Sys, s32 *, 0x18) = (s32) (M2C_FIELD(Sys, s32 *, 0x18) + 1);
    temp_a0 = OverIntFlag + 1;
    OverIntFlag = temp_a0;
    acr_timer += 0x411B;
    if (SystemSleep != 0) {
        SystemSleep -= 1;
    }
    CS_IORead(temp_a0);
    return 0;
}

s32 CS_SoftReset();
s32 kbd_reset_ck();
extern s32 CS_ResetReq;
extern s8 reset_NG_flag;
s32 CS_SoftResetCheck(s32 arg0);
s32 CS_SoftResetCheck(s32 arg0) {
    s32 var_s0;
    s32 var_s1;
    u16 *var_s2;

    var_s0 = 0;
    if ((reset_NG_flag == 0) && (Sys->unk_03B[7] == 0)) {
        var_s2 = Psw;
        var_s1 = 0;
loop_3:
        if ((((M2C_FIELD(var_s2, u16 *, 0) & 0x4000) == 0x4000) && (M2C_FIELD(var_s2, u16 *, 4) & 0x8000)) || (kbd_reset_ck() != 0)) {
            var_s0 = 1;
            switch (arg0) {                         /* irregular */
            case 0:
                CS_ResetReq = 1;
                goto finish;
            case 1:
                CS_SoftReset(1);
                goto finish;
            }
        }
        {
            var_s1 += 1;
            var_s2 += 0xA;
            if (var_s1 < 2) {
                goto loop_3;
            }
        }
    }
finish:
    reset_NG_flag = 0;
    return var_s0;
}

M2C_UNK CS_ConfigSet();
s32 CS_SoftReset(s32 arg0) {
    SystemSleep = 0x1E;
    Sys->unk_030 = 0x40;
    Sys->unk_000[0] = 1;
    Sys->unk_000[1] = 0;
    Sys->unk_000[2] = 0;
    Sys->unk_000[3] = 0;
    Sys->unk_000[4] = 0;
    Sys->unk_000[5] = 0;
    Sys->unk_000[6] = 0;
    Sys->unk_000[7] = 0;
    Sys->unk_000[0x27] = 5;
    Sys->unk_03B[0x1A] = 0;
    Sys->unk_000[0x26] = 0;
    Sys->unk_03B[0x1D] = 0;
    Sys->unk_03B[0x1F] = 0;
    LoadReqKill(1);
    GameTransReset();
    SysTransReset();
    screen_init();
    Work_init_all_all();
    bg_set(0);
    CS_ConfigSet();
    sdStreamStopN();
    sdAllSoundOffN();
    Vib_stop();
    nwInit_WorkSoftReset();
    Texture_Init();
    return Palette_Init();
}

typedef struct { unsigned __int128 a; unsigned __int128 b; } OptBlk;
extern s8 option_init_tbl[];
extern s32 CS_Groove_Work[];
extern s32 ColPlayer;
extern s32 EditColor[];
extern s32 PlayerName[];
extern s32 SerifuWork[];
extern s32 UsePlayer;
extern s32 col_player_init_tbl;
extern s32 edit_color_init_tbl[];
extern s32 groove_edit_init_tbl[];
extern s32 player_name_init_tbl[];
extern s32 serifu_init_tbl[];
extern s32 use_player_init_tbl;
typedef unsigned __int128 V128;
void CS_ConfDefault(void);
void CS_ConfDefault(void) {

    s32 n;
    OptBlk *dst;
    OptBlk *src;
    src = (OptBlk *)option_init_tbl;
    dst = (OptBlk *)&CS_Option_Work;
    for (n = 4; n > 0; n--) {
        *dst++ = *src++;
    }
    CS_Adjust_X = 0.0f;
    CS_Adjust_Y = 0.0f;
    CS_ConfigSet();
    memcpy(CS_Groove_Work, groove_edit_init_tbl, 0x14);
    memcpy(&CS_Groove_Work[5], groove_edit_init_tbl, 0x14);
    memcpy(&UsePlayer, &use_player_init_tbl, 8);
    memcpy(&ColPlayer, &col_player_init_tbl, 8);
    memcpy(EditColor, edit_color_init_tbl, 0x600);
    memcpy(PlayerName, player_name_init_tbl, 0x180);
    memcpy(SerifuWork, serifu_init_tbl, 0x60);
}

M2C_UNK sdSoundModeSetN(M2C_UNK);
void CS_SoundDefault();
void CS_SoundDefault(void) {
    if (CS_Option_Work.unk_00[0x5] != 0) {
        sdSoundModeSetN(1);
        return;
    }
    sdSoundModeSetN(0);
}

void AdjustScreen(void) {
    CS_Adjust_X = CS_Option_Work.unk_10;
    CS_Adjust_Y = CS_Option_Work.unk_14;
}

M2C_UNK LoadBin(M2C_UNK, s32, M2C_UNK);
s32 flCreateTextureFromTIM2_2(s32, M2C_UNK);
M2C_UNK nfStartUp();
M2C_UNK poladrs_change(s32, s32);
extern s32 RAM_KEEP_WORK_START;
extern s32 SysFont;
void CS_InitLoad(void);
void CS_InitLoad(void) {
    LoadBin(0, RAM_KEEP_WORK_START, 1);
    SysFont = flCreateTextureFromTIM2_2(RAM_KEEP_WORK_START, 4);
    LoadBin(0xF1, (s32)((u8 *)RAM_KEEP_WORK_START + 0x10500), 1);
    LoadBin(0xF2, (s32)((u8 *)RAM_KEEP_WORK_START + 0x41440), 1);
    poladrs_change((s32)((u8 *)RAM_KEEP_WORK_START + 0x41440), (s32)((u8 *)RAM_KEEP_WORK_START + 0x10500));
    LoadBin(0x10E, (s32)((u8 *)RAM_KEEP_WORK_START + 0x43F80), 1);
    LoadBin(0x10D, (s32)((u8 *)RAM_KEEP_WORK_START + 0x484C0), 1);
    poladrs_change((s32)((u8 *)RAM_KEEP_WORK_START + 0x484C0), (s32)((u8 *)RAM_KEEP_WORK_START + 0x43F80));
    LoadBin(0xF8, (s32)((u8 *)RAM_KEEP_WORK_START + 0x54DC0), 1);
    LoadBin(0xF7, (s32)((u8 *)RAM_KEEP_WORK_START + 0x56300), 1);
    poladrs_change((s32)((u8 *)RAM_KEEP_WORK_START + 0x56300), (s32)((u8 *)RAM_KEEP_WORK_START + 0x54DC0));
    nfStartUp();
}
