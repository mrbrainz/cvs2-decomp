/* PSP sceAudio hardware output thread (psp-gcc, EABI32).
 * Uses sceAudioChReserve + sceAudioOutputPannedBlocking at 44.1 kHz stereo.
 * Calls psp_fpu_init() on audio thread startup so Allegrex FCSR matches EE
 * rounding and has FPU exception traps cleared. */
#include <pspkernel.h>
#include <pspaudio.h>
#include <stdio.h>
#include <string.h>
#include "psp_audio_hw.h"

/* Optional logger from psp_entry.c; weak fallback for standalone tests. */
__attribute__((weak)) void psp_log(const char *s) { (void)s; }

/* Optional FPU init from psp_fpu.c (o32, 0 args -> unsigned). */
__attribute__((weak)) unsigned psp_fpu_init(void);

static PspAudioFill fill_fn;
static SceUID thid = -1;
static SceUID sema = -1;
static PspAudioAhead ahead_fn;
static SceUID ahead_thid = -1;
static int audio_ch = -1;
static volatile int running;
static volatile int paused;
static volatile int vol_left = PSP_AUDIO_VOLUME_MAX;
static volatile int vol_right = PSP_AUDIO_VOLUME_MAX;

static int16_t buf[2][PSP_AUDIO_FRAMES * 2] __attribute__((aligned(64)));

static volatile uint32_t stat_fills;
static volatile uint32_t stat_underruns;
static volatile uint32_t stat_worst_us;
static volatile uint32_t stat_total_us;
volatile uint32_t psp_audio_busy_us;

static uint32_t now_us(void) {
    return (uint32_t)sceKernelGetSystemTimeLow();
}

static void init_thread_fpu(void) {
    if (psp_fpu_init) {
        psp_fpu_init();
        return;
    }
    /* Fallback: RM=1 (toward zero), FS=1 (flush denormals), clear trap enables/causes */
    unsigned fcsr;
    __asm__ volatile("cfc1 %0, $31" : "=r"(fcsr));
    fcsr = (fcsr & ~(3u | 0x1F80u | 0x3F000u)) | 1u | (1u << 24);
    __asm__ volatile("ctc1 %0, $31" : : "r"(fcsr));
}

static int audio_thread(SceSize args, void *argp) {
    const uint32_t period_us = (uint32_t)((uint64_t)PSP_AUDIO_FRAMES * 1000000u / PSP_AUDIO_SAMPLE_RATE);
    uint32_t due = 0;
    int cur = 0;
    (void)args;
    (void)argp;

    init_thread_fpu();

    while (running) {
        if (paused) {
            memset(buf[cur], 0, sizeof(buf[cur]));
            sceAudioOutputPannedBlocking(audio_ch, 0, 0, buf[cur]);
            due = 0;
            cur ^= 1;
            continue;
        }

        uint32_t t0 = now_us();
        if (fill_fn) {
            fill_fn(buf[cur], PSP_AUDIO_FRAMES);
        } else {
            memset(buf[cur], 0, sizeof(buf[cur]));
        }
        uint32_t dt = now_us() - t0;

        if (dt > stat_worst_us) stat_worst_us = dt;
        stat_total_us += dt;
        psp_audio_busy_us += dt;
        stat_fills++;

        if (due && (int32_t)(now_us() - due) > 0) {
            stat_underruns++;
        }

        sceAudioOutputPannedBlocking(audio_ch, vol_left, vol_right, buf[cur]);
        due = now_us() + period_us;
        cur ^= 1;
    }
    return 0;
}

static int ahead_thread(SceSize args, void *argp) {
    (void)args;
    (void)argp;
    while (running) {
        if (paused || !ahead_fn()) sceKernelDelayThread(20000);
    }
    return 0;
}

void psp_audio_hw_delay(int us) { sceKernelDelayThread((SceUInt)us); }

