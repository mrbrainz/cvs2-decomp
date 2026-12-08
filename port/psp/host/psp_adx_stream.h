/* Streaming CRI ADX (type 3, 4-bit, 18-byte block) decoder over a < 256 KB
 * sector ring buffer (clang o32). Supports seamless v3 loop start/end without
 * allocating full-track PCM. */
#ifndef PSP_ADX_STREAM_H
#define PSP_ADX_STREAM_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PSP_ADX_SECTOR_SIZE 2048u
#define PSP_ADX_RING_BYTES  (64u * 1024u)  /* 64 KB (32 sectors) < 256 KB */
#define PSP_ADX_AHEAD       8192u          /* one read ahead of the decoder */
#define PSP_ADX_MAX_CH      2
#define PSP_ADX_RS_BUF      1024           /* decoded stereo frames for resampler */

typedef int (*PspAdxReadFn)(void *ctx, uint32_t offset, void *dst, uint32_t size);

typedef struct PspAdxHeader {
    int channels;
    uint32_t rate;
    uint32_t total_samples;
    uint32_t highpass_hz;
    uint32_t data_offset;
    int has_loop;
    uint32_t loop_start;
    uint32_t loop_end;     /* exclusive */
    int c1;                /* Q12 prediction coeff 1 */
    int c2;                /* Q12 prediction coeff 2 */
} PspAdxHeader;

typedef struct PspAdxStream {
    PspAdxHeader h;
    PspAdxReadFn read_fn;
    void *read_ctx;
    uint32_t stream_size;

    int loop_enable;
    int loop_carry;        /* 1 = carry ADPCM history across loop, 0 = restore */
    int ended;
    uint32_t loops;
    uint32_t cur_sample;

    /* ADPCM decoder state */
    int32_t hist[PSP_ADX_MAX_CH][2];
    int32_t loop_hist[PSP_ADX_MAX_CH][2];
    int loop_hist_saved;
    int16_t blk_pcm[PSP_ADX_MAX_CH][32];
    int blk_pos;           /* next unread sample in blk_pcm (0..32) */
    int blk_len;           /* valid samples in blk_pcm (0..32) */

    /* Sector-aligned ring buffer (< 256 KB) */
    uint8_t ring[PSP_ADX_RING_BYTES];
    uint32_t ring_head;
    uint32_t ring_len;
    uint32_t ring_file_off;

    /* Resampler state (32.32 fixed-point, ADX rate -> out_rate) */
    int16_t rs_buf[PSP_ADX_RS_BUF * 2];
    int rs_fill;
    int32_t rs_pi;
    int32_t rs_si;
    uint32_t rs_pf;
    uint32_t rs_sf;
    int rs_out_rate;
    uint32_t played_frames;
} PspAdxStream;

int psp_adx_open_stream(PspAdxStream *s, PspAdxReadFn read_fn, void *ctx,
                        uint32_t stream_size, int loop_enable);
int psp_adx_open_mem(PspAdxStream *s, const uint8_t *buf, uint32_t size,
                     int loop_enable);
void psp_adx_close(PspAdxStream *s);

/* Reading ahead with the read itself outside the caller's lock: bytes wanted
 * at *off (0 = enough buffered), then the bytes read there. */
uint32_t psp_adx_ahead_want(const PspAdxStream *s, uint32_t *off);
void psp_adx_ahead_put(PspAdxStream *s, uint32_t off, const uint8_t *src, uint32_t n);

/* Decode up to max_frames stereo s16 frames at the ADX's native sample rate.
 * Returns frames written (0 if ended). */
int psp_adx_decode(PspAdxStream *s, int16_t *out_stereo, int max_frames);

/* Render `frames` stereo int32 frames at `out_rate` using 32.32 fixed-point
 * linear interpolation, overwriting `out_stereo`. */
void psp_adx_render(PspAdxStream *s, int32_t *out_stereo, int frames,
                    int out_rate, int gain_q12, int mono);

#ifdef __cplusplus
}
#endif

#endif /* PSP_ADX_STREAM_H */
