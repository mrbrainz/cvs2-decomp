/* PSP live streaming ADX/VAG audio bridge (clang o32). */
#include "psp_vol.h"
#include "psp_snd_bridge.h"
#include "psp_snd.h"
#include "psp_audio_hw.h"
#include "psp_disc.h"
#include "port_iso.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define AFS_COUNT       2
#define AFS_MAX_ENTRIES 4096u
#define PACK_SLOTS      8
#define SE_TRACKS       16
#define TRK_MAX_VOICES  4
#define SE_TICK_RATE    240u

#define GUEST_BLOCK_LO  0x37C780u
#define VA_STAGE_TBL    0x3B4230u
#define VA_ADX_VOL_TBL  0x3B4280u
#define VA_SND_PAN_TBL  0x3B4480u

extern int port_psp_fast_boot;
extern unsigned char port_guest_image[];
extern unsigned char player_work[];
extern unsigned char CS_Pause_Work[];
extern signed char stage_type;

const char *port_disc_dir(void);

typedef struct {
    uint32_t off;
    uint32_t size;
} PspAfsEntry;

typedef struct {
    int open;
    int is_iso;
    uint64_t iso_off;
    FILE *fp;
    uint32_t count;
    PspAfsEntry *entries;
} PspAfsArchive;

typedef struct {
    uint8_t *d;
    uint32_t len;
    uint32_t bd_off;
    uint32_t bd_size;
    uint32_t hd_off;
    uint32_t hd_size;
    uint32_t vagi_off;
    uint32_t nvag;
    PspVagSample *vags;
    int8_t *vag_state; /* 0 = unparsed, 1 = ok, -1 = invalid */
    int voices_played;
} PspTmsndPack;

typedef struct {
    int used;
    int prio;
    int id;
    int group;
    int vol;
    int pan;
    uint32_t start;
    uint32_t end_frame;
    int hold;
    int nvoices;
    int8_t voices[TRK_MAX_VOICES];
} PspSeTrack;

typedef struct {
    int is_iso;
    uint64_t base_off;
    uint32_t size;
    FILE *fp;
} PspBgmStreamCtx;

typedef struct {
    int live_audio;
    PspAfsArchive afs[AFS_COUNT];
    PspBgmStreamCtx bgm_ctx;
    PspTmsndPack packs[PACK_SLOTS];
    PspSeTrack trk[PACK_SLOTS][SE_TRACKS];
    int port_vol[PACK_SLOTS];
    int pack_entry[PACK_SLOTS];     /* P233: AFS entry + 1 of each loaded pack (0 = none) */
    int pack_dropped[PACK_SLOTS];   /* entry + 1 of a pack dropped with the volatile pool, to load again */
    int se_disabled;
    uint32_t se_serial;
    uint32_t frame;

    int sd_max_vol;
    int str_vol;
    float str_volf;
    float str_fade;

    struct {
        float step;
        float vol;
        int cur;
        int max;
    } se_fade[5];
} PspSndBridge;

/* Single 4-byte pointer in .bss; all tables and pack state live on the heap. */
static PspSndBridge *B;

static uint32_t le32(const uint8_t *b) {
    return (uint32_t)b[0] | ((uint32_t)b[1] << 8) |
           ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
}

static uint16_t le16(const uint8_t *b) {
    return (uint16_t)((uint16_t)b[0] | ((uint16_t)b[1] << 8));
}

static int bridge_active(void) {
    return B && !port_psp_fast_boot;
}

static const uint8_t *guest_ptr(uint32_t va) {
    if (va < GUEST_BLOCK_LO) return NULL;
    return port_guest_image + (va - GUEST_BLOCK_LO);
}

static int guest_tables_loaded(void) {
    const uint8_t *p = guest_ptr(VA_STAGE_TBL);
    return p && le32(p) != 0;
}

