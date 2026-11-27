/* P65: native cold boot toward the title entry.
 *
 * Runs the game from its entry on host types: main and CS_System_Init are host stand-ins transcribed from
 * their asm (both live in the library-classed flcreatetexturefrommemory TU: main 0x1450E0, CS_System_Init
 * 0x144F00); everything they call is matched game C (linked from the native TU objects), a port shim, or an
 * INCLUDE_ASM hole. Asm-side data comes from port/tools/data_init.py (initialised from the ELF).
 *
 * Every hole logs its first call with the frame number; PORT_BOOT_STRICT=1 aborts on the first one instead.
 * The run stops when demo_wait00 (the P70 title-entry boundary, 0x2D64B0) is first entered, or after
 * PORT_BOOT_FRAMES frames (default 800). PORT_BOOT_PAD scripts pad 0, PORT_BOOT_TRACE logs mode and pad words,
 * PORT_BOOT_DUMP=file writes the bytes behind the hashes. With a P70 capture as argv[1], the SystemWork and Psw bytes at
 * that boundary are compared with the guest's FNV-1a hashes. */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdint.h>
#include <signal.h>
#ifndef __EMSCRIPTEN__
#include <execinfo.h>
#else
#include <emscripten/stack.h>
#endif
#include <unistd.h>
#include "common.h"
#include "plw.h"
#include "port_pad.h"

/* The guest's size (symbol_addrs.txt), not sizeof(SYS): the struct is partial and the game writes past it. */
unsigned char SystemWork[0x204] __attribute__((aligned(16)));
SYS *Sys = (SYS *)SystemWork;
u16 Psw[0x50 / 2];

/* gp-relative flags and work pointers main / CS_System_Init write (asm-side data) */
extern s32 FukaFlag, RenderEndFlag, OverIntFlag;
extern void *RAM_KEEP_WORK_START, *RAM_FREE_WORK_START, *RAM_NEC_FONT_START, *RAM_COM_EFCT_START;
extern unsigned char acr_frame[], load_w[];
extern const char *const port_data_unresolved[];
#ifdef __EMSCRIPTEN__
void port_guest_image_init(void);
#endif
extern int (*plmalloc)(int);                      /* the allocator pointers flInitialize sets */
extern void (*plfree)(void *);

int flInitialize(void);
int flSetRenderState(int s, uintptr_t value);
int flClear(int mode, unsigned argb);
int flFlip(int mode);
void *flAllocMemory(int size);
int flGetFrame(void *frame);
void mlPADFixedAnalogSelectSwitch(int on);
int Adx_init(void);
void sdInitN(void), sdSoundServerN(void);
void AR_texture_work_start(void), AR_material_work_start(void), AR_model_work_start(void);
void AR_camera_init(void), AR_light_init(void), System_Init(void), CS_ConfDefault(void), CS_TrainInit(void);
void CS_ConfigSet(void), Vib_init(void), Palette_Init(void), Texture_Init(void), Vms_init(void);
void CS_Network_init(void), nwInit_WorkReset(void), CS_InitLoad(void), VBlankInIrq(void), SysTransReset(void);
void Main_Loop(void), begin_render(void), GameTrans(void), SysTrans(void), Reload_set(void), end_render(void);
void LoadTask(void), demo_wait00(void);
extern void (*demo_wait_jmp__145[])();

static unsigned frame;
static int title_entry;

/* PORT_BOOT_PAD="frame:mask:frames[:port],..." holds raw PS2 pad bits (mask in hex), the recomp probe's
   CVS2_PROBE_PAD syntax, so one script drives both: without a port an entry drives both pads. */
void port_pad_set_keys(int port, unsigned buttons);

#ifdef __EMSCRIPTEN__
/* wasm does not trap a NULL pointer: the first 4 KB is the unused far end of the stack, so any byte that changes
   there is a bad write (writes of the value already there, and reads, are not seen; WASM_SAN covers address 0). */
