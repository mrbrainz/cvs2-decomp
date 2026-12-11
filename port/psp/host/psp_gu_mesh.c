/* PSP Hardware-T&L 3D Clay / Model pipeline on sceGu and VFPU (clang o32, P20). */
#include <malloc.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "psp_gu_mesh.h"
#include "psp_ge_emit.h"
#include "psp_gu_3d_eabi.h"
#include "psp_gu_2d_eabi.h"
#include "psp_gu_shim.h"
#include "psp_tex_ge.h"
#include "psp_gu_2d.h"
#include "psp_math_vfpu.h"

/* Game / flib globals (provided by host_math.c / host_render.c / host_tex.c or test harness) */
extern PSP_FMATRIX flMATRIX[35];
extern PSP_FMATRIX flPS2CLIPPROJ;
extern unsigned flAmbient;
extern unsigned flFadeColor;
extern unsigned flFogColor;
extern float flFogStart;
extern float flFogEnd;
extern unsigned char flMATERIAL[32][0x4C];
extern unsigned char flLIGHT[3][0x5C];
void *flPS2GetSystemBuffAdrs(int h);

/* --------------------------------------------------------------------------
 * Internal state & EDRAM 256 KB static mesh pool
 * -------------------------------------------------------------------------- */
static PspGuMesh *mesh_slots[FL_CLAY_MAX];
static PspGuMeshStats G_stats;
static uint32_t pool_base;
static uint32_t pool_size;
static uint32_t pool_used;
static int      mesh_inited;

typedef struct {
    int         valid;
    int         proj_valid;
    int         view_valid;
    float       view[16];
    uint32_t    last_th;   /* material texture handle bound last, 0 = none */
    int         fog_on;
    float       fog_start;
    float       fog_end;
    uint32_t    fog_abgr;
    int         light_mode; /* -1 = unknown, 0 = off, 1 = unlit matcol/env, 2 = lit */
    int         specular;
    int         color_material;
    uint32_t    amb_abgr;
    int         unlit_color_valid;
    uint32_t    unlit_color;
    uint8_t     light_on[4];
    int         light_comp[3];
    float       light_dir[3][3];
    uint32_t    light_diff[3];
    uint32_t    light_spec[3];
    uint8_t     light_spec_valid[3];
    int         mat_valid;
    uint32_t    mat_diff;
    uint32_t    mat_amb;
    uint32_t    mat_spec;
    int         mat_spec_valid;
    float       mat_spec_pow;
    int         tex_on; /* -1 = unknown, 0 = off, 1 = on */
    const void *tptr;
    int         ge_psm;
    int         swz;
    int         tw;
    int         th;
    unsigned    pi;
    int         linear, repeat;
    uint32_t    emissive;
    int         map_mode; /* -1 = unknown, 0 = coords, 1 = texmat, 2 = env */
    int         tex_mat_valid;
    float       tex_mat[16];
    /* what the last exec_state call was made for; sig_ok = 0 after a lit or sphere-mapped model */
    int         sig_ok;
    uint32_t    sig_st, sig_fade, sig_fogc;
    float       sig_fogs, sig_foge;
    float       fade[4];
    int         md_ok;       /* material ambient made from md_key */
    uint32_t    md_key[4];
    int         tex_set;     /* texture function, filter and wrap are ours */
    float       zk, zc;      /* depth_map's line for proj */
} GuMeshExecState;

static GuMeshExecState g_exec;

/* Rare work out of the per-model path: the path must fit the 16 KB I-cache together with the game's
 * own per-model code (P180). */
#define OUTLINE __attribute__((noinline))
#define COLD    __attribute__((noinline, cold))
#define RARE(x) __builtin_expect(!!(x), 0)

static OUTLINE int same_words(const void *a, const void *b, int n)
{
    const uint32_t *x = (const uint32_t *)a, *y = (const uint32_t *)b;
    while (n-- > 0) if (*x++ != *y++) return 0;
    return 1;
}
static float g_proj[16];
static float g_proj_a1, g_proj_b;   /* perspective: clip z = a * w + b; a is near -1, so a + 1 is kept */
static int   g_proj_set;
static int   g_linear = 1, g_repeat = 1;
static int   g_live_edram;

__attribute__((weak)) void psp_gu_2d_reserve(unsigned bytes) { (void)bytes; }

void psp_gu_mesh_set_projection(const float proj[16])
{
    g_proj_set = proj != NULL;
    g_exec.proj_valid = 0;
    if (!proj) return;
    memcpy(g_proj, proj, sizeof g_proj);
    if (g_proj[11] != 0.0f) {
        const float a = g_proj[10] / g_proj[11];
        g_proj_a1 = a + 1.0f;
        g_proj_b = g_proj[14] - a * g_proj[15];
    }
}

void psp_gu_mesh_set_sampler(int linear, int repeat)
{
    g_linear = linear;
    g_repeat = repeat;
}

void psp_gu_mesh_invalidate_state(void)
{
    memset(&g_exec, 0, sizeof g_exec);
    g_exec.light_mode = -1;
    g_exec.tex_on     = -1;
    g_exec.map_mode   = -1;
}

static uint32_t align16(uint32_t v)
{
    return (v + 15u) & ~15u;
}

static float rd_f32(const unsigned char *p, int off)
{
    float f;
    memcpy(&f, p + off, 4);
    return f;
}

static uint32_t rd_u32(const unsigned char *p, int off)
{
    uint32_t u;
    memcpy(&u, p + off, 4);
    return u;
}

static uint8_t clamp_u8(float v)
{
    if (v <= 0.0f) return 0;
    if (v >= 255.0f) return 255;
    return (uint8_t)(v + 0.5f);
}

static uint32_t argb_to_abgr(uint32_t argb)
{
    return (argb & 0xFF00FF00u) | ((argb & 0xFFu) << 16) | ((argb >> 16) & 0xFFu);
}

static uint32_t rgb_to_abgr(uint32_t rgb, uint8_t a)
{
    uint8_t r = (uint8_t)((rgb >> 16) & 0xFFu);
    uint8_t g = (uint8_t)((rgb >> 8) & 0xFFu);
    uint8_t b = (uint8_t)(rgb & 0xFFu);
    return ((uint32_t)a << 24) | ((uint32_t)b << 16) | ((uint32_t)g << 8) | (uint32_t)r;
}

static uint32_t floats_to_abgr(const float rgba[4], const float fade[4])
{
    uint8_t r = clamp_u8(rgba[0] * fade[0] * 255.0f);
    uint8_t g = clamp_u8(rgba[1] * fade[1] * 255.0f);
    uint8_t b = clamp_u8(rgba[2] * fade[2] * 255.0f);
    uint8_t a = clamp_u8(rgba[3] * fade[3] * 255.0f);
    return ((uint32_t)a << 24) | ((uint32_t)b << 16) | ((uint32_t)g << 8) | (uint32_t)r;
}

static int gs_psm_to_ge(int gs_psm)
{
    switch (gs_psm) {
    case 0:    return GU_PSM_8888;
    case 1:    return GU_PSM_8888;
    case 2:    return GU_PSM_5551;
    case 0x13: return GU_PSM_T8;
    case 0x14: return GU_PSM_T4;
    default:   return GU_PSM_8888;
    }
}

/* --------------------------------------------------------------------------
 * Slot management
 * -------------------------------------------------------------------------- */
static int find_slot(const FLClay *c)
{
    static int next;   /* models are drawn in slot order: start after the last hit */
    int i, k;
    if (!c) return -1;
    for (k = 0, i = next; k < FL_CLAY_MAX; k++, i = (i + 1) & (FL_CLAY_MAX - 1)) {
        if (mesh_slots[i] && mesh_slots[i]->clay == c) {
            next = (i + 1) & (FL_CLAY_MAX - 1);
            return i;
        }
    }
    return -1;
}

static int alloc_slot(void)
{
    int i;
    for (i = 0; i < FL_CLAY_MAX; i++) {
        if (!mesh_slots[i]) return i;
    }
    return -1;
}

const PspGuMesh *psp_gu_mesh_lookup(const FLClay *c)
{
    int idx = find_slot(c);
    return (idx >= 0) ? mesh_slots[idx] : NULL;
}

void psp_gu_mesh_init(void)
{
    PspGeEdramLayout layout;
    psp_gu_mesh_shutdown();
    memset(&layout, 0, sizeof layout);
    psp_tex_ge_get_layout(&layout);
    pool_base = layout.mesh_base;
    pool_size = layout.mesh_size;
    pool_used = 0;
    memset(&G_stats, 0, sizeof G_stats);
    G_stats.edram_cap = pool_size;
    mesh_inited = 1;
}

void psp_gu_mesh_shutdown(void)
{
    int i;
    for (i = 0; i < FL_CLAY_MAX; i++) {
        if (mesh_slots[i]) {
            free(mesh_slots[i]->verts_ram);
            free(mesh_slots[i]->idx_ram);
            free(mesh_slots[i]->ranges);
            free(mesh_slots[i]);
            mesh_slots[i] = NULL;
        }
    }
    pool_used = 0;
    g_live_edram = 0;
    G_stats.meshes_live = 0;
    G_stats.edram_used = 0;
    mesh_inited = 0;
    psp_gu_mesh_invalidate_state();
}

void psp_gu_mesh_stats(PspGuMeshStats *out)
{
    if (out) *out = G_stats;
}

