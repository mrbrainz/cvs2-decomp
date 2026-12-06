/* Host audio: ADX/VAG decode, mixer, ADXT_* and the sd*N stream entry points (see FLIB.md "Audio"). */
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_iso.h"
#include "port_os.h"
#include "port_snd.h"
#include "port_log.h"
#ifdef PORT_HAVE_SDL
#include <SDL3/SDL.h>
static SDL_AudioStream *dev;   /* SDL3: device stream; its lock guards the voices like the SDL2 device lock did */
#define LOCK()   do { if (dev) SDL_LockAudioStream(dev); } while (0)
#define UNLOCK() do { if (dev) SDL_UnlockAudioStream(dev); } while (0)
#else
#define LOCK()   do { } while (0)
#define UNLOCK() do { } while (0)
#endif

static uint32_t be32(const uint8_t *b) { return (uint32_t)b[0] << 24 | (uint32_t)b[1] << 16 | (uint32_t)b[2] << 8 | (uint32_t)b[3]; }
static unsigned be16(const uint8_t *b) { return (unsigned)b[0] << 8 | (unsigned)b[1]; }
static uint32_t le32(const uint8_t *b) { return (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24; }
static int clamp16(int s) { return s < -32768 ? -32768 : s > 32767 ? 32767 : s; }

/* ---- ADX: header per tools/snd.py; v3 loop block at 0x18 (flag, start smpl, start byte, end smpl, end byte),
   end sample inclusive (AFS00 #0: total 0x384000, loop end 0x383FFF). */
int port_adx_decode(const uint8_t *d, long len, PortPcm *out) {
    unsigned off, hp; int ch, k; long total, n; uint32_t rate;
    double a, b, c; int c1, c2, hist[8][2];
    const uint8_t *p, *end;
    memset(out, 0, sizeof *out);
    if (len < 0x20 || d[0] != 0x80) return -1;
    off = be16(d + 2);
    if (d[4] != 3 || d[5] != 18 || d[6] != 4) return -1;
    ch = d[7]; rate = be32(d + 8); total = (long)be32(d + 12); hp = be16(d + 16);
    if (ch < 1 || ch > 8 || !rate || off + 4 > (unsigned long)len) return -1;
    a = sqrt(2.0) - cos(2 * M_PI * hp / rate); b = sqrt(2.0) - 1;
    c = (a - sqrt((a + b) * (a - b))) / b;
    c1 = (int)(c * 8192); c2 = (int)(c * c * -4096);
    out->pcm = calloc((size_t)total * (size_t)ch, sizeof(int16_t));
    if (!out->pcm) return -1;
    out->ch = ch; out->rate = (int)rate; out->frames = total;
    if (d[0x12] == 3 && off >= 0x28 && be32(d + 0x18)) {
        out->loop_start = (long)be32(d + 0x1C);
        out->loop_end = (long)be32(d + 0x24) + 1;
    }
    memset(hist, 0, sizeof hist);
    p = d + off + 4; end = d + len;
    for (n = 0; n < total && p + 18 * ch <= end; n += 32)
        for (k = 0; k < ch; k++, p += 18) {
            int scale = (be16(p) & 0x1FFF) + 1, i;
            for (i = 0; i < 32; i++) {
                int nib = i & 1 ? p[2 + i / 2] & 15 : p[2 + i / 2] >> 4;
                int s;
                if (nib & 8) nib -= 16;
                s = clamp16(nib * scale + ((c1 * hist[k][0] + c2 * hist[k][1]) >> 12));
                hist[k][1] = hist[k][0]; hist[k][0] = s;
                if (n + i < total) out->pcm[(n + i) * ch + k] = (int16_t)s;
            }
        }
    return 0;
}

/* ---- PS-ADPCM (tools/snd.py decode_vag) */
static const int vag_coef[5][2] = { {0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60} };
long port_vag_decode(const uint8_t *bd, long off, long end, int16_t *out, long max) {
    long n = 0; int h1 = 0, h2 = 0;
    for (; off + 16 <= end; off += 16) {
        int shift = bd[off] & 15, filt = bd[off] >> 4, flags = bd[off + 1], i;
        if (filt > 4) filt = 4;
        if (flags == 7) break;
        for (i = 0; i < 28; i++) {
            int nib = i & 1 ? bd[off + 2 + i / 2] >> 4 : bd[off + 2 + i / 2] & 15;
            int s = (nib & 8 ? nib - 16 : nib) << 12;
            s = clamp16((s >> shift) + ((h1 * vag_coef[filt][0] + h2 * vag_coef[filt][1] + 32) >> 6));
            h2 = h1; h1 = s;
            if (n < max) out[n] = (int16_t)s;
            n++;
        }
        if (flags & 1) break;
    }
    return n < max ? n : max;
}

/* Pack: 4 x (u32 off, u32 size); [0] HD (Head +0x20 -> Vagi), [1] BD. Vagi entry {u32 bd off, u16 rate, u8 loop}.
   A VAG ends at the next distinct start offset (as snd.py). */
int port_pack_vag(const uint8_t *pack, long len, int idx, PortPcm *out) {
    /* int64_t, not long: long is 32-bit on Windows, where (long)0xFFFFFFFF would pass the bounds checks */
    const uint8_t *hd, *bd, *v; int64_t hs, bs, ho, bo, i, head = -1, start, stop, max;
    uint32_t vagi, n;
    memset(out, 0, sizeof *out);
    if (!pack || len < 32) return -1;
    ho = le32(pack); hs = le32(pack + 4); bo = le32(pack + 8); bs = le32(pack + 12);
    if (ho > len || hs > len - ho || bo > len || bs > len - bo) return -1;
    hd = pack + ho; bd = pack + bo;
    for (i = 0; i + 8 <= hs; i += 4) if (!memcmp(hd + i, "IECSdaeH", 8)) { head = i; break; }
    if (head < 0 || hs - head < 0x24) return -1;
    vagi = le32(hd + head + 0x20);
    if ((int64_t)vagi > hs || hs - vagi < 16 || memcmp(hd + vagi, "IECSigaV", 8)) return -1;
    n = le32(hd + vagi + 12);
    /* Vagi stores a maximum index, not a count (docs/assets.md): idx == n is valid. */
    if ((uint64_t)n + 1 > (uint64_t)(hs - vagi - 16) / 4 || idx < 0 || (uint32_t)idx > n) return -1;
    for (i = 0; i <= (int64_t)n; i++) {
        uint32_t rel = le32(hd + vagi + 16 + 4 * i);
        if ((int64_t)rel > hs - vagi || hs - vagi - rel < 7) return -1;
        if ((int64_t)le32(hd + vagi + rel) >= bs) return -1;
    }
    v = hd + vagi + le32(hd + vagi + 16 + 4 * idx);
    start = le32(v); stop = bs;
    for (i = 0; i <= (int64_t)n; i++) {
        int64_t o = le32(hd + vagi + le32(hd + vagi + 16 + 4 * i));
        if (o > start && o < stop) stop = o;
    }
    if (start < 0 || start >= stop || stop > bs || (stop - start) / 16 > LONG_MAX / 28) return -1;
    max = (stop - start) / 16 * 28;
    if ((uint64_t)max > SIZE_MAX / sizeof(int16_t)) return -1;
    out->pcm = malloc((size_t)(max ? max : 1) * sizeof(int16_t));
    if (!out->pcm) return -1;
    out->frames = port_vag_decode(bd, (long)start, (long)stop, out->pcm, (long)max);
    out->ch = 1; out->rate = v[4] | v[5] << 8;
    if (v[6]) { out->loop_start = 0; out->loop_end = out->frames; }
    return 0;
}

/* ---- mixer */
typedef struct { int used, paused, se; PortPcm p; double pos, step; float gain, gl, gr; long delay, left;
                 int tag, poff; float g0; } Voice; /* tag/poff/g0: SE track (tmsnd) */
static Voice voices[PORT_SND_VOICES];
static int mono;

/* linear pan, 1.0 both sides at the centre (0x40) */
static void voice_pan(Voice *x, int pan) {
    x->gl = x->gr = 1.0f;
    if (pan >= 0) { if (pan > 0x7F) pan = 0x7F; x->gl = pan <= 0x40 ? 1.0f : (0x7F - pan) / 63.0f; x->gr = pan >= 0x40 ? 1.0f : pan / 64.0f; }
}
static float db10_gain(int db10) { return db10 <= -960 ? 0.0f : (float)pow(10.0, db10 / 200.0); }

void port_snd_render(int16_t *out, int frames) {
    int f, v;
    for (f = 0; f < frames; f++) {
        float l = 0, r = 0;
        for (v = 0; v < PORT_SND_VOICES; v++) {
            Voice *x = &voices[v]; long i;
            if (!x->used || x->paused) continue;
            if (x->delay > 0) { x->delay--; continue; }
            if (x->left > 0 && --x->left == 0) { free(x->p.pcm); memset(x, 0, sizeof *x); continue; }
            i = (long)x->pos;
            if (x->p.loop_end > 0 && i >= x->p.loop_end) { x->pos -= x->p.loop_end - x->p.loop_start; i = (long)x->pos; }
            if (i >= x->p.frames) { free(x->p.pcm); memset(x, 0, sizeof *x); continue; }
            if (x->p.ch == 1) { float s = x->p.pcm[i] * x->gain; l += s * x->gl; r += s * x->gr; }
            else { l += x->p.pcm[i * x->p.ch] * x->gain * x->gl; r += x->p.pcm[i * x->p.ch + 1] * x->gain * x->gr; }
            x->pos += x->step;
        }
        if (mono) l = r = (l + r) * 0.5f;
        out[2 * f] = (int16_t)clamp16((int)l);
        out[2 * f + 1] = (int16_t)clamp16((int)r);
    }
}

#ifdef PORT_HAVE_SDL
/* SDL3 pulls: render what the device asks for (stereo S16, 4 bytes a frame) in chunks and queue it. */
/* P94 PORT_SND_STATS=1: every 10 s, the frames the device pulled per second of host time (its own clock, so a
 * little off 48,000), the level band (frames pulled in the window minus elapsed time x the previous window's
 * rate: how far the pull strays from a steady stream), the longest gap between callbacks and the late callbacks
 * (gap longer than twice the device buffer plus 5 ms, when the device would have run dry). The mixer renders
 * exactly what the device asks, so a bounded band and no late callbacks mean no dropouts. */
static void snd_stats(int additional) {
    static int on = -1, buf_frames = 1024; static Uint64 t0, last, win_t; static long long frames, win_frames;
    static double lo = 1e9, hi = -1e9, gap_max, rate = PORT_SND_RATE; static long calls, late;
    Uint64 now; double gap, level;
    if (on < 0) {
        const char *v = getenv("PORT_SND_STATS"); SDL_AudioSpec spec; int n = 0;
        on = v && *v == '1';
        if (on && SDL_GetAudioDeviceFormat(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, &n) && n > 0) buf_frames = n;
    }
    if (!on) return;
    now = SDL_GetTicksNS();
    if (!t0) t0 = last = win_t = now;
    gap = (now - last) / 1e6;
    if (gap > gap_max) gap_max = gap;
    if (calls && gap > 2000.0 * buf_frames / PORT_SND_RATE + 5) ++late;
    last = now; ++calls;
    level = (double)(frames - win_frames) - (now - win_t) / 1e9 * rate;
    if (level < lo) lo = level;
    if (level > hi) hi = level;
    if (now - win_t >= 10000000000ull) {
        rate = (double)(frames - win_frames) / ((now - win_t) / 1e9);
        fprintf(stderr, "[snd-stats] t %.0f s calls %ld device %.1f frames/s, level band %.0f..%.0f frames, max gap %.1f ms, "
                "late %ld (buffer %d frames)\n", (now - t0) / 1e9, calls, rate, lo, hi, gap_max, late, buf_frames);
        win_t = now; win_frames = frames; lo = 1e9; hi = -1e9; gap_max = 0;
    }
    frames += additional / 4;
}
static void sdl_cb(void *u, SDL_AudioStream *s, int additional, int total) {
    static int16_t buf[2 * 1024];
    (void)u;
    (void)total;
    snd_stats(additional);
    while (additional > 0) {
        int frames = additional / 4 > 1024 ? 1024 : additional / 4;
        if (frames <= 0) frames = 1;
        port_snd_render(buf, frames);
        SDL_PutAudioStreamData(s, buf, frames * 4);
        additional -= frames * 4;
    }
}
#endif
void port_snd_init(void) {
#ifdef PORT_HAVE_SDL
    static int done; const char *h = getenv("PORT_HEADLESS"); SDL_AudioSpec want;
    if (done) return;
    done = 1;
    if (h && *h == '1') return;
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) { fprintf(stderr, "SDL audio: %s\n", SDL_GetError()); return; }
    memset(&want, 0, sizeof want);
    want.freq = PORT_SND_RATE; want.format = SDL_AUDIO_S16; want.channels = 2;
    dev = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &want, sdl_cb, NULL);
    if (!dev) { fprintf(stderr, "SDL audio: %s\n", SDL_GetError()); return; }
    SDL_ResumeAudioStreamDevice(dev);
