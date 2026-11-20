/* P64/P76: host execution of the matched title state machine from a title entry state.
 * Rendering, logo setup, work, and middleware are explicit boundaries here. */
#include <errno.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "plw.h"
#include "m2c.h"

SYS SystemWork;
SYS *Sys = &SystemWork;
u16 Psw[16];
s32 CS_ResetStop;

void MainDemo(void), demo_wait(void), demo_wait00(void), demo_wait01(void), demo_wait02(void);
static void unexpected_state(void) { fputs("title_slice: unexpected demo state\n", stderr); exit(2); }
void (*main_demo_jmp__38[])() = {
    unexpected_state, unexpected_state, unexpected_state, unexpected_state,
    unexpected_state, demo_wait, unexpected_state, unexpected_state,
    unexpected_state, unexpected_state, unexpected_state, unexpected_state
};
void (*demo_wait_jmp__145[])() = {demo_wait00, demo_wait01, demo_wait02};

static unsigned logo_init, camera_moves, work_moves, draws, copyright_calls;
static unsigned fade_calls, sound_calls, overlay_calls, random_calls;
static void unexpected_boundary(const char *name) {
    fprintf(stderr, "title_slice: unexpected boundary %s\n", name);
    exit(2);
}

/* Only the calls reached by the documented idle title entry are admitted. */
s32 CS_SoftResetCheck(M2C_UNK arg) { if (arg) unexpected_boundary("CS_SoftResetCheck argument"); return 0; }
s32 Rnd(void) { random_calls++; return 0; }
void LoadReqKill(void) { if (logo_init) unexpected_boundary("LoadReqKill again"); }
void sdStreamStopN(void) { sound_calls++; }
s32 sdAllSeOffN(void) { sound_calls++; return 0; }
s32 sdOpenVoiceLoadN(void) { sound_calls++; return 0; }
s32 TitleLogoDispInit(void) { logo_init++; return 0; }
void screen_fade_set(s32 color, s32 frames, s32 mode) {
    if (color != -1 || frames != 0x28 || mode) unexpected_boundary("screen_fade_set arguments");
    fade_calls++;
}
void demo_insert_disp(void) { overlay_calls++; }
void demo_credit_disp(void) { overlay_calls++; }
void patch_version_disp(void) { overlay_calls++; }
s32 TitleLogoCamMove(void) { camera_moves++; return 0; }
void Work_move(s32 chain) {
    if (chain != 0 && chain != 1) unexpected_boundary("Work_move chain");
    work_moves++;
}
void draw_AdDemo(void) {}
void GameTransSet(s32 *fn) {
    if (fn != (s32 *)draw_AdDemo) unexpected_boundary("GameTransSet callback");
    draws++;
}
s32 copyright_disp(void) { copyright_calls++; return 0; }
s32 CreditSd(M2C_UNK arg) { (void)arg; unexpected_boundary("CreditSd"); return 0; }
void Work_init_all(void) { unexpected_boundary("Work_init_all"); }

static uint64_t hash_state(uint64_t h, const void *data, size_t n) {
    const unsigned char *p = data;
    size_t i;
    for (i = 0; i < n; i++) { h ^= p[i]; h *= UINT64_C(1099511628211); }
    return h;
}

typedef struct {
    u8 sys[0x204], psw[0x50];
    uint64_t flip;
} TitleFixture;

static void fixture_error(const char *reason) {
    fprintf(stderr, "title_slice: invalid title fixture: %s\n", reason);
    exit(2);
}

static void fixture_line(FILE *f, const char *key, char *out, size_t cap) {
    size_t n, k = strlen(key);
    if (!fgets(out, (int)cap, f)) fixture_error("missing field");
    n = strlen(out);
    if (n && out[n - 1] == '\n') out[--n] = 0;
    else if (!feof(f)) fixture_error("field too long");
    if (n && out[n - 1] == '\r') out[--n] = 0;
    if (n <= k || strncmp(out, key, k) || out[k] != '=') fixture_error("field name or order");
    memmove(out, out + k + 1, n - k);
}

static uint64_t fixture_number(const char *s, int base) {
    char *end;
    unsigned long long v;
    if (!*s || *s == '-' || *s == '+') fixture_error("numeric value");
    errno = 0;
    v = strtoull(s, &end, base);
    if (errno || *end) fixture_error("numeric value");
    return (uint64_t)v;
}

static int hex_digit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    fixture_error("non-hex byte");
    return 0;
}

static void fixture_bytes(const char *s, u8 *out, size_t n) {
    size_t i;
    if (strlen(s) != 2 * n) fixture_error("byte length");
    for (i = 0; i < n; i++) out[i] = (u8)((hex_digit(s[2*i]) << 4) | hex_digit(s[2*i+1]));
}

static uint64_t fixture_read_number(FILE *f, const char *key, int base, char *line, size_t cap) {
    fixture_line(f, key, line, cap);
    return fixture_number(line, base);
}

