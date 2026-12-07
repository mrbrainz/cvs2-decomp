/* P198: texture packs for the native game (wasm_host_texpack.h, docs/plugins.md "Texture packs"). The game's textures
 * reach the host with their palette indices (wasm_host_hal.c nh_hal_texture_source); blocks whose index hash is in the
 * pack's index.json are replaced by the pack's PNGs. The format and the matching are the removed recomp's (P114, P144,
 * commit d4da66e3); new here: worker threads, the colour check between images that share indices. */
#include "wasm_host_texpack.h"
#include "port_iso.h"
#include "port_json.h"

#include <pthread.h>
#include <unistd.h>

#define PACK_FORMAT 1      /* plugin.json format */
#define PACK_ENGINE 2      /* min_engine, as host_gameplay.c GP_ENGINE */
#define PACK_SCHEMA 1      /* manifest.json and index.json schema */
#define MAX_ENABLED 32
#define MAX_WORKERS 4
#define SIG 4              /* colour signature: SIG x SIG cells */
#define SIG_MAX 40         /* mean difference (0-255) above which an RGBA image is not the texture's colours */

/* ---- PNG ---- */
typedef struct { const uint8_t *p, *end; uint64_t bits; int n, over; } Bits;
static void fill(Bits *b) {
    while (b->n <= 56) {
        if (b->p < b->end) b->bits |= (uint64_t)*b->p++ << b->n;
        else if (++b->over > 8) return;   /* zeros past the end: a valid stream looks at most 8 bytes ahead */
        b->n += 8;
    }
}
static unsigned take(Bits *b, int k) {
    unsigned v;
    if (b->n < k) fill(b);
    v = (unsigned)(b->bits & ((1u << k) - 1));
    b->bits >>= k; b->n -= k;
    return v;
}
#define FAST 10
typedef struct { uint16_t fast[1 << FAST], count[16], sym[288]; } Huff;   /* fast: symbol << 4 | length, 0 = longer code */
static int huff(Huff *h, const uint8_t *len, int n) {
    uint16_t off[16];
    int i, left = 1, code = 0, at = 0;
    memset(h, 0, sizeof *h);
    for (i = 0; i < n; i++) h->count[len[i]]++;
    h->count[0] = 0;
    for (i = 1; i < 16; i++) { left = left * 2 - h->count[i]; if (left < 0) return 0; }
    for (off[1] = 0, i = 1; i < 15; i++) off[i + 1] = (uint16_t)(off[i] + h->count[i]);
    for (i = 0; i < n; i++) if (len[i]) h->sym[off[len[i]]++] = (uint16_t)i;
    for (int l = 1; l <= FAST; l++, code <<= 1)
        for (i = 0; i < h->count[l]; i++, code++, at++) {
            int rev = 0;
            for (int k = 0; k < l; k++) rev |= (code >> k & 1) << (l - 1 - k);
            for (; rev < 1 << FAST; rev += 1 << l) h->fast[rev] = (uint16_t)(h->sym[at] << 4 | l);
        }
    return 1;
}
static int symbol(Bits *b, const Huff *h) {
    int code = 0, first = 0, at = 0, e;
    if (b->n < 15) fill(b);
    if ((e = h->fast[b->bits & ((1 << FAST) - 1)]) != 0) { b->bits >>= e & 15; b->n -= e & 15; return e >> 4; }
    for (int l = 1; l < 16; l++) {
        code |= (int)take(b, 1);
        if (code - first < h->count[l]) return h->sym[at + code - first];
        at += h->count[l]; first = (first + h->count[l]) << 1; code <<= 1;
    }
    return -1;
}
/* zlib stream to exactly n bytes; 1 on success (Adler-32 is not checked: the file's sha256 is) */
static int inflate_all(const uint8_t *in, size_t len, uint8_t *out, size_t n) {
    static const uint16_t lb[29] = { 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258 };
    static const uint8_t le[29] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0 };
    static const uint16_t db[30] = { 1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577 };
    static const uint8_t order[19] = { 16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15 };
    Bits b = { in + 2, in + len, 0, 0, 0 };
    Huff hl, hd;
    size_t o = 0;
    int last, type;
    if (len < 2 || (in[0] & 15) != 8 || (in[0] << 8 | in[1]) % 31 || in[1] & 32) return 0;
    do {
        last = (int)take(&b, 1); type = (int)take(&b, 2);
        if (type == 0) {
            unsigned k;
            take(&b, b.n & 7);
            k = take(&b, 16);
            if ((k ^ take(&b, 16)) != 0xFFFF) return 0;
            while (k && b.n) { if (o == n) return 0; out[o++] = (uint8_t)take(&b, 8); k--; }
            if ((k && b.over) || k > (size_t)(b.end - b.p) || k > n - o) return 0;
            memcpy(out + o, b.p, k);
            b.p += k; o += k;
        } else if (type < 3) {
            uint8_t l[320] = { 0 };
            int nl = 288, nd = 30, i;
            if (type == 1) {
                memset(l, 8, 144); memset(l + 144, 9, 112); memset(l + 256, 7, 24); memset(l + 280, 8, 8); memset(l + 288, 5, 30);
            } else {
                int nc;
                nl = (int)take(&b, 5) + 257; nd = (int)take(&b, 5) + 1; nc = (int)take(&b, 4) + 4;
                if (nl > 286 || nd > 30) return 0;
                for (i = 0; i < nc; i++) l[order[i]] = (uint8_t)take(&b, 3);
                if (!huff(&hl, l, 19)) return 0;
                memset(l, 0, sizeof l);
                for (i = 0; i < nl + nd;) {
                    int s = symbol(&b, &hl), rep, v = 0;
                    if (s < 0 || b.over > 8) return 0;
                    if (s < 16) { l[i++] = (uint8_t)s; continue; }
                    if (s == 16) { if (!i) return 0; v = l[i - 1]; rep = 3 + (int)take(&b, 2); }
                    else rep = s == 17 ? 3 + (int)take(&b, 3) : 11 + (int)take(&b, 7);
                    if (rep > nl + nd - i) return 0;
                    while (rep--) l[i++] = (uint8_t)v;
                }
            }
            if (!huff(&hl, l, nl) || !huff(&hd, l + nl, nd)) return 0;
            for (;;) {
                int s = symbol(&b, &hl), d;
                size_t k, dist;
                if (s < 0 || b.over > 8) return 0;
                if (s < 256) { if (o == n) return 0; out[o++] = (uint8_t)s; continue; }
                if (s == 256) break;
                if (s > 285) return 0;
                k = lb[s - 257] + take(&b, le[s - 257]);
                if ((d = symbol(&b, &hd)) < 0 || d > 29) return 0;
                dist = db[d] + take(&b, d < 4 ? 0 : d / 2 - 1);
                if (dist > o || k > n - o) return 0;
                if (dist >= k) memcpy(out + o, out + o - dist, k);
                else for (size_t i2 = 0; i2 < k; i2++) out[o + i2] = out[o + i2 - dist];
                o += k;
            }
        } else return 0;
    } while (!last);
    return o == n;
}

