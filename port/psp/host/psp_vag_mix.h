/* Lazy in-place SPU2 VAG 16-byte block decoder, fixed-point linear-interpolating
 * voice mixer, expf dB gain conversion, -2.5 dBFS soft-knee limiter, and
 * PCM_CAPTURE peak/clip/underrun telemetry (clang o32). */
#ifndef PSP_VAG_MIX_H
#define PSP_VAG_MIX_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PSP_VAG_VOICES    48
#define PSP_VAG_SOFT_KNEE 24576              /* -2.5 dBFS of 32767 */
#define PSP_VAG_SOFT_ROOM (32767 - 24576)    /* 8191 */

typedef struct PspVagSample {
    const uint8_t *bd_base;  /* first 16-byte ADPCM block in BD */
    int nblk;
    int loop_blk;
    int looped;
    int rate;
    int first_len;           /* 28 * nblk */
    int len;                 /* first_len + loop tail if looped */
    int loop_start;          /* first_len if looped */
    uint32_t gen;
} PspVagSample;

typedef struct PspVagDec {
    const PspVagSample *z;
    uint32_t gen;
    int blk;                 /* logical block in buf[28..55]; buf[0..27] holds blk-1 when prev */
    int prev;
    int32_t h1, h2;
    int e_ok;
    int l_ok;              /* l0 holds the first sample of the loop (block nblk) */
    int16_t l0;
    int32_t e1, e2;
    int16_t e[28];
    int16_t buf[56];
} PspVagDec;

typedef struct PspVagVoice {
    int active;
    int paused;
    const PspVagSample *src;
    PspVagDec dec;
    int32_t pi, si;          /* 32.32 fixed-point sample position & step */
    uint32_t pf, sf;
    int gl_q12, gr_q12;      /* target Q12 stereo gains */
    int cl_q12, cr_q12;      /* smoothed Q12 stereo gains */
    int pan;
    int db10;
    int kill;
} PspVagVoice;

typedef struct PspVagMixer {
    PspVagVoice voices[PSP_VAG_VOICES];
    int out_rate;
    int sfx_gain_q12;
    int mono;
} PspVagMixer;

typedef struct PspPcmStats {
    uint32_t peak_in;
    uint32_t peak_out;
    uint32_t clipped_samples;
    uint32_t soft_limited_samples;
    uint32_t frames_mixed;
    uint32_t underruns;
    uint32_t fills;
    uint32_t worst_fill_us;
} PspPcmStats;

/* Parse 16-byte SPU2 VAG blocks in place without allocating PCM. 0 ok, -1 err. */
int psp_vag_parse(const uint8_t *bd, uint32_t limit, uint32_t off, int rate,
                  PspVagSample *out);

void psp_vag_dec_init(PspVagDec *d);
int  psp_vag_dec_window(PspVagDec *d, const PspVagSample *z, int lo, int hi);
static inline int psp_vag_dec_fast(const PspVagDec *d, const PspVagSample *z, int lo) {
    int base = 28 * (d->blk - 1);
    if (d->z != z || d->gen != z->gen ||
        lo < (d->prev ? base : base + 28) || lo + 3 >= base + 56) {
        return -1;
    }
    return lo - base;
}
int16_t psp_vag_dec_get(PspVagDec *d, const PspVagSample *z, int i);

/* 10^(db10/200) computed via expf (avoiding broken PSPSDK powf). */
float psp_vag_db10_to_gain(int db10);

void psp_vag_mix_init(PspVagMixer *m, int out_rate);
void psp_vag_mix_set_gain(PspVagMixer *m, float sfx_gain);
void psp_vag_mix_set_mono(PspVagMixer *m, int mono);
int  psp_vag_mix_play(PspVagMixer *m, const PspVagSample *sample, int db10, int pan);
void psp_vag_mix_stop(PspVagMixer *m, int voice);
void psp_vag_mix_stop_all(PspVagMixer *m);
void psp_vag_mix_render(PspVagMixer *m, int32_t *out_stereo, int frames);

/* -2.5 dBFS soft-knee limiter + s16 conversion + PCM_CAPTURE peak/clip stats. */
void psp_vag_soft_limit(const int32_t *in_stereo, int16_t *out_stereo,
                        int frames, PspPcmStats *stats);

#ifdef __cplusplus
}
#endif

#endif /* PSP_VAG_MIX_H */
