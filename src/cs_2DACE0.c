#include "common.h"
#include "plw.h"
#include "m2c.h"
extern CS_TRAIN_WORK CS_Train_Work;
static void CS_PauseMove010(void *arg0);
typedef long long s64;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
typedef s8  M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
M2C_UNK memcpy(M2C_UNK *, M2C_UNK *, M2C_UNK);

extern u8 train_def_tbl[];
static void dummy_set_def();
static void CS_PauseMove002();

void CS_Music_Pause();
void CS_Music_Pause(s32 arg0) {
    s8 *temp_a1;

    temp_a1 = &Sys->unk_03B[8];
    if (Sys->unk_03B[8] != arg0) {
        Sys->unk_03B[8] = (s8) arg0;
        if (arg0 != 0) {
            CpSnd_pause_on();
            return;
        }
        CpSnd_pause_off();
    }
}

extern CS_PAUSE_WORK CS_Pause_Work;
static void CS_ShutSetSub();
static void CS_PauseSetSub();
static void CS_PauseExitSub();
extern s8 CS_PadInfo[];
static void CS_PauseCheckSub(); /* arg0 = &CS_Pause_Work, arg1 = player 0/1; unprototyped until the asm body is matched */
void CS_PauseCheck(void);
void CS_PauseCheck(void) {
    s8 *w = (s8 *)&CS_Pause_Work;
    s8 st;
    s8 a1;

    if (CS_Pause_Work.unk_08 > 0) {
        if (*(s16 *)(w + 0xA) > 0) {
            *(s16 *)(w + 0xA) = (s16) (*(s16 *)(w + 0xA) - 1);
            return;
        }
    }
    CS_PauseCheckSub(w, 0);
    CS_PauseCheckSub(w, 1);
    if (w[0] == 0) {
        a1 = w[6];
        if ((a1 == 1) || (w[7] == 1)) {
            w[0] |= 4;
            CS_ShutSetSub(w, 0);
        } else {
            if (a1 == 2) {
                w[0] = 1;
                w[6] = 2;
                w[7] = 0;
                CS_PauseSetSub(w);
            }
            if (w[7] == 2) {
                w[0] = 2;
                w[6] = 0;
                w[7] = 2;
                CS_PauseSetSub(w);
            }
        }
    } else {
        st = w[0];
        if (st & 4) {
            if ((w[6] != 1) && (w[7] != 1)) {
                w[0] &= 3;
                CS_ShutSetSub(w, 1);
            }
        } else if ((w[6] == 1) || (w[7] == 1)) {
            w[0] |= 4;
            CS_ShutSetSub(w, 0);
        } else {
            if (((st == 1) && (w[6] == 0)) || ((st == 2) && (w[7] == 0))) {
                CS_PauseExitSub(w);
            }
        }
    }
    w[4] = (CS_PadInfo[0] == 1) ? 1 : 0;
    w[5] = (CS_PadInfo[4] == 1) ? 1 : 0;
}

extern u16 Psw[];
static void CS_PauseCheckSub(s8 *w, s32 pl) {
    s8 f;
    s32 o;

    if (Sys->unk_134[1] == 0) {
        if (Sys->unk_03B[0xB] == 3) {
            if (!(Sys->unk_000[0x2D] & (1 << pl)) && Sys->unk_126[pl + 6] == 4) {
                w[1] |= 1 << pl;
            } else {
                w[1] = Sys->unk_000[0x2D];
            }
        }
        if (w[1] & (1 << pl)) {
            if (CS_PadInfo[pl * 4] != 0) {
                f = w[0];
                if (f & 4) {
                    if (w[pl + 4] == 0) {
                        if (f & (pl + 1)) {
                            w[pl + 6] = 2;
                        } else {
                            w[pl + 6] = 0;
                        }
                    }
                } else {
                    if ((Psw[pl * 10] & 0xC000) == 0xC000) {
                        return;
                    }
                    if (Psw[2 + pl * 10] & 0x8000) {
                        if (!(f & (pl + 1))) {
                            o = 1 - pl;
                            if (w[o + 6] != 2) {
                                if (Sys->unk_03B[0xB] == 3) {
                                    if (Sys->unk_126[o + 6] == 5) {
                                        if (*player_work[o].lever_src & 0x10) {
                                            return;
                                        }
                                    } else if (*player_work[pl].lever_src & 0x10) {
                                        return;
                                    }
                                } else if (*player_work[pl].lever_src & 0x10) {
                                    return;
                                }
                                if (joy_ok_ck_each((s8)pl) == 0) {
                                    w[pl + 6] = 2;
                                    w[2] = 0;
                                }
                            }
                        }
                    } else if (Sys->unk_03B[0xB] == 7 && Replay_status() != 0 && pl == 0) {
                        w[pl + 6] = 2;
                        w[2] = 1;
                    }
                }
            } else if (Sys->unk_03B[7] == 0) {
                w[pl + 6] = 1;
            }
        }
    }
}

static void CS_ShutSetSub(void *arg0, s32 arg1) {
    struct { s8 p[0x10]; s32 v; } *fa_arg0_10;
    struct { s8 p[0x14]; s32 v; } *fa_arg0_14;
    struct { s8 p[0x18]; s8 v; } *fa_arg0_18;
    struct { s8 p[0x1a]; s8 v; } *fa_arg0_1A;
    struct { s8 p[0x1c]; s32 v; } *fa_arg0_1C;
    struct { s8 p[0xa]; s16 v; } *fa_arg0_A;
    struct { s8 p[0xc]; s8 v; } *fa_arg0_C;
    struct { s8 p[0xd]; s8 v; } *fa_arg0_D;
    struct { s8 p[0x3]; s8 v; } *fa_arg0_3;
    struct { s8 p[0x8]; s16 v; } *fa_arg0_8;
    fa_arg0_8 = (void *)arg0;
    fa_arg0_3 = (void *)arg0;
    fa_arg0_D = (void *)arg0;
    fa_arg0_C = (void *)arg0;
    fa_arg0_A = (void *)arg0;
    fa_arg0_1C = (void *)arg0;
    fa_arg0_1A = (void *)arg0;
    fa_arg0_18 = (void *)arg0;
    fa_arg0_14 = (void *)arg0;
    fa_arg0_10 = (void *)arg0;
    fa_arg0_18->v = 0;
    fa_arg0_3->v = 0;
    fa_arg0_C->v = 0;
    fa_arg0_D->v = 0;
    fa_arg0_1A->v = 0;
    fa_arg0_1C->v = 0;
    fa_arg0_8->v = 0x4650;
    fa_arg0_A->v = 0xA;
    if (arg1 != 0) {
        fa_arg0_10->v = 0x42C40000;
        fa_arg0_14->v = 0x42A00000;
        if (M2C_FIELD(arg0, s8 *, 0x19) != 0) {
            fa_arg0_10->v = 0x43480000;
            fa_arg0_14->v = 0x42C80000;
        }
        if (M2C_FIELD(arg0, s8 *, 0x1B) != 0) {
            fa_arg0_10->v = 0x43700000;
            fa_arg0_14->v = 0x430C0000;
        }
        if ((Sys->unk_03B[8] != 0) && (M2C_FIELD(arg0, s8 *, 0) == 0)) {
            CS_Music_Pause(0);
        }
    } else {
        fa_arg0_10->v = 0x43400000;
        fa_arg0_14->v = 0x42000000;
        Vib_stop();
        if (Sys->unk_03B[8] == 0) {
            CS_Music_Pause(1);
        }
        pause_se(0x92, 0);
    }
}

M2C_UNK Vib_stop();
static s32 pause_se(s32 arg0, s32 arg1);
static void CS_PauseSetSub(void *arg0) {
    M2C_FIELD(arg0, s8 *, 3) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0xE) = 0;
    M2C_FIELD(arg0, s8 *, 0xF) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    M2C_FIELD(arg0, s8 *, 0x19) = 0;
    M2C_FIELD(arg0, s8 *, 0x1A) = 0;
    M2C_FIELD(arg0, s8 *, 0x1B) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    if (Sys->unk_03B[8] == 0) {
        CS_Music_Pause(1);
    }
    pause_se(0x92, 0);
    M2C_FIELD(arg0, s16 *, 8) = 0x4650;
    M2C_FIELD(arg0, s16 *, 0xA) = 0xA;
    M2C_FIELD(arg0, s32 *, 0x10) = 0x42C40000;
    M2C_FIELD(arg0, s32 *, 0x14) = 0x42A00000;
    Vib_stop();
}