void psp_gu_mesh_release(FLClay *c)
{
    int idx = find_slot(c);
    PspGuMesh *m;
    if (idx < 0) return;
    psp_gu_present_wait();   /* the GE may still read it */
    m = mesh_slots[idx];
    if (m->in_edram) {
        if (m->edram_off + m->edram_bytes == pool_used) pool_used = m->edram_off;
        if (--g_live_edram == 0) pool_used = 0;
        G_stats.edram_used = pool_used;
    }
    free(m->verts_ram);
    free(m->idx_ram);
    free(m->ranges);
    free(m);
    mesh_slots[idx] = NULL;
    if (G_stats.meshes_live > 0) G_stats.meshes_live--;
}

/* --------------------------------------------------------------------------
 * Strip parsing & contiguous same-material merging
 * -------------------------------------------------------------------------- */
static const uint16_t *strip_next(const FLClay *c, const uint16_t *p, int *out_n, int *out_mat, const uint16_t **out_idx)
{
    size_t used, left, words;
    int n;
    if (!c->ml.prims || c->ml.pbytes < 0) return NULL;
    used = (size_t)(p - (const uint16_t *)c->ml.prims);
    left = (size_t)c->ml.pbytes / 2;
    if (used >= left) return NULL;
    left -= used;

    n = p[0] & 0x3FFF;
    words = 1 + ((c->ml.type & 0x400000u) ? 1u : 0u) + ((c->ml.type & 0x100000u) ? 2u : 0u);
    if (c->ml.type & 0x1000u) words += (size_t)n;
    if (words > left) return NULL;

    p++;
    if (c->ml.type & 0x400000u) *out_mat = *p++;
    if (c->ml.type & 0x100000u) p += 2;
    if (c->ml.type & 0x1000u) {
        *out_idx = p;
        p += n;
    } else {
        *out_idx = NULL;
    }
    *out_n = n;
    return p;
}

int psp_gu_mesh_build(FLClay *c)
{
    PspGuMesh *m;
    int slot, i, mat = 0, next_seq = 0, env, lit, has_normals, is_static_unlit;
    uint32_t total_tris = 0, total_idx = 0, range_cap = 0, nrange = 0;
    int last_mat = -1;
    const uint16_t *p;
    const unsigned char *src_verts;
    size_t src_stride;
    uint32_t vbytes, ibytes, total_edram;
    void *v_dst = NULL;
    uint16_t *i_dst = NULL;
    uint32_t idx_pos = 0;

    if (!c || !c->ml.prims || !c->ml.verts || c->ml.nvert <= 0 || c->ml.nprim <= 0) {
        return 0;
    }
    if (!mesh_inited) psp_gu_mesh_init();

    psp_gu_mesh_release(c);
    slot = alloc_slot();
    if (slot < 0) return 0;

    env = (c->shader == 48) || ((c->state & 0xFF000000u) == 0x01000000u);
    lit = (!env) && ((c->state & 0x100u) != 0);
    has_normals = lit || env;
    is_static_unlit = !has_normals && !(c->type & 0x100000u);

    /* Pass 1: count triangles and contiguous material ranges */
    p = (const uint16_t *)c->ml.prims;
    mat = 0;
    for (i = 0; i < c->ml.nprim; i++) {
        int n = 0;
        const uint16_t *idx = NULL;
        const uint16_t *np = strip_next(c, p, &n, &mat, &idx);
        if (!np) break;
        p = np;
        if (n < 3 || mat >= 32) continue;
        total_tris += (uint32_t)(n - 2);
        if (mat != last_mat) {
            last_mat = mat;
            range_cap++;
        }
    }
    if (total_tris == 0 || range_cap == 0) return 0;

    total_idx = total_tris * 3u;
    m = (PspGuMesh *)calloc(1, sizeof *m);
    if (!m) return 0;
    m->ranges = (PspGuMeshRange *)calloc(range_cap, sizeof *m->ranges);
    if (!m->ranges) {
        free(m);
        return 0;
    }

    m->clay = c;
    m->shader = c->shader;
    m->state = c->state;
    m->lit = lit;
    m->has_normals = has_normals;
    m->nverts = (uint32_t)c->ml.nvert;
    m->nidx = total_idx;
    m->ntri = total_tris;
    m->vtype = has_normals
        ? (GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_NORMAL_32BITF | GU_VERTEX_32BITF | GU_INDEX_16BIT | GU_TRANSFORM_3D)
        : (GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF | GU_INDEX_16BIT | GU_TRANSFORM_3D);

    vbytes = align16(m->nverts * (uint32_t)(has_normals ? sizeof(PspGuVtxLit) : sizeof(PspGuVtxUnlit)));
    ibytes = align16(m->nidx * (uint32_t)sizeof(uint16_t));
    total_edram = vbytes + ibytes;

    if (is_static_unlit && pool_size > 0 && pool_used + total_edram <= pool_size) {
        uint32_t off = pool_used;
        m->in_edram = 1;
        g_live_edram++;
        m->edram_off = off;
        m->edram_bytes = total_edram;
        pool_used += total_edram;

        v_dst = (void *)(uintptr_t)(PSP_GE_EDRAM_UNCACHED + pool_base + off);
        i_dst = (uint16_t *)(uintptr_t)(PSP_GE_EDRAM_UNCACHED + pool_base + off + vbytes);
        m->verts_ge = (const void *)(uintptr_t)(PSP_GE_EDRAM_BASE + pool_base + off);
        m->idx_ge = (const uint16_t *)(uintptr_t)(PSP_GE_EDRAM_BASE + pool_base + off + vbytes);

        G_stats.edram_hits++;
        G_stats.edram_used = pool_used;
    } else {
        m->in_edram = 0;
        m->verts_ram = memalign(16, vbytes);
        m->idx_ram = (uint16_t *)memalign(16, ibytes);
        if (!m->verts_ram || !m->idx_ram) {
            free(m->verts_ram);
            free(m->idx_ram);
            free(m->ranges);
            free(m);
            return 0;
        }
        v_dst = m->verts_ram;
        i_dst = m->idx_ram;
        m->verts_ge = m->verts_ram;
        m->idx_ge = m->idx_ram;
        G_stats.ram_fallbacks++;
    }

    /* Convert vertices & compute local bounding box */
    src_verts = (const unsigned char *)c->ml.verts;
    src_stride = (c->type & 0x100000u) ? 0x28u : (c->kind == FL_CLAY_KIND_ST ? 0x24u : 0x1Cu);
    for (i = 0; i < c->ml.nvert; i++) {
        const unsigned char *vx = src_verts + (size_t)i * src_stride;
        float x = rd_f32(vx, 0);
        float y = rd_f32(vx, 4);
        float z = rd_f32(vx, 8);
        uint32_t abgr = argb_to_abgr(rd_u32(vx, 0x18));
        float u = (c->kind == FL_CLAY_KIND_ST) ? rd_f32(vx, 0x1C) : 0.0f;
        float v = (c->kind == FL_CLAY_KIND_ST) ? rd_f32(vx, 0x20) : 0.0f;

        if (i == 0) {
            m->bb[0] = m->bb[3] = x;
            m->bb[1] = m->bb[4] = y;
            m->bb[2] = m->bb[5] = z;
        } else {
            if (x < m->bb[0]) m->bb[0] = x;
            if (y < m->bb[1]) m->bb[1] = y;
            if (z < m->bb[2]) m->bb[2] = z;
            if (x > m->bb[3]) m->bb[3] = x;
            if (y > m->bb[4]) m->bb[4] = y;
            if (z > m->bb[5]) m->bb[5] = z;
        }

        if (has_normals) {
            PspGuVtxLit *dv = &((PspGuVtxLit *)v_dst)[i];
            dv->u = u;
            dv->v = v;
            dv->c = abgr;
            dv->nx = rd_f32(vx, 0x0C);
            dv->ny = rd_f32(vx, 0x10);
            dv->nz = rd_f32(vx, 0x14);
            dv->x = x;
            dv->y = y;
            dv->z = z;
        } else {
            PspGuVtxUnlit *dv = &((PspGuVtxUnlit *)v_dst)[i];
            dv->u = u;
            dv->v = v;
            dv->c = abgr;
            dv->x = x;
            dv->y = y;
            dv->z = z;
        }
    }

    /* Pass 2: convert strips to triangle index lists & merge contiguous same-material ranges */
    p = (const uint16_t *)c->ml.prims;
    mat = 0;
    last_mat = -1;
    next_seq = 0;
    for (i = 0; i < c->ml.nprim; i++) {
        int n = 0, k;
        const uint16_t *idx = NULL;
        const uint16_t *np = strip_next(c, p, &n, &mat, &idx);
        if (!np) break;
        p = np;
        if (mat >= 32) {
            if (!idx) next_seq += n;
            continue;
        }
        if (n < 3) {
            if (!idx) next_seq += n;
            continue;
        }
        if (mat != last_mat) {
            m->ranges[nrange].first_idx = idx_pos;
            m->ranges[nrange].count = 0;
            m->ranges[nrange].mat_id = (uint8_t)mat;
            nrange++;
            last_mat = mat;
        }
        for (k = 2; k < n; k++) {
            uint16_t i0 = idx ? idx[k - 2] : (uint16_t)(next_seq + k - 2);
            uint16_t i1 = idx ? idx[k - 1] : (uint16_t)(next_seq + k - 1);
            uint16_t i2 = idx ? idx[k]     : (uint16_t)(next_seq + k);
            if (i0 >= m->nverts || i1 >= m->nverts || i2 >= m->nverts) continue;
            if (k & 1) {
                i_dst[idx_pos++] = i0;
                i_dst[idx_pos++] = i2;
                i_dst[idx_pos++] = i1;
            } else {
                i_dst[idx_pos++] = i0;
                i_dst[idx_pos++] = i1;
                i_dst[idx_pos++] = i2;
            }
            m->ranges[nrange - 1].count += 3u;
        }
        if (!idx) next_seq += n;
    }
    m->nrange = nrange;
    m->nidx = idx_pos;
    m->ntri = idx_pos / 3u;

    if (m->in_edram) {   /* a RAM copy for the CPU clipper (EDRAM reads are slow) */
        m->idx_ram = (uint16_t *)malloc(ibytes);
        if (m->idx_ram) memcpy(m->idx_ram, i_dst, m->nidx * sizeof(uint16_t));
    } else {
        psp_dcache_writeback_range(m->verts_ram, vbytes);
        psp_dcache_writeback_range(m->idx_ram, ibytes);
    }

    mesh_slots[slot] = m;
    G_stats.meshes_built++;
    G_stats.meshes_live++;
    return 1;
}