#endif
}

/* P155: the native slice (wasm32 module) has no SDL; once per flip it renders that flip's share of output and pushes it
 * to the host (port/tools/wasm_host_audio.c: an SDL3 device stream, and PORT_SND_PCM_OUT for headless captures). The
 * host answers with the frames still queued (-1 = no device): a gentle correction keeps about PUMP_TARGET queued, so
 * the 59.94 Hz flip clock and the device clock cannot drift apart. Headless runs get exactly 48000 * 1001 / 60000
 * frames a flip (800.8 on average, phased as the recomp's CVS2_SND_CAPTURE: after the guest flFlip of flip n, from n = 1,
 * floor((n+1)R) - floor(nR) frames with R = 48000 * 1001 / 60000) and stay deterministic. Under node the import queues nothing (tools/wasm_sleep.js). */
#define PUMP_TARGET 2400   /* frames queued at the host: 50 ms, three flips */
#define PUMP_MAX 4800      /* 100 ms: a 33 ms flip plus the device's own pull (about 1,000 frames at once) */
#define PUMP_CHUNK 4096    /* the most one pump renders, in pushes of up to 2,048 (buf) */
/* The frames one pump renders: `nominal` is the flip's share, `queued` the host's answer to the last push (-1 = none),
 * `*target` the queue it aims for (start PUMP_TARGET). P196: below half the target the device has outrun the flips (a
 * stage whose draw misses vsync runs at 30 flips a second, also loads and window drags), so the pump refills to the
 * target and raises it by two flips' worth (a flip at 30 a second), up to PUMP_MAX: the output keeps real time, as the PS2's SPU2 does whatever
 * the EE frame rate, instead of one flip's share per slow flip, which ran the device dry. While the queue stays above
 * three quarters of a raised target, the target falls back one frame a push (40 s from PUMP_MAX). */