void CS_Music_Pause();
static void CS_PauseExitSub(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 6) = 0;
    M2C_FIELD(arg0, s8 *, 7) = 0;
    M2C_FIELD(arg0, s16 *, 8) = 0x4650;
    M2C_FIELD(arg0, s16 *, 0xA) = 0xA;
    if (Sys->unk_03B[8] != 0) {
        CS_Music_Pause(0);
    }
}

void CS_PauseInit(void) {
    extern s8 cmd_list[2];
    extern s8 cmd_top[2];
    extern s8 cmd_cur[2];
    extern s8 cmd_order_tbl[];
    CS_PAUSE_WORK *w;
    s32 i;
    s32 j;

    CS_Pause_Work.unk_00 = 0;
    CS_Pause_Work.unk_01 = 0;
    CS_Pause_Work.unk_02 = 0;
    CS_Pause_Work.unk_03 = 0;
    CS_Pause_Work.unk_0C = 0;
    CS_Pause_Work.unk_0D = 0;
    CS_Pause_Work.unk_0F = 0;
    CS_Pause_Work.unk_0E = 0;
    CS_Pause_Work.unk_18 = 0;
    CS_Pause_Work.unk_19 = 0;
    CS_Pause_Work.unk_1A = 0;
    CS_Pause_Work.unk_1B = 0;
    CS_Pause_Work.unk_1C = 0;
    w = &CS_Pause_Work;
    CS_Music_Pause(0);
    CS_Pause_Work.unk_08 = 0x4650;
    CS_Pause_Work.unk_0A = 0xA;
    CS_Pause_Work.unk_10 = 0x42C40000;
    CS_Pause_Work.unk_14 = 0x42A00000;
    CS_Pause_Work.unk_04 = 0;
    CS_Pause_Work.unk_05 = 0;
    CS_Pause_Work.unk_06 = 0;
    CS_Pause_Work.unk_07 = 0;
    if (Sys->unk_030 == 0x60) {
        switch (Sys->unk_03B[0xB]) {
        case 0:
        case 1:
        case 2:
            w->unk_01 = Sys->unk_03B[0xC8];
            break;
        case 7:
            w->unk_01 = Sys->unk_000[0x2D];
            break;
        case 3:
            w->unk_01 = Sys->unk_000[0x2D];
            break;
        case 4:
        case 5:
        case 6:
        case 8:
            w->unk_01 = 0;
            break;
        }
        if (w->unk_01 & 1) {
            w->unk_04 = 1;
        }
        if (w->unk_01 & 2) {
            w->unk_05 = 1;
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 0x30; j++) {
                if (cmd_order_tbl[j] == player_work[i].char_id) {
                    break;
                }
            }
            if (j >= 0x30) {
                j = 0;
            }
            cmd_list[i] = j;
            cmd_top[i] = 0;
            cmd_cur[i] = 0;
        }
    }
}

static void CS_PauseMove00();
static void CS_PauseMove01();
static void CS_PauseMove02();
static void CS_PauseMove03();
static void CS_PauseMove04();
static void CS_PauseMove05();
static void CS_PauseMove06();
static void CS_PauseMove07();
static void CS_PauseMove08();
static void CS_PauseMove09();
static void CS_PauseMove10();
static void CS_PauseMove11();
static void CS_PauseMove12();
static void CS_PauseDraw(void);
static void CS_PauseDrawSaver(void);
M2C_UNK SysTransSet();

static void CS_PauseDraw(void);
static void CS_PauseDrawSaver(void);
M2C_UNK SysTransSet();
static void CS_PauseMove00();
M2C_UNK SysTransSet();
static void CS_PauseMove02();
static void CS_PauseMove04();
static void CS_PauseMove05();
static void CS_PauseMove06();
static void CS_PauseMove07();
static void CS_PauseMove08();
static void CS_PauseMove09();
static void CS_PauseMove10();
static void CS_PauseMove11();
static void CS_PauseMove12();
void CS_PauseMove(s8 *arg0);
void CS_PauseMove(s8 *arg0) {
    arg0 = (s8 *)&CS_Pause_Work;
    if (CS_Pause_Work.unk_00 & 4) {
        arg0[3] = 0;
        SysTransSet(CS_PauseDraw);
    } else {
        switch (arg0[0xC]) {
        default:
            CS_PauseMove00();
            break;
        case 1:
            CS_PauseMove01();
            break;
        case 2:
            CS_PauseMove02();
            break;
        case 3:
            CS_PauseMove03();
            break;
        case 4:
            CS_PauseMove04();
            break;
        case 5:
            CS_PauseMove05();
            break;
        case 6:
            CS_PauseMove06();
            break;
        case 7:
            CS_PauseMove07();
            break;
        case 8:
            CS_PauseMove08();
            break;
        case 9:
            CS_PauseMove09();
            break;
        case 10:
            CS_PauseMove10();
            break;
        case 11:
            CS_PauseMove11();
            break;
        case 12:
            CS_PauseMove12();
            break;
        }
    }
    SysTransSet(CS_PauseDrawSaver);
}

M2C_UNK cpBeta(f32 *);
static void draw_win(s32 a0, s32 a1, s32 a2, s32 a3, u32 t0, f32 f12);
static void draw_win(s32 a0, s32 a1, s32 a2, s32 a3, u32 t0, f32 f12) {
    union {
        f32 f[12];
        s32 i[12];
    } u;

    u.f[0] = a0;
    u.f[1] = a1;
    u.f[6] = (u32) (a0 + a2);
    u.f[7] = (u32) (a1 + a3);
    u.f[8] = f12;
    u.f[2] = f12;
    u.i[11] = t0;
    u.i[5] = t0;
    cpBeta(u.f);
}

