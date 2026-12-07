/* PROFILE=1 (env.txt, testing): average ms per CvS2 frame stage every 300
 * frames.  Stages are the calls in main (src/flcreatetexturefrommemory.c),
 * wrapped at link time (--wrap) so game code is untouched; "frame other" is
 * the frame interval minus the wrapped top-level stages. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "psp_platform.h"
#include "psp_prof.h"

__attribute__((weak)) void psp_log(const char *s) { (void)s; }

static int prof_mode = -1;
static int prof_frames;
static uint64_t acc[128];   /* 0-10 top-level frame stages; 11+ nested inside them */
static const char *names[128];
static uint64_t frame_start_us;
static uint64_t prev_staged;

/* Time on this thread: wall clock minus audio-thread fill time, which preempts
 * the main thread (priority 0x12 vs 0x20) and would otherwise inflate whichever
 * stage was running.  32-bit us wraps after ~71 minutes. */
extern volatile uint32_t psp_audio_busy_us;

uint64_t psp_prof_now(void)
{
    uint64_t t = 0;
    psp_plat_system_time_us(&t);
    return t - (uint64_t)psp_audio_busy_us;
}

static void prof_out(const char *s)
{
    fputs(s, stderr);
    psp_log(s);
}

void psp_prof_init(void)
{
    const char *e;
    if (prof_mode >= 0)
        return;
    e = getenv("PROFILE");
    prof_mode = (e && *e && *e != '0') ? (atoi(e) >= 2 ? 2 : 1) : 0;
    if (prof_mode > 0) {
        uint64_t t0 = psp_prof_now(), t1 = t0;
        char line[96];
        int i;
        for (i = 0; i < 1000; i++)
            t1 = psp_prof_now();
        snprintf(line, sizeof line, "[prof] timer read %.2f us (PROFILE=%d)\n",
                 (double)(t1 - t0) / 1000.0, prof_mode);
        prof_out(line);
        frame_start_us = psp_prof_now();
    }
}

int psp_prof_on(void)
{
    if (prof_mode < 0)
        psp_prof_init();
    return prof_mode > 0;
}

int psp_prof_fine(void)
{
    if (prof_mode < 0)
        psp_prof_init();
    return prof_mode >= 2;
}

void psp_prof_add(int slot, const char *label, uint64_t us)
{
    if (prof_mode <= 0 || slot < 16 || slot >= 128)
        return;
    acc[slot] += us;
    names[slot] = label;
}

#define STAGE_V0(i, fn, label)                                \
    void __real_##fn(void);                                   \
    void __wrap_##fn(void)                                    \
    {                                                         \
        uint64_t t;                                           \
        if (!psp_prof_on()) { __real_##fn(); return; }        \
        t = psp_prof_now();                                   \
        __real_##fn();                                        \
        acc[i] += psp_prof_now() - t;                         \
        names[i] = label;                                     \
    }

#define STAGE_I0(i, fn, label)                                \
    int __real_##fn(void);                                    \
    int __wrap_##fn(void)                                     \
    {                                                         \
        uint64_t t;                                           \
        int r;                                                \
        if (!psp_prof_on()) return __real_##fn();             \
        t = psp_prof_now();                                   \
        r = __real_##fn();                                    \
        acc[i] += psp_prof_now() - t;                         \
        names[i] = label;                                     \
        return r;                                             \
    }

STAGE_I0(1, VBlankInIrq, "VBlankInIrq")
STAGE_V0(2, Main_Loop, "Main_Loop game update")
STAGE_I0(3, sdSoundServerN, "sdSoundServerN sound tick")
STAGE_V0(4, begin_render, "begin_render")
STAGE_V0(5, GameTrans, "GameTrans render pass 1")
STAGE_V0(6, SysTrans, "SysTrans render pass 2")
STAGE_V0(7, Reload_set, "Reload_set")
STAGE_V0(8, end_render, "end_render")
STAGE_V0(9, LoadTask, "LoadTask file loader")

/* Nested 3D clay draw inside GameTrans/SysTrans (not subtracted from top-level). */
void __real_flExecuteClay(int clay, int mode);
void __wrap_flExecuteClay(int clay, int mode)
{
    uint64_t t;
    if (!psp_prof_on()) {
        __real_flExecuteClay(clay, mode);
        return;
    }
    t = psp_prof_now();
    __real_flExecuteClay(clay, mode);
    acc[11] += psp_prof_now() - t;
    names[11] = "  flExecuteClay (3D)";
}

void psp_prof_on_flip(void)
{
    uint64_t now_us, staged_now = 0;
    int i;
    if (!psp_prof_on())
        return;
    now_us = psp_prof_now();
    for (i = 1; i <= 10; i++)
        staged_now += acc[i];
    if (frame_start_us != 0 && now_us > frame_start_us) {
        uint64_t total = now_us - frame_start_us;
        uint64_t frame_staged = staged_now - prev_staged;
        if (total > frame_staged)
            acc[0] += total - frame_staged;
        names[0] = "frame other (small steps, host)";
    }
    prev_staged = staged_now;
    frame_start_us = now_us;

    if (++prof_frames < 300)
        return;
    for (i = 0; i < 128; i++) {
        if (names[i] && acc[i] / 300u >= 100u) {
            char line[128];
            snprintf(line, sizeof line, "[prof] %6.2f ms  %s\n",
                     (double)(acc[i] / 300u) / 1000.0, names[i]);
            prof_out(line);
        }
        acc[i] = 0;
    }
    prev_staged = 0;
    prof_frames = 0;
}

int __real_flFlip(int mode);
int __wrap_flFlip(int mode)
{
    uint64_t t;
    int r;
    if (!psp_prof_on())
        return __real_flFlip(mode);
    t = psp_prof_now();
    r = __real_flFlip(mode);
    acc[10] += psp_prof_now() - t;
    names[10] = "flFlip vsync/flip";
    psp_prof_on_flip();
    return r;
}