int port_snd_pump_frames(int nominal, int queued, int *target) {
    int frames = nominal;
    if (queued >= 0) {
        if (queued < *target / 2) {
            *target = *target + 1600 > PUMP_MAX ? PUMP_MAX : *target + 1600;
            frames = *target - queued;
        } else {                /* about 1 frame in 20 at most, inaudible */
            int adj = (*target - queued) / 16;
            if (*target > PUMP_TARGET && queued >= *target * 3 / 4) --*target;
            frames += adj < -40 ? -40 : adj > 40 ? 40 : adj;
        }
    }
    return frames > PUMP_CHUNK ? PUMP_CHUNK : frames < 0 ? 0 : frames;
}
#if defined(__EMSCRIPTEN__)
__attribute__((import_module("env"), import_name("port_snd_host_push"))) int port_snd_host_push(const int16_t *pcm, unsigned frames);
void port_snd_pump(void) {
    static unsigned rem = PORT_SND_RATE * 1001u % 60000;   /* the recomp probe numbers its first flip 1 (CVS2_SND_CAPTURE) */
    static int16_t buf[2 * 2048];   /* P196: kept at 2,048 frames; a larger static moves the module layout (P68 trace) */
    static int queued = -1, target = PUMP_TARGET;
    int frames;
    rem += PORT_SND_RATE * 1001;
    frames = port_snd_pump_frames((int)(rem / 60000), queued, &target);
    rem %= 60000;
    do {
        int n = frames > 2048 ? 2048 : frames;
        port_snd_render(buf, n);
        queued = port_snd_host_push(buf, (unsigned)n);
        frames -= n;
    } while (frames > 0);
}
#else
void port_snd_pump(void) {}   /* SDL pulls from its own thread (sdl_cb) */
#endif

int port_snd_play_ex(PortPcm *p, float gain, int pan, long delay, long max_frames, int se) {
    int v;
    port_snd_init();
    LOCK();
    for (v = 0; v < PORT_SND_VOICES && voices[v].used; v++) ;
    if (v < PORT_SND_VOICES) {
        Voice *x = &voices[v];
        x->p = *p; x->used = 1; x->paused = 0; x->pos = 0; x->se = se;
        x->step = (double)p->rate / PORT_SND_RATE; x->gain = gain;
        voice_pan(x, pan);
        x->delay = delay; x->left = max_frames > 0 ? max_frames + 1 : 0;
    }
    UNLOCK();
    if (v == PORT_SND_VOICES) { free(p->pcm); return -1; }
    p->pcm = 0;
    return v;
}
int port_snd_play(PortPcm *p, int db10) { return port_snd_play_ex(p, db10_gain(db10), -1, 0, 0, 0); }
void port_snd_stop_se(void) {
    int v;
    LOCK();
    for (v = 0; v < PORT_SND_VOICES; v++) if (voices[v].used && voices[v].se) { free(voices[v].p.pcm); memset(&voices[v], 0, sizeof voices[v]); }
    UNLOCK();
}
void port_snd_stop(int v) {
    if (v < 0 || v >= PORT_SND_VOICES) return;
    LOCK(); if (voices[v].used) { free(voices[v].p.pcm); memset(&voices[v], 0, sizeof voices[v]); } UNLOCK();
}
void port_snd_pause(int v, int on) { if (v >= 0 && v < PORT_SND_VOICES) { LOCK(); voices[v].paused = on; UNLOCK(); } }
void port_snd_set_vol(int v, int db10) { if (v >= 0 && v < PORT_SND_VOICES) { LOCK(); voices[v].gain = db10_gain(db10); UNLOCK(); } }
int  port_snd_active(int v) { int r; if (v < 0 || v >= PORT_SND_VOICES) return 0; LOCK(); r = voices[v].used; UNLOCK(); return r; }
void port_snd_set_mono(int on) { mono = on; }

/* ---- ADXT (CRI): one handle = one mixer voice; streams are decoded whole on StartAfs. */
enum { ADXT_STAT_STOP, ADXT_STAT_DECINFO, ADXT_STAT_PREP, ADXT_STAT_PLAYING, ADXT_STAT_DECEND, ADXT_STAT_PLAYEND };
typedef struct { int used, voice, vol, started; } HostAdxt;
static HostAdxt adxts[4];

void *ADXF_OpenAfs(int ptid, int fid);
int ADXF_ReadNw(void *f, int nsct, void *buf);
int ADXF_GetFsizeSct(void *f);
int ADXF_Close(void *f);

int ADXT_Init(void) { port_snd_init(); return 0; }
int ADXT_EntryErrFunc(void *fn, void *obj) { (void)fn; (void)obj; return 0; }
int ADXT_SetAutoRcvr(HostAdxt *h, int mode) { (void)h; (void)mode; return 0; }
int ADXT_SetOutputMono(int flag) { port_snd_set_mono(flag); return 0; }
int ps2CriadxInit(void) { port_snd_init(); return 0; }
int ADXPS2_ExecVint(int mode) { (void)mode; return 0; }
void *ADXT_Create(int maxch, void *work, int worksize) {
    int i; (void)maxch; (void)work; (void)worksize;
    for (i = 0; i < 4; i++) if (!adxts[i].used) { memset(&adxts[i], 0, sizeof adxts[i]); adxts[i].used = 1; adxts[i].voice = -1; return &adxts[i]; }
    return 0;
}
int ADXT_Stop(HostAdxt *h) { if (h && h->used) { port_snd_stop(h->voice); h->voice = -1; h->started = 0; } return 0; }
int ADXT_StartAfs(HostAdxt *h, int patid, int fid) {
    void *f; long sz; uint8_t *buf; PortPcm p; int ok;
    if (!h || !h->used) return -1;
    ADXT_Stop(h);
    if (!(f = ADXF_OpenAfs(patid, fid))) { fprintf(stderr, "ADXT_StartAfs: no AFS%02d #%d\n", patid, fid); return -1; }
    sz = (long)ADXF_GetFsizeSct(f) * 0x800;
    buf = malloc((size_t)sz);
    ok = !buf ? -1 : ADXF_ReadNw(f, (int)(sz / 0x800), buf) < 0 ? -2 : port_adx_decode(buf, sz, &p) ? -3 : 0;
    ADXF_Close(f); free(buf);
    if (ok) {
        fprintf(stderr, "ADXT_StartAfs: AFS%02d #%d: %s\n", patid, fid,
                ok == -1 ? "out of memory" : ok == -2 ? "read failed" : "not ADX type 3");
        return -1;
    }
    h->voice = port_snd_play(&p, h->vol);
    h->started = 1;
    return 0;
}
int ADXT_Pause(HostAdxt *h, int sw) { if (h && h->used) port_snd_pause(h->voice, sw); return 0; }
int ADXT_SetOutVol(HostAdxt *h, int vol) { if (h && h->used) { h->vol = vol; port_snd_set_vol(h->voice, vol); } return 0; }
int ADXT_GetStat(HostAdxt *h) {
    if (!h || !h->used || !h->started) return ADXT_STAT_STOP;
    return port_snd_active(h->voice) ? ADXT_STAT_PLAYING : ADXT_STAT_PLAYEND;
}

