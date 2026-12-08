/* P65: native cold boot toward the title entry.
 *
 * Runs the game from its entry on host types: the guest's own main 0x1450E0 and CS_System_Init 0x144F00 (matched C
 * of the flcreatetexturefrommemory TU, P153) drive the frames through game/guest_main.c; everything they call is
 * matched game C, a port shim, or an INCLUDE_ASM hole. Asm-side data comes from port/tools/guest_image.py (wasm32:
 * read from the disc's SLUS_202.46 at start-up, P216) or data_init.py (64-bit: copied from the ELF at build time).
 *
 * Every hole logs its first call with the frame number; PORT_BOOT_STRICT=1 aborts on the first one instead.
 * The run stops when demo_wait00 (the P70 title-entry boundary, 0x2D64B0) is first entered, or after
 * PORT_BOOT_FRAMES frames (default 800). PORT_BOOT_PAD scripts the pads; without it the native host's keyboard and
 * gamepads drive them (P190, windowed runs only). PORT_BOOT_TRACE logs mode and pad words,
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
#include "port_gfx.h"
#include "port_guest_main.h"

/* The guest's size (symbol_addrs.txt), not sizeof(SYS): the struct is partial and the game writes past it. */
unsigned char SystemWork[0x204] __attribute__((aligned(16)));
SYS *Sys = (SYS *)SystemWork;
u16 Psw[0x50 / 2];

extern CS_OPTION_WORK CS_Option_Work;
extern const char *const port_data_unresolved[];
#ifdef __EMSCRIPTEN__
void port_guest_image_init(void);
/* P184: gameplay plugins (port_gameplay.h; not included: game headers and <stdint.h> do not mix here) */
int port_gameplay_load(const char *save_dir, const char *plugin_root);
int port_gameplay_apply_patches(void *mem, unsigned base, unsigned size);
const char *port_gameplay_id(void);
const char *port_gameplay_rules(void);
int port_rules_hooks(void);
#define GUEST_IMAGE_LO 0x37C780u                  /* guest_image.py LO/HI: the asm-side data block */
#define GUEST_IMAGE_HI 0x56B300u

/* P216: the data block's initialised bytes from SLUS_202.46 on the player's disc (port_elf_read: PORT_DISC_IMAGE,
   PORT_DISC_DIR or PORT_ELF); the module holds none of them. The player has checked the disc by then (P206,
   wasm_host_player.c); a harness run that names a bad one itself stops here with similar wording. */
int port_elf_read(uint32_t vaddr, void *out, long n);
void port_sha256_hex(const void *data, size_t n, char out[65]);
const char *port_disc_image(void);
const char *port_disc_dir(void);
void port_guest_image_load(void *to, unsigned address, unsigned size, const char *sha256) {
    const char *elf = getenv("PORT_ELF"), *disc = elf && *elf ? elf : port_disc_dir();
    char hex[65];
    if (!strncmp(disc, "iso:", 4) && port_disc_image()) disc = port_disc_image();
    if (port_elf_read(address, to, (long)size)) {
        fprintf(stderr, "[boot] %s: cannot read its SLUS_202.46: only Capcom vs. SNK 2 (SLUS-20246, NTSC-U) is supported\n", disc);
        exit(2);
    }
    port_sha256_hex(to, size, hex);
    if (strcmp(hex, sha256)) {
        fprintf(stderr, "[boot] %s: its SLUS_202.46 is not the retail SLUS-20246 executable (data block SHA-256 %s). "
                "Patched or other-region discs are not supported\n", disc, hex);
        exit(2);
    }
}
#endif
void demo_wait00(void);
extern void (*demo_wait_jmp__145[])();

static unsigned frame, frame_limit;
static int title_entry;

/* PORT_BOOT_PAD="frame:mask:frames[:port],..." holds raw PS2 pad bits (mask in hex), the recomp probe's
   CVS2_PROBE_PAD syntax, so one script drives both: without a port an entry drives both pads. */