static int low_page_dirty(void) {
    static unsigned char first[0x1000];
    static int have;
    volatile uintptr_t base = 0;
    const volatile unsigned char *p = (const volatile unsigned char *)base;
    unsigned i;
    for (i = 0; i < sizeof first; i++) {
        if (!have) first[i] = p[i];
        else if (p[i] != first[i]) { printf("[boot] frame %u: write below 0x1000 at 0x%X\n", frame, i); return 1; }
    }
    have = 1;
    return 0;
}
#endif

static void scripted_pad(void) {
    const char *p = getenv("PORT_BOOT_PAD");
    unsigned held[2] = { 0, 0 }, at, mask, len, port;
    int used, k;
    while (p && sscanf(p, "%u:%x:%u%n", &at, &mask, &len, &used) == 3) {
        p += used;
        port = 2;
        if (sscanf(p, ":%u%n", &port, &used) == 1) p += used;
        if (frame >= at && frame < at + len)
            for (k = 0; k < 2; k++)
                if (port > 1 || port == (unsigned)k) held[k] |= mask;
        if (*p == ',') p++;
    }
    port_pad_set_keys(0, held[0]);
    port_pad_set_keys(1, held[1]);
}

/* ---- boundary log ---------------------------------------------------------------------------------- */
#define MAX_HOLES 512
static struct { const char *name; unsigned first, calls; } holes[MAX_HOLES];
static int nholes;

int port_asm_hole(const char *name) {
    int i;
    for (i = 0; i < nholes; i++)
        if (holes[i].name == name || !strcmp(holes[i].name, name)) { holes[i].calls++; return 0; }
    if (nholes < MAX_HOLES) { holes[nholes].name = name; holes[nholes].first = frame; holes[nholes].calls = 1; nholes++; }
    printf("[boot] frame %u hole %s\n", frame, name);
    if (getenv("PORT_BOOT_STRICT")) { fflush(stdout); abort(); }
    return 0;
}

static void crash(int sig) {          /* fail visibly: frame, last hole, host backtrace */
    printf("[boot] frame %u: signal %d after %d holes (last %s)\n", frame, sig, nholes, nholes ? holes[nholes - 1].name : "-");
#ifndef __EMSCRIPTEN__                  /* wasm traps raise no signal; node prints the stack */
    void *pcs[32]; int n = backtrace(pcs, 32);
    backtrace_symbols_fd(pcs, n, 1);
#endif
    _exit(3);
}

static void stand_in(const char *name) { printf("[boot] frame %u stand-in %s\n", frame, name); }

/* ---- host stand-ins for the library-classed asm glue -------------------------------------------------- */
static void host_CS_System_Init(void) {          /* 0x144F00, call order and arguments from the asm */
    stand_in("CS_System_Init");
    flGetFrame(acr_frame);
    RAM_KEEP_WORK_START = flAllocMemory(0x80000);
    RAM_FREE_WORK_START = flAllocMemory(0x800000);
    RAM_NEC_FONT_START = flAllocMemory(0xF0000);
    RAM_COM_EFCT_START = flAllocMemory(0x10000);
    flSetRenderState(0x67, 1);
    AR_texture_work_start();
    AR_material_work_start();
    AR_model_work_start();
    AR_camera_init();
    AR_light_init();
    mlPADFixedAnalogSelectSwitch(1);
    System_Init();
    memset(load_w, 0, 0x10);
    CS_ConfDefault();
    CS_TrainInit();
    Sys->unk_000[0x2F] = 1;
    Sys->unk_000[0x27] = 6;
    Sys->unk_031[0] = 1;
    CS_ConfigSet();
    Vib_init();
    Palette_Init();
    Texture_Init();
    Adx_init();
    sdInitN();
    Vms_init();
    CS_Network_init();
    nwInit_WorkReset();
}

#ifdef __EMSCRIPTEN__
/* P130/P149: the attract ranking draws 3D models; their asset parsing (plAMO*, clay) is the native picture work
   (P154) and without it the body reads null model pointers, so the matched draw body is replaced (tools/wasm_fix.py STAND_INS) and counted as a hole. */