static int afs_open_one(int ptid, PspAfsArchive *a) {
    uint8_t hdr[8];
    uint32_t cnt = 0;
    memset(a, 0, sizeof(*a));

    if (psp_disc_source_kind() != NULL) {
        const char *img = port_disc_image();
        char iso_path[64];
        uint32_t lsn = 0, sz = 0;
        snprintf(iso_path, sizeof(iso_path), "iso:/PS2/AFS%02d.AFS", ptid);
        if (!img || port_iso_find(img, iso_path, &lsn, &sz) != 0) {
            return -1;
        }
        a->is_iso = 1;
        a->iso_off = (uint64_t)lsn * PORT_ISO_SECTOR;
        if (psp_disc_read_at(a->iso_off, hdr, sizeof(hdr)) != 0) {
            return -1;
        }
    } else {
        char path[320];
        const char *dir = port_disc_dir();
        FILE *fp = NULL;
        if (dir && *dir) {
            snprintf(path, sizeof(path), "%s/AFS%02d.AFS", dir, ptid);
            fp = fopen(path, "rb");
        }
        if (!fp) {
            snprintf(path, sizeof(path), "PS2/AFS%02d.AFS", ptid);
            fp = fopen(path, "rb");
        }
        if (!fp) return -1;
        if (fread(hdr, 1, sizeof(hdr), fp) != sizeof(hdr)) {
            fclose(fp);
            return -1;
        }
        a->is_iso = 0;
        a->fp = fp;
    }

    if (memcmp(hdr, "AFS", 4) != 0) {
        if (a->fp) { fclose(a->fp); a->fp = NULL; }
        return -1;
    }
    cnt = le32(hdr + 4);
    if (cnt == 0 || cnt > AFS_MAX_ENTRIES) {
        if (a->fp) { fclose(a->fp); a->fp = NULL; }
        return -1;
    }

    a->entries = (PspAfsEntry *)calloc(cnt, sizeof(PspAfsEntry));
    if (!a->entries) {
        if (a->fp) { fclose(a->fp); a->fp = NULL; }
        return -1;
    }

    if (a->is_iso) {
        if (psp_disc_read_at(a->iso_off + 8u, a->entries, cnt * sizeof(PspAfsEntry)) != 0) {
            free(a->entries);
            a->entries = NULL;
            return -1;
        }
    } else {
        if (fseek(a->fp, 8L, SEEK_SET) != 0 ||
            fread(a->entries, sizeof(PspAfsEntry), cnt, a->fp) != cnt) {
            free(a->entries);
            a->entries = NULL;
            fclose(a->fp);
            a->fp = NULL;
            return -1;
        }
    }

    a->count = cnt;
    a->open = 1;
    return 0;
}

static void afs_close_one(PspAfsArchive *a) {
    if (a->fp) {
        fclose(a->fp);
        a->fp = NULL;
    }
    free(a->entries);
    a->entries = NULL;
    a->count = 0;
    a->open = 0;
}

static int adx_stream_read(void *ctx, uint32_t offset, void *dst, uint32_t size) {
    PspBgmStreamCtx *c = (PspBgmStreamCtx *)ctx;
    if (!c || !dst || offset >= c->size) return -1;
    if (size > c->size - offset) size = c->size - offset;
    if (size == 0) return 0;

    if (c->is_iso) {
        if (psp_disc_read_at(c->base_off + offset, dst, size) != 0) return -1;
        return (int)size;
    }
    if (!c->fp) return -1;
    if (fseek(c->fp, (long)(c->base_off + offset), SEEK_SET) != 0) return -1;
    size_t got = fread(dst, 1, size, c->fp);
    return got > 0 ? (int)got : -1;
}

static int sd_vol_db10(int v) {
    v &= 0x7F;
    if (guest_tables_loaded()) {
        const uint8_t *tbl = guest_ptr(VA_ADX_VOL_TBL);
        return (int)(int32_t)le32(tbl + 4 * v);
    }
    return v ? -3 * (0x7F - v) : -999;
}

static int gain_to_db10(float gain) {
    if (gain <= 0.000015f) return -999;
    if (gain >= 1.0f) return 0;
    return (int)(logf(gain) * (200.0f / 2.302585093f));
}

static void track_stop(int slot, int t) {
    PspSeTrack *tr = &B->trk[slot][t];
    for (int i = 0; i < tr->nvoices; i++) {
        if (tr->voices[i] >= 0) {
            psp_snd_vag_stop(tr->voices[i]);
        }
    }
    memset(tr, 0, sizeof(*tr));
}

static int track_alive(int slot, int t) {
    PspSeTrack *tr = &B->trk[slot][t];
    if (!tr->used) return 0;
    if (tr->hold) return 1;
    if ((int32_t)(tr->end_frame - B->frame) > 0) return 1;
    tr->used = 0;
    return 0;
}

