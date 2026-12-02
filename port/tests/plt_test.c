/* Session 66p: real plt_move / plt_chg_check / plt_chg / plt_reset / nml_col_set from src/set_29A050.c
   on the ELF's status_col_tbl (0x394370, read by slice_dm.c). fade_col_set and calc_col_00 are weak
   host bodies (game/plt_holes.c); calc_col_01..03 and set_col_00..06 are doubles installed here.
   Expected values follow the asm: plt_move 0x29A0D0, plt_chg_check 0x29A1A0, plt_chg 0x29A390,
   nml_col_set (ColorRam + idx*0x30: +8 = 1, u16 +0x10 = 0, [1..15] = src | 0x8000), fade_col_set 0x29A900. */
#include "common.h"
#include "plw.h"
#include "m2c.h"
#include <stdio.h>
#include <string.h>

typedef struct { u16 col; s8 set_type; s8 calc_type; } PT_STATUS_COL;
extern PT_STATUS_COL status_col_tbl[14];
extern s32 palette_timer;
extern s8 plt_ctr_work[8];
extern u8 ColorRam[];
extern PLW player_work[2];
extern SYS *Sys;
void plt_move(void);
u16 calc_col_00(PLW *wk, s32 st);

static int calc_calls, set_calls, last_set_type;
static u16 calc_dbl(PLW *wk, s32 st) { calc_calls++; return (u16)(0x1100 + st); }
static u16 set_dbl(int t, u16 c, u16 arg) { set_calls++; last_set_type = t; return (u16)((c ^ arg) + t); }
#define SETD(n) static u16 set_dbl##n(u16 c, u16 a) { return set_dbl(n, c, a); }
SETD(0) SETD(1) SETD(2) SETD(3) SETD(4) SETD(5) SETD(6)
u16 (*calc_col_tbl[4])(PLW *, s32) = { calc_col_00, calc_dbl, calc_dbl, calc_dbl };
u16 (*set_col_tbl[7])(u16, u16) = { set_dbl0, set_dbl1, set_dbl2, set_dbl3, set_dbl4, set_dbl5, set_dbl6 };

static CHAR_DATA cd[2];
static u8 pal[2][8 * 0xC0 + 0x40];

static void fixture(void) {
    int i, j;
    memset(player_work, 0, sizeof(PLW) * 2);
    memset(ColorRam, 0, 0x300);
    memset(plt_ctr_work, 0, 8);
    palette_timer = 100;
    calc_calls = set_calls = 0;
    for (i = 0; i < 2; i++) {
        PLW *wk = &player_work[i];
        for (j = 0; j < (int)sizeof(pal[i]); j += 2) *(u16 *)&pal[i][j] = (u16)(0x0100 * (i + 1) + j);
        cd[i].unk_00[2] = pal[i];
        wk->cd = &cd[i];
        wk->slot = i;
        wk->opp = &player_work[i ^ 1];
        wk->disp_prio = 2 + i * 4;
        wk->char_id = 1;
    }
}

static u16 cr(int idx, int i) { return *(u16 *)(ColorRam + idx * 0x30 + 0x10 + i * 2); }

