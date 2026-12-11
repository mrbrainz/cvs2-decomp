/* PSP headless cold-boot & HWM profiling runner (clang o32, P13/P14). */
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "plw.h"
#include "port_gfx.h"
#include "port_guest_main.h"
#include "port_pad.h"
#include "psp_crash.h"
#include "psp_entry.h"
#include "psp_fpu.h"
#include "psp_disc.h"
#include "psp_mem.h"
#include "psp_vol.h"
#include "psp_memprofile.h"
#include "psp_settings.h"
#include "psp_1p.h"
#include "psp_staff.h"
#include "psp_parity.h"
#include "psp_gpu_bridge.h"
#include "psp_snd_bridge.h"
#include "psp_pad.h"
#include "psp_vblank.h"
#include "psp_platform.h"
#include "psp_power.h"
#include "psp_saveui.h"
#include "psp_prof.h"

#ifdef CVS2_PSP_HOTPROF
void psp_hot_dump(void);
#endif

unsigned char SystemWork[0x204] __attribute__((aligned(16)));
SYS *Sys = (SYS *)SystemWork;
u16 Psw[0x50 / 2];

int port_psp_fast_boot;

extern const char *const port_data_unresolved[];
int port_guest_image_init(const char *elf_path);
void demo_wait00(void);
extern void (*demo_wait_jmp__145[])();
void port_pad_set_keys(int port, unsigned buttons);
void port_snd_pump(void);

extern s8 stage_type;

static unsigned frame, frame_limit = 800;
static int title_entry, past_title, live_mode;
static jmp_buf exit_jmp;

#define MAX_HOLES 512
static struct { const char *name; unsigned first, calls; } holes[MAX_HOLES];
static int nholes;

int port_asm_hole(const char *name) {
    int i;
    for (i = 0; i < nholes; i++)
        if (holes[i].name == name || !strcmp(holes[i].name, name)) {
            holes[i].calls++;
            return 0;
        }
    if (nholes < MAX_HOLES) {
        holes[nholes].name = name;
        holes[nholes].first = frame;
        holes[nholes].calls = 1;
        nholes++;
    }
    printf("[boot] frame %u hole %s\n", frame, name);
    return 0;
}

static uint64_t fnv(const void *p, size_t n) {
    const unsigned char *b = p;
    uint64_t h = 14695981039346656037ull;
    size_t i;
    for (i = 0; i < n; i++) {
        h ^= b[i];
        h *= 1099511628211ull;
    }
    return h;
}

static void wait_vblank(void) { psp_plat_wait_vblank(); }

static void finish(void) {
    int i;
    if (live_mode) {
        psp_gu_2d_close_list();
        psp_saveui_flush(wait_vblank);
        uint32_t draws = 0, tex_up = 0, flips = 0;
        psp_gpu_bridge_stats(&draws, &tex_up, &flips);
        printf("[gpu] draws=%u tex_uploads=%u flips=%u\n", draws, tex_up, flips);
        psp_snd_bridge_shutdown();
        psp_gpu_bridge_shutdown();
    }
    {
        char p[224];
        snprintf(p, sizeof p, "%s/cvs2_pad.txt", psp_game_dir());
        psp_pad_log_write(p);
    }
    psp_parity_finish();
    psp_mem_hwm_report("final", 1);
    printf("[boot] stopped at frame %u (%s); %d holes reached:\n",
           frame, title_entry ? "title entry" : "frame limit", nholes);
    for (i = 0; i < nholes; i++)
        printf("[boot]   %-32s first frame %u, %u calls\n", holes[i].name, holes[i].first, holes[i].calls);
    longjmp(exit_jmp, 1);
}

static void title_entry_wrapper(void) {
    uint64_t sys = fnv(SystemWork, 0x204), psw = fnv(Psw, 0x50);
    title_entry = 1;
    printf("[boot] frame %u title entry (demo_wait00): Sys %016llx Psw %016llx\n",
           frame, (unsigned long long)sys, (unsigned long long)psw);
    finish();
}

/* Pre-parsed pad script for O(1) per-frame lookup across 4,000+ entry arcade scripts. */
typedef struct { unsigned start, end, mask; unsigned char port; } PadEvt;
static PadEvt *pad_evts;
static unsigned pad_count, pad_cur;

