/* Streaming CRI ADX decoder over a 64 KB sector ring buffer (clang o32). */
#include "psp_adx_stream.h"
#include <math.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define RING_MASK (PSP_ADX_RING_BYTES - 1u)

static uint32_t be32(const uint8_t *b) {
    return ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) |
           ((uint32_t)b[2] << 8) | (uint32_t)b[3];
}

static unsigned be16(const uint8_t *b) {
    return ((unsigned)b[0] << 8) | (unsigned)b[1];
}

static int clamp16(int s) {
    return s < -32768 ? -32768 : (s > 32767 ? 32767 : s);
}

static int mem_read_fn(void *ctx, uint32_t offset, void *dst, uint32_t size) {
    const uint8_t *base = (const uint8_t *)ctx;
    memcpy(dst, base + offset, size);
    return (int)size;
}

static void ring_reset(PspAdxStream *s, uint32_t file_off) {
    /* Align read start to sector boundary if possible for clean I/O. */
    uint32_t aligned = file_off & ~(PSP_ADX_SECTOR_SIZE - 1u);
    uint32_t skip = file_off - aligned;
    s->ring_head = 0;
    s->ring_len = 0;
    s->ring_file_off = aligned;

    if (aligned < s->stream_size && s->read_fn) {
        uint32_t want = PSP_ADX_RING_BYTES / 2u;
        uint32_t avail = s->stream_size - aligned;
        if (want > avail) want = avail;
        int got = s->read_fn(s->read_ctx, aligned, s->ring, want);
        if (got > 0) {
            s->ring_len = (uint32_t)got;
            if (skip <= s->ring_len) {
                s->ring_head = (s->ring_head + skip) & RING_MASK;
                s->ring_len -= skip;
                s->ring_file_off += skip;
            } else {
                s->ring_len = 0;
                s->ring_file_off = file_off;
            }
        }
    }
}

static void ring_refill(PspAdxStream *s) {
    uint32_t tail_file_off = s->ring_file_off + s->ring_len;
    uint32_t free_space = PSP_ADX_RING_BYTES - s->ring_len;
    if (free_space < PSP_ADX_SECTOR_SIZE || tail_file_off >= s->stream_size || !s->read_fn) {
        return;
    }

    uint32_t rem = s->stream_size - tail_file_off;
    if (free_space > rem) free_space = rem;

    /* Read up to 16 KB at a time to keep individual I/O calls bounded. */
    if (free_space > 16384u) free_space = 16384u;

    while (free_space > 0) {
        uint32_t tail_idx = (s->ring_head + s->ring_len) & RING_MASK;
        uint32_t contig = PSP_ADX_RING_BYTES - tail_idx;
        if (contig > free_space) contig = free_space;
        int got = s->read_fn(s->read_ctx, tail_file_off, s->ring + tail_idx, contig);
        if (got <= 0) break;
        s->ring_len += (uint32_t)got;
        tail_file_off += (uint32_t)got;
        free_space -= (uint32_t)got;
        if ((uint32_t)got < contig) break;
    }
}

uint32_t psp_adx_ahead_want(const PspAdxStream *s, uint32_t *off) {
    uint32_t n = PSP_ADX_AHEAD, rem;
    *off = s->ring_file_off + s->ring_len;
    if (s->ended || !s->read_fn || *off >= s->stream_size || PSP_ADX_RING_BYTES - s->ring_len < n) return 0;
    rem = s->stream_size - *off;
    return n < rem ? n : rem;
}

void psp_adx_ahead_put(PspAdxStream *s, uint32_t off, const uint8_t *src, uint32_t n) {
    uint32_t tail = (s->ring_head + s->ring_len) & RING_MASK, first = PSP_ADX_RING_BYTES - tail;
    if (off != s->ring_file_off + s->ring_len || n > PSP_ADX_RING_BYTES - s->ring_len) return;   /* the decoder moved */
    if (first > n) first = n;
    memcpy(s->ring + tail, src, first);
    memcpy(s->ring, src + first, n - first);
    s->ring_len += n;
}

static int ring_read_bytes(PspAdxStream *s, uint8_t *dst, uint32_t n) {
    if (s->ring_len < n) {
        ring_refill(s);
        if (s->ring_len < n) return -1;
    }
    uint32_t first = PSP_ADX_RING_BYTES - s->ring_head;
    if (first >= n) {
        memcpy(dst, s->ring + s->ring_head, n);
    } else {
        memcpy(dst, s->ring + s->ring_head, first);
        memcpy(dst + first, s->ring, n - first);
    }
    s->ring_head = (s->ring_head + n) & RING_MASK;
    s->ring_len -= n;
    s->ring_file_off += n;
    return 0;
}