static int track_alloc(int slot, int prio, int id, int group, int excl) {
    int t, best = -1;
    int lim = prio ? prio - 1 : 0;
    if (excl) {
        for (t = 0; t < SE_TRACKS; t++) {
            if (B->trk[slot][t].used && B->trk[slot][t].group == group) {
                track_stop(slot, t);
            }
        }
    }
    for (t = SE_TRACKS - 1; t >= 0; t--) {
        if (!B->trk[slot][t].used || !track_alive(slot, t)) break;
    }
    if (t < 0) {
        for (t = SE_TRACKS - 1; t >= 0; t--) {
            if (B->trk[slot][t].prio <= lim &&
                (best < 0 || (int32_t)(B->trk[slot][t].start - B->trk[slot][best].start) < 0)) {
                best = t;
            }
        }
        if (best < 0) return -1;
        t = best;
        track_stop(slot, t);
    }
    memset(&B->trk[slot][t], 0, sizeof(B->trk[slot][t]));
    B->trk[slot][t].used = 1;
    B->trk[slot][t].prio = prio;
    B->trk[slot][t].id = id;
    B->trk[slot][t].group = group;
    B->trk[slot][t].vol = 0x7F;
    B->trk[slot][t].start = B->se_serial++;
    B->trk[slot][t].end_frame = B->frame + 1;
    return t;
}

static void pack_free(int slot) {
    if (slot < 0 || slot >= PACK_SLOTS) return;
    for (int t = 0; t < SE_TRACKS; t++) {
        B->trk[slot][t].used = 0;
        B->trk[slot][t].hold = 0;
        B->trk[slot][t].nvoices = 0;
    }
    if (B->packs[slot].voices_played) {
        /* Stop mixer voices immediately under audio lock before freeing bd_base. */
        psp_snd_vag_stop_all();
        B->packs[slot].voices_played = 0;
    }
    psp_vol_free(B->packs[slot].d);
    free(B->packs[slot].vags);
    free(B->packs[slot].vag_state);
    memset(&B->packs[slot], 0, sizeof(B->packs[slot]));
    B->pack_entry[slot] = 0;
}

static int pack_parse_header(PspTmsndPack *pk) {
    const uint8_t *d = pk->d;
    uint32_t len = pk->len;
    if (!d || len < 32u) return -1;

    uint32_t ho = le32(d + 0), hs = le32(d + 4);
    uint32_t bo = le32(d + 8), bs = le32(d + 12);
    if (ho > len || hs > len - ho || bo > len || bs > len - bo) return -1;

    const uint8_t *hd = d + ho;
    int64_t head = -1;
    for (uint32_t i = 0; i + 8u <= hs; i += 4u) {
        if (memcmp(hd + i, "IECSdaeH", 8) == 0) {
            head = (int64_t)i;
            break;
        }
    }
    if (head < 0 || hs - (uint32_t)head < 0x24u) return -1;

    uint32_t vagi = le32(hd + head + 0x20);
    if (vagi > hs || hs - vagi < 16u || memcmp(hd + vagi, "IECSigaV", 8) != 0) return -1;

    uint32_t max_idx = le32(hd + vagi + 12);
    if ((uint64_t)max_idx + 1u > (uint64_t)(hs - vagi - 16u) / 4u) return -1;

    uint32_t nvag = max_idx + 1u;
    pk->vags = (PspVagSample *)calloc(nvag, sizeof(PspVagSample));
    pk->vag_state = (int8_t *)calloc(nvag, sizeof(int8_t));
    if (!pk->vags || !pk->vag_state) return -1;

    pk->hd_off = ho;
    pk->hd_size = hs;
    pk->bd_off = bo;
    pk->bd_size = bs;
    pk->vagi_off = vagi;
    pk->nvag = nvag;
    return 0;
}