void draw_work_model_sub(PLW *wk, s32 mode) {
    (void)wk; (void)mode;
    port_asm_hole("draw_work_model_sub[stand-in]");
}
#endif

/* ---- title-entry boundary --------------------------------------------------------------------------- */
static uint64_t fnv(const void *p, size_t n) {
    const unsigned char *b = p; uint64_t h = 14695981039346656037ull; size_t i;
    for (i = 0; i < n; i++) { h ^= b[i]; h *= 1099511628211ull; }
    return h;
}

static const char *capture_path;

static int fixture_hash(const char *key, uint64_t *out) {
    char line[4096]; FILE *f = fopen(capture_path, "r"); size_t k = strlen(key);
    if (!f) { fprintf(stderr, "boot_slice: cannot open %s\n", capture_path); exit(2); }
    while (fgets(line, sizeof line, f))
        if (!strncmp(line, key, k) && line[k] == '=') { *out = strtoull(line + k + 1, NULL, 16); fclose(f); return 1; }
    fclose(f);
    return 0;
}

static void title_boundary(void) {
    uint64_t sys = fnv(SystemWork, 0x204), psw = fnv(Psw, 0x50), want_sys, want_psw;
    title_entry = 1;
    printf("[boot] frame %u title entry (demo_wait00): Sys %016llx Psw %016llx\n", frame,
           (unsigned long long)sys, (unsigned long long)psw);
    if (getenv("PORT_BOOT_DUMP")) {               /* bytes behind the hashes, same keys as the P70 capture */
        FILE *f = fopen(getenv("PORT_BOOT_DUMP"), "w");
        size_t i;
        if (!f) { perror("boot_slice: PORT_BOOT_DUMP"); exit(2); }
        fputs("sys_hex=", f);
        for (i = 0; i < 0x204; i++) fprintf(f, "%02x", SystemWork[i]);
        fputs("\npsw_hex=", f);
        for (i = 0; i < 0x50; i++) fprintf(f, "%02x", ((unsigned char *)Psw)[i]);
        fputs("\n", f);
        fclose(f);
    }
    if (capture_path) {
        if (!fixture_hash("sys_hash", &want_sys) || !fixture_hash("psw_hash", &want_psw)) {
            fprintf(stderr, "boot_slice: %s has no sys_hash/psw_hash\n", capture_path); exit(2);
        }
        printf("[boot] guest P70 hashes: Sys %016llx %s, Psw %016llx %s\n",
               (unsigned long long)want_sys, sys == want_sys ? "match" : "DIFFER",
               (unsigned long long)want_psw, psw == want_psw ? "match" : "DIFFER");
    }
}

static void title_entry_wrapper(void) { title_boundary(); }

/* PORT_BOOT_TIMING: how long each frame of the loop worked, without flFlip (host monotonic clock) */
static double frame_ms[1024];
static double now_ms(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1e3 + t.tv_nsec / 1e6;
}
static int by_value(const void *a, const void *b) {
    double d = *(const double *)a - *(const double *)b;
    return d < 0 ? -1 : d > 0;
}
static void report_timing(unsigned n) {
    double total = 0;
    unsigned k;
    if (!n) return;
    for (k = 0; k < n; k++) total += frame_ms[k];
    qsort(frame_ms, n, sizeof *frame_ms, by_value);
    printf("[boot] timing: %u frames, %.2f ms total, ms of work a frame median %.4f p95 %.4f p99 %.4f max %.3f\n", n, total,
           frame_ms[n / 2], frame_ms[n * 95 / 100], frame_ms[n * 99 / 100], frame_ms[n - 1]);
}

