/* PSP clay (model) handle manager (clang o32, P14).
 *
 * Replaces port/shims/host_clay.c on PSP: keeps FLClay* pointers (4 KB .bss
 * instead of 2.8 MB static array) and allocates each FLClay on demand while
 * preserving the exact P175 MLCLAY system-memory handle copy and shader/material
 * metadata so handle-byte HWMs match desktop and P20 GU draw can consume it.
 */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_gfx.h"
#include "psp_gu_2d.h"
#include "psp_gu_mesh.h"
#include "psp_gpu_bridge.h"

extern int port_psp_fast_boot;

extern unsigned char flMATERIAL[32][0x4C];
int flPS2GetSystemMemoryHandle(int size, int type);
void *flPS2GetSystemBuffAdrs(int h);
int flPS2ReleaseSystemMemory(int h);
extern float flPS2VIEWPROJ[4][4];
extern unsigned char flPs2State[];

/* GE projection that puts a model where the reference path (host_clay.c
 * vu1_screen, psp_gu_2d's 640x448 map, the bridge's z / zscale * 65535) puts
 * its vertices. flPS2VIEWPROJ gives GS window x, y (2048-centred, y halved in
 * field mode) and z 0..zscale, larger = nearer; each GE clip column is the
 * inverse of the GE viewport (240, 136, depth 0..65535) on top of that. */
static void clay_projection(void) {
    static float last[16];   /* the camera rarely changes between models */
    static int valid, mode;
    float p[16];
    PspGu2dMapping m;
    int field, offx, offy, r;
    float zs, ky, kx, cx, cy;
    if (valid && mode == psp_gu_2d_get_screen_mode()) {
        const uint32_t *a = (const uint32_t *)last, *b = (const uint32_t *)flPS2VIEWPROJ;
        for (r = 0; r < 16 && a[r] == b[r]; r++) {}
        if (r == 16) return;
    }
    memcpy(&field, flPs2State, 4);
    memcpy(&offx, flPs2State + 0x38C, 4);
    memcpy(&offy, flPs2State + 0x390, 4);
    memcpy(&zs, flPs2State + 0x30, 4);
    if (!(zs > 0)) zs = 1.0f;
    field = field == 0 ? 2 : 1;
    psp_gu_2d_get_mapping(&m);
    kx = m.sx / 240.0f;
    ky = m.sy * (float)field / 136.0f;
    cx = ((float)m.x_off - (float)(0x800 - (flWidth >> 1) + offx) * m.sx - 240.0f) / 240.0f;
    cy = ((float)m.y_off - (float)((0x800 - (flHeight >> 1)) * field + offy) * m.sy - 136.0f) / 136.0f;
    for (r = 0; r < 4; r++) {
        const float *s = flPS2VIEWPROJ[r];
        p[r * 4 + 0] = s[0] * kx + s[3] * cx;
        p[r * 4 + 1] = -(s[1] * ky + s[3] * cy);
        p[r * 4 + 2] = s[2] * 2.0f / zs - s[3];   /* psp_gu_mesh.c applies the depth map */
        p[r * 4 + 3] = s[3];
    }
    memcpy(last, flPS2VIEWPROJ, sizeof last);
    psp_gu_mesh_set_projection(p);
    mode = psp_gu_2d_get_screen_mode();
    valid = 1;
}

static FLClay *clay[FL_CLAY_MAX];
static int clay_live, clay_peak;
static unsigned clay_bytes_live, clay_bytes_peak;

void psp_clay_hwm(int *live, int *peak, unsigned *bytes_live, unsigned *bytes_peak) {
    if (live) *live = clay_live;
    if (peak) *peak = clay_peak;
    if (bytes_live) *bytes_live = clay_bytes_live;
    if (bytes_peak) *bytes_peak = clay_bytes_peak;
}

FLClay *port_clay(unsigned h) {
    return (h && h <= FL_CLAY_MAX && clay[h - 1] && clay[h - 1]->type) ? clay[h - 1] : 0;
}

static const uint16_t *clay_strip_end(const FLClay *c, const uint16_t *p) {
    size_t left, words, used;
    if (!c->ml.prims || c->ml.pbytes < 0) return NULL;
    used = (size_t)(p - (const uint16_t *)c->ml.prims);
    left = (size_t)c->ml.pbytes / 2;
    if (used >= left) return NULL;
    left -= used;
    words = 1 + ((c->ml.type & 0x400000) ? 1 : 0) + ((c->ml.type & 0x100000) ? 2 : 0);
    if (c->ml.type & 0x1000) words += p[0] & 0x3FFF;
    if (words > left) return NULL;
    return p + words;
}