static void ring_seek(PspAdxStream *s, uint32_t target_off) {
    if (target_off >= s->ring_file_off &&
        target_off <= s->ring_file_off + s->ring_len) {
        uint32_t delta = target_off - s->ring_file_off;
        s->ring_head = (s->ring_head + delta) & RING_MASK;
        s->ring_len -= delta;
        s->ring_file_off = target_off;
        return;
    }
    ring_reset(s, target_off);
}

static int decode_next_block(PspAdxStream *s) {
    uint8_t raw[18 * PSP_ADX_MAX_CH];
    int ch = s->h.channels;
    uint32_t frame_bytes = (uint32_t)(18 * ch);
    if (ring_read_bytes(s, raw, frame_bytes) < 0) return -1;

    for (int k = 0; k < ch; k++) {
        const uint8_t *p = raw + k * 18;
        int scale = (int)(be16(p) & 0x1FFFu) + 1;
        for (int i = 0; i < 32; i++) {
            int nib = (i & 1) ? (p[2 + (i >> 1)] & 0xF) : (p[2 + (i >> 1)] >> 4);
            if (nib & 8) nib -= 16;
            int val = nib * scale +
                      ((s->h.c1 * s->hist[k][0] + s->h.c2 * s->hist[k][1]) >> 12);
            val = clamp16(val);
            s->hist[k][1] = s->hist[k][0];
            s->hist[k][0] = val;
            s->blk_pcm[k][i] = (int16_t)val;
        }
    }
    s->blk_pos = 0;
    s->blk_len = 32;
    return 0;
}

static void seek_to_sample(PspAdxStream *s, uint32_t sample) {
    uint32_t blk_idx = sample / 32u;
    uint32_t skip = sample % 32u;
    uint32_t file_off = s->h.data_offset + blk_idx * (uint32_t)(18 * s->h.channels);
    ring_seek(s, file_off);
    s->blk_pos = 0;
    s->blk_len = 0;
    if (skip > 0 && decode_next_block(s) == 0) {
        s->blk_pos = (int)skip;
    }
    s->cur_sample = sample;
}

int psp_adx_open_stream(PspAdxStream *s, PspAdxReadFn read_fn, void *ctx,
                        uint32_t stream_size, int loop_enable) {
    uint8_t hdr[0x40];
    if (!s || !read_fn || stream_size < 0x20u) return -1;
    memset(s, 0, sizeof(*s));

    uint32_t hdr_read = stream_size < sizeof(hdr) ? stream_size : (uint32_t)sizeof(hdr);
    if (read_fn(ctx, 0, hdr, hdr_read) < 0x20) return -1;

    if (hdr[0] != 0x80) return -1;
    unsigned off = be16(hdr + 2);
    if (hdr[4] != 3 || hdr[5] != 18 || hdr[6] != 4) return -1;
    int ch = hdr[7];
    uint32_t rate = be32(hdr + 8);
    uint32_t total = be32(hdr + 12);
    uint32_t hp = be16(hdr + 16);
    if (ch < 1 || ch > PSP_ADX_MAX_CH || rate == 0 || off + 4u > stream_size) return -1;

    double a = sqrt(2.0) - cos(2.0 * M_PI * (double)hp / (double)rate);
    double b = sqrt(2.0) - 1.0;
    double c = (a - sqrt((a + b) * (a - b))) / b;

    s->h.channels = ch;
    s->h.rate = rate;
    s->h.total_samples = total;
    s->h.highpass_hz = hp;
    s->h.data_offset = off + 4u;
    s->h.c1 = (int)(c * 8192.0);
    s->h.c2 = (int)(c * c * -4096.0);

    if (hdr_read >= 0x28u && hdr[0x12] == 3 && off >= 0x28u && be32(hdr + 0x18) != 0) {
        s->h.has_loop = 1;
        s->h.loop_start = be32(hdr + 0x1C);
        s->h.loop_end = be32(hdr + 0x24) + 1u;
        if (s->h.loop_end > total) s->h.loop_end = total;
        if (s->h.loop_start >= s->h.loop_end) s->h.has_loop = 0;
    }

    s->read_fn = read_fn;
    s->read_ctx = ctx;
    s->stream_size = stream_size;
    s->loop_enable = loop_enable ? 1 : 0;
    s->loop_carry = 1;

    ring_reset(s, s->h.data_offset);
    return 0;
}

int psp_adx_open_mem(PspAdxStream *s, const uint8_t *buf, uint32_t size,
                     int loop_enable) {
    if (!buf) return -1;
    return psp_adx_open_stream(s, mem_read_fn, (void *)(uintptr_t)buf, size, loop_enable);
}

void psp_adx_close(PspAdxStream *s) {
    if (!s) return;
    memset(s, 0, sizeof(*s));
}

