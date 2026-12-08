/* PSP audio engine wiring psp_adx_stream + psp_vag_mix + psp_audio_hw (clang o32). */
#include "psp_snd.h"
#include "psp_audio_hw.h"
#include <stdio.h>
#include <string.h>

static struct {
    int init;
    int hw_open;
    PspAdxStream bgm;
    int bgm_active;
    int bgm_paused;
    int bgm_db10;
    float bgm_gain;
    FILE *bgm_file;
    volatile int bgm_reading;   /* bgm_ahead is in read_fn, without the lock */
    unsigned bgm_gen;

    PspVagMixer mixer;
    float master_vol;
    float bgm_vol;
    float sfx_vol;
    int mono;

    PspPcmStats stats;
    int32_t mix_scratch[PSP_AUDIO_FRAMES * 2];
} S;

static void lock_audio(void) {
    if (S.hw_open) psp_audio_hw_lock();
}

static void unlock_audio(void) {
    if (S.hw_open) psp_audio_hw_unlock();
}

static int file_read_fn(void *ctx, uint32_t offset, void *dst, uint32_t size) {
    FILE *f = (FILE *)ctx;
    if (!f) return -1;
    if (fseek(f, (long)offset, SEEK_SET) != 0) return -1;
    size_t got = fread(dst, 1, size, f);
    return (int)got;
}

static void close_bgm_locked(void) {
    while (S.bgm_reading) psp_audio_hw_delay(200);
    S.bgm_gen++;
    if (S.bgm_active) {
        psp_adx_close(&S.bgm);
        S.bgm_active = 0;
    }
    if (S.bgm_file) {
        fclose(S.bgm_file);
        S.bgm_file = NULL;
    }
}

/* Music thread: a slow memory stick read then holds up neither the mixer nor
 * the game. 1 = read something. */
static int bgm_ahead(void) {
    static uint8_t buf[PSP_ADX_AHEAD] __attribute__((aligned(64)));
    PspAdxReadFn fn;
    void *ctx;
    uint32_t off = 0, n;
    unsigned gen;
    int got;
    lock_audio();
    n = S.bgm_active ? psp_adx_ahead_want(&S.bgm, &off) : 0;
    fn = S.bgm.read_fn;
    ctx = S.bgm.read_ctx;
    gen = S.bgm_gen;
    if (n) S.bgm_reading = 1;
    unlock_audio();
    if (!n) return 0;
    got = fn(ctx, off, buf, n);
    S.bgm_reading = 0;
    lock_audio();
    if (got > 0 && gen == S.bgm_gen && S.bgm_active) psp_adx_ahead_put(&S.bgm, off, buf, (uint32_t)got);
    unlock_audio();
    return got > 0;
}

static void update_sfx_gain_locked(void) {
    psp_vag_mix_set_gain(&S.mixer, S.master_vol * S.sfx_vol);
}

void psp_snd_mix_block(int16_t *dst, int frames) {
    if (!dst || frames <= 0) return;
    if (!S.init) {
        memset(dst, 0, sizeof(int16_t) * 2 * (size_t)frames);
        return;
    }

    int pos = 0;
    while (pos < frames) {
        int chunk = frames - pos;
        if (chunk > PSP_AUDIO_FRAMES) chunk = PSP_AUDIO_FRAMES;

        lock_audio();
        if (S.bgm_active && !S.bgm_paused && !S.bgm.ended) {
            int bgm_q12 = (int)(S.bgm_gain * S.bgm_vol * S.master_vol * 4096.0f);
            psp_adx_render(&S.bgm, S.mix_scratch, chunk,
                           PSP_AUDIO_SAMPLE_RATE, bgm_q12, S.mono);
        } else {
            memset(S.mix_scratch, 0, sizeof(int32_t) * 2 * (size_t)chunk);
        }
        psp_vag_mix_render(&S.mixer, S.mix_scratch, chunk);
        psp_vag_soft_limit(S.mix_scratch, dst + 2 * pos, chunk, &S.stats);
        unlock_audio();

        pos += chunk;
    }
}

int psp_snd_init(int open_device) {
    if (S.init) return 0;
    memset(&S, 0, sizeof(S));
    psp_vag_mix_init(&S.mixer, PSP_AUDIO_SAMPLE_RATE);
    S.master_vol = 1.0f;
    S.bgm_vol = 1.0f;
    S.sfx_vol = 1.0f;
    S.bgm_gain = 1.0f;
    update_sfx_gain_locked();
    S.init = 1;

    if (open_device) {
        if (psp_audio_hw_start(psp_snd_mix_block, bgm_ahead) != 0) {
            S.init = 0;
            return -1;
        }
        S.hw_open = 1;
    }
    return 0;
}

