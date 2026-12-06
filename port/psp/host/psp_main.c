/* PSP headless cold-boot runner (clang o32, P13). */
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
#include "psp_entry.h"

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

static unsigned frame, frame_limit = 800;
static int title_entry;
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

static void finish(void) {
    int i;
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

static void scripted_pad(void) {
    const char *p = getenv("PORT_BOOT_PAD");
    unsigned held[2] = { 0, 0 }, at, mask, len, port;
    int used, k;
    while (p && sscanf(p, "%u:%x:%u%n", &at, &mask, &len, &used) == 3) {
        p += used;
        port = 2;
        if (sscanf(p, ":%u%n", &port, &used) == 1) p += used;
        if (frame + 1 >= at && frame + 1 < at + len)
            for (k = 0; k < 2; k++)
                if (port > 1 || port == (unsigned)k) held[k] |= mask;
        if (*p == ',') p++;
    }
    port_pad_set_keys(0, held[0]);
    port_pad_set_keys(1, held[1]);
}

void port_on_guest_init(void) {
    psp_mem_report("guest_init");
    if (!frame_limit) finish();
}

void port_on_flip(void) {}

void port_on_input(void) {
    port_snd_pump();
    scripted_pad();
}

void port_on_frame(void) {
    if (getenv("PORT_BOOT_TRACE")) {
        static unsigned char last[12];
        unsigned char now[12] = {
            Sys->unk_000[0], Sys->unk_000[1], Sys->unk_000[2], Sys->unk_000[3],
            (u8)Psw[0], (u8)(Psw[0] >> 8), (u8)Psw[2], (u8)(Psw[2] >> 8),
            (u8)flpad_root[0].sw, (u8)(flpad_root[0].sw >> 8), (u8)flpad_root[0].state, 0
        };
        if (memcmp(now, last, 12) || (frame % 60) == 0 || frame >= 455) {
            memcpy(last, now, 12);
            printf("[trace] frame %u sys %02x %02x %02x %02x Psw0 %04x Psw2 %04x pad %d %04x\n",
                   frame, now[0], now[1], now[2], now[3], Psw[0], Psw[2], now[10], flpad_root[0].sw);
        }
    }
    ++frame;
    if (frame >= frame_limit) finish();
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

    init_fpu();
    atexit(on_atexit);
    load_env(gd);

    if ((e = getenv("FRAMES")) != NULL && *e)
        frame_limit = (unsigned)strtoul(e, NULL, 10);
    else if ((e = getenv("PORT_BOOT_FRAMES")) != NULL && *e)
        frame_limit = (unsigned)strtoul(e, NULL, 10);

    snprintf(def_elf, sizeof def_elf, "%s/SLUS_202.46", gd);
    snprintf(def_disc, sizeof def_disc, "%s/PS2", gd);
    snprintf(def_save, sizeof def_save, "%s/save", gd);

    elf = getenv("DISC_ELF");
    if (!elf || !*elf) elf = def_elf;
    if (!getenv("PORT_DISC_DIR")) setenv("PORT_DISC_DIR", getenv("DISC_DIR") ? getenv("DISC_DIR") : def_disc, 1);
    if (!getenv("PORT_SAVE_DIR")) setenv("PORT_SAVE_DIR", getenv("SAVE_DIR") ? getenv("SAVE_DIR") : def_save, 1);
    setenv("PORT_HEADLESS", "1", 1);

    port_gfx_set_headless(1);
    port_psp_fast_boot = 1;

    psp_mem_report("before guest_image");
    if (port_guest_image_init(elf) != 0) {
        printf("[boot] failed to load EE data from %s\n", elf);
        return 2;
    }
    for (u = port_data_unresolved; *u; u++)
        printf("[boot] data unresolved %s\n", *u);
    psp_mem_report("after guest_image");

    /* Install after port_guest_image_init so relocation does not overwrite it. */
    if (!getenv("PORT_BOOT_PAST_TITLE"))
        demo_wait_jmp__145[0] = title_entry_wrapper;

    if (setjmp(exit_jmp) == 0)
        port_guest_main();
    return title_entry ? 0 : 1;
}
