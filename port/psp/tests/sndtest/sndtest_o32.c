/* o32 test suite for P21 (clang o32):
 * 1. Streaming ADX decode & seamless loop with < 256 KB ring RAM
 * 2. Lazy VAG 16-byte block decode & fixed-point pitch resampling
 * 3. expf dB gain table finite & strictly monotonic (no PSPSDK powf)
 * 4. -2.5 dBFS soft-knee limiter producing 0 clipped samples under overdrive
 * 5. PCM_CAPTURE / sceAudio output telemetry on PPSSPP */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "psp_adx_stream.h"
#include "psp_audio_hw.h"
#include "psp_fpu.h"
#include "psp_snd.h"
#include "psp_vag_mix.h"

void psp_log(const char *s);
void sndtest_report(const char *name, int pass, int d1, int d2);
void sndtest_sleep_ms(int ms);

static int fails;
#define CHECK(cond) do { \
    if (!(cond)) { \
        char _b[160]; \
        snprintf(_b, sizeof _b, "FAIL line %d: %s\n", __LINE__, #cond); \
        psp_log(_b); \
        fails++; \
    } \
} while (0)

static void put_be16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v >> 8);
    p[1] = (uint8_t)(v & 0xFF);
}

static void put_be32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)(v & 0xFF);
}

/* Build a valid mono CRI ADX v3 stream in `buf` with `nblocks` 18-byte blocks
 * (32 samples/block) and loop from block `loop_blk` to end. */
static uint32_t build_test_adx(uint8_t *buf, uint32_t rate, int nblocks, int loop_blk) {
    uint32_t hdr_off = 0x2C;  /* data starts at 0x30 */
    uint32_t total_samples = (uint32_t)nblocks * 32u;
    uint32_t loop_start = (uint32_t)loop_blk * 32u;
    uint32_t loop_end = total_samples - 1u;
    uint32_t data_start = hdr_off + 4u;

    memset(buf, 0, data_start + (uint32_t)nblocks * 18u);
    buf[0] = 0x80;
    buf[1] = 0x00;
    put_be16(buf + 2, (uint16_t)hdr_off);
    buf[4] = 3;   /* CRI type 3 */
    buf[5] = 18;  /* 18 bytes/block */
    buf[6] = 4;   /* 4-bit */
    buf[7] = 1;   /* mono */
    put_be32(buf + 8, rate);
    put_be32(buf + 12, total_samples);
    put_be16(buf + 16, 500);
    buf[0x12] = 3; /* v3 loop flag */
    put_be32(buf + 0x18, 1); /* loop enabled */
    put_be32(buf + 0x1C, loop_start);
    put_be32(buf + 0x20, data_start + (uint32_t)loop_blk * 18u);
    put_be32(buf + 0x24, loop_end);
    put_be32(buf + 0x28, data_start + (uint32_t)nblocks * 18u);

    for (int b = 0; b < nblocks; b++) {
        uint8_t *p = buf + data_start + (uint32_t)b * 18u;
        put_be16(p, 0x0300); /* scale = 0x301 */
        for (int i = 0; i < 16; i++) {
            uint8_t nib_hi = (uint8_t)(((b * 3 + i) & 0x7) + 1);
            uint8_t nib_lo = (uint8_t)((15 - ((b + i) & 0x7)) & 0xF);
            p[2 + i] = (uint8_t)((nib_hi << 4) | nib_lo);
        }
    }
    return data_start + (uint32_t)nblocks * 18u;
}

typedef struct TestAdxCtx {
    const uint8_t *data;
    uint32_t size;
    uint32_t read_calls;
    uint32_t max_read;
} TestAdxCtx;

static int test_adx_read(void *ctx, uint32_t offset, void *dst, uint32_t size) {
    TestAdxCtx *c = (TestAdxCtx *)ctx;
    if (offset >= c->size) return 0;
    if (offset + size > c->size) size = c->size - offset;
    memcpy(dst, c->data + offset, size);
    c->read_calls++;
    if (size > c->max_read) c->max_read = size;
    return (int)size;
}