static void draw_win(s32 a0, s32 a1, s32 a2, s32 a3, u32 t0, f32 f12);
static void draw_mado(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
/* D34: the (s32) cast and double 1.0 literals keep draw_mado's float-argument load order once CS_PauseInit is C
   (MWCC hascall heap garbage, NOTES.md D30); codegen is otherwise identical to 1.0f. */
static void draw_mado(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    draw_win((s32)arg0, arg1, arg2, arg3, 0xff000000, 1.1f);
    draw_win(arg0 - 2, arg1, 2, arg3, 0xffffffff, 1.0);
    draw_win(arg0 + arg2, arg1, 2, arg3, 0xffffffff, 1.0);
    draw_win(arg0 - 1, arg1 - 2, arg2 + 2, 2, 0xffffffff, 1.0);
    draw_win(arg0 - 1, arg1 + arg3, arg2 + 2, 2, 0xffffffff, 1.0);
}

static void draw_mado(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
static void pause_pr(s32 x, s32 y, s32 col, const char *fmt, ...);
s32 strlen(s32);
M2C_UNK sprintf(char *, const char *, ...);
extern char anon_881[];
extern char *nuke_msg;
static void CS_PauseDraw(void) {
    char sp20[0x40];
    char sp60[0x40];
    s32 temp_s0;

    draw_mado(0x82, 0xDD, 0x17C, 0x26);
    strcpy(sp20, nuke_msg);
    temp_s0 = strlen((s32)sp20);
    sprintf(sp60, anon_881, sp20);
    pause_pr((0x280 - (temp_s0 * 10)) / 2 - 4, 0xE6, 0x10, sp60);
}

extern u16 Psw[];
extern CS_PAUSE_WORK CS_Pause_Work;
static void CS_PauseDrawSaver(void) {
    union {
        f32 f[12];
        s32 i[12];
    } u;
    CS_PAUSE_WORK *w = &CS_Pause_Work;
    s16 temp_v1;
    s32 col;

    if ((Psw[0] | Psw[10]) != 0) {
        w->unk_08 = 0x4650;
    }
    if (w->unk_08 > 0) {
        temp_v1 = w->unk_08 - 1;
        w->unk_08 = temp_v1;
        if (temp_v1 == 0) {
            w->unk_0A = 0;
        }
        return;
    } else {
        if (w->unk_0A < 0xA) {
            w->unk_0A = (s16) (w->unk_0A + 1);
        }
        col = ((w->unk_0A * 0xA0) / 10) << 24;
        u.f[0] = 0.0f;
        u.f[1] = 0.0f;
        u.f[6] = 640.0f;
        u.f[7] = 480.0f;
        u.f[8] = 0.5f;
        u.f[2] = 0.5f;
        u.i[11] = col;
        u.i[5] = col;
        cpBeta(u.f);
    }
}

static void CS_PauseDraw00(void);
static void CS_PauseMove001(void *arg0);
static void CS_PauseMove000();
static void CS_PauseMove00(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    switch (temp_v1) {
    case 0:
    default:
        CS_PauseMove000();
        break;
    case 1:
        CS_PauseMove001(arg0);
        break;
    case 2:
        CS_PauseMove002();
        break;
    }
    SysTransSet((s32 *) CS_PauseDraw00);
}

#define M2C_MACROS_H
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
static void CS_PauseMove000();
static void CS_PauseMove000(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    M2C_FIELD(arg0, s16 *, 0x20) = 0;
    M2C_FIELD(arg0, s8 *, 3) = 0;
}

static s32 pause_menu_type(void *arg0);
extern u8 pause_tbl[];
static void CS_PauseMove001(void *arg0) {
    s32 type;
    s32 max;
    u8 *tbl;
    u16 hi;
    u16 pad;
    u16 i;
    u32 off;

    s16 cnt = M2C_FIELD(arg0, s16 *, 0x20) + 1;
    M2C_FIELD(arg0, s16 *, 0x20) = cnt;
    if (cnt > 15) {
        ((struct { s8 p[0x20]; s16 v; } *)arg0)->v = 0;
    }
    type = pause_menu_type(arg0);
    tbl = pause_tbl + type * 0xB;
    max = (s8) tbl[0];
    i = (M2C_FIELD(arg0, s8 *, 0) & 1) ? 0 : 1;
    off = i * 0x14;
    hi = Psw[2 + i * 10];
    pad = hi | Psw[8 + i * 10];
    if (M2C_FIELD(arg0, s8 *, 3) != 0) {
        if (hi & 0xFF0) {
            ((struct { s8 p[3]; s8 v; } *)arg0)->v = 0;
            pause_se(0x93, 0);
        }
        return;
    }
    if (joy_ok_ck_each((s8) i) != 0) {
        M2C_FIELD(arg0, s8 *, 0xC) = (s8) (tbl[M2C_FIELD(arg0, s8 *, 0xE) + 1] + 1);
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        M2C_FIELD(arg0, s8 *, 0x18) = 1;
        M2C_FIELD(arg0, s8 *, 0xF) = 0;
        pause_se(0x92, 0);
    } else if (hi & 0x8000) {
        M2C_FIELD(arg0, s8 *, 0xC) = 1;
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        pause_se(0x93, 0);
    } else if (pad & 2) {
        s8 e = M2C_FIELD(arg0, s8 *, 0xE) + 1;
        M2C_FIELD(arg0, s8 *, 0xE) = e;
        if (max - 1 < e) {
            ((struct { s8 p[0xe]; s8 v; } *)arg0)->v = 0;
        }
        ((struct { s8 p[0x20]; s16 v; } *)arg0)->v = 0;
        pause_se(0x90, 0);
    } else if (pad & 1) {
        s8 e = M2C_FIELD(arg0, s8 *, 0xE) - 1;
        M2C_FIELD(arg0, s8 *, 0xE) = e;
        if (e < 0) {
            ((struct { s8 p[0xe]; s8 v; } *)arg0)->v = max - 1;
        }
        ((struct { s8 p[0x20]; s16 v; } *)arg0)->v = 0;
        pause_se(0x90, 0);
    }
}

static void CS_PauseMove002(void) {

}

static s32 pause_menu_type(void *arg0) {
    s8 temp_v1;

    temp_v1 = Sys->unk_03B[0xB];
    switch (temp_v1) {
    case 3:
        return 1;
    case 7:
        return (M2C_FIELD(arg0, u8 *, 2) == 0) ? 2 : 3;
    default:
        return 0;
    }
}

f32 flSin(f32);
static void draw_cursor();
static void draw_cursor(arg0, arg1, arg2, arg3, idx)
s16 *arg0;
s32 arg1;
s32 arg2;
s32 arg3;
s32 idx;
{
  f32 ang = (3.1415927f * ((360.0f * ((f32) ((arg0[idx + 0x10] & 0xF) << 12))) / 65536.0f)) / 180.0f;
  s32 v = (s32) ((float) ((flSin(ang) * 127.0) + 128.0));
  draw_win(arg1 + 4, arg3 + 6, arg2 - 8, 4, v | 0xFFFF0000, 1.0f);
}

static void draw_cursor();
static void CS_PauseDraw00(void) {
    extern s32 pause_str[];
    extern char anon_985[];
    extern char anon_986[];
    extern char anon_987[];
    char buf[0x40];
    s32 n;
    s32 tbl;
    s32 y;
    CS_PAUSE_WORK *w = &CS_Pause_Work;
    s32 pl;
    s32 x;
    s32 h;
    s32 cy;
    s32 i;

    if (CS_Pause_Work.unk_03 != 0) {
        return;
    }
    tbl = (s32)pause_tbl + pause_menu_type(w) * 0xB;
    n = *(s8 *)tbl;
    pl = (w->unk_00 & 1) ? 0 : 1;
    x = (w->unk_02 == 0) ? 0xA0 : 0xA0;
    y = (0x1E0 - ((h = n * 20) + 0x2C)) / 2;
    draw_mado(x, y, 0x280 - x * 2, 0x20);
    if (w->unk_02 == 0) {
        sprintf(buf, anon_985, pl + 0x31);
    } else {
        sprintf(buf, anon_986);
    }
    pause_pr((u32)(0x280 - strlen((s32)buf) * 14) >> 1, y + 8, 0x10, buf);
    draw_mado(x, y + 0x30, 0x280 - x * 2, h + 0xC);
    cy = y + 0x38 + w->unk_0E * 20;
    draw_cursor(w, x, 0x280 - x * 2, cy, 0);
    pause_pr(0xAD, cy, 8, anon_987);
    for (i = 0; i < n; i++) {
        pause_pr(0xBB, y + 0x38 + i * 20, 0x10, (char *)pause_str[*(s8 *)(i + tbl + 1)]);
    }
}

static void CS_PauseMove011(void *arg0);
static void CS_PauseMove012(void *arg0);
static void CS_PauseMove01(void *arg0) {
    switch (M2C_FIELD(arg0, s8 *, 0xD)) {
    case 0:
    default:
        CS_PauseMove010(arg0);
        break;
    case 1:
        CS_PauseMove011(arg0);
        break;
    case 2:
        CS_PauseMove012(arg0);
        break;
    }
}

M2C_UNK SysTransSet(M2C_UNK *);
extern s8 turbo_tbl[4];
static void CS_PauseMove010(void *arg0) {
    u16 temp_a2;
    s8 temp_t0;

    temp_a2 = (M2C_FIELD(arg0, s8 *, 0) & 1) ? 0 : 1;
    temp_t0 = Sys->unk_03B[0xB];
    if ((temp_t0 == 3) && (Sys->unk_03B[0xDC] != turbo_tbl[CS_Train_Work.unk_10[4]])) {
        goto set6;
    }
    if ((temp_t0 == 3) && (*(s8 *)((temp_a2 ^ 1) + (s32)Sys + 0x12C) != 3) && (CS_Train_Work.unk_00[2] == 3)) {
set6:
        M2C_FIELD(arg0, s8 *, 0xC) = 6;
        M2C_FIELD(arg0, s8 *, 0xD) = 0;
        SysTransSet((s32 *) CS_PauseDraw00);
        return;
    }
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    M2C_FIELD(arg0, s16 *, 0x20) = 0;
    M2C_FIELD(arg0, s16 *, 0x22) = 0xA;
    SysTransSet((s32 *) CS_PauseDraw00);
}

static void CS_PauseDraw00(void);
static void CS_PauseMove011();
static void CS_PauseMove011(void *arg0) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s16 *, 0x22) - 1;
    M2C_FIELD(arg0, s16 *, 0x22) = temp_v0;
    if ((s16) temp_v0 == 0) {
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    }
    SysTransSet((void *)CS_PauseDraw00);
}

static void CS_PauseMove012();
M2C_UNK TrainingWorkSet();
static void CS_PauseMove012(void *arg0);
static void CS_PauseMove012(void *arg0) {
    s8 temp_a1;
    u32 temp_v0;
    u16 temp_v1;

    temp_a1 = M2C_FIELD(arg0, s8 *, 0);
    if ((temp_a1 & 1) != 0) {
        temp_v1 = 0;
    } else {
        temp_v1 = 1;
    }
    temp_v0 = temp_v1;
    temp_v0 += (u32) arg0;
    M2C_FIELD((u8 *) temp_v0, s8 *, 6) = 0;
    TrainingWorkSet();
}

static void CS_PauseMove020();
static void CS_PauseMove022();
extern s32 SystemSleep;
static M2C_UNK CS_PauseMove021(CS_PAUSE_WORK *wk);
static void CS_PauseDraw02(void);
static void CS_PauseMove02(void *arg0) {
    switch (M2C_FIELD(arg0, s8 *, 0xD)) {
    default:
        CS_PauseMove020();
        break;
    case 1:
        CS_PauseMove021(arg0);
        break;
    case 2:
        CS_PauseMove022();
        return;
    }
    if (SystemSleep == 0) {
        SysTransSet((void *)CS_PauseDraw02);
    }
}

