/* First native game-C slice: src/dm.c compiled for the 64-bit host (shadow plw.h/m2c.h from
   tools/host_headers.py) and stepped on the real atck_level_tbl read from the ELF.
   Covers calc_main -> atck_calc/def_calc/kezuri_calc/total_calc -> calc_die_set.
   Asm holes come from build/slice_dm_holes.c (tools/hole_stubs.py); the data the slice uses is defined here.
   Usage: slice_dm [ELF]  (default ../disc/SLUS_202.46; PORT_ELF overrides) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "common.h"
#include "plw.h"
#include "m2c.h"
#include "port_snd.h"

void calc_main(PLW *atk, PLW *def);
void dm_set_nml(PLW *wk);
void dm_set_h_back(PLW *wk);
s32 grd_enable_ck(PLW *wk, PLW *atk, ATKBOX *ab);
void dm_rate_set(PLW *wk, s32 kind);
void pl_sleep_set(PLW *wk);
void dm_data_set(PLW *atk, PLW *def);
void shock_set(PLW *atk, PLW *def);
void no_guard_set(PLW *atk, PLW *def);
void piyo_calc(PLW *);
void dm_cnt_calc(PLW *, PLW *);
void combo_nando(PLW *);
s32 training_nando_check(void);
s32 nando_check_ck(PLW *);
int port_plw_ps2_off(int host_off);

/* Data owned by asm/.data in the PS2 build. */
SYS sys_work;
SYS *Sys = &sys_work;
PLW player_work[2];
s16 dm_buff;
u8 dm_calc_flag;
s16 vital_buff0[2];
s16 vital_total[2];
u8 atck_level_tbl[0x1000];
u8 dm_bound_tbl[0x122];
s32 dm_vector_tbl[0x910 / 16][4];
s8 auto_grd_timer[2];
u8 hs_timer_tbl[0x8C];
u8 keep_p1[6], keep_p2[6];
s16 grd_at_buff, grd_at_org;
u8 atemi_ok_flag;

/* hole_allowed: one hole name, or a comma-separated list; allowed calls return 0 and are appended
   to hole_log (comma-separated, in call order). */
static const char *hole_allowed;
static int hole_calls;
static char hole_log[512];
static int hole_ok(const char *name) {
    const char *p = hole_allowed;
    size_t n = strlen(name);
    while (p && *p) {
        const char *e = strchr(p, ',');
        size_t len = e ? (size_t)(e - p) : strlen(p);
        if (len == n && !strncmp(p, name, n)) return 1;
        p = e ? e + 1 : NULL;
    }
    return 0;
}
int port_asm_hole(const char *name) {
    if (hole_ok(name)) {
        hole_calls++;
        if (strlen(hole_log) + strlen(name) + 2 < sizeof(hole_log)) {
            if (hole_log[0]) strcat(hole_log, ",");
            strcat(hole_log, name);
        }
        return 0;
    }
    fprintf(stderr, "slice_dm: reached INCLUDE_ASM hole %s\n", name);
    abort();
}

/* Announcer boundary doubles: retain hole logging, expose return and call args. */
static s8 announcer_ready;
static s32 announcer_voice, announcer_priority, sd_last_id;   /* sd_last_id: the last sdRequestN id */
s8 na_check(void) {
    port_asm_hole("na_check");
    return announcer_ready;
}
/* CpSnd_na_vo_Req is matched C (src/pl_2BD270.c): gated by CS_Option_Work[0xC], it calls
   sdRequestN(0x11, voice, priority, 0). The shim's observer logs the request as "sdRequestN". */
static void sd_request_seen(int code, unsigned id, int pan, int prio) {
    sd_last_id = (s32)id;
    if (strlen(hole_log) + 12 < sizeof(hole_log)) { if (hole_log[0]) strcat(hole_log, ","); strcat(hole_log, "sdRequestN"); }
    if (code == 0x11 && prio == 0) { announcer_voice = (s32)id; announcer_priority = pan; }
    else announcer_voice = announcer_priority = -2;
}

/* Rnd (0x19F780) and CpSnd_pl_vo_Req (0x2BD3F0): scripted / recording doubles that keep
   hole logging, so the matched pl_dm1_sd / pl_counter_sd / pl_all_stop bodies run for real. */
static u32 rnd_seq[8]; static int rnd_n, rnd_i;
u32 Rnd(void) { port_asm_hole("Rnd"); return rnd_i < rnd_n ? rnd_seq[rnd_i++] : 0; }
static PLW *pl_voice_wk; static s32 pl_voice[4]; static int pl_voices;
void CpSnd_pl_vo_Req(PLW *wk, s32 no) {
    port_asm_hole("CpSnd_pl_vo_Req"); pl_voice_wk = wk;
    if (pl_voices < 4) pl_voice[pl_voices] = no;
    pl_voices++;
}
extern s8 CS_Option_Work[];
void pl_dm1_sd(PLW *wk); void pl_counter_sd(PLW *wk); void pl_all_stop(PLW *wk);
void CpSnd_na_vo_Req(s32 no, s32 kind);
/* Effect-path callees still in asm (port/game/fx_holes.c calls them): recording doubles that keep hole logging. */
static PLW *ikari_wk; static s32 ikari_a, ikari_b;
/* fx_real: forward to the host bodies in port/game/fx_holes.c (port_<name>) instead of recording. */
static int fx_real;
void port_ef_hit_comn(PLW *wk, s16 x, s16 y, s32 part, s32 no); void port_hit_efct_set(PLW *wk, s16 x, s16 y);
void port_ef_ikari_set(PLW *wk, s32 a, s32 b); s32 hit_combo_check(PLW *wk, s32 kind, s32 i);
extern PLW port_work_pool[]; extern s32 port_work_limit, port_work_used, port_work_live, port_work_log[][3]; extern s16 port_work_chain_ctr[];
extern PLW *port_work_chain_top[], *port_work_chain_end[];
PLW *port_work_prev(PLW *w); PLW *port_work_next(PLW *w); PLW *port_pull_work_at(PLW *at, s32 chain, s32 kind);
void *Pull_work(s32 a0, s32 chain, s32 kind); void Push_work(PLW *w); void Work_move(s32 chain); void Work_chain_init(s32 chain); void port_work_step(void);
void port_game_move_chains(u8 sys_gate, u8 player0_gate, u8 player1_gate);
void port_game_move_countdown(SYS *sys);
void port_test_scheduler_contract(int *checks, int *fails);
void port_test_serifu_real(int *checks, int *fails);
void port_test_plt(int *checks, int *fails);
extern u8 status_col_tbl[];
static PLW *mv_seen[80]; static s32 mv_n;
static void mv_log(PLW *w) { if (mv_n < 80) mv_seen[mv_n++] = w; }
static void mv_free(PLW *w) { mv_log(w); Push_work(w); }
void port_work_reset(void); void set02_mv(PLW *wk); void set02_ef_move(PLW *wk); void ef_ikari_move(PLW *wk);
u8 scroll_work[0xAC]; /* 0x49CFA0: host camera data, set by hand for screen bounds checks. */
f32 particle_data[3][3]; static s32 scr_in = 1;
s32 port_screen_in_ck(PLW *wk);
s32 screen_in_ck(PLW *wk) { (void)wk; return scr_in; }
u8 set02_set_tbl[0xCC]; u16 particle_num[9]; f32 scale_tbl__243[3]; u8 model_tbl__242[3]; u8 set06_mdl_tbl[2]; u8 model_work[0x140];
s16 *mot_dataX_tbl[2], *mot_dataY_tbl[2], *mot_dataA_tbl[2]; s8 set06_scl_cnt[2], set06_alp_cnt[2]; u8 set06_time_tbl[2];
static s16 mot_keys[6][64]; s16 init_time_tbl__62[2]; u16 init_ang_tbl__63[6];
void ef_ikari_set(PLW *wk, s32 a, s32 b) { if (fx_real) { port_ef_ikari_set(wk, a, b); return; } port_asm_hole("ef_ikari_set"); ikari_wk = wk; ikari_a = a; ikari_b = b; }
void super_add(PLW *wk, s32 pts); void damage_point_set(PLW *def); void super_calc(PLW *wk, s32 pts); void sp_gauge_up_sub(PLW *wk);
static s32 efc[8][2]; static int efcs; static s16 efc_x, efc_y; static PLW *efct_wk;
void ef_hit_comn(PLW *wk, s16 x, s16 y, s32 part, s32 no) {
    if (fx_real) { port_ef_hit_comn(wk, x, y, part, no); return; }
    port_asm_hole("ef_hit_comn"); efc_x = x; efc_y = y;
    if (efcs < 8) { efc[efcs][0] = part; efc[efcs][1] = no; } efcs++;
}
void hit_efct_set(PLW *wk, s16 x, s16 y) { if (fx_real) { port_hit_efct_set(wk, x, y); return; } port_asm_hole("hit_efct_set"); efct_wk = wk; }
extern u8 scroll_work[]; extern s8 shake_time_tbl[];
extern void (*const port_hit_sd_tbl[26])(PLW *wk);
void shl_slow_ck(PLW *atk, PLW *def); void sp_point_set(PLW *def); void cam_shake_set(u8 lv);
void pl_hit_tbl_sd(PLW *wk, s32 no); void ef_hit_set(PLW *wk);
u8 damage_level_tbl__198[0x20];          /* 0x395600: ATKBOX +0x0F -> hit-voice class 0..2 */

/* Read `size` bytes at PS2 vaddr from a 32-bit MIPS ELF (PT_LOAD segments). */
static int elf_read(const char *path, u32 vaddr, void *dst, u32 size) {
    FILE *f = fopen(path, "rb");
    unsigned char eh[52], ph[32];
    u32 phoff, i, ok = 0;
    if (!f) return 0;
    if (fread(eh, 1, 52, f) != 52 || memcmp(eh, "\177ELF", 4) || eh[4] != 1) { fclose(f); return 0; }
    phoff = eh[28] | eh[29] << 8 | eh[30] << 16 | (u32)eh[31] << 24;
    for (i = 0; i < (u32)(eh[44] | eh[45] << 8); i++) {
        u32 off, va, fsz;
        fseek(f, phoff + i * 32, SEEK_SET);
        if (fread(ph, 1, 32, f) != 32) break;
        off = ph[4] | ph[5] << 8 | ph[6] << 16 | (u32)ph[7] << 24;
        va = ph[8] | ph[9] << 8 | ph[10] << 16 | (u32)ph[11] << 24;
        fsz = ph[16] | ph[17] << 8 | ph[18] << 16 | (u32)ph[19] << 24;
        if (ph[0] == 1 && vaddr >= va && vaddr + size <= va + fsz) {
            fseek(f, off + (vaddr - va), SEEK_SET);
            ok = fread(dst, 1, size, f) == size;
            break;
        }
    }
    fclose(f);
    return ok;
}

/* The reaction tables no_guard_set and dm_calc_die (matched C) call through: 50 EE code addresses each in the ELF,
   mapped here to the matched host functions (addresses: config/symbol_addrs.txt). */
#define DM_REACTIONS(X) X(147CD0, nml) X(147D80, head0) X(147DC0, head1) X(147E00, head2) X(147E40, body0) X(147E80, body1) \
    X(147EC0, body2) X(147F00, sit0) X(147F10, sit1) X(147F20, sit2) X(147F30, tobi) X(147FA0, down) X(147FC0, vec) \
    X(147FE0, ashi) X(148000, hbokki) X(148010, seiou) X(148020, bbokki) X(148030, kihon) X(148040, poison) X(148070, guru) \
    X(1480B0, dkihon) X(1480D0, fdown) X(1480F0, pdown) X(148110, edown) X(148130, poidown) X(148150, die) X(148170, sleep) \
    X(148190, ne) X(1481B0, kuzure) X(1481D0, ranbu) X(1481E0, land)