/* ---- game ELF tables (read at runtime, never copied into the repo) */
const char *port_disc_dir(void);
int port_elf_read(uint32_t va, void *out, long n) {
    char path[1024]; const char *e = getenv("PORT_ELF"); FILE *f; uint8_t eh[0x34], ph[0x20]; int i, ok = -1;
    int64_t base = 0;  /* P97: the ELF's offset when it is read from a disc image ("iso:/SLUS_202.46") */
    if (e && *e) snprintf(path, sizeof path, "%s", e); else snprintf(path, sizeof path, "%s/../SLUS_202.46", port_disc_dir());
    if (!(f = port_disc_fopen(path, &base, 0))) return -1;
    if (!port_fseek64(f, base, SEEK_SET) && fread(eh, 1, sizeof eh, f) == sizeof eh && !memcmp(eh, "\177ELF", 4))
        for (i = 0; i < (eh[0x2C] | eh[0x2D] << 8) && ok; i++) {
            uint32_t off, vaddr, fsz;
            if (port_fseek64(f, base + le32(eh + 0x1C) + i * (eh[0x2A] | eh[0x2B] << 8), SEEK_SET) || fread(ph, 1, 0x20, f) != 0x20) break;
            off = le32(ph + 4); vaddr = le32(ph + 8); fsz = le32(ph + 16);
            if (le32(ph) == 1 && va >= vaddr && va + n <= vaddr + fsz)
                ok = port_fseek64(f, base + off + (va - vaddr), SEEK_SET) || fread(out, 1, (size_t)n, f) != (size_t)n ? -1 : 0;
        }
    fclose(f);
    return ok;
}

/* ---- Tamsoft SE: tmsnd* (asm, tmsndoutputmode TU) + the TSNDDRV.IRX side (docs/assets.md "Sound pack",
   port/FLIB.md "Audio" for the IRX offsets). The IRX turns each seq into MIDI messages for Sony modmidi/modhsyn.
   tmsndRequest(slot, id, pan, prio): record id of part [3]; byte 0 == 1 plays, byte 3 != 0 chains to id+1.
   Request id = seq index (part [2], P53; byte 9 is not it); byte 4 bit 7 = absolute pan (& 0x7F), else SND_PanTbl[pan];
   group = rec[0xE] + prio*20 (& 0x7F), exclusive (stops same-group tracks of the slot) unless rec[0xE] == 0xFF.
   Track start (IRX 0x4314): 16 tracks per slot; a free one, else steal the oldest track whose priority
   (Tseq entry high byte) is below the new one's (both 0 also steals), else drop. Track vol 0x7F, pan = request pan.
   Seq walker (IRX 0x4C6C, one step per 240 Hz tick): deltas `b0 b1` (both < 0x80) = b0 + b1<<7 ticks, a lone
   b0 = 4*b0 + 3; E0 v -> CC7 = v * trackvol / 127; E1 p -> CC10 = trackpan - 0x40 + p (clamped); E2 prog;
   note `0x80|k, [0x80|x], vel` -> modmidi note k+12 (vel 0 = off); F8 lo hi = jump to Tseq base + lo|hi<<8, FF = end.
   All 26 F8 seqs jump back onto the `7F 7F` delta just before the F8 (an empty 16383-tick loop), so the track
   (and a note left on) never ends until stopped: the port keeps such a track alive (`hold`) instead of looping.
   Key k+12 picks the program tone (single-key ranges) -> Sset -> Smpl (u16 vagi at +0; base note +0x0B equals
   the key and fine +0x0A is 0 in all 2,038 tones, so samples play at the VAG rate).
   Voice gain (MODHSYN.IRX, port/FLIB.md "Audio"): CC7 * CC11 (each v*128/127; CC11 is never sent, 128) *
   prog[6] * tone[16] * smpl[0x10] * velcurve(vel) / 127^4, times the port master (SdrPortMasterVol v*2, /256 =
   v/128), linear SPU volume; pan = prog[7] + tone[17] + smpl[0xD] - 3*0x40 + CC10 offsets, linear law (as voice_pan).
   UNVERIFIED: the velocity curve is taken as linear (curve type byte not traced); ADSR is not modelled (all
   but one Smpl use ADSR 0x80FF/0x5FC0 = instant attack, full sustain, instant release, i.e. a gate). */
#define SE_TICK_RATE 240 /* IRX 0x1FEC: hard timer, sysclock 36.864 MHz / compare 0x25800 = 240 Hz */
#define SE_TRACKS 16
static struct { uint8_t *d; long len; } packs[8];
static int se_count, se_disabled;
static uint32_t pan_tbl[16]; static int pan_tbl_ok = -1;
/* tracks: IRX 0x7280 + slot*0x140, 16 x 0x14 {+0 flags, +1 prio, +4 id, +5 group, +6 vol, +7 pan, +E age} */
typedef struct { int used, prio, id, group, vol, pan, start, hold; } SeTrack; /* hold: F8 idle loop */
static SeTrack trk[8][SE_TRACKS];
static int se_serial, port_vol[8] = { 127, 127, 127, 127, 127, 127, 127, 127 };
#define TAG(slot, t) ((slot) * SE_TRACKS + (t) + 1)

