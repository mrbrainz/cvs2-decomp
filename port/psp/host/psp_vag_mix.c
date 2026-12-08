/* Lazy in-place SPU2 VAG 16-byte block decoder and fixed-point mixer (clang o32). */
#include "psp_vag_mix.h"
#include <math.h>
#include <string.h>

static uint32_t next_gen = 1;

static const int VAG_F[5][2] = {
    { 0, 0 }, { 60, 0 }, { 115, -52 }, { 98, -55 }, { 122, -60 }
};

static void decode_vag_block(const uint8_t *p, int32_t *h1, int32_t *h2, int16_t *dst) {
    int sh = p[0] & 0xF;
    int pr = p[0] >> 4;
    int f0 = pr < 5 ? VAG_F[pr][0] : 0;
    int f1 = pr < 5 ? VAG_F[pr][1] : 0;

    for (int k = 0; k < 28; k++) {
        int b = p[2 + (k >> 1)];
        int n = (k & 1) ? (b >> 4) : (b & 0xF);
        int32_t s = (int32_t)(int16_t)(uint16_t)(n << 12);
        s = (s >> sh) + ((*h1 * f0 + *h2 * f1) >> 6);
        if (s < -32768) s = -32768;
        if (s > 32767) s = 32767;
        *h2 = *h1;
        *h1 = s;
        dst[k] = (int16_t)s;
    }
}

int psp_vag_parse(const uint8_t *bd, uint32_t limit, uint32_t off, int rate,
                  PspVagSample *out) {
    if (!bd || !out || off >= limit || rate <= 0) return -1;
    memset(out, 0, sizeof(*out));

    int nblk = 0;
    int loop_blk = -1;
    int looped = 0;
    for (uint32_t p = off; p + 16u <= limit; p += 16u) {
        uint8_t fl = bd[p + 1];
        if (fl == 7) break;
        if ((fl & 4u) && loop_blk < 0) loop_blk = nblk;
        nblk++;
        if (fl & 1u) {
            looped = (fl & 2u) != 0;
            break;
        }
    }
    if (nblk <= 0) return -1;
    if (looped && loop_blk < 0) loop_blk = 0;

    out->bd_base = bd + off;
    out->nblk = nblk;
    out->loop_blk = looped ? loop_blk : 0;
    out->looped = looped;
    out->rate = rate;
    out->first_len = 28 * nblk;
    out->len = out->first_len;
    if (looped) {
        out->loop_start = out->first_len;
        out->len += 28 * (nblk - loop_blk);
    }
    out->gen = next_gen++;
    if (next_gen == 0) next_gen = 1;
    return 0;
}

void psp_vag_dec_init(PspVagDec *d) {
    if (d) memset(d, 0, sizeof(*d));
}

static void dec_next(PspVagDec *d) {
    const PspVagSample *z = d->z;
    int lb = d->blk + 1;
    int pb = lb < z->nblk ? lb : z->loop_blk + (lb - z->nblk);
    if (d->blk >= 0) {
        memcpy(d->buf, d->buf + 28, 28 * sizeof(int16_t));
        d->prev = 1;
    }
    decode_vag_block(z->bd_base + 16 * pb, &d->h1, &d->h2, d->buf + 28);
    d->blk = lb;
    if (lb == z->nblk) {
        d->l_ok = 1;
        d->l0 = d->buf[28];
    }
    if (lb == z->nblk - 1) {
        d->e_ok = 1;
        d->e1 = d->h1;
        d->e2 = d->h2;
        memcpy(d->e, d->buf + 28, sizeof(d->e));
    }
}

static void dec_seek(PspVagDec *d, const PspVagSample *z, int lb) {
    if (d->z != z || d->gen != z->gen) {
        d->z = z;
        d->gen = z->gen;
        d->e_ok = d->l_ok = 0;
        d->blk = -2;
    }
    if (d->blk >= -1 && (lb == d->blk || (lb == d->blk - 1 && d->prev) || lb > d->blk)) {
        while (d->blk < lb) dec_next(d);
        return;
    }
    if (lb >= z->nblk && d->e_ok) {
        d->blk = z->nblk - 1;
        d->prev = 0;
        d->h1 = d->e1;
        d->h2 = d->e2;
        memcpy(d->buf + 28, d->e, sizeof(d->e));
    } else {
        d->blk = -1;
        d->prev = 0;
        d->h1 = d->h2 = 0;
    }
    while (d->blk < lb) dec_next(d);
}