static int pack_load_afs(int slot, int entry) {
    if (slot < 0 || slot >= PACK_SLOTS) return -1;
    PspAfsArchive *afs = &B->afs[1];
    if (!afs->open || entry < 0 || (uint32_t)entry >= afs->count) return -1;

    uint32_t off = afs->entries[entry].off;
    uint32_t sz = afs->entries[entry].size;
    if (sz < 32u) return -1;

    uint8_t *buf = (uint8_t *)psp_vol_alloc(sz);   /* P233: the volatile pool on a PSP-1000 */
    if (!buf) return -1;

    int rd_ok = -1;
    if (afs->is_iso) {
        rd_ok = psp_disc_read_at(afs->iso_off + off, buf, sz);
    } else if (afs->fp) {
        if (fseek(afs->fp, (long)off, SEEK_SET) == 0 &&
            fread(buf, 1, sz, afs->fp) == sz) {
            rd_ok = 0;
        }
    }
    if (rd_ok != 0) {
        psp_vol_free(buf);
        return -1;
    }

    uint32_t pack_len = 0;
    for (int i = 0; i < 4; i++) {
        uint32_t eo = le32(buf + 8 * i);
        uint32_t es = le32(buf + 8 * i + 4);
        if (eo <= sz && es <= sz - eo && eo + es > pack_len) {
            pack_len = eo + es;
        }
    }
    if (pack_len < 32u || pack_len > sz) {
        psp_vol_free(buf);
        return -1;
    }

    pack_free(slot);
    B->packs[slot].d = buf;
    B->packs[slot].len = pack_len;
    if (pack_parse_header(&B->packs[slot]) != 0) {
        pack_free(slot);
        return -1;
    }
    B->pack_entry[slot] = entry + 1;
    return 0;
}

/* P233: the volatile pool is about to be given back: stop the voices and drop the packs kept in it. */
void psp_snd_drop_pool(void) {
    int slot;
    if (!B) return;
    for (slot = 0; slot < PACK_SLOTS; slot++) {
        if (!B->packs[slot].d || !psp_vol_owns(B->packs[slot].d)) continue;
        B->packs[slot].voices_played = 1;   /* pack_free stops every mixer voice first */
        B->pack_dropped[slot] = B->pack_entry[slot];
        B->packs[slot].d = NULL;            /* pool memory: nothing to free */
        pack_free(slot);
    }
}

/* After the pool is held again: load the dropped packs from the disc. Returns how many. */
int psp_snd_reload_dropped(void) {
    int slot, n = 0;
    if (!B) return 0;
    for (slot = 0; slot < PACK_SLOTS; slot++) {
        if (!B->pack_dropped[slot]) continue;
        if (pack_load_afs(slot, B->pack_dropped[slot] - 1) == 0) n++;
        B->pack_dropped[slot] = 0;
    }
    return n;
}

static const PspVagSample *pack_get_vag(int slot, uint32_t idx) {
    PspTmsndPack *pk = &B->packs[slot];
    if (!pk->d || idx >= pk->nvag) return NULL;
    if (pk->vag_state[idx] == 1) return &pk->vags[idx];
    if (pk->vag_state[idx] < 0) return NULL;

    const uint8_t *hd = pk->d + pk->hd_off;
    const uint8_t *vagi_ptr = hd + pk->vagi_off;
    uint32_t vagi_avail = pk->hd_size - pk->vagi_off;
    uint32_t rel = le32(vagi_ptr + 16u + 4u * idx);
    if (rel > vagi_avail || vagi_avail - rel < 7u) {
        pk->vag_state[idx] = -1;
        return NULL;
    }

    const uint8_t *v = vagi_ptr + rel;
    uint32_t start = le32(v);
    uint32_t stop = pk->bd_size;
    if (start >= pk->bd_size) {
        pk->vag_state[idx] = -1;
        return NULL;
    }
    for (uint32_t i = 0; i < pk->nvag; i++) {
        uint32_t r2 = le32(vagi_ptr + 16u + 4u * i);
        if (r2 <= vagi_avail && vagi_avail - r2 >= 7u) {
            uint32_t o = le32(vagi_ptr + r2);
            if (o > start && o < stop) stop = o;
        }
    }
    int rate = (int)le16(v + 4);
    if (psp_vag_parse(pk->d + pk->bd_off, stop, start, rate, &pk->vags[idx]) != 0) {
        pk->vag_state[idx] = -1;
        return NULL;
    }
    pk->vag_state[idx] = 1;
    return &pk->vags[idx];
}

static const uint8_t *hd_ent(const uint8_t *hd, uint32_t hs, uint32_t co, unsigned i) {
    if (co + 16u > hs || i > le32(hd + co + 12)) return NULL;
    uint32_t o = le32(hd + co + 16 + 4 * i);
    if (o == 0xFFFFFFFFu || co + o >= hs) return NULL;
    return hd + co + o;
}