void psp_snd_shutdown(void) {
    if (!S.init) return;
    if (S.hw_open) {
        psp_audio_hw_stop();
        S.hw_open = 0;
    }
    close_bgm_locked();
    psp_vag_mix_stop_all(&S.mixer);
    S.init = 0;
}

int psp_snd_bgm_start(const char *path, int loop) {
    if (!S.init || !path) return -1;
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    if (fseek(f, 0, SEEK_END) != 0) {
        fclose(f);
        return -1;
    }
    long sz = ftell(f);
    if (sz <= 0) {
        fclose(f);
        return -1;
    }

    lock_audio();
    close_bgm_locked();
    S.bgm_file = f;
    if (psp_adx_open_stream(&S.bgm, file_read_fn, f, (uint32_t)sz, loop) != 0) {
        close_bgm_locked();
        unlock_audio();
        return -1;
    }
    S.bgm_active = 1;
    S.bgm_paused = 0;
    unlock_audio();
    return 0;
}

int psp_snd_bgm_start_mem(const uint8_t *adx, uint32_t size, int loop) {
    if (!S.init || !adx || size == 0) return -1;
    lock_audio();
    close_bgm_locked();
    int r = psp_adx_open_mem(&S.bgm, adx, size, loop);
    if (r == 0) {
        S.bgm_active = 1;
        S.bgm_paused = 0;
    }
    unlock_audio();
    return r;
}

int psp_snd_bgm_start_stream(PspAdxReadFn read_fn, void *ctx, uint32_t size, int loop) {
    if (!S.init || !read_fn || size == 0) return -1;
    lock_audio();
    close_bgm_locked();
    int r = psp_adx_open_stream(&S.bgm, read_fn, ctx, size, loop);
    if (r == 0) {
        S.bgm_active = 1;
        S.bgm_paused = 0;
    }
    unlock_audio();
    return r;
}

void psp_snd_bgm_stop(void) {
    if (!S.init) return;
    lock_audio();
    close_bgm_locked();
    unlock_audio();
}

void psp_snd_bgm_pause(int paused) {
    if (!S.init) return;
    lock_audio();
    S.bgm_paused = paused ? 1 : 0;
    unlock_audio();
}

void psp_snd_bgm_set_vol(int db10) {
    if (!S.init) return;
    lock_audio();
    S.bgm_db10 = db10;
    S.bgm_gain = psp_vag_db10_to_gain(db10);
    unlock_audio();
}

int psp_snd_bgm_loops(void) {
    return S.bgm_active ? (int)S.bgm.loops : 0;
}

int psp_snd_vag_play(const PspVagSample *sample, int db10, int pan) {
    if (!S.init) return -1;
    lock_audio();
    int v = psp_vag_mix_play(&S.mixer, sample, db10, pan);
    unlock_audio();
    return v;
}

void psp_snd_vag_stop(int voice) {
    if (!S.init) return;
    lock_audio();
    psp_vag_mix_stop(&S.mixer, voice);
    unlock_audio();
}

void psp_snd_vag_stop_all(void) {
    if (!S.init) return;
    lock_audio();
    psp_vag_mix_stop_all(&S.mixer);
    unlock_audio();
}

void psp_snd_set_master_vol(float gain) {
    if (!S.init) return;
    lock_audio();
    S.master_vol = gain < 0.0f ? 0.0f : gain;
    update_sfx_gain_locked();
    unlock_audio();
}

void psp_snd_set_bgm_vol(float gain) {
    if (!S.init) return;
    lock_audio();
    S.bgm_vol = gain < 0.0f ? 0.0f : gain;
    unlock_audio();
}

void psp_snd_set_sfx_vol(float gain) {
    if (!S.init) return;
    lock_audio();
    S.sfx_vol = gain < 0.0f ? 0.0f : gain;
    update_sfx_gain_locked();
    unlock_audio();
}

void psp_snd_set_mono(int mono) {
    if (!S.init) return;
    lock_audio();
    S.mono = mono ? 1 : 0;
    psp_vag_mix_set_mono(&S.mixer, S.mono);
    unlock_audio();
}

void psp_snd_pcm_stats(PspPcmStats *out) {
    if (!out) return;
    lock_audio();
    *out = S.stats;
    unlock_audio();
    if (S.hw_open) {
        PspAudioHwStats hw;
        psp_audio_hw_get_stats(&hw);
        out->underruns = hw.underruns;
        out->fills = hw.fills;
        out->worst_fill_us = hw.worst_fill_us;
    }
}

void psp_snd_pcm_stats_reset(void) {
    lock_audio();
    memset(&S.stats, 0, sizeof(S.stats));
    unlock_audio();
}

void psp_snd_report(void) {
    if (S.hw_open) {
        psp_audio_hw_report();
    }
}