void port_pad_set_keys(int port, unsigned buttons);
void port_pad_live(int on);   /* P190 (shims/host_pad.c): live keyboard/gamepad words from the native host */
#include "port_padscript.h"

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
    unsigned held[2];
    /* numbered by flip (from 1), as the probe's pad_on_flip; the parser is shared with the P209 recorder */
    port_pad_script_held(getenv("PORT_BOOT_PAD"), frame + 1, held);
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

/* PORT_BOOT_TIMING: how long each frame of the loop worked, without flFlip (host monotonic clock); the first
   frame is not counted (it starts inside the guest's initialisation) */
static double frame_ms[1024], work_began;
static unsigned timed;
static int timing;
static unsigned timing_from;
static double timing_wall0;    /* wall clock at the first timed frame: the flip and the GPU readback count too */   /* PORT_BOOT_TIMING_FROM=N: time frames N on only (P167: the fight from 1772) */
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
    if (timing_wall0 > 0) printf("[boot] timing: wall %.2f ms from frame %u (%.3f ms a frame, flip included)\n",
                                 now_ms() - timing_wall0, timing_from, (now_ms() - timing_wall0) / n);
}

/* The run ends at the title entry or the frame limit, from inside the guest's loop. */
int port_mem_handles_peak(void);
static FILE *state_trace;                         /* PORT_BOOT_STATE_HASH (below) */
static void finish(void) {
    int i;
    if (state_trace) fflush(state_trace);         /* P200: the wasm runtime's exit does not flush; rows were lost */
#ifdef __EMSCRIPTEN__
    if (low_page_dirty()) exit(3);                /* the title-entry frame does not reach the flip */
#endif
    printf("[boot] stopped at frame %u (%s); %d holes reached:\n", frame, title_entry ? "title entry" : "frame limit", nholes);
    for (i = 0; i < nholes; i++) printf("[boot]   %-32s first frame %u, %u calls\n", holes[i].name, holes[i].first, holes[i].calls);
    if (timing) report_timing(timed);
    if (getenv("PORT_BOOT_TRACE")) printf("[boot] system memory handles: peak %d live\n", port_mem_handles_peak());
    exit(title_entry ? 0 : 1);
}

static void title_entry_wrapper(void) {
    title_boundary();
    finish();
}

void port_on_guest_init(void) {
#ifdef __EMSCRIPTEN__
    low_page_dirty();                             /* baseline, before any game code */
#endif
    if (!frame_limit) finish();
}

/* PORT_BOOT_SHOTS=f1,f2,...: the software frame buffer of those frames, before the flip, as shot_NNNN.ppm */
static void screenshot(void) {
    const char *p = getenv("PORT_BOOT_SHOTS");
    for (; p && *p; p += strcspn(p, ","), p += *p == ',') {
        char path[32];
        const unsigned char *px;
        FILE *f;
        int i;
        if ((unsigned)atoi(p) != frame) continue;
        px = (const unsigned char *)port_framebuffer();      /* bytes R, G, B, A */
        snprintf(path, sizeof path, "shot_%04u.ppm", frame);
        if (!(f = fopen(path, "wb"))) { perror(path); exit(2); }
        fprintf(f, "P6\n%d %d\n255\n", flWidth + 2 * port_wide, flHeight);
        for (i = 0; i < (flWidth + 2 * port_wide) * flHeight; i++) fwrite(px + 4 * i, 1, 3, f);
        fclose(f);
    }
}

/* ---- P158 parity against the frozen baselines (port/tools/parity_baseline.py) -----------------------------
   PORT_BOOT_STATE_HASH=file: the columns of the recomp probe's CVS2_PROBE_STATE_HASH trace the baselines hold
   (trace_on_flip), one row before each flip, numbered from 1 like the probe's flips; sys_ptr is the guest address of
   SystemWork, frame_hash is "-", and a pointer to a host-defined block symbol hashes as its PS2 address
   (guest_fnv). PORT_BOOT_RAMDUMP=prefix with PORT_BOOT_RAMDUMP_FRAMES=n1,n2,... writes prefix_<n>.ram at those
   rows: the data block 0x37C780-0x56B300 laid out at its PS2 addresses, with the live copy of each symbol C or a
   shim defines (guest_image.py port_guest_shadows) at its own, so port/tools/parity.py can diff it with the probe's
   CVS2_PROBE_RAMDUMP at the same flip. prefix_init.ram is the block after start-up, prefix_shadows.txt where the
   host keeps those symbols (parity.py --shadows). PORT_BOOT_ADAPTERS: below. */