static void parse_pad_str(const char *p) {
    unsigned cap = 0, at, mask, len, port;
    int used;
    while (p && *p) {
        while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r' || *p == ',') p++;
        if (sscanf(p, "%u:%x:%u%n", &at, &mask, &len, &used) != 3) break;
        p += used;
        port = 2;
        if (sscanf(p, ":%u%n", &port, &used) == 1) p += used;
        if (pad_count == cap) {
            cap = cap ? cap * 2 : 128;
            pad_evts = realloc(pad_evts, (size_t)cap * sizeof *pad_evts);
        }
        pad_evts[pad_count].start = at;
        pad_evts[pad_count].end = at + len;
        pad_evts[pad_count].mask = mask;
        pad_evts[pad_count].port = (unsigned char)port;
        pad_count++;
    }
}

static void load_pad_script(void) {
    const char *pf = getenv("PORT_BOOT_PAD_FILE");
    if (pf && *pf) {
        FILE *f = fopen(pf, "rb");
        if (f) {
            long sz;
            fseek(f, 0, SEEK_END);
            sz = ftell(f);
            fseek(f, 0, SEEK_SET);
            if (sz > 0) {
                char *buf = malloc((size_t)sz + 1u);
                if (buf) {
                    size_t got = fread(buf, 1, (size_t)sz, f);
                    buf[got] = 0;
                    parse_pad_str(buf);
                    free(buf);
                }
            }
            fclose(f);
            printf("[boot] loaded %u pad events from %s\n", pad_count, pf);
            return;
        }
    }
    parse_pad_str(getenv("PORT_BOOT_PAD"));
}

static void scripted_pad(void) {
    unsigned f = frame + 1, held[2] = { 0, 0 }, i;
    while (pad_cur < pad_count && pad_evts[pad_cur].end <= f)
        pad_cur++;
    for (i = pad_cur; i < pad_count && pad_evts[i].start <= f; i++) {
        if (f < pad_evts[i].end) {
            unsigned p = pad_evts[i].port;
            if (p == 0 || p > 1) held[0] |= pad_evts[i].mask;
            if (p == 1 || p > 1) held[1] |= pad_evts[i].mask;
        }
    }
    port_pad_set_keys(0, held[0]);
    port_pad_set_keys(1, held[1]);
}

/* P89 HP test aid for arcade/vs mode scripts (from boot_slice.c). */
static int hp_mask(const char *name) {
    const char *e = getenv(name);
    if (!e || !*e || !strcmp(e, "off") || !strcmp(e, "0")) return 0;
    if (!strcmp(e, "p1")) return 1;
    if (!strcmp(e, "p2") || !strcmp(e, "1")) return 2;
    if (!strcmp(e, "both")) return 3;
    return 0;
}

static void test_hp_on_flip(void) {
    static int init, one, full;
    int slot;
    if (!init) {
        init = 1;
        one = hp_mask("PORT_BOOT_ONE_HP");
        full = hp_mask("PORT_BOOT_FULL_HP");
        if (one | full) printf("[boot] test aid: one-hp mask %d, full-hp mask %d\n", one, full);
    }
    if (!(one | full) || SystemWork[0] != 2) return;
    for (slot = 0; slot < 2; slot++) {
        unsigned char *w = (unsigned char *)&player_work[slot];
        int16_t vit, max, want;
        memcpy(&vit, w + 0x144, 2);
        memcpy(&max, w + 0x148, 2);
        if (vit < 0 || max <= 0) continue;
        want = vit;
        if (one & (1 << slot)) want = vit > 1 ? 1 : vit;
        else if ((full & (1 << slot)) && vit < max) want = max;
        if (want != vit) memcpy(w + 0x144, &want, 2);
    }
}

void port_on_guest_init(void) {
    psp_mem_hwm_report("guest_init", 0);
    if (!live_mode && !frame_limit) finish();
}

void port_on_flip(void) {
    test_hp_on_flip();
    psp_parity_on_flip(frame);
}

void port_on_input(void) {
    if (!live_mode)
        port_snd_pump();
    if (pad_count > 0) {
        scripted_pad();
    } else if (live_mode) {
        psp_pad_poll();
        port_pad_set_keys(0, psp_pad_buttons());
        port_pad_set_keys(1, 0);
        if (psp_pad_stretch_toggled())
            psp_gu_2d_set_screen_mode(psp_settings_wide_mode(psp_pad_stretch_mode()));
    } else {
        scripted_pad();
    }
}

/* For cvs2_crash.txt: where the game is, and the deliberate crash or freeze of
 * CRASHTEST=N (THREAD=1: off the main thread) or FREEZETEST=N, at frame N. */