/* --------------------------------------------------------------------------
 * VFPU bounding-box trivial reject + clip-space near-plane check
 * -------------------------------------------------------------------------- */
int psp_gu_mesh_bbox_reject(const float clip_mat[16], const float bb[6], int *out_near_cross)
{
    int all_bits = 0x7F; /* bits 0..5: +x, -x, +y, -y, +z, -z; bit 6: w <= 0 */
    int near_cross = 0;
    int corner;

    for (corner = 0; corner < 8; corner++) {
        float v[4], c[4];
        int bits = 0;
        v[0] = (corner & 1) ? bb[3] : bb[0];
        v[1] = (corner & 2) ? bb[4] : bb[1];
        v[2] = (corner & 4) ? bb[5] : bb[2];
        v[3] = 1.0f;
        psp_flvecApplyMat(c, v, (float (*)[4])clip_mat);

        if (c[3] <= 0.0f) {
            bits |= 0x40;
            near_cross = 1;
        }
        if (c[0] >  c[3]) bits |= 0x01;
        if (c[0] < -c[3]) bits |= 0x02;
        if (c[1] >  c[3]) bits |= 0x04;
        if (c[1] < -c[3]) bits |= 0x08;
        if (c[2] >  c[3]) bits |= 0x10;
        if (c[2] < -c[3]) {
            bits |= 0x20;
            near_cross = 1;
        }
        all_bits &= bits;
    }

    if (out_near_cross) *out_near_cross = near_cross;
    return all_bits != 0;
}

/* --------------------------------------------------------------------------
 * Material & texture binding
 * -------------------------------------------------------------------------- */
/* 32- and 24-bit images: alpha 0..0x80 to 0..0xFF (24-bit: opaque). */
static COLD const void *bind_direct32(int slot, const void *pix, int w, int h, int gs_psm, int dirty, int *swz)
{
    const uint8_t *s = (const uint8_t *)pix;
    uint32_t *t;
    const void *r;
    int i, n = w * h;
    if (!dirty && psp_tex_ge_holds(slot, pix, w, h, GU_PSM_8888))
        return psp_tex_ge_bind_tex(slot, pix, w, h, GU_PSM_8888, 0, 1, swz);
    t = (uint32_t *)malloc((size_t)n * 4u);
    if (!t) return NULL;
    for (i = 0; i < n; i++) {
        if (gs_psm == 1) {
            t[i] = 0xFF000000u | (uint32_t)s[0] | ((uint32_t)s[1] << 8) | ((uint32_t)s[2] << 16);
            s += 3;
        } else {
            t[i] = (uint32_t)s[0] | ((uint32_t)s[1] << 8) | ((uint32_t)s[2] << 16) |
                   ((uint32_t)psp_tex_ge_alpha_expand(s[3]) << 24);
            s += 4;
        }
    }
    r = psp_tex_ge_bind_tex(slot, t, w, h, GU_PSM_8888, 1, 1, swz);
    psp_tex_ge_rekey(slot, pix);
    free(t);
    return r;
}

/* The three only grow: equal sums mean none moved. */
static inline uint32_t slot_gen(uint32_t th)
{
    const unsigned ti = th & 0xFFFFu, pi = th >> 16;
    return psp_tex_ge_gen + psp_tex_ge_tgen[(ti - 1u) & (PSP_TEX_GE_MAX_TEX - 1u)] +
           (pi ? psp_tex_ge_pgen[(pi - 1u) & (PSP_TEX_GE_MAX_PAL - 1u)] : 0u);
}

/* The words for what bind_material_texture just bound, for the next frames. */
static void memo_texture(PspGuMeshRange *rng, uint32_t th, const uint32_t *clut, int ncolors)
{
    uint32_t *p = rng->w;
    const int tbw = psp_tex_ge_tbw(g_exec.tw, g_exec.ge_psm);
    const uint32_t tbp = (uint32_t)(uintptr_t)g_exec.tptr;
    int lw = 0, lh = 0;
    rng->nw = 0;
    if (g_exec.ge_psm == GU_PSM_T4 || g_exec.ge_psm == GU_PSM_T8) {
        if (!clut) return;
        *p++ = GE_W(0xC5, (uint32_t)GU_PSM_8888 | (ncolors <= 16 ? 0x0F00u : 0xFF00u));
        *p++ = GE_W(0xB0, (uintptr_t)clut);
        *p++ = GE_W(0xB1, ((uint32_t)(uintptr_t)clut >> 8) & 0xF0000u);
        *p++ = GE_W(0xC4, (ncolors + 7) >> 3);
    }
    while ((2 << lw) <= g_exec.tw) lw++;
    while ((2 << lh) <= g_exec.th) lh++;
    *p++ = GE_W(0xC2, g_exec.swz);
    *p++ = GE_W(0xC3, g_exec.ge_psm);
    *p++ = GE_W(0xA0, tbp);
    *p++ = GE_W(0xA8, ((tbp >> 8) & 0xF0000u) | (uint32_t)tbw);
    *p++ = GE_W(0xB8, lh << 8 | lw);
    *p++ = GE_W(0xCB, 0);
    rng->nw  = (uint8_t)(p - rng->w);
    rng->th  = th;
    rng->gen = slot_gen(th);
}

static OUTLINE void texture_matrix(void)
{
    /* (s, t, 0, 1) * M; the GE divides by the third component */
    float tm[16];
    memset(tm, 0, sizeof tm);
    tm[0]  = flMATRIX[1][0][0]; tm[1]  = flMATRIX[1][0][1];
    tm[4]  = flMATRIX[1][1][0]; tm[5]  = flMATRIX[1][1][1];
    tm[12] = flMATRIX[1][3][0]; tm[13] = flMATRIX[1][3][1];
    tm[14] = 1.0f;
    tm[15] = 1.0f;
    if (!g_exec.tex_mat_valid || !same_words(g_exec.tex_mat, tm, 16)) {
        *psp_gu_curp = ge_mat43(*psp_gu_curp, 0x40, tm);
        memcpy(g_exec.tex_mat, tm, sizeof tm);
        g_exec.tex_mat_valid = 1;
    }
}

/* 1 = the range's texture is bound: the GE words of its last bind still hold. */
static inline int bind_texture_fast(PspGuMeshRange *rng, uint32_t th, int map_mode)
{
    const unsigned ti = th & 0xFFFFu, pi = th >> 16;
    const int again = th && g_exec.last_th == th;   /* still bound */
    if ((!again && (!rng->nw || rng->th != th || rng->gen != slot_gen(th))) || !g_exec.valid || !g_exec.tex_set ||
        g_exec.map_mode != map_mode || g_exec.linear != g_linear || g_exec.repeat != g_repeat ||
        flTexture[ti - 1].dirty || flTexture[ti - 1].flags == 0 || (pi && flPalette[pi - 1].dirty))
        return 0;
    psp_tex_ge_touch((int)(ti - 1), (int)pi - 1);
    if (g_exec.tex_on != 1) {
        *(*psp_gu_curp)++ = GE_W(0x1E, 1);
        g_exec.tex_on = 1;
    }
    if (!again) {
        uint32_t *p = *psp_gu_curp;
        int k;
        for (k = 0; k < rng->nw; k++) *p++ = rng->w[k];
        *psp_gu_curp = p;
        g_exec.last_th = th;
        g_exec.tptr    = NULL;   /* the slow path sends its own again */
        g_exec.pi      = ~0u;
    }
    if (map_mode == 1) texture_matrix();
    return 1;
}