#define BLOCK_LO 0x37C780u
#define BLOCK_HI 0x56B300u
extern unsigned char Work_chain_top[];
#ifdef __EMSCRIPTEN__
extern const struct port_guest_shadow { uint32_t at, size; const unsigned char *live; } port_guest_shadows[];
#endif
void stage_wk_move(void);
uintptr_t port_mem_guest_addr(uintptr_t p);   /* host_mem.c */
static FILE *state_trace;

static void ram_dump(const char *tag) {
    char path[512];
    FILE *f;
    snprintf(path, sizeof path, "%s_%s.ram", getenv("PORT_BOOT_RAMDUMP"), tag);
    if (!(f = fopen(path, "wb"))) { perror(path); exit(2); }
#ifdef __EMSCRIPTEN__
    {
        static unsigned char image[BLOCK_HI - BLOCK_LO];
        const struct port_guest_shadow *sh;
        memcpy(image, (const void *)(uintptr_t)BLOCK_LO, sizeof image);
        for (sh = port_guest_shadows; sh->at; sh++)     /* the live copies of data C or a shim defines */
            if (sh->at + sh->size <= BLOCK_HI) memcpy(image + (sh->at - BLOCK_LO), sh->live, sh->size);
        fwrite(image, 1, sizeof image, f);
    }
#endif
    fclose(f);
}

/* FNV-1a of n bytes at p with each aligned word that points into a host-defined block symbol taken as the PS2
   address it stands for (PLW+0x4EC holds &Psw[...]), and each word that points into the frame heap
   (flAllocMemory: PLW+0x54C data_base and the frame, box and script pointers into it) taken as its PS2 heap
   address (port_mem_guest_addr, P176): the hashes then mean what the probe's mean. Heap words are translated only
   at heap_ptrs offsets: packed bytes such as Sys mode 0x01020102 or PLW+0x520 0x00FFFF03 fall inside the host heap's
   address range too. plw_ptrs = the pointer fields of include/fields/PLW.txt (types with '*', function pointers
   left out: those are table indices) and the em_read script pointers +0x4B4-0x4C8 (0x185060; 0x4C4 the read pointer,
   0x4C8 UNVERIFIED, both seen holding heap script addresses in arcade CPU fights, P157), 0-terminated. Eagle (char_id
   35) also keeps his last voiced frame pointer at +0x3C0 (pl23_se_set, src/pl23.c), where others keep bytes (P88). */
static const uint16_t plw_ptrs[] = {
    0x014, 0x018, 0x02C, 0x0A0, 0x0B8, 0x160, 0x164, 0x168, 0x16C, 0x170, 0x174, 0x178, 0x384, 0x388, 0x38C, 0x390,
    0x394, 0x398, 0x39C, 0x3A0, 0x3A4, 0x3A8, 0x3AC, 0x3B0, 0x4B4, 0x4B8, 0x4BC, 0x4C0, 0x4C4, 0x4C8, 0x4EC, 0x4F0, 0x54C, 0};
static int heap_ptr_at(const uint16_t *list, size_t off) {
    for (; *list; list++) if (*list == off) return 1;
    return 0;
}
static int plw_ptr_at(const unsigned char *plw, const uint16_t *list, size_t off) {
    return heap_ptr_at(list, off) || (off == 0x3C0 && plw[1] == 35);
}
/* P200: Sys words that hold numbers which can fall inside a host copy: Sys+0xC 0xB30000 (P68 flip 1620, arcade 2023)
   and Sys+0x10 0xB3003B (arcade 2688) lay in the host copy of flPalette and hashed as its PS2 address; the bytes are
   equal to the recomp's in both dumps (try/scratch/p200/f1620, a2023) */
