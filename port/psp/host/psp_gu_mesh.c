/* PSP Hardware-T&L 3D Clay / Model pipeline on sceGu and VFPU (clang o32, P20). */
#include <malloc.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "psp_gu_mesh.h"
#include "psp_gu_3d_eabi.h"
#include "psp_gu_2d_eabi.h"
#include "psp_gu_shim.h"
#include "psp_tex_ge.h"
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
    float       proj[16];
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
    int         map_mode; /* -1 = unknown, 0 = coords, 1 = texmat, 2 = env */
    int         tex_mat_valid;
    float       tex_mat[16];
} GuMeshExecState;

static GuMeshExecState g_exec;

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
    int i;
    if (!c) return -1;
    for (i = 0; i < FL_CLAY_MAX; i++) {
        if (mesh_slots[i] && mesh_slots[i]->clay == c) return i;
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
    m = mesh_slots[idx];
    if (m->in_edram && m->edram_off + m->edram_bytes == pool_used) {
        pool_used = m->edram_off;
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

    if (!m->in_edram) {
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
static void bind_material_texture(const FLClay *c, const unsigned char *md, int texmat, int env)
{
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
        if (!g_exec.valid || g_exec.tex_on != 1 || g_exec.pi != pi ||
            g_exec.ge_psm != ge_psm || pal_dirty) {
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
            }
            (void)cptr;
        }
    } else {
        g_exec.pi = 0;
    }

    if (!g_exec.valid || g_exec.tex_on != 1) {
        psp_gu_enable(GU_TEXTURE_2D);
        psp_gu_tex_func(GU_TFX_MODULATE, GU_TCC_RGBA);
        psp_gu_tex_filter(GU_LINEAR, GU_LINEAR);
        psp_gu_tex_wrap(GU_REPEAT, GU_REPEAT);
        g_exec.tex_on = 1;
    }

    if (tex_dirty || g_exec.tptr != tptr || g_exec.ge_psm != ge_psm ||
        g_exec.swz != swz || g_exec.tw != tw || g_exec.th != th_dim) {
        psp_gu_tex_mode(ge_psm, 0, 0, swz);
        tia.mipmap = 0;
        tia.width = tw;
        tia.height = th_dim;
        tia.tbw = tw;
        tia.tbp = tptr;
        gu_teximage(&tia);
        g_exec.tptr = tptr;
        g_exec.ge_psm = ge_psm;
        g_exec.swz = swz;
        g_exec.tw = tw;
        g_exec.th = th_dim;
    }

    map_mode = env ? 2 : (texmat ? 1 : 0);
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

    if (map_mode == 1) {
        if (!g_exec.tex_mat_valid || memcmp(g_exec.tex_mat, &flMATRIX[1][0][0], sizeof(g_exec.tex_mat)) != 0) {
            GuSetMatrixArgs tma = { GU_TEXTURE, &flMATRIX[1][0][0] };
            gu_set_matrix(&tma);
            memcpy(g_exec.tex_mat, &flMATRIX[1][0][0], sizeof(g_exec.tex_mat));
            g_exec.tex_mat_valid = 1;
        }
    }
}

static void setup_lights(const float fade[4], int specular, uint32_t *out_amb_abgr)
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
        float af[4] = { amb_rgb[0], amb_rgb[1], amb_rgb[2], 1.0f };
        *out_amb_abgr = floats_to_abgr(af, fade);
    }
    if (!g_exec.valid || g_exec.light_on[3]) {
        psp_gu_disable(GU_LIGHT3);
        g_exec.light_on[3] = 0;
    }
}

/* --------------------------------------------------------------------------
 * Execute 3D draw on sceGu
 * -------------------------------------------------------------------------- */