#define X(addr, name) void dm_set_##name(PLW *);
DM_REACTIONS(X)
#undef X
void (*dm_set_nml_jmp__536[50])(), (*dm_set_jmp_jmp__537[50])(), (*dm_set_die_jmp__612[50])();
static int load_reactions(const char *elf, u32 vaddr, void (**dst)()) {
#define X(addr, name) { 0x##addr, dm_set_##name },
    static const struct { u32 addr; void (*fn)(PLW *); } fns[] = { DM_REACTIONS(X) };
#undef X
    u32 w[50];
    int i, k, n = sizeof(fns) / sizeof(fns[0]);
    if (!elf_read(elf, vaddr, w, sizeof(w))) return 0;
    for (i = 0; i < 50; i++) {
        for (k = 0; k < n && fns[k].addr != w[i]; k++) {}
        if (k == n) { printf("slice_dm: 0x%X[%d] = 0x%X is no dm_set_* function\n", vaddr, i, w[i]); return 0; }
        dst[i] = fns[k].fn;
    }
    return 1;
}

static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static ATKBOX ab;
/* pl_dm1_sd with ATKBOX +0x0F in a class-0 slot and Rnd() = 0: pl_all_stop's voice 0x36, then
   !(Rnd() & 3) and voice (Rnd() & 1) + 1. */
#define DM1_CLASS0 "CpSnd_pl_vo_Req,Rnd,Rnd,CpSnd_pl_vo_Req"

/* Neutral fight: P1 hits P2 with ATKBOX level lv, column 16 (normal play), no modifiers. */
extern ATKBOX *hit_keeper[2];
static void setup(int lv) {
    PLW *a = &player_work[0], *d = &player_work[1];
    memset(player_work, 0, sizeof(player_work));
    memset(&sys_work, 0, sizeof(sys_work));
    memset(&ab, 0, sizeof(ab));
    vital_total[0] = vital_total[1] = 0;
    dm_calc_flag = 0; dm_buff = 0;
    a->slot = 0; d->slot = 1;
    a->opp = d; d->opp = a;
    a->chain_id = d->chain_id = 0xFF;       /* not a shell (at_shl_ck) */
    a->em_level = d->em_level = 16;
    a->ratio = d->ratio = 1;          /* x1 */
    a->groove = d->groove = -1;         /* no groove modifier */
    a->char_id = d->char_id = 0;          /* Ryu */
    a->vital = a->vital_max = d->vital = d->vital_max = 14400;
    sys_work.unk_03A = 1;                 /* damage setting x1 */
    sys_work.unk_150 = 1;                 /* announcer voice already done */
    ab.level = lv;
    d->hit_atk = &ab;
    M2C_FIELD(d, u8 *, 0x19F) = 150;
    hit_keeper[0] = hit_keeper[1] = &ab;  /* pl_dm1_sd reads hit_keeper[wk +0x548] */
    CS_Option_Work[0xC] = 1;              /* voice option on (CpSnd_*_Req gate) */
    rnd_n = rnd_i = 0; pl_voice_wk = NULL; pl_voices = 0;
}

/* Sequential s16 scaling like the game: dm_buff = dm_buff * n / d (int math, stored s16). */
/* damage_set stores the ATKBOX in hit_keeper[def +0x0AF] (2 pointers, asm .data). */
static int hit_keeper_ok(PLW *d, ATKBOX *b) { return hit_keeper[d->side] == b; }

static s16 sc(s16 v, int n, int d) { return (s16)(v * n / d); }

