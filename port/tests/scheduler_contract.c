/* Orchestration only: all eleven direct non-Work callees are test doubles,
   including the two with matched C bodies. No real game-frame claim. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "plw.h"

void game_move_sub(void);
void port_work_reset(void);
void *Pull_work(s32, s32, s32);
extern s16 port_work_chain_ctr[];
extern PLW *port_work_chain_top[];

enum { PLAYER=10, OSHI, CHECK, PLT, SCROLL, CAMERA, FOG, STAGE, HIT, TIMER, SERIFU };
static int events[64], n, bad, camera_arg, hit_arg, countdown_seen;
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
void contract_check(void) { log_event(CHECK); }
void contract_plt_move(void) { log_event(PLT); }
void contract_ScrollMainMove(void) { log_event(SCROLL); }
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
    log_event((u8)w->unk_003);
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