static void CS_PauseMove020(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    M2C_FIELD(arg0, s8 *, 0xF) = 1;
}

s32 joy_cancel_ck_each(s8);
M2C_UNK screen_fade_set(M2C_UNK, M2C_UNK, M2C_UNK);
static M2C_UNK CS_PauseMove021(CS_PAUSE_WORK *wk) {
    s32 i;
    u16 pad;

    i = (wk->unk_00 & 1) ? 0 : 1;
    pad = Psw[2 + i * 10] | Psw[8 + i * 10];
    if (joy_ok_ck_each((s8) i) != 0) {
        if (wk->unk_0F == 0) {
            wk->unk_0D++;
            wk->unk_20[0] = 0x5A;
            pause_se(0x92, 0);
            screen_fade_set(0, 0x3C, 1);
            Sys->unk_134[1] = 1;
            return;
        }
        goto cancel;
    }
    if (joy_cancel_ck_each((s8) i) != 0) {
cancel:
        wk->unk_0C = 0;
        wk->unk_0D = 0;
        wk->unk_18 = 0;
        pause_se(0x93, 0);
        return;
    }
    if (pad & 0xC) {
        wk->unk_0F ^= 1;
        pause_se(0x91, 0);
    }
}

M2C_UNK CS_SoftReset(M2C_UNK);
static void CS_PauseMove022(void *arg0) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s16 *, 0x20) - 1;
    M2C_FIELD(arg0, s16 *, 0x20) = temp_v1;
    if ((s16) temp_v1 == 0) {
        CS_SoftReset(1);
    }
}

extern CS_PAUSE_WORK CS_Pause_Work;
extern const char anon_1077[];
extern const char anon_1078_003D6748[];
extern const char anon_1079[];
extern const char *exit_msg[2];
static void CS_PauseDraw02(void) {
    s32 var_a2;
    s32 var_s0;

    draw_mado(0x70, 0xBC, 0x1A0, 0x65);
    pause_pr(0x80, 0xCA, 0x10, exit_msg[0]);
    pause_pr(0x100, 0xE0, 0x10, exit_msg[1]);
    if (CS_Pause_Work.unk_0F == 0) {
        var_a2 = 0x11;
        var_s0 = 0x14;
    } else {
        var_a2 = 0x14;
        var_s0 = 0x11;
    }
    pause_pr(0x108, 0x102, var_a2, anon_1077);
    pause_pr(0x15C, 0x102, var_s0, anon_1078_003D6748);
    pause_pr(0x140, 0x102, 0x10, anon_1079);
}

static void CS_PauseMove030();
static void CS_PauseMove031();
static void CS_PauseDraw03(void);
static void CS_PauseMove032();

static void CS_PauseMove03(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    switch (temp_v1) {
    case 0:
    default:
        CS_PauseMove030();
        break;
    case 1:
        CS_PauseMove031();
        break;
    case 2:
        CS_PauseMove032();
        break;
    }
    SysTransSet((void *)CS_PauseDraw03);
}

extern CS_OPTION_WORK CS_Option_Work;
extern u8 btn_w[];
static void key_cfg_ld(void);
static void key_cfg_ld(void) {
    s32 i;
    u8 *src;
    u8 *dst;
    s32 flags;

    src = (u8 *)&CS_Option_Work;
    dst = btn_w;
    i = 0;
    do {
        i++;
        dst[0] = src[0x20];
        dst[1] = src[0x22];
        dst[2] = src[0x24];
        dst[3] = src[0x26];
        dst[4] = src[0x28];
        dst[5] = src[0x2A];
        dst[6] = src[0x2C];
        dst[7] = src[0x2E];
        src += 0x10;
        dst += 9;
    } while (i < 2);

    flags = CS_Option_Work.unk_00[0x7];
    btn_w[8] = (u8) (flags & 1);
    btn_w[0x11] = (u8) ((flags >> 1) & 1);
}

static void key_cfg_st(void);
static void key_cfg_st(void) {
    s32 var_a1;
    s8 *var_a2;
    u8 *var_a3;

    var_a2 = (s8 *)&CS_Option_Work;
    var_a3 = btn_w;
    var_a1 = 0;
    do {
        var_a1 += 1;
        *(s16 *)(var_a2 + 0x20) = (s16)(s8)var_a3[0];
        *(s16 *)(var_a2 + 0x22) = (s16)(s8)var_a3[1];
        *(s16 *)(var_a2 + 0x24) = (s16)(s8)var_a3[2];
        *(s16 *)(var_a2 + 0x26) = (s16)(s8)var_a3[3];
        *(s16 *)(var_a2 + 0x28) = (s16)(s8)var_a3[4];
        *(s16 *)(var_a2 + 0x2A) = (s16)(s8)var_a3[5];
        *(s16 *)(var_a2 + 0x2C) = (s16)(s8)var_a3[6];
        *(s16 *)(var_a2 + 0x2E) = (s16)(s8)var_a3[7];
        var_a2 += 0x10;
        var_a3 += 9;
    } while (var_a1 < 2);
    CS_Option_Work.unk_00[0x7] = (s8)((s8)btn_w[8] | ((s8)btn_w[0x11] << 1));
}

extern u8 option_init_tbl[];
static void key_cfg_def(s32 arg0);
static void key_cfg_def(s32 arg0) {
    btn_w[arg0 * 9] = option_init_tbl[arg0 * 0x10 + 0x20];
    btn_w[arg0 * 9 + 1] = option_init_tbl[arg0 * 0x10 + 0x22];
    btn_w[arg0 * 9 + 2] = option_init_tbl[arg0 * 0x10 + 0x24];
    btn_w[arg0 * 9 + 3] = option_init_tbl[arg0 * 0x10 + 0x26];
    btn_w[arg0 * 9 + 4] = option_init_tbl[arg0 * 0x10 + 0x28];
    btn_w[arg0 * 9 + 5] = option_init_tbl[arg0 * 0x10 + 0x2A];
    btn_w[arg0 * 9 + 6] = option_init_tbl[arg0 * 0x10 + 0x2C];
    btn_w[arg0 * 9 + 7] = option_init_tbl[arg0 * 0x10 + 0x2E];
    btn_w[arg0 * 9 + 8] = ((s8)option_init_tbl[7] >> arg0) & 1;
}

extern s8 btn_y[8];
extern s8 m_ctr[8];
static void CS_PauseMove030(arg0)
void *arg0;
{
    s8 *p = arg0;
    p[0xD]++;
    btn_y[0] = 0;
    btn_y[1] = 0;
    p[0x1B] = 0;
    key_cfg_ld();
    m_ctr[0] = 0;
    m_ctr[1] = 0;
}

extern s8 CS_PadInfo[];
static s32 get_pad_type(s32 arg0);
static s32 get_pad_type(s32 arg0) {
    s32 r;
    if (CS_PadInfo[arg0 * 4 + 2] == 1) {
        r = 1;
    } else {
        r = 0;
    }
    return r;
}

extern s8 p03_max[];
extern s8 p03_key[];
static void CS_PauseMove031_sub(s32 arg0, s32 i);
static void CS_PauseMove031_sub(s32 arg0, s32 i) {
    s8 old;
    s8 key;
    s8 max;
    u16 pad;
    s8 v;
    s16 c;
    CS_PAUSE_WORK *wk = (CS_PAUSE_WORK *)arg0;

    c = wk->unk_20[i] + 1;
    wk->unk_20[i] = c;
    if (c > 15) {
        wk->unk_20[i] = 0;
    }
    if (m_ctr[i] > 0) {
        m_ctr[i]--;
        return;
    }
    pad = Psw[2 + i * 10] | Psw[8 + i * 10];
    max = p03_max[btn_y[i]];
    get_pad_type(i);
    key = p03_key[btn_y[i]];
    old = *(s8 *)(key + (btn_w + i * 9));
    if (joy_ok_ck_each((s8)i) != 0) {
        switch (btn_y[i]) {
        case 10:
            ((CS_PAUSE_WORK *)arg0)->unk_0D = 2;
            break;
        case 9:
            key_cfg_def(i);
            break;
        default:
            return;
        }
        pause_se(0x92, i + 1);
    } else if (joy_cancel_ck_each((s8)i) != 0) {
        ((CS_PAUSE_WORK *)arg0)->unk_0D++;
        pause_se(0x93, i + 1);
    } else if (pad & 2) {
        if (++btn_y[i] > 10) {
            btn_y[i] = 0;
        }
        wk->unk_20[i] = 0;
        pause_se(0x90, i + 1);
    } else if (pad & 1) {
        if (--btn_y[i] < 0) {
            btn_y[i] = 10;
        }
        wk->unk_20[i] = 0;
        pause_se(0x90, i + 1);
    } else if (pad & 8) {
        if (key < 9) {
            v = old + 1;
            if (max - 1 < v) {
                v = 0;
            }
common:
            if (old != v) {
                *(s8 *)(key + (btn_w + i * 9)) = v;
                pause_se(0x91, i + 1);
                if (key == 8 && v == 1) {
                    CS_Option_Work.unk_00[0x7] = (s8)((s8)btn_w[8] | ((s8)btn_w[0x11] << 1));
                    Vib_req(i, 1);
                    m_ctr[i] = 60;
                }
            }
        }
    } else if (pad & 4) {
        if (key < 9) {
            v = old - 1;
            if (v < 0) {
                v = max - 1;
            }
            goto common;
        }
    }
}