int main(int argc, char **argv) {
    const char *elf = getenv("PORT_ELF") ? getenv("PORT_ELF") : argc > 1 ? argv[1] : "../disc/SLUS_202.46";
    PLW *a = &player_work[0], *d = &player_work[1];
    int lv, nz = 0;

    port_sd_request_hook = sd_request_seen;

    /* Original piyo_calc byte arithmetic and early exits. */
    for (lv = 0; lv < 256; lv++) {
        int counter;
        for (counter = 0; counter < 2; counter++) {
            setup(20); M2C_FIELD(&ab, u8 *, 0x0C) = lv;
            d->counter_hit = counter;
            M2C_FIELD(d, u8 *, 0x19F) = 255;
            piyo_calc(d);
            CHECK(M2C_FIELD(d, u8 *, 0x19E) == (lv == 255 || (lv == 213 && counter) ? 0 :
                  (u8)((lv ? lv : 20) * (counter ? 120 : 100) / 100)),
                  "dizzy amount %d counter %d", lv, counter);
        }
    }
    for (lv = 0; lv < 8; lv++) {
        setup(20); M2C_FIELD(&ab, u8 *, 0x0C) = 10;
        M2C_FIELD(d, u8 *, 0x19E) = 140;
        M2C_FIELD(d, u8 *, 0x19F) = 149;
        M2C_FIELD(d, s16 *, 0x20A) = 123;
        if (lv == 1) d->vital = -1;
        if (lv == 2) a->oricom_timer = 1;
        if (lv == 3) M2C_FIELD(a, s8 *, 0x1F6) = 1;
        if (lv == 4) M2C_FIELD(a, u8 *, 0x1AE) = 1;
        if (lv == 5) M2C_FIELD(d, s8 *, 0x18C) = 1;
        if (lv == 6) M2C_FIELD(&ab, u8 *, 0x0C) = 255;
        if (lv == 7) M2C_FIELD(d, u8 *, 0x19E) = 250;
        piyo_calc(d);
        CHECK(d->dizzy_flag == (lv == 0), "dizzy gate %d", lv);
        if (!lv) CHECK(M2C_FIELD(d, u8 *, 0x19F) == 150 &&
            !M2C_FIELD(d, u8 *, 0x19E) && !M2C_FIELD(d, s16 *, 0x20A) &&
            M2C_FIELD(d, s8 *, 0x1DE) && M2C_FIELD(d, s8 *, 0x213) &&
            M2C_FIELD(d, s8 *, 0x18C), "dizzy transition");
    }
    for (lv = 0; lv <= 100; lv++) {
        setup(20); d->combo_cnt = lv; vital_total[1] = 99;
        hole_allowed = NULL; hole_log[0] = 0; hole_calls = 0;
        dm_cnt_calc(a, d);
        CHECK(d->combo_cnt == (lv == 100 ? 100 : lv + 1) &&
              hole_calls == 0 && vital_total[1] == (lv ? 99 : 0),
              "combo count %d", lv);
    }
    for (lv = 0; lv < 4; lv++) {
        setup(20); M2C_FIELD(&ab, s8 *, 0x13) = lv;
        piyo_calc(d);
        CHECK(M2C_FIELD(d, u8 *, 0x19E) == (lv < 2 ? 20 : 0),
              "dizzy default mode %d", lv);
    }
    for (lv = 0; lv < 5; lv++) {
        setup(20); d->combo_cnt = 4; sys_work.unk_150 = 0;
        M2C_FIELD(Sys, u32 *, 0x120) = lv ? 301 : 300;
        if (lv == 2) M2C_FIELD(a, u8 *, 0x191) = 5;
        if (lv == 3) sys_work.unk_150 = 1;
        if (lv == 4) d->dm_kind = -1;
        vital_total[1] = 99;
        hole_allowed = "na_check"; hole_calls = 0;
        dm_cnt_calc(a, d);
        CHECK(hole_calls == (lv == 1 || lv == 4 ? 1 : 0) &&
              sys_work.unk_150 == (lv == 1 || lv == 4 ? 300 : lv == 3 ? 1 : 0) &&
              vital_total[1] == (lv == 4 ? 0 : 99), "combo announcement gate %d", lv);
    }
    hole_allowed = NULL;

    /* Record announcement: verify the successful boundary plus suppression gates. */
    for (lv = 0; lv < 6; lv++) {
        setup(20); d->combo_cnt = 4; sys_work.unk_150 = 0;
        M2C_FIELD(Sys, u32 *, 0x120) = 301;
        announcer_ready = lv == 4 ? -1 : lv == 5 ? 0 : 1;
        announcer_voice = announcer_priority = -1;
        if (lv == 1) M2C_FIELD(Sys, s8 *, 0x30) = 64;
        if (lv == 2) a->ko_state = 1;
        if (lv == 3) d->ko_state = 1;
        hole_allowed = "na_check"; hole_log[0] = 0;
        dm_cnt_calc(a, d);
        CHECK(sys_work.unk_150 == 300 &&
              !strcmp(hole_log, lv == 0 ? "na_check,sdRequestN" :
                       lv < 4 ? "" : "na_check"), "combo voice gates %d: %s", lv, hole_log);
        CHECK(announcer_voice == (lv == 0 ? 143 : -1) &&
              announcer_priority == (lv == 0 ? 8 : -1), "combo voice args %d", lv);
    }
    announcer_ready = 0; hole_allowed = NULL;

    /* Eligibility matrix: modes, signed CPU flags, side selector and reset side effects. */
    {
        int mode, state, side, cpu0, cpu1;
        static const int modes[] = {0, 2, 3, 7, -1};
        static const int flags[] = {0, 1, -1};
        for (mode = 0; mode < 5; mode++) for (state = 0; state < 2; state++)
        for (side = 0; side < 3; side++) for (cpu0 = 0; cpu0 < 3; cpu0++)
        for (cpu1 = 0; cpu1 < 3; cpu1++) {
            int m = modes[mode], want, reset;
            setup(20);
            M2C_FIELD(Sys, s8 *, 0x46) = m;
            M2C_FIELD(Sys, s8 *, 0x110) = state;
            M2C_FIELD(Sys, s8 *, 0x2D) = side;
            a->is_cpu = flags[cpu0]; d->is_cpu = flags[cpu1];
            a->em_level = 4; d->em_level = 9;
            reset = m == 2 || m == 7 || (m == 3 && state);
            want = m == 3 ? (state ? flags[side == 1 ? cpu1 : cpu0] : 0) :
                   m == 2 || m == 7 ? !!(cpu0 || cpu1) : !state;
            CHECK(training_nando_check() == want && a->em_level == (reset ? 16 : 4) &&
                  d->em_level == (reset ? 16 : 9), "training gate %d/%d/%d/%d/%d",
                  m, state, side, cpu0, cpu1);
            CHECK(nando_check_ck(d) == (!want || state || cpu1 != 0),
                  "nando gate %d/%d/%d/%d/%d", m, state, side, cpu0, cpu1);
        }
        /* No byte can satisfy both original state comparisons. An unexpected
           nando_calc call traps because no holes are allowed. */
        hole_allowed = NULL;
        for (lv = 0; lv < 256; lv++) {
            setup(20); d->combo_cnt = 2; a->routine_0 = 1; a->routine_2 = lv;
            combo_nando(d);
            CHECK(d->combo_cnt == 2 && !M2C_FIELD(a, u8 *, 0x191),
                  "combo award state %d", lv);
        }
        setup(20); M2C_FIELD(Sys, s8 *, 0x46) = 2;
        a->em_level = 4; d->em_level = 9;
        combo_nando(d);
        CHECK(a->em_level == 16 && d->em_level == 16,
              "combo gate side effects precede count check");
    }

    if (!elf_read(elf, 0x3C88C0, atck_level_tbl, sizeof(atck_level_tbl))) {
    printf("slice_dm: cannot read atck_level_tbl from %s (set PORT_ELF)\n", elf);
        return 2;
    }
    if (!elf_read(elf, 0x3C7E80, dm_bound_tbl, sizeof(dm_bound_tbl)) ||
        !elf_read(elf, 0x3C7FB0, dm_vector_tbl, sizeof(dm_vector_tbl)) ||
        !elf_read(elf, 0x381450, hs_timer_tbl, sizeof(hs_timer_tbl)) ||
        !elf_read(elf, 0x395600, damage_level_tbl__198, sizeof(damage_level_tbl__198)) ||
        !elf_read(elf, 0x3C6910, shake_time_tbl, 6) ||
        !elf_read(elf, 0x3958C0, set02_set_tbl, sizeof(set02_set_tbl)) ||
        !elf_read(elf, 0x395A40, particle_data, sizeof(particle_data)) ||
        !elf_read(elf, 0x395A20, particle_num, sizeof(particle_num)) ||
        !elf_read(elf, 0x395A80, scale_tbl__243, sizeof(scale_tbl__243)) ||
        !elf_read(elf, 0x3F1440, model_tbl__242, sizeof(model_tbl__242)) ||
        !elf_read(elf, 0x3F1550, set06_mdl_tbl, sizeof(set06_mdl_tbl)) ||
        !elf_read(elf, 0x3F1548, set06_scl_cnt, 2) || !elf_read(elf, 0x3F154C, set06_alp_cnt, 2) ||
        !elf_read(elf, 0x3F1554, set06_time_tbl, 2) || !elf_read(elf, 0x3F1558, init_time_tbl__62, 4) ||
        !elf_read(elf, 0x395E30, init_ang_tbl__63, 12) || !load_reactions(elf, 0x3814E0, dm_set_nml_jmp__536) ||
        !load_reactions(elf, 0x3815B0, dm_set_jmp_jmp__537) || !load_reactions(elf, 0x381680, dm_set_die_jmp__612)) {
        printf("slice_dm: cannot read dm_bound_tbl/dm_vector_tbl/hs_timer_tbl from %s\n", elf);
        return 2;
    }

    /* 1. Shadow layout: PS2 offsets used by M2C_FIELD land on the right host fields. */
    CHECK(port_plw_ps2_off(offsetof(PLW, vital)) == 0x144, "vital maps to 0x%X", port_plw_ps2_off(offsetof(PLW, vital)));
    CHECK(port_plw_ps2_off(offsetof(PLW, hit_atk)) == 0x398, "hit_atk maps to 0x%X", port_plw_ps2_off(offsetof(PLW, hit_atk)));
    CHECK(port_plw_ps2_off(offsetof(PLW, slot)) == 0x548, "slot maps to 0x%X", port_plw_ps2_off(offsetof(PLW, slot)));

    /* 2. Neutral damage for every ATKBOX level = table column 16 x 100, deducted from vital. */
    for (lv = 0; lv < 128; lv++) {
        s16 base = (s16)(atck_level_tbl[lv * 32 + 16] * 100);
        s16 want = base && base <= 100 ? 100 : base;
        setup(lv);
        calc_main(a, d);
        CHECK(dm_buff == want && vital_buff0[1] == want && d->vital == 14400 - want && vital_total[1] == want,
              "level %d: dm_buff %d vital %d total %d, want %d", lv, dm_buff, d->vital, vital_total[1], want);
        if (base) nz++;
    }
    CHECK(nz > 10, "only %d nonzero levels in column 16: wrong table?", nz);

    /* 3. Modifiers on one real level (first with base >= 1000). */
    for (lv = 0; lv < 128 && atck_level_tbl[lv * 32 + 16] < 10; lv++) {}
    {
        s16 b = (s16)(atck_level_tbl[lv * 32 + 16] * 100), want;
        printf("modifier level %d base %d\n", lv, b);

        setup(lv); d->counter_hit = 1; calc_main(a, d);                     /* counter hit */
        CHECK(dm_buff == sc(b, 120, 100), "counter: %d", dm_buff);

        setup(lv); a->ratio = 0; calc_main(a, d);                     /* attacker level 0 */
        CHECK(dm_buff == sc(b, 82, 100), "level0: %d", dm_buff);

        setup(lv); a->ratio = 3; d->ratio = 3; calc_main(a, d);     /* level 3 vs level 3 */
        CHECK(dm_buff == sc(sc(b, 130, 100), 80, 100), "level3v3: %d", dm_buff);

        setup(lv); sys_work.unk_03A = 3; calc_main(a, d);               /* damage setting 3 */
        CHECK(dm_buff == sc(b, 140, 100), "sys3: %d", dm_buff);

        setup(lv); d->vital = 2000; calc_main(a, d);                  /* defender guts <= 15% */
        want = sc(b, 75, 100);
        CHECK(dm_buff == want && d->vital == 2000 - want, "guts: %d vital %d", dm_buff, d->vital);

        setup(lv); a->vital = 4000; calc_main(a, d);                  /* attacker <= 30% */
        CHECK(dm_buff == sc(b, 105, 100), "atk guts: %d", dm_buff);

        setup(lv); d->combo_cnt = 8; calc_main(a, d);                     /* combo scaling (hit 8) */
        CHECK(dm_buff == sc(b, 21, 24), "scaling: %d", dm_buff);

        setup(lv); a->oricom_timer = 1; d->combo_cnt = 2; calc_main(a, d);     /* custom combo active */
        CHECK(dm_buff == sc(sc(b, 8, 10), 80, 100), "cc: %d", dm_buff);

        setup(lv); a->groove = 0; a->sp_gauge = 168; calc_main(a, d);   /* group 0 full gauge */
        CHECK(dm_buff == sc(b, 105, 100), "gauge168: %d", dm_buff);

        setup(lv); d->dm_kind = -1; ab.unk_12 = 1; calc_main(a, d);     /* chip on guard */
        want = b / 8 <= 100 ? 100 : b / 8;
        CHECK(dm_buff == want, "chip: %d want %d", dm_buff, want);

        setup(lv); d->dm_kind = -1; ab.unk_12 = 0; calc_main(a, d);     /* no chip flag */
        CHECK(dm_buff == 0 && d->vital == 14400, "no chip: %d", dm_buff);

        setup(lv); sys_work.unk_13B = 1; calc_main(a, d);               /* damage disabled */
        CHECK(d->vital == 14400 && dm_calc_flag == 0, "disabled: vital %d", d->vital);

        setup(lv); sys_work.unk_132[1] = 3; calc_main(a, d);            /* training: no vital loss */
        CHECK(d->vital == 14400 && vital_total[1] == b, "training: vital %d total %d", d->vital, vital_total[1]);

        /* 4. Announcer path reaches the na_check asm hole (allowed, returns 0). */
        setup(lv); sys_work.unk_150 = 0; d->vital_max = 1000; d->vital = 14400;
        hole_allowed = "na_check"; hole_calls = 0;
        calc_main(a, d);
        CHECK(hole_calls == 1 && sys_work.unk_150 == 300, "na_check calls %d, unk_150 %d", hole_calls, sys_work.unk_150);

        /* 5. KO: calc_die_set writes through M2C_FIELD(def, s16 *, 0x146), then dm_calc_die
           (matched C): vibration, dm_set_die (table entry 0), pl_die1_sd (pl_all_stop on the defender, ko_state 1). */
        setup(lv); d->vital = 1; d->guard_flag = 0;
        hole_allowed = "Vib_req,CpSnd_pl_vo_Req"; hole_log[0] = 0;
        calc_main(a, d);
        CHECK(!strcmp(hole_log, "Vib_req,CpSnd_pl_vo_Req") && pl_voice_wk == d && pl_voice[0] == 0x36 &&
              d->ko_state == 1 && d->down_flag == 1 && d->dm_kind == 13, "dm_calc_die: %s ko %d down %d kind %d", hole_log,
              d->ko_state, d->down_flag, d->dm_kind);
        CHECK(d->vital == -1 && d->unk_146 == -1 && d->routine_0 == 1 && d->routine_1 == 1,
              "KO: vital %d unk_146 %d state %d/%d", d->vital, d->unk_146, d->routine_0, d->routine_1);
        CHECK(d->vital_max == 14400, "KO write leaked into vital_max (%d)", d->vital_max);
        hole_allowed = NULL;
    }

    /* 6. Reaction type (dm_set_nml -> head/body/sit, docs/mechanics.md "Hitstun"): head when hit_dist[0] < [1],
       ATKBOX dm_kind picks the strength, crouching (unk_1B7) -> sit 9..11. */
    {
        static const struct { int head, kind, crouch, want; } rt[] = {
            {1, 0, 0, 3}, {1, 1, 0, 4}, {1, 2, 0, 5}, {0, 0, 0, 6}, {0, 1, 0, 7}, {0, 2, 0, 8},
            {1, 0, 1, 9}, {0, 1, 1, 10}, {0, 2, 1, 11}, {0, 7, 0, 8},
        };
        int i;
        for (i = 0; i < (int)(sizeof(rt) / sizeof(rt[0])); i++) {
            setup(1);
            d->hit_dist[0] = rt[i].head ? 10 : 30; d->hit_dist[1] = 20;
            ab.dm_kind = rt[i].kind; d->crouch = rt[i].crouch; d->hb_kind = 1;
            dm_set_nml(d);
            CHECK(d->dm_kind == rt[i].want, "reaction case %d: %d want %d", i, d->dm_kind, rt[i].want);
        }
        /* dm_set_h_back: counter hit turns strength 0/1/2 into 0x22/0x23/0x24; opponent unk_157 forces 0x20/0. */
        setup(1); d->hb_kind = 1; d->counter_hit = 1; dm_set_h_back(d);
        CHECK((u8)d->hb_kind == 0x23, "h_back counter: 0x%X", (u8)d->hb_kind);
        setup(1); d->hb_kind = 2; a->air_flag = 1; dm_set_h_back(d);
        CHECK((u8)d->hb_kind == 0x20, "h_back opp 157: 0x%X", (u8)d->hb_kind);
        setup(1); d->hb_kind = 5; d->counter_hit = 1; dm_set_h_back(d);
        CHECK((u8)d->hb_kind == 5, "h_back >= 3 kept: 0x%X", (u8)d->hb_kind);
    }

    /* 7. Guard (grd_enable_ck): frame attr 0 needs holding back (lever2 bit 8) in a guardable state. */
    {
        PL_FRAME fr;
        memset(&fr, 0, sizeof(fr));
#define GSETUP(attr) do { setup(1); fr.unk_0D = (attr); d->frame = &fr; d->air_flag = 1; d->prev_routine_1 = 1; \
        d->dm_kind = -1; d->can_air_guard = 1; a->air_flag = 1; auto_grd_timer[0] = auto_grd_timer[1] = 0; } while (0)
        GSETUP(0); d->lever2 = 8;
        CHECK(grd_enable_ck(d, a, &ab) == 1, "guard back");
        GSETUP(0); d->lever2 = 4;
        CHECK(grd_enable_ck(d, a, &ab) == 0, "guard fwd");
        GSETUP(0); d->lever2 = 8; ab.kind = 2;
        CHECK(grd_enable_ck(d, a, &ab) == 0, "guard kind 2");
        GSETUP(0); d->lever2 = 8; d->gcrush_timer = 1;
        CHECK(grd_enable_ck(d, a, &ab) == 0, "guard 1A2");
        GSETUP(0); d->lever2 = 8; sys_work.unk_12E[1] = 13;
        CHECK(grd_enable_ck(d, a, &ab) == 0, "guard sys 13");
        GSETUP(1); ab.unk_15 = 1;
        CHECK(grd_enable_ck(d, a, &ab) == 0, "attr1 vs flag1");
        GSETUP(1); ab.unk_15 = 2;
        CHECK(grd_enable_ck(d, a, &ab) == 1, "attr1 vs flag2");
        GSETUP(2); ab.unk_15 = 2;
        CHECK(grd_enable_ck(d, a, &ab) == 0, "attr2 vs flag2");
        /* Auto-guard (training setting 8) out of a neutral state: crouch guard vs a high-blocked hit,
           reaches pl_char_set (asm hole). */
        GSETUP(-1); d->air_flag = 0; d->prev_routine_1 = 0; d->prev_routine_2 = 0; d->side = 1;
        sys_work.unk_12E[1] = 8; ab.unk_15 = 1;
        hole_allowed = "pl_char_set"; hole_calls = 0;
        CHECK(grd_enable_ck(d, a, &ab) == 1 && d->crouch == 1 && hole_calls == 1 && auto_grd_timer[1] == 1,
              "auto guard: 1B7 %d calls %d", d->crouch, hole_calls);
        hole_allowed = NULL;
    }

    /* 8. Launch vectors (pl_266FC0 dm_rate_set) on the real dm_bound_tbl/dm_vector_tbl: x mirrored by unk_185. */
    {
        int k, kind, rows = (int)(sizeof(dm_vector_tbl) / sizeof(dm_vector_tbl[0])), up = 0;
        for (k = 0; k < 0x122 / 2; k++) {
            for (kind = 0; kind < 2; kind++) {
                int r = dm_bound_tbl[kind + 2 * k];
                CHECK(r < rows, "dm_bound_tbl[%d] = %d out of %d rows", kind + 2 * k, r, rows);
                if (r >= rows) continue;
                setup(1); d->bound_kind = k; d->hit_dir = 1;
                dm_rate_set(d, kind);
                CHECK(d->vel_x == dm_vector_tbl[r][0] && d->acc_x == dm_vector_tbl[r][1] &&
                      d->vel_y == dm_vector_tbl[r][2] && d->acc_y == dm_vector_tbl[r][3], "rate %d/%d", k, kind);
                d->hit_dir = 0;
                dm_rate_set(d, kind);
                CHECK(d->vel_x == -dm_vector_tbl[r][0] && d->acc_x == -dm_vector_tbl[r][1], "rate mirror %d/%d", k, kind);
                if (d->vel_y > 0 && d->acc_y < 0) up++;
            }
        }
        /* Real-data sanity: launches go up with negative gravity (vel_y 0x40000.., acc_y -0x4000..-0x8000). */
        CHECK(up > 20, "only %d upward launch entries", up);
        printf("dm_rate_set: %d upward launch entries; kind 0, 0x18B=1: vel %X/%X acc %X/%X\n", up,
               dm_vector_tbl[dm_bound_tbl[2]][0], dm_vector_tbl[dm_bound_tbl[2]][2],
               dm_vector_tbl[dm_bound_tbl[2]][1], dm_vector_tbl[dm_bound_tbl[2]][3]);
    }

    /* 9. pl_sleep_set: src calls sleep_param_set() with no args (live $a0 on the PS2);
       tools/live_args.py passes wk, so the state words land on the same PLW, then pl_char_set (hole). */
    {
        PLW *o = &player_work[0];
        setup(1); d->step = 7;
        hole_allowed = "pl_char_set"; hole_calls = 0;
        pl_sleep_set(d);
        CHECK(d->routine_0 == 1 && d->routine_1 == 6 && d->routine_2 == 0 && d->step == 0 && d->unk_1D4[0] == 1 && hole_calls == 1,
              "sleep: %d/%d/%d step %d 1D4 %d calls %d", d->routine_0, d->routine_1, d->routine_2, d->step, d->unk_1D4[0], hole_calls);
        CHECK(o->routine_0 == 0 && o->routine_1 == 0, "sleep wrote the other PLW");
        hole_allowed = NULL;
    }

    /* 10. dm_data_set end to end: damage_set (no parry/JD: no input, so blocking_ok_ck/jd_ok_ck return 0) ->
       hit (no_guard_sub) or guard (grd_enable_ck, guard-crush meter +0x1A9) -> calc_main -> hs_timer_set on the
       real hs_timer_tbl (0x381450) -> shock_set/hit_flag_set (port/game/dm_holes.c, from the asm) -> hit_mark_set
       -> sp_point_set; effect holes run port/game/fx_holes.c bodies. Remaining asm holes are allowed and their call order checked. */
    {
        static const char *hit_holes = "Vib_req,Rnd,CpSnd_pl_vo_Req,ef_hit_comn,hit_efct_set";
        static const char *grd_holes = "Vib_req,CpSnd_pl_vo_Req,ef_guard_set,ef_gcrush_set";
        PL_FRAME fr;
        int lv, hitstops = 0;
        memset(&fr, 0, sizeof(fr));
#define DSETUP(lv_, attr) do { setup(lv_); fr.unk_0D = (attr); d->frame = &fr; a->dir = 1; a->pos_x = 100; d->pos_x = 160; \
        ab.unk_09 = 2; ab.unk_0A = 7; ab.unk_19 = 3; ab.unk_1C = 9; ab.hitstop_lv = 2; ab.unk_0F = -1; ab.unk_14 = -1; \
        ab.shake = -1; ab.unk_0B[0] = 0; d->guard_bar = 60; d->hit_dist[0] = 30; d->hit_dist[1] = 10; d->hit_dist[2] = 40; \
        d->hit_pos[1].x_self = 10; d->hit_pos[1].x_other = 30; d->hit_pos[1].y_self = 50; d->hit_pos[1].y_other = 90; \
        hole_log[0] = 0; hole_calls = 0; } while (0)

        /* Hit: frame attr 0, not holding back -> no_guard_sub (its shl_slow_ck/shock_set/hit_flag_set run, then
           dm_data_set runs them again: atemi_ok_flag stays 0). */
        for (lv = 0; lv < 128; lv++) {
            s16 base = (s16)(atck_level_tbl[lv * 32 + 16] * 100);
            s16 want = base && base <= 100 ? 100 : base;
            DSETUP(lv, 0); ab.hitstop_lv = lv % (0x8C / 4);
            hole_allowed = hit_holes;
            dm_data_set(a, d);
            CHECK(dm_buff == want && d->vital == 14400 - want, "hit lv %d: dm %d want %d", lv, dm_buff, want);
            CHECK(a->hitstop == hs_timer_tbl[ab.hitstop_lv * 4] && d->hitstop == hs_timer_tbl[ab.hitstop_lv * 4 + 1],
                  "hit lv %d hitstop %d/%d", lv, a->hitstop, d->hitstop);
            if (d->hitstop) hitstops++;
        }
        CHECK(hitstops > 10, "only %d nonzero hitstops: wrong hs_timer_tbl?", hitstops);
        CHECK(!strcmp(hole_log, "Vib_req,CpSnd_pl_vo_Req"), "hit holes: %s", hole_log);
        CHECK(a->hit_flag == 1 && d->routine_0 == 1 && d->routine_1 == 1 && d->routine_2 == 0 && d->step == 0 &&
              d->hb_kind == 2 && d->bound_kind == 7 && d->juggle_timer == 3 && d->down_timer == 9 && d->guard_delay == 120 &&
              d->piyo_reset_timer == 180 && d->guard_bar == 60 && d->guard_flag == 0 && keep_p2[5] == 0,
              "hit state: 153 %d 188 %d 18B %d 1A9 %d", a->hit_flag, d->hb_kind, d->bound_kind, d->guard_bar);
        CHECK(d->hit_dir == 1 && d->unk_1B8 == 1 && d->hit_mark_x == 20 && d->hit_mark_y == 70 && hit_keeper_ok(d, &ab),
              "hit mark: 185 %d 1B8 %d mark %d,%d", d->hit_dir, d->unk_1B8, d->hit_mark_x, d->hit_mark_y);

        /* Hit with spark/sound/shake: those effect holes run in hit_mark_sub order. */
        DSETUP(10, 0); ab.shake = 1; ab.unk_14 = 0; ab.unk_0F = 3;
        hole_allowed = hit_holes; dm_data_set(a, d);
        CHECK(!strcmp(hole_log, "Vib_req," DM1_CLASS0 ",ef_hit_comn,ef_hit_comn,hit_efct_set,CpSnd_pl_vo_Req,sdRequestN") && /* pl_kick0_sd: pl_all_stop voice + cm voice 4 */
              sd_last_id == 4 &&
              scroll_work[0x4C] == 1 && *(s16 *)&scroll_work[0x58] == shake_time_tbl[1],
              "hit fx holes: %s", hole_log);

        /* Guard: standing-guard frame (attr 1) vs a mid (unk_15 0). Guard-crush meter loses g - g/2, g = level & 0x7F. */
        for (lv = 1; lv < 128; lv += 9) {
            int g = lv & 0x7F;
            DSETUP(lv, 1); d->guard_bar = 127;
            hole_allowed = grd_holes;
            dm_data_set(a, d);
            g -= g / 2; g &= 0x7F; if (g == 0) g = 1;
            CHECK(d->dm_kind == -1 && d->guard_flag == 1 && keep_p2[5] == 1 && grd_at_org == (lv & 0x7F) && grd_at_buff == g &&
                  d->guard_bar == 127 - g && d->guard_crush == 0 && dm_buff == 0 && d->vital == 14400,
                  "guard lv %d: 187 %d 1A9 %d (g %d buff %d) dm %d", lv, d->dm_kind, d->guard_bar, g, grd_at_buff, dm_buff);
            CHECK(a->hitstop == hs_timer_tbl[2 * 4 + 2] && d->hitstop == hs_timer_tbl[2 * 4 + 3], "guard hitstop %d/%d", a->hitstop, d->hitstop);
            CHECK(a->hit_flag == -1, "guard: hit_flag_set 153 %d", a->hit_flag);
        }
        /* pl_guard_sd (0x2BE270, matched): pl_all_stop, then cm voice 0x2C (guard meter >= 16). */
        CHECK(!strcmp(hole_log, "Vib_req,CpSnd_pl_vo_Req,sdRequestN") && pl_voice[0] == 0x36 && sd_last_id == 0x2C,
              "guard holes: %s voice %X", hole_log, sd_last_id);
        /* Low attack vs standing guard (unk_15 bit 0) -> hit. */
        DSETUP(20, 1); ab.unk_15 = 1; hole_allowed = hit_holes; dm_data_set(a, d);
        CHECK(d->guard_flag == 0 && dm_buff > 0, "low vs stand guard: 18E %d dm %d", d->guard_flag, dm_buff);
        /* Guard crush: meter below the guard value -> +0x1A1, +0x141 = 2, hitstop at least 16, crush effect. */
        DSETUP(40, 1); d->guard_bar = 3; ab.unk_14 = 0;
        hole_allowed = grd_holes; dm_data_set(a, d);
        CHECK(d->guard_crush == 1 && d->invuln_timer == 2 && d->guard_flag == 0 && d->guard_bar == 3 - 20 && a->hitstop >= 16 && d->hitstop >= 16,
              "crush: 1A1 %d 141 %d 1A9 %d hs %d/%d", d->guard_crush, d->invuln_timer, d->guard_bar, a->hitstop, d->hitstop);
        CHECK(!strcmp(hole_log, "Vib_req,ef_gcrush_set"),
              "crush holes: %s", hole_log);
        /* Guarded shell: hit_flag_set marks the owner +0x194 (-1, or -2 for ATKBOX kind 2). */
        {
            PLW *shl = &player_work[0];
            static PLW owner;
            int k;
            for (k = 0; k < 3; k += 2) {
                DSETUP(10, 1); memset(&owner, 0, sizeof(owner)); owner.chain_id = 0xFF; owner.ratio = 1; owner.groove = -1;
                    owner.opp = d; owner.em_level = 16; owner.vital = owner.vital_max = 14400;
                shl->chain_id = 1; shl->owner = &owner; ab.kind = k;
                hole_allowed = grd_holes; dm_data_set(shl, d);
                CHECK(owner.shl_hit == (k == 2 ? -2 : -1) && shl->hit_flag == -1, "shell kind %d: owner 194 %d", k, owner.shl_hit);
            }
        }
        hole_allowed = NULL;