static const uint16_t sys_numbers[] = {0x00C, 0x010, 0};
static uint64_t guest_fnv(const void *p, size_t n, const uint16_t *heap_ptrs) {
    static unsigned char copy[0x5D0];
    size_t i;
    if (n > sizeof copy) n = sizeof copy;
    memcpy(copy, p, n);
#ifdef __EMSCRIPTEN__
    for (i = 0; i + 4 <= n; i += 4) {
        const struct port_guest_shadow *sh;
        uint32_t w;
        memcpy(&w, copy + i, 4);
        if (heap_ptrs && !plw_ptr_at(copy, heap_ptrs, i)) continue;   /* a PLW number can fall in a live range (P157) */
        if (!heap_ptrs && heap_ptr_at(sys_numbers, i)) continue; /* so can a Sys number (P200) */
        for (sh = port_guest_shadows; sh->at; sh++)
            if (w >= (uint32_t)(uintptr_t)sh->live && w < (uint32_t)(uintptr_t)sh->live + sh->size) {
                w = sh->at + (w - (uint32_t)(uintptr_t)sh->live);
                memcpy(copy + i, &w, 4);
                break;
            }
        if (!sh->at && heap_ptrs && (w = (uint32_t)port_mem_guest_addr(w)) != 0)
            memcpy(copy + i, &w, 4);                                     /* frame heap (P176) */
    }
#else
    (void)i; (void)heap_ptrs; (void)plw_ptr_at; (void)sys_numbers;
#endif
    return fnv(copy, n);
}

static int listed(const char *list, unsigned n) {
    for (; list && *list; list += strcspn(list, ","), list += *list == ',')
        if ((unsigned)atoi(list) == n) return 1;
    return 0;
}

/* P157: the probe's P89 test aid (probe.cpp test_hp_on_flip), so the mode pads that rely on it (arcade, survival,
   VS, groove edit) play the same fights natively. PORT_BOOT_ONE_HP=p1|p2|both keeps that side's vital (PLW+0x144,
   s16) at 1, PORT_BOOT_FULL_HP=p1|p2|both refills it to max (+0x148); only while Sys[0] == 2 (fight scene) and only on
   a live vital (>= 0). Same place in the flip as the probe: before the dump and the hashes. */
