/* Orchestration only: all eleven direct non-Work callees are test doubles,
   including the two with matched C bodies. No real game-frame claim. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "plw.h"
#include "m2c.h"

void game_move_sub(void);
void game_move_sub_serifu_real(void), SerifuMove(void);
void port_work_reset(void);
void *Pull_work(s32, s32, s32);
extern s16 port_work_chain_ctr[];
extern PLW *port_work_chain_top[];

enum { PLAYER=10, OSHI, CHECK, PLT, SCROLL, CAMERA, FOG, STAGE, HIT, TIMER, SERIFU, SUB0, SUB1 };
static int events[64], n, bad, camera_arg, hit_arg, countdown_seen, check_pt, scroll_pt;
extern s32 palette_timer;
/* -1 means preserve; mutation sites use native struct members. */
static int player_sys, middle_sys, fog_p0, fog_p1, stage_gate, hit_gate, work_gate;
static void log_event(int e) {
    if (n >= 64) abort();
    events[n++] = e;
}
static void set_gates(int gate) {
    Sys->unk_03B[0xE9] = gate;
    player_work[0].unk_1A3[1] = gate;
    player_work[1].unk_1A3[1] = gate;
}
void contract_player_move(void) {
    log_event(PLAYER);
    if ((u8)Sys->unk_03B[0xE9] != countdown_seen) bad = 1;
    if (player_sys >= 0) Sys->unk_03B[0xE9] = player_sys;
}
void contract_oshi_move(void) { log_event(OSHI); if (middle_sys >= 0) Sys->unk_03B[0xE9] = middle_sys; }
void contract_check(void) { log_event(CHECK); check_pt = palette_timer; }
void contract_plt_move(void) { log_event(PLT); }
void contract_ScrollMainMove(void) { log_event(SCROLL); scroll_pt = palette_timer; }
/* Session 70p: real ScrollMainMove 0x2C0CD0 tail-calls scr_main_jmp__38[scroll_work[0]](scroll_work);
   0x3957D8 = {scr_init, scr_main, scr_exit}. Host doubles log SCROLL + entry index + argument. */
extern u8 scroll_work[];
static int scr_entry, scr_arg_ok;
static void scr_double(int i, void *arg) { log_event(SCROLL); scroll_pt = palette_timer; scr_entry = i; scr_arg_ok = arg == scroll_work; }
static void scr_init_double(void *a) { scr_double(0, a); }
static void scr_main_double(void *a) { scr_double(1, a); }
static void scr_exit_double(void *a) { scr_double(2, a); }
void (*scr_main_jmp__38[3])(void *) = { scr_init_double, scr_main_double, scr_exit_double };
/* Session 71p: real check 0x1460A0 (src/dm.c, linked as serifu_check). Its eight direct callees are
   doubles logging into clog (kept apart from events so scheduler traces are unchanged). */
enum { C_DIST0=100, C_DIST1, C_PSHL, C_PCHK, C_PSPL, C_NA, C_VO, C_OSHI01, C_OSHI10 };
static int clog[32], cn, na_ret, vo_no, vo_kind, clog_bad;
static void clog_event(int e) { if (cn >= 32) abort(); clog[cn++] = e; }
void contract_dist_init(PLW *wk) { if (check_pt == -1) check_pt = palette_timer; clog_event(wk == &player_work[0] ? C_DIST0 : wk == &player_work[1] ? C_DIST1 : -1); }
void contract_pshl_pshl_check(void) { clog_event(C_PSHL); }
void contract_player_check(void) { clog_event(C_PCHK); }
void contract_pshl_pl_check(void) { clog_event(C_PSPL); }
s8 contract_na_check(void) { clog_event(C_NA); return na_ret; }
void contract_CpSnd_na_vo_Req(s32 no, s32 kind) { clog_event(C_VO); vo_no = no; vo_kind = kind; }
/* Session 71p: real oshi_move 0x14C8D0 picks oshi_check's (pusher, pushed) order; logged as 01 / 10. */
void contract_oshi_check(PLW *a, PLW *b) {
    clog_event(a == &player_work[0] && b == &player_work[1] ? C_OSHI01 : a == &player_work[1] && b == &player_work[0] ? C_OSHI10 : -1);
}
extern s8 auto_grd_timer[2];
void serifu_check(void), serifu_oshi_move(void);
void contract_camera_move(s32 mode) { log_event(CAMERA); camera_arg = mode; }
void contract_fog_move(void) {
    log_event(FOG);
    if (fog_p0 >= 0) player_work[0].unk_1A3[1] = fog_p0;
    if (fog_p1 >= 0) player_work[1].unk_1A3[1] = fog_p1;
}
void contract_stage_set_move(void) { log_event(STAGE); if (stage_gate >= 0) set_gates(stage_gate); }
void contract_Hitck_move(s32 chain) { log_event(HIT); hit_arg = chain; if (hit_gate >= 0) set_gates(hit_gate); }
void contract_suv_disp_timer(void) { log_event(TIMER); }
void contract_SerifuMove(void) { log_event(SERIFU); }
static void work_callback(PLW *w) {
    log_event((u8)w->chain_id);
    if (work_gate >= 0) set_gates(work_gate);
}