/* re-apply track vol/pan and port vol to the voices of (slot, t); t < 0 = every track of the slot */
static void se_update(int slot, int t) {
    int v;
    LOCK();
    for (v = 0; v < PORT_SND_VOICES; v++) {
        Voice *x = &voices[v]; int tt = x->tag - 1 - slot * SE_TRACKS, p;
        if (!x->used || !x->tag || tt < 0 || tt >= SE_TRACKS || (t >= 0 && tt != t)) continue;
        x->gain = x->g0 * trk[slot][tt].vol / 127.0f * port_vol[slot] / 128.0f;
        p = trk[slot][tt].pan + x->poff; voice_pan(x, p < 0 ? 0 : p);
    }
    UNLOCK();
}
static int track_alive(int slot, int t) {
    int v, r = 0;
    LOCK(); for (v = 0; v < PORT_SND_VOICES; v++) if (voices[v].used && voices[v].tag == TAG(slot, t)) r = 1; UNLOCK();
    if (!r && !trk[slot][t].hold) trk[slot][t].used = 0;
    return r || trk[slot][t].hold;
}
static void track_stop(int slot, int t) {
    int v;
    LOCK(); for (v = 0; v < PORT_SND_VOICES; v++) if (voices[v].used && voices[v].tag == TAG(slot, t)) { free(voices[v].p.pcm); memset(&voices[v], 0, sizeof voices[v]); } UNLOCK();
    trk[slot][t].used = trk[slot][t].hold = 0;
}
/* IRX 0x43F4..0x45BC: free track scanning 15 -> 0, else the oldest (ties: highest index) with prio <= max(new-1, 0) */
static int track_alloc(int slot, int prio, int id, int group, int excl) {
    int t, best = -1, lim = prio ? prio - 1 : 0;
    if (excl) for (t = 0; t < SE_TRACKS; t++) if (trk[slot][t].used && trk[slot][t].group == group) track_stop(slot, t);
    for (t = SE_TRACKS - 1; t >= 0; t--) if (!trk[slot][t].used || !track_alive(slot, t)) break;
    if (t < 0) {
        for (t = SE_TRACKS - 1; t >= 0; t--)
            if (trk[slot][t].prio <= lim && (best < 0 || trk[slot][t].start < trk[slot][best].start)) best = t;
        if ((t = best) < 0) return -1;
        track_stop(slot, t);
    }
    trk[slot][t].used = 1; trk[slot][t].prio = prio; trk[slot][t].id = id; trk[slot][t].group = group;
    trk[slot][t].vol = 0x7F; trk[slot][t].start = se_serial++; trk[slot][t].hold = 0;
    return t;
}

int tmsndPackFree(int slot) {
    if (slot >= 0 && slot < 8) { int t; for (t = 0; t < SE_TRACKS; t++) track_stop(slot, t); free(packs[slot].d); packs[slot].d = 0; packs[slot].len = 0; }
    return 0;
}
/* buflen < 0: caller's size unknown (game-side tmsndPackLoad), header length trusted. */
static int pack_load(const uint8_t *buf, long buflen, int slot) {
    long len = 0; int i;
    if (slot < 0 || slot >= 8 || !buf || (buflen >= 0 && buflen < 32)) return -1;
    for (i = 0; i < 4; i++) { long e = (long)le32(buf + 8 * i) + le32(buf + 8 * i + 4); if (e > len) len = e; }
    if (len < 32 || (buflen >= 0 && len > buflen)) { fprintf(stderr, "tmsnd: bad pack length %ld (buffer %ld)\n", len, buflen); return -1; }
    tmsndPackFree(slot);
    if (!(packs[slot].d = malloc((size_t)len))) return -1;
    memcpy(packs[slot].d, buf, (size_t)len); packs[slot].len = len;
    return 0;
}
int tmsndPackLoad(const uint8_t *buf, int slot) { return pack_load(buf, -1, slot); }
int port_snd_pack_load_afs(int slot, int e) {
    void *f = ADXF_OpenAfs(1, e); long sz; uint8_t *buf; int r = -1;
    if (!f) { fprintf(stderr, "tmsnd: no AFS01 #%d\n", e); return -1; }
    sz = (long)ADXF_GetFsizeSct(f) * 0x800;
    if ((buf = malloc((size_t)sz)) && ADXF_ReadNw(f, (int)(sz / 0x800), buf) >= 0) r = pack_load(buf, sz, slot);
    ADXF_Close(f); free(buf);
    return r;
}
int tmsndAllStop(void) { port_snd_stop_se(); memset(trk, 0, sizeof trk); return 0; }
int port_snd_se_count(void) { return se_count; }
int port_snd_se_tracks(int slot) {
    int t, n = 0;
    if (slot < 0 || slot >= 8) return 0;
    for (t = 0; t < SE_TRACKS; t++) if (trk[slot][t].used && track_alive(slot, t)) n++;
    return n;
}
int port_snd_se_tracks_id(int slot, int id) {
    int t, n = 0;
    if (slot < 0 || slot >= 8) return 0;
    for (t = 0; t < SE_TRACKS; t++) if (trk[slot][t].used && trk[slot][t].id == id && track_alive(slot, t)) n++;
    return n;
}