static int hp_mask(const char *name) {
    const char *e = getenv(name);
    if (!e || !*e || !strcmp(e, "off") || !strcmp(e, "0")) return 0;
    if (!strcmp(e, "p1")) return 1;
    if (!strcmp(e, "p2") || !strcmp(e, "1")) return 2;
    if (!strcmp(e, "both")) return 3;
    fprintf(stderr, "%s must be p1, p2, both or off\n", name);
    exit(2);
}
static void test_hp_on_flip(void) {
    static int init, one, full;
    int slot;
    if (!init) {
        init = 1; one = hp_mask("PORT_BOOT_ONE_HP"); full = hp_mask("PORT_BOOT_FULL_HP");
        if (one | full) printf("[boot] test aid: one-hp mask %d, full-hp mask %d (P89)\n", one, full);
    }
    if (!(one | full) || ((const unsigned char *)SystemWork)[0] != 2) return;
    for (slot = 0; slot < 2; slot++) {
        unsigned char *w = (unsigned char *)player_work + 0x5D0 * slot;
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

/* P129 test aid: PORT_BOOT_UNLOCK_STAGES=mask (1 stage 8, 2 stage 9, 3 both) ORs the mask into CS_Option_Work+0x1F
   0x517B6F, what auto_save00 0x33E400 sets after the arcade boss is beaten (docs/native-port.md "Stages 8 and 9");
   CS_GameConfigSet 0x1A1AF0 copies it to Sys+0x179, which stage select reads. */
static void unlock_stages_on_flip(void) {
    static int mask = -1;
    if (mask < 0) { const char *e = getenv("PORT_BOOT_UNLOCK_STAGES"); mask = e ? atoi(e) & 3 : 0; }
    if (mask) CS_Option_Work.unk_1F |= mask;
}

static void parity_on_flip(void) {
    unsigned n = frame + 1;
    test_hp_on_flip();
    unlock_stages_on_flip();
    if (getenv("PORT_BOOT_RAMDUMP") && listed(getenv("PORT_BOOT_RAMDUMP_FRAMES"), n)) {
        char tag[16];
        snprintf(tag, sizeof tag, "%u", n);
        ram_dump(tag);
    }
    if (!state_trace) return;
    {
        const unsigned char *s = SystemWork;
        unsigned mode = s[0] | s[1] << 8 | s[2] << 16 | (unsigned)s[3] << 24, nodes = 0;
        int handlers = 1;
        uint32_t node;
        node = 0;
#ifdef __EMSCRIPTEN__                  /* ILP32: guest pointers are linear-memory addresses */
        memcpy(&node, Work_chain_top + 4 * 7, 4);
#endif
        /* the probe's fight test: layer 7 nodes (next +0xC) whose handler (+0x10) is stage_wk_move */
        while (node && nodes < 300) {
            uint32_t next, fn;
            memcpy(&fn, (const void *)(uintptr_t)(node + 0x10), 4);
            memcpy(&next, (const void *)(uintptr_t)(node + 0xC), 4);
            if (fn != (uint32_t)(uintptr_t)stage_wk_move) handlers = 0;
            nodes++;
            node = next;
        }
        if (!handlers) nodes = 0;
        fprintf(state_trace, "%u,%08x,%08x,%u,%016llx,%016llx,%016llx,-\n", n, 0x49D370u, mode, nodes,
                (unsigned long long)guest_fnv(SystemWork, 0x15A, NULL), (unsigned long long)guest_fnv(player_work, 0x5D0, plw_ptrs),
                (unsigned long long)guest_fnv(&player_work[1], 0x5D0, plw_ptrs));
    }
}

/* PORT_BOOT_ADAPTERS=file: "frame name" for the first call of each generated signature adapter (wasm_link.py) */
static FILE *adapter_log;
void port_adapter_used(const char *name) {
    if (adapter_log) fprintf(adapter_log, "%u %s\n", frame, name);
}

static void parity_init(void) {
    if (getenv("PORT_BOOT_ADAPTERS") && !(adapter_log = fopen(getenv("PORT_BOOT_ADAPTERS"), "w"))) {
        perror("PORT_BOOT_ADAPTERS"); exit(2);
    }
    const char *p = getenv("PORT_BOOT_STATE_HASH");
    if (p) {
        if (!(state_trace = fopen(p, "w"))) { perror(p); exit(2); }
        fputs("flip,sys_ptr,sys_mode,fight_nodes,sys_hash,plw0_hash,plw1_hash,frame_hash\n", state_trace);
    }
    if (getenv("PORT_BOOT_RAMDUMP")) {
        ram_dump("init");
#ifdef __EMSCRIPTEN__
        {   /* where the host keeps the block symbols it defines: parity.py --shadows */
            char path[512];
            const struct port_guest_shadow *sh;
            FILE *f;
            snprintf(path, sizeof path, "%s_shadows.txt", getenv("PORT_BOOT_RAMDUMP"));
            if (!(f = fopen(path, "w"))) { perror(path); exit(2); }
            for (sh = port_guest_shadows; sh->at; sh++)
                fprintf(f, "%x %x %x\n", sh->at, sh->size, (unsigned)(uintptr_t)sh->live);
            fclose(f);
        }
#endif
    }
}

/* D63 frame-data harness: tools/fd_harness.c in the wasm32 build (inert unless PORT_FD is set); these no-ops stand
   in where it is not linked (the 64-bit slice, whose headers do not keep the guest's 4-byte pointers) */
__attribute__((weak)) void fd_on_input(void) {}
__attribute__((weak)) void fd_on_flip(void) {}
__attribute__((weak)) void pad_pipe_on_input(unsigned flip) {}   /* P224: tools/pad_pipe.c, the same way */

void port_snd_pump(void);   /* P155: host_snd.c (port_snd.h not included: <stdint.h>) */
extern void (*port_sd_request_hook)(int code, unsigned id, int pan, int prio);
/* P155: PORT_SOUND_LOG=1 prints every sdRequestN as the recomp's CVS2_SOUND_LOG=1 does (sound_hle.cpp; same flip
   numbering: flips completed so far), so the two request sequences can be diffed */
static void log_sd_request(int code, unsigned id, int pan, int prio) {
    printf("[snd] req code %#x id %#x pan %d prio %d flip %u\n", code, id, pan, prio, frame);
}
/* P193: BGM starts as the recomp's note "bgm start N flip F" (sound_hle.cpp sdStreamStartN) */
extern void (*port_sd_stream_hook)(int n);
static void log_sd_stream(int n) { printf("[snd] bgm start %d flip %u\n", n, frame); }

#ifdef __EMSCRIPTEN__
/* P160: the frame count goes to the host after each frame (no-op under node, tools/wasm_sleep.js). Test aid for the
   host's reports: PORT_FORCE_FAIL=trap@N executes a wasm trap at frame N; freeze@N stops returning frames there. */
__attribute__((import_module("env"), import_name("port_host_frame"))) void port_host_frame(unsigned frame);
/* P208: the CPU raster's finished frame, before the flip clears it (a report's last_frame.png; the GPU keeps its own) */
__attribute__((import_module("env"), import_name("port_host_present"))) void port_host_present(const void *rgba, int w, int h);
int port_gpu_active(void);
uint32_t *port_framebuffer_raw(void);
void port_host_sleep(double ms);                 /* include/port_os.h */
static void force_fail(void) {
    static int kind = -1;
    static unsigned at;
    if (kind < 0) {
        const char *e = getenv("PORT_FORCE_FAIL"), *a = e ? strchr(e, '@') : NULL;
        kind = !a ? 0 : !strncmp(e, "trap@", 5) ? 1 : !strncmp(e, "freeze@", 7) ? 2 : 0;
        if (kind) at = (unsigned)strtoul(a + 1, NULL, 10);
    }
    if (!kind || frame != at) return;
    printf("[boot] frame %u: PORT_FORCE_FAIL %s\n", frame, kind == 1 ? "trap" : "freeze");
    if (kind == 1) __builtin_trap();
    for (;;) port_host_sleep(1000);
}
#endif

/* flFlip waits for the next 60 Hz tick: not counted */
void port_on_flip(void) {
    fd_on_flip();
    parity_on_flip();
    screenshot();
#ifdef __EMSCRIPTEN__
    if (!port_gpu_active()) port_host_present(port_framebuffer_raw(), flWidth, flHeight);
#endif
    if (timing && frame > timing_from && timed < sizeof frame_ms / sizeof *frame_ms) frame_ms[timed] = now_ms() - work_began;
}

/* P145 test aid, PORT_BOOT_SCROLL=frame:colour (hex): from that frame the fight camera steps through its range (x -192 to
   192 by 16, y 0, 16, 32; three frames each) and only the stage is drawn, over the colour: in 16:9, what shows
   in that colour has no art behind it. */
#ifdef __EMSCRIPTEN__
static void scroll_probe(void) {
    extern unsigned char scroll_work[];
    extern int port_wide_probe;
    const char *e = getenv("PORT_BOOT_SCROLL"), *c = e ? strchr(e, ':') : NULL;
    int n = c ? (int)frame - atoi(e) : -1;
    if (n < 0) return;
    port_wide_probe = (int)strtoul(c + 1, NULL, 16);
    n = n / 3 % 75;
    scroll_work[0] = 2;                           /* scr_exit: the game leaves the scroll alone */
    *(short *)(scroll_work + 6) = (short)(n / 3 * 16 - 192);
    *(short *)(scroll_work + 10) = (short)(n % 3 * 16);
}
#else
static void scroll_probe(void) {}
#endif

void port_on_input(void) {
    scroll_probe();
    port_snd_pump();                              /* after the guest flFlip, as the recomp's on_flip_post */
    if (timing) work_began = now_ms();
    scripted_pad();
    fd_on_input();
    pad_pipe_on_input(frame + 1);
}

void port_on_frame(void) {
    if (timing) {                                 /* the pad read belongs to the frame that just ended */
        double t = now_ms();
        if (frame > timing_from && timed < sizeof frame_ms / sizeof *frame_ms) frame_ms[timed++] += t - work_began;
        if (frame == timing_from) timing_wall0 = t;
        work_began = t;
    }
#ifdef __EMSCRIPTEN__
    if (low_page_dirty()) exit(3);
    {   /* a frame that does not give its stack back is a bug that ends in silent corruption */
        static uintptr_t top;
        if (!top) top = emscripten_stack_get_current();
        else if (top != emscripten_stack_get_current()) {
            printf("[boot] frame %u: stack pointer moved by %ld bytes\n", frame, (long)(emscripten_stack_get_current() - top));
            exit(3);
        }
    }
#endif
    if (getenv("PORT_BOOT_TRACE")) {              /* mode, auto-load state, pad words */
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
    ++frame;
#ifdef __EMSCRIPTEN__
    port_host_frame(frame);                       /* P160: the native host's freeze watchdog and reports */
    force_fail();
#endif
    if (frame >= frame_limit) finish();
}

int main(int argc, char **argv) {
    const char *const *u;
    if (argc > 2) { fputs("usage: boot_slice [P70 capture]\n", stderr); return 2; }
    if (getenv("PORT_SOUND_LOG")) { port_sd_request_hook = log_sd_request; port_sd_stream_hook = log_sd_stream; }
    frame_limit = getenv("PORT_BOOT_FRAMES") ? (unsigned)strtoul(getenv("PORT_BOOT_FRAMES"), NULL, 10) : 800;
    timing = getenv("PORT_BOOT_TIMING") != NULL;
    timing_from = getenv("PORT_BOOT_TIMING_FROM") ? (unsigned)atoi(getenv("PORT_BOOT_TIMING_FROM")) : 0;
    setvbuf(stdout, NULL, _IONBF, 0);
    signal(SIGSEGV, crash); signal(SIGBUS, crash);
    capture_path = argc == 2 ? argv[1] : NULL;
#ifdef __EMSCRIPTEN__
    port_guest_image_init();                      /* the asm-side data, from the disc (guest_image.py) */
    if (!getenv("PORT_BOOT_PAD")) port_pad_live(1);   /* P190: a pad script keeps the input to itself */
    /* P184, P188: plugins.json in PORT_SAVE_DIR; PORT_PLUGIN_DIR stands for CVS2_PLUGIN_DIR (the guest sees only PORT_*).
       Data patches go over the block at their PS2 addresses. */
    if (port_gameplay_load(NULL, getenv("PORT_PLUGIN_DIR"))) {
        int n = port_gameplay_apply_patches((void *)GUEST_IMAGE_LO, GUEST_IMAGE_LO, GUEST_IMAGE_HI - GUEST_IMAGE_LO);
        printf("[boot] gameplay plugin %s, rules %s (%d hooks), %d data patches\n", port_gameplay_id(),
               *port_gameplay_rules() ? port_gameplay_rules() : "vanilla", port_rules_hooks(), n);
        if (n < 0) exit(3);
    }
#endif
    for (u = port_data_unresolved; *u; u++) printf("[boot] data unresolved %s\n", *u);
    parity_init();
    /* demo_wait's first state is the P70 boundary: stop before its body runs */
    if (!getenv("PORT_BOOT_PAST_TITLE")) demo_wait_jmp__145[0] = title_entry_wrapper;
    port_guest_main();
    return 1;                                     /* the guest's loop does not return */
}