static void verify(int ok, const char *name, int scenario, int *checks, int *fails) {
    ++*checks;
    if (!ok) { ++*fails; fprintf(stderr, "scheduler contract case %d: %s\n", scenario, name); }
}

void port_test_scheduler_contract(int *checks, int *fails) {
    /* Enumerate byte values, both player gates and countdown phase classes.
       Expected traces are independent literal contracts, not generated branches. */
    static const int normal[] = {PLAYER,OSHI,CHECK,PLT,SCROLL,CAMERA,FOG,STAGE,HIT,1,4,7,0,3,2,5,6,TIMER,SERIFU};
    static const int players[] = {PLAYER,OSHI,CHECK,PLT,SCROLL,CAMERA,FOG,0,3,2,5,6,TIMER,SERIFU};
    static const int sys[] = {PLAYER,2,5,6,TIMER,SERIFU};
    static const int values[] = {0,1,128,255};
    SYS fixture, *saved_sys = Sys;
    PLW saved_players[2];
    int c, p, q, mutation, scenario = 0, before = *checks;
    memcpy(saved_players, player_work, sizeof(saved_players));
    Sys = &fixture;
    for (c=0;c<3;++c) for(p=0;p<4;++p) for(q=0;q<4;++q) for(mutation=0;mutation<13;++mutation) {
        int chain, gated, pgated, expected_n, ok;
        const int *expected;
        memset(&fixture, 0, sizeof(fixture));
        memset(player_work, 0, sizeof(saved_players));
        player_work[0].opp = &player_work[1]; player_work[1].opp = &player_work[0];
        /* Disabled / expiry / active countdown, with dirty incoming Sys gate. */
        fixture.unk_03B[0xE9] = -1;
        fixture.unk_125 = c != 0; fixture.unk_126[0] = c;
        fixture.unk_126[1] = 7;
        countdown_seen = c == 2;
        player_work[0].unk_1A3[1] = values[p]; player_work[1].unk_1A3[1] = values[q];
        player_sys = middle_sys = fog_p0 = fog_p1 = stage_gate = hit_gate = work_gate = -1;
        /* Force gates in both directions at each evaluation boundary. */
        if(mutation==1) player_sys=0;
        if(mutation==2) player_sys=128;
        if(mutation==3) fog_p0=fog_p1=0;
        if(mutation==4) fog_p0=128;
        if(mutation==5) fog_p1=255;
        if(mutation==6) stage_gate=255;
        if(mutation==7) stage_gate=255, hit_gate=0;
        if(mutation==8) hit_gate=128;
        if(mutation==9) middle_sys=255;
        if(mutation==10) work_gate=255;
        if(mutation==11) work_gate=0;
        if(mutation==12) stage_gate=0, hit_gate=255;
        gated = player_sys >= 0 ? player_sys != 0 : c == 2;
        pgated = (fog_p0 >= 0 ? fog_p0 : values[p]) || (fog_p1 >= 0 ? fog_p1 : values[q]);
        expected = gated ? sys : pgated ? players : normal;
        expected_n = gated ? sizeof(sys)/sizeof(*sys) : pgated ? sizeof(players)/sizeof(*players) : sizeof(normal)/sizeof(*normal);
        port_work_reset();
        for(chain=0;chain<10;++chain) {
            PLW *w = Pull_work(0,chain,1);
            if (!w) abort();
            w->move = work_callback;
        }
        n=bad=0; camera_arg=hit_arg=-1;
        game_move_sub();
        verify(!bad && n==expected_n && !memcmp(events,expected,expected_n*sizeof(int)), "complete interleaving/countdown before player",scenario,checks,fails);
        verify(camera_arg==(gated ? -1 : 1) && hit_arg==(!gated && !pgated ? 0x80 : -1), "camera/Hitck arguments and omissions",scenario,checks,fails);
        ok=1;
        for(chain=0;chain<10;++chain) {
            int i, visits=0, want=0;
            for(i=0;i<n;++i) visits += events[i]==chain;
            for(i=0;i<expected_n;++i) want += expected[i]==chain;
            if(visits!=want || port_work_chain_ctr[chain]!=1 || !port_work_chain_top[chain] || port_work_chain_top[chain]->move!=work_callback) ok=0;
        }
        verify(ok,"exact visits and retained skipped chains (including 8/9)",scenario,checks,fails);
        ++scenario;
    }
    port_work_reset();
    Sys = saved_sys; memcpy(player_work,saved_players,sizeof(saved_players));
    printf("scheduler contract: %d scenarios, %d checks (explicit doubles; orchestration only)\n",scenario,*checks-before);
}