static uint32_t be32(const uint8_t *p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static int png_size(const uint8_t *d, size_t n, int *w, int *h) {
    if (n < 33 || memcmp(d, "\x89PNG\r\n\x1a\n", 8) || memcmp(d + 12, "IHDR", 4) || be32(d + 8) < 13) return 0;
    *w = (int)be32(d + 16); *h = (int)be32(d + 20);
    return *w > 0 && *h > 0;
}
static int paeth(int a, int b, int c) {
    const int pa = abs(b - c), pb = abs(a - c), pc = abs(a + b - 2 * c);
    return pa <= pb && pa <= pc ? a : pb <= pc ? b : c;
}
/* RGBA8 comes out with GS alpha, (a + 1) / 2 */
const char *texpack_png(const uint8_t *d, size_t n, TexPackPng *img) {
    static const uint8_t chan[7] = { 1, 0, 3, 1, 2, 0, 4 };
    const char *err = NULL;
    uint8_t *z = NULL, *raw = NULL;
    size_t zn = 0, stride, bpp;
    int depth, ct, ch;
    memset(img, 0, sizeof *img);
    if (!png_size(d, n, &img->w, &img->h)) return "not a PNG";
    depth = d[24]; ct = d[25];
    if (img->w > 8192 || img->h > 8192) return "PNG over 8192 pixels";
    if (ct > 6 || !chan[ct]) return "bad colour type";
    if (d[28]) return "interlaced PNG not supported";
    if (ct == 3 ? depth != 1 && depth != 2 && depth != 4 && depth != 8 : depth != 8) return "unsupported bit depth";
    ch = chan[ct];
    stride = ((size_t)img->w * ch * depth + 7) / 8;
    bpp = ct == 3 ? 1 : (size_t)ch;
    z = malloc(n); raw = malloc((stride + 1) * img->h);
    if (ct == 3) img->idx = malloc((size_t)img->w * img->h); else img->rgba = malloc((size_t)img->w * img->h * 4);
    if (!z || !raw || (!img->idx && !img->rgba)) { err = "out of memory"; goto done; }
    for (size_t p = 8; n - p >= 12;) {
        const uint32_t len = be32(d + p);
        if (len > n - p - 12) { err = "truncated chunk"; goto done; }
        if (!memcmp(d + p + 4, "IDAT", 4)) { memcpy(z + zn, d + p + 8, len); zn += len; }
        if (!memcmp(d + p + 4, "IEND", 4)) break;
        p += 12 + (size_t)len;
    }
    if (!inflate_all(z, zn, raw, (stride + 1) * img->h)) { err = "bad image data"; goto done; }
    for (int y = 0; y < img->h; y++) {
        uint8_t *s = raw + y * (stride + 1) + 1;
        const uint8_t *up = y ? s - stride - 1 : NULL;
        const int f = s[-1];
        size_t x;
        switch (f) {
        case 0: break;
        case 1: for (x = bpp; x < stride; x++) s[x] = (uint8_t)(s[x] + s[x - bpp]); break;
        case 2: if (up) for (x = 0; x < stride; x++) s[x] = (uint8_t)(s[x] + up[x]); break;
        case 3: for (x = 0; x < stride; x++) s[x] = (uint8_t)(s[x] + ((x >= bpp ? s[x - bpp] : 0) + (up ? up[x] : 0)) / 2); break;
        case 4: for (x = 0; x < stride; x++)
                    s[x] = (uint8_t)(s[x] + paeth(x >= bpp ? s[x - bpp] : 0, up ? up[x] : 0, up && x >= bpp ? up[x - bpp] : 0));
                break;
        default: err = "bad filter"; goto done;
        }
        if (ct == 3) {
            uint8_t *o = img->idx + (size_t)y * img->w;
            for (int i = 0; i < img->w; i++) o[i] = (uint8_t)(s[(size_t)i * depth / 8] >> (8 - depth - i * depth % 8) & ((1 << depth) - 1));
        } else {
            uint32_t *o = img->rgba + (size_t)y * img->w;
            for (int i = 0; i < img->w; i++, s += ch) {
                const uint32_t a = ch == 4 ? s[3] : ch == 2 ? s[1] : 255, g = ch > 2 ? s[1] : s[0], b = ch > 2 ? s[2] : s[0];
                o[i] = s[0] | g << 8 | b << 16 | (a + 1) / 2 << 24;
            }
        }
    }
done:
    free(z); free(raw);
    if (err) { free(img->idx); free(img->rgba); img->idx = NULL; img->rgba = NULL; }
    return err;
}

/* ---- the pack ---- */
/* IDLE -> QUEUED (frame thread) -> READY or FAILED (worker); READY -> IDLE when the cache drops the pixels */
enum { K_IDLE, K_QUEUED, K_READY, K_FAILED };
typedef struct Key {
    char *name, sha[65];
    int w, h;                        /* the original's size (index.json) */
    int state, has_sig, indexed, opaque;     /* has_sig: read once and good */
    uint8_t sig[SIG * SIG * 4];      /* RGBA images: their colours, signature() */
    TexPackPng img;
    uint64_t used;
    struct Key *next;
} Key;
typedef struct { uint64_t hash; Key *key; int x, y, w, h; } Tile;

static struct {
    char id[64], dir[1024];
    int scale;
    Key *keys; int nkeys;
    Tile *tiles; int ntiles;         /* by hash, then key */
    int (*origin)[2]; int norigin;   /* sizes of whole pictures (tex/...) */
    int block[8], nblock;            /* square sprite cells (ss/...), largest first */
    size_t bytes, max;
    uint64_t clock;
    int sync;
    unsigned long decoded;
} pk;

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t work = PTHREAD_COND_INITIALIZER, done = PTHREAD_COND_INITIALIZER;
static Key *q_head, *q_tail;
static pthread_t threads[MAX_WORKERS];
static int nthreads, stopping;

static size_t img_bytes(const TexPackPng *i) { return (size_t)i->w * i->h * (i->rgba ? 4 : i->idx ? 1 : 0); }

/* each cell of a w x h image: mean colour weighted by alpha, and mean alpha */
static void signature(const uint32_t *px, int w, int h, uint8_t out[SIG * SIG * 4]) {
    for (int c = 0; c < SIG * SIG; c++) {
        const int x0 = c % SIG * w / SIG, x1 = (c % SIG + 1) * w / SIG, y0 = c / SIG * h / SIG, y1 = (c / SIG + 1) * h / SIG;
        uint64_t s[3] = { 0, 0, 0 }, as = 0, n = (uint64_t)(x1 - x0) * (y1 - y0);
        for (int y = y0; y < y1; y++)
            for (int x = x0; x < x1; x++) {
                const uint32_t p = px[(size_t)y * w + x], a = p >> 24;
                s[0] += (p & 255) * a; s[1] += (p >> 8 & 255) * a; s[2] += (p >> 16 & 255) * a; as += a;
            }
        for (int k = 0; k < 3; k++) out[c * 4 + k] = (uint8_t)(as ? s[k] / as : 0);
        out[c * 4 + 3] = (uint8_t)(n ? as / n : 0);
    }
}
/* mean colour difference over the cells that show something in both */
static int sig_diff(const uint8_t *a, const uint8_t *b) {
    int d = 0, n = 0;
    for (int c = 0; c < SIG * SIG * 4; c += 4)
        if (a[c + 3] > 3 && b[c + 3] > 3) { d += abs(a[c] - b[c]) + abs(a[c + 1] - b[c + 1]) + abs(a[c + 2] - b[c + 2]); n += 3; }
    return n ? d / n : 0;
}

static const char *read_key(Key *k) {
    char path[1400], sha[65];
    const char *err = NULL;
    size_t n = 0;
    int w = 0, h = 0;
    uint8_t *d;
    snprintf(path, sizeof path, "%s/%s.png", pk.dir, k->name);
    if (!(d = (uint8_t *)slurp(path, &n))) return "file missing";
    if (!k->has_sig) port_sha256_hex(d, n, sha);   /* once per key: a key read before is known good */
    if (!k->has_sig && strcmp(sha, k->sha)) err = "sha256 differs from the manifest";
    else if (!png_size(d, n, &w, &h)) err = "not a PNG";
    else if (w != k->w * pk.scale || h != k->h * pk.scale) err = "wrong size";
    else err = texpack_png(d, n, &k->img);
    free(d);
    if (!err) k->indexed = k->img.idx != NULL;
    if (!err && !k->has_sig && k->img.rgba) {
        size_t i = 0;
        signature(k->img.rgba, w, h, k->sig);
        while (i < (size_t)w * h && k->img.rgba[i] >> 24 == 0x80) i++;
        k->opaque = i == (size_t)w * h;
    }
    return err;
}
static void *worker(void *arg) {
    (void)arg;
    pthread_mutex_lock(&lock);
    for (;;) {
        static int logged;
        const char *err;
        Key *k;
        while (!q_head && !stopping) pthread_cond_wait(&work, &lock);
        if (stopping) break;
        k = q_head;
        if (!(q_head = k->next)) q_tail = NULL;
        pthread_mutex_unlock(&lock);
        err = read_key(k);
        pthread_mutex_lock(&lock);
        if (err) {
            if (logged++ < 10) fprintf(stderr, "[texpack] %s: %s: original used\n", k->name, err);
        } else { k->has_sig = 1; pk.bytes += img_bytes(&k->img); pk.decoded++; }
        k->state = err ? K_FAILED : K_READY;
        pthread_cond_broadcast(&done);
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}
/* Asks for a key's pixels (lock held); its state. */
static int want(Key *k) {
    k->used = ++pk.clock;
    if (k->state == K_IDLE) {
        k->state = K_QUEUED; k->next = NULL;
        if (q_tail) q_tail->next = k; else q_head = k;
        q_tail = k;
        pthread_cond_signal(&work);
    }
    while (pk.sync && k->state == K_QUEUED) pthread_cond_wait(&done, &lock);
    return k->state;
}
/* Drops the pixels used longest ago while the cache is over its size (lock held). */
static void trim(void) {
    while (pk.bytes > pk.max) {
        Key *old = NULL;
        for (int i = 0; i < pk.nkeys; i++)
            if (pk.keys[i].state == K_READY && (!old || pk.keys[i].used < old->used)) old = &pk.keys[i];
        if (!old) return;
        pk.bytes -= img_bytes(&old->img);
        free(old->img.rgba); free(old->img.idx); old->img.rgba = NULL; old->img.idx = NULL;
        old->state = K_IDLE;
    }
}

uint64_t texpack_hash(const uint8_t *idx, size_t stride, int w, int h) {
    uint64_t v = 0xCBF29CE484222325ull;
    const uint8_t head[4] = { (uint8_t)w, (uint8_t)(w >> 8), (uint8_t)h, (uint8_t)(h >> 8) };
    for (int i = 0; i < 4; i++) v = (v ^ head[i]) * 0x100000001B3ull;
    for (int y = 0; y < h; y++, idx += stride)
        for (int x = 0; x < w; x++) v = (v ^ idx[x]) * 0x100000001B3ull;
    return v;
}

/* ---- loading ---- */
static int safe_key(const char *k) {
    if (!*k || *k == '/' || strlen(k) > 200 || strstr(k, "..")) return 0;
    return k[strspn(k, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-./")] == 0;
}
static int safe_file(const char *s) { return safe_key(s) && *s != '.' && !strchr(s, '/'); }
static int key_cmp(const void *a, const void *b) { return strcmp(((const Key *)a)->name, ((const Key *)b)->name); }
static int tile_cmp(const void *a, const void *b) {
    const Tile *s = a, *t = b;
    if (s->hash != t->hash) return s->hash < t->hash ? -1 : 1;
    if (s->key != t->key) return s->key < t->key ? -1 : 1;
    return s->y != t->y ? s->y - t->y : s->x - t->x;
}
static int str_cmp(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }
static JVal *read_json(const char *dir, const char *file) {
    char path[1400];
    size_t n = 0;
    char *text;
    JVal *v;
    snprintf(path, sizeof path, "%s/%s", dir, file);
    if (!(text = slurp(path, &n))) return NULL;
    v = jparse(text, n);
    free(text);
    return v;
}
static int count(const JVal *v) { int n = 0; for (v = v->child; v; v = v->next) n++; return n; }

static const char *load_manifest(const JVal *man) {
    const JVal *e = jget(man, "entries");
    if (!man) return "its manifest is missing or not valid JSON";
    if (jgeti(man, "schema", 0) < 1) return "its manifest has no schema";
    if (jgeti(man, "schema", 0) > PACK_SCHEMA) return "its manifest is newer than this game: update the game";
    if (!e || e->kind != J_OBJ) return "its manifest has no entries";
    if (!(pk.keys = calloc((size_t)count(e) + 1, sizeof *pk.keys))) return "out of memory";
    for (e = e->child; e; e = e->next) {
        const char *sha = jgets(e, "post_sha256");
        Key *k = &pk.keys[pk.nkeys];
        if (!safe_key(e->key)) return "bad key in its manifest";
        if (strlen(sha) != 64 || strspn(sha, "0123456789abcdef") != 64) return "a manifest entry has no valid post_sha256";
        if (!strcmp(jgets(e, "class"), "char_sprite")) continue;   /* fighters stay the game's own (user, 2026-12-04) */
        if (!(k->name = strdup(e->key))) return "out of memory";
        memcpy(k->sha, sha, 65);
        pk.nkeys++;
    }
    qsort(pk.keys, (size_t)pk.nkeys, sizeof *pk.keys, key_cmp);
    return NULL;
}
static const char *load_index(const JVal *ix) {
    const JVal *en = jget(ix, "entries"), *e, *t;
    int n = 0;
    if (!ix) return "its index is missing or not valid JSON (tools/hd_pack_index.py writes it)";
    if (jgeti(ix, "schema", 0) != PACK_SCHEMA || strcmp(jgets(ix, "hash"), "fnv1a64") || !en || en->kind != J_OBJ)
        return "its index has an unknown schema or hash";
    for (e = en->child; e; e = e->next) if ((t = jget(e, "tiles")) != NULL) n += count(t);
    pk.tiles = calloc((size_t)n + 1, sizeof *pk.tiles);
    pk.origin = calloc((size_t)n + 1, sizeof *pk.origin);
    if (!pk.tiles || !pk.origin) return "out of memory";
    for (e = en->child; e; e = e->next) {
        Key want_ = { .name = e->key }, *k = bsearch(&want_, pk.keys, (size_t)pk.nkeys, sizeof *pk.keys, key_cmp);
        if (!k || !(t = jget(e, "tiles")) || t->kind != J_ARR) continue;
        k->w = jgeti(e, "w", 0); k->h = jgeti(e, "h", 0);
        if (k->w < 1 || k->h < 1 || k->w > 1024 || k->h > 1024) continue;
        for (t = t->child; t; t = t->next) {
            Tile *o = &pk.tiles[pk.ntiles];
            const JVal *v = t->child;
            int f[4], i;
            for (i = 0; i < 4 && v && v->kind == J_NUM; i++, v = v->next) f[i] = (int)v->num;
            if (i < 4 || !v || v->kind != J_STR || f[0] < 0 || f[1] < 0 || f[2] < 1 || f[3] < 1 || f[0] > k->w - f[2] || f[1] > k->h - f[3]) continue;
            *o = (Tile){ strtoull(v->str, NULL, 16), k, f[0], f[1], f[2], f[3] };
            if (!strncmp(k->name, "ss/", 3)) {
                if (f[2] != f[3]) continue;
                for (i = 0; i < pk.nblock && pk.block[i] > f[2]; i++) {}
                if (i == pk.nblock || pk.block[i] != f[2]) {
                    if (pk.nblock == 8) continue;
                    memmove(&pk.block[i + 1], &pk.block[i], (size_t)(pk.nblock++ - i) * sizeof pk.block[0]);
                    pk.block[i] = f[2];
                }
            } else {
                if (f[0] || f[1]) continue;
                for (i = 0; i < pk.norigin && (pk.origin[i][0] != f[2] || pk.origin[i][1] != f[3]); i++) {}
                if (i == pk.norigin) { pk.origin[i][0] = f[2]; pk.origin[i][1] = f[3]; pk.norigin++; }
            }
            pk.ntiles++;
        }
    }
    qsort(pk.tiles, (size_t)pk.ntiles, sizeof *pk.tiles, tile_cmp);
    return NULL;
}
/* The checks every plugin kind shares are host_gameplay.c apply_manifest's. */
static const char *load_pack(const JVal *m, const char *folder, const char *dir) {
    const JVal *t = jget(m, "texture_pack");
    const char *err, *file;
    JVal *j;
    if (jgeti(m, "format", 0) < 1) return "missing format";
    if (jgeti(m, "format", 0) > PACK_FORMAT) return "format is newer than this game: update the game";
    if (strcmp(jgets(m, "game"), "SLUS-20246")) return "not a plugin for SLUS-20246";
    if (strcmp(jgets(m, "id"), folder)) return "id does not match its folder";
    if (!*jgets(m, "name") || !*jgets(m, "version")) return "missing name or version";
    if (jgeti(m, "min_engine", 0) > PACK_ENGINE) return "needs a newer engine: update the game";
    if (!t || t->kind != J_OBJ) return "texture pack without a texture_pack object";
    pk.scale = jgeti(t, "scale", 0);
    if (pk.scale < 2 || pk.scale > 8) return "texture_pack.scale must be a whole number 2-8";
    snprintf(pk.dir, sizeof pk.dir, "%s", dir);
    file = *jgets(t, "manifest") ? jgets(t, "manifest") : "manifest.json";
    if (!safe_file(file)) return "texture_pack.manifest must be a file name in the pack";
    j = read_json(dir, file);
    err = load_manifest(j);
    jfree(j);
    if (err) return err;
    file = *jgets(t, "index") ? jgets(t, "index") : "index.json";
    if (!safe_file(file)) return "texture_pack.index must be a file name in the pack";
    j = read_json(dir, file);
    err = load_index(j);
    jfree(j);
    if (err) return err;
    snprintf(pk.id, sizeof pk.id, "%s", folder);
    return NULL;
}

int texpack_scale(void) { return pk.id[0] ? pk.scale : 0; }

void texpack_unload(void) {
    pthread_mutex_lock(&lock);
    stopping = 1;
    pthread_cond_broadcast(&work);
    pthread_mutex_unlock(&lock);
    while (nthreads) pthread_join(threads[--nthreads], NULL);
    stopping = 0;
    q_head = q_tail = NULL;
    for (int i = 0; i < pk.nkeys; i++) { free(pk.keys[i].name); free(pk.keys[i].img.rgba); free(pk.keys[i].img.idx); }
    free(pk.keys); free(pk.tiles); free(pk.origin);
    memset(&pk, 0, sizeof pk);
}

int texpack_load(const char *save_dir, const char *plugin_root) {
    char root[1024], dir[1200];
    const char *ids[MAX_ENABLED], *e;
    const JVal *en;
    JVal *list, *m;
    int n = 0;
    texpack_unload();
    if (plugin_root && *plugin_root) snprintf(root, sizeof root, "%s", plugin_root);
    else snprintf(root, sizeof root, "%s/plugins", save_dir);
    list = read_json(save_dir, "plugins.json");   /* a broken one is logged by host_gameplay.c */
    if (list && jgeti(list, "format", 1) <= PACK_FORMAT && (en = jget(list, "enabled")) != NULL && en->kind == J_ARR)
        for (en = en->child; en && n < MAX_ENABLED; en = en->next)
            if (en->kind == J_STR && strlen(en->str) < sizeof pk.id && safe_file(en->str)) ids[n++] = en->str;
    qsort(ids, (size_t)n, sizeof *ids, str_cmp);
    for (int i = 0; i < n; i++) {
        snprintf(dir, sizeof dir, "%s/%s", root, ids[i]);
        m = read_json(dir, "plugin.json");
        if (m && !strcmp(jgets(m, "kind"), "texture-pack")) {
            const char *err;
            if (pk.id[0]) fprintf(stderr, "plugins: %s not used: texture pack %s is already active\n", ids[i], pk.id);
            else if ((err = load_pack(m, ids[i], dir)) != NULL) {
                fprintf(stderr, "plugins: %s refused: %s\n", ids[i], err);
                texpack_unload();
            } else fprintf(stderr, "plugins: %s %s (texture pack): %d images at %dx, %d tiles\n", ids[i], jgets(m, "version"), pk.nkeys, pk.scale, pk.ntiles);
        }
        jfree(m);
    }
    jfree(list);
    if (!pk.id[0]) return 0;
    e = getenv("CVS2_TEXPACK_CACHE_MB");
    pk.max = (size_t)(e && atoi(e) >= 16 ? atoi(e) : 512) << 20;
    e = getenv("CVS2_TEXPACK_SYNC");   /* tests: images are there on the first frame that draws them */
    pk.sync = e && *e == '1';
    {
        const long cpus = sysconf(_SC_NPROCESSORS_ONLN);
        const int want_n = cpus >= 8 ? MAX_WORKERS : cpus >= 4 ? 2 : 1;
        while (nthreads < want_n && !pthread_create(&threads[nthreads], NULL, worker, NULL)) nthreads++;
    }
    if (!nthreads) { fprintf(stderr, "plugins: %s refused: no worker thread\n", pk.id); texpack_unload(); return 0; }
    return pk.scale;
}

/* ---- matching and drawing ---- */
typedef struct { const Tile *t; int n, dx, dy; } Hit;   /* n candidates from t: the same indices under several keys */
struct TexPackTex {
    int w, h, nhits;
    uint32_t pal[256];
    uint8_t *idx;
    Hit hits[];
};

static const Tile *find(uint64_t hash, int w, int h, int *n) {
    int lo = 0, hi = pk.ntiles, e;
    while (lo < hi) { const int mid = (lo + hi) / 2; if (pk.tiles[mid].hash < hash) lo = mid + 1; else hi = mid; }
    if (lo == pk.ntiles || pk.tiles[lo].hash != hash || pk.tiles[lo].w != w || pk.tiles[lo].h != h) return NULL;
    for (e = lo; e < pk.ntiles && pk.tiles[e].hash == hash; e++) {}
    *n = e - lo;
    return &pk.tiles[lo];
}
/* GS CLUT entry i as RGBA8 (host_draw.c texel and unpack: T8 indices swap bits 3 and 4) */
static uint32_t clut_rgba(const uint8_t *c, int cpsm, int t8, unsigned i) {
    unsigned v;
    if (t8) i = (i & 0xE7u) | (i & 8u) << 1 | (i & 16u) >> 1;
    if (cpsm == 0) return c[i * 4] | (uint32_t)c[i * 4 + 1] << 8 | (uint32_t)c[i * 4 + 2] << 16 | (uint32_t)c[i * 4 + 3] << 24;
    if (cpsm == 1) return c[i * 3] | (uint32_t)c[i * 3 + 1] << 8 | (uint32_t)c[i * 3 + 2] << 16 | 0x80000000u;
    v = c[i * 2] | (unsigned)c[i * 2 + 1] << 8;
    return (v & 0x1F) << 3 | (v >> 5 & 0x1F) << 11 | (v >> 10 & 0x1F) << 19 | (v & 0x8000 ? 0x80000000u : 0);
}

TexPackTex *texpack_match(const uint8_t *pix, int stride, int psm, int rx, int ry, int rw, int rh, const uint8_t *clut, int cpsm) {
    const int t8 = psm == 0x13;
    TexPackTex *t;
    Hit *hits;
    uint8_t *idx, *seen = NULL;
    int nh = 0, n, smallest = pk.nblock ? pk.block[pk.nblock - 1] : 0;
    if (!pk.id[0] || !clut || (!t8 && psm != 0x14) || rw < 1 || rh < 1 || (size_t)rw * rh * pk.scale * pk.scale > 4096u * 4096u) return NULL;
    idx = malloc((size_t)rw * rh);
    hits = malloc(sizeof *hits * (1 + (smallest && !t8 ? (size_t)(rw / smallest) * (rh / smallest) : 0)));
    if (!idx || !hits) { free(idx); free(hits); return NULL; }
    for (int y = 0; y < rh; y++)
        for (int x = 0; x < rw; x++) {
            const size_t at = (size_t)y * stride + rx + x;
            idx[(size_t)y * rw + x] = t8 ? pix[at] : (uint8_t)(pix[at >> 1] >> (at & 1) * 4 & 15);
        }
    if (!rx && !ry)
        for (int i = 0; i < pk.norigin && !nh; i++) {
            const int w = pk.origin[i][0], h = pk.origin[i][1];
            const Tile *c = w <= rw && h <= rh && 2 * w > rw && 2 * h > rh ? find(texpack_hash(idx, (size_t)rw, w, h), w, h, &n) : NULL;
            if (c) hits[nh++] = (Hit){ c, n, 0, 0 };
        }
    if (!nh && !t8 && pk.nblock && (seen = calloc((size_t)rw, (size_t)rh)) != NULL)
        for (int b = 0; b < pk.nblock; b++) {   /* cells sit at multiples of their size in the page */
            const int s = pk.block[b];
            for (int y = (s - ry % s) % s; y + s <= rh; y += s)
                for (int x = (s - rx % s) % s; x + s <= rw; x += s) {
                    const uint8_t *at = idx + (size_t)y * rw + x;
                    const Tile *c = seen[at - idx] ? NULL : find(texpack_hash(at, (size_t)rw, s, s), s, s, &n);
                    if (!c) continue;
                    hits[nh++] = (Hit){ c, n, x, y };
                    for (int k = 0; k < s; k++) memset(seen + (size_t)(y + k) * rw + x, 1, (size_t)s);
                }
        }
    free(seen);
    t = nh ? malloc(sizeof *t + sizeof *hits * (size_t)nh) : NULL;
    if (t) {
        t->w = rw; t->h = rh; t->nhits = nh; t->idx = idx;
        for (unsigned i = 0; i < 256; i++) t->pal[i] = t8 || i < 16 ? clut_rgba(clut, cpsm, t8, i) : 0;
        memcpy(t->hits, hits, sizeof *hits * (size_t)nh);
    } else free(idx);
    free(hits);
    return t;
}
void texpack_drop(void *tex) { TexPackTex *t = tex; if (t) { free(t->idx); free(t); } }

/* Scale2x on indices, edges repeating: the same texels as host_gpu_sdl3.c scale2x gives on colours, but for palette
   entries of one colour */
static uint8_t *scale2x(const uint8_t *in, int w, int h) {
    uint8_t *out = malloc((size_t)w * h * 4);
    if (!out) return NULL;
    for (int y = 0; y < h; y++) {
        const uint8_t *r = in + (size_t)y * w, *up = y ? r - w : r, *dn = y + 1 < h ? r + w : r;
        uint8_t *o0 = out + (size_t)y * w * 4, *o1 = o0 + w * 2;
        for (int x = 0; x < w; x++) {
            const uint8_t p = r[x], a = up[x], d = dn[x], c = r[x ? x - 1 : x], b = r[x + 1 < w ? x + 1 : x];
            const int on = a != d && c != b;
            o0[2 * x] = on && c == a ? a : p; o0[2 * x + 1] = on && a == b ? b : p;
            o1[2 * x] = on && c == d ? c : p; o1[2 * x + 1] = on && b == d ? d : p;
        }
    }
    return out;
}

/* The candidate to draw (lock held): an indexed image takes the live palette, so the first will do; among RGBA images
   of whole pictures, the one nearest the texture's colours now. NULL: none fits. *wait: images still to come. */
static const Tile *choose(const TexPackTex *t, const Hit *h, int *wait_) {
    const Tile *best = NULL;
    uint8_t sig[SIG * SIG * 4];
    int have = 0, best_d = SIG_MAX + 1, nearest = 256;
    const Tile *near_t = NULL;
    for (int i = 0; i < h->n; i++) {
        Key *k = h->t[i].key;
        if (!k->has_sig && k->state != K_FAILED && want(k) == K_QUEUED) *wait_ = 1;
    }
    if (*wait_) return NULL;
    for (int i = 0; i < h->n; i++) {
        const Tile *c = &h->t[i];
        Key *k = c->key;
        int d = 0;
        if (k->state == K_FAILED) continue;
        if (k->indexed) { if (best_d > 0) { best = c; best_d = 0; } continue; }
        if (c->w == k->w && c->h == k->h) {
            if (!have) {
                uint32_t *px = malloc((size_t)c->w * c->h * 4);
                if (!px) return NULL;
                for (int y = 0; y < c->h; y++)
                    for (int x = 0; x < c->w; x++) px[(size_t)y * c->w + x] = t->pal[t->idx[(size_t)(h->dy + y) * t->w + h->dx + x]];
                signature(px, c->w, c->h, sig);
                free(px);
                have = 1;
            }
            d = sig_diff(sig, k->sig);
        }
        if (d < nearest) { nearest = d; near_t = c; }
        if (d < best_d) { best_d = d; best = c; }
    }
    if (getenv("CVS2_TEXPACK_DEBUG") && near_t)
        fprintf(stderr, "[texpack] %s: 1 of %d, colour difference %d%s\n", near_t->key->name, h->n, nearest, best ? "" : " (original used)");
    return best;
}

/* Alpha of an RGBA image drawn at h (o: its texels in the output). The exports wrote the disc's CLUT alpha as
   min(255, 2a), but the game halves that alpha when it loads a palette (host_tex.c), so values above half are lost and
   the rest are twice too high. The live texture has the right ones: each texel's n x n block is scaled by the largest
   live alpha of the 3 x 3 texels around it over the image's largest there. */
static void fix_alpha(const TexPackTex *t, const Hit *h, const Tile *c, uint32_t *o, int W) {
    const int n = pk.scale, w = c->w, hh = c->h;
    uint8_t *m = malloc((size_t)w * hh * 2), *g = m + (size_t)w * hh;   /* per texel: live alpha, the image's largest */
    int same = c->key->opaque;
    if (!m) return;
    for (int y = 0; y < hh; y++)
        for (int x = 0; x < w; x++) {
            const uint32_t a = t->pal[t->idx[(size_t)(h->dy + y) * t->w + h->dx + x]] >> 24;
            m[(size_t)y * w + x] = (uint8_t)a;
            same &= a == 0x80;
        }
    for (int y = 0; y < hh && !same; y++)
        for (int x = 0; x < w; x++) {
            uint32_t v = 0;
            for (int j = 0; j < n; j++)
                for (int i = 0; i < n; i++) { const uint32_t a = o[(size_t)(y * n + j) * W + x * n + i] >> 24; if (a > v) v = a; }
            g[(size_t)y * w + x] = (uint8_t)v;
        }
    for (int y = 0; y < hh && !same; y++)
        for (int x = 0; x < w; x++) {
            uint32_t live = 0, img = 0;
            for (int j = y ? y - 1 : 0; j <= y + 1 && j < hh; j++)
                for (int i = x ? x - 1 : 0; i <= x + 1 && i < w; i++) {
                    if (m[(size_t)j * w + i] > live) live = m[(size_t)j * w + i];
                    if (g[(size_t)j * w + i] > img) img = g[(size_t)j * w + i];
                }
            if (live == img) continue;
            for (int j = 0; j < n; j++)
                for (int i = 0; i < n; i++) {
                    uint32_t *p = &o[(size_t)(y * n + j) * W + x * n + i];
                    *p = (*p & 0xFFFFFF) | (img ? ((*p >> 24) * live + img / 2) / img : 0) << 24;
                }
        }
    free(m);
}

int texpack_make(void *tex, int passes, uint32_t **out) {
    TexPackTex *t = tex;
    const int n = pk.scale, W = t->w * n;
    const Tile **use = calloc((size_t)t->nhits, sizeof *use);
    uint32_t *px = NULL;
    int wait_ = 0, ok = 0, whole = 0;
    if (!use) return -1;
    pthread_mutex_lock(&lock);
    for (int i = 0; i < t->nhits; i++) use[i] = choose(t, &t->hits[i], &wait_);
    if (!wait_)
        for (int i = 0; i < t->nhits; i++) {
            if (!use[i]) continue;
            switch (want(use[i]->key)) { case K_QUEUED: wait_ = 1; break; case K_FAILED: use[i] = NULL; break; default: ok = 1; whole |= use[i]->w == t->w && use[i]->h == t->h; }
        }
    pthread_mutex_unlock(&lock);   /* READY pixels are dropped only by trim(), on this thread */
    if (wait_ || !ok || !(px = malloc((size_t)W * t->h * n * 4))) { free(use); return wait_ ? 0 : -1; }
    if (!whole) {
        const uint8_t *src = t->idx;
        int k = 1;
        while (passes-- > 0 && n % (k * 2) == 0) {
            uint8_t *b = scale2x(src, t->w * k, t->h * k);
            if (!b) break;
            if (src != t->idx) free((void *)src);
            src = b; k *= 2;
        }
        for (int y = 0, f = n / k; y < t->h * n; y++) {
            uint32_t *o = px + (size_t)y * W;
            if (y % f) { memcpy(o, o - W, (size_t)W * 4); continue; }
            for (int x = 0; x < t->w * k; x++) for (int j = 0; j < f; j++) *o++ = t->pal[src[(size_t)(y / f) * t->w * k + x]];
        }
        if (src != t->idx) free((void *)src);
    }
    for (int i = 0; i < t->nhits; i++) {
        const Tile *c = use[i];
        const TexPackPng *g = c ? &c->key->img : NULL;
        for (int y = 0; c && y < c->h * n; y++) {
            uint32_t *o = px + (size_t)(t->hits[i].dy * n + y) * W + t->hits[i].dx * n;
            const size_t at = (size_t)(c->y * n + y) * g->w + c->x * n;
            if (g->rgba) memcpy(o, g->rgba + at, (size_t)c->w * n * 4);
            else for (int x = 0; x < c->w * n; x++) o[x] = t->pal[g->idx[at + x]];
        }
        if (c && g->rgba) fix_alpha(t, &t->hits[i], c, px + (size_t)(t->hits[i].dy * n) * W + t->hits[i].dx * n, W);
    }
    free(use);
    pthread_mutex_lock(&lock);
    trim();
    pthread_mutex_unlock(&lock);
    *out = px;
    return 1;
}