static void CS_PauseMove031_sub(s32 arg0, s32 i);
static void key_cfg_st(void);
static void CS_PauseMove031();
static void CS_PauseMove031(s32 arg0) {
    s32 uninit_a0;
    s32 uninit_a1;
    CS_PauseMove031_sub(arg0, 0);
    CS_PauseMove031_sub(arg0, 1);
    key_cfg_st();
}

#define M2C_MACROS_H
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
static void CS_PauseMove032();
static void CS_PauseMove032(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
}

extern CS_PAUSE_WORK CS_Pause_Work;
static void CS_PauseDraw03_sub(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 pause_str[];
static void CS_PauseDraw03(void) {
    s32 text_len;
    s32 temp_s1;
    s32 var_s1;
    s32 base = (s32)&CS_Pause_Work;

    draw_mado(0x20, 0x5A, 0x240, 0x20);
    temp_s1 = pause_str[2];
    text_len = strlen(temp_s1);
    pause_pr((s32) ((u32) (0x280 - (((text_len * 8) - text_len) * 2)) >> 1), 0x62, 0x10, (const char *)temp_s1);
    var_s1 = 0;
    do {
        CS_PauseDraw03_sub(base, var_s1, 0x20, 0x8A, 0x118);
        var_s1 += 1;
    } while (var_s1 < 2);
}

extern s32 btn_str1[];
extern s32 btn_str2[];extern s8 p03_psy[];
extern s8 p03_top[];
static void CS_PauseDraw03_sub(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s8 key;
    s32 w;
    s8 *flag;
    s32 x;
    s32 str;
    s32 y;
    s32 i;
    s8 type;
    s32 col;
    s32 top;

    type = get_pad_type(arg1);
    if (arg1 == 0) {
        x = arg2;
    } else {
        x = 0x148;
    }
    draw_mado(x, arg3, arg4, 0xFC);
    if (((s8 *)(arg1 + arg0))[4] != 0) {
        draw_cursor(arg0, x, arg4, arg3 + 8 + p03_psy[btn_y[arg1]] * 0x14, arg1);
    }
    flag = (s8 *)(arg0 + arg1);
    for (i = 0; i < 0xB; i++) {
        col = flag[4] ? 0x10 : 0x13;
        key = p03_key[i];
        str = btn_str1[p03_key[type * 0xB + i]];
        if (i < 9) {
            w = arg4 / 2;
        } else {
            w = arg4;
        }
        y = arg3 + 8 + p03_psy[i] * 0x14;
        pause_pr(x + ((u32)(w - strlen(str) * 0xE) >> 1), y, col, (const char *)str);
        top = p03_top[i];
        if (top >= 0) {
            str = btn_str2[top + ((s8 *)&btn_w[arg1 * 9])[key]];
            pause_pr(((x + arg4 / 2) + ((u32)(arg4 / 2 - strlen(str) * 0xE) >> 1)) - 8, y, col, (const char *)str);
        }
    }
}

static M2C_UNK CS_PauseMove040();
static M2C_UNK CS_PauseMove041(CS_PAUSE_WORK *wk);
static void CS_PauseDraw04(void);
static void CS_PauseMove042();
static void CS_PauseMove04(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    switch (temp_v1) {
    case 0:
    default:
        CS_PauseMove040();
        break;
    case 1:
        CS_PauseMove041(arg0);
        break;
    case 2:
        CS_PauseMove042();
        break;
    }
    SysTransSet((s32 *) CS_PauseDraw04);
}

static M2C_UNK CS_PauseMove040(arg0)
void *arg0;
{
    s8 b = !(M2C_FIELD(arg0, s8 *, 0) & 1) ? 1 : 0;
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    M2C_FIELD(arg0, s8 *, 0x1B) = b;
}

static M2C_UNK CS_PauseMove041(CS_PAUSE_WORK *wk) {
    extern s8 cmd_list[2];
    extern s8 cmd_top[2];
    extern s8 cmd_order_tbl[];
    extern char *cmdlist_tbl[];
    u16 k;
    u16 pad;
    char **q;
    u16 n;

    k = wk->unk_1B;
    pad = Psw[2 + k * 10] | Psw[8 + k * 10];
    for (n = 0, q = (char **)cmdlist_tbl[cmd_order_tbl[cmd_list[k]]]; n < 0x80; n++) {
        if (q[0] == 0) {
            break;
        }
        q += 5;
    }
    if (joy_ok_ck_each((s8) k) != 0 || joy_cancel_ck_each((s8) k) != 0) {
        wk->unk_0D++;
        pause_se(0x93, 0);
        return;
    }
    if (pad & 2) {
        if (n > cmd_top[k] + 3) {
            cmd_top[k]++;
            pause_se(0x91, 0);
        }
    } else if (pad & 1) {
        if (cmd_top[k] > 0) {
            cmd_top[k]--;
            pause_se(0x91, 0);
        }
    }
}

static void CS_PauseMove042();
static void CS_PauseMove042(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
}

void nfSetSize(f32);
void nfSetTrnsl(f32);
void nfSetColor(s32);
extern char anon_1359[];
extern char *lv3_max_msg;
extern s8 cmd_top[2];
static void command_draw(s8 *arg0, s32 x, s32 y, char **msg, s32 n);
static void command_draw(s8 *arg0, s32 x, s32 y, char **msg, s32 n) {
    s32 top;
    s32 px;
    s32 py;
    s32 ty;
    u32 col;

    if (msg[0] == 0) {
        return;
    }
    top = arg0[0x1B];
    px = x + 8;
    py = y + n * 0x60;
    if (*(s8 *)(msg + 4) < 0) {
        col = 0xFF0000FF;
    } else if (*(s8 *)(msg + 4) & 0x20) {
        col = 0xFFCF006F;
    } else {
        col = 0xFFFF0000;
    }
    draw_win(x, py, 0x200, 0x14, col, 1.0f);
    pause_pr(px, py + 3, 8, anon_1359, cmd_top[top] + n + 1);
    nfSetSize(1.0f);
    nfSetTrnsl(1.0f);
    nfSetColor(0x20);
    pause_pr(px + 0x2C, ty = (py * 0x1E0) / 480 + 3, 8, msg[0]);
    if (*(s8 *)(msg + 4) > 0 && (*(s8 *)(msg + 4) & 0x20)) {
        pause_pr(px + 0x166, ty, 8, lv3_max_msg);
    }
    py += 0x24;
    if (msg[1] != 0) {
        pause_pr(px + 4, py, 8, msg[1]);
        py += 0x1E;
    }
    if (msg[2] != 0) {
        pause_pr(px + 4, py, 8, msg[2]);
    }
}

extern s8 cmd_list[2];
extern s8 cmd_order_tbl[];
extern char *cmdlist_tbl[];
extern u8 player_name_init_tbl[];
extern char anon_1378[];
s32 no2code(void *, void *);
static void CS_PauseDraw04(void) {
    char buf[0x40];
    s32 k;
    s32 c;
    char *p;
    char *q;
    s32 i;
    s8 *base = (s8 *)&CS_Pause_Work;

    k = CS_Pause_Work.unk_1B;
    c = cmd_order_tbl[cmd_list[k]];
    draw_mado(0x40, 0x48, 0x200, 0x20);
    sprintf(buf, anon_1378, pause_str[3]);
    p = buf + strlen((s32)buf);
    no2code(player_name_init_tbl + c * 8, p);
    while (*p != ' ' && *p != 0) {
        p++;
    }
    p[0] = ')';
    p[1] = 0;
    pause_pr((u32)(0x280 - strlen((u32)buf) * 14) >> 1, 0x50, 0x10, buf);
    q = cmdlist_tbl[c];
    q += cmd_top[k] * 20;
    draw_mado(0x40, 0x78, 0x200, 0x120);
    for (i = 0; i < 3; i++) {
        command_draw(base, 0x40, 0x78, (char **)q, i);
        q += 20;
    }
}

static void CS_PauseMove050();
static void CS_PauseMove051();
static void CS_PauseMove052();
static void CS_PauseMove05(void *arg0) {
    s8 temp_v1;

    switch (M2C_FIELD(arg0, s8 *, 0xD)) {
    default: CS_PauseMove050(); break;
    case 1: CS_PauseMove051(); return;
    case 2: CS_PauseMove052(); return;
    }
    SysTransSet((s32 *) CS_PauseDraw00);
}

static void CS_PauseMove050(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    M2C_FIELD(arg0, s16 *, 0x20) = 0;
    M2C_FIELD(arg0, s16 *, 0x22) = 0x5A;
    screen_fade_set(-1, 0x3C, 1);
    Sys->unk_134[1] = 1;
}

static void CS_PauseMove051(void *arg0) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s16 *, 0x22) - 1;
    M2C_FIELD(arg0, s16 *, 0x22) = temp_v1;
    if ((s16) temp_v1 == 0) {
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    }
}