static void se_note(int slot, int t, int prog, int key, int vol, int poff, int vel) {
    PspTmsndPack *pk = &B->packs[slot];
    if (!pk->d) return;
    const uint8_t *hd = pk->d + pk->hd_off;
    uint32_t hs = pk->hd_size;
    const uint32_t head = 0x10u;

    const uint8_t *pr = hd_ent(hd, hs, le32(hd + head + 0x14), (unsigned)prog);
    if (!pr) return;

    const uint8_t *tn = NULL;
    for (int i = 0; i < pr[4]; i++) {
        const uint8_t *x = pr + le32(pr) + i * pr[5];
        if (x[2] <= key && key <= x[4]) {
            tn = x;
            break;
        }
    }
    if (!tn) return;

    const uint8_t *ss = hd_ent(hd, hs, le32(hd + head + 0x18), le16(tn));
    if (!ss || !ss[3]) return;

    const uint8_t *sm = hd_ent(hd, hs, le32(hd + head + 0x1C), le16(ss + 4));
    if (!sm) return;

    uint32_t vi = le16(sm);
    const PspVagSample *samp = pack_get_vag(slot, vi);
    if (!samp) return;

    poff += (int)tn[17] - 0x40 + (int)pr[7] - 0x40 + (int)sm[0x0D] - 0x40;
    float g0 = (float)vol * (float)vel * (float)tn[16] * (float)pr[6] /
               (127.0f * 127.0f * 127.0f * 127.0f) * ((float)sm[0x10] / 127.0f);
    float gain = g0 * ((float)B->trk[slot][t].vol / 127.0f) *
                 ((float)B->port_vol[slot] / 128.0f);
    int pan = B->trk[slot][t].pan + poff;
    if (pan < 0) pan = 0;
    if (pan > 0x7F) pan = 0x7F;

    int voice = psp_snd_vag_play(samp, gain_to_db10(gain), pan);
    if (voice >= 0) {
        pk->voices_played = 1;
        PspSeTrack *tr = &B->trk[slot][t];
        if (tr->nvoices < TRK_MAX_VOICES) {
            tr->voices[tr->nvoices++] = (int8_t)voice;
        }
        if (samp->rate > 0) {
            uint32_t frames = (uint32_t)(((uint64_t)samp->len * 60u) / (uint32_t)samp->rate) + 2u;
            uint32_t end_f = B->frame + frames;
            if ((int32_t)(end_f - tr->end_frame) > 0) tr->end_frame = end_f;
        }
    }
}

static void se_seq(int slot, int t, int seq) {
    const uint8_t *pk = B->packs[slot].d;
    const uint8_t *tb = pk + le32(pk + 16);
    uint32_t ts = le32(pk + 20);
    uint32_t o = le32(tb + 16 + 4 * seq) & 0xFFFFFFu;
    const uint8_t *s = tb + o;

    int vol = 0x7F, poff = 0, prog = 0, on_k = -1, on_vel = 0;
    uint32_t i = 0;

    while (o + i + 2u < ts && s[i] != 0xFF && s[i] != 0xF8) {
        uint8_t b = s[i];
        if (b < 0x80) {
            i += (s[i + 1] < 0x80) ? 2u : 1u;
        } else if (b == 0xE0) {
            vol = s[i + 1];
            i += 2u;
        } else if (b == 0xE1) {
            poff = (int)s[i + 1] - 0x40;
            i += 2u;
        } else if (b == 0xE2) {
            prog = s[i + 1];
            i += 2u;
        } else if ((b >= 0xE3 && b <= 0xEA) || b == 0xFD || b == 0xFE) {
            i += (b == 0xE3) ? 3u : (b == 0xE5 || b == 0xE6) ? 1u : 2u;
        } else if (b < 0xE0) {
            int k = b & 0x7F;
            i++;
            if (s[i] & 0x80) i++;
            int vel = s[i++];
            if (vel && on_k < 0) {
                on_k = k;
                on_vel = vel;
            } else if (!vel && k == on_k) {
                se_note(slot, t, prog, on_k + 12, vol, poff, on_vel);
                on_k = -1;
            }
        } else {
            break;
        }
    }

    if (o + i + 2u < ts && s[i] == 0xF8) {
        uint32_t j = (uint32_t)le16(s + i + 1);
        uint32_t e = o + i;
        while (j < e && tb[j] < 0x80) j += (tb[j + 1] < 0x80) ? 2u : 1u;
        if (j >= e) B->trk[slot][t].hold = 1;
    }
    if (on_k >= 0) {
        se_note(slot, t, prog, on_k + 12, vol, poff, on_vel);
    }
}