static void crash_tick(void) {
    static unsigned crash_at, freeze_at, last = ~0u;
    unsigned now = (unsigned)(SystemWork[0] << 24 | SystemWork[1] << 16 | (stage_type & 0xFF) << 8) ^
                   (unsigned)((player_work[0].char_id & 0xFF) * 251 + (player_work[1].char_id & 0xFF));
    if (!frame) {
        const char *e;
        if ((e = getenv("CRASHTEST")) != NULL) crash_at = (unsigned)strtoul(e, NULL, 10);
        if ((e = getenv("FREEZETEST")) != NULL) freeze_at = (unsigned)strtoul(e, NULL, 10);
    }
    psp_crash_frame(frame + 1);
    if (now != last) {
        char b[128];
        last = now;
        snprintf(b, sizeof b, "from frame %u: mode %d/%d, stage %d, characters %02x and %02x", frame, SystemWork[0],
                 SystemWork[1], stage_type, player_work[0].char_id & 0xFF, player_work[1].char_id & 0xFF);
        psp_crash_scene(b);
    }
    if (crash_at && frame == crash_at) psp_crash_test(getenv("THREAD") ? 3 : 1);
    if (freeze_at && frame == freeze_at) psp_crash_test(getenv("HOME_EXIT") ? 4 : 2);
}

void port_on_frame(void) {
    static unsigned char prev_sys0 = 0xFF;
    static int logged_fight;
    if (frame == 0 || (frame % 300u) == 0)
        psp_mem_sample_free();
    if (!getenv("PORT_BOOT_STATE_HASH") && !getenv("TWO_PADS"))   /* TWO_PADS: VS scripts (pads/sweep) */
        psp_1p_tick();
    if (Sys->unk_000[0] != prev_sys0) {
        prev_sys0 = Sys->unk_000[0];
        if (prev_sys0 == 2 && !logged_fight) {
            logged_fight = 1;
            psp_mem_hwm_report("fight_enter", 0);
        }
    } else if (frame && (frame % 5000u) == 0) {
        char tag[32];
        snprintf(tag, sizeof tag, "frame_%u", frame);
        psp_mem_hwm_report(tag, 0);
    }
    crash_tick();
    ++frame;
    if (live_mode) psp_power_tick();
    if (live_mode && psp_plat_exit_requested() && !psp_saveui_active()) finish();
    if (frame_limit > 0 && frame >= frame_limit) finish();
}

static void on_atexit(void) {
    printf("[boot] atexit at frame %u\n", frame);
}

static void init_fpu(void) {
    unsigned fcsr;
    __asm__ volatile("cfc1 %0, $31" : "=r"(fcsr));
    /* Clear exception enables/causes (bits 7-17), set RM=1 (toward zero) and FS=1 (denormals->0). */
    fcsr = (fcsr & ~(3u | 0x1F80u | 0x3F000u)) | 1u | (1u << 24);
    __asm__ volatile("ctc1 %0, $31" : : "r"(fcsr));
}

static void load_env(const char *game_dir) {
    char path[256], buf[2048];
    FILE *f;
    snprintf(path, sizeof path, "%s/env.txt", game_dir);
    f = fopen(path, "r");
    if (!f) return;
    while (fgets(buf, sizeof buf, f)) {
        char *eq, *end = buf + strlen(buf);
        while (end > buf && (end[-1] == '\n' || end[-1] == '\r')) *--end = 0;
        if (!buf[0] || buf[0] == '#') continue;
        eq = strchr(buf, '=');
        if (!eq) continue;
        *eq = 0;
        setenv(buf, eq + 1, 1);
    }
    fclose(f);
}