/* Session 61p: SerifuMove (0x3426E0) and screen_fade_ck are the matched src bodies,
   linked natively; storage below is the initialized fixture state they read.
   serifu_move_sub (asm hole, 0x3428D0) remains an explicit logging double. */
s8 CS_Pause_Work[0x40];
s32 ScreenWork[8];
void contract_serifu_move_sub(s32 side) { log_event(side == 0 ? SUB0 : side == 1 ? SUB1 : -1); }
/* Session 66q: plt_move (0x29A0D0) real in the scheduler copy; set_29A050.o + plt_test.c tables.
   0x29A0D0: palette_timer += 1; per player ctr[548*4+1] = ctr[548*4]; colour only when
   wk->disp_on != 0 and (u8)opp+0x1A4 == 0. Player 0 is never gated (opp = P1, +0x1A4 = 0);
   player 1 is gated when P0's +0x1A4 (the scheduler's player gate b) is set. */
typedef struct { u16 col; s8 set_type; s8 calc_type; } PT_STATUS_COL;
extern PT_STATUS_COL status_col_tbl[14];
extern s8 plt_ctr_work[8];
extern u8 ColorRam[];
static CHAR_DATA sched_cd[2];
static u8 sched_pal[2][8 * 0xC0 + 0x40];
static int plt_slot_ok(int prio, int i, int col) {
    PT_STATUS_COL e = status_col_tbl[col];
    u16 arg = e.calc_type == 0 ? e.col : (u16)(0x1100 + col);
    u8 *d = ColorRam + prio * 0x30;
    int k, ok = d[8] == 1 && *(u16 *)(d + 0x10) == 0;
    for (k = 1; k < 16; k++)
        ok = ok && *(u16 *)(d + 0x10 + k * 2) == (u16)(((*(u16 *)&sched_pal[i][k * 2] ^ arg) + e.set_type) | 0x8000);
    return ok;
}
static int plt_slot_clear(int prio) { int k, ok = 1; for (k = 0; k < 0x30; k++) ok = ok && ColorRam[prio * 0x30 + k] == 0; return ok; }

