/* PROFILE=1 (env.txt, testing): average ms per CvS2 frame stage every 300
 * frames.  Stages are the calls in main (src/flcreatetexturefrommemory.c),
 * wrapped at link time (--wrap) so game code is untouched; "frame other" is
 * the frame interval minus the wrapped top-level stages. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "psp_platform.h"
#include "psp_audio_hw.h"
#include "psp_prof.h"

__attribute__((weak)) void psp_log(const char *s) { (void)s; }

static int prof_mode = -1;
static int prof_frames;
static uint64_t acc[128];   /* 0-10 top-level frame stages; 11+ nested inside them */
static const char *names[128];
static uint64_t frame_start_us;
static uint64_t prev_staged;

uint64_t psp_prof_now(void)
{
    uint64_t t = 0;
    PspAudioHwStats st;
    psp_plat_system_time_us(&t);
    psp_audio_hw_get_stats(&st);
    return t - (uint64_t)st.busy_us;
}

static void prof_out(const char *s)
{
    fputs(s, stderr);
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

/* PROFILE=2 fine-grained nested wrappers (slots 16..24). */
#define FINE_V0(i, fn, label)                                 \
    void __real_##fn(void);                                   \
    void __wrap_##fn(void)                                    \
    {                                                         \
        uint64_t t;                                           \
        if (!psp_prof_fine()) { __real_##fn(); return; }      \
        t = psp_prof_now();                                   \
        __real_##fn();                                        \
        acc[i] += psp_prof_now() - t;                         \
        names[i] = label;                                     \
    }

#define FINE_I1P(i, fn, label, T0)                            \
    int __real_##fn(T0 a0);                                   \
    int __wrap_##fn(T0 a0)                                    \
    {                                                         \
        uint64_t t;                                           \
        int r;                                                \
        if (!psp_prof_fine()) return __real_##fn(a0);         \
        t = psp_prof_now();                                   \
        r = __real_##fn(a0);                                  \
        acc[i] += psp_prof_now() - t;                         \
        names[i] = label;                                     \
        return r;                                             \
    }

#define FINE_I2(i, fn, label, T0, T1)                         \
    int __real_##fn(T0 a0, T1 a1);                            \
    int __wrap_##fn(T0 a0, T1 a1)                             \
    {                                                         \
        uint64_t t;                                           \
        int r;                                                \
        if (!psp_prof_fine()) return __real_##fn(a0, a1);     \
        t = psp_prof_now();                                   \
        r = __real_##fn(a0, a1);                              \
        acc[i] += psp_prof_now() - t;                         \
        names[i] = label;                                     \
        return r;                                             \
    }

#define FINE_I3(i, fn, label, T0, T1, T2)                     \
    int __real_##fn(T0 a0, T1 a1, T2 a2);                     \
    int __wrap_##fn(T0 a0, T1 a1, T2 a2)                      \
    {                                                         \
        uint64_t t;                                           \
        int r;                                                \
        if (!psp_prof_fine()) return __real_##fn(a0, a1, a2); \
        t = psp_prof_now();                                   \
        r = __real_##fn(a0, a1, a2);                          \
        acc[i] += psp_prof_now() - t;                         \
        names[i] = label;                                     \
        return r;                                             \
    }

FINE_V0(16, cpsprsyc,        "  cpsprsyc")
FINE_V0(17, nfReload,        "  nfReload")
FINE_I3(18, ADXF_ReadNw,     "  ADXF_ReadNw", void *, int, void *)
FINE_I2(23, flReloadTexture, "  flReloadTexture", int, unsigned *)

int __real_flTransSS(int n, int frame, const void *mtx, unsigned argb, int palbase);
int __wrap_flTransSS(int n, int frame, const void *mtx, unsigned argb, int palbase)
{
    uint64_t t;
    int r;
    if (!psp_prof_fine())
        return __real_flTransSS(n, frame, mtx, argb, palbase);
    t = psp_prof_now();
    r = __real_flTransSS(n, frame, mtx, argb, palbase);
    acc[24] += psp_prof_now() - t;
    names[24] = "  flTransSS";
    return r;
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