int psp_vag_dec_window(PspVagDec *d, const PspVagSample *z, int lo, int hi) {
    int lb = lo / 28;
    int hb = hi / 28;
    if (hb - lb > 1) return -1;
    dec_seek(d, z, hb);
    if (lb < d->blk && !d->prev) return -1;
    return lo - 28 * (d->blk - 1);
}

int16_t psp_vag_dec_get(PspVagDec *d, const PspVagSample *z, int i) {
    if (!d || !z || i < 0) return 0;
    if (i >= z->len) {
        if (!z->looped) return 0;
        int body = z->len - z->loop_start;
        if (body <= 0) return 0;
        /* The mixer asks for it next to the loop's last sample: going there and
         * back would decode the whole loop again (22 ms for a 4 s one). */
        if (i == z->len && d->l_ok && d->z == z && d->gen == z->gen && z->loop_start == 28 * z->nblk) return d->l0;
        i = z->loop_start + (i - z->loop_start) % body;
    }
    int lb = i / 28;
    dec_seek(d, z, lb);
    if (lb == d->blk) return d->buf[28 + (i % 28)];
    return d->buf[i % 28];
}

float psp_vag_db10_to_gain(int db10) {
    if (db10 <= -999) return 0.0f;
    return expf((float)db10 * (2.302585093f / 200.0f));
}

void psp_vag_mix_init(PspVagMixer *m, int out_rate) {
    if (!m) return;
    memset(m, 0, sizeof(*m));
    m->out_rate = out_rate > 0 ? out_rate : 44100;
    m->sfx_gain_q12 = 4096;
}

void psp_vag_mix_set_gain(PspVagMixer *m, float sfx_gain) {
    if (!m) return;
    if (sfx_gain < 0.0f) sfx_gain = 0.0f;
    m->sfx_gain_q12 = (int)(sfx_gain * 4096.0f);
}

void psp_vag_mix_set_mono(PspVagMixer *m, int mono) {
    if (m) m->mono = mono ? 1 : 0;
}

int psp_vag_mix_play(PspVagMixer *m, const PspVagSample *sample, int db10, int pan) {
    if (!m || !sample || !sample->bd_base || sample->len <= 0) return -1;

    int slot = -1;
    for (int i = 0; i < PSP_VAG_VOICES; i++) {
        if (!m->voices[i].active) {
            slot = i;
            break;
        }
    }
    if (slot < 0) return -1;

    PspVagVoice *v = &m->voices[slot];
    memset(v, 0, sizeof(*v));
    v->active = 1;
    v->src = sample;
    psp_vag_dec_init(&v->dec);

    uint64_t step = ((uint64_t)(uint32_t)sample->rate << 32) / (uint32_t)m->out_rate;
    v->si = (int32_t)(step >> 32);
    v->sf = (uint32_t)step;

    float g = psp_vag_db10_to_gain(db10);
    float fl = 1.0f, fr = 1.0f;
    if (pan >= 0) {
        if (pan > 0x7F) pan = 0x7F;
        fl = pan <= 0x40 ? 1.0f : (float)(0x7F - pan) / 63.0f;
        fr = pan >= 0x40 ? 1.0f : (float)pan / 64.0f;
    }
    v->gl_q12 = (int)(g * fl * 4096.0f);
    v->gr_q12 = (int)(g * fr * 4096.0f);
    v->cl_q12 = v->gl_q12;
    v->cr_q12 = v->gr_q12;
    v->pan = pan;
    v->db10 = db10;
    return slot;
}

void psp_vag_mix_stop(PspVagMixer *m, int voice) {
    if (!m || voice < 0 || voice >= PSP_VAG_VOICES) return;
    if (m->voices[voice].active) {
        m->voices[voice].kill = 64;
    }
}

void psp_vag_mix_stop_all(PspVagMixer *m) {
    if (!m) return;
    for (int i = 0; i < PSP_VAG_VOICES; i++) {
        m->voices[i].active = 0;
    }
}