int psp_gu_mesh_execute(FLClay *c)
{
    const PspGuMesh *m;
    PSP_FMATRIX w_mat, clip_mat;
    int near_cross = 0;
    uint32_t st, r_idx;
    int lit, matcol, specular, texmat, fog, fade_on, env;
    float fade[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    uint32_t amb_abgr = 0xFFFFFFFFu;

    if (!c) return 0;
    m = psp_gu_mesh_lookup(c);
    if (!m || m->shader != c->shader || ((m->state & 0x100u) != (c->state & 0x100u))) {
        if (!psp_gu_mesh_build(c)) return 0;
        m = psp_gu_mesh_lookup(c);
        if (!m) return 0;
    }

    /* VFPU matrix concat: W = flMATRIX[0] * flMATRIX[33], clip_mat = W * flPS2CLIPPROJ */
    psp_flmatMul(w_mat, flMATRIX[0], flMATRIX[33]);
    psp_flmatMul(clip_mat, w_mat, flPS2CLIPPROJ);

    /* Bounding-box trivial reject & near-plane check */
    if (psp_gu_mesh_bbox_reject(&clip_mat[0][0], m->bb, &near_cross)) {
        G_stats.bbox_rejected++;
        return 1;
    }
    if (near_cross) G_stats.near_clipped++;

    /* Keep GE hardware GU_CLIP_PLANES off for clip-space z < 0 */
    if (!g_exec.valid) {
        psp_gu_disable(GU_CLIP_PLANES);
        psp_gu_disable(GU_CULL_FACE);
    }

    /* Upload 3D transform matrices */
    {
        GuSetMatrixArgs ma_view  = { GU_VIEW,  &flMATRIX[33][0][0] };
        GuSetMatrixArgs ma_model = { GU_MODEL, &flMATRIX[0][0][0] };
        if (!g_exec.proj_valid || memcmp(g_exec.proj, &flPS2CLIPPROJ[0][0], sizeof(g_exec.proj)) != 0) {
            GuSetMatrixArgs ma_proj = { GU_PROJECTION, &flPS2CLIPPROJ[0][0] };
            gu_set_matrix(&ma_proj);
            memcpy(g_exec.proj, &flPS2CLIPPROJ[0][0], sizeof(g_exec.proj));
            g_exec.proj_valid = 1;
        }
        gu_set_matrix(&ma_view);
        gu_set_matrix(&ma_model);
    }

    st = c->state;
    env      = (c->shader == 48) || ((st & 0xFF000000u) == 0x01000000u);
    lit      = (!env) && ((st & 0x100u) != 0);
    matcol   = (!env) && ((st & 0x2u) != 0);
    specular = lit && ((st & 0x4u) != 0);
    texmat   = (!env) && ((st & 0x4000u) != 0);
    fog      = (!env) && ((st & 0x8000u) != 0);
    fade_on  = (!env) && ((st & 0x20000u) != 0);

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
        if (!g_exec.valid || g_exec.light_mode != 2 || g_exec.amb_abgr != amb_abgr) {
            psp_gu_ambient(amb_abgr);
            g_exec.amb_abgr = amb_abgr;
        }
        if (!g_exec.valid || g_exec.light_mode != 2 || g_exec.color_material != cm) {
            psp_gu_color_material(cm);
            g_exec.color_material = cm;
        }
        g_exec.light_mode = 2;
    } else if (matcol || env) {
        /* Unlit material-color or sphere-map: use GE ambient material with 0 lights */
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
        if (!g_exec.valid || g_exec.light_mode != 1 || g_exec.amb_abgr != 0xFFFFFFFFu) {
            psp_gu_ambient(0xFFFFFFFFu);
            g_exec.amb_abgr = 0xFFFFFFFFu;
        }
        if (!g_exec.valid || g_exec.light_mode != 1 || g_exec.color_material != 0) {
            psp_gu_color_material(0);
            g_exec.color_material = 0;
        }
        g_exec.light_mode = 1;
    } else {
        /* Unlit vertex-color (0x000): vertex GU_COLOR_8888 directly */
        if (!g_exec.valid || g_exec.light_mode != 0) {
            psp_gu_disable(GU_LIGHTING);
            g_exec.light_mode = 0;
        }
        if (fade_on) {
            uint32_t uc = floats_to_abgr((const float[4]){ 1.0f, 1.0f, 1.0f, 1.0f }, fade);
            if (!g_exec.unlit_color_valid || g_exec.unlit_color != uc) {
                psp_gu_color(uc);
                g_exec.unlit_color = uc;
                g_exec.unlit_color_valid = 1;
            }
        }
    }

    for (r_idx = 0; r_idx < m->nrange; r_idx++) {
        const PspGuMeshRange *rng = &m->ranges[r_idx];
        const unsigned char *md = NULL;
        int mi;
        GuDrawArgs da;

        for (mi = 0; mi < c->nmat && c->mat[mi] != rng->mat_id; mi++) {}
        md = ((c->flags & 2u) && mi < c->nmat) ? c->mats[mi] : flMATERIAL[rng->mat_id & 31u];

        if (lit && matcol) {
            float df[4], af[4];
            uint32_t diff_abgr, mat_amb_abgr;
            memcpy(df, md + 0x04, 16);
            memcpy(af, md + 0x24, 16);
            diff_abgr = floats_to_abgr(df, fade);
            mat_amb_abgr = floats_to_abgr(af, fade);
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
                spec_abgr = floats_to_abgr(sf, fade);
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

        bind_material_texture(c, md, texmat, env);
        g_exec.valid = 1;

        da.prim = GU_TRIANGLES;
        da.vtype = m->vtype;
        da.count = (int)rng->count;
        da.indices = m->idx_ge + rng->first_idx;
        da.vertices = m->verts_ge;
        gu_draw(&da);

        G_stats.ranges_drawn++;
        G_stats.tris_submitted += rng->count / 3u;
    }

    G_stats.draws++;
    return 1;
}
