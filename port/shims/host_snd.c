/* Host audio: ADX/VAG decode, mixer, ADXT_* and the sd*N stream entry points (see FLIB.md "Audio"). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_snd.h"
#include "port_log.h"
#ifdef PORT_HAVE_SDL
#include <SDL.h>
static SDL_AudioDeviceID dev;
#define LOCK()   do { if (dev) SDL_LockAudioDevice(dev); } while (0)
#define UNLOCK() do { if (dev) SDL_UnlockAudioDevice(dev); } while (0)
#else
#define LOCK()   do { } while (0)
#define UNLOCK() do { } while (0)
#endif

static uint32_t be32(const uint8_t *b) { return (uint32_t)b[0] << 24 | b[1] << 16 | b[2] << 8 | b[3]; }
static unsigned be16(const uint8_t *b) { return b[0] << 8 | b[1]; }
static uint32_t le32(const uint8_t *b) { return b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24; }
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
    out->pcm = calloc((size_t)total * ch, sizeof(int16_t));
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
    const uint8_t *hd, *bd, *v; long hs, bs, ho, bo, i, head = -1, start, stop, max;
    uint32_t vagi, n;
    memset(out, 0, sizeof *out);
    if (len < 32) return -1;
    ho = le32(pack); hs = le32(pack + 4); bo = le32(pack + 8); bs = le32(pack + 12);
    if (ho + hs > len || bo + bs > len) return -1;
    hd = pack + ho; bd = pack + bo;
    for (i = 0; i + 8 <= hs; i += 4) if (!memcmp(hd + i, "IECSdaeH", 8)) { head = i; break; }
    if (head < 0) return -1;
    vagi = le32(hd + head + 0x20);
    if (vagi + 16 > (uint32_t)hs || memcmp(hd + vagi, "IECSigaV", 8)) return -1;
    n = le32(hd + vagi + 12);
    if (idx < 0 || (uint32_t)idx > n) return -1;
    v = hd + vagi + le32(hd + vagi + 16 + 4 * idx);
    start = le32(v); stop = bs;
    for (i = 0; i <= (long)n; i++) {
        long o = le32(hd + vagi + le32(hd + vagi + 16 + 4 * i));
        if (o > start && o < stop) stop = o;
    }
    max = (stop - start) / 16 * 28;
    out->pcm = malloc((size_t)(max ? max : 1) * sizeof(int16_t));
    if (!out->pcm) return -1;
    out->frames = port_vag_decode(bd, start, stop, out->pcm, max);
    out->ch = 1; out->rate = v[4] | v[5] << 8;
    if (v[6]) { out->loop_start = 0; out->loop_end = out->frames; }
    return 0;
}

/* ---- mixer */
typedef struct { int used, paused; PortPcm p; double pos, step; float gain; } Voice;
static Voice voices[PORT_SND_VOICES];
static int mono;

static float db10_gain(int db10) { return db10 <= -960 ? 0.0f : (float)pow(10.0, db10 / 200.0); }

void port_snd_render(int16_t *out, int frames) {
    int f, v;
    for (f = 0; f < frames; f++) {
        float l = 0, r = 0;
        for (v = 0; v < PORT_SND_VOICES; v++) {
            Voice *x = &voices[v]; long i;
            if (!x->used || x->paused) continue;
            i = (long)x->pos;
            if (x->p.loop_end > 0 && i >= x->p.loop_end) { x->pos -= x->p.loop_end - x->p.loop_start; i = (long)x->pos; }
            if (i >= x->p.frames) { free(x->p.pcm); memset(x, 0, sizeof *x); continue; }
            if (x->p.ch == 1) { float s = x->p.pcm[i] * x->gain; l += s; r += s; }
            else { l += x->p.pcm[i * x->p.ch] * x->gain; r += x->p.pcm[i * x->p.ch + 1] * x->gain; }
            x->pos += x->step;
        }
        if (mono) l = r = (l + r) * 0.5f;
        out[2 * f] = (int16_t)clamp16((int)l);
        out[2 * f + 1] = (int16_t)clamp16((int)r);
    }
}

#ifdef PORT_HAVE_SDL
static void sdl_cb(void *u, Uint8 *buf, int bytes) { (void)u; port_snd_render((int16_t *)buf, bytes / 4); }
#endif
void port_snd_init(void) {
#ifdef PORT_HAVE_SDL
    static int done; const char *h = getenv("PORT_HEADLESS"); SDL_AudioSpec want, got;
    if (done) return;
    done = 1;
    if (h && *h == '1') return;
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) { fprintf(stderr, "SDL audio: %s\n", SDL_GetError()); return; }
    memset(&want, 0, sizeof want);
    want.freq = PORT_SND_RATE; want.format = AUDIO_S16SYS; want.channels = 2; want.samples = 1024; want.callback = sdl_cb;
    dev = SDL_OpenAudioDevice(NULL, 0, &want, &got, 0);
    if (!dev) { fprintf(stderr, "SDL audio: %s\n", SDL_GetError()); return; }
    SDL_PauseAudioDevice(dev, 0);
#endif
}

int port_snd_play(PortPcm *p, int db10) {
    int v;
    port_snd_init();
    LOCK();
    for (v = 0; v < PORT_SND_VOICES && voices[v].used; v++) ;
    if (v < PORT_SND_VOICES) {
        voices[v].p = *p; voices[v].used = 1; voices[v].paused = 0; voices[v].pos = 0;
        voices[v].step = (double)p->rate / PORT_SND_RATE; voices[v].gain = db10_gain(db10);
    }
    UNLOCK();
    if (v == PORT_SND_VOICES) { free(p->pcm); return -1; }
    p->pcm = 0;
    return v;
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
    ok = buf && ADXF_ReadNw(f, (int)(sz / 0x800), buf) >= 0 && port_adx_decode(buf, sz, &p) == 0;
    ADXF_Close(f); free(buf);
    if (!ok) { fprintf(stderr, "ADXT_StartAfs: AFS%02d #%d is not ADX type 3\n", patid, fid); return -1; }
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

/* ---- sd*N stream entry points (asm in sceusbkbsetreadmode): adx_tbl[n] == n for BGM 0..37, so n is the AFS00 id.
   The PS2 checks Sys+0x22 and disable_request and lives on the game's `adxt` (Adx_init); the host keeps its own handle.
   Volume: ADX_VolumeTbl[v & 0x7F] (0.1 dB) is approximated as -3*(127-v), -999 at 0 (table not copied from the ELF). */
static HostAdxt *sd_adxt;
static int sd_max_vol = 0x7F;
static HostAdxt *sd_h(void) { if (!sd_adxt) { ADXT_Init(); sd_adxt = ADXT_Create(2, 0, 0); } return sd_adxt; }
static int sd_vol_db10(int v) { v &= 0x7F; return v ? -3 * (0x7F - v) : -999; }
int sdStrVolumeSetN(int v) {
    v &= 0xFF;
    if (v > sd_max_vol) v = sd_max_vol;
    return ADXT_SetOutVol(sd_h(), sd_vol_db10(v));
}
int sdStreamStopN(void) { ADXT_Pause(sd_h(), 0); return ADXT_Stop(sd_h()); }
int sdStreamStartN(int n) {
    sdStreamStopN();
    ADXT_StartAfs(sd_h(), 0, n & 0xFF);
    sd_max_vol = 0x7F;
    return sdStrVolumeSetN(0x7F);
}
int sdStreamPauseN(int sw) { return ADXT_Pause(sd_h(), sw & 0xFF); }