static OUTLINE void bind_material_texture(const FLClay *c, const unsigned char *md, int texmat, int env, PspGuMeshRange *rng)
{
    int ncolors_bound = 0;
    uint32_t th = 0;
    unsigned ti, pi;
    int ge_psm, swz = 0, tw, th_dim, tex_dirty, pal_dirty, map_mode;
    const void *pix, *tptr;
    const uint32_t *cptr = NULL;
    GuTexImageArgs tia;

    if (c->kind != FL_CLAY_KIND_ST && !env) {
        if (!g_exec.valid || g_exec.tex_on != 0) {
            psp_gu_disable(GU_TEXTURE_2D);
            g_exec.tex_on = 0;
        }
        return;
    }
    memcpy(&th, md + 0x44, 4);
    ti = th & 0xFFFFu;
    pi = th >> 16;
    map_mode = env ? 2 : (texmat ? 1 : 0);
    if (g_exec.valid && g_exec.tex_on == 1 && th && th == g_exec.last_th && g_exec.map_mode == map_mode &&
        g_exec.linear == g_linear && g_exec.repeat == g_repeat && !flTexture[ti - 1].dirty &&
        (!pi || pi > FL_TEXTURE_MAX || !flPalette[pi - 1].dirty)) {
        psp_tex_ge_touch((int)(ti - 1), (int)pi - 1);
        if (map_mode == 1) texture_matrix();
        return;
    }
    g_exec.last_th = 0;
    if (!ti || ti > FL_TEXTURE_MAX || flTexture[ti - 1].flags == 0) {
        if (!g_exec.valid || g_exec.tex_on != 0) {
            psp_gu_disable(GU_TEXTURE_2D);
            g_exec.tex_on = 0;
        }
        return;
    }
    pix = port_texture_pixels(ti);
    if (!pix) {
        if (!g_exec.valid || g_exec.tex_on != 0) {
            psp_gu_disable(GU_TEXTURE_2D);
            g_exec.tex_on = 0;
        }
        return;
    }

    tw = flTexture[ti - 1].width;
    th_dim = flTexture[ti - 1].height;
    tex_dirty = flTexture[ti - 1].dirty;
    ge_psm = gs_psm_to_ge(flTexture[ti - 1].psm);
    if (tw > 512 || th_dim > 512) tptr = NULL;   /* GE limit */
    else if (ge_psm == GU_PSM_8888)
        tptr = bind_direct32((int)(ti - 1), pix, tw, th_dim, flTexture[ti - 1].psm, tex_dirty, &swz);
    else
        tptr = psp_tex_ge_bind_tex((int)(ti - 1), pix, tw, th_dim,
                                   ge_psm, tex_dirty, 1, &swz);
    if (!tptr) {
        if (!g_exec.valid || g_exec.tex_on != 0) {
            psp_gu_disable(GU_TEXTURE_2D);
            g_exec.tex_on = 0;
        }
        return;
    }
    flTexture[ti - 1].dirty = 0;

    if ((ge_psm == GU_PSM_T4 || ge_psm == GU_PSM_T8) && pi && pi <= FL_TEXTURE_MAX) {
        pal_dirty = flPalette[pi - 1].dirty;
        {
            const void *pal_raw = (flPalette[pi - 1].used && flPalette[pi - 1].mem)
                                      ? flPS2GetSystemBuffAdrs(flPalette[pi - 1].mem)
                                      : NULL;
            if (pal_raw) {
                int ncolors = (int)flPalette[pi - 1].width * (int)flPalette[pi - 1].height;
                int ppsm = flPalette[pi - 1].psm;
                uint32_t tmp_clut[256];
                const uint32_t *pal_pix = (const uint32_t *)pal_raw;
                if (ncolors <= 0) ncolors = (ge_psm == GU_PSM_T8) ? 256 : 16;
                if (ncolors > 256) ncolors = 256;
                if (ppsm == 2) {
                    const uint16_t *p16 = (const uint16_t *)pal_raw;
                    int k;
                    for (k = 0; k < ncolors; k++) {
                        uint16_t v = p16[k];
                        uint32_t r = (uint32_t)((v & 0x1Fu) << 3);
                        uint32_t g = (uint32_t)(((v >> 5) & 0x1Fu) << 3);
                        uint32_t b = (uint32_t)(((v >> 10) & 0x1Fu) << 3);
                        uint32_t a = (v & 0x8000u) ? 0x80u : 0u;
                        tmp_clut[k] = (a << 24) | (b << 16) | (g << 8) | r;
                    }
                    pal_pix = tmp_clut;
                } else if (ppsm == 1) {
                    const uint8_t *p8 = (const uint8_t *)pal_raw;
                    int k;
                    for (k = 0; k < ncolors; k++) {
                        tmp_clut[k] = (0x80u << 24) | ((uint32_t)p8[k * 3 + 2] << 16)
                                    | ((uint32_t)p8[k * 3 + 1] << 8) | (uint32_t)p8[k * 3];
                    }
                    pal_pix = tmp_clut;
                }
                cptr = psp_tex_ge_bind_pal((int)(pi - 1), pal_pix,
                                           ncolors, ge_psm == GU_PSM_T8,
                                           pal_dirty, 1);
                flPalette[pi - 1].dirty = 0;
                g_exec.pi = pi;
                ncolors_bound = ncolors;
            }
        }
    } else {
        g_exec.pi = 0;
    }

    psp_tex_ge_touch((int)(ti - 1), (int)pi - 1);

    if (!g_exec.valid || g_exec.tex_on != 1 || g_exec.linear != g_linear || g_exec.repeat != g_repeat) {
        psp_gu_enable(GU_TEXTURE_2D);
        psp_gu_tex_func(GU_TFX_MODULATE, GU_TCC_RGBA);
        psp_gu_tex_filter(g_linear ? GU_LINEAR : GU_NEAREST, g_linear ? GU_LINEAR : GU_NEAREST);
        psp_gu_tex_wrap(g_repeat ? GU_REPEAT : GU_CLAMP, g_repeat ? GU_REPEAT : GU_CLAMP);
        g_exec.linear = g_linear;
        g_exec.repeat = g_repeat;
        g_exec.tex_on = 1;
        g_exec.tex_set = 1;
    }

    if (tex_dirty || g_exec.tptr != tptr || g_exec.ge_psm != ge_psm ||
        g_exec.swz != swz || g_exec.tw != tw || g_exec.th != th_dim) {
        psp_gu_tex_mode(ge_psm, 0, 0, swz);
        tia.mipmap = 0;
        tia.width = tw;
        tia.height = th_dim;
        tia.tbw = psp_tex_ge_tbw(tw, ge_psm);
        tia.tbp = tptr;
        gu_teximage(&tia);
        psp_gu_tex_flush();
        g_exec.tptr = tptr;
        g_exec.ge_psm = ge_psm;
        g_exec.swz = swz;
        g_exec.tw = tw;
        g_exec.th = th_dim;
    }

    if (g_exec.map_mode != map_mode) {
        if (map_mode == 2) {
            psp_gu_tex_map_mode(GU_ENVIRONMENT_MAP, 0, 1);
            psp_gu_tex_proj_map_mode(GU_NORMALIZED_NORMAL);
        } else if (map_mode == 1) {
            psp_gu_tex_map_mode(GU_TEXTURE_MATRIX, 0, 0);
            psp_gu_tex_proj_map_mode(GU_UV);
        } else {
            psp_gu_tex_map_mode(GU_TEXTURE_COORDS, 0, 0);
            psp_gu_tex_proj_map_mode(GU_UV);
        }
        g_exec.map_mode = map_mode;
    }
    g_exec.last_th = th;
    memo_texture(rng, th, cptr, ncolors_bound);
    if (map_mode == 1) texture_matrix();
}

static OUTLINE void setup_lights(const float fade[4], int specular, uint32_t *out_amb_abgr)
{
    int i;
    float amb_rgb[3];

    amb_rgb[0] = (float)((flAmbient >> 16) & 0xFFu) / 255.0f;
    amb_rgb[1] = (float)((flAmbient >> 8) & 0xFFu) / 255.0f;
    amb_rgb[2] = (float)(flAmbient & 0xFFu) / 255.0f;

    for (i = 0; i < 3; i++) {
        float d[4], s[4];
        float dx = -rd_f32(flLIGHT[i], 0x34);
        float dy = -rd_f32(flLIGHT[i], 0x38);
        float dz = -rd_f32(flLIGHT[i], 0x3C);
        int comp = specular ? GU_DIFFUSE_AND_SPECULAR : GU_DIFFUSE;
        uint32_t diff_abgr;

        if (!g_exec.valid || !g_exec.light_on[i] || g_exec.light_comp[i] != comp ||
            g_exec.light_dir[i][0] != dx || g_exec.light_dir[i][1] != dy || g_exec.light_dir[i][2] != dz) {
            GuLightArgs la;
            la.light = i;
            la.type = GU_DIRECTIONAL;
            la.components = comp;
            la.x = dx;
            la.y = dy;
            la.z = dz;
            gu_light(&la);
            g_exec.light_comp[i] = comp;
            g_exec.light_dir[i][0] = dx;
            g_exec.light_dir[i][1] = dy;
            g_exec.light_dir[i][2] = dz;
        }

        d[0] = rd_f32(flLIGHT[i], 0x04);
        d[1] = rd_f32(flLIGHT[i], 0x08);
        d[2] = rd_f32(flLIGHT[i], 0x0C);
        d[3] = rd_f32(flLIGHT[i], 0x10);
        diff_abgr = floats_to_abgr(d, fade);
        if (!g_exec.valid || !g_exec.light_on[i] || g_exec.light_diff[i] != diff_abgr) {
            psp_gu_light_color(i, GU_DIFFUSE, diff_abgr);
            g_exec.light_diff[i] = diff_abgr;
        }

        if (specular) {
            uint32_t spec_abgr;
            s[0] = rd_f32(flLIGHT[i], 0x14);
            s[1] = rd_f32(flLIGHT[i], 0x18);
            s[2] = rd_f32(flLIGHT[i], 0x1C);
            s[3] = rd_f32(flLIGHT[i], 0x20);
            spec_abgr = floats_to_abgr(s, fade);
            if (!g_exec.valid || !g_exec.light_on[i] || !g_exec.light_spec_valid[i] ||
                g_exec.light_spec[i] != spec_abgr) {
                psp_gu_light_color(i, GU_SPECULAR, spec_abgr);
                g_exec.light_spec[i] = spec_abgr;
                g_exec.light_spec_valid[i] = 1;
            }
        }

        amb_rgb[0] += rd_f32(flLIGHT[i], 0x24);
        amb_rgb[1] += rd_f32(flLIGHT[i], 0x28);
        amb_rgb[2] += rd_f32(flLIGHT[i], 0x2C);

        if (!g_exec.valid || !g_exec.light_on[i]) {
            psp_gu_enable(GU_LIGHT0 + i);
            g_exec.light_on[i] = 1;
        }
    }

    {
        float af[4] = { amb_rgb[0], amb_rgb[1], amb_rgb[2], 1.0f };   /* alpha = the fade alpha */
        *out_amb_abgr = floats_to_abgr(af, fade);
    }
    if (!g_exec.valid || g_exec.light_on[3]) {
        psp_gu_disable(GU_LIGHT3);
        g_exec.light_on[3] = 0;
    }
}