int psp_adx_decode(PspAdxStream *s, int16_t *out_stereo, int max_frames) {
    if (!s || !out_stereo || max_frames <= 0 || s->ended) return 0;

    int ch = s->h.channels;
    int written = 0;

    while (written < max_frames) {
        int do_loop = s->loop_enable && s->h.has_loop;
        uint32_t limit = do_loop ? s->h.loop_end : s->h.total_samples;

        if (s->cur_sample >= limit) {
            if (do_loop) {
                if (!s->loop_carry && s->loop_hist_saved) {
                    memcpy(s->hist, s->loop_hist, sizeof(s->hist));
                }
                seek_to_sample(s, s->h.loop_start);
                s->loops++;
            } else {
                s->ended = 1;
                break;
            }
        }

        if (s->blk_pos >= s->blk_len) {
            if (decode_next_block(s) < 0) {
                if (do_loop && s->cur_sample > s->h.loop_start) {
                    seek_to_sample(s, s->h.loop_start);
                    s->loops++;
                    continue;
                }
                s->ended = 1;
                break;
            }
        }

        if (s->h.has_loop && !s->loop_hist_saved &&
            s->cur_sample >= s->h.loop_start) {
            memcpy(s->loop_hist, s->hist, sizeof(s->hist));
            s->loop_hist_saved = 1;
        }

        int avail = s->blk_len - s->blk_pos;
        uint32_t to_limit = limit - s->cur_sample;
        int want = max_frames - written;
        if ((uint32_t)avail > to_limit) avail = (int)to_limit;
        if (avail > want) avail = want;
        if (avail <= 0) break;

        if (ch == 1) {
            for (int i = 0; i < avail; i++) {
                int16_t v = s->blk_pcm[0][s->blk_pos + i];
                out_stereo[2 * (written + i)] = v;
                out_stereo[2 * (written + i) + 1] = v;
            }
        } else {
            for (int i = 0; i < avail; i++) {
                out_stereo[2 * (written + i)] = s->blk_pcm[0][s->blk_pos + i];
                out_stereo[2 * (written + i) + 1] = s->blk_pcm[1][s->blk_pos + i];
            }
        }
        s->blk_pos += avail;
        s->cur_sample += (uint32_t)avail;
        written += avail;
    }

    return written;
}

static void rs_refill(PspAdxStream *s, int need_upto) {
    if (s->rs_pi > 0) {
        int n = s->rs_fill - s->rs_pi;
        if (n > 0) {
            memmove(s->rs_buf, s->rs_buf + 2 * s->rs_pi, sizeof(int16_t) * 2 * (size_t)n);
        } else {
            n = 0;
        }
        s->rs_fill = n;
        need_upto -= s->rs_pi;
        s->rs_pi = 0;
    }

    while (s->rs_fill < need_upto && s->rs_fill < PSP_ADX_RS_BUF) {
        int want = PSP_ADX_RS_BUF - s->rs_fill;
        if (want > 256) want = 256;
        int16_t *dst = s->rs_buf + 2 * s->rs_fill;
        int got = psp_adx_decode(s, dst, want);
        if (got < want) {
            memset(dst + 2 * got, 0, sizeof(int16_t) * 2 * (size_t)(want - got));
            got = want;
        }
        s->rs_fill += got;
    }
}

void psp_adx_render(PspAdxStream *s, int32_t *out_stereo, int frames,
                    int out_rate, int gain_q12, int mono) {
    if (!out_stereo || frames <= 0) return;
    if (!s || s->ended || s->h.rate == 0 || out_rate <= 0) {
        memset(out_stereo, 0, sizeof(int32_t) * 2 * (size_t)frames);
        return;
    }

    if (s->rs_out_rate != out_rate) {
        uint64_t step = ((uint64_t)s->h.rate << 32) / (uint32_t)out_rate;
        s->rs_si = (int32_t)(step >> 32);
        s->rs_sf = (uint32_t)step;
        s->rs_out_rate = out_rate;
    }

    int32_t pi = s->rs_pi;
    uint32_t pf = s->rs_pf;
    for (int o = 0; o < frames; o++) {
        if (pi + 1 >= s->rs_fill) {
            s->rs_pi = pi;
            rs_refill(s, pi + 2);
            pi = s->rs_pi;
        }
        const int16_t *p = s->rs_buf + 2 * pi;
        int t = (int)(pf >> 17);
        int l = p[0] + (((p[2] - p[0]) * t) >> 15);
        int r = p[1] + (((p[3] - p[1]) * t) >> 15);
        if (mono) l = r = (l + r) >> 1;
        out_stereo[2 * o] = (l * gain_q12) >> 12;
        out_stereo[2 * o + 1] = (r * gain_q12) >> 12;

        uint32_t nf = pf + s->rs_sf;
        pi += s->rs_si + (nf < pf);
        pf = nf;
    }
    s->rs_pi = pi;
    s->rs_pf = pf;
    s->played_frames += (uint32_t)frames;
}