void port_test_serifu_real(int *checks, int *fails) {
    /* Gates (0x3426E0..): Sys+0x30==0x60, CS_Pause_Work[0]==0, ScreenWork[3]==0,
       Sys+0x152!=0, Sys+0x46==5; all true -> serifu_move_sub(0) then (1). */
    static const int mode[] = {0x60, 0x5F, 0x61, -0x20}, zero[] = {0, 1, -1};
    static const int talk[] = {1, 0, -1}, scene[] = {5, 4, 6, -5};
    static const int open_tail[] = {TIMER, SUB0, SUB1}, sys_trace[] = {PLAYER,2,5,6,TIMER};
    SYS fixture, snapshot, *saved_sys = Sys;
    PLW saved_players[2];
    s32 screen_snapshot[8];
    int a, b, c, d, e, scenario = 0, before = *checks;
    memcpy(saved_players, player_work, sizeof(saved_players));
    Sys = &fixture;
    for (a=0;a<4;++a) for(b=0;b<3;++b) for(c=0;c<3;++c) for(d=0;d<3;++d) for(e=0;e<4;++e) {
        int open = a==0 && b==0 && c==0 && talk[d] != 0 && e==0;
        memset(&fixture, 0x5A, sizeof(fixture));
        fixture.unk_030 = mode[a]; fixture.unk_152[0] = talk[d]; fixture.unk_03B[0xB] = scene[e];
        memset(CS_Pause_Work, 0x33, sizeof(CS_Pause_Work)); CS_Pause_Work[0] = zero[b];
        memset(ScreenWork, 0x44, sizeof(ScreenWork)); ScreenWork[3] = zero[c];
        snapshot = fixture; memcpy(screen_snapshot, ScreenWork, sizeof(ScreenWork));
        n = 0;
        SerifuMove();
        verify(open ? n==2 && events[0]==SUB0 && events[1]==SUB1 : n==0, "real SerifuMove gate truth table", scenario, checks, fails);
        verify(!memcmp(&snapshot,&fixture,sizeof(fixture)) && !memcmp(screen_snapshot,ScreenWork,sizeof(ScreenWork)) && CS_Pause_Work[0]==zero[b],
               "real SerifuMove/screen_fade_ck write no fixture state", scenario, checks, fails);
        ++scenario;
    }
    /* Matched scheduler, nine doubles, real fog_move (empty, 0x191130) and SerifuMove: dialogue updates follow
       the timer on Sys-gated and ungated ticks alike, only when all gates are open. */
    for (a=0;a<2;++a) for(c=0;c<3;++c) for(b=0;b<2;++b) {
        int chain, expected_n, ok;
        memset(&fixture, 0, sizeof(fixture));
        memset(player_work, 0, sizeof(saved_players));
        memset(CS_Pause_Work, 0, sizeof(CS_Pause_Work)); memset(ScreenWork, 0, sizeof(ScreenWork));
        player_work[0].opp = &player_work[1]; player_work[1].opp = &player_work[0];
        fixture.unk_03B[0xE9] = -1;
        fixture.unk_125 = c != 0; fixture.unk_126[0] = c; fixture.unk_126[1] = 7;
        countdown_seen = c == 2;
        fixture.unk_030 = 0x60; fixture.unk_152[0] = 1; fixture.unk_03B[0xB] = a ? 5 : 4;
        player_work[0].unk_1A3[1] = b;
        memset(ColorRam, 0, 0x300); memset(plt_ctr_work, 0, 8); palette_timer = 100; check_pt = scroll_pt = -1; scr_entry = -1; scr_arg_ok = 0; cn = 0;
        scroll_work[0] = (u8)(a + b); /* entry 0..2 */
        plt_ctr_work[0] = 9; plt_ctr_work[4] = 7;
        for (chain = 0; chain < 2; ++chain) {
            PLW *w = &player_work[chain];
            int j;
            for (j = 0; j < (int)sizeof(sched_pal[chain]); j += 2) *(u16 *)&sched_pal[chain][j] = (u16)(0x0100 * (chain + 1) + j);
            sched_cd[chain].unk_00[2] = sched_pal[chain];
            w->cd = &sched_cd[chain]; w->slot = chain; w->disp_prio = 2 + chain * 4; w->char_id = 1; w->disp_on = 1;
            M2C_FIELD(w, u8 *, 0x18A) = chain + 1;
        }
        player_sys = middle_sys = fog_p0 = fog_p1 = stage_gate = hit_gate = work_gate = -1;
        port_work_reset();
        for(chain=0;chain<10;++chain) {
            PLW *w = Pull_work(0,chain,1);
            if (!w) abort();
            w->move = work_callback;
        }
        n=bad=0;
        game_move_sub_serifu_real();
        expected_n = a ? 3 : 1;
        ok = !bad && n >= expected_n && !memcmp(events + n - expected_n, open_tail, expected_n*sizeof(int));
        if (c == 2) ok = ok && n == 5 + expected_n - 1 && !memcmp(events, sys_trace, sizeof(sys_trace));
        else ok = ok && n == (b ? 9 : 13) + expected_n - 1; /* no OSHI/CHECK/HIT events: real */
        for (chain = 0; chain < n; ++chain) ok = ok && events[chain] != FOG && events[chain] != PLT && events[chain] != HIT;
        verify(ok && player_work[0].unk_1A3[1] == b && player_work[1].unk_1A3[1] == 0, "scheduler with real fog_move/plt_move/SerifuMove: order, no fog writes", scenario, checks, fails);
        if (c == 2) {
            verify(cn == 0, "Sys-gated tick skips real oshi_move and check", scenario, checks, fails);
            verify(palette_timer == 100 && check_pt == -1 && scroll_pt == -1 && plt_ctr_work[1] == 0 && plt_ctr_work[5] == 0,
                   "Sys-gated tick skips real plt_move", scenario, checks, fails);
            verify(plt_slot_clear(2) && plt_slot_clear(6), "Sys-gated tick: no ColorRam write", scenario, checks, fails);
        } else {
            verify(palette_timer == 101 && (b ? check_pt == -1 : check_pt == 100) && scroll_pt == 101, "real plt_move between check and ScrollMainMove, palette_timer +1", scenario, checks, fails);
            {
                static const int inner[] = {C_DIST0,C_DIST1,C_PSHL,C_DIST0,C_DIST1,C_PCHK,C_DIST0,C_DIST1,C_PSPL};
                verify(clog[0] == C_OSHI01 && (b ? cn == 1 : cn == 10 && !memcmp(clog + 1, inner, sizeof(inner))), "real oshi_move then check: callee order, check gated by (u8)P0 +0x1A4", scenario, checks, fails);
            }
            verify(scr_entry == a + b && scr_arg_ok, "real ScrollMainMove: scr_main_jmp__38[scroll_work[0]](scroll_work)", scenario, checks, fails);
            verify(plt_ctr_work[1] == 9 && plt_ctr_work[5] == 7 && plt_ctr_work[3] == 1 && plt_ctr_work[0] == 1, "P0 ungated: ctr copy, col 1", scenario, checks, fails);
            verify(plt_slot_ok(2, 0, 1), "P0 ungated: ColorRam[2] = set_col(pal0, col 1) | 0x8000", scenario, checks, fails);
            verify(b ? plt_ctr_work[7] == 0 && plt_ctr_work[4] == 7 && plt_slot_clear(6) : plt_ctr_work[7] == 2 && plt_ctr_work[4] == 2 && plt_slot_ok(6, 1, 2),
                   "P1 gated by P0 +0x1A4: no colour; ungated: col 2 in ColorRam[6]", scenario, checks, fails);
        }
        ++scenario;
    }
    /* Real check direct: per-tick clears, auto-guard timers (Sys+0x12E), the (u8) +0x1A4 gate on both
       players, Sys+0x150 countdown, and the 300-tick announcer request (0x120/0x115/0x030/+0x1F7/na_check). */
    {
        static const int g8[] = {0, 1, 128, 255}, ag[] = {0, 1, 2};
        static const int inner[] = {C_DIST0,C_DIST1,C_PSHL,C_DIST0,C_DIST1,C_PCHK,C_DIST0,C_DIST1,C_PSPL};
        int p, q, t, k;
        for (p=0;p<4;++p) for(q=0;q<4;++q) for(t=0;t<3;++t) for(k=0;k<8;++k) {
            int open = g8[p] == 0 && g8[q] == 0, cd = k == 1, vo, i, base, ok, want0;
            memset(&fixture, 0, sizeof(fixture));
            memset(player_work, 0x11, sizeof(saved_players));
            player_work[0].unk_1A3[1] = g8[p]; player_work[1].unk_1A3[1] = g8[q];
            player_work[0].ko_state = player_work[1].ko_state = 0;
            fixture.unk_12E[0] = ag[t]; fixture.unk_12E[1] = 2 - ag[t];
            auto_grd_timer[0] = 5; auto_grd_timer[1] = 5;
            fixture.unk_150 = cd ? 3 : 0;
            M2C_FIELD(&fixture, s32 *, 0x120) = k == 2 ? 299 : 300;
            M2C_FIELD(&fixture, s8 *, 0x115) = k == 3;
            fixture.unk_030 = k == 4 ? 0x40 : 0x60;
            if (k == 5) player_work[1].ko_state = 1;
            na_ret = k == 6 ? 0 : 1;
            cn = 0; vo_no = vo_kind = -1;
            serifu_check();
            vo = !cd && k != 2 && k != 3 && k != 4 && k != 5 && k != 6;
            base = open ? 9 : 0;
            ok = cn >= base && (!open || !memcmp(clog, inner, sizeof(inner)));
            if (!cd && k != 2 && k != 3 && k != 4 && k != 5) ok = ok && cn > base && clog[base] == C_NA;
            ok = ok && (vo ? cn == base + 2 && clog[base + 1] == C_VO && vo_no == 0x8C && vo_kind == 8 : vo_no == -1);
            ok = ok && cn == base + (!cd && k != 2 && k != 3 && k != 4 && k != 5) + vo;
            verify(ok, "real check: dist/pshl/player_check order, na_check + CpSnd_na_vo_Req(0x8C, 8) gates", scenario, checks, fails);
            verify(fixture.unk_150 == (cd ? 2 : k != 2 && k != 3 ? 300 : 0), "real check: Sys+0x150 countdown / 300 reload", scenario, checks, fails);
            /* timer: cleared when 0x12E==0; when open, set to 2 if 0x12E==2, then decremented if nonzero */
            for (i = 0, want0 = 1; i < 2; ++i) {
                int a12e = fixture.unk_12E[i], w = a12e == 0 ? 0 : 5;
                if (open) { if (a12e == 2) w = 2; if (w) w--; }
                want0 = want0 && auto_grd_timer[i] == w;
            }
            verify(want0, "real check: auto_grd_timer clear/set/decrement", scenario, checks, fails);
            verify(player_work[0].hit_atk == 0 && player_work[1].hit_atk == 0 && player_work[0].hit_from == 0 && player_work[1].hit_from == 0
                   && player_work[0].counter_hit == 0 && player_work[1].counter_hit == 0 && player_work[0].unk_17C[6] == 0 && player_work[1].unk_17C[6] == 0
                   && player_work[0].atemi_flag == 0 && player_work[1].atemi_flag == 0, "real check: per-tick PLW clears", scenario, checks, fails);
            ++scenario;
        }
    }
    /* Real oshi_move direct: clears +0x19B both sides; a set (u8) +0x19C wins (P0 first: oshi_check(P1,P0)),
       then clears +0x19C; else P0 then P1 +0x1E0: 1 -> (P1,P0) iff that player's dir==1, other nonzero -> iff dir==0;
       else (P0,P1). Exactly one oshi_check per call. */
    {
        static const int g8[] = {0, 1, 2, 255};
        int a0, a1, e0, e1, d;
        for (a0=0;a0<4;++a0) for(a1=0;a1<4;++a1) for(e0=0;e0<4;++e0) for(e1=0;e1<4;++e1) for(d=0;d<4;++d) {
            int want;
            memset(player_work, 0x22, sizeof(saved_players));
            player_work[0].unk_19B[1] = g8[a0]; player_work[1].unk_19B[1] = g8[a1];
            player_work[0].unk_1DE[2] = g8[e0]; player_work[1].unk_1DE[2] = g8[e1];
            player_work[0].dir = d & 1; player_work[1].dir = d >> 1;
            if (g8[a0]) want = C_OSHI10;
            else if (g8[a1]) want = C_OSHI01;
            else if (g8[e0]) want = (g8[e0] == 1 ? (d & 1) == 1 : (d & 1) == 0) ? C_OSHI10 : C_OSHI01;
            else if (g8[e1]) want = (g8[e1] == 1 ? (d >> 1) == 1 : (d >> 1) == 0) ? C_OSHI10 : C_OSHI01;
            else want = C_OSHI01;
            cn = 0;
            serifu_oshi_move();
            verify(cn == 1 && clog[0] == want, "real oshi_move: oshi_check order from +0x19C / +0x1E0 / dir", scenario, checks, fails);
            verify(player_work[0].unk_19B[0] == 0 && player_work[1].unk_19B[0] == 0
                   && (g8[a0] || g8[a1] ? player_work[0].unk_19B[1] == 0 && player_work[1].unk_19B[1] == 0 : 1)
                   && player_work[0].unk_1DE[2] == (s8)g8[e0] && player_work[1].unk_1DE[2] == (s8)g8[e1],
                   "real oshi_move: +0x19B cleared, +0x19C cleared only when set, +0x1E0 kept", scenario, checks, fails);
            ++scenario;
        }
    }
    port_work_reset();
    Sys = saved_sys; memcpy(player_work,saved_players,sizeof(saved_players));
    printf("serifu real: %d scenarios, %d checks (SerifuMove/screen_fade_ck/ScrollMainMove/check/oshi_move real; serifu_move_sub, scr_*, check/oshi_move callees doubles)\n",scenario,*checks-before);
}