/* --------------------------------------------------------------------------
 * CPU clipper (host_clay.c clay_draw / clip_draw)
 *
 * The VU1 programs drop a triangle with a vertex outside the GS guard band, or
 * clip it when the render state has the 0x40 clipper. Here the band is the
 * GE's: 4096 pixels around the screen, GUARD half screens each way, and w at
 * least NEAR_W (the GE mangles vertices with w <= 0). Only meshes whose
 * bounding box is inside go to the GE untested.
 * -------------------------------------------------------------------------- */
#define CLIP_POLY  9
#define GUARD      8.2f
#define NEAR_W     0.1f
typedef struct { float f[9]; float c[4]; } ClipVtx;   /* GE vertex words (f[2] = packed colour) + clip position */

/* Codes: bits 0..3 outside the band at x > w, x < -w, y > w, y < -w; 4 nearer
 * than NEAR_W; 8..11 off the screen on the same four sides. */
static uint16_t *cl_code;
static float    *cl_pos;    /* x, y, w / GUARD, w */
static uint32_t  cl_cap;

void vfpu_points(float *out, const void *src, const float m[16], const unsigned stride_n[2]);

/* Clip matrix of the GE band from W * g_proj. */
static void guard_matrix(float o[16], const float s[16])
{
    int r;
    for (r = 0; r < 16; r += 4) {
        o[r]     = s[r] * (1.0f / GUARD);
        o[r + 1] = s[r + 1] * (1.0f / GUARD);
        o[r + 2] = s[r + 3];
        o[r + 3] = s[r + 3];
    }
    o[14] -= 2.0f * NEAR_W;   /* z >= -w: w >= NEAR_W */
}

static COLD unsigned clip_code_near(const float c[4])
{
    const float w = c[3], s = c[2];
    return (c[0] > w ? 1u : 0u) | (c[0] < -w ? 2u : 0u) | (c[1] > w ? 4u : 0u) | (c[1] < -w ? 8u : 0u) |
           (w < NEAR_W ? 16u : 0u) |
           (c[0] > s ? 0x100u : 0u) | (c[0] < -s ? 0x200u : 0u) | (c[1] > s ? 0x400u : 0u) | (c[1] < -s ? 0x800u : 0u);
}

/* Box against the six planes of a clip matrix (centre and half size):
 * -1 = wholly outside one, 1 = wholly inside all, 0 = between. */
static OUTLINE int bbox_planes(const float m[16], const float bb[6])
{
    const float cx = (bb[0] + bb[3]) * 0.5f, cy = (bb[1] + bb[4]) * 0.5f, cz = (bb[2] + bb[5]) * 0.5f;
    const float ex = bb[3] - cx, ey = bb[4] - cy, ez = bb[5] - cz;
    int inside = 1, j;
    for (j = 0; j < 3; j++) {
        float a0 = m[3] - m[j], a1 = m[7] - m[4 + j], a2 = m[11] - m[8 + j];
        float b0 = m[3] + m[j], b1 = m[7] + m[4 + j], b2 = m[11] + m[8 + j];
        float da = cx * a0 + cy * a1 + cz * a2 + (m[15] - m[12 + j]);
        float db = cx * b0 + cy * b1 + cz * b2 + (m[15] + m[12 + j]);
        float ra = ex * fabsf(a0) + ey * fabsf(a1) + ez * fabsf(a2);
        float rb = ex * fabsf(b0) + ey * fabsf(b1) + ez * fabsf(b2);
        if (da < -ra || db < -rb) return -1;
        if (da < ra || db < rb) inside = 0;
    }
    return inside;   /* inside w - |x| >= 0 on both sides: w >= 0 too */
}

static COLD int clip_vertices(const PspGuMesh *m, const FLClay *c, const float clip[16])
{
    unsigned sn[2];
    float mt[16];
    const int32_t *o;
    uint32_t i;
    if (cl_cap < m->nverts) {
        free(cl_code);
        free(cl_pos);
        cl_code = (uint16_t *)malloc((size_t)m->nverts * 2u);
        cl_pos = (float *)memalign(16, (size_t)m->nverts * 4u * sizeof(float));
        cl_cap = (cl_code && cl_pos) ? m->nverts : 0;
        if (!cl_cap) return 0;
    }
    if (!m->nverts) return 0;
    for (i = 0; i < 16; i += 4) {
        mt[i]     = clip[i];
        mt[i + 1] = clip[i + 1];
        mt[i + 2] = clip[i + 3] * (1.005f / GUARD);
        mt[i + 3] = clip[i + 3];
    }
    sn[0] = (c->type & 0x100000u) ? 0x28u : (c->kind == FL_CLAY_KIND_ST ? 0x24u : 0x1Cu);
    sn[1] = m->nverts;
    vfpu_points(cl_pos, c->ml.verts, mt, sn);
    o = (const int32_t *)(const void *)cl_pos;
    for (i = 0; i < m->nverts; i++, o += 4) {
        /* w > 0: the sizes compare as integers */
        const int32_t x = o[0], y = o[1], s = o[2], w = o[3], ax = x & 0x7FFFFFFF, ay = y & 0x7FFFFFFF;
        unsigned k = 0;
        if (RARE(w < 0x3DCCCCCD)) {   /* NEAR_W */
            cl_code[i] = (uint16_t)clip_code_near(&cl_pos[i * 4u]);
            continue;
        }
        if (ax > s) k = (ax > w ? 0x101u : 0x100u) << ((uint32_t)x >> 31);
        if (ay > s) k |= (ay > w ? 0x404u : 0x400u) << ((uint32_t)y >> 31);
        cl_code[i] = (uint16_t)k;
    }
    return 1;
}

static uint32_t lerp_color(uint32_t a, uint32_t b, float t)
{
    uint32_t o = 0;
    int s;
    for (s = 0; s < 32; s += 8) {
        float ca = (float)((a >> s) & 0xFFu), cb = (float)((b >> s) & 0xFFu);
        o |= (uint32_t)(ca + (cb - ca) * t + 0.5f) << s;
    }
    return o;
}

static void clip_lerp(ClipVtx *d, const ClipVtx *a, const ClipVtx *b, float t, int words)
{
    uint32_t ca, cb;
    int j;
    for (j = 0; j < words; j++)
        if (j != 2) d->f[j] = a->f[j] + (b->f[j] - a->f[j]) * t;
    memcpy(&ca, &a->f[2], 4);
    memcpy(&cb, &b->f[2], 4);
    ca = lerp_color(ca, cb, t);
    memcpy(&d->f[2], &ca, 4);
    for (j = 0; j < 4; j++) d->c[j] = a->c[j] + (b->c[j] - a->c[j]) * t;
}