static void clay_size(FLClay *c) {
    const uint16_t *p = c->ml.prims;
    char used[32];
    int i, mat = 0, last = -1;
    memset(used, 0, sizeof used);
    c->ntri = c->nidx = c->nmatchg = 0;
    for (i = 0; i < c->ml.nprim; i++) {
        int n;
        if (!clay_strip_end(c, p)) { fprintf(stderr, "clay: truncated primitive %d\n", i); break; }
        n = p[0] & 0x3FFF;
        c->nidx += n;
        c->ntri += n - 2;
        p++;
        if (c->ml.type & 0x400000) mat = *p++;
        if (c->ml.type & 0x100000) p += 2;
        if (c->ml.type & 0x1000) p += n;
        if (mat != last) {
            last = mat;
            c->nmatchg++;
            if (mat < 32) used[mat] = 1;
            else fprintf(stderr, "clay: unsupported material %d (maximum 31)\n", mat);
        }
    }
    c->nmat = 0;
    for (i = 0; i < 32; i++)
        if (used[i]) c->mat[c->nmat++] = (unsigned char)i;
}

static void clay_texlist(FLClay *c) {
    int i, j;
    c->ntex = 0;
    for (i = 0; i < c->nmat; i++) {
        unsigned h, ti, pi;
        memcpy(&h, c->mats[i] + 0x44, 4);
        c->mtex[i] = h;
        if (!h) continue;
        for (j = 0; j < c->ntex && c->tex[j] != h; j++) {}
        if (j < c->ntex) continue;
        ti = h & 0xFFFF;
        pi = h >> 16;
        if (ti && ti <= FL_TEXTURE_MAX && flTexture[ti - 1].flags == 3 &&
            (!pi || (pi <= FL_TEXTURE_MAX && flPalette[pi - 1].flags == 3)))
            continue;
        c->tex[c->ntex++] = h;
    }
}

static __attribute__((noinline)) void clay_materials(FLClay *c, int force) {
    int i, changed = force;
    for (i = 0; i < c->nmat; i++) {
        if (force || memcmp(c->mats[i], flMATERIAL[c->mat[i]], 0x4C) != 0) {
            memcpy(c->mats[i], flMATERIAL[c->mat[i]], 0x4C);
            changed = 1;
        }
    }
    if (changed) clay_texlist(c);
}

typedef struct { unsigned key; short id25, id35, id235; } ShaderKey;
static const ShaderKey shader_keys[] = {
    {0x2C140, -1, 47, -1}, {0x2C040, -1, 46, -1}, {0x28040, -1, 45, -1}, {0x2C000, -1, 44, -1},
    {0x0C000, -1, 42, -1}, {0x2C002, -1, 41, -1}, {0x0C002, -1, 40, -1}, {0x2C100, -1, 39, -1},
    {0x0C100, -1, 38, -1}, {0x2C102, -1, 37, -1}, {0x0C102, -1, 36, -1}, {0x24000, -1, 35, -1},
    {0x04000, -1, 34, -1}, {0x24002, -1, 33, -1}, {0x04002, -1, 32, -1}, {0x24100, -1, 31, -1},
    {0x04100, -1, 30, -1}, {0x24102, -1, 29, -1}, {0x04102, -1, 28, -1}, {0x28002, -1, 27, -1},
    {0x28000, -1, 26, -1}, {0x28100, -1, 25, -1}, {0x08002, -1, 24, -1}, {0x08000, -1, 23, -1},
    {0x08100, -1, 22, -1}, {0x28102, -1, 21, -1}, {0x08102, -1, 20, -1}, {0x00142, -1, 19, -1},
    {0x20002, 18, 17, -1}, {0x20000, 16, 15, -1}, {0x00002, 14, 13, -1}, {0x00000, 12, 11, -1},
    {0x20100, 10, 9, -1},  {0x00100, 8, 7, -1},   {0x00106, -1, 5, 6},   {0x20102, 4, 3, -1},
    {0x00102, 2, 0, 1},
};