static void load_fixture(const char *path, TitleFixture *fixture) {
    char line[1200];
    uint64_t sys_hash, psw_hash;
    FILE *f = fopen(path, "rb");
    if (!f) { fprintf(stderr, "title_slice: cannot open title fixture %s\n", path); exit(2); }
    fixture_line(f, "format", line, sizeof line);
    if (strcmp(line, "p70-title-entry-v1")) fixture_error("format version");
    fixture->flip = fixture_read_number(f, "flip", 10, line, sizeof line);
    if (!fixture->flip) fixture_error("capture flip");
    if (fixture_read_number(f, "sys_ptr", 16, line, sizeof line) != 0x49D370 ||
        fixture_read_number(f, "sys_addr", 16, line, sizeof line) != 0x3F2570 ||
        fixture_read_number(f, "sys_size", 10, line, sizeof line) != sizeof fixture->sys ||
        fixture_read_number(f, "psw_addr", 16, line, sizeof line) != 0x49D5D0 ||
        fixture_read_number(f, "psw_size", 10, line, sizeof line) != sizeof fixture->psw)
        fixture_error("guest addresses or sizes");
    sys_hash = fixture_read_number(f, "sys_hash", 16, line, sizeof line);
    psw_hash = fixture_read_number(f, "psw_hash", 16, line, sizeof line);
    fixture_line(f, "sys_hex", line, sizeof line);
    fixture_bytes(line, fixture->sys, sizeof fixture->sys);
    fixture_line(f, "psw_hex", line, sizeof line);
    fixture_bytes(line, fixture->psw, sizeof fixture->psw);
    if (fgetc(f) != EOF) fixture_error("trailing data");
    if (ferror(f) || fclose(f)) fixture_error("read failure");
    if (hash_state(UINT64_C(14695981039346656037), fixture->sys, sizeof fixture->sys) != sys_hash ||
        hash_state(UINT64_C(14695981039346656037), fixture->psw, sizeof fixture->psw) != psw_hash)
        fixture_error("content hash");
    if (fixture->sys[0] != 1 || fixture->sys[1] != 5 || fixture->sys[2] != 0 ||
        fixture->sys[0x30] != 0x40 || (fixture->psw[5] & 0x80) || (fixture->psw[25] & 0x80))
        fixture_error("title-entry state");
}

static void import_fixture(const TitleFixture *fixture) {
    const u8 *s = fixture->sys, *p = fixture->psw;
    size_t i;
    /* These are the guest bytes read or cleared by MainDemo and demo_wait00/01/02.
       The rest of guest SystemWork includes unmapped fields and is not copied. */
    for (i = 0; i < 8; i++) Sys->unk_000[i] = (s8)s[i];
    M2C_FIELD(Sys, s16 *, 8) = (s16)((u16)s[8] | ((u16)s[9] << 8));
    Sys->unk_000[0x26] = (s8)s[0x26];
    Sys->unk_030 = (s8)s[0x30];
    Sys->unk_03B[0xB] = (s8)s[0x46];
    Sys->unk_03B[0x1D] = (s8)s[0x58];
    Sys->unk_03B[0x1F] = (s8)s[0x5A];
    Psw[2] = (u16)p[4] | ((u16)p[5] << 8);
    Psw[12] = (u16)p[24] | ((u16)p[25] << 8);
}

static uint64_t run(const TitleFixture *fixture) {
    uint64_t h = UINT64_C(14695981039346656037);
    int frame;
    memset(&SystemWork, 0, sizeof SystemWork);
    memset(Psw, 0, sizeof Psw);
    if (fixture) import_fixture(fixture);
    else {
        Sys->unk_000[0] = 1;
        Sys->unk_000[1] = 5;
        Sys->unk_000[2] = 0;
        Sys->unk_030 = 0x40;
    }
    logo_init = camera_moves = work_moves = draws = copyright_calls = 0;
    fade_calls = sound_calls = overlay_calls = random_calls = 0;
    for (frame = 0; frame < 60; frame++) {
        /* Scripted input: no buttons held for the 60 title flips. */
        MainDemo();
        h = hash_state(h, &SystemWork, sizeof SystemWork);
        h = hash_state(h, &draws, sizeof draws);
        if (fixture) h = hash_state(h, Psw, sizeof Psw);
    }
    if (Sys->unk_000[1] != 5 || Sys->unk_000[2] != 1 ||
        logo_init != 1 || fade_calls != 1 || sound_calls != 3 ||
        camera_moves != 59 || work_moves != 118 || draws != 59 ||
        copyright_calls != 59 || overlay_calls != 180 || random_calls != 60) {
        fprintf(stderr, "title_slice: boundary/state mismatch: state=%d,%d logo=%u camera=%u work=%u draws=%u\n",
                Sys->unk_000[1], Sys->unk_000[2], logo_init, camera_moves, work_moves, draws);
        exit(2);
    }
    return h;
}

int main(int argc, char **argv) {
    TitleFixture fixture;
    const TitleFixture *entry = NULL;
    uint64_t first, second;
    if (argc > 2) { fputs("usage: title_slice [P70 capture]\n", stderr); return 2; }
    if (argc == 2) {
        load_fixture(argv[1], &fixture);
        entry = &fixture;
        printf("title_slice: imported flip %" PRIu64 " guest fields Sys[0..9], Sys[0x26], Sys[0x30], Sys[0x46], Sys[0x58], Sys[0x5a], Psw[2], Psw[12]\n", fixture.flip);
    }
    first = run(entry); second = run(entry);
    if (first != second) { fputs("title_slice: nondeterministic state hash\n", stderr); return 2; }
    printf("title_slice: 60 matched title updates, state hash %016" PRIx64
           ", logo init 1, camera 59, work 118, draw callbacks 59 (boundary only)\n", first);
    return 0;
}