int psp_audio_hw_start(PspAudioFill fill, PspAudioAhead ahead) {
    int ch;
    if (thid >= 0) return 0;

    fill_fn = fill;
    paused = 0;
    stat_fills = 0;
    stat_underruns = 0;
    stat_worst_us = 0;
    stat_total_us = 0;

    sema = sceKernelCreateSema("cvs2_audio_lock", 0, 1, 1, NULL);
    if (sema < 0) {
        psp_log("[audio] sceKernelCreateSema failed\n");
        return -1;
    }

    ch = sceAudioChReserve(PSP_AUDIO_NEXT_CHANNEL, PSP_AUDIO_FRAMES, PSP_AUDIO_FORMAT_STEREO);
    if (ch < 0) {
        psp_log("[audio] sceAudioChReserve failed\n");
        sceKernelDeleteSema(sema);
        sema = -1;
        return -1;
    }
    audio_ch = ch;
    running = 1;

    /* Priority 0x12 sits above the game thread (0x20) to prevent starvation. */
    thid = sceKernelCreateThread("cvs2_audio", audio_thread, 0x12, 0x10000,
                                 PSP_THREAD_ATTR_USER | PSP_THREAD_ATTR_VFPU, NULL);
    if (thid < 0 || sceKernelStartThread(thid, 0, NULL) < 0) {
        psp_log("[audio] audio thread start failed\n");
        running = 0;
        if (thid >= 0) {
            sceKernelDeleteThread(thid);
            thid = -1;
        }
        sceAudioChRelease(audio_ch);
        audio_ch = -1;
        sceKernelDeleteSema(sema);
        sema = -1;
        return -1;
    }

    /* Below the mixer, above the game; without it the mixer reads for itself. */
    ahead_fn = ahead;
    if (ahead) {
        ahead_thid = sceKernelCreateThread("cvs2_music", ahead_thread, 0x13, 0x4000, PSP_THREAD_ATTR_USER, NULL);
        if (ahead_thid >= 0) sceKernelStartThread(ahead_thid, 0, NULL);
    }

    {
        char msg[96];
        sniprintf(msg, sizeof(msg), "[audio] sceAudio ch=%d %d Hz, %d frames/buffer\n",
                  audio_ch, PSP_AUDIO_SAMPLE_RATE, PSP_AUDIO_FRAMES);
        psp_log(msg);
    }
    return 0;
}

void psp_audio_hw_stop(void) {
    if (thid < 0) return;
    running = 0;
    paused = 0;
    if (ahead_thid >= 0) {
        sceKernelWaitThreadEnd(ahead_thid, NULL);
        sceKernelDeleteThread(ahead_thid);
        ahead_thid = -1;
    }
    sceKernelWaitThreadEnd(thid, NULL);
    sceKernelDeleteThread(thid);
    thid = -1;

    if (audio_ch >= 0) {
        while (sceAudioChRelease(audio_ch) < 0) {
            sceKernelDelayThread(1000);
        }
        audio_ch = -1;
    }
    if (sema >= 0) {
        sceKernelDeleteSema(sema);
        sema = -1;
    }
    fill_fn = NULL;
}

void psp_audio_hw_pause(int on) {
    paused = on ? 1 : 0;
}

int psp_audio_hw_is_paused(void) {
    return paused;
}

void psp_audio_hw_lock(void) {
    if (sema >= 0) sceKernelWaitSema(sema, 1, NULL);
}

void psp_audio_hw_unlock(void) {
    if (sema >= 0) sceKernelSignalSema(sema, 1);
}

void psp_audio_hw_set_volume(int left, int right) {
    if (left < 0) left = 0;
    if (left > PSP_AUDIO_VOLUME_MAX) left = PSP_AUDIO_VOLUME_MAX;
    if (right < 0) right = 0;
    if (right > PSP_AUDIO_VOLUME_MAX) right = PSP_AUDIO_VOLUME_MAX;
    vol_left = left;
    vol_right = right;
}

void psp_audio_hw_get_stats(PspAudioHwStats *out) {
    if (!out) return;
    out->fills = stat_fills;
    out->underruns = stat_underruns;
    out->worst_fill_us = stat_worst_us;
    out->total_fill_us = stat_total_us;
    out->busy_us = psp_audio_busy_us;
    out->channel = audio_ch;
    out->running = running;
    out->paused = paused;
}

void psp_audio_hw_report(void) {
    static uint32_t last_t;
    char b[192];
    uint32_t t = now_us();
    uint32_t wall = last_t ? (t - last_t) : 0;
    uint32_t per = 0;
    uint32_t f = stat_fills;
    uint32_t tot = stat_total_us;
    uint32_t worst = stat_worst_us;

    if (wall) {
        per = (uint32_t)((uint64_t)tot * 16683u / wall);
    }
    sniprintf(b, sizeof(b),
              "[audio] fills %u, mean %u us, worst %u us, underruns %u; mix %u.%02u ms/frame over %u ms\n",
              (unsigned)f, (unsigned)(f ? tot / f : 0), (unsigned)worst,
              (unsigned)stat_underruns,
              (unsigned)(per / 1000), (unsigned)((per % 1000) / 10),
              (unsigned)(wall / 1000));
    psp_log(b);
    stat_fills = 0;
    stat_worst_us = 0;
    stat_total_us = 0;
    last_t = t;
}
