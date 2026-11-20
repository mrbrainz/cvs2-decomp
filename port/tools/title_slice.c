/* P64: host execution of the matched title state machine from a fixed entry state.
 * Rendering, logo setup, work, and middleware are explicit boundaries here. */
#include <inttypes.h>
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

static uint64_t run(void) {
    uint64_t h = UINT64_C(14695981039346656037);
    int frame;
    memset(&SystemWork, 0, sizeof SystemWork);
    memset(Psw, 0, sizeof Psw);
    Sys->unk_000[0] = 1;
    Sys->unk_000[1] = 5;
    Sys->unk_000[2] = 0;
    Sys->unk_030 = 0x40;
    logo_init = camera_moves = work_moves = draws = copyright_calls = 0;
    fade_calls = sound_calls = overlay_calls = random_calls = 0;
    for (frame = 0; frame < 60; frame++) {
        /* Scripted input: no buttons held for the 60 title flips. */
        MainDemo();
        h = hash_state(h, &SystemWork, sizeof SystemWork);
        h = hash_state(h, &draws, sizeof draws);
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

int main(void) {
    uint64_t first = run(), second = run();
    if (first != second) { fputs("title_slice: nondeterministic state hash\n", stderr); return 2; }
    printf("title_slice: 60 matched title updates, state hash %016" PRIx64
           ", logo init 1, camera 59, work 118, draw callbacks 59 (boundary only)\n", first);
    return 0;
}