static int rec_pan(const uint8_t *r, int pan) {
    if (r[4] & 0x80) return r[4] & 0x7F;
    if (guest_tables_loaded() && pan >= 0 && pan < 16) {
        const uint8_t *tbl = guest_ptr(VA_SND_PAN_TBL);
        return (int)(le32(tbl + 4 * pan) & 0x7Fu);
    }
    return 0x40;
}

static int rec_group(const uint8_t *r, int prio) {
    return r[0xE] == 0xFF ? 0 : (r[0xE] + prio * 20) & 0x7F;
}

static void tmsnd_request(int slot, int id, int pan, int prio) {
    slot &= 0x7F;
    if (slot >= PACK_SLOTS || !B->packs[slot].d) return;

    const uint8_t *pk = B->packs[slot].d;
    const uint8_t *rec = pk + le32(pk + 24);
    uint32_t n = le32(pk + 28) / 16u;
    const uint8_t *tb = pk + le32(pk + 16);
    uint32_t ts = le32(pk + 20);

    for (; id >= 0 && (uint32_t)id < 0x80u && (uint32_t)id < n; id++) {
        const uint8_t *r = rec + 16 * id;
        int seq = id;
        if (r[0] == 1 && 16u + 4u * (uint32_t)seq + 4u <= ts &&
            seq < (int)le16(tb + 14) &&
            (le32(tb + 16 + 4 * seq) & 0xFFFFFFu) != 0) {
            int t = track_alloc(slot, (int)(le32(tb + 16 + 4 * seq) >> 24), id,
                                rec_group(r, prio), r[0xE] != 0xFF);
            if (t >= 0) {
                B->trk[slot][t].pan = rec_pan(r, pan);
                se_seq(slot, t, seq);
            }
        }
        if (!r[3]) break;
    }
}

static void tmsnd_se_chg(int slot, int id, int prio, int vol, int pan, int use_rec_pan) {
    slot &= 0x7F;
    if (slot >= PACK_SLOTS || !B->packs[slot].d) return;

    const uint8_t *pk = B->packs[slot].d;
    const uint8_t *rec = pk + le32(pk + 24);
    uint32_t n = le32(pk + 28) / 16u;

    for (; id >= 0 && (uint32_t)id < 0x80u && (uint32_t)id < n; id++) {
        const uint8_t *r = rec + 16 * id;
        if (r[0] == 1) {
            int g = rec_group(r, prio);
            int p = use_rec_pan ? rec_pan(r, pan) : -1;
            for (int t = 0; t < SE_TRACKS; t++) {
                if (B->trk[slot][t].used && B->trk[slot][t].id == id &&
                    B->trk[slot][t].group == g) {
                    if (vol >= 0) B->trk[slot][t].vol = vol & 0x7F;
                    if (p >= 0) B->trk[slot][t].pan = p;
                }
            }
        }
        if (!r[3]) break;
    }
}

static void tmsnd_port_stop(int port) {
    port &= 0xFF;
    if (port < PACK_SLOTS) {
        for (int t = 0; t < SE_TRACKS; t++) {
            if (B->trk[port][t].used) track_stop(port, t);
        }
    }
}

static void tmsnd_all_stop(void) {
    psp_snd_vag_stop_all();
    memset(B->trk, 0, sizeof(B->trk));
}

static int stage_file(int i) {
    if (!guest_tables_loaded() || i < 0 || i >= 20) return -1;
    const uint8_t *tbl = guest_ptr(VA_STAGE_TBL);
    return (int)le32(tbl + 4 * i);
}

static void voice_load(int slot, int file) {
    if (file >= 0x10000) pack_load_afs(slot, file - 0x10000);
}

static void voice_free(void) {
    pack_free(4);
    pack_free(3);
}

static int sd_slot(int code, unsigned *id) {
    int slot;
    if (B->se_disabled || *id > 0xA0u) return -1;
    slot = (code & 0xF0) >> 4;
    if ((unsigned)(slot - 3) < 2u && *id >= 0x38u) ++*id;
    if (slot == 1 && *id >= 0x80u) {
        slot += 4;
        *id -= 0x80u;
    }
    return slot;
}

