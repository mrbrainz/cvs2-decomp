/* Replay a GS draw capture (port/include/port_gscap.h) through a HAL GPU backend (P23).
 *
 *   hal_replay <capture> [--backend sdl3|bgfx|gl] [--png out.png] [--scale S] [--repeat N] [--fbp P] [--window]
 *   hal_replay <capture> --stats
 *
 * Only draws whose FRAME base equals --fbp (default: the base most draws target) are replayed; others go to
 * offscreen buffers and are counted in --stats. Prints one "hal_replay:" summary line with timings.
 */
#include "port_hal.h"
#include "port_gscap.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../recomp/stb_image_write.h"

typedef struct Tex { uint32_t id; int w, h; uint32_t *px; uint32_t handle; } Tex;
static Tex *texs; static size_t ntex;
static PortGsCapDraw *draws; static size_t ndraw;
static PortGsCapBase base; static uint32_t *base_px; static uint32_t base_handle;
static PortGsCapBase post; static uint32_t *post_px;

static double now_ms(void) {
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1e3 + ts.tv_nsec / 1e6;
}

static int load(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) { perror(path); return 0; }
    char magic[8];
    if (fread(magic, 1, 8, f) != 8 || memcmp(magic, PORT_GSCAP_MAGIC, 8)) { fprintf(stderr, "%s: not a capture\n", path); fclose(f); return 0; }
    uint32_t tag;
    size_t capd = 0, capt = 0;
    while (fread(&tag, 4, 1, f) == 1) {
        if (tag == PORT_GSCAP_TEX) {
            PortGsCapTex t;
            if (fread(&t, sizeof t, 1, f) != 1) break;
            if (ntex == capt) { capt = capt ? capt * 2 : 64; texs = realloc(texs, capt * sizeof *texs); }
            Tex *o = &texs[ntex++];
            o->id = t.id; o->w = t.w; o->h = t.h; o->handle = 0;
            o->px = malloc((size_t)t.w * t.h * 4);
            if (fread(o->px, 4, (size_t)t.w * t.h, f) != (size_t)t.w * t.h) break;
        } else if (tag == PORT_GSCAP_DRAW) {
            if (ndraw == capd) { capd = capd ? capd * 2 : 1024; draws = realloc(draws, capd * sizeof *draws); }
            if (fread(&draws[ndraw], sizeof *draws, 1, f) != 1) break;
            ndraw++;
        } else if (tag == PORT_GSCAP_BASE) {
            if (fread(&base, sizeof base, 1, f) != 1) break;
            base_px = malloc((size_t)base.w * base.h * 4);
            if (fread(base_px, 4, (size_t)base.w * base.h, f) != (size_t)base.w * base.h) break;
        } else if (tag == PORT_GSCAP_POST) {
            if (fread(&post, sizeof post, 1, f) != 1) break;
            post_px = malloc((size_t)post.w * post.h * 4);
            if (fread(post_px, 4, (size_t)post.w * post.h, f) != (size_t)post.w * post.h) break;
        } else if (tag == PORT_GSCAP_FLIP) {
            PortGsCapFlip fl;
            if (fread(&fl, sizeof fl, 1, f) == 1)
                fprintf(stderr, "capture: flip %llu, %u draws, %u textures\n", (unsigned long long)fl.flip, fl.draws, fl.textures);
            break;
        } else { fprintf(stderr, "bad tag %08x\n", tag); break; }
    }
    fclose(f);
    return 1;
}

static Tex *find_tex(uint32_t id) {
    for (size_t i = 0; i < ntex; i++) if (texs[i].id == id) return &texs[i];
    return NULL;
}

static double zrange(uint32_t zpsm) {
    switch (zpsm & 0xF) { case 0: return 4294967296.0; case 1: return 16777216.0; default: return 65536.0; }
}