static void test_adx_stream_and_loop(void) {
    int before = fails;
    static uint8_t adx_buf[4096];
    static PspAdxStream st;
    int16_t pcm[256 * 2];
    int32_t rs_out[128 * 2];

    CHECK(sizeof(PspAdxStream) < 256u * 1024u);
    CHECK(PSP_ADX_RING_BYTES < 256u * 1024u);

    uint32_t sz = build_test_adx(adx_buf, 44100, 10, 2); /* 320 samples, loop 64..320 */
    TestAdxCtx ctx = { adx_buf, sz, 0, 0 };

    CHECK(psp_adx_open_stream(&st, test_adx_read, &ctx, sz, 1) == 0);
    CHECK(st.h.has_loop == 1);
    CHECK(st.h.loop_start == 64);
    CHECK(st.h.loop_end == 320);

    int nonzero = 0;
    for (int iter = 0; iter < 5; iter++) {
        int got = psp_adx_decode(&st, pcm, 256);
        CHECK(got == 256);
        for (int i = 0; i < got * 2; i++) {
            if (pcm[i] != 0) nonzero++;
        }
    }
    CHECK(nonzero > 100);
    CHECK(st.loops >= 3);
    CHECK(ctx.read_calls >= 1);
    CHECK(ctx.max_read <= PSP_ADX_RING_BYTES);

    psp_adx_render(&st, rs_out, 128, 48000, 4096, 0);
    int rs_nz = 0;
    for (int i = 0; i < 128 * 2; i++) {
        if (rs_out[i] != 0) rs_nz++;
    }
    CHECK(rs_nz > 10);

    int loops = (int)st.loops;
    psp_adx_close(&st);
    sndtest_report("adx_stream_loop", fails == before, (int)sizeof(PspAdxStream), loops);
}

static void build_test_vag(uint8_t *bd, int nblocks, int loop_blk) {
    for (int b = 0; b < nblocks; b++) {
        uint8_t *p = bd + b * 16;
        uint8_t fl = 0;
        if (b == loop_blk) fl |= 4;
        if (b == nblocks - 1) fl |= 3; /* end + loop */
        p[0] = 0x11; /* filter 1, shift 1 */
        p[1] = fl;
        for (int i = 0; i < 14; i++) {
            p[2 + i] = (uint8_t)(((i & 3) + 1) | (((3 - (i & 3)) + 1) << 4));
        }
    }
}

static void test_vag_lazy_and_resample(void) {
    int before = fails;
    uint8_t bd[64];
    PspVagSample smp;
    PspVagMixer mix;
    int32_t out[256 * 2];

    build_test_vag(bd, 4, 1); /* 4 blocks = 112 samples, loop from block 1 */
    CHECK(psp_vag_parse(bd, sizeof(bd), 0, 22050, &smp) == 0);
    CHECK(smp.nblk == 4);
    CHECK(smp.looped == 1);
    CHECK(smp.first_len == 112);

    psp_vag_mix_init(&mix, 44100);
    int v = psp_vag_mix_play(&mix, &smp, 0, 0x40);
    CHECK(v >= 0);

    memset(out, 0, sizeof(out));
    psp_vag_mix_render(&mix, out, 256);

    int nz = 0;
    for (int i = 0; i < 256 * 2; i++) {
        if (out[i] != 0) nz++;
    }
    CHECK(nz > 100);
    CHECK(mix.voices[v].active == 1);

    sndtest_report("vag_lazy_resample", fails == before, smp.len, nz);
}

static void test_db_gain_expf(void) {
    int before = fails;
    float prev = psp_vag_db10_to_gain(-990);
    CHECK(isfinite(prev) && prev > 0.0f);
    CHECK(psp_vag_db10_to_gain(-1000) == 0.0f);

    float g0 = psp_vag_db10_to_gain(0);
    float gm200 = psp_vag_db10_to_gain(-200);
    CHECK(fabsf(g0 - 1.0f) < 1e-5f);
    CHECK(fabsf(gm200 - 0.1f) < 1e-4f);

    int mono_ok = 1;
    for (int db = -980; db <= 60; db += 10) {
        float g = psp_vag_db10_to_gain(db);
        if (!isfinite(g) || g <= prev) {
            mono_ok = 0;
            break;
        }
        prev = g;
    }
    CHECK(mono_ok);
    sndtest_report("db_gain_expf", fails == before, (int)(g0 * 1000.0f), (int)(gm200 * 1000.0f));
}

