/* P65: native cold boot toward the title entry.
 *
 * Runs the game from its entry on host types: main and CS_System_Init are host stand-ins transcribed from
 * their asm (both live in the library-classed flcreatetexturefrommemory TU: main 0x1450E0, CS_System_Init
 * 0x144F00); everything they call is matched game C (linked from the native TU objects), a port shim, or an
 * INCLUDE_ASM hole. Asm-side data comes from port/tools/data_init.py (initialised from the ELF).
 *
 * Every hole logs its first call with the frame number; PORT_BOOT_STRICT=1 aborts on the first one instead.
 * The run stops when demo_wait00 (the P70 title-entry boundary, 0x2D64B0) is first entered, or after
 * PORT_BOOT_FRAMES frames (default 800). With a P70 capture as argv[1], the SystemWork and Psw bytes at
 * that boundary are compared with the guest's FNV-1a hashes. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <signal.h>
#ifndef __EMSCRIPTEN__
#include <execinfo.h>
#endif
#include <unistd.h>
#include "common.h"
#include "plw.h"

SYS SystemWork;
SYS *Sys = &SystemWork;
u16 Psw[0x50 / 2];

/* gp-relative flags and work pointers main / CS_System_Init write (asm-side data) */
extern s32 FukaFlag, RenderEndFlag, OverIntFlag;
extern void *RAM_KEEP_WORK_START, *RAM_FREE_WORK_START, *RAM_NEC_FONT_START, *RAM_COM_EFCT_START;
extern unsigned char acr_frame[], load_w[];
extern const char *const port_data_unresolved[];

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

/* ---- title-entry boundary --------------------------------------------------------------------------- */
static uint64_t fnv(const void *p, size_t n) {
    const unsigned char *b = p; uint64_t h = 1469598103934665603ull; size_t i;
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
    uint64_t sys = fnv(&SystemWork, 0x204), psw = fnv(Psw, 0x50), want_sys, want_psw;
    title_entry = 1;
    printf("[boot] frame %u title entry (demo_wait00): Sys %016llx Psw %016llx\n", frame,
           (unsigned long long)sys, (unsigned long long)psw);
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

int main(int argc, char **argv) {
    unsigned limit = getenv("PORT_BOOT_FRAMES") ? (unsigned)atoi(getenv("PORT_BOOT_FRAMES")) : 800;
    const char *const *u;
    int i;
    if (argc > 2) { fputs("usage: boot_slice [P70 capture]\n", stderr); return 2; }
    setvbuf(stdout, NULL, _IONBF, 0);
    signal(SIGSEGV, crash); signal(SIGBUS, crash);
    capture_path = argc == 2 ? argv[1] : NULL;
    for (u = port_data_unresolved; *u; u++) printf("[boot] data unresolved %s\n", *u);
    /* demo_wait's first state is the P70 boundary: stop before its body runs */
    demo_wait_jmp__145[0] = title_entry_wrapper;

    stand_in("main");                             /* 0x1450E0 */
    while (!flInitialize()) {}                    /* guest: flInitialize(0x280, 0x1E0) until non-zero */
    flSetRenderState(0x14, 0);
    host_CS_System_Init();
    CS_InitLoad();
    for (frame = 0; frame < limit && !title_entry; frame++) {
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
        flFlip(0);
    }
    printf("[boot] stopped at frame %u (%s); %d holes reached:\n", frame, title_entry ? "title entry" : "frame limit", nholes);
    for (i = 0; i < nholes; i++) printf("[boot]   %-32s first frame %u, %u calls\n", holes[i].name, holes[i].first, holes[i].calls);
    return title_entry ? 0 : 1;
}