static void sd_stream_fade_ctrl(void) {
    float v = B->str_volf + B->str_fade;
    if (v < 0.0f) {
        v = 0.0f;
        B->str_fade = 0.0f;
    }
    if ((int)((unsigned)v & 0xFFu) > B->sd_max_vol) {
        v = (float)B->sd_max_vol;
        B->str_fade = 0.0f;
    }
    if ((int)((unsigned)v & 0xFFu) != B->str_vol) {
        psp_snd_bgm_set_vol(sd_vol_db10((int)v));
    }
    B->str_volf = v;
    B->str_vol = (int)((unsigned)v & 0xFFu);
}

static void sd_fade_ctrl(int n) {
    float v = B->se_fade[n].vol + B->se_fade[n].step;
    if (v < 0.0f) {
        v = 0.0f;
        B->se_fade[n].step = 0.0f;
    }
    if ((int)((unsigned)v & 0xFFu) > B->se_fade[n].max) {
        v = (float)B->se_fade[n].max;
        B->se_fade[n].step = 0.0f;
    }
    if ((int)((unsigned)v & 0xFFu) != B->se_fade[n].cur) {
        B->port_vol[n] = (int)v & 0x7F;
    }
    B->se_fade[n].cur = (int)((unsigned)v & 0xFFu);
    B->se_fade[n].vol = v;
}

int psp_snd_bridge_init(int live_audio) {
    if (B) return 0;

    B = (PspSndBridge *)calloc(1, sizeof(PspSndBridge));
    if (!B) return -1;

    B->live_audio = live_audio ? 1 : 0;
    B->sd_max_vol = 0x7F;
    B->str_vol = 0x7F;
    B->str_volf = 127.0f;
    for (int i = 0; i < PACK_SLOTS; i++) {
        B->port_vol[i] = 127;
    }

    if (live_audio) {
        if (psp_snd_init(1) != 0) {
            free(B);
            B = NULL;
            return -1;
        }
    }

    afs_open_one(0, &B->afs[0]);
    afs_open_one(1, &B->afs[1]);
    return 0;
}

void psp_snd_bridge_shutdown(void) {
    if (!B) return;

    if (B->live_audio) {
        psp_snd_report();
        psp_snd_shutdown();
    }
    for (int i = 0; i < PACK_SLOTS; i++) {
        psp_vol_free(B->packs[i].d);
        free(B->packs[i].vags);
        free(B->packs[i].vag_state);
    }
    afs_close_one(&B->afs[0]);
    afs_close_one(&B->afs[1]);
    free(B);
    B = NULL;
}

void __wrap_sdInitN(void) {
    if (!bridge_active()) return;
    pack_load_afs(1, 0);
    pack_load_afs(5, 1);
    B->se_disabled = 0;
}

int __wrap_sdStreamStartN(int n) {
    if (!bridge_active()) return 0;
    psp_snd_bgm_pause(0);
    psp_snd_bgm_stop();

    PspAfsArchive *afs = &B->afs[0];
    int fid = n & 0xFF;
    if (!afs->open || fid < 0 || (uint32_t)fid >= afs->count) return -1;

    B->bgm_ctx.is_iso = afs->is_iso;
    B->bgm_ctx.base_off = (afs->is_iso ? afs->iso_off : 0ULL) + afs->entries[fid].off;
    B->bgm_ctx.size = afs->entries[fid].size;
    B->bgm_ctx.fp = afs->fp;

    if (psp_snd_bgm_start_stream(adx_stream_read, &B->bgm_ctx, B->bgm_ctx.size, 1) != 0) {
        return -1;
    }
    B->sd_max_vol = 0x7F;
    B->str_vol = 0x7F;
    B->str_volf = 127.0f;
    B->str_fade = 0.0f;
    psp_snd_bgm_set_vol(sd_vol_db10(0x7F));
    return 0;
}

int __wrap_sdStreamStopN(void) {
    if (!bridge_active()) return 0;
    psp_snd_bgm_pause(0);
    psp_snd_bgm_stop();
    return 0;
}

int __wrap_sdStreamPauseN(int sw) {
    if (!bridge_active()) return 0;
    psp_snd_bgm_pause(sw & 0xFF);
    return 0;
}

int __wrap_sdStrVolumeSetN(int v) {
    if (!bridge_active()) return 0;
    v &= 0xFF;
    if (v > B->sd_max_vol) v = B->sd_max_vol;
    B->str_vol = v;
    B->str_volf = (float)v;
    B->str_fade = 0.0f;
    psp_snd_bgm_set_vol(sd_vol_db10(v));
    return 0;
}

