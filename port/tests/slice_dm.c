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

void calc_main(PLW *atk, PLW *def);
void dm_set_nml(PLW *wk);
void dm_set_h_back(PLW *wk);
s32 grd_enable_ck(PLW *wk, PLW *atk, ATKBOX *ab);
void dm_rate_set(PLW *wk, s32 kind);
void pl_sleep_set(PLW *wk);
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

static const char *hole_allowed;
static int hole_calls;
int port_asm_hole(const char *name) {
    if (hole_allowed && !strcmp(name, hole_allowed)) { hole_calls++; return 0; }
    fprintf(stderr, "slice_dm: reached INCLUDE_ASM hole %s\n", name);
    abort();
}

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

static int fails, checks;
#define CHECK(c, ...) do { checks++; if (!(c)) { fails++; printf("FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static ATKBOX ab;

/* Neutral fight: P1 hits P2 with ATKBOX level lv, column 16 (normal play), no modifiers. */
static void setup(int lv) {
    PLW *a = &player_work[0], *d = &player_work[1];
    memset(player_work, 0, sizeof(player_work));
    memset(&sys_work, 0, sizeof(sys_work));
    memset(&ab, 0, sizeof(ab));
    vital_total[0] = vital_total[1] = 0;
    dm_calc_flag = 0; dm_buff = 0;
    a->unk_548 = 0; d->unk_548 = 1;
    a->opp = d; d->opp = a;
    a->unk_003 = d->unk_003 = 0xFF;       /* not a shell (at_shl_ck) */
    a->unk_1DD = d->unk_1DD = 16;
    a->unk_15C = d->unk_15C = 1;          /* x1 */
    a->unk_1E9 = d->unk_1E9 = -1;         /* no groove modifier */
    a->unk_001 = d->unk_001 = 0;          /* Ryu */
    a->unk_144 = a->unk_148 = d->unk_144 = d->unk_148 = 14400;
    sys_work.unk_03A = 1;                 /* damage setting x1 */
    sys_work.unk_150 = 1;                 /* announcer voice already done */
    ab.level = lv;
    d->hit_atk = &ab;
}

/* Sequential s16 scaling like the game: dm_buff = dm_buff * n / d (int math, stored s16). */
static s16 sc(s16 v, int n, int d) { return (s16)(v * n / d); }