/* GS capture draw -> HAL state + vertices. Returns the vertex count written (0: skipped). */
static uint32_t convert(const PortGsCapDraw *d, PortHalState *st, PortHalVertex *v, PortHalPrim *prim) {
    memset(st, 0, sizeof *st);
    st->rules = 1;   /* GS capture: GS rounding rules */
    const Tex *t = (d->flags & 1) ? find_tex(d->tex) : NULL;
    st->texture = t ? t->handle : 0;
    st->tfx = d->tfx; st->tcc = (d->flags >> 5) & 1; st->linear = (d->flags >> 6) & 1;
    port_hal_decode_clamp(d->clamp, st);
    port_hal_decode_alpha(d->alpha, (d->flags & 2) != 0, st);
    port_hal_decode_test(d->test, st);
    st->zwrite = d->zmsk ? 0 : 1;
    if (st->ztst == PORT_HAL_Z_ALWAYS && !(d->test & 0x10000)) st->zwrite = 0;  /* ZTE off: GS writes no Z */
    st->colour_mask = d->fbmsk;
    st->sx0 = (int16_t)d->sx0; st->sx1 = (int16_t)d->sx1; st->sy0 = (int16_t)d->sy0; st->sy1 = (int16_t)d->sy1;
    const double zr = zrange(d->zpsm);
    int n;
    if (d->prim == 6) { *prim = PORT_HAL_SPRITES; n = 2; }
    else if (d->prim >= 3 && d->prim <= 5) { *prim = PORT_HAL_TRIANGLES; n = 3; }
    else return 0;   /* points / lines: not used by the flib 2D/3D paths measured here */
    const bool fst = (d->flags & 4) != 0;
    const bool flat = !(d->flags & 8);
    for (int i = 0; i < n; i++) {
        const PortGsCapVtx *s = &d->v[i];
        PortHalVertex *o = &v[i];
        if (*prim == PORT_HAL_SPRITES) { o->x = (float)(int)(s->x); o->y = (float)(int)(s->y); }
        else { o->x = s->x; o->y = s->y; }
        o->z = (float)(s->z / zr);
        if (fst) {
            float u = s->u, vv = s->v;
            if (*prim == PORT_HAL_SPRITES) { u = (float)(int)u; vv = (float)(int)vv; }   /* GS sprite: u >> 4 */
            o->u = u / (d->tw ? d->tw : 1); o->v = vv / (d->th ? d->th : 1); o->q = 1;
        } else if (*prim == PORT_HAL_SPRITES) {
            o->u = s->s / s->q; o->v = s->t / s->q; o->q = 1;
        } else {
            o->u = s->s; o->v = s->t; o->q = s->q;
        }
        const PortGsCapVtx *c = flat ? &d->v[n - 1] : s;
        o->r = c->r; o->g = c->g; o->b = c->b; o->a = c->a; o->fog = 255; o->pad[0] = o->pad[1] = o->pad[2] = 0;
    }
    st->perspective = (!fst && *prim == PORT_HAL_TRIANGLES) ? 1 : 0;
    /* PRIM FGE: the GS fogs every pixel and F = 255 is not an identity ((255 * C) >> 8). The capture records the
     * vertex F but not FOGCOL, so the fog colour is taken as 0: exact only where F = 255. */
    if (d->flags & 16) { st->fog = 1; for (int i = 0; i < n; i++) v[i].fog = d->v[i].fog; }
    return (uint32_t)n;
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: hal_replay <capture> [--backend sdl3|bgfx|gl] [--png out] [--scale S] [--repeat N] [--fbp P] [--window] [--stats]\n"); return 2; }
    const char *backend = "sdl3", *png = NULL, *refpng = NULL, *diffpng = NULL;
    float scale = 1.0f; int repeat = 1, stats = 0, window = 0; long fbp = -1;
    for (int i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "--backend") && i + 1 < argc) backend = argv[++i];
        else if (!strcmp(argv[i], "--png") && i + 1 < argc) png = argv[++i];
        else if (!strcmp(argv[i], "--scale") && i + 1 < argc) scale = (float)atof(argv[++i]);
        else if (!strcmp(argv[i], "--repeat") && i + 1 < argc) repeat = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--fbp") && i + 1 < argc) fbp = strtol(argv[++i], NULL, 0);
        else if (!strcmp(argv[i], "--stats")) stats = 1;
        else if (!strcmp(argv[i], "--ref-png") && i + 1 < argc) refpng = argv[++i];
        else if (!strcmp(argv[i], "--diff-png") && i + 1 < argc) diffpng = argv[++i];
        else if (!strcmp(argv[i], "--window")) window = 1;
    }
    if (!load(argv[1])) return 1;

    /* most common frame base */
    if (fbp < 0) {
        size_t best = 0;
        for (size_t i = 0; i < ndraw; i++) {
            size_t c = 0;
            for (size_t j = 0; j < ndraw; j++) c += draws[j].fbp == draws[i].fbp;
            if (c > best) { best = c; fbp = draws[i].fbp; }
        }
    }
    if (stats) {
        size_t prim[8] = {0}, tme = 0, abe = 0, other = 0, ztest = 0, atest = 0;
        for (size_t i = 0; i < ndraw; i++) {
            const PortGsCapDraw *d = &draws[i];
            if ((long)d->fbp != fbp) { other++; continue; }
            prim[d->prim & 7]++; tme += d->flags & 1; abe += (d->flags >> 1) & 1;
            ztest += (d->test >> 16) & 1; atest += d->test & 1;
        }
        printf("fbp %ld fbw %u fpsm %u: draws %zu (other targets %zu) sprite %zu tri %zu strip %zu fan %zu line %zu point %zu; tex %zu abe %zu zte %zu ate %zu; textures %zu\n",
               fbp, ndraw ? draws[0].fbw : 0, ndraw ? draws[0].fpsm : 0, ndraw - other, other, prim[6], prim[3], prim[4], prim[5], prim[1] + prim[2], prim[0], tme, abe, ztest, atest, ntex);
        for (size_t i = 0; i < ndraw && other; i++)
            if ((long)draws[i].fbp != fbp) { printf("  first offscreen draw #%zu fbp %u fbw %u psm %u prim %u\n", i, draws[i].fbp, draws[i].fbw, draws[i].fpsm, draws[i].prim); break; }
        return 0;
    }

    const PortHalGpu *gpu = !strcmp(backend, "sdl3") ? port_hal_gpu_sdl3() : !strcmp(backend, "bgfx") ? port_hal_gpu_bgfx() : port_hal_gpu_gl();
    if (!gpu) { fprintf(stderr, "backend %s not built in\n", backend); return 1; }
    PortHalTargetDesc desc = { 640, 448, scale, !window, "CVS2 HAL replay" };
    /* height of the target: GS frame rows the draws cover (field mode targets are 224 high) */
    int maxy = 0;
    for (size_t i = 0; i < ndraw; i++) if ((long)draws[i].fbp == fbp && draws[i].sy1 + 1 > maxy) maxy = draws[i].sy1 + 1;
    if (maxy > 0 && maxy <= 256) desc.height = 224;
    double t0 = now_ms();
    if (!gpu->create(&desc)) return 1;
    double t_create = now_ms() - t0;
    t0 = now_ms();
    for (size_t i = 0; i < ntex; i++) texs[i].handle = gpu->texture_create(texs[i].w, texs[i].h, texs[i].px);
    if (base_px) base_handle = gpu->texture_create(base.w, base.h, base_px);
    double t_tex = now_ms() - t0;

    int ow = 0, oh = 0;
    uint32_t *out = malloc((size_t)(desc.width * scale + 1) * (desc.height * scale + 1) * 4);
    double best = 1e9, total = 0; uint32_t calls = 0, prims = 0;
    for (int r = 0; r < repeat; r++) {
        double a = now_ms();
        gpu->begin_frame(true, 0);
        port_hal_submit_begin(gpu);
        prims = 0;
        if (base_handle) {
            /* target contents before the first draw (image transfers, e.g. a movie): one opaque textured sprite;
             * a real front end would texture_update this from the decoder each frame */
            PortHalState st; memset(&st, 0, sizeof st);
            st.rules = 1; st.texture = base_handle; st.tfx = 1; st.tcc = 1; st.clamp_u = st.clamp_v = 1;
            st.atst = PORT_HAL_ATST_ALWAYS; st.ztst = PORT_HAL_Z_ALWAYS;
            st.sx0 = 0; st.sy0 = 0; st.sx1 = (int16_t)(base.w - 1); st.sy1 = (int16_t)(base.h - 1);
            PortHalVertex v[2]; memset(v, 0, sizeof v);
            v[1].x = base.w; v[1].y = base.h; v[1].u = 1; v[1].v = 1; v[0].q = v[1].q = 1;
            v[1].r = v[1].g = v[1].b = v[1].a = 0x80;
            port_hal_submit(PORT_HAL_SPRITES, &st, v, 2);
        }
        for (size_t i = 0; i < ndraw; i++) {
            if ((long)draws[i].fbp != fbp) continue;
            PortHalState st; PortHalVertex v[3]; PortHalPrim pr;
            uint32_t n = convert(&draws[i], &st, v, &pr);
            if (n) { port_hal_submit(pr, &st, v, n); prims++; }
        }
        calls = port_hal_submit_end();
        gpu->end_frame(out, &ow, &oh);   /* read back every rep: both backends then time a finished GPU frame */
        double ms = now_ms() - a;
        total += ms; if (ms < best) best = ms;
        if (window) { /* keep the window up briefly so it can be looked at */ }
    }
    if (post_px && ow == post.w && oh == post.h) {
        /* RGB against the GS backend's own render of this frame (alpha is not displayed) */
        size_t diff = 0, big = 0; int mx = 0;
        uint32_t *dimg = diffpng ? calloc((size_t)ow * oh, 4) : NULL;
        for (int i = 0; i < ow * oh; i++) {
            int d = 0;
            for (int ch = 0; ch < 24; ch += 8) {
                int e = abs((int)((out[i] >> ch) & 0xFF) - (int)((post_px[i] >> ch) & 0xFF));
                if (e > d) d = e;
            }
            if (d) diff++;
            if (d > 8) big++;
            if (d > mx) mx = d;
            if (dimg) dimg[i] = d ? (0xFF000000u | (uint32_t)(d > 8 ? 0xFF : 0x60) | (d > 8 ? 0 : 0x6000)) : (0xFF000000u | ((post_px[i] >> 2) & 0x3F3F3F));
        }
        printf("hal_replay: vs GS reference %dx%d: %zu px differ (%.3f%%), %zu by >8, max delta %d\n", ow, oh, diff, 100.0 * diff / (ow * oh), big, mx);
        if (dimg) { stbi_write_png(diffpng, ow, oh, 4, dimg, ow * 4); free(dimg); }
    }
    if (refpng && post_px) {
        uint32_t *r = malloc((size_t)post.w * post.h * 4);
        for (int i = 0; i < post.w * post.h; i++) r[i] = post_px[i] | 0xFF000000u;
        stbi_write_png(refpng, post.w, post.h, 4, r, post.w * 4);
        free(r);
    }
    if (png && ow) {
        for (int i = 0; i < ow * oh; i++) out[i] |= 0xFF000000u;   /* opaque PNG, like the probe's */
        stbi_write_png(png, ow, oh, 4, out, ow * 4);
    }
    printf("hal_replay: backend %s driver %s target %dx%d scale %.2f prims %u draw_calls %u textures %zu create %.1f ms tex_upload %.1f ms frame best %.3f ms avg %.3f ms (%d reps)\n",
           gpu->name, gpu->driver(), ow ? ow : (int)(desc.width * scale), oh ? oh : (int)(desc.height * scale), scale, prims, calls, ntex, t_create, t_tex, best, total / repeat, repeat);
    gpu->destroy();
    return 0;
}