void __wrap_sdStreamFadeOutN(unsigned n) {
    if (!bridge_active()) return;
    if (n == 0) n = 1;
    float f = B->str_volf / (float)n;
    B->str_fade = (f == 0.0f) ? -1.0f : -f;
}

void __wrap_sdStreamFadeInN(unsigned n) {
    if (!bridge_active()) return;
    if (n == 0) n = 1;
    float f = ((float)B->sd_max_vol - B->str_volf) / (float)n;
    B->str_fade = (f == 0.0f) ? 1.0f : f;
}

void __wrap_sdSoundServerN(void) {
    if (!bridge_active()) return;
    B->frame++;
    if ((int8_t)CS_Pause_Work[0] != 0) return;
    sd_stream_fade_ctrl();
    for (int n = 1; n <= 4; n++) sd_fade_ctrl(n);
}

void __wrap_sdPlVoiceLoadN(void) {
    if (!bridge_active()) return;
    voice_free();
    voice_load(3, 0x10002 + (int8_t)player_work[0x1]);
    voice_load(4, 0x10002 + (int8_t)player_work[0x5D1]);
    B->se_disabled = 0;
}

void __wrap_sdStVoiceLoadN(void) {
    if (!bridge_active()) return;
    voice_free();
    pack_free(2);
    voice_load(2, stage_file((int8_t)stage_type));
    B->se_disabled = 0;
}

void __wrap_sdDemoVoiceLoadN(int n) {
    if (!bridge_active()) return;
    voice_free();
    voice_load(3, stage_file(15 + (int8_t)n));
    B->se_disabled = 0;
}

void __wrap_sdSelVoiceLoadN(void) {
    if (!bridge_active()) return;
    voice_free();
    voice_load(3, stage_file(12));
    B->se_disabled = 0;
}

void __wrap_sdContVoiceLoadN(void) {
    if (!bridge_active()) return;
    voice_free();
    voice_load(3, stage_file(13));
    B->se_disabled = 0;
}

void __wrap_sdOpenVoiceLoadN(void) {
    if (!bridge_active()) return;
    voice_free();
    voice_load(3, stage_file(14));
    B->se_disabled = 0;
}

void __wrap_sdRequestN(int code, unsigned id, int pan, int prio) {
    if (!bridge_active()) return;
    int s = sd_slot(code, &id);
    if (s >= 0) tmsnd_request(s, (int)id, pan, prio);
}

void __wrap_sdAllSeOffN(void) {
    if (!bridge_active()) return;
    tmsnd_all_stop();
}

int __wrap_sdAllSoundOffN(void) {
    if (!bridge_active()) return 0;
    psp_snd_bgm_pause(0);
    psp_snd_bgm_stop();
    tmsnd_all_stop();
    return 0;
}

int __wrap_sdPortSoundOffN(int port) {
    if (!bridge_active()) return 0;
    port &= 0xFF;
    tmsnd_port_stop(port);
    if (port == 1) tmsnd_port_stop(5);
    return 0;
}

int __wrap_sdStageVoiceOffN(void) {
    if (!bridge_active()) return 0;
    tmsnd_port_stop(2);
    return 0;
}

int __wrap_sdVolumeSetN(int port, int vol, int n) {
    if (!bridge_active()) return 0;
    port &= 0xFF;
    if (port < PACK_SLOTS) B->port_vol[port] = vol & 0x7F;
    if (n >= 0 && n < 5) {
        B->se_fade[n].cur = 0x7F;
        B->se_fade[n].vol = 127.0f;
        B->se_fade[n].max = 0x7F;
        B->se_fade[n].step = 0.0f;
    }
    return 0;
}

void __wrap_sdVolumeSet2N(int code, unsigned id, int vol) {
    if (!bridge_active()) return;
    int s = sd_slot(code, &id);
    if (s >= 0) tmsnd_se_chg(s, (int)id, 0, (int8_t)(vol & 0xFF), -1, 0);
}

void __wrap_sdPanSetN(int code, unsigned id, int pan, int prio) {
    if (!bridge_active()) return;
    int s = sd_slot(code, &id);
    if (s >= 0) tmsnd_se_chg(s, (int)id, prio, -1, pan, 1);
}

int __wrap_sdSoundModeSetN(int mode) {
    if (!bridge_active()) return 0;
    psp_snd_set_mono(mode != 0 ? 0 : 1);
    return 0;
}