void psp_vag_mix_render(PspVagMixer *m, int32_t *out_stereo, int frames) {
    if (!m || !out_stereo || frames <= 0) return;

    for (int vi = 0; vi < PSP_VAG_VOICES; vi++) {
        PspVagVoice *v = &m->voices[vi];
        if (!v->active || v->paused || !v->src) continue;

        const PspVagSample *z = v->src;
        PspVagDec *d = &v->dec;
        const int len = z->len;
        int32_t pi = v->pi, si = v->si;
        uint32_t pf = v->pf, sf = v->sf;

        int gl = (v->gl_q12 * m->sfx_gain_q12) >> 12;
        int gr = (v->gr_q12 * m->sfx_gain_q12) >> 12;
        int cl = (v->cl_q12 * m->sfx_gain_q12) >> 12;
        int cr = (v->cr_q12 * m->sfx_gain_q12) >> 12;

        for (int o = 0; o < frames; o++) {
            if (!z->looped && pi >= len) {
                v->active = 0;
                break;
            }

            int t = (int)(pf >> 17);  /* Q15 */
            int x;
            int w;
            if (pi >= 0 && pi + 1 < len &&
                ((w = psp_vag_dec_fast(d, z, pi)) >= 0 ||
                 (w = psp_vag_dec_window(d, z, pi, pi + 1)) >= 0)) {
                const int16_t *p = d->buf + w;
                x = p[0] + (((p[1] - p[0]) * t) >> 15);
            } else {
                int x0 = psp_vag_dec_get(d, z, pi);
                int x1 = psp_vag_dec_get(d, z, pi + 1);
                x = x0 + (((x1 - x0) * t) >> 15);
            }

            if (v->kill) {
                x = (x * v->kill) >> 6;
                if (--v->kill == 0) {
                    v->active = 0;
                    break;
                }
            }

            if (cl != gl) {
                int e = gl - cl;
                cl = (e > -64 && e < 64) ? gl : cl + (e >> 6);
            }
            if (cr != gr) {
                int e = gr - cr;
                cr = (e > -64 && e < 64) ? gr : cr + (e >> 6);
            }

            int l = (x * cl) >> 12;
            int r = (x * cr) >> 12;
            if (m->mono) l = r = (l + r) >> 1;
            out_stereo[2 * o] += l;
            out_stereo[2 * o + 1] += r;

            uint32_t nf = pf + sf;
            pi += si + (nf < pf);
            pf = nf;
            if (z->looped && pi >= len) {
                int body = len - z->loop_start;
                if (body > 0) {
                    pi = z->loop_start + (pi - z->loop_start) % body;
                }
            }
        }
        v->pi = pi;
        v->pf = pf;
    }
}

void psp_vag_soft_limit(const int32_t *in_stereo, int16_t *out_stereo,
                        int frames, PspPcmStats *stats) {
    if (!in_stereo || !out_stereo || frames <= 0) return;

    int count = frames * 2;
    for (int i = 0; i < count; i++) {
        int32_t x = in_stereo[i];
        int32_t a = x < 0 ? -x : x;
        if (stats && (uint32_t)a > stats->peak_in) {
            stats->peak_in = (uint32_t)a;
        }
        if (a > PSP_VAG_SOFT_KNEE) {
            if (stats) stats->soft_limited_samples++;
            int32_t d = a - PSP_VAG_SOFT_KNEE;
            if (d > 262143) d = 262143;  /* keep ROOM * d within signed 31 bits */
            a = PSP_VAG_SOFT_KNEE + (PSP_VAG_SOFT_ROOM * d) / (d + PSP_VAG_SOFT_ROOM);
            x = x < 0 ? -a : a;
        }
        if (x > 32767) {
            if (stats) stats->clipped_samples++;
            x = 32767;
            a = 32767;
        } else if (x < -32767) {
            if (stats) stats->clipped_samples++;
            x = -32767;
            a = 32767;
        }
        if (stats && (uint32_t)a > stats->peak_out) {
            stats->peak_out = (uint32_t)a;
        }
        out_stereo[i] = (int16_t)x;
    }
    if (stats) {
        stats->frames_mixed += (uint32_t)frames;
    }
}
