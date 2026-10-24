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
typedef struct { int used, paused, se; PortPcm p; double pos, step; float gain, gl, gr; long delay, left; } Voice;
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

int port_snd_play_ex(PortPcm *p, float gain, int pan, long delay, long max_frames, int se) {
    int v;
    port_snd_init();
    LOCK();
    for (v = 0; v < PORT_SND_VOICES && voices[v].used; v++) ;
    if (v < PORT_SND_VOICES) {
        Voice *x = &voices[v];
        x->p = *p; x->used = 1; x->paused = 0; x->pos = 0; x->se = se;
        x->step = (double)p->rate / PORT_SND_RATE; x->gain = gain;
        x->gl = x->gr = 1.0f;   /* linear pan, 1.0 both sides at the centre (0x40) */
        if (pan >= 0) { if (pan > 0x7F) pan = 0x7F; x->gl = pan <= 0x40 ? 1.0f : (0x7F - pan) / 63.0f; x->gr = pan >= 0x40 ? 1.0f : pan / 64.0f; }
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

/* ---- game ELF tables (read at runtime, never copied into the repo) */
const char *port_disc_dir(void);
int port_elf_read(uint32_t va, void *out, long n) {
    char path[1024]; const char *e = getenv("PORT_ELF"); FILE *f; uint8_t eh[0x34], ph[0x20]; int i, ok = -1;
    if (e && *e) snprintf(path, sizeof path, "%s", e); else snprintf(path, sizeof path, "%s/../SLUS_202.46", port_disc_dir());
    if (!(f = fopen(path, "rb"))) return -1;
    if (fread(eh, 1, sizeof eh, f) == sizeof eh && !memcmp(eh, "\177ELF", 4))
        for (i = 0; i < (eh[0x2C] | eh[0x2D] << 8) && ok; i++) {
            uint32_t off, vaddr, fsz;
            if (fseek(f, (long)le32(eh + 0x1C) + i * (eh[0x2A] | eh[0x2B] << 8), SEEK_SET) || fread(ph, 1, 0x20, f) != 0x20) break;
            off = le32(ph + 4); vaddr = le32(ph + 8); fsz = le32(ph + 16);
            if (le32(ph) == 1 && va >= vaddr && va + n <= vaddr + fsz)
                ok = fseek(f, (long)(off + va - vaddr), SEEK_SET) || fread(out, 1, (size_t)n, f) != (size_t)n ? -1 : 0;
        }
    fclose(f);
    return ok;
}

/* ---- Tamsoft SE: tmsnd* (asm, tmsndoutputmode TU) + the TSNDDRV.IRX side (docs/assets.md "Sound pack").
   tmsndRequest(slot, id, pan, prio): record id of part [3]; byte 0 == 1 plays, byte 3 != 0 chains to id+1.
   Record byte 9 = seq index (part [2]); byte 4 bit 7 = absolute pan (& 0x7F), else SND_PanTbl[pan].
   Seq bytecode: E0 vol, E1 pan, E2 prog, note-on `0x80|k, nn, vel` + u16 delta, `0x80|k, nn, 0` off, FF end.
   Key k+12 picks the program tone (single-key ranges) -> Sset -> Smpl (u16 vagi at +0) -> Vagi.
   UNVERIFIED (IOP seq interpreter not read): k+12 (fits 656/660 note-ons), tick = 1/600 s (delta vs sample
   length), gain = seqvol*vel*tonevol*progvol/127^4, pan sum around 0x40; samples play at the VAG rate. */
#define SE_TICK_RATE 600
static struct { uint8_t *d; long len; } packs[8];
static int se_count, se_disabled;
static uint32_t pan_tbl[16]; static int pan_tbl_ok = -1;

int tmsndPackFree(int slot) { if (slot >= 0 && slot < 8) { free(packs[slot].d); packs[slot].d = 0; packs[slot].len = 0; } return 0; }
int tmsndPackLoad(const uint8_t *buf, int slot) {
    long len = 0; int i;
    if (slot < 0 || slot >= 8 || !buf) return -1;
    for (i = 0; i < 4; i++) { long e = (long)le32(buf + 8 * i) + le32(buf + 8 * i + 4); if (e > len) len = e; }
    tmsndPackFree(slot);
    if (!(packs[slot].d = malloc((size_t)len))) return -1;
    memcpy(packs[slot].d, buf, (size_t)len); packs[slot].len = len;
    return 0;
}
int port_snd_pack_load_afs(int slot, int e) {
    void *f = ADXF_OpenAfs(1, e); long sz; uint8_t *buf; int r = -1;
    if (!f) { fprintf(stderr, "tmsnd: no AFS01 #%d\n", e); return -1; }
    sz = (long)ADXF_GetFsizeSct(f) * 0x800;
    if ((buf = malloc((size_t)sz)) && ADXF_ReadNw(f, (int)(sz / 0x800), buf) >= 0) r = tmsndPackLoad(buf, slot);
    ADXF_Close(f); free(buf);
    return r;
}
int tmsndAllStop(void) { port_snd_stop_se(); return 0; }
int port_snd_se_count(void) { return se_count; }

/* chunk entry i of an IECS table chunk at hd+co (offsets relative to the chunk), 0 if out of range */
static const uint8_t *hd_ent(const uint8_t *hd, long hs, uint32_t co, unsigned i) {
    uint32_t o;
    if (co + 16 > (uint32_t)hs || i > le32(hd + co + 12)) return 0;
    o = le32(hd + co + 16 + 4 * i);
    return o == 0xFFFFFFFF || co + o >= (uint32_t)hs ? 0 : hd + co + o;
}
static void se_note(int slot, int prog, int key, int vol, int pan, int vel, long t0, long ticks) {
    const uint8_t *pk = packs[slot].d, *hd = pk + le32(pk), *pr, *tn, *ss, *sm; long hs = (long)le32(pk + 4);
    uint32_t head = 0x10; int n, i, vi; PortPcm pcm;
    if (!(pr = hd_ent(hd, hs, le32(hd + head + 0x14), (unsigned)prog))) return;
    for (i = 0, tn = 0; i < pr[4]; i++) { const uint8_t *t = pr + le32(pr) + i * pr[5]; if (t[2] <= key && key <= t[4]) { tn = t; break; } }
    if (!tn || !(ss = hd_ent(hd, hs, le32(hd + head + 0x18), tn[0] | tn[1] << 8)) || !(n = ss[3])) return;
    if (!(sm = hd_ent(hd, hs, le32(hd + head + 0x1C), ss[4] | ss[5] << 8))) return;
    vi = sm[0] | sm[1] << 8;
    if (port_pack_vag(pk, packs[slot].len, vi, &pcm)) return;
    pan += tn[17] - 0x40 + pr[7] - 0x40;
    pan = pan < 0 ? 0 : pan > 0x7F ? 0x7F : pan;
    if (port_snd_play_ex(&pcm, vol * vel * tn[16] * pr[6] / (127.0f * 127 * 127 * 127), pan,
                         t0 * PORT_SND_RATE / SE_TICK_RATE, pcm.loop_end > 0 ? ticks * PORT_SND_RATE / SE_TICK_RATE : 0, 1) >= 0)
        se_count++;
}
static void se_seq(int slot, int seq, int pan) {
    const uint8_t *pk = packs[slot].d, *tb = pk + le32(pk + 16), *s; long ts = (long)le32(pk + 20), t = 0; uint32_t o;
    int vol = 0x7F, sp = 0x40, prog = 0, i, on_k = -1; long on_t = 0; int on_vel = 0;
    if (16 + 4 * seq + 4 > ts || seq >= (tb[14] | tb[15] << 8)) return;
    o = le32(tb + 16 + 4 * seq) & 0xFFFFFF;
    for (s = tb + o, i = 0; o + i < (uint32_t)ts && s[i] != 0xFF; ) {
        uint8_t b = s[i];
        if (b == 0xE0) { vol = s[i + 1]; i += 2; }
        else if (b == 0xE1) { sp = s[i + 1]; i += 2; }
        else if (b == 0xE2) { prog = s[i + 1]; i += 2; }
        else if (b >= 0x80 && b < 0xE0) {
            int k = b & 0x7F, vel = s[i + 2];
            if (vel && on_k < 0) { on_k = k; on_t = t; on_vel = vel; }
            else if (!vel && k == on_k) { se_note(slot, prog, on_k + 12, vol, pan + sp - 0x40, on_vel, on_t, t - on_t); on_k = -1; }
            i += 3;
            if (s[i] != 0xFF && s[i] < 0x80) { t += s[i] | s[i + 1] << 8; i += 2; }
        } else { fprintf(stderr, "tmsnd: seq %d op %02X\n", seq, b); break; }
    }
    if (on_k >= 0) se_note(slot, prog, on_k + 12, vol, pan + sp - 0x40, on_vel, on_t, 0);
}
int tmsndRequest(int slot, int id, int pan, int prio) {
    const uint8_t *pk, *rec; long n;
    (void)prio;
    slot &= 0x7F;
    if (slot >= 8 || !(pk = packs[slot].d)) return 0;
    if (pan_tbl_ok < 0) pan_tbl_ok = port_elf_read(0x3B4480, pan_tbl, sizeof pan_tbl); /* SND_PanTbl */
    rec = pk + le32(pk + 24); n = (long)le32(pk + 28) / 16;
    for (; id < 0x80 && id < n; id++) {
        const uint8_t *r = rec + 16 * id;
        if (r[0] == 1) {
            int p = r[4] & 0x80 ? r[4] & 0x7F : pan_tbl_ok == 0 && pan >= 0 && pan < 16 ? (int)(le32((uint8_t *)&pan_tbl[pan]) & 0x7F) : 0x40;
            se_seq(slot, r[9], p);
        }
        if (!r[3]) break;
    }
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
    voice_free();
    voice_load(3, 0x10002 + (int8_t)vc_p1);   /* PS2 reuses the buffer when both ids match; same result */
    voice_load(4, 0x10002 + (int8_t)vc_p2);
    sdRequestEnableN();
}
void sdStVoiceLoadN(void) { voice_free(); tmsndPackFree(2); voice_load(2, stage_file((int8_t)vc_stage)); sdRequestEnableN(); }
void sdDemoVoiceLoadN(int n) { voice_free(); voice_load(3, stage_file(15 + (int8_t)n)); sdRequestEnableN(); }
void sdSelVoiceLoadN(void) { voice_free(); voice_load(3, stage_file(12)); sdRequestEnableN(); }
void sdContVoiceLoadN(void) { voice_free(); voice_load(3, stage_file(13)); sdRequestEnableN(); }
void sdOpenVoiceLoadN(void) { voice_free(); voice_load(3, stage_file(14)); sdRequestEnableN(); }
void sdRequestEnableN(void) { se_disabled = 0; }
void sdRequestDisableN(void) { se_disabled = 1; }
void sdAllSeOffN(void) { tmsndAllStop(); }
void sdRequestN(int code, unsigned id, int pan, int prio) {
    int slot;
    if (se_disabled || id > 0xA0) return;
    slot = (code & 0xF0) >> 4;
    if (slot - 3 < 2u && id >= 0x38) id++;
    if (slot == 1 && id >= 0x80) { slot += 4; id -= 0x80; }
    tmsndRequest(slot, (int)id, pan, prio);
}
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
int sdStreamStartN(int n) {
    sdStreamStopN();
    ADXT_StartAfs(sd_h(), 0, n & 0xFF);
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
/* PS2: skipped while CS_Pause_Work != 0 (game global, not checked here); _sdFadeCtrl(1..4) SE fades not done. */
void sdSoundServerN(void) { sd_stream_fade_ctrl(); }