#undef DSETUP
    }

    /* 11. shock_set side flag (+0x185) from ATKBOX+0x0B: 4/<0 by position, 3 inverted, else dir ^ value; 4 + attacker
       +0x202 >= 25 forces +0x18B = 5. */
    {
        setup(1); a->dir = 1; a->pos_x = 100; d->pos_x = 50;
        ab.unk_0B[0] = 4; d->bound_kind = 1; a->target_dist = 25; shock_set(a, d);
        CHECK(d->hit_dir == 0 && d->bound_kind == 5, "shock 4: %d 18B %d", d->hit_dir, d->bound_kind);
        a->target_dist = 24; d->bound_kind = 1; d->pos_x = 150; shock_set(a, d);
        CHECK(d->hit_dir == 1 && d->bound_kind == 1, "shock 4 right: %d 18B %d", d->hit_dir, d->bound_kind);
        ab.unk_0B[0] = 3; shock_set(a, d);
        CHECK(d->hit_dir == 0, "shock 3: %d", d->hit_dir);
        ab.unk_0B[0] = 0xFF; shock_set(a, d);
        CHECK(d->hit_dir == 1, "shock -1: %d", d->hit_dir);
        ab.unk_0B[0] = 1; shock_set(a, d);
        CHECK(d->hit_dir == 0, "shock xor: %d", d->hit_dir);
    }

    /* 12. no_guard_set (0x1477E0): reaction, first-hit/counter, slow/vibration,
       airborne and KO branches. Damage tables above stay real ELF data. */
    {
        int kind, crouch, air, flag;
        u8 frame_attr[4] = {0, 0, 0, 0};
        PLW owner;
        const char *ng_holes = "Vib_req,Rnd,CpSnd_pl_vo_Req,na_check";
#define NGSET() do { setup(10); d->frame_attr = frame_attr; hole_allowed = ng_holes; hole_log[0] = 0; hole_calls = 0; } while (0)
        for (kind = 0; kind < 12; kind++) for (crouch = 0; crouch < 2; crouch++) {
            int want = kind < 3 ? 6 + kind : kind;
            NGSET(); ab.dm_kind = kind; d->crouch = crouch;
            if (crouch) want = 9 + (kind < 3 ? kind : (kind - 3) % 3);
            no_guard_set(a, d);
            CHECK(d->dm_kind == want && M2C_FIELD(d, s8 *, 0x192) == 1 && !d->reversal_timer,
                  "no_guard reaction %d crouch %d -> %d want %d", kind, crouch, d->dm_kind, want);
            CHECK(!strcmp(hole_log, "Vib_req," DM1_CLASS0), "no_guard order: %s", hole_log);
        }
        /* Each counter source and its exclusions; random hole returns 0, hence mode 2 fires. */
        for (kind = 0; kind < 6; kind++) {
            NGSET();
            if (kind == 0) d->atck_flag = 1;
            if (kind == 1) d->prev_routine_2 = 16;
            if (kind >= 2) M2C_FIELD(Sys, s8 *, 0x14F) = kind == 3 ? 2 : 1;
            if (kind >= 4) d->prev_routine_1 = kind == 4 ? 1 : 3;
            no_guard_set(a, d);
            CHECK(d->counter_hit == (kind < 4) && M2C_FIELD(d, s8 *, 0x252) == (kind < 4),
                  "counter source %d flags %d/%d", kind, d->counter_hit, M2C_FIELD(d, s8 *, 0x252));
            /* pl_counter_sd (0x2BEA50, size 8) is an empty body: the counter path makes no sound request. */
            CHECK(!strcmp(hole_log, kind == 3 ? "Rnd,Vib_req," DM1_CLASS0 : "Vib_req," DM1_CLASS0),
                  "counter source %d order %s", kind, hole_log);
        }
        NGSET(); d->atck_flag = 1; frame_attr[3] = 0x80;
        no_guard_set(a, d);
        CHECK(!d->counter_hit, "negative frame attr must suppress counter"); frame_attr[3] = 0;
        NGSET(); d->atck_flag = 1; d->prev_routine_2 = 16;
        no_guard_set(a, d);
        CHECK(!strcmp(hole_log, "Vib_req," DM1_CLASS0), "two counter sources: %s", hole_log);
        for (flag = 0; flag < 2; flag++) {
            NGSET(); memset(&owner, 0, sizeof(owner)); owner.opp = d; owner.is_cpu = 1;
            a->chain_id = 0; a->owner = &owner; d->side = 1;
            M2C_FIELD(Sys, s8 *, 0x115) = flag ? 7 : 0;
            no_guard_set(a, d);
            CHECK(M2C_FIELD(Sys, s8 *, 0x115) == (flag ? 7 : 2) &&
                  M2C_FIELD(d, s8 *, 0x543) == !flag, "shell first-hit flag %d", flag);
        }
        for (kind = 0; kind < 4; kind++) {
            NGSET(); M2C_FIELD(&ab, s8 *, 0x13) = kind; M2C_FIELD(&ab, s8 *, 0x17) = 7;
            M2C_FIELD(&ab, s8 *, 0x1D) = 1;
            no_guard_set(a, d);
            CHECK(M2C_FIELD(d, s8 *, 0x213) == (kind == 2 ? 1 : 7), "attack kind %d flag 213", kind);
            CHECK(!strncmp(hole_log, "Vib_req", 7) && sys_work.unk_125 == 0x14 && sys_work.unk_126[0] == 3 && sys_work.unk_126[1] == 3,
                  "slow_time_set(d, 1) and vibration: %d %d/%d %s", sys_work.unk_125, sys_work.unk_126[0], sys_work.unk_126[1], hole_log);
        }
        for (air = 0; air < 2; air++) for (flag = 0; flag < 2; flag++) {
            NGSET(); d->dizzy_flag = air; d->air_flag = !air; d->ko_state = flag;
            no_guard_set(a, d);
            CHECK(d->dm_kind == (air ? 13 : 12), "air selector %d reaction %d", air, d->dm_kind);
            CHECK(!!strstr(hole_log, "Rnd,CpSnd_pl_vo_Req") == !flag,
                  "air voice suppressed %d order %s", flag, hole_log);
        }
        NGSET(); d->vital = -1; no_guard_set(a, d);
        CHECK(!strcmp(hole_log, "Vib_req,CpSnd_pl_vo_Req") && d->ko_state == 1 && d->dm_kind == 13,
              "KO exits before reaction (dm_calc_die only): %s", hole_log);
        NGSET(); sys_work.unk_150 = 0; M2C_FIELD(&ab, s8 *, 0x13) = 1;
        no_guard_set(a, d);
        CHECK(sys_work.unk_150 == 300 && strstr(hole_log, "na_check"), "announcer timer/order: %s", hole_log);
        hole_allowed = NULL;
#undef NGSET
    }

    /* 13. Hit-voice bodies, matched C in src/pl_2BD270.c. pl_all_stop (0x2BEB80) is j CpSnd_pl_vo_Req
       with a1 = 0x36 in the delay slot; pl_counter_sd (0x2BEA50) is jr ra; nop. pl_dm1_sd (0x2BD940) picks a
       hit voice from damage_level_tbl__198[ATKBOX +0x0F] (ELF 0x395600): class 0 -> 1..2 and class 1 -> 2..3
       when Rnd() & 3 == 0, class 2 -> 2..3 when Rnd() & 1 == 0, other bytes none; skipped for a negative
       +0x0F or a negative vital. The table is real data, so classes are checked from the ELF bytes. */
    {
        int idx, r1, r2, vital, seen[3] = {0, 0, 0};
        PLW before;
        for (idx = -1; idx < 0x20; idx++) for (vital = 0; vital < 2; vital++)
        for (r1 = 0; r1 < 5; r1++) for (r2 = 0; r2 < 2; r2++) {
            int cls = idx < 0 || !vital ? -1 : (s8)damage_level_tbl__198[idx];
            int nrnd = cls == 0 || cls == 1 || cls == 2 ? 1 : 0, voice = -1;
            if ((cls <= 1 && cls >= 0 && !(r1 & 3)) || (cls == 2 && !(r1 & 1))) {
                nrnd = 2; voice = (r2 & 1) + (cls == 0 ? 1 : 2);
            }
            setup(10); ab.unk_0F = idx; d->vital = vital ? 100 : -1;
            rnd_seq[0] = r1; rnd_seq[1] = r2; rnd_n = 2;
            hole_allowed = "Rnd,CpSnd_pl_vo_Req"; hole_log[0] = 0;
            pl_dm1_sd(d);
            CHECK(pl_voice_wk == d && pl_voice[0] == 0x36 && rnd_i == nrnd &&
                  pl_voices == (voice < 0 ? 1 : 2) && (voice < 0 || pl_voice[1] == voice),
                  "dm1_sd idx %d vital %d rnd %d/%d: voices %d [%d %d] rnd %d (want %d, %d)",
                  idx, vital, r1, r2, pl_voices, pl_voice[0], pl_voice[1], rnd_i, voice, nrnd);
            if (cls >= 0 && cls < 3) seen[cls]++;
        }
        CHECK(seen[0] && seen[1] && seen[2], "damage_level_tbl classes %d/%d/%d: wrong table?", seen[0], seen[1], seen[2]);
        /* Real table: classes 0/1/2 repeat in slots 0..8, slot 24 is class 2, everything else class 0. */
        CHECK(damage_level_tbl__198[1] == 1 && damage_level_tbl__198[2] == 2 && damage_level_tbl__198[24] == 2 &&
              damage_level_tbl__198[9] == 0, "damage_level_tbl bytes");
        /* hit_keeper is indexed by the defender's own +0x548 side, not +0x0AF. */
        setup(10); hit_keeper[1] = NULL; hit_keeper[0] = &ab; ab.unk_0F = 2;
        hole_allowed = "Rnd,CpSnd_pl_vo_Req"; hole_log[0] = 0;
        pl_dm1_sd(a);
        CHECK(pl_voices == 2 && pl_voice[1] == 2, "dm1_sd uses hit_keeper[+0x548]: %d %d", pl_voices, pl_voice[1]);

        setup(10); before = *d; hole_allowed = ""; hole_log[0] = 0;
        pl_counter_sd(d);
        CHECK(!memcmp(&before, d, sizeof(before)) && !hole_log[0], "pl_counter_sd has no effect");
        hole_allowed = "CpSnd_pl_vo_Req"; pl_all_stop(d);
        CHECK(pl_voices == 1 && pl_voice[0] == 0x36 && pl_voice_wk == d, "pl_all_stop voice 0x36");

        /* CpSnd_na_vo_Req (matched): sdRequestN(0x11, voice & 0xFF, priority, 0) only with the voice option on. */
        for (vital = 0; vital < 2; vital++) {
            setup(10); CS_Option_Work[0xC] = vital; hole_allowed = NULL; hole_log[0] = 0;
            announcer_voice = announcer_priority = -1;
            CpSnd_na_vo_Req(0x18F, 8);
            CHECK(!strcmp(hole_log, vital ? "sdRequestN" : "") && announcer_voice == (vital ? 0x8F : -1) &&
                  announcer_priority == (vital ? 8 : -1), "na_vo option %d: %s %d", vital, hole_log, announcer_voice);
        }
        hole_allowed = NULL;
    }

    /* 12. Damage-path effect holes (port/game/fx_holes.c, from the asm): observable writes and callee args. */
    {
        PLW *a = &player_work[0], *d = &player_work[1];
        static PLW owner;
        u32 sd_elf[26];
        int i, j, ok;

        /* cam_shake_set (0x145E70): scroll_work +0x4C/+0x4D bytes, +0x58/+0x5A = (s8)shake_time_tbl[lv] (0x3C6910). */
        CHECK(shake_time_tbl[0] == 2 && shake_time_tbl[3] == 2 && shake_time_tbl[4] == 4 && shake_time_tbl[5] == 4,
              "shake_time_tbl %d %d %d %d", shake_time_tbl[0], shake_time_tbl[3], shake_time_tbl[4], shake_time_tbl[5]);
        for (i = 0; i < 6; i++) {
            memset(scroll_work, 0x55, 0x60);
            cam_shake_set((u8)i);
            CHECK(scroll_work[0x4C] == i && scroll_work[0x4D] == 0 && *(s16 *)&scroll_work[0x58] == shake_time_tbl[i] &&
                  *(s16 *)&scroll_work[0x5A] == shake_time_tbl[i] && scroll_work[0x4B] == 0x55 && scroll_work[0x4E] == 0x55,
                  "cam_shake_set %d", i);
        }

        /* pl_hit_tbl_sd (0x2BEB90): the host table has the ELF table's shape (0x395620, entries 0 and 11 equal). */
        ok = elf_read(elf, 0x395620, sd_elf, sizeof(sd_elf));
        for (i = 0; ok && i < 26; i++)
            for (j = 0; j < 26; j++)
                if ((sd_elf[i] == sd_elf[j]) != (port_hit_sd_tbl[i] == port_hit_sd_tbl[j])) ok = 0;
        CHECK(ok && port_hit_sd_tbl[0] == port_hit_sd_tbl[11], "hit_sd_tbl shape differs from the ELF");
        setup(10); hole_allowed = "CpSnd_pl_vo_Req"; hole_log[0] = 0;
        pl_hit_tbl_sd(d, -1); pl_hit_tbl_sd(d, 3); pl_hit_tbl_sd(d, 10); pl_hit_tbl_sd(d, 11);
        CHECK(!strcmp(hole_log, "CpSnd_pl_vo_Req,sdRequestN,CpSnd_pl_vo_Req,sdRequestN,CpSnd_pl_vo_Req,sdRequestN"), "pl_hit_tbl_sd: %s", hole_log);

        /* shl_slow_ck (0x1475A0): only for shells; def +0x182 = 1, owner/def +0x194 = 2/-2 (kind 2) or 1/-1. */
        setup(10); a->owner = &owner; memset(&owner, 0, sizeof(owner)); hole_allowed = NULL;
        shl_slow_ck(a, d);
        CHECK(d->unk_17C[6] == 0 && d->shl_hit == 0 && owner.shl_hit == 0, "shl_slow_ck: non-shell wrote");
        for (i = 0; i < 3; i++) {
            setup(10); a->owner = &owner; owner.shl_hit = 0; a->chain_id = 1; ab.kind = i;
            shl_slow_ck(a, d);
            CHECK(d->unk_17C[6] == 1 && owner.shl_hit == (i == 2 ? 2 : 1) && d->shl_hit == (i == 2 ? -2 : -1),
                  "shl_slow_ck kind %d: 182 %d own %d def %d", i, d->unk_17C[6], owner.shl_hit, d->shl_hit);
        }

        /* sp_point_set (0x14BD40): super_add(def->opp, 2n) then damage_point_set(def); KO on either side skips both. */
        {
            static const struct { s8 u11, kind, g187; u8 c184, o142; s32 pts; } sp[] = {
                { 3, 0, 0, 0, 0, 6 }, { -1, 1, 0, 0, 0, 0 }, { 0, 0, -1, 0, 0, 2 }, { 0, 0, 0, 2, 2, 4 },
                { 0, 0, 0, 1, 0, 4 }, { 0, 0, 0, 1, 1, 8 }, { 0, 0, 0, 1, 2, 12 }, { 0, 0, 0, 1, 3, 0 },
                { 0, 1, -1, 1, 0, 2 }, { 0, 1, 0, 1, 0, 8 }, { 0, 1, 0, 0, 2, 4 }, { 0, 2, 0, 1, 2, 0 },
                { 0, 3, -1, 1, 2, 0 }, { 0, 5, -1, 1, 2, 0 },
            };
            for (i = 0; i < (int)(sizeof(sp) / sizeof(sp[0])); i++) {
                setup(10); ab.unk_11 = (u8)sp[i].u11; ab.kind = sp[i].kind; d->dm_kind = sp[i].g187;
                d->combo_cnt = sp[i].c184; a->strength = sp[i].o142; a->groove = 2;
                hole_allowed = ""; hole_log[0] = 0;
                sp_point_set(d);
                /* Groove 2 attacker: super_add adds the points to +0x1E2 with no sound below the cap. */
                CHECK(a->sp_gauge == sp[i].pts && !hole_log[0],
                      "sp_point_set case %d: gauge %d want %d (%s)", i, a->sp_gauge, sp[i].pts, hole_log);
            }
            for (i = 0; i < 2; i++) {
                setup(10); (i ? a : d)->vital = -1; hole_allowed = ""; hole_log[0] = 0;
                sp_point_set(d);
                CHECK(!hole_log[0], "sp_point_set KO side %d: %s", i, hole_log);
            }
        }

        /* ef_hit_set (0x2C19E0): ef_hit_comn(part, no) sequence at the hit mark, then hit_efct_set. */
        {
            static const struct { s8 o0F, kind, s15F, chr; const char *seq; } ef[] = {
                { 0, 0, 0, 0, "0,0 1,3" },            { 0, 2, 1, 0, "0,2 1,5 2,7 2,6" },
                { 6, 0, 0, 0, "3,8 3,9 3,10" },        { 7, 1, 0, 0, "2,7 3,11 3,12 3,13" },
                { 8, 2, 0, 0, "2,7 3,14 3,15 3,16" },  { 0x15, 1, 1, 0, "2,6 3,14 3,15 3,16" },
                { 9, 1, 0, 0, "0,1 1,4 2,7" },         { 6, 1, 0, 8, "0,1 1,4 2,7" },
            };
            for (i = 0; i < (int)(sizeof(ef) / sizeof(ef[0])); i++) {
                char got[64] = "";
                setup(10); ab.unk_0F = ef[i].o0F; ab.kind = ef[i].kind; d->counter_hit = ef[i].s15F; a->char_id = ef[i].chr;
                d->hit_mark_x = 123; d->hit_mark_y = -45; efcs = 0; efct_wk = NULL;
                hole_allowed = "ef_hit_comn,hit_efct_set"; hole_log[0] = 0;
                ef_hit_set(d);
                for (j = 0; j < efcs && j < 8; j++) sprintf(got + strlen(got), "%s%d,%d", j ? " " : "", efc[j][0], efc[j][1]);
                CHECK(!strcmp(got, ef[i].seq) && efc_x == 123 && efc_y == -45 && efct_wk == d,
                      "ef_hit_set case %d: %s want %s", i, got, ef[i].seq);
            }
            /* Opponent char 8 with +0x196 set still takes the special path. */
            setup(10); ab.unk_0F = 6; a->char_id = 8; a->unk_196[0] = 1; efcs = 0;
            hole_allowed = "ef_hit_comn,hit_efct_set"; ef_hit_set(d);
            CHECK(efcs == 3 && efc[0][0] == 3 && efc[0][1] == 8, "ef_hit_set char 8 +0x196: %d", efcs);
        }
        /* super_add (0x14C590): gauge +0x1E2 by groove +0x1E9 (caps 168/144/192/216), level sounds on crossing:
           pl_gauge_max_sd (matched) makes one sdRequestN, or none while Sys +0x030 is 0x40. */
        {
            static const struct { s8 groove; s16 g0; s32 pts; s16 g1; const char *sd; } su[] = {
                { 0, 50, 10, 60, "sdRequestN" },   { 0, 100, 80, 168, "sdRequestN,sdRequestN" },
                { 0, 10, 200, 168, "sdRequestN,sdRequestN,sdRequestN" }, { 0, 168, 5, 168, "" },
                { 0, 0, 55, 55, "" },                   { 1, 70, 5, 75, "sdRequestN" },
                { 1, 140, 10, 144, "sdRequestN" }, { 2, 50, 100, 150, "" }, { 2, 190, 5, 192, "sdRequestN" },
                { 4, 70, 80, 150, "sdRequestN,sdRequestN" }, { 4, 200, 20, 216, "sdRequestN,sdRequestN" },
                { 3, 10, 50, 10, "" }, { 5, 10, 50, 10, "" }, { -1, 10, 50, 10, "" },
                { 0, 50, -60, 0, "" }, { 4, 100, -30, 70, "" },
            };
            for (i = 0; i < (int)(sizeof(su) / sizeof(su[0])); i++) {
                setup(10); a->groove = su[i].groove; a->sp_gauge = su[i].g0;
                hole_allowed = NULL; hole_log[0] = 0;
                super_add(a, su[i].pts);
                CHECK(a->sp_gauge == su[i].g1 && !strcmp(hole_log, su[i].sd) && a->gauge_delay == 0,
                      "super_add case %d: %d want %d (%s)", i, a->sp_gauge, su[i].g1, hole_log);
            }
            setup(10); a->groove = 4; a->max_timer = 1; a->sp_gauge = 10; super_add(a, 50);
            CHECK(a->sp_gauge == 10, "super_add groove 4 with +0x208");
            /* Negative points: +0x556 = 120 only when Sys +0x130[+0x548] is set and pts != 0. */
            setup(10); a->sp_gauge = 50; sys_work.unk_130[0] = 1; super_add(a, -5);
            CHECK(a->sp_gauge == 45 && a->gauge_delay == 0x78, "super_add negative: %d 556 %d", a->sp_gauge, a->gauge_delay);
            setup(10); a->sp_gauge = 50; sys_work.unk_130[0] = 1; super_add(a, 0);
            CHECK(a->sp_gauge == 50 && a->gauge_delay == 0, "super_add 0: 556 %d", a->gauge_delay);
            setup(10); a->sp_gauge = 50; sys_work.unk_130[1] = 1; super_add(a, -5);
            CHECK(a->gauge_delay == 0, "super_add uses Sys +0x130[+0x548]");
            for (i = 0; i < 6; i++) {
                setup(10); a->sp_gauge = 10;
                switch (i) {
                case 0: sys_work.unk_13B = 1; break;   case 1: sys_work.unk_032 = 1; break;
                case 2: a->unk_17C[4] = 1; break;      case 3: a->ko_state = 1; break;
                case 4: d->ko_state = 1; break;         case 5: a->oricom_timer = 1; break;
                }
                super_add(a, 20);
                CHECK(a->sp_gauge == 10, "super_add gate %d", i);
            }
        }

        /* damage_point_set (0x14BE80) -> super_calc(def, n) -> sp_gauge_up_sub, observed on the defender gauge +0x1E2. */
        {
            static const struct { s8 groove, g187, act; s16 s208; u8 lv; s16 vit; s16 g1; const char *log; } dp[] = {
                { 5, -1, 0, 0, 10, 14400, 0, "" },      { 0, 0, 0x12, 0, 10, 14400, 0, "" },
                { 0, 0, 0xD, 0, 10, 14400, 0, "" },     { 0, 0, 0, 0, 0x80, 14400, 0, "" },
                { 5, 0, 0, 1, 10, 14400, 0, "" },       { 2, 0, 0, 0, 10, 14400, 2, "" },
                { 0, -1, 0, 0, 10, 14400, 2, "" },      { 3, 0, 0, 0, 10, 14400, 2, "" },
                { 5, 0, 0, 0, 10, 14400, 12, "" },      { 5, 0, 0, 0, 10, 7200, 13, "" },
                { 5, 0, 0, 0, 10, 3600, 15, "" },       { 5, 0, 0, 0, 0xFF, 100, 30, "" },
                /* 0x7E stays 126 >= cap 72: super_calc -> sp_gauge_up_sub fires the groove-5 trigger. */
                { 5, 0, 0, 0, 0x7E, 14400, 0, "ef_ikari_set,CpSnd_pl_vo_Req,sdRequestN,sdRequestN" },
            };
            for (i = 0; i < (int)(sizeof(dp) / sizeof(dp[0])); i++) {
                setup(dp[i].lv); d->groove = dp[i].groove; d->dm_kind = dp[i].g187; d->routine_2 = dp[i].act;
                d->max_timer = dp[i].s208; d->vital = dp[i].vit; d->vital_max = 14400;
                hole_allowed = "ef_ikari_set,CpSnd_pl_vo_Req"; hole_log[0] = 0;
                damage_point_set(d);
                CHECK(d->sp_gauge == dp[i].g1 && !strcmp(hole_log, dp[i].log),
                      "damage_point_set case %d: gauge %d want %d (%s)", i, d->sp_gauge, dp[i].g1, hole_log);
            }
            CHECK(d->max_timer == 0x438 && ikari_wk == d && ikari_a == 0 && ikari_b == 0x40 && pl_voice[0] == 0x47,
                  "groove-5 trigger: 208 %d ikari %d/%d voice %X", d->max_timer, ikari_a, ikari_b, pl_voice[0]);
        }

        /* super_calc (0x14C1B0): super_add plus grooves 3 (cap 100) and 5 (cap 72). */
        setup(10); a->groove = 3; a->sp_gauge = 10; hole_allowed = NULL; hole_log[0] = 0;
        super_add(a, 50);
        CHECK(a->sp_gauge == 10 && !hole_log[0], "super_add groove 3 is a no-op");
        super_calc(a, 50);
        CHECK(a->sp_gauge == 60 && !hole_log[0], "super_calc groove 3: %d", a->sp_gauge);
        sys_work.unk_030 = 0x40; super_calc(a, 50);
        CHECK(a->sp_gauge == 100 && a->unk_240[8] == 10 && a->max_timer == 1 && !hole_log[0],
              "super_calc groove 3 cap: %d 248 %d 208 %d (%s)", a->sp_gauge, a->unk_240[8], a->max_timer, hole_log);
        setup(10); a->groove = 0; a->sp_gauge = 50; hole_log[0] = 0; super_calc(a, 10);
        CHECK(a->sp_gauge == 60 && !strcmp(hole_log, "sdRequestN"), "super_calc groove 0: %s", hole_log);

        /* sp_gauge_up_sub (0x271C60): groove 3 >= 100 and groove 5 >= 72 triggers, gated by +0x208. */
        setup(10); a->groove = 3; a->sp_gauge = 99; hole_allowed = "ef_ikari_set,CpSnd_pl_vo_Req"; hole_log[0] = 0;
        sp_gauge_up_sub(a);
        CHECK(a->sp_gauge == 99 && a->max_timer == 0 && !hole_log[0], "sp_gauge_up_sub groove 3 below 100");
        a->sp_gauge = 120; sp_gauge_up_sub(a);
        CHECK(a->sp_gauge == 100 && a->unk_240[8] == 10 && a->max_timer == 1 && !strcmp(hole_log, "sdRequestN"),
              "sp_gauge_up_sub groove 3: %s", hole_log);
        setup(10); a->groove = 5; a->sp_gauge = 80; a->vital = -1; hole_log[0] = 0; sp_gauge_up_sub(a);
        CHECK(a->sp_gauge == 0 && a->max_timer == 0 && !hole_log[0], "sp_gauge_up_sub groove 5 KO: %s", hole_log);
        setup(10); a->groove = 5; a->sp_gauge = 72; sys_work.unk_030 = 0x40; hole_log[0] = 0; sp_gauge_up_sub(a);
        CHECK(a->sp_gauge == 0 && a->max_timer == 0x438 && !strcmp(hole_log, "ef_ikari_set,CpSnd_pl_vo_Req"),
              "sp_gauge_up_sub groove 5 (Sys +0x030 0x40): %s", hole_log);
        setup(10); a->groove = 5; a->sp_gauge = 72; a->max_timer = 5; hole_log[0] = 0; sp_gauge_up_sub(a);
        CHECK(a->sp_gauge == 72 && a->max_timer == 5 && !hole_log[0], "sp_gauge_up_sub gated by +0x208");
        setup(10); a->groove = 0; a->sp_gauge = 200; hole_log[0] = 0; sp_gauge_up_sub(a);
        CHECK(a->sp_gauge == 200 && !hole_log[0], "sp_gauge_up_sub other grooves");
        hole_allowed = NULL;
    }

    /* Effect spawners (port/game/fx_holes.c): host Pull_work pool + ef_hit_comn / hit_efct_set / ef_ikari_set. */
    {
        PLW *a = &player_work[0], *d = &player_work[1], *ef;
        s32 kind, combo, i, j, n, want, k;

        setup(10); fx_real = 1; port_work_limit = 64;
        d->char_id = 5; d->slot = 1;
        CHECK(particle_num[0] > 0 && scale_tbl__243[0] > 0.0f && scale_tbl__243[0] < 16.0f,
              "particle_num[0] %d scale %f: wrong tables?", particle_num[0], scale_tbl__243[0]);
        /* ef_hit_comn: every set02_set_tbl row, no == 3 -> +0x20 = 1. */
        for (k = 0; k < 17; k++) {
            u8 *t = &set02_set_tbl[k * 12];
            port_work_reset(); port_ef_hit_comn(d, 100, -20, 2, k); ef = &port_work_pool[0];
            CHECK(port_work_used == 1 && port_work_log[0][0] == 0 && port_work_log[0][1] == 3 && port_work_log[0][2] == 0 &&
                  port_work_chain_ctr[3] == 1 && ef->chain_id == 3 && ef->move == set02_mv && ef->owner == d &&
                  ef->char_id == 5 && ef->pl_slot == 1 && ef->unk_023 == 2 && ef->unk_020 == (k == 3 ? 1 : k) &&
                  ef->step == (s8)t[0] && ef->model_id == *(s16 *)t && M2C_FIELD(ef, s8 *, 0x24) == (s8)t[2] &&
                  M2C_FIELD(ef, s8 *, 0x8B) == (s8)t[3] && ef->scale_x == *(f32 *)(t + 4) &&
                  M2C_FIELD(ef, f32 *, 0x4C) == *(f32 *)(t + 8) && ef->model == &model_work[0x20] &&
                  ef->pos_x == 100 && ef->pos_y == -20 && ef->disp_flags == 0x440 && M2C_FIELD(ef, f32 *, 0x50) == 1.0f &&
                  M2C_FIELD(ef, f32 *, 0x64) == 1.0f && M2C_FIELD(ef, f32 *, 0x6C) == 1.0f &&
                  M2C_FIELD(ef, s8 *, 0x26) == 4 && M2C_FIELD(ef, s8 *, 0x27) == 1, "ef_hit_comn no %d", k);
        }
        port_work_reset(); port_work_limit = 0; port_ef_hit_comn(d, 0, 0, 0, 0);
        CHECK(port_work_used == 0, "ef_hit_comn on an empty pool");
        port_work_limit = 64;

        /* hit_efct_set: kinds 0..3 (3 -> 1) x combo 0..5; counts from particle_num, min 1 once combo >= 3. */
        for (kind = 0; kind < 4; kind++) for (combo = 0; combo < 6; combo++) {
            s32 kk = kind == 3 ? 1 : kind, ok = 1;
            ab.kind = kind; d->combo_cnt = combo; port_work_reset();
            port_hit_efct_set(d, 30, 40);
            for (want = 0, i = 0; i < 3; i++) {
                n = particle_num[kk * 3 + i];
                if (combo >= 3) n = n - combo > 0 ? n - combo : 1;
                CHECK(hit_combo_check(d, kind == 3 ? 1 : kind, i) == n, "hit_combo_check %d/%d/%d", kind, combo, i);
                for (j = 0; j < n; j++, want++) {
                    ef = &port_work_pool[want];
                    ok &= ef->unk_020 == i && ef->unk_021 == j && ef->move == set02_ef_move && ef->owner == d &&
                          ef->model_id == model_tbl__242[kk] && M2C_FIELD(ef, s8 *, 0x24) == 5 && ef->pos_x == 30 &&
                          ef->vel_x == 30 && ef->pos_y == 40 && ef->vel_y == 40 && ef->scale_x == scale_tbl__243[i] &&
                          M2C_FIELD(ef, f32 *, 0x4C) == scale_tbl__243[i] && ef->disp_flags == 0x440 &&
                          ef->unk_0A8[0] == 0x10 && ef->unk_0A8[3] == 0x10 && ef->unk_0A8[4] == 0;
                }
            }
            CHECK(port_work_used == want && ok, "hit_efct_set kind %d combo %d: %d works, want %d, fields %d",
                  kind, combo, port_work_used, want, ok);
        }
        /* Exhaustion mid-loop: the whole spawn stops at the first NULL. */
        ab.kind = 0; d->combo_cnt = 0; port_work_reset(); port_work_limit = 2; port_hit_efct_set(d, 0, 0);
        CHECK(port_work_used == 2, "hit_efct_set exhaustion: %d", port_work_used);

        /* ef_ikari_set: (0,0..5) then (1,0); +0x42 = wk +0x42 -/+ b by wk +0xAC & 0x8000. */
        for (k = 0; k < 2; k++) {
            setup(10); fx_real = 1; port_work_limit = 64; port_work_reset();
            a->pos_x = 200; a->pos_y = 50; a->dir = 1; M2C_FIELD(a, u16 *, 0xAC) = k ? 0x8001 : 0x7FFF;
            ef_ikari_set(a, 3, 0x40);
            CHECK(port_work_used == 7, "ef_ikari_set works %d", port_work_used);
            for (i = 0; i < 7; i++) {
                ef = &port_work_pool[i];
                CHECK(ef->unk_020 == (i == 6) && ef->unk_021 == (i == 6 ? 0 : i) && ef->move == ef_ikari_move &&
                      ef->model_id == set06_mdl_tbl[i == 6] && ef->vel_x == 3 && ef->vel_y == 0x40 && ef->pos_x == 203 &&
                      ef->pos_y == (k ? 50 - 0x40 : 50 + 0x40) && ef->dir == 1 && ef->scale_x == 1.0f &&
                      M2C_FIELD(ef, s16 *, 0xAC) == 0 && ef->disp_flags == 0x440, "ef_ikari_set flip %d part %d", k, i);
            }
        }
        port_work_reset(); port_work_limit = 3; ef_ikari_set(a, 0, 0);
        CHECK(port_work_used == 3, "ef_ikari_set exhaustion: %d", port_work_used);
        port_work_limit = 64; fx_real = 0;
    }

    /* Session 57p: one live logging task in every chain exposes both order and omissions. */
    {
        static const u8 gates[][3] = {
            {0, 0, 0}, {0, 0x80, 0}, {0, 0, 0xFF}, {0, 1, 1},
            {0x80, 0, 0}, {1, 1, 1}
        };
        static const s32 normal[] = {1, 4, 7, 0, 3, 2, 5, 6};
        static const s32 player_gated[] = {0, 3, 2, 5, 6};
        static const s32 sys_gated[] = {2, 5, 6};
        PLW *tasks[10];
        s32 c, k, i, n, ok;
        port_work_reset();
        for (c = 0; c < 10; c++) {
            tasks[c] = Pull_work(0, c, 1);
            tasks[c]->move = mv_log;
        }
        for (k = 0; k < (s32)(sizeof(gates) / sizeof(gates[0])); k++) {
            const s32 *want = gates[k][0] ? sys_gated :
                (gates[k][1] | gates[k][2]) ? player_gated : normal;
            n = gates[k][0] ? 3 : (gates[k][1] | gates[k][2]) ? 5 : 8;
            mv_n = 0;
            port_game_move_chains(gates[k][0], gates[k][1], gates[k][2]);
            ok = mv_n == n;
            for (i = 0; i < n; i++) ok &= mv_seen[i] == tasks[want[i]];
            CHECK(ok, "game chains path %d order/count (%d)", k, mv_n);
            for (c = 0; c < 10; c++) {
                s32 seen = 0, expected = 0;
                for (i = 0; i < mv_n; i++) seen += mv_seen[i] == tasks[c];
                for (i = 0; i < n; i++) expected += want[i] == c;
                CHECK(seen == expected, "game chains path %d chain %d visits %d expected %d", k, c, seen, expected);
            }
            CHECK(port_work_live == 10, "game chains path %d preserves skipped tasks", k);
        }
        /* Generic helper still includes 8/9 and uses ascending order. */
        mv_n = 0; port_work_step(); ok = mv_n == 10;
        for (c = 0; c < 10; c++) ok &= mv_seen[c] == tasks[c];
        CHECK(ok, "generic work step remains ascending 0..9");
        port_work_reset();
    }

    /* Work chains (Session 53c): link order per Pull_work_jmp__111 kind, Push_work unlink/free FIFO, Work_move. */
    {
        PLW *w0, *w1, *w2, *w3, *w4, *x;
        s32 i, ok;
        port_work_reset();
        w0 = Pull_work(0, 4, 1); w1 = Pull_work(0, 4, 1); w2 = Pull_work(0, 4, 0);       /* end, end, top */
        w3 = port_pull_work_at(w0, 4, 2); w4 = port_pull_work_at(w2, 4, 3);              /* after w0, before w2 */
        {
            PLW *want[5]; want[0] = w4; want[1] = w2; want[2] = w0; want[3] = w3; want[4] = w1;
            for (ok = 1, i = 0, x = port_work_chain_top[4]; i < 5; i++, x = port_work_next(x)) ok &= x == want[i];
            ok &= x == NULL && port_work_chain_end[4] == w1 && port_work_prev(w4) == NULL && port_work_prev(w3) == w0 &&
                  port_work_prev(w1) == w3;
            CHECK(ok && port_work_chain_ctr[4] == 5 && port_work_live == 5 && w0->chain_id == 4, "chain link order");
        }
        mv_n = 0; w4->move = w2->move = w0->move = w3->move = w1->move = mv_log; port_work_step();
        CHECK(mv_n == 5 && mv_seen[0] == w4 && mv_seen[2] == w0 && mv_seen[4] == w1, "Work_move order (%d)", mv_n);
        /* A move routine that frees itself: the walk still reaches the rest (+0x0C kept). */
        w2->move = w3->move = mv_free; mv_n = 0; Work_move(4);
        CHECK(mv_n == 5 && port_work_live == 3 && port_work_chain_ctr[4] == 3 && port_work_chain_top[4] == w4 &&
              port_work_next(w4) == w0 && port_work_next(w0) == w1 && port_work_prev(w1) == w0,
              "Push_work during Work_move: %d moves, %d live", mv_n, port_work_live);
        Push_work(w4); Push_work(w1);
        CHECK(port_work_chain_top[4] == w0 && port_work_chain_end[4] == w0 && port_work_live == 1, "unlink top/end");
        /* FIFO free list: freed works come back only after the untouched rest of the pool. */
        for (ok = 1, i = 5; i < 64; i++) ok &= Pull_work(0, 2, 1) == &port_work_pool[i];
        x = Pull_work(0, 2, 1);
        CHECK(ok && x == w2 && Pull_work(0, 2, 1) == w3 && Pull_work(0, 2, 1) == w4 && Pull_work(0, 2, 1) == w1 &&
              Pull_work(0, 2, 1) == NULL && port_work_live == 64, "free list reuse order");
        Work_chain_init(2);
        CHECK(port_work_live == 1 && port_work_chain_ctr[2] == 0 && port_work_chain_top[2] == NULL &&
              port_work_chain_end[2] == NULL && Pull_work(0, 2, 0) != NULL, "Work_chain_init frees the chain");
        Work_chain_init(4);
        CHECK(port_work_live == 1 && port_work_chain_top[4] == NULL, "pool count after free: %d", port_work_live);
        port_work_reset();
    }

    { /* motion_float_liner (0x1A29F0): keys {val, time} */
        extern f32 motion_float_liner(s16 *tbl, s32 t, s32 n);
        static s16 k[] = {10, 0, 30, 4, -2, 8};
        CHECK(motion_float_liner(k, -1, 3) == 10.0f && motion_float_liner(k, 0, 3) == 10.0f &&
              motion_float_liner(k, 2, 3) == 20.0f && motion_float_liner(k, 6, 3) == 14.0f &&
              motion_float_liner(k, 8, 3) == -2.0f && motion_float_liner(k, 99, 3) == -2.0f, "motion_float_liner keys");
    }

    { /* type01_move (0x2C56F0): keyframe pointers at 0x3F1530/38/40 point into the ELF */
        extern void type01_move_002C56F0(PLW *wk);
        extern f32 motion_float_liner(s16 *tbl, s32 t, s32 n);
        u32 ptr[6];
        s16 **tb[3] = {mot_dataX_tbl, mot_dataY_tbl, mot_dataA_tbl};
        s32 j, ok = elf_read(elf, 0x3F1530, ptr, 24), steps = 0;
        for (j = 0; ok && j < 6; j++) {
            s32 n = (j / 2 == 2 ? set06_alp_cnt : set06_scl_cnt)[j % 2];
            ok = n > 0 && n <= 32 && elf_read(elf, ptr[j], mot_keys[j], n * 4);
            tb[j / 2][j % 2] = mot_keys[j];
        }
        CHECK(ok, "type01 tables: ptr %08X cnt %d/%d time %d", ptr[1], set06_scl_cnt[1], set06_alp_cnt[1], set06_time_tbl[1]);
        if (ok) {
            PLW *ef;
            port_work_reset();
            ef = Pull_work(0, 3, 1);
            M2C_FIELD(ef, s8 *, 0x20) = 1;
            M2C_FIELD(ef, s16 *, 0x1E) = 2;
            ef->move = ef_ikari_move;
            type01_move_002C56F0(ef); /* state 0 -> 1 -> 2 with wait 0: runs frame 0 */
            CHECK(M2C_FIELD(ef, s8 *, 0x04) == 2 && M2C_FIELD(ef, s16 *, 0x1C) == 1 &&
                  M2C_FIELD(ef, f32 *, 0x48) == motion_float_liner(mot_dataX_tbl[1], 0, set06_scl_cnt[1]) / 16.0f &&
                  M2C_FIELD(ef, f32 *, 0x64) == M2C_FIELD(ef, f32 *, 0x6C), "type01 first frame");
            while (port_work_live && steps < 1000) { port_work_step(); steps++; }
            CHECK(port_work_live == 0 && steps == set06_time_tbl[1] + 1, "type01 lifetime %d frames (time %d)",
                  steps, set06_time_tbl[1]);
            /* type00 (+0x20 == 0, +0x21 = 4): waits init_time_tbl__62[1] frames, then runs set06_time_tbl[0] + 1 */
            ef = Pull_work(0, 3, 1);
            M2C_FIELD(ef, s8 *, 0x21) = 4;
            ef->move = ef_ikari_move;
            port_work_step();
            CHECK(M2C_FIELD(ef, u16 *, 0xAC) == init_ang_tbl__63[4] && M2C_FIELD(ef, s8 *, 0x04) == 1 &&
                  M2C_FIELD(ef, s16 *, 0x1E) == init_time_tbl__62[1] - 1, "type00 init: ang %X wait %d",
                  M2C_FIELD(ef, u16 *, 0xAC), M2C_FIELD(ef, s16 *, 0x1E));
            for (steps = 1; port_work_live && steps < 1000; steps++) port_work_step();
            CHECK(port_work_live == 0 && steps == init_time_tbl__62[1] + set06_time_tbl[0] + 2,
                  "type00 lifetime %d (wait %d time %d)", steps, init_time_tbl__62[1], set06_time_tbl[0]);
            port_work_reset();
        }
    }

    { /* set02_ef_move (0x2C2A00): init from Rnd + particle_data, then fly; screen_in_ck == 0 frees it next step */
        PLW *ef;
        s32 k, steps;
        hole_allowed = "Rnd";
        CHECK(particle_data[0][0] > 0.0f && particle_data[0][0] < 64.0f, "particle_data[0][0] %f", particle_data[0][0]);
        for (k = 0; k < 2; k++) {
            setup(10); port_work_reset(); scr_in = 1;
            M2C_FIELD(a, u8 *, 0x18B) = 0x10; M2C_FIELD(a, u8 *, 0x1B6) = k;
            ef = Pull_work(0, 3, 1); ef->owner = a; ef->move = set02_ef_move;
            M2C_FIELD(ef, s8 *, 0x20) = 1; ef->pos_x = 100; ef->vel_x = 100; ef->vel_y = 40;
            rnd_seq[0] = 5; rnd_seq[1] = 7; rnd_seq[2] = 0x1234; rnd_i = 0; rnd_n = 3;
            port_work_step();
            CHECK(M2C_FIELD(ef, s8 *, 0x04) == 1 && M2C_FIELD(ef, s8 *, 0x02) == 1 &&
                  M2C_FIELD(ef, f32 *, 0x54) == particle_data[1][0] + 2.0f &&
                  M2C_FIELD(ef, f32 *, 0x70) == particle_data[1][1] / 10.0f * 1.0f + particle_data[1][1] &&
                  M2C_FIELD(ef, u16 *, 0xAC) == (u16)(0x1234 - (0x1000 - 0x1000)) && M2C_FIELD(ef, u8 *, 0xA4) == k,
                  "set02_ef_move init side %d: spd %f ang %X", k, M2C_FIELD(ef, f32 *, 0x54), M2C_FIELD(ef, u16 *, 0xAC));
            port_work_step();
            CHECK(M2C_FIELD(ef, s16 *, 0x1C) == 1 &&
                  ef->pos_x == (k ? 100 - (s32)(particle_data[1][0] + 2.0f) : 100 + (s32)(particle_data[1][0] + 2.0f)),
                  "set02_ef_move first fly side %d: x %d", k, ef->pos_x);
            for (steps = 2; port_work_live && steps < 1000; steps++) port_work_step();
            CHECK(port_work_live == 0 && steps < 1000, "set02_ef_move lifetime side %d: %d", k, steps);
        }
        port_work_reset(); scr_in = 0; rnd_i = rnd_n = 0;
        ef = Pull_work(0, 3, 1); ef->owner = a; ef->move = set02_ef_move;
        port_work_step(); port_work_step();
        CHECK(M2C_FIELD(ef, s8 *, 0x04) == 2 && M2C_FIELD(ef, s8 *, 0x02) == 0 && port_work_live == 1,
              "set02_ef_move off screen: state %d", M2C_FIELD(ef, s8 *, 0x04));
        port_work_step();
        CHECK(port_work_live == 0, "set02_ef_move off screen not freed");
        scr_in = 1; port_work_reset(); hole_allowed = NULL;
    }

    { /* screen_in_ck 0x19FB80: hand-set camera, all edges and inclusive boundaries. */
        PLW w;
        s32 edge, delta;
        memset(&w, 0, sizeof(w)); memset(scroll_work, 0, 0xAC);
        *(s16 *)&scroll_work[0x06] = -100;
        *(s16 *)&scroll_work[0x0A] = -80;
        *(s16 *)&scroll_work[0x34] = -20;
        *(s16 *)&scroll_work[0x36] = 300;
        *(s16 *)&scroll_work[0x38] = 300;
        *(s16 *)&scroll_work[0x3A] = -300;
        M2C_FIELD(&w, u8 *, 0xAA) = 201; M2C_FIELD(&w, u8 *, 0xAB) = 202;
        M2C_FIELD(&w, u8 *, 0xA8) = 203; M2C_FIELD(&w, u8 *, 0xA9) = 204;
        M2C_FIELD(&w, s16 *, 0x3E) = 0; M2C_FIELD(&w, s16 *, 0x42) = -60;
        CHECK(port_screen_in_ck(&w) == 1, "screen_in_ck on screen (unsigned extents)");
        for (edge = 0; edge < 4; edge++) for (delta = 0; delta <= 1; delta++) {
            M2C_FIELD(&w, s16 *, 0x3E) = 0; M2C_FIELD(&w, s16 *, 0x42) = -60;
            if (edge == 0) M2C_FIELD(&w, s16 *, 0x3E) = -120 - 201 - delta;
            if (edge == 1) M2C_FIELD(&w, s16 *, 0x3E) = 200 + 202 + delta;
            if (edge == 2) M2C_FIELD(&w, s16 *, 0x42) = 444 - 203 + delta;
            if (edge == 3) M2C_FIELD(&w, s16 *, 0x42) = -380 + 204 - delta;
            CHECK(port_screen_in_ck(&w) == !delta, "screen_in_ck edge %d outside %d", edge, delta);
        }
    }

    /* Countdown oracle expressed by incoming phase classes, independent of the
       implementation's decrement-and-branch. Compare the entire SYS, including
       sentinel bytes, to catch any write outside +0x124/+0x125/+0x126. */
    {
        static const unsigned reloads[] = {0, 1, 2, 127, 128, 255};
        unsigned r, count, phase;
        for (r = 0; r < sizeof(reloads)/sizeof(reloads[0]); ++r) {
            int ok = 1;
            for (count = 0; count < 256; ++count) {
                for (phase = 0; phase < 256; ++phase) {
                    SYS actual, expected;
                    memset(&actual, 0xA5, sizeof(actual));
                    actual.unk_03B[0xE9] = (s8)(count ^ phase);
                    actual.unk_125 = (s8)count;
                    actual.unk_126[0] = (s8)phase;
                    actual.unk_126[1] = (s8)reloads[r];
                    memcpy(&expected, &actual, sizeof(expected));
                    expected.unk_03B[0xE9] = count != 0 && phase != 1;
                    if (count != 0) {
                        expected.unk_125 = (s8)(count - (phase == 1));
                        expected.unk_126[0] = (s8)(phase == 1 ? reloads[r] :
                                                            (phase + 255) % 256);
                    }
                    port_game_move_countdown(&actual);
                    if (memcmp(&actual, &expected, sizeof(actual)) != 0) {
                        if (ok) fprintf(stderr, "countdown mismatch count=%u phase=%u reload=%u\n",
                                        count, phase, reloads[r]);
                        ok = 0;
                    }
                }
            }
            CHECK(ok, "countdown exhaustive count/phase reload=%u", reloads[r]);
        }
        /* Repeated ticks exercise expiry/reload, last-count expiry and disabled
           preservation; a separate fixture covers 0 -> 255 underflow. */
        {
            SYS state;
            static const unsigned want[][3] = {
                {0, 1, 2}, {1, 1, 1}, {0, 0, 2}, {0, 0, 2}
            };
            unsigned tick;
            memset(&state, 0, sizeof(state));
            state.unk_125 = 2;
            state.unk_126[0] = 1;
            state.unk_126[1] = 2;
            for (tick = 0; tick < 4; ++tick) {
                port_game_move_countdown(&state);
                CHECK((u8)state.unk_03B[0xE9] == want[tick][0] &&
                      (u8)state.unk_125 == want[tick][1] &&
                      (u8)state.unk_126[0] == want[tick][2] && state.unk_126[1] == 2,
                      "countdown repeated tick %u", tick);
            }
            state.unk_125 = 1;
            state.unk_126[0] = 0;
            for (tick = 0; tick < 256; ++tick) port_game_move_countdown(&state);
            CHECK(state.unk_03B[0xE9] == 0 && state.unk_125 == 0 &&
                  state.unk_126[0] == 2, "countdown zero phase expires after 256 ticks");
        }
    }
    port_test_scheduler_contract(&checks, &fails);
    port_test_serifu_real(&checks, &fails);
    if (!elf_read(elf, 0x394370, status_col_tbl, 0x38)) { printf("slice_dm: cannot read status_col_tbl\n"); return 2; }
    port_test_plt(&checks, &fails);
    printf("slice_dm: %d/%d checks passed (sizeof(PLW) host 0x%X, PS2 0x5D0)\n", checks - fails, checks, (unsigned)sizeof(PLW));
    return fails != 0;
}