static void test_soft_knee_limiter(void) {
    int before = fails;
    int32_t in_buf[16 * 2];
    int16_t out_buf[16 * 2];
    PspPcmStats st;

    memset(&st, 0, sizeof(st));
    for (int i = 0; i < 8; i++) {
        in_buf[2 * i] = i * 3000;       /* 0..21000 <= KNEE (24576) */
        in_buf[2 * i + 1] = -i * 3000;
    }
    for (int i = 8; i < 16; i++) {
        int32_t ov = 30000 + (i - 8) * 20000; /* 30000..170000 overdrive */
        in_buf[2 * i] = ov;
        in_buf[2 * i + 1] = -ov;
    }

    psp_vag_soft_limit(in_buf, out_buf, 16, &st);

    for (int i = 0; i < 8; i++) {
        CHECK(out_buf[2 * i] == in_buf[2 * i]);
        CHECK(out_buf[2 * i + 1] == in_buf[2 * i + 1]);
    }
    for (int i = 8; i < 16; i++) {
        CHECK(out_buf[2 * i] > PSP_VAG_SOFT_KNEE && out_buf[2 * i] < 32767);
        CHECK(out_buf[2 * i + 1] < -PSP_VAG_SOFT_KNEE && out_buf[2 * i + 1] > -32767);
    }
    CHECK(st.clipped_samples == 0);
    CHECK(st.soft_limited_samples == 16);
    CHECK(st.peak_in == 170000);
    CHECK(st.peak_out > PSP_VAG_SOFT_KNEE && st.peak_out < 32767);

    sndtest_report("soft_knee_limiter", fails == before, (int)st.peak_out, (int)st.clipped_samples);
}

static void test_sceaudio_pcm_capture(void) {
    int before = fails;
    static uint8_t adx_buf[4096];
    uint8_t bd[64];
    PspVagSample smp;
    PspPcmStats st;
    PspAudioHwStats hw;

    uint32_t sz = build_test_adx(adx_buf, 44100, 10, 2);
    build_test_vag(bd, 4, 1);
    CHECK(psp_vag_parse(bd, sizeof(bd), 0, 22050, &smp) == 0);

    CHECK(psp_snd_init(1) == 0);
    CHECK(psp_snd_bgm_start_mem(adx_buf, sz, 1) == 0);
    CHECK(psp_snd_vag_play(&smp, 0, 0x40) >= 0);

    sndtest_sleep_ms(350);

    psp_snd_pcm_stats(&st);
    psp_audio_hw_get_stats(&hw);

    CHECK(hw.channel >= 0);
    CHECK(hw.running == 1);
    CHECK(hw.fills >= 5);
    CHECK(st.frames_mixed >= 5u * PSP_AUDIO_FRAMES);
    CHECK(st.peak_out > 0);
    CHECK(st.clipped_samples == 0);

    psp_audio_hw_pause(1);
    CHECK(psp_audio_hw_is_paused() == 1);
    sndtest_sleep_ms(50);
    psp_audio_hw_pause(0);
    CHECK(psp_audio_hw_is_paused() == 0);

    psp_snd_report();
    psp_snd_shutdown();
    sndtest_report("sceaudio_pcm_capture", fails == before, (int)hw.fills, (int)st.peak_out);
}

int sndtest_run_o32(void) {
    fails = 0;
    psp_fpu_init();

    test_adx_stream_and_loop();
    test_vag_lazy_and_resample();
    test_db_gain_expf();
    test_soft_knee_limiter();
    test_sceaudio_pcm_capture();

    return fails;
}