static int clay_shader(unsigned state, unsigned type, unsigned kind) {
    unsigned tk = type | kind, top = state & 0xFF000000u, key = state & 0xFFFFFF;
    int i, k25 = tk == 0x21025 || tk == 0x421025, k35 = tk == 0x21035 || tk == 0x421035,
        k235 = tk == 0x121235 || tk == 0x521235;
    if (top == 0x1000000) return k25 ? 48 : -1;
    if (top == 0x6000000) return k235 ? 49 : -1;
    if (top) return -1;
    for (i = 0; i < (int)(sizeof shader_keys / sizeof shader_keys[0]); i++)
        if (shader_keys[i].key == key)
            return k25 ? shader_keys[i].id25 : k35 ? shader_keys[i].id35 : k235 ? shader_keys[i].id235 : -1;
    return -1;
}

unsigned flCreateClayHandle(const FLMLClay *ml, unsigned flags) {
    FLClay *c;
    int i;
    if (!ml || !ml->prims || !ml->verts || ml->pbytes < 0 || ml->vbytes < 0 ||
        (uint64_t)ml->pbytes + (uint64_t)ml->vbytes + 0x4E > INT_MAX)
        return 0;
    for (i = 0; i < FL_CLAY_MAX && clay[i]; i++) {}
    if (i == FL_CLAY_MAX) return 0;

    c = calloc(1, sizeof *c);
    if (!c) return 0;
    clay[i] = c;
    clay_live++;
    clay_bytes_live += (unsigned)sizeof *c;
    if (clay_live > clay_peak) clay_peak = clay_live;
    if (clay_bytes_live > clay_bytes_peak) clay_bytes_peak = clay_bytes_live;

    c->flags = flags;
    c->type = ml->type;
    c->kind = ml->kind;
    c->state = flSystemRenderState;
    c->ml = *ml;
    {
        int pb = (ml->pbytes + 15) & ~15, vb = (ml->vbytes + 15) & ~15;
        unsigned char *p;
        c->size = 0x30 + pb + vb;
        c->mem = flPS2GetSystemMemoryHandle(c->size, 3);
        p = flPS2GetSystemBuffAdrs(c->mem);
        if (!p) { flReleaseClayHandle((unsigned)(i + 1)); return 0; }
        memcpy(p + 0x30, ml->prims, (size_t)ml->pbytes);
        memcpy(p + 0x30 + pb, ml->verts, (size_t)ml->vbytes);
        c->ml.prims = p + 0x30;
        c->ml.verts = p + 0x30 + pb;
    }
    if (!c->ml.prims || !c->ml.verts) { flReleaseClayHandle((unsigned)(i + 1)); return 0; }
    c->shader = clay_shader(c->state, c->type, c->kind);
    if (c->shader < 0) { flReleaseClayHandle((unsigned)(i + 1)); return 0; }
    clay_size(c);
    clay_materials(c, 1);
    return (unsigned)i + 1;
}

int flReleaseClayHandle(unsigned h) {
    FLClay *c = port_clay(h);
    if (!c) return 0;
    psp_gu_mesh_release(c);
    if (c->mem) flPS2ReleaseSystemMemory(c->mem);
    free(c);
    clay[h - 1] = 0;
    clay_live--;
    clay_bytes_live -= (unsigned)sizeof *c;
    return 1;
}

int flCompactClay(void) { return 1; }

/* out of the per-model path (16 KB I-cache) */
static __attribute__((noinline)) int clay_restate(FLClay *c) {
    c->state = flSystemRenderState;
    c->shader = clay_shader(c->state, c->type, c->kind);
    if (c->shader < 0) return 0;
    clay_size(c);
    clay_materials(c, 1);
    return 1;
}

int flExecuteClay(unsigned h) {
    FLClay *c = port_clay(h);
    if (!c) return 0;
    if (!(c->flags & 4) && c->state != flSystemRenderState) {
        if (!clay_restate(c)) return 0;
    } else if (!(c->flags & 2)) {
        clay_materials(c, 0);
    }
    if (!port_psp_fast_boot) {
        static uint32_t last_gen;
        uint32_t gen;
        port_frame_clear();   /* the frame's lazy clear, as the reference path's first triangle */
        psp_gu_2d_flush();
        gen = psp_gu_2d_draw_gen();
        if (gen != last_gen) {
            psp_gu_mesh_invalidate_state();
            last_gen = gen;
        }
        clay_projection();
        psp_gpu_bridge_mesh_state();
        psp_gu_mesh_set_sampler((flSystemRenderOperation & 0x10000) ? 0 : 1,
                                (flSystemRenderOperation & 0x60000) ? 0 : 1);
        psp_gu_mesh_execute(c);
        psp_gu_2d_invalidate_hw_state();
    }
    flMATRIXFLAG = 0;
    return 1;
}