static void CS_PauseMove052(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    sdAllSoundOffN();
    sdStreamStopN();
    CS_Train_Work.unk_30 = 0;
    ToSelect();
}

static void CS_PauseMove060();
static void CS_PauseMove061();
static void CS_PauseMove062();
static void CS_PauseMove06(void *arg0) {
    s8 temp_v1;

    switch (M2C_FIELD(arg0, s8 *, 0xD)) {
    default: CS_PauseMove060(); break;
    case 1: CS_PauseMove061(); return;
    case 2: CS_PauseMove062(); return;
    }
    SysTransSet((s32 *) CS_PauseDraw00);
}

static void CS_PauseMove060(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    M2C_FIELD(arg0, s16 *, 0x20) = 0;
    M2C_FIELD(arg0, s16 *, 0x22) = 0x78;
    screen_fade_set(0, 0x3C, 6);
    Sys->unk_134[1] = 1;
}

static void CS_PauseMove061(void *arg0) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s16 *, 0x22) - 1;
    M2C_FIELD(arg0, s16 *, 0x22) = temp_v1;
    if ((s16) temp_v1 == 0) {
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    }
}

M2C_UNK TrainingWorkSet();
static void CS_PauseMove062(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    sdAllSoundOffN();
    sdStreamStopN();
    TrainingWorkSet();
    Sys->unk_000[4] = 1;
    screen_fade_set(-1, 0x10, 5);
    Sys->unk_134[1] = 0;
    Work_init_all();
    stage_set_init();
}

static M2C_UNK CS_PauseMove070(CS_PAUSE_WORK *wk);
M2C_UNK CS_PauseMove071();
static asm void CS_PauseMove072(void);
void CS_PauseDraw07(void);
static void CS_PauseMove07(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    switch (temp_v1) {
    case 0:
    default:
        CS_PauseMove070(arg0);
        break;
    case 1:
        CS_PauseMove071();
        break;
    case 2:
        CS_PauseMove072();
        break;
    }
    SysTransSet((s32 *)CS_PauseDraw07);
}

extern s8 CS_PadInfo[];
static s32 tr_item_ck(void *arg0, s32 arg1, s32 arg2, s32 arg3);
static s32 tr_item_ck(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    PLW *temp_t1;

    temp_t1 = &player_work[arg3];
    switch (arg1) {                                 /* switch 1; irregular */
    case 0:                                         /* switch 1 */
        if ((arg2 == 1) && (temp_t1->groove != 3)) {
            return 1;
        }
        break;
    case 1:                                         /* switch 1 */
        if (temp_t1->groove < 0) {
            return 1;
        }
        goto block_47;
    case 2:                                         /* switch 1 */
        switch (arg2) {                             /* switch 2; irregular */
        case 4:                                     /* switch 2 */
            if (*(CS_PadInfo + (arg3 * 4)) == 0) {
                return 1;
            }
            goto block_47;
        case 6:                                     /* switch 2 */
            if (M2C_FIELD(arg0, s8 *, 0x30) == 0) {
                return 1;
            }
            goto block_47;
        }
        break;
    case 3:                                         /* switch 1 */
        switch (arg2) {                             /* switch 3 */
        case 4:                                     /* switch 3 */
        case 5:                                     /* switch 3 */
            if (temp_t1->unk_1EA[1] != 1) {
                return 1;
            }
            goto block_47;
        case 6:                                     /* switch 3 */
        case 7:                                     /* switch 3 */
            if (temp_t1->unk_1EA[2] != 1) {
                return 1;
            }
            goto block_47;
        case 8:                                     /* switch 3 */
        case 9:                                     /* switch 3 */
            if (temp_t1->can_gc_atck != 1) {
                return 1;
            }
            if (M2C_FIELD(arg0, s8 *, 2) == 3) {
                return 1;
            }
            goto block_47;
        case 10:                                    /* switch 3 */
        case 11:                                    /* switch 3 */
        case 12:                                    /* switch 3 */
            if (temp_t1->unk_1F2[0] != 1) {
                return 1;
            }
            if (M2C_FIELD(arg0, s8 *, 2) == 3) {
                return 1;
            }
            goto block_47;
        }
        break;
    case 6:                                         /* switch 1 */
        switch (arg2) {                             /* switch 4; irregular */
        case 1:                                     /* switch 4 */
        case 2:                                     /* switch 4 */
            if (temp_t1->unk_1E4[2] != 1) {
                return 1;
            }
            goto block_47;
        case 3:                                     /* switch 4 */
        case 4:                                     /* switch 4 */
            if (temp_t1->unk_1E4[3] != 1) {
                return 1;
            }
            goto block_47;
        case 5:                                     /* switch 4 */
            if ((temp_t1->unk_1E4[2] != 1) && (temp_t1->unk_1E4[3] != 1)) {
                return 1;
            }
            goto block_47;
        }
        break;
    }
block_47:
    return 0;
}

static s32 tr_item_ck2(s32 arg0, s32 arg1);
static s32 tr_item_ck2(s32 arg0, s32 arg1) {
    PLW *wk = &player_work[arg1];
    if (arg0 == 1 && wk->groove < 0) return 1;
    return 0;
}

static M2C_UNK CS_PauseMove070(CS_PAUSE_WORK *wk) {
    s32 i;
    CS_TRAIN_WORK *tw = &CS_Train_Work;
    s32 j;

    wk->unk_0D++;
    i = (wk->unk_00 & 1) ? 0 : 1;
    for (j = 0; j < 9; j++) {
        if (tr_item_ck(tw, j, tw->unk_00[j], i ^ 1) != 0) {
            tw->unk_00[j] = ((s8 *)train_def_tbl)[j];
        }
    }
}

extern s8 p07_max[];
M2C_UNK CS_PauseMove071(wk)
CS_PAUSE_WORK *wk;
{
    u16 i;
    s8 max;
    CS_TRAIN_WORK *tw = &CS_Train_Work;
    u16 pad;
    s8 old;
    s8 v;
    s16 cnt;
    s32 j;

    cnt = wk->unk_20[0] + 1;
    wk->unk_20[0] = cnt;
    if (cnt > 15) {
        wk->unk_20[0] = 0;
    }
    i = (wk->unk_00 & 1) ? 0 : 1;
    pad = Psw[2 + i * 10] | Psw[8 + i * 10];
    max = p07_max[wk->unk_0F];
    if (joy_ok_ck_each((s8) i) != 0) {
        switch (wk->unk_0F) {
        case 8:
            wk->unk_0D++;
            break;
        case 7:
            dummy_set_def();
            break;
        default:
            return;
        }
        pause_se(0x92, 0);
    } else if (joy_cancel_ck_each((s8) i) != 0) {
        wk->unk_0D++;
        pause_se(0x93, 0);
    } else if (pad & 2) {
        if (++wk->unk_0F > 8) {
            wk->unk_0F = 0;
        }
        wk->unk_20[0] = 0;
        pause_se(0x90, 0);
    } else if (pad & 1) {
        if (--wk->unk_0F < 0) {
            wk->unk_0F = 8;
        }
        wk->unk_20[0] = 0;
        pause_se(0x90, 0);
    } else if (pad & 8) {
        if (tr_item_ck2(wk->unk_0F, (u16)i ^ 1) == 0) {
            old = tw->unk_00[wk->unk_0F];
            v = old + 1;
            if (max - 1 < v) {
                v = 0;
            }
            if (old != v) {
                tw->unk_00[wk->unk_0F] = v;
                pause_se(0x91, 0);
            }
        }
    } else if (pad & 4) {
        if (tr_item_ck2(wk->unk_0F, (u16)i ^ 1) == 0) {
            old = tw->unk_00[wk->unk_0F];
            v = old - 1;
            if (v < 0) {
                v = max - 1;
            }
            if (old != v) {
                tw->unk_00[wk->unk_0F] = v;
                pause_se(0x91, 0);
            }
        }
    }
    for (j = 0; j < 9; j++) {
        if (j != wk->unk_0F) {
            if (tr_item_ck(tw, j, tw->unk_00[j], (u16)i ^ 1) != 0) {
                tw->unk_00[j] = ((s8 *)train_def_tbl)[j];
            }
        }
    }
}