/* chunk entry i of an IECS table chunk at hd+co (offsets relative to the chunk), 0 if out of range */
static const uint8_t *hd_ent(const uint8_t *hd, long hs, uint32_t co, unsigned i) {
    uint32_t o;
    if (co + 16 > (uint32_t)hs || i > le32(hd + co + 12)) return 0;
    o = le32(hd + co + 16 + 4 * i);
    return o == 0xFFFFFFFF || co + o >= (uint32_t)hs ? 0 : hd + co + o;
}
/* vol = seq E0 value (CC7 before the track vol), poff = seq E1 - 0x40 (added to the track pan) */
static void se_note(int slot, int t, int prog, int key, int vol, int poff, int vel, long t0, long ticks) {
    const uint8_t *pk = packs[slot].d, *hd = pk + le32(pk), *pr, *tn, *ss, *sm; long hs = (long)le32(pk + 4);
    uint32_t head = 0x10; int n, i, vi, v, p; PortPcm pcm; float g0;
    if (!(pr = hd_ent(hd, hs, le32(hd + head + 0x14), (unsigned)prog))) return;
    for (i = 0, tn = 0; i < pr[4]; i++) { const uint8_t *x = pr + le32(pr) + i * pr[5]; if (x[2] <= key && key <= x[4]) { tn = x; break; } }
    if (!tn || !(ss = hd_ent(hd, hs, le32(hd + head + 0x18), (unsigned)(tn[0] | tn[1] << 8))) || !(n = ss[3])) return;
    if (!(sm = hd_ent(hd, hs, le32(hd + head + 0x1C), (unsigned)(ss[4] | ss[5] << 8)))) return;
    vi = sm[0] | sm[1] << 8;
    if (port_pack_vag(pk, packs[slot].len, vi, &pcm)) return;
    if (sm[0x0B] != key || sm[0x0A]) pcm.rate = (int)(pcm.rate * pow(2.0, (key - sm[0x0B]) / 12.0)); /* never in the data */
    poff += tn[17] - 0x40 + pr[7] - 0x40 + sm[0x0D] - 0x40; /* IRX 0x486C */
    g0 = vol * vel * tn[16] * pr[6] / (127.0f * 127 * 127 * 127) * sm[0x10] / 127.0f; /* IRX 0x3C00, 0x4678 */
    p = trk[slot][t].pan + poff;
    v = port_snd_play_ex(&pcm, g0 * trk[slot][t].vol / 127.0f * port_vol[slot] / 128.0f, p < 0 ? 0 : p,
                         t0 * PORT_SND_RATE / SE_TICK_RATE, pcm.loop_end > 0 ? ticks * PORT_SND_RATE / SE_TICK_RATE : 0, 1);
    if (v >= 0) { LOCK(); voices[v].tag = TAG(slot, t); voices[v].g0 = g0; voices[v].poff = poff; UNLOCK(); se_count++; }
}
static void se_seq(int slot, int t, int seq) {
    const uint8_t *pk = packs[slot].d, *tb = pk + le32(pk + 16), *s; long ts = (long)le32(pk + 20), tm = 0; uint32_t o;
    int vol = 0x7F, poff = 0, prog = 0, i, on_k = -1; long on_t = 0; int on_vel = 0;
    o = le32(tb + 16 + 4 * seq) & 0xFFFFFF;
    for (s = tb + o, i = 0; o + (uint32_t)i + 2 < (uint32_t)ts && s[i] != 0xFF && s[i] != 0xF8; ) {
        uint8_t b = s[i];
        if (b < 0x80) { /* delta (IRX 0x4D7C) */
            if (s[i + 1] < 0x80) { tm += b | s[i + 1] << 7; i += 2; } else { tm += 4 * b + 3; i += 1; }
        }
        else if (b == 0xE0) { vol = s[i + 1]; i += 2; }
        else if (b == 0xE1) { poff = s[i + 1] - 0x40; i += 2; }
        else if (b == 0xE2) { prog = s[i + 1]; i += 2; }
        else if ((b >= 0xE3 && b <= 0xEA) || b == 0xFD || b == 0xFE) i += b == 0xE3 ? 3 : b == 0xE5 || b == 0xE6 ? 1 : 2; /* not in the data */
        else if (b < 0xE0) { /* note (IRX 0x4DC4) */
            int k = b & 0x7F, vel;
            i++; if (s[i] & 0x80) i++;
            vel = s[i++];
            if (vel && on_k < 0) { on_k = k; on_t = tm; on_vel = vel; }
            else if (!vel && k == on_k) { se_note(slot, t, prog, on_k + 12, vol, poff, on_vel, on_t, tm - on_t); on_k = -1; }
        } else { fprintf(stderr, "tmsnd: seq %d op %02X\n", seq, b); break; }
    }
    if (o + (uint32_t)i + 2 < (uint32_t)ts && s[i] == 0xF8) { /* IRX 0x516C */
        uint32_t j = (uint32_t)(s[i + 1] | s[i + 2] << 8), e = o + (uint32_t)i;
        while (j < e && tb[j] < 0x80) j += tb[j + 1] < 0x80 ? 2 : 1;
        if (j >= e) trk[slot][t].hold = 1;   /* body is only deltas (all data) */
        else fprintf(stderr, "tmsnd: seq %d loop body has events; played once\n", seq);
    }
    if (on_k >= 0) se_note(slot, t, prog, on_k + 12, vol, poff, on_vel, on_t, 0);
}
static int rec_pan(const uint8_t *r, int pan) {
    if (r[4] & 0x80) return r[4] & 0x7F;
    if (pan_tbl_ok < 0) pan_tbl_ok = port_elf_read(0x3B4480, pan_tbl, sizeof pan_tbl); /* SND_PanTbl */
    return pan_tbl_ok == 0 && pan >= 0 && pan < 16 ? (int)(le32((uint8_t *)&pan_tbl[pan]) & 0x7F) : 0x40;
}
static int rec_group(const uint8_t *r, int prio) { return r[0xE] == 0xFF ? 0 : (r[0xE] + prio * 20) & 0x7F; }
/* P101: why the last tmsndRequest started no track (0 = started at least one, or a track was refused by priority) */
enum { REQ_OK, REQ_NO_PACK, REQ_NO_RECORD, REQ_NO_SEQ };
static int req_miss;
int tmsndRequest(int slot, int id, int pan, int prio) {
    const uint8_t *pk, *rec, *tb; long n, ts;
    slot &= 0x7F;
    req_miss = REQ_NO_PACK;
    if (slot >= 8 || !(pk = packs[slot].d)) return 0;
    rec = pk + le32(pk + 24); n = (long)le32(pk + 28) / 16;
    tb = pk + le32(pk + 16); ts = (long)le32(pk + 20);
    req_miss = id < 0x80 && id < n ? REQ_NO_SEQ : REQ_NO_RECORD;
    for (; id < 0x80 && id < n; id++) {
        const uint8_t *r = rec + 16 * id;
        /* P53: the IRX plays Tseq[id], not Tseq[rec[9]] (rec[9] meaning UNVERIFIED). Evidence: PCSX2 2026-11-09,
           Ryu Hurricane Kick sends sdRequestN(0x33, 0x19) like the port; Tseq 0x19/0x1A/0x18 are Tatsumaki /
           Shoryuken / Hadouken by ear; every pack has as many Tseq entries as records. IRX code path not traced. */
        int seq = id;
        if (r[0] == 1 && 16 + 4 * seq + 4 <= ts && seq < (tb[14] | tb[15] << 8) && (le32(tb + 16 + 4 * seq) & 0xFFFFFF)) {
            int t = track_alloc(slot, (int)(le32(tb + 16 + 4 * seq) >> 24), id, rec_group(r, prio), r[0xE] != 0xFF);
            req_miss = REQ_OK;
            if (t >= 0) { trk[slot][t].pan = rec_pan(r, pan); se_seq(slot, t, seq); }
        }
        if (!r[3]) break;
    }
    return 0;
}
/* tmsndVolChg / tmsndPanChg (asm 0x305820 / 0x3056F0): per chained record, SdrSeChg(slot<<16 | id<<8 | group,
   vol, pan, -1) -> IRX 0x46E0 sets +6 vol / +7 pan of the slot's tracks with that id and group (-1 = keep). */
static void se_chg(int slot, int id, int prio, int vol, int pan, int use_rec_pan) {
    const uint8_t *pk, *rec; long n; int t;
    slot &= 0x7F;
    if (slot >= 8 || !(pk = packs[slot].d)) return;
    rec = pk + le32(pk + 24); n = (long)le32(pk + 28) / 16;
    for (; id < 0x80 && id < n; id++) {
        const uint8_t *r = rec + 16 * id;
        if (r[0] == 1) {
            int g = rec_group(r, prio), p = use_rec_pan ? rec_pan(r, pan) : -1;
            for (t = 0; t < SE_TRACKS; t++)
                if (trk[slot][t].used && trk[slot][t].id == id && trk[slot][t].group == g) {
                    if (vol >= 0) trk[slot][t].vol = vol & 0x7F;
                    if (p >= 0) trk[slot][t].pan = p;
                    se_update(slot, t);
                }
        }
        if (!r[3]) break;
    }
}
int tmsndVolChg(int slot, int id, int vol, int prio) { se_chg(slot, id, prio, (int8_t)vol, -1, 0); return 0; }
int tmsndPanChg(int slot, int id, int pan, int prio) { se_chg(slot, id, prio, -1, pan, 1); return 0; }
/* tmsndPortVol (asm): SdrPortMasterVol(port, v*2); port = pack slot */
int tmsndPortVol(int port, int v) { port &= 0xFF; if (port < 8) { port_vol[port] = v & 0x7F; se_update(port, -1); } return 0; }
int tmsndPortStop(int port) {
    port &= 0xFF;
    if (port < 8) {
        int t;
        for (t = 0; t < SE_TRACKS; t++) track_stop(port, t);
    }
    return 0;
}
int tmsndOutputMode(int mode) {
    (void)mode;
    return 0;
}