int main(int argc, char **argv) {
    const char *elf = getenv("PORT_ELF") ? getenv("PORT_ELF") : argc > 1 ? argv[1] : "../disc/SLUS_202.46";
    PLW *a = &player_work[0], *d = &player_work[1];
    int lv, nz = 0;

    if (!elf_read(elf, 0x3C88C0, atck_level_tbl, sizeof(atck_level_tbl))) {
        printf("slice_dm: cannot read atck_level_tbl from %s (set PORT_ELF)\n", elf);
        return 2;
    }
    if (!elf_read(elf, 0x3C7E80, dm_bound_tbl, sizeof(dm_bound_tbl)) ||
        !elf_read(elf, 0x3C7FB0, dm_vector_tbl, sizeof(dm_vector_tbl))) {
        printf("slice_dm: cannot read dm_bound_tbl/dm_vector_tbl from %s\n", elf);
        return 2;
    }

    /* 1. Shadow layout: PS2 offsets used by M2C_FIELD land on the right host fields. */
    CHECK(port_plw_ps2_off(offsetof(PLW, unk_144)) == 0x144, "unk_144 maps to 0x%X", port_plw_ps2_off(offsetof(PLW, unk_144)));
    CHECK(port_plw_ps2_off(offsetof(PLW, hit_atk)) == 0x398, "hit_atk maps to 0x%X", port_plw_ps2_off(offsetof(PLW, hit_atk)));
    CHECK(port_plw_ps2_off(offsetof(PLW, unk_548)) == 0x548, "unk_548 maps to 0x%X", port_plw_ps2_off(offsetof(PLW, unk_548)));

    /* 2. Neutral damage for every ATKBOX level = table column 16 x 100, deducted from vital. */
    for (lv = 0; lv < 128; lv++) {
        s16 base = (s16)(atck_level_tbl[lv * 32 + 16] * 100);
        s16 want = base && base <= 100 ? 100 : base;
        setup(lv);
        calc_main(a, d);
        CHECK(dm_buff == want && vital_buff0[1] == want && d->unk_144 == 14400 - want && vital_total[1] == want,
              "level %d: dm_buff %d vital %d total %d, want %d", lv, dm_buff, d->unk_144, vital_total[1], want);
        if (base) nz++;
    }
    CHECK(nz > 10, "only %d nonzero levels in column 16: wrong table?", nz);

    /* 3. Modifiers on one real level (first with base >= 1000). */
    for (lv = 0; lv < 128 && atck_level_tbl[lv * 32 + 16] < 10; lv++) {}
    {
        s16 b = (s16)(atck_level_tbl[lv * 32 + 16] * 100), want;
        printf("modifier level %d base %d\n", lv, b);

        setup(lv); d->unk_15F = 1; calc_main(a, d);                     /* counter hit */
        CHECK(dm_buff == sc(b, 120, 100), "counter: %d", dm_buff);

        setup(lv); a->unk_15C = 0; calc_main(a, d);                     /* attacker level 0 */
        CHECK(dm_buff == sc(b, 82, 100), "level0: %d", dm_buff);

        setup(lv); a->unk_15C = 3; d->unk_15C = 3; calc_main(a, d);     /* level 3 vs level 3 */
        CHECK(dm_buff == sc(sc(b, 130, 100), 80, 100), "level3v3: %d", dm_buff);

        setup(lv); sys_work.unk_03A = 3; calc_main(a, d);               /* damage setting 3 */
        CHECK(dm_buff == sc(b, 140, 100), "sys3: %d", dm_buff);

        setup(lv); d->unk_144 = 2000; calc_main(a, d);                  /* defender guts <= 15% */
        want = sc(b, 75, 100);
        CHECK(dm_buff == want && d->unk_144 == 2000 - want, "guts: %d vital %d", dm_buff, d->unk_144);

        setup(lv); a->unk_144 = 4000; calc_main(a, d);                  /* attacker <= 30% */
        CHECK(dm_buff == sc(b, 105, 100), "atk guts: %d", dm_buff);

        setup(lv); d->unk_184 = 8; calc_main(a, d);                     /* combo scaling (hit 8) */
        CHECK(dm_buff == sc(b, 21, 24), "scaling: %d", dm_buff);

        setup(lv); a->unk_15A = 1; d->unk_184 = 2; calc_main(a, d);     /* custom combo active */
        CHECK(dm_buff == sc(sc(b, 8, 10), 80, 100), "cc: %d", dm_buff);

        setup(lv); a->unk_1E9 = 0; a->unk_1E2 = 168; calc_main(a, d);   /* group 0 full gauge */
        CHECK(dm_buff == sc(b, 105, 100), "gauge168: %d", dm_buff);

        setup(lv); d->unk_187 = -1; ab.unk_12 = 1; calc_main(a, d);     /* chip on guard */
        want = b / 8 <= 100 ? 100 : b / 8;
        CHECK(dm_buff == want, "chip: %d want %d", dm_buff, want);

        setup(lv); d->unk_187 = -1; ab.unk_12 = 0; calc_main(a, d);     /* no chip flag */
        CHECK(dm_buff == 0 && d->unk_144 == 14400, "no chip: %d", dm_buff);

        setup(lv); sys_work.unk_13B = 1; calc_main(a, d);               /* damage disabled */
        CHECK(d->unk_144 == 14400 && dm_calc_flag == 0, "disabled: vital %d", d->unk_144);

        setup(lv); sys_work.unk_132[1] = 3; calc_main(a, d);            /* training: no vital loss */
        CHECK(d->unk_144 == 14400 && vital_total[1] == b, "training: vital %d total %d", d->unk_144, vital_total[1]);

        /* 4. Announcer path reaches the na_check asm hole (allowed, returns 0). */
        setup(lv); sys_work.unk_150 = 0; d->unk_148 = 1000; d->unk_144 = 14400;
        hole_allowed = "na_check"; hole_calls = 0;
        calc_main(a, d);
        CHECK(hole_calls == 1 && sys_work.unk_150 == 300, "na_check calls %d, unk_150 %d", hole_calls, sys_work.unk_150);

        /* 5. KO: calc_die_set writes through M2C_FIELD(def, s16 *, 0x146), then dm_calc_die (asm hole). */
        setup(lv); d->unk_144 = 1; d->unk_18E = 0;
        hole_allowed = "dm_calc_die"; hole_calls = 0;
        calc_main(a, d);
        CHECK(hole_calls == 1, "dm_calc_die calls %d", hole_calls);
        CHECK(d->unk_144 == -1 && *(s16 *)d->unk_146 == -1 && d->unk_004 == 1 && d->unk_005 == 1,
              "KO: vital %d unk_146 %d state %d/%d", d->unk_144, *(s16 *)d->unk_146, d->unk_004, d->unk_005);
        CHECK(d->unk_148 == 14400, "KO write leaked into unk_148 (%d)", d->unk_148);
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
            ab.dm_kind = rt[i].kind; d->unk_1B7 = rt[i].crouch; d->unk_188 = 1;
            dm_set_nml(d);
            CHECK(d->unk_187 == rt[i].want, "reaction case %d: %d want %d", i, d->unk_187, rt[i].want);
        }
        /* dm_set_h_back: counter hit turns strength 0/1/2 into 0x22/0x23/0x24; opponent unk_157 forces 0x20/0. */
        setup(1); d->unk_188 = 1; d->unk_15F = 1; dm_set_h_back(d);
        CHECK((u8)d->unk_188 == 0x23, "h_back counter: 0x%X", (u8)d->unk_188);
        setup(1); d->unk_188 = 2; a->unk_157 = 1; dm_set_h_back(d);
        CHECK((u8)d->unk_188 == 0x20, "h_back opp 157: 0x%X", (u8)d->unk_188);
        setup(1); d->unk_188 = 5; d->unk_15F = 1; dm_set_h_back(d);
        CHECK((u8)d->unk_188 == 5, "h_back >= 3 kept: 0x%X", (u8)d->unk_188);
    }

    /* 7. Guard (grd_enable_ck): frame attr 0 needs holding back (lever2 bit 8) in a guardable state. */
    {
        PL_FRAME fr;
        memset(&fr, 0, sizeof(fr));
#define GSETUP(attr) do { setup(1); fr.unk_0D = (attr); d->frame = &fr; d->unk_157 = 1; d->unk_1CF = 1; \
        d->unk_187 = -1; d->unk_1ED = 1; a->unk_157 = 1; auto_grd_timer[0] = auto_grd_timer[1] = 0; } while (0)
        GSETUP(0); d->lever2 = 8;
        CHECK(grd_enable_ck(d, a, &ab) == 1, "guard back");
        GSETUP(0); d->lever2 = 4;
        CHECK(grd_enable_ck(d, a, &ab) == 0, "guard fwd");
        GSETUP(0); d->lever2 = 8; ab.kind = 2;
        CHECK(grd_enable_ck(d, a, &ab) == 0, "guard kind 2");
        GSETUP(0); d->lever2 = 8; d->unk_1A2 = 1;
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
        GSETUP(-1); d->unk_157 = 0; d->unk_1CF = 0; d->unk_1D0 = 0; d->unk_0AF = 1;
        sys_work.unk_12E[1] = 8; ab.unk_15 = 1;
        hole_allowed = "pl_char_set"; hole_calls = 0;
        CHECK(grd_enable_ck(d, a, &ab) == 1 && d->unk_1B7 == 1 && hole_calls == 1 && auto_grd_timer[1] == 1,
              "auto guard: 1B7 %d calls %d", d->unk_1B7, hole_calls);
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
                setup(1); d->unk_18B = k; d->unk_185 = 1;
                dm_rate_set(d, kind);
                CHECK(d->vel_x == dm_vector_tbl[r][0] && d->acc_x == dm_vector_tbl[r][1] &&
                      d->vel_y == dm_vector_tbl[r][2] && d->acc_y == dm_vector_tbl[r][3], "rate %d/%d", k, kind);
                d->unk_185 = 0;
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
        CHECK(d->unk_004 == 1 && d->unk_005 == 6 && d->unk_006 == 0 && d->step == 0 && d->unk_1D4[0] == 1 && hole_calls == 1,
              "sleep: %d/%d/%d step %d 1D4 %d calls %d", d->unk_004, d->unk_005, d->unk_006, d->step, d->unk_1D4[0], hole_calls);
        CHECK(o->unk_004 == 0 && o->unk_005 == 0, "sleep wrote the other PLW");
        hole_allowed = NULL;
    }

    printf("slice_dm: %d/%d checks passed (sizeof(PLW) host 0x%X, PS2 0x5D0)\n", checks - fails, checks, (unsigned)sizeof(PLW));
    return fails != 0;
}