int main(int argc, char **argv) {
    unsigned limit = getenv("PORT_BOOT_FRAMES") ? (unsigned)atoi(getenv("PORT_BOOT_FRAMES")) : 800;
    const char *const *u;
    int i, timing = getenv("PORT_BOOT_TIMING") != NULL;
    unsigned timed = 0;
    if (argc > 2) { fputs("usage: boot_slice [P70 capture]\n", stderr); return 2; }
    setvbuf(stdout, NULL, _IONBF, 0);
    signal(SIGSEGV, crash); signal(SIGBUS, crash);
    capture_path = argc == 2 ? argv[1] : NULL;
#ifdef __EMSCRIPTEN__
    port_guest_image_init();                      /* function pointers in the asm-side data (guest_image.py) */
#endif
    for (u = port_data_unresolved; *u; u++) printf("[boot] data unresolved %s\n", *u);
    /* demo_wait's first state is the P70 boundary: stop before its body runs */
    demo_wait_jmp__145[0] = title_entry_wrapper;

    stand_in("main");                             /* 0x1450E0 */
    while (!flInitialize()) {}                    /* guest: flInitialize(0x280, 0x1E0) until non-zero */
    flSetRenderState(0x14, 0);
    mlPADInitialize();                            /* guest: inside flInitialize */
    plmalloc = (int (*)(int))flAllocMemory;       /* flInitialize: plmalloc = flAllocMemory, plfree = free */
    plfree = free;
#ifdef __EMSCRIPTEN__
    low_page_dirty();                             /* baseline, before any game code */
#endif
    host_CS_System_Init();
    CS_InitLoad();
    for (frame = 0; frame < limit && !title_entry; frame++) {
        double began = timing ? now_ms() : 0;
        VBlankInIrq();
        SysTransReset();
        FukaFlag = 0; RenderEndFlag = 0; OverIntFlag = 0;
        Main_Loop();
        if (title_entry) break;
        sdSoundServerN();
        begin_render();
        GameTrans();
        FukaFlag = 1;
        flClear(0, 0);
        SysTrans();
        Reload_set();
        end_render();
        LoadTask();
        if (timing) began -= now_ms();            /* flFlip waits for the next 60 Hz tick: not counted */
        flFlip(0);
        if (timing) began += now_ms();
        scripted_pad();                           /* guest: flFlip reads the pads */
        mlPADGetALL();
        if (timing && timed < sizeof frame_ms / sizeof *frame_ms) frame_ms[timed++] = now_ms() - began;
#ifdef __EMSCRIPTEN__
        if (low_page_dirty()) return 3;
        {   /* a frame that does not give its stack back is a bug that ends in silent corruption */
            static uintptr_t top;
            if (!top) top = emscripten_stack_get_current();
            else if (top != emscripten_stack_get_current()) {
                printf("[boot] frame %u: stack pointer moved by %ld bytes\n", frame, (long)(emscripten_stack_get_current() - top));
                return 3;
            }
        }
#endif
        if (getenv("PORT_BOOT_TRACE")) {          /* mode, auto-load state, pad words */
            static unsigned char last[16];
            unsigned char now[16] = { Sys->unk_000[0], Sys->unk_000[1], Sys->unk_000[2], Sys->unk_000[3],
                (u8)Psw[0], (u8)(Psw[0] >> 8), (u8)Psw[2], (u8)(Psw[2] >> 8), (u8)flpad_root[0].sw, (u8)(flpad_root[0].sw >> 8),
                (u8)flpad_root[0].state };
            if (memcmp(now, last, 16)) {
                memcpy(last, now, 16);
                printf("[trace] frame %u sys %02x %02x %02x %02x Psw0 %04x Psw2 %04x pad state %d sw %04x\n", frame,
                       now[0], now[1], now[2], now[3], Psw[0], Psw[2], now[10], flpad_root[0].sw);
            }
        }
    }
#ifdef __EMSCRIPTEN__
    if (low_page_dirty()) return 3;               /* the title-entry frame leaves the loop early */
#endif
    printf("[boot] stopped at frame %u (%s); %d holes reached:\n", frame, title_entry ? "title entry" : "frame limit", nholes);
    for (i = 0; i < nholes; i++) printf("[boot]   %-32s first frame %u, %u calls\n", holes[i].name, holes[i].first, holes[i].calls);
    if (timing) report_timing(timed);
    return title_entry ? 0 : 1;
}