/* Draw one material range through the clipper; returns the triangles drawn. */
static COLD uint32_t draw_clipped(const PspGuMesh *m, const PspGuMeshRange *rng, int clipper)
{
    const int words = m->has_normals ? 9 : 6;
    const size_t vsize = (size_t)words * 4u;
    const uint16_t *idx = m->idx_ram + rng->first_idx;
    uint32_t k = 0, tris = 0;
    GuDrawArgs da;
    da.prim = GU_TRIANGLES;
    while (k + 2 < rng->count) {
        /* inside triangles of this stretch by index, clipped ones as vertices */
        uint32_t end = k + 3u * 512u, ni = 0, q;
        uint16_t *ix;
        if (end > rng->count) end = rng->count;
        psp_gu_2d_reserve((end - k) * 2u + 64u);
        ix = (uint16_t *)psp_gu_get_memory((int)(((end - k) * 2u + 15u) & ~15u));
        for (q = k; q + 2 < end; q += 3) {
            const unsigned c0 = cl_code[idx[q]], c1 = cl_code[idx[q + 1]], c2 = cl_code[idx[q + 2]];
            if (((c0 | c1 | c2) & 0xFFu) || (c0 & c1 & c2)) continue;
            ix[ni++] = idx[q];
            ix[ni++] = idx[q + 1];
            ix[ni++] = idx[q + 2];
        }
        if (ni) {
            da.vtype = m->vtype;
            da.count = (int)ni;
            da.indices = ix;
            da.vertices = m->verts_ge;
            gu_draw(&da);
            tris += ni / 3u;
        }
        k = end;
    }
    if (!clipper) return tris;
    for (k = 0; k + 2 < rng->count; k += 3) {
        ClipVtx buf[2][CLIP_POLY], *poly;
        unsigned a = cl_code[idx[k]], b = cl_code[idx[k + 1]], c = cl_code[idx[k + 2]];
        int n = 3, plane, cur = 0, i;
        uint8_t *out;
        if (!((a | b | c) & 0xFFu) || (a & b & c)) continue;
        for (i = 0; i < 3; i++) {
            const uint8_t *v = (const uint8_t *)m->verts_ge + (size_t)idx[k + (uint32_t)i] * vsize;
            memcpy(buf[0][i].f, v, vsize);
            memcpy(buf[0][i].c, &cl_pos[(size_t)idx[k + (uint32_t)i] * 4u], 16);
        }
        for (plane = 0; plane < 5 && n >= 3; plane++) {
            const ClipVtx *in = buf[cur];
            ClipVtx *o = buf[cur ^ 1];
            const int ax = plane >> 1;
            const float sg = (plane & 1) ? -1.0f : 1.0f;
            int nn = 0;
            if (!((a | b | c) >> plane & 1u)) continue;   /* all of it is inside */
            for (i = 0; i < n; i++) {
                const ClipVtx *p = &in[i], *r = &in[(i + 1) % n];
                float dp = plane == 4 ? p->c[3] - NEAR_W : p->c[3] - sg * p->c[ax];
                float dr = plane == 4 ? r->c[3] - NEAR_W : r->c[3] - sg * r->c[ax];
                if (dp >= 0 && nn < CLIP_POLY) o[nn++] = *p;
                if ((dp >= 0) != (dr >= 0) && nn < CLIP_POLY) clip_lerp(&o[nn++], p, r, dp / (dp - dr), words);
            }
            n = nn;
            cur ^= 1;
        }
        if (n < 3) continue;
        poly = buf[cur];
        psp_gu_2d_reserve((unsigned)((size_t)n * vsize) + 64u);
        out = (uint8_t *)psp_gu_get_memory((int)(((size_t)n * vsize + 15u) & ~(size_t)15u));
        for (i = 0; i < n; i++) memcpy(out + (size_t)i * vsize, poly[i].f, vsize);
        da.prim = GU_TRIANGLE_FAN;
        da.vtype = m->vtype & ~GU_INDEX_16BIT;
        da.count = n;
        da.indices = NULL;
        da.vertices = out;
        gu_draw(&da);
        tris += (uint32_t)(n - 2);
    }
    return tris;
}

/* g_proj with psp_gu_2d_depth's map. A projection can only be linear in z / w:
 * the line through the map at the mesh's farthest and nearest depth, which is
 * the map's far segment itself for nearly every mesh. The 0.9999 keeps every
 * depth inside -w..w: the GE drops a triangle with one outside. */
static float zdepth(float z, float w)
{
    float d = w > 0.0f ? (z / w + 1.0f) * 0.5f : 1.0f;
    return d < 0.0f ? 0.0f : d > 1.0f ? 1.0f : d;
}

/* The same for a perspective w, without the rounding of z / w + 1: the game
 * has layers 1e-7 apart. */
static float zpersp(float w)
{
    float d = w > 0.0f ? (g_proj_a1 + g_proj_b / w) * 0.5f : 1.0f;
    return d < 0.0f ? 0.0f : d > 1.0f ? 1.0f : d;
}

/* Smallest w of the box inside the guard band, for a mesh that goes through
 * the clipper: the box of a ground tile under the camera reaches behind it,
 * what is drawn of the tile does not. 0 when the eye is inside the box. */
static COLD float near_w(const float m[16], const float bb[6])
{
    const float a = m[0], b = m[4], c = m[8], d = m[1], e = m[5], f = m[9], g = m[3], h = m[7], i = m[11];
    const float det = a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
    float best = 0.0f;
    int face;
    if (det != 0.0f) {   /* the eye: clip x = y = w = 0 */
        const float r0 = -m[12], r1 = -m[13], r2 = -m[15], k = 1.0f / det;
        const float x = (r0 * (e * i - f * h) - b * (r1 * i - f * r2) + c * (r1 * h - e * r2)) * k;
        const float y = (a * (r1 * i - f * r2) - r0 * (d * i - f * g) + c * (d * r2 - r1 * g)) * k;
        const float z = (a * (e * r2 - r1 * h) - b * (d * r2 - r1 * g) + r0 * (d * h - e * g)) * k;
        if (x >= bb[0] && x <= bb[3] && y >= bb[1] && y <= bb[4] && z >= bb[2] && z <= bb[5]) return 0.0f;
    }
    for (face = 0; face < 6; face++) {
        float q[2][CLIP_POLY][4];
        const int ax = face >> 1, u = (ax + 1) % 3, v = (ax + 2) % 3;
        int n = 4, plane, j;
        for (j = 0; j < 4; j++) {
            float o[3];
            int t;
            o[ax] = bb[(face & 1) * 3 + ax];
            o[u] = bb[((j == 1 || j == 2) ? 3 : 0) + u];
            o[v] = bb[(j >= 2 ? 3 : 0) + v];
            for (t = 0; t < 4; t++) q[0][j][t] = o[0] * m[t] + o[1] * m[4 + t] + o[2] * m[8 + t] + m[12 + t];
        }
        for (plane = 0; plane < 6 && n >= 3; plane++) {
            float (*in)[4] = q[plane & 1], (*out)[4] = q[(plane & 1) ^ 1];
            const int pa = plane >> 1;
            const float sg = (plane & 1) ? -1.0f : 1.0f;
            int nn = 0;
            for (j = 0; j < n; j++) {
                const float *p = in[j], *r = in[(j + 1) % n];
                const float dp = p[3] - sg * p[pa], dr = r[3] - sg * r[pa];
                int t;
                if (dp >= 0 && nn < CLIP_POLY) memcpy(out[nn++], p, 16);
                if ((dp >= 0) != (dr >= 0) && nn < CLIP_POLY) {
                    for (t = 0; t < 4; t++) out[nn][t] = p[t] + (r[t] - p[t]) * (dp / (dp - dr));
                    nn++;
                }
            }
            n = nn;
        }
        for (j = 0; n >= 3 && j < n; j++)
            if (best == 0.0f || q[0][j][3] < best) best = q[0][j][3];
    }
    return best;
}

/* Smallest w of the triangles draw_clipped will draw (after clip_vertices); 0 when one reaches the eye. For a mesh
 * around the eye: near_w knows only its box. Windmills' sky dome took the line from its far side to depth 1 at the
 * eye, which put the sky behind the white backdrop (PSP-1000, 2026-12-11). */
static COLD float drawn_w(const PspGuMesh *m)
{
    float best = 0.0f;
    uint32_t r, k;
    int j;
    for (r = 0; r < m->nrange; r++) {
        const uint16_t *idx = m->idx_ram + m->ranges[r].first_idx;
        for (k = 0; k + 2 < m->ranges[r].count; k += 3) {
            if (cl_code[idx[k]] & cl_code[idx[k + 1]] & cl_code[idx[k + 2]]) continue;
            for (j = 0; j < 3; j++) {
                const float w = cl_pos[idx[k + (uint32_t)j] * 4u + 3u];
                if (w < NEAR_W) return 0.0f;
                if (best == 0.0f || w < best) best = w;
            }
        }
    }
    return best;
}

/* clip: the guard-band matrix of a mesh that goes through the clipper, or NULL */
static OUTLINE void depth_map(const PspGuMesh *pm, const float m[16], const float *clip)
{
    const float *bb = pm->bb;
    const float cx = (bb[0] + bb[3]) * 0.5f, cy = (bb[1] + bb[4]) * 0.5f, cz = (bb[2] + bb[5]) * 0.5f;
    const float ex = bb[3] - cx, ey = bb[4] - cy, ez = bb[5] - cz;
    const float w = cx * m[3] + cy * m[7] + cz * m[11] + m[15];
    const float rw = ex * fabsf(m[3]) + ey * fabsf(m[7]) + ez * fabsf(m[11]);
    float lo, hi, k = 1.0f, c = -1.0f;   /* depth -1..1: k * (z / w + 1) + c */
    uint32_t *p;
    int r;
    if (g_proj_set) {
        if (g_proj[11] != 0.0f) {   /* perspective: z = a * w + b */
            lo = zpersp(w + rw);
            hi = zpersp(w - rw);
            if (RARE(clip && hi > psp_gu_2d_zfar)) {
                float nw = near_w(clip, bb);
                if (nw == 0.0f || zpersp(nw) > psp_gu_2d_zfar) {
                    const float dw = drawn_w(pm);
                    if (dw > nw) nw = dw;
                }
                if (nw > w - rw) hi = zpersp(nw);
            }
        } else {
            float z = cx * m[2] + cy * m[6] + cz * m[10] + m[14];
            float rz = ex * fabsf(m[2]) + ey * fabsf(m[6]) + ez * fabsf(m[10]);
            lo = zdepth(z - rz, w);
            hi = zdepth(z + rz, w);
        }
        if (hi < lo) { k = lo; lo = hi; hi = k; }
        if (hi <= psp_gu_2d_zfar) {
            if (hi > psp_gu_2d_zmax) psp_gu_2d_zmax = hi;
            k = PSP_GU_2D_DEPTH_FAR / psp_gu_2d_zfar;
            c = -1.0f;
            if (lo >= PSP_GU_2D_HUD_Z - PSP_GU_2D_HUD_HALF && hi <= PSP_GU_2D_HUD_Z + PSP_GU_2D_HUD_HALF) {
                c = 2.0f * (k - PSP_GU_2D_HUD_SLOPE) * PSP_GU_2D_HUD_Z - 1.0f;
                k = PSP_GU_2D_HUD_SLOPE;
            }
        } else {
            float dlo = psp_gu_2d_depth(lo);
            if (hi - lo < 1e-4f) hi = lo + 1e-4f;   /* flat mesh: the map's own slope there */
            k = (psp_gu_2d_depth(hi) - dlo) / (hi - lo);
            c = 2.0f * (dlo - k * lo) - 1.0f;
        }
    }
    if (g_exec.proj_valid && g_exec.zk == k && g_exec.zc == c) return;
    p = *psp_gu_curp;
    *p++ = GE_W(0x3E, 0);
    for (r = 0; r < 4; r++) {
        const float *q = &g_proj[r * 4];
        *p++ = GE_F(0x3F, q[0]);
        *p++ = GE_F(0x3F, q[1]);
        *p++ = GE_F(0x3F, g_proj_set ? ((q[2] + q[3]) * k + q[3] * c) * 0.9999f : q[2]);
        *p++ = GE_F(0x3F, q[3]);
    }
    *psp_gu_curp = p;
    g_exec.zk = k;
    g_exec.zc = c;
    g_exec.proj_valid = 1;
}