/* ---- sd*N SE entry points (sceusbkbsetreadmode). */
void sdRequestEnableN(void);
/* Voice loaders (asm 0x304B..): free slots 4/3 (and 2), LoadBin a game file 0x10000+n (= AFS01 entry n) into
   RAM_FREE_WORK, tmsndPackLoad it, clear disable_request (= se_disabled here). The game globals they read
   (player_work+0x1 / +0x5D1 char ids, stage_type) come from port_snd_set_voice_ctx until the port has the real
   player_work; Load_stage_tbl (0x3B4230, 20 u32: [0..11] stage, [12] sel, [13] cont, [14] open, [15..] demo)
   is read from the ELF. The spw +0x2C/0x40/0x54 file-id and +0x3A/0x4E/0x62 result bytes are not kept. */
static int vc_p1, vc_p2, vc_stage;
static uint32_t stage_tbl[20]; static int stage_tbl_ok = -1;
void port_snd_set_voice_ctx(int p1_char, int p2_char, int stage_type) { vc_p1 = p1_char; vc_p2 = p2_char; vc_stage = stage_type; }
#if defined(__EMSCRIPTEN__)
/* P155: the native slice has the game's own globals (sound_hle.cpp reads the same bytes from the recomp's RAM):
   player_work+0x1 / +0x5D1 (0x481781 / 0x481D51) char ids, stage_type 0x3F2564, CS_Pause_Work 0x517AD0 byte 0. */
extern unsigned char player_work[], CS_Pause_Work[];
extern signed char stage_type;
static void guest_voice_ctx(void) { port_snd_set_voice_ctx((int8_t)player_work[0x1], (int8_t)player_work[0x5D1], stage_type); }
#define GUEST_VOICE_CTX() guest_voice_ctx()
#define GUEST_CS_PAUSE() port_snd_set_cs_pause((int8_t)CS_Pause_Work[0])
#else
#define GUEST_VOICE_CTX() ((void)0)   /* the recomp (sound_hle.cpp) and tests set it */
#define GUEST_CS_PAUSE() ((void)0)
#endif
static int stage_file(int i) {
    if (stage_tbl_ok < 0) stage_tbl_ok = port_elf_read(0x3B4230, stage_tbl, sizeof stage_tbl);
    if (stage_tbl_ok != 0 || i < 0 || i >= 20) { fprintf(stderr, "sd: no Load_stage_tbl[%d]\n", i); return -1; }
    return (int)stage_tbl[i];
}
static void voice_load(int slot, int file) {
    if (file >= 0x10000) port_snd_pack_load_afs(slot, file - 0x10000);
}
static void voice_free(void) { tmsndPackFree(4); tmsndPackFree(3); }
void sdPlVoiceLoadN(void) {
    GUEST_VOICE_CTX();
    voice_free();
    voice_load(3, 0x10002 + (int8_t)vc_p1);   /* PS2 reuses the buffer when both ids match; same result */
    voice_load(4, 0x10002 + (int8_t)vc_p2);
    sdRequestEnableN();
}
void sdStVoiceLoadN(void) { GUEST_VOICE_CTX(); voice_free(); tmsndPackFree(2); voice_load(2, stage_file((int8_t)vc_stage)); sdRequestEnableN(); }
void sdDemoVoiceLoadN(int n) { voice_free(); voice_load(3, stage_file(15 + (int8_t)n)); sdRequestEnableN(); }
void sdSelVoiceLoadN(void) { voice_free(); voice_load(3, stage_file(12)); sdRequestEnableN(); }
void sdContVoiceLoadN(void) { voice_free(); voice_load(3, stage_file(13)); sdRequestEnableN(); }
void sdOpenVoiceLoadN(void) { voice_free(); voice_load(3, stage_file(14)); sdRequestEnableN(); }
void sdRequestEnableN(void) { se_disabled = 0; }
void sdRequestDisableN(void) { se_disabled = 1; }
void sdAllSeOffN(void) { tmsndAllStop(); }
/* sdRequestN / sdVolumeSet2N / sdPanSetN share the code -> (slot, id) remap: voice packs 3/4 skip record 0x38,
   slot 1 ids >= 0x80 live in slot 5 */
static int sd_slot(int code, unsigned *id) {
    int slot;
    if (se_disabled || *id > 0xA0) return -1;
    slot = (code & 0xF0) >> 4;
    if (slot - 3 < 2u && *id >= 0x38) ++*id;
    if (slot == 1 && *id >= 0x80) { slot += 4; *id -= 0x80; }
    return slot;
}
/* Optional observer (tests): sees every sdRequestN call with the caller's arguments, before the remap. */
void (*port_sd_request_hook)(int code, unsigned id, int pan, int prio) = 0;
/* P101: CVS2_SOUND_LOG=1 also reports a request that finds no data: "[snd] miss code C id I slot S: no pack" (slot
   not loaded), "no record" (id beyond the pack's records) or "no seq" (record not a playable entry / empty Tseq). */
void sdRequestN(int code, unsigned id, int pan, int prio) {
    static int log = -1; int s; unsigned id0 = id;
    if (log < 0) { const char *e = getenv("CVS2_SOUND_LOG"); log = e && *e == '1'; }
    if (port_sd_request_hook) port_sd_request_hook(code, id, pan, prio);
    s = sd_slot(code, &id);
    if (s < 0) return;
    tmsndRequest(s, (int)id, pan, prio);
    if (log && req_miss)
        fprintf(stderr, "[snd] miss code %#x id %#x slot %d: %s\n", code, id0, s,
                req_miss == REQ_NO_PACK ? "no pack" : req_miss == REQ_NO_RECORD ? "no record" : "no seq");
}
/* sdVolumeSet2N(code, id, vol) asm: tmsndVolChg(slot, id, vol & 0xFF, 0) */
void sdVolumeSet2N(int code, unsigned id, int vol) { int s = sd_slot(code, &id); if (s >= 0) tmsndVolChg(s, (int)id, vol & 0xFF, 0); }
/* sdPanSetN(code, id, pan, prio) asm: tmsndPanChg(slot, id, pan, prio), pan/prio passed through */
void sdPanSetN(int code, unsigned id, int pan, int prio) { int s = sd_slot(code, &id); if (s >= 0) tmsndPanChg(s, (int)id, pan, prio); }
void sdInitN(void) {
    port_snd_pack_load_afs(1, 0); port_snd_pack_load_afs(5, 1);   /* game files 0x10000/0x10001 */
    sdRequestEnableN();
}