int cvs2_psp_run(void) {
    const char *gd = psp_game_dir();
    const char *elf, *e;
    char def_elf[256], def_disc[256], def_save[256];
    const char *const *u;

    psp_fpu_init();
    psp_plat_init();
    atexit(on_atexit);
    load_env(gd);
    psp_parity_init();

    /* Default to live playable mode unless running headless parity/boot tests. */
    {
        const char *live_env = getenv("LIVE");
        const char *hash_env = getenv("PORT_BOOT_STATE_HASH");
        const char *fr_env = getenv("FRAMES");
        const char *bf_env = getenv("PORT_BOOT_FRAMES");
        int has_frames = (fr_env && *fr_env) || (bf_env && *bf_env);
        int is_headless_run = (hash_env && *hash_env) ||
                              (has_frames && !(live_env && *live_env && *live_env != '0'));
        live_mode = !is_headless_run;
    }

    /* Scripted runs ignore settings.txt unless SETTINGS=1. They log; play logs with log=on, or LOG=1 in env.txt. */
    if (getenv("SETTINGS") || (!getenv("PORT_BOOT_PAD") && !getenv("PORT_BOOT_PAD_FILE") && !getenv("PORT_BOOT_STATE_HASH"))) {
        char sp[256];
        PspSettings s;
        snprintf(sp, sizeof sp, "%s/settings.txt", gd);
        if (psp_settings_load_or_create(&s, sp, NULL) == 0)
            psp_settings_apply(&s);
        psp_1p_init(psp_settings_unlock_all());
        psp_log_start(psp_settings_log_enabled() || getenv("LOG") || !live_mode);
    } else {
        psp_log_start(1);
    }
    psp_crash_run(psp_settings_run_txt());
    psp_crash_prx(psp_settings_crash_prx());
    psp_staff_init(1);
    psp_disc_open();
    load_pad_script();
    psp_mem_profile();
    psp_vol_probe_start();
    psp_prof_init();

    if (live_mode) {
        frame_limit = 0;
        if ((e = getenv("QUIT_AFTER")) != NULL && *e)
            frame_limit = (unsigned)strtoul(e, NULL, 10);
        else if ((e = getenv("FRAMES")) != NULL && *e)
            frame_limit = (unsigned)strtoul(e, NULL, 10);
        else if ((e = getenv("PORT_BOOT_FRAMES")) != NULL && *e)
            frame_limit = (unsigned)strtoul(e, NULL, 10);
        past_title = 1;
    } else {
        if ((e = getenv("FRAMES")) != NULL && *e)
            frame_limit = (unsigned)strtoul(e, NULL, 10);
        else if ((e = getenv("PORT_BOOT_FRAMES")) != NULL && *e)
            frame_limit = (unsigned)strtoul(e, NULL, 10);
        past_title = (e = getenv("PORT_BOOT_PAST_TITLE")) != NULL && *e && *e != '0';
    }

    snprintf(def_elf, sizeof def_elf, "%s/SLUS_202.46", gd);
    snprintf(def_disc, sizeof def_disc, "%s/PS2", gd);
    snprintf(def_save, sizeof def_save, "%s/save", gd);

    elf = getenv("DISC_ELF");
    if (!elf || !*elf) elf = def_elf;
    if (!getenv("PORT_DISC_DIR")) {
        const char *dd = getenv("DISC_DIR");
        if (dd && *dd)
            setenv("PORT_DISC_DIR", dd, 1);
        else if (!port_disc_image())
            setenv("PORT_DISC_DIR", def_disc, 1);
    }
    /* The card files of pad-script and headless runs */
    if (!getenv("PORT_SAVE_DIR")) setenv("PORT_SAVE_DIR", getenv("SAVE_DIR") ? getenv("SAVE_DIR") : def_save, 1);
    if (!getenv("PORT_SAVE_FLOW"))
        setenv("PORT_SAVE_FLOW", live_mode && !getenv("PORT_BOOT_PAD") && !getenv("PORT_BOOT_PAD_FILE") ? "desktop" : "card", 1);

    if (live_mode) {
        unsetenv("PORT_HEADLESS");
        port_gfx_set_headless(0);
        port_psp_fast_boot = 0;
    } else {
        setenv("PORT_HEADLESS", "1", 1);
        port_gfx_set_headless(1);
        port_psp_fast_boot = 1;
    }

    psp_mem_report("before guest_image");
    if (port_guest_image_init(elf) != 0) {
        printf("[boot] failed to load EE data from %s\n", elf);
        return 2;
    }
    for (u = port_data_unresolved; *u; u++)
        printf("[boot] data unresolved %s\n", *u);
    psp_mem_report("after guest_image");

    if (live_mode) {
        const char *c16 = getenv("COLOR16");
        int color16 = (c16 && *c16) ? (*c16 != '0') : psp_settings_color16();
        psp_gpu_bridge_init(color16);
        psp_settings_apply_video();
        if (getenv("WIDESCREEN"))   /* scripted runs draw the 4:3 picture pulled wide, as their baselines */
            psp_gu_2d_set_screen_mode(*getenv("WIDESCREEN") == '1' ? PSP_GU_2D_SCREEN_WIDE : PSP_GU_2D_SCREEN_STRETCH);
        psp_snd_bridge_init(1);
        psp_vblank_init();
    }

    /* Install after port_guest_image_init so relocation does not overwrite it. */
    if (!past_title)
        demo_wait_jmp__145[0] = title_entry_wrapper;

    if (setjmp(exit_jmp) == 0)
        port_guest_main();
#ifdef CVS2_PSP_HOTPROF
    psp_hot_dump();
#endif
    if (live_mode)
        return (psp_mem_oom_total() == 0) ? 0 : 1;
    return ((title_entry || (past_title && frame >= frame_limit)) && psp_mem_oom_total() == 0) ? 0 : 1;
}