/* --------------------------------------------------------------------------
 * Execute 3D draw on sceGu
 * -------------------------------------------------------------------------- */
/* Fog, lights and ambient for a model in state st. */
static OUTLINE void exec_state(uint32_t st, int env)
{
    int lit, matcol, specular, fog, fade_on;
    uint32_t emissive = 0, amb_abgr = 0xFFFFFFFFu;
    float *fade = g_exec.fade;

    lit      = (!env) && ((st & 0x100u) != 0);
    matcol   = (!env) && ((st & 0x2u) != 0);
    specular = lit && ((st & 0x4u) != 0);
    /* start >= end = no fog: the VU clamps its factor to 255, the GE would fog everything */
    fog      = (!env) && ((st & 0x8000u) != 0) && flFogEnd > flFogStart;
    fade_on  = (!env) && ((st & 0x20000u) != 0);

    fade[0] = fade[1] = fade[2] = fade[3] = 1.0f;
    if (fade_on) {
        fade[0] = (float)((flFadeColor >> 16) & 0xFFu) / 255.0f;
        fade[1] = (float)((flFadeColor >> 8) & 0xFFu) / 255.0f;
        fade[2] = (float)(flFadeColor & 0xFFu) / 255.0f;
        fade[3] = (float)((flFadeColor >> 24) & 0xFFu) / 255.0f;
    }

    if (fog) {
        uint32_t fog_abgr = rgb_to_abgr(flFogColor, 0xFF);
        if (!g_exec.valid || !g_exec.fog_on) {
            psp_gu_enable(GU_FOG);
        }
        if (!g_exec.valid || !g_exec.fog_on ||
            g_exec.fog_start != flFogStart || g_exec.fog_end != flFogEnd ||
            g_exec.fog_abgr != fog_abgr) {
            GuFogArgs fa = { flFogStart, flFogEnd, fog_abgr };
            gu_fog(&fa);
            g_exec.fog_start = flFogStart;
            g_exec.fog_end   = flFogEnd;
            g_exec.fog_abgr  = fog_abgr;
        }
        g_exec.fog_on = 1;
    } else {
        if (!g_exec.valid || g_exec.fog_on) {
            psp_gu_disable(GU_FOG);
            g_exec.fog_on = 0;
        }
    }

    if (lit) {
        int cm = matcol ? 0 : GU_AMBIENT_AND_DIFFUSE;
        if (!g_exec.valid || g_exec.light_mode <= 0) {
            psp_gu_enable(GU_LIGHTING);
        }
        if (!g_exec.valid || g_exec.light_mode != 2 || g_exec.specular != specular) {
            psp_gu_light_mode(specular ? GU_SEPARATE_SPECULAR_COLOR : GU_SINGLE_COLOR);
            g_exec.specular = specular;
        }
        setup_lights(fade, specular, &amb_abgr);
        if (!matcol) {
            /* PS2: ambient + lights * vertex colour. The ambient goes in as
             * emissive (not multiplied); the GE ambient keeps the vertex alpha. */
            emissive = amb_abgr & 0xFFFFFFu;
            amb_abgr &= 0xFF000000u;
        }
        if (!g_exec.valid || g_exec.light_mode != 2 || g_exec.amb_abgr != amb_abgr) {
            psp_gu_ambient(amb_abgr);
            g_exec.amb_abgr = amb_abgr;
        }
        if (!g_exec.valid || g_exec.light_mode != 2 || g_exec.color_material != cm) {
            psp_gu_color_material(cm);
            g_exec.color_material = cm;
        }
        g_exec.light_mode = 2;
    } else if (matcol || env || fade_on) {
        /* No lights: GE ambient * material (or vertex colour, for a faded 0x000) */
        uint32_t amb = (matcol || env) ? 0xFFFFFFFFu : floats_to_abgr((const float[4]){ 1.0f, 1.0f, 1.0f, 1.0f }, fade);
        int cm = (matcol || env) ? 0 : GU_AMBIENT;
        int i;
        if (!g_exec.valid || g_exec.light_mode <= 0) {
            psp_gu_enable(GU_LIGHTING);
        }
        for (i = 0; i < 4; i++) {
            if (!g_exec.valid || g_exec.light_on[i]) {
                psp_gu_disable(GU_LIGHT0 + i);
                g_exec.light_on[i] = 0;
            }
        }
        if (!g_exec.valid || g_exec.light_mode != 1) {
            psp_gu_light_mode(GU_SINGLE_COLOR);
        }
        if (!g_exec.valid || g_exec.light_mode != 1 || g_exec.amb_abgr != amb) {
            psp_gu_ambient(amb);
            g_exec.amb_abgr = amb;
        }
        if (!g_exec.valid || g_exec.light_mode != 1 || g_exec.color_material != cm) {
            psp_gu_color_material(cm);
            g_exec.color_material = cm;
        }
        g_exec.light_mode = 1;
    } else {
        /* Unlit vertex colour (0x000) */
        if (!g_exec.valid || g_exec.light_mode != 0) {
            psp_gu_disable(GU_LIGHTING);
            g_exec.light_mode = 0;
        }
    }
    if (!g_exec.valid || g_exec.emissive != emissive) {
        psp_gu_emissive(emissive);
        g_exec.emissive = emissive;
    }
    if (env) {
        /* sphere map: u, v = 0.5 + 0.5 * normal . view x, y axis (light 0 and 1 directions) */
        int i;
        for (i = 0; i < 2; i++) {
            GuLightArgs la = { i, GU_DIRECTIONAL, GU_DIFFUSE,
                               flMATRIX[33][0][i], flMATRIX[33][1][i], flMATRIX[33][2][i] };
            gu_light(&la);
            g_exec.light_comp[i] = -1;   /* setup_lights sends its own again */
        }
    }


    g_exec.sig_ok   = !lit && !env;
    g_exec.sig_st   = st;
    g_exec.sig_fade = flFadeColor;
    g_exec.sig_fogc = flFogColor;
    g_exec.sig_fogs = flFogStart;
    g_exec.sig_foge = flFogEnd;
    g_exec.md_ok    = 0;
}