/* ---- sd*N stream entry points (asm in sceusbkbsetreadmode): adx_tbl[n] == n for BGM 0..37, so n is the AFS00 id.
   The PS2 checks Sys+0x22 and disable_request and lives on the game's `adxt` (Adx_init); the host keeps its own handle.
   Volume: ADX_VolumeTbl[v & 0x7F] (0x3B4280, 0.1 dB) read from the ELF at first use; without the ELF -3*(127-v), -999 at 0.
   Fades (sdStreamFadeIn/OutN + _sdStreamFadeCtrl, per frame from sdSoundServerN) follow the asm: str_seq_volf += str_seq_fade,
   clamped to [0, str_seq_max_vol], ADXT_SetOutVol when the u8 volume changes. */
static HostAdxt *sd_adxt;
static int sd_max_vol = 0x7F;
static HostAdxt *sd_h(void) { if (!sd_adxt) { ADXT_Init(); sd_adxt = ADXT_Create(2, 0, 0); } return sd_adxt; }
static int32_t adx_vol_tbl[128]; static int adx_vol_ok = -1;
static int sd_vol_db10(int v) {
    v &= 0x7F;
    if (adx_vol_ok < 0) adx_vol_ok = port_elf_read(0x3B4280, adx_vol_tbl, sizeof adx_vol_tbl);
    if (adx_vol_ok == 0) return (int32_t)le32((uint8_t *)&adx_vol_tbl[v]);
    return v ? -3 * (0x7F - v) : -999;
}
static float str_volf, str_fade; static int str_vol;
int sdStrVolumeSetN(int v) {
    v &= 0xFF;
    if (v > sd_max_vol) v = sd_max_vol;
    str_vol = v; str_volf = (float)v; str_fade = 0;
    return ADXT_SetOutVol(sd_h(), sd_vol_db10(v));
}
int sdStreamStopN(void) { ADXT_Pause(sd_h(), 0); return ADXT_Stop(sd_h()); }
/* P193: optional observer (boot_slice PORT_SOUND_LOG): every BGM start with the game's stream number */
void (*port_sd_stream_hook)(int n) = 0;
int sdStreamStartN(int n) {
    if (port_sd_stream_hook) port_sd_stream_hook(n);
    sdStreamStopN();
    if (ADXT_StartAfs(sd_h(), 0, n & 0xFF)) return -1;
    sd_max_vol = 0x7F;
    return sdStrVolumeSetN(0x7F);
}
int sdStreamPauseN(int sw) { return ADXT_Pause(sd_h(), sw & 0xFF); }
void sdStreamFadeOutN(unsigned n) { float f = str_volf / (float)n; str_fade = f == 0 ? -1.0f : -f; }
void sdStreamFadeInN(unsigned n) { float f = ((float)sd_max_vol - str_volf) / (float)n; str_fade = f == 0 ? 1.0f : f; }
static void sd_stream_fade_ctrl(void) {
    float v = str_volf + str_fade;
    if (v < 0) { v = 0; str_fade = 0; }
    if ((int)((unsigned)v & 0xFF) > sd_max_vol) { v = (float)sd_max_vol; str_fade = 0; }
    if ((int)((unsigned)v & 0xFF) != str_vol) ADXT_SetOutVol(sd_h(), sd_vol_db10((int)v));
    str_volf = v; str_vol = (int)((unsigned)v & 0xFF);
}
/* SE port fades: spw[n] (0x14 stride) +8 f32 step, +0xC f32 vol, +0x10 u8 cur, +0x11 u8 max. Only sdVolumeSetN
   writes them (step 0, vol 127, cur/max 0x7F; _sdWorkInit clears spw), so no SE fade ever moves in the game. */
static struct { float step, vol; int cur, max; } se_fade[5];
static int cs_pause;
void port_snd_set_cs_pause(int on) { cs_pause = on; }
/* sdVolumeSetN(port, vol, n) 0x304A..: tmsndPortVol(port, vol & 0xFF), then resets spw[n] */
int sdVolumeSetN(int port, int vol, int n) {
    tmsndPortVol(port, vol & 0xFF);
    if (n >= 0 && n < 5) { se_fade[n].cur = 0x7F; se_fade[n].vol = 127.0f; se_fade[n].max = 0x7F; se_fade[n].step = 0; }
    return 0;
}
static void sd_fade_ctrl(int n) {   /* _sdFadeCtrl */
    float v = se_fade[n].vol + se_fade[n].step;
    if (v < 0) { v = 0; se_fade[n].step = 0; }
    if ((int)((unsigned)v & 0xFF) > se_fade[n].max) { v = (float)se_fade[n].max; se_fade[n].step = 0; }
    if ((int)((unsigned)v & 0xFF) != se_fade[n].cur) tmsndPortVol(n, (int)v);
    se_fade[n].cur = (int)((unsigned)v & 0xFF); se_fade[n].vol = v;
}
/* sdSoundServerN: nothing while CS_Pause_Work != 0 (game global; the port sets it via port_snd_set_cs_pause) */
void sdSoundServerN(void) {
    int n;
    GUEST_CS_PAUSE();
    if (cs_pause) return;
    sd_stream_fade_ctrl();
    for (n = 1; n <= 4; n++) sd_fade_ctrl(n);
}

/* Sound mode and stop wrappers */
int sdAllSoundOffN(void) {
    sdStreamStopN();
    tmsndAllStop();
    return 0;
}
int sdPortSoundOffN(int port) {
    port &= 0xFF;
    tmsndPortStop(port);
    if (port == 1) tmsndPortStop(5);
    return 0;
}
int sdStageVoiceOffN(void) {
    tmsndPortStop(2);
    return 0;
}
int sdSoundModeSetN(int mode) {
    tmsndOutputMode(mode != 0 ? 1 : 0);
    ADXT_SetOutputMono(mode != 0 ? 0 : 1);
    return 0;
}

/* Tamsoft sound driver IOP wrappers */
int ps2TamsndModuleInit(void) { return 1; }
int ps2CriadxModuleInit(void) { return 1; }
int ps2TamsndInit(void) { return 1; }
int ps2TamsndControll(void) { return 1; }

/* ADX glue */
int Adx_init(void) {
    ADXT_Init();
    return 1;
}
void *adxf_open_ck(void) {
    int stat = ADXT_GetStat(sd_h());
    /* stat 0, 3, 5 -> ready (non-null), stat 1, 2, 4 -> busy (NULL) */
    if (stat == ADXT_STAT_STOP || stat == ADXT_STAT_PLAYING || stat == ADXT_STAT_PLAYEND) {
        return (void *)1;
    }
    return NULL;
}