static asm void CS_PauseMove072(void) {
    addiu sp, sp, -0x10
    sq ra, 0x0(sp)
    jal CS_PauseMove070
    paddub t5, a0, zero
    sb zero, 0xC(t5)
    sb zero, 0xD(t5)
    sb zero, 0x18(t5)
    lq ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}

void CS_PauseDraw07(void) {
    extern s8 p07_psy[];
    extern s8 p07_top[];
    extern s32 p07_str[];
    extern char anon_987[];
    s32 i;
    s32 y;
    s32 len;
    s32 s;
    s32 t;
    s32 pl;
    CS_PAUSE_WORK *pw = &CS_Pause_Work;
    s8 *w = (s8 *)&CS_Train_Work;

    pl = (CS_Pause_Work.unk_00 & 1) ? 0 : 1;
    draw_mado(0x20, 0x6E, 0x240, 0x20);
    t = pause_str[6];
    pause_pr((u32)(0x280 - strlen(t) * 14) >> 1, 0x76, 0x10, (const char *)t);
    draw_mado(0x20, 0x9E, 0x240, 0xD4);
    y = p07_psy[pw->unk_0F] * 20 + 0xA6;
    draw_cursor(pw, 0x20, 0x240, y, 0);
    pause_pr(0x2E, y, 8, anon_987);
    for (i = 0; i < 9; i++) {
        t = p07_str[i];
        y = p07_psy[i] * 20 + 0xA6;
        pause_pr(0x3C, y, 0x10, (const char *)t);
        if (p07_top[i] >= 0) {
            t = p07_str[p07_top[i] + w[i]];
            if (tr_item_ck(w, i, w[i], pl ^ 1) == 0) {
                s = 0x10;
            } else {
                s = 0x13;
            }
            len = strlen(t);
            pause_pr(0x244 - ((len * 8 - len) * 2), y, s, (const char *)t);
        }
    }
}

static M2C_UNK CS_PauseMove080(CS_PAUSE_WORK *wk);
M2C_UNK CS_PauseMove081();
static asm void CS_PauseMove082(void);
void CS_PauseDraw08(void);
static void CS_PauseMove08(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    switch (temp_v1) {
    case 0:
    default:
        CS_PauseMove080(arg0);
        break;
    case 1:
        CS_PauseMove081();
        break;
    case 2:
        CS_PauseMove082();
        break;
    }
    SysTransSet((s32 *)CS_PauseDraw08);
}

static M2C_UNK CS_PauseMove080(CS_PAUSE_WORK *wk) {
    s32 i;
    CS_TRAIN_WORK *tw = &CS_Train_Work;
    s32 j;

    wk->unk_0D++;
    i = (wk->unk_00 & 1) ? 0 : 1;
    for (j = 0; j < 6; j++) {
        if (tr_item_ck(tw, j, tw->unk_08[j], i) != 0) {
            tw->unk_08[j] = ((s8 *)train_def_tbl)[8 + j];
        }
    }
}

static void player_set_def();
static void player_set_def();
extern s8 p08_max[6];
M2C_UNK CS_PauseMove081(wk)
CS_PAUSE_WORK *wk;
{
    s8 max;
    u16 i;
    CS_TRAIN_WORK *tw = &CS_Train_Work;
    u16 pad;
    s8 old;
    s8 v;
    s16 cnt;
    s32 j;

    cnt = wk->unk_20[0] + 1;
    wk->unk_20[0] = cnt;
    if (cnt > 15) {
        wk->unk_20[0] = 0;
    }
    i = (wk->unk_00 & 1) ? 0 : 1;
    pad = Psw[2 + i * 10] | Psw[8 + i * 10];
    max = p08_max[wk->unk_0F];
    if (joy_ok_ck_each((s8) i) != 0) {
        switch (wk->unk_0F) {
        case 5:
            wk->unk_0D++;
            break;
        case 4:
            player_set_def();
            break;
        default:
            return;
        }
        pause_se(0x92, 0);
    } else if (joy_cancel_ck_each((s8) i) != 0) {
        wk->unk_0D++;
        pause_se(0x93, 0);
    } else if (pad & 2) {
        if (++wk->unk_0F > 5) {
            wk->unk_0F = 0;
        }
        wk->unk_20[0] = 0;
        pause_se(0x90, 0);
    } else if (pad & 1) {
        if (--wk->unk_0F < 0) {
            wk->unk_0F = 5;
        }
        wk->unk_20[0] = 0;
        pause_se(0x90, 0);
    } else if (pad & 8) {
        if (tr_item_ck2(wk->unk_0F, (u16)i) == 0) {
            old = tw->unk_08[wk->unk_0F];
            v = old + 1;
            if (max - 1 < v) {
                v = 0;
            }
            if (old != v) {
                tw->unk_08[wk->unk_0F] = v;
                pause_se(0x91, 0);
            }
        }
    } else if (pad & 4) {
        if (tr_item_ck2(wk->unk_0F, (u16)i) == 0) {
            old = tw->unk_08[wk->unk_0F];
            v = old - 1;
            if (v < 0) {
                v = max - 1;
            }
            if (old != v) {
                tw->unk_08[wk->unk_0F] = v;
                pause_se(0x91, 0);
            }
        }
    }
    for (j = 0; j < 6; j++) {
        if (j != wk->unk_0F) {
            if (tr_item_ck(tw, j, tw->unk_08[j], (u16)i) != 0) {
                tw->unk_08[j] = ((s8 *)train_def_tbl)[8 + j];
            }
        }
    }
}

static asm void CS_PauseMove082(void) {
    addiu sp, sp, -0x10
    sq ra, 0x0(sp)
    jal CS_PauseMove080
    paddub t5, a0, zero
    sb zero, 0xC(t5)
    sb zero, 0xD(t5)
    sb zero, 0x18(t5)
    lq ra, 0x0(sp)
    jr ra
    addiu sp, sp, 0x10
}

void CS_PauseDraw08(void) {
    extern s8 p08_psy[6];
    extern s8 p08_top[6];
    extern s32 p08_str[];
    extern char anon_987[];
    s32 i;
    s32 y;
    s32 len;
    s32 s;
    s32 t;
    s32 pl;
    CS_PAUSE_WORK *pw = &CS_Pause_Work;
    s8 *w = (s8 *)&CS_Train_Work;

    pl = (CS_Pause_Work.unk_00 & 1) ? 0 : 1;
    draw_mado(0x20, 0x8C, 0x240, 0x20);
    t = pause_str[7];
    pause_pr((u32)(0x280 - strlen(t) * 14) >> 1, 0x94, 0x10, (const char *)t);
    draw_mado(0x20, 0xBC, 0x240, 0x98);
    y = p08_psy[pw->unk_0F] * 20 + 0xC4;
    draw_cursor(pw, 0x20, 0x240, y, 0);
    pause_pr(0x2E, y, 8, anon_987);
    for (i = 0; i < 6; i++) {
        t = p08_str[i];
        y = p08_psy[i] * 20 + 0xC4;
        pause_pr(0x3C, y, 0x10, (const char *)t);
        if (p08_top[i] >= 0) {
            t = p08_str[p08_top[i] + w[8 + i]];
            if (tr_item_ck(w, i, w[8 + i], pl) == 0) {
                s = 0x10;
            } else {
                s = 0x13;
            }
            len = strlen(t);
            pause_pr(0x244 - ((len * 8 - len) * 2), y, s, (const char *)t);
        }
    }
}

static void CS_PauseMove091(CS_PAUSE_WORK *wk);
static void CS_PauseDraw09(void);
static void CS_PauseMove090();
static void CS_PauseMove092();
static void CS_PauseMove09(void *arg0) {
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    switch (temp_v1) {
    case 0:
    default:
        CS_PauseMove090();
        break;
    case 1:
        CS_PauseMove091(arg0);
        break;
    case 2:
        CS_PauseMove092();
        break;
    }
    SysTransSet((void *)CS_PauseDraw09);
}

static void CS_PauseMove090();
static void CS_PauseMove090(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
}