/* The material of a model without vertex colours. */
static OUTLINE void exec_material(const unsigned char *md, int lit, int matcol, int specular, int env)
{
    static const float one[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    const float *fade = g_exec.fade;
    if (lit && matcol) {
        float df[4], af[4];
        uint32_t diff_abgr, mat_amb_abgr;
        memcpy(df, md + 0x04, 16);
        memcpy(af, md + 0x24, 16);
        af[3] = df[3];   /* alpha = material diffuse alpha; the lights and ambient carry the fade */
        diff_abgr = floats_to_abgr(df, one);
        mat_amb_abgr = floats_to_abgr(af, one);
        if (!g_exec.mat_valid || g_exec.mat_diff != diff_abgr) {
            psp_gu_material(GU_DIFFUSE, diff_abgr);
            g_exec.mat_diff = diff_abgr;
        }
        if (!g_exec.mat_valid || g_exec.mat_amb != mat_amb_abgr) {
            psp_gu_material(GU_AMBIENT, mat_amb_abgr);
            g_exec.mat_amb = mat_amb_abgr;
        }
        if (specular) {
            float sf[4], spow;
            int32_t pw = 0;
            uint32_t spec_abgr;
            memcpy(sf, md + 0x14, 16);
            memcpy(&pw, md + 0x48, 4);
            spec_abgr = floats_to_abgr(sf, one);
            spow = (pw > 0) ? (float)pw : 1.0f;
            if (!g_exec.mat_valid || !g_exec.mat_spec_valid || g_exec.mat_spec != spec_abgr) {
                psp_gu_material(GU_SPECULAR, spec_abgr);
                g_exec.mat_spec = spec_abgr;
            }
            if (!g_exec.mat_valid || !g_exec.mat_spec_valid || g_exec.mat_spec_pow != spow) {
                GuSpecularArgs sa;
                sa.power = spow;
                gu_specular(&sa);
                g_exec.mat_spec_pow = spow;
            }
            g_exec.mat_spec_valid = 1;
        }
        g_exec.mat_valid = 1;
    } else if (!lit && (matcol || env)) {
        float df[4];
        uint32_t mat_amb_abgr;
        memcpy(df, md + 0x04, 16);
        mat_amb_abgr = floats_to_abgr(df, fade);
        if (!g_exec.mat_valid || g_exec.mat_amb != mat_amb_abgr) {
            psp_gu_material(GU_AMBIENT, mat_amb_abgr);
            g_exec.mat_amb = mat_amb_abgr;
        }
        if (!g_exec.mat_valid || g_exec.mat_diff != 0u) {
            psp_gu_material(GU_DIFFUSE, 0u);
            g_exec.mat_diff = 0u;
        }
        g_exec.mat_valid = 1;
    }

    memcpy(g_exec.md_key, md + 0x04, 16);
    g_exec.md_ok = !lit;
}

static COLD const PspGuMesh *rebuild(FLClay *c)
{
    return psp_gu_mesh_build(c) ? psp_gu_mesh_lookup(c) : NULL;
}

/* ---- 16:9 (port/shims/host_wide.c), out of the per-model path ---- */
void (*psp_gu_mesh_warp)(float *x, float *y);

static COLD void measure(const PspGuMesh *m, const float s[16])
{
    const float *bb = m->bb;
    const float cx = (bb[0] + bb[3]) * 0.5f, cy = (bb[1] + bb[4]) * 0.5f, cz = (bb[2] + bb[5]) * 0.5f;
    const float w = cx * s[3] + cy * s[7] + cz * s[11] + s[15];
    const float x = cx * s[0] + cy * s[4] + cz * s[8] + s[12];
    const float r = (bb[3] - cx) * fabsf(s[0]) + (bb[4] - cy) * fabsf(s[4]) + (bb[5] - cz) * fabsf(s[8]);
    PspGu2dMapping map;
    if (w <= 0.0f) return;
    psp_gu_2d_get_mapping(&map);
    psp_gu_2d_spans((((x - r) / w + 1.0f) * 240.0f - map.xo) / map.sx, (((x + r) / w + 1.0f) * 240.0f - map.xo) / map.sx);
}

static COLD const void *warp_vertices(const PspGuMesh *m, const FLClay *c, const float s[16])
{
    static const float ident[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
    const size_t stride = (c->type & 0x100000u) ? 0x28u : (c->kind == FL_CLAY_KIND_ST ? 0x24u : 0x1Cu);
    const unsigned char *src = (const unsigned char *)c->ml.verts;
    PspGu2dMapping map;
    PspGuVtxUnlit *d;
    uint32_t i, *p;
    if (m->nverts > 2048) return NULL;
    psp_gu_2d_reserve(m->nverts * (uint32_t)sizeof *d + 8192u + m->nrange * 256u);
    d = (PspGuVtxUnlit *)psp_gu_get_memory((int)align16(m->nverts * (uint32_t)sizeof *d));
    psp_gu_2d_get_mapping(&map);
    for (i = 0; i < m->nverts; i++, src += stride) {
        const float x = rd_f32(src, 0), y = rd_f32(src, 4), z = rd_f32(src, 8);
        float X = x * s[0] + y * s[4] + z * s[8] + s[12], Y = x * s[1] + y * s[5] + z * s[9] + s[13];
        float Z = x * s[2] + y * s[6] + z * s[10] + s[14], W = x * s[3] + y * s[7] + z * s[11] + s[15];
        if (W < NEAR_W) W = NEAR_W;
        X = ((X / W + 1.0f) * 240.0f - map.xo) / map.sx;
        Y = ((1.0f - Y / W) * 136.0f - map.yo) / map.sy;
        psp_gu_mesh_warp(&X, &Y);
        d[i].x = (X * map.sx + map.xo) / 240.0f - 1.0f;
        d[i].y = 1.0f - (Y * map.sy + map.yo) / 136.0f;
        d[i].z = ((Z / W + 1.0f) * g_exec.zk + g_exec.zc) * 0.9999f;
        d[i].c = argb_to_abgr(rd_u32(src, 0x18));
        d[i].u = (c->kind == FL_CLAY_KIND_ST) ? rd_f32(src, 0x1C) : 0.0f;
        d[i].v = (c->kind == FL_CLAY_KIND_ST) ? rd_f32(src, 0x20) : 0.0f;
    }
    p = ge_mat43(*psp_gu_curp, 0x3C, ident);
    p = ge_mat43(p, 0x3A, ident);
    *p++ = GE_W(0x3E, 0);
    for (i = 0; i < 16; i++) *p++ = GE_F(0x3F, ident[i]);
    *psp_gu_curp = p;
    g_exec.view_valid = g_exec.proj_valid = 0;
    return d;
}

int psp_gu_mesh_execute(FLClay *c)
{
    const PspGuMesh *m;
    PSP_FMATRIX w_mat, clip_mat, screen_mat;
    uint32_t st, r_idx, *p;
    int lit, matcol, env, map_mode, side, clip = 0;
    const void *verts;

    if (!c) return 0;
    m = psp_gu_mesh_lookup(c);
    if (RARE(!m || m->shader != c->shader || ((m->state & 0x100u) != (c->state & 0x100u)))) {
        m = rebuild(c);
        if (!m) return 0;
    }

    /* W = flMATRIX[0] * flMATRIX[33]. Reject against the screen; wholly on it is inside the guard band
     * too, else test the box there, and the triangles when that fails */
    psp_flmatMul(w_mat, flMATRIX[0], flMATRIX[33]);
    if (RARE(!g_proj_set)) memcpy(g_proj, flPS2CLIPPROJ, sizeof g_proj);
    psp_flmatMul(screen_mat, w_mat, (float (*)[4])g_proj);
    if (RARE(psp_gu_2d_measure)) {
        measure(m, &screen_mat[0][0]);
        if (psp_gu_2d_measure == 2) return 1;
    }
    side = psp_gu_mesh_warp ? 1 : bbox_planes(&screen_mat[0][0], m->bb);
    if (side < 0) {
        G_stats.bbox_rejected++;
        return 1;
    }
    if (side == 0) {
        guard_matrix(&clip_mat[0][0], &screen_mat[0][0]);
        if (bbox_planes(&clip_mat[0][0], m->bb) <= 0) {
            if (!m->idx_ram || !clip_vertices(m, c, &clip_mat[0][0])) return 0;
            clip = 1;
            G_stats.near_clipped++;
        }
    }
    psp_gu_2d_reserve(4096u + m->nrange * 256u);

    /* Keep GE hardware GU_CLIP_PLANES off for clip-space z < 0 */
    if (RARE(!g_exec.valid)) {
        psp_gu_disable(GU_CLIP_PLANES);
        psp_gu_disable(GU_CULL_FACE);
    }
    depth_map(m, &screen_mat[0][0], clip ? &clip_mat[0][0] : NULL);
    p = *psp_gu_curp;
    if (!g_exec.view_valid || !same_words(g_exec.view, flMATRIX[33], 16)) {
        p = ge_mat43(p, 0x3C, &flMATRIX[33][0][0]);
        memcpy(g_exec.view, &flMATRIX[33][0][0], sizeof(g_exec.view));
        g_exec.view_valid = 1;
    }
    *psp_gu_curp = ge_mat43(p, 0x3A, &flMATRIX[0][0][0]);
    verts = NULL;
    if (RARE(psp_gu_mesh_warp != NULL)) verts = warp_vertices(m, c, &screen_mat[0][0]);

    st       = c->state;
    env      = (c->shader == 48) || ((st & 0xFF000000u) == 0x01000000u);
    lit      = (!env) && ((st & 0x100u) != 0);
    matcol   = (!env) && ((st & 0x2u) != 0);
    map_mode = env ? 2 : (st & 0x4000u) ? 1 : 0;
    if (!g_exec.valid || !g_exec.sig_ok || env || g_exec.sig_st != st || g_exec.sig_fade != flFadeColor ||
        g_exec.sig_fogc != flFogColor || g_exec.sig_fogs != flFogStart || g_exec.sig_foge != flFogEnd)
        exec_state(st, env);

    for (r_idx = 0; r_idx < m->nrange; r_idx++) {
        PspGuMeshRange *rng = &m->ranges[r_idx];
        const unsigned char *md;
        uint32_t th;
        int mi;

        for (mi = 0; mi < c->nmat && c->mat[mi] != rng->mat_id; mi++) {}
        md = ((c->flags & 2u) && mi < c->nmat) ? c->mats[mi] : flMATERIAL[rng->mat_id & 31u];

        if (matcol || env) {
            uint32_t key[4];
            memcpy(key, md + 0x04, 16);
            if (!g_exec.md_ok || !same_words(g_exec.md_key, key, 4))
                exec_material(md, lit, matcol, lit && (st & 0x4u) != 0, env);
        }

        memcpy(&th, md + 0x44, 4);
        if ((c->kind != FL_CLAY_KIND_ST && !env) || !bind_texture_fast(rng, th, map_mode))
            bind_material_texture(c, md, map_mode == 1, env, rng);
        g_exec.valid = 1;

        G_stats.ranges_drawn++;
        if (RARE(verts != NULL)) {
            *psp_gu_curp = ge_draw(*psp_gu_curp, GU_TRIANGLES, GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF | GU_INDEX_16BIT | GU_TRANSFORM_3D,
                                   rng->count, m->idx_ge + rng->first_idx, verts);
            ge_drawn();
            continue;
        }
        if (RARE(clip)) {
            G_stats.tris_submitted += draw_clipped(m, rng, (st & 0x40u) != 0);
            continue;
        }
        *psp_gu_curp = ge_draw(*psp_gu_curp, GU_TRIANGLES, m->vtype, rng->count, m->idx_ge + rng->first_idx, m->verts_ge);
        ge_drawn();
        G_stats.tris_submitted += rng->count / 3u;
    }

    G_stats.draws++;
    return 1;
}