void port_test_plt(int *checks, int *fails) {
    int c0 = *checks, f0 = *fails, i, ok;
    PLW *a = &player_work[0], *b = &player_work[1];
#define CHECK(c, ...) do { (*checks)++; if (!(c)) { (*fails)++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

    /* Gate: unk_002 == 0 -> only timer and ctr[+1] = ctr[0]. */
    fixture(); plt_ctr_work[0] = 3; plt_ctr_work[4] = 9; plt_move();
    CHECK(palette_timer == 101 && plt_ctr_work[1] == 3 && plt_ctr_work[5] == 9, "plt_move gate: timer/ctr copy");
    for (ok = 1, i = 0; i < 0x300; i++) ok &= ColorRam[i] == 0;
    CHECK(ok && set_calls == 0, "plt_move gate: no palette write");

    /* Opponent +0x1A4 non-zero blocks too. */
    fixture(); a->unk_002 = 1; b->unk_1A3[1] = 1; M2C_FIELD(a, u8 *, 0x18A) = 5; plt_move();
    CHECK(plt_ctr_work[3] == 0 && ColorRam[2 * 0x30 + 8] == 0, "plt_move: opp +0x1A4 gate");

    /* st 0 after a colour: plt_reset -> nml_col_set from cd pal 0. */
    fixture(); a->unk_002 = 1; plt_ctr_work[0] = 5; plt_move();
    CHECK(plt_ctr_work[1] == 5 && plt_ctr_work[0] == 0 && ColorRam[2 * 0x30 + 8] == 1 && cr(2, 0) == 0, "reset: header");
    for (ok = 1, i = 1; i < 16; i++) ok &= cr(2, i) == (u16)(*(u16 *)&pal[0][i * 2] | 0x8000);
    CHECK(ok, "reset: 15 entries = cd pal | 0x8000");
    /* st 0 with no change: nothing written. */
    fixture(); a->unk_002 = 1; plt_move();
    CHECK(ColorRam[2 * 0x30 + 8] == 0, "reset: unchanged ctr skips nml_col_set");

    /* Each status from 0x18A 1..5 / 6 -> col, through plt_chg on the ELF table. */
    {
        static const struct { int st18a, col; } t[] = { {1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 0xB}, {6, 0xC} };
        int k;
        for (k = 0; k < 6; k++) {
            PT_STATUS_COL e;
            u16 arg;
            fixture(); b->unk_002 = 1; b->unk_025 = 3; M2C_FIELD(b, u8 *, 0x18A) = t[k].st18a;
            calc_calls = set_calls = 0; last_set_type = -1;
            plt_move();
            e = status_col_tbl[t[k].col];
            arg = e.calc_type == 0 ? e.col : (u16)(0x1100 + t[k].col);
            CHECK(plt_ctr_work[7] == t[k].col && plt_ctr_work[4] == t[k].col, "chg_check 0x18A=%d -> col %d (got %d)", t[k].st18a, t[k].col, plt_ctr_work[7]);
            CHECK(calc_calls == (e.calc_type != 0) && set_calls == 15 && last_set_type == e.set_type, "chg %d: calc/set table dispatch", t[k].col);
            for (ok = ColorRam[6 * 0x30 + 8] == 1 && cr(6, 0) == 0, i = 1; i < 16; i++)
                ok &= cr(6, i) == (u16)(((*(u16 *)&pal[1][3 * 0xC0 + i * 2] ^ arg) + e.set_type) | 0x8000);
            CHECK(ok, "chg %d: ColorRam[6] = set_col(pal3, %04X) | 0x8000", t[k].col, arg);
            CHECK(ColorRam[7 * 0x30 + 8] == 0 && ColorRam[2 * 0x30 + 8] == 0, "chg %d: single palette only", t[k].col);
        }
    }

    /* counter_hit == 1 -> col 5, timer 4; next frames return the held col while counting down. */
    fixture(); a->unk_002 = 1; a->counter_hit = 1; plt_move();
    CHECK(plt_ctr_work[0] == 5 && plt_ctr_work[2] == 4 && plt_ctr_work[3] == 5, "15F: col 5 tm 4");
    a->counter_hit = 0; plt_move();
    CHECK(plt_ctr_work[2] == 3 && plt_ctr_work[0] == 5 && plt_ctr_work[3] == 0 && palette_timer == 102, "15F: countdown holds col");

    /* 0x1D8 == 1 -> col 6 tm 6; Sys+0x30 == 0x40 clears it. */
    fixture(); a->unk_002 = 1; M2C_FIELD(a, s8 *, 0x1D8) = 1; M2C_FIELD(Sys, s8 *, 0x30) = 0x40; plt_move();
    CHECK(plt_ctr_work[0] == 6 && plt_ctr_work[2] == 6 && M2C_FIELD(a, s8 *, 0x1D8) == 0, "1D8: col 6, cleared at Sys+0x30 0x40");
    M2C_FIELD(Sys, s8 *, 0x30) = 0;

    /* Dual-palette ids (0x2A ...) and pal > 7 sources. */
    fixture(); a->unk_002 = 1; a->char_id = 0x2A; a->unk_025 = 8; M2C_FIELD(a, u8 *, 0x18A) = 2;
    for (i = 0; i < 32; i++) ((u8 *)Sys)[0x184 + i] = (u8)(0x40 + i);
    set_calls = 0; plt_move();
    {
        PT_STATUS_COL e = status_col_tbl[2];
        u16 arg = e.calc_type == 0 ? e.col : 0x1102;
        for (ok = 1, i = 1; i < 16; i++) {
            ok &= cr(2, i) == (u16)(((*(u16 *)((u8 *)Sys + 0x184 + i * 2) ^ arg) + e.set_type) | 0x8000);
            ok &= cr(3, i) == (u16)(((*(u16 *)&pal[0][0x20 + i * 2] ^ arg) + e.set_type) | 0x8000);
        }
        CHECK(ok && set_calls == 30, "dual id 0x2A, pal 8: Sys+0x184 then cd+0x20 at prio+1");
    }
    printf("plt_test: %d/%d\n", (*checks - c0) - (*fails - f0), *checks - c0);
#undef CHECK
}