static void train_opt_def();
static void train_opt_def();
extern s8 p09_max[7];
static void CS_PauseMove091(CS_PAUSE_WORK *wk) {
    s8 max;
    u16 i;
    CS_TRAIN_WORK *tw = &CS_Train_Work;
    u16 pad;
    s8 old;
    s8 v;
    s16 cnt;

    cnt = wk->unk_20[0] + 1;
    wk->unk_20[0] = cnt;
    if (cnt > 15) {
        wk->unk_20[0] = 0;
    }
    i = (wk->unk_00 & 1) ? 0 : 1;
    pad = Psw[2 + i * 10] | Psw[8 + i * 10];
    max = p09_max[wk->unk_0F];
    if (joy_ok_ck_each((s8) i) != 0) {
        switch (wk->unk_0F) {
        case 6:
            wk->unk_0D++;
            break;
        case 5:
            train_opt_def();
            break;
        default:
            return;
        }
        pause_se(0x92, 0);
    } else if (joy_cancel_ck_each((s8) i) != 0) {
        wk->unk_0D++;
        pause_se(0x93, 0);
    } else if (pad & 2) {
        if (++wk->unk_0F > 6) {
            wk->unk_0F = 0;
        }
        wk->unk_20[0] = 0;
        pause_se(0x90, 0);
    } else if (pad & 1) {
        if (--wk->unk_0F < 0) {
            wk->unk_0F = 6;
        }
        wk->unk_20[0] = 0;
        pause_se(0x90, 0);
    } else if (pad & 8) {
        old = tw->unk_10[wk->unk_0F];
        v = old + 1;
        if (max - 1 < v) {
            v = 0;
        }
        if (old != v) {
            tw->unk_10[wk->unk_0F] = v;
            pause_se(0x91, 0);
        }
    } else if (pad & 4) {
        old = tw->unk_10[wk->unk_0F];
        v = old - 1;
        if (v < 0) {
            v = max - 1;
        }
        if (old != v) {
            tw->unk_10[wk->unk_0F] = v;
            pause_se(0x91, 0);
        }
    }
}

static void CS_PauseMove092();
static void CS_PauseMove092(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
}

extern s8 p09_psy[7];
extern s8 p09_top[7];
extern s32 p09_str[];
extern char anon_987[];
static void CS_PauseDraw09(void);
static void CS_PauseDraw09(void) {
    s32 i;
    s32 y;
    s32 len;
    s32 s;
    s32 t;
    s8 *w = (s8 *)&CS_Train_Work;

    draw_mado(0x60, 0x82, 0x1C0, 0x20);
    t = pause_str[8];
    pause_pr((u32)(0x280 - strlen(t) * 14) >> 1, 0x8A, 0x10, (const char *)t);
    draw_mado(0x60, 0xB2, 0x1C0, 0xAC);
    y = p09_psy[CS_Pause_Work.unk_0F] * 20 + 0xBA;
    draw_cursor(&CS_Pause_Work, 0x60, 0x1C0, y, 0);
    pause_pr(0x6E, y, 8, anon_987);
    for (i = 0; i < 7; i++) {
        t = p09_str[i];
        y = p09_psy[i] * 20 + 0xBA;
        pause_pr(0x7C, y, 0x10, (const char *)t);
        if (p09_top[i] >= 0) {
            s = p09_str[p09_top[i] + w[0x10 + i]];
            len = strlen(s);
            pause_pr(0x204 - ((len * 8 - len) * 2), y, 0x10, (const char *)s);
        }
    }
}

static void CS_PauseMove100();
static void CS_PauseMove101();
static void CS_PauseMove102();
static void CS_PauseMove10(void *arg0) {
    s8 temp_v1;

    switch (M2C_FIELD(arg0, s8 *, 0xD)) {
    default: CS_PauseMove100(); break;
    case 1: CS_PauseMove101(); return;
    case 2: CS_PauseMove102(); return;
    }
    SysTransSet((s32 *) CS_PauseDraw00);
}

static void CS_PauseMove100(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    M2C_FIELD(arg0, s16 *, 0x20) = 0;
    M2C_FIELD(arg0, s16 *, 0x22) = 0x5A;
    screen_fade_set(0xFF000000, 0x3C, 1);
    Sys->unk_134[1] = 1;
}

static void CS_PauseMove101(void *arg0) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s16 *, 0x22) - 1;
    M2C_FIELD(arg0, s16 *, 0x22) = temp_v1;
    if ((s16) temp_v1 == 0) {
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    }
}

M2C_UNK ToFileSelect();
M2C_UNK sdAllSoundOffN();
M2C_UNK sdStreamStopN();
static void CS_PauseMove102(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    sdAllSoundOffN();
    sdStreamStopN();
    ToFileSelect();
}

static void CS_PauseMove110();
static void CS_PauseMove111();
static void CS_PauseMove112();
static void CS_PauseMove11(void *arg0) {
    s8 temp_v1;

    switch (M2C_FIELD(arg0, s8 *, 0xD)) {
    default: CS_PauseMove110(); break;
    case 1: CS_PauseMove111(); return;
    case 2: CS_PauseMove112(); return;
    }
    SysTransSet((s32 *) CS_PauseDraw00);
}

static void CS_PauseMove110(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    M2C_FIELD(arg0, s16 *, 0x20) = 0;
    M2C_FIELD(arg0, s16 *, 0x22) = 0x78;
    screen_fade_set(0, 0x3C, 6);
    Sys->unk_134[1] = 1;
}

static void CS_PauseMove111(void *arg0) {
    s16 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s16 *, 0x22) - 1;
    M2C_FIELD(arg0, s16 *, 0x22) = temp_v1;
    if ((s16) temp_v1 == 0) {
        M2C_FIELD(arg0, s8 *, 0xD) = (s8) (M2C_FIELD(arg0, s8 *, 0xD) + 1);
    }
}

M2C_UNK ToReplayResult();
static void CS_PauseMove112(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    sdAllSoundOffN();
    sdStreamStopN();
    ToReplayResult();
}

static void CS_PauseMove12(void *arg0) {
    s16 temp_v1_2;
    s8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s8 *, 0xD);
    if (temp_v1 == 0) {
        ((struct { s8 p[0xd]; s8 v; } *)arg0)->v = (s8) (temp_v1 + 1);
        ((struct { s8 p[0x20]; s16 v; } *)arg0)->v = 0x1E;
        return;
    }
    temp_v1_2 = M2C_FIELD(arg0, s16 *, 0x20) - 1;
    M2C_FIELD(arg0, s16 *, 0x20) = temp_v1_2;
    if ((s16) temp_v1_2 <= 0) {
        ((struct { s8 p[0x3]; s8 v; } *)arg0)->v = 1;
        ((struct { s8 p[0xc]; s8 v; } *)arg0)->v = 0;
        ((struct { s8 p[0xd]; s8 v; } *)arg0)->v = 1;
        ((struct { s8 p[0x18]; s8 v; } *)arg0)->v = 0;
    }
}

extern CS_OPTION_WORK CS_Option_Work;
void CS_TrainInit();
void CS_TrainInit(void) {
    memset((s32) &CS_Train_Work, 0, 0x40);
    train_def_tbl[0x14] = (s8) CS_Option_Work.unk_00[0x3];
    dummy_set_def();
    player_set_def();
    train_opt_def();
}

static void dummy_set_def(void) {
    memcpy((void *)&CS_Train_Work, (void *)train_def_tbl, 8);
}

static void player_set_def(void) {
    memcpy((s32 *) CS_Train_Work.unk_08, (s32 *) (train_def_tbl + 8), 8);
}

static void train_opt_def(void) {
    memcpy((s32 *) CS_Train_Work.unk_10, (s32 *) (train_def_tbl + 0x10), 8);
}

extern s8 pause_pan[3];
static s32 pause_se(s32 arg0, s32 arg1) {
    s32 var_a0;

    var_a0 = arg0;
    if (arg1 == 2) {
        var_a0 += 5;
    }
    return CpSnd_cm_sd_Req(var_a0 & 0xFF, (s32) pause_pan[arg1]);
}

s32 vsprintf(char *, const char *, void *);
M2C_UNK FontPut(f32, void *);
extern struct { s16 x; s16 y; s32 col; char str[0x38]; } print;
static void pause_pr(s32 x, s32 y, s32 col, const char *fmt, ...) {
    char *ap;
    char *s;

    print.x = x;
    print.y = y;
    print.col = col;
    ap = (char *)__builtin_next_arg(fmt) - ((__builtin_args_info(2) >= 8) ? 0 : ((8 - __builtin_args_info(2)) << 3));
    s = print.str;
    s += vsprintf(print.str, fmt, ap);
    *s = 0;
    FontPut(0.9f, &print);
}
