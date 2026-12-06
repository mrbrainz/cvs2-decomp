/* Standalone o32 test suite for P20 Hardware-T&L Clay 3D pipeline. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "claytest.h"
#include "psp_gu_mesh.h"
#include "psp_gu_3d_eabi.h"
#include "psp_gu_2d_eabi.h"
#include "psp_gu_shim.h"
#include "psp_tex_ge.h"
#include "psp_math_vfpu.h"
#include "port_gfx.h"
#include "port_motion.h"

int flCreateInitMotionSetHandle(FLMotionDesc *desc);
int flReleaseInitMotionSetHandle(int h);
int flGetHierarchyNum(int h);
int flGetHierarchy(FLHierNode *nodes, int h);

/* --------------------------------------------------------------------------
 * Minimal flib globals + stubs for standalone PRX test
 * -------------------------------------------------------------------------- */
PSP_FMATRIX flMATRIX[35];
PSP_FMATRIX flPS2CLIPPROJ;
unsigned flAmbient = 0x00404040u;
unsigned flFadeColor = 0x80FFFFFFu;
unsigned flFogColor = 0x00203040u;
float flFogStart = 1.0f;
float flFogEnd = 100.0f;
unsigned char flMATERIAL[32][0x4C];
unsigned char flLIGHT[3][0x5C];
FLTexture flTexture[FL_TEXTURE_MAX];
FLTexture flPalette[FL_TEXTURE_MAX];
unsigned port_tex_epoch = 1;

static void *sys_handles[64];
int flPS2GetSystemMemoryHandle(int size, int type)
{
    int i;
    (void)type;
    for (i = 1; i < 64; i++) {
        if (!sys_handles[i]) {
            sys_handles[i] = calloc(1, (size_t)size);
            return sys_handles[i] ? i : 0;
        }
    }
    return 0;
}
void *flPS2GetSystemBuffAdrs(int h)
{
    return (h > 0 && h < 64) ? sys_handles[h] : NULL;
}
int flPS2ReleaseSystemMemory(int h)
{
    if (h > 0 && h < 64 && sys_handles[h]) {
        free(sys_handles[h]);
        sys_handles[h] = NULL;
    }
    return 1;
}
void *port_texture_pixels(unsigned h)
{
    return (h >= 1 && h <= FL_TEXTURE_MAX) ? flTexture[h - 1].lockptr : NULL;
}

void flmatInit(float m[4][4])
{
    memset(m, 0, 64);
    m[0][0] = m[1][1] = m[2][2] = m[3][3] = 1.0f;
}
void flmatMul(float d[4][4], float a[4][4], float b[4][4])
{
    psp_flmatMul(d, a, b);
}
void flmatRotXYZ33(float m[4][4], float x, float y, float z)
{
    float cx = cosf(x), sx = sinf(x), cy = cosf(y), sy = sinf(y), cz = cosf(z), sz = sinf(z);
    m[0][0] = cy * cz;                  m[0][1] = cy * sz;                  m[0][2] = -sy;
    m[1][0] = sx * sy * cz - cx * sz;   m[1][1] = sx * sy * sz + cx * cz;   m[1][2] = sx * cy;
    m[2][0] = cx * sy * cz + sx * sz;   m[2][1] = cx * sy * sz - sx * cz;   m[2][2] = cx * cy;
}

/* --------------------------------------------------------------------------
 * Display list & test fixtures
 * -------------------------------------------------------------------------- */
static unsigned int __attribute__((aligned(16))) gu_list[65536];
static uint32_t __attribute__((aligned(16))) test_tex_px[32 * 32];

typedef struct {
    float x, y, z;
    float nx, ny, nz;
    uint32_t col;
    float u, v;
} ClaySrcVtx35; /* 0x24 bytes */

static void setup_mat_rgba(int id, float r, float g, float b, float a, uint32_t tex_h, int pow_val)
{
    unsigned char *m = flMATERIAL[id];
    float d[4] = { r, g, b, a };
    float s[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
    float am[4] = { r * 0.5f, g * 0.5f, b * 0.5f, a };
    memset(m, 0, 0x4C);
    memcpy(m + 0x04, d, 16);
    memcpy(m + 0x14, s, 16);
    memcpy(m + 0x24, am, 16);
    memcpy(m + 0x44, &tex_h, 4);
    memcpy(m + 0x48, &pow_val, 4);
}

static void setup_light0(float dx, float dy, float dz, float r, float g, float b)
{
    float d[4] = { r, g, b, 1.0f };
    float s[4] = { 0.8f, 0.8f, 0.8f, 1.0f };
    float a[4] = { 0.1f, 0.1f, 0.1f, 1.0f };
    float dir[3] = { dx, dy, dz };
    memset(flLIGHT, 0, sizeof flLIGHT);
    memcpy(flLIGHT[0] + 0x04, d, 16);
    memcpy(flLIGHT[0] + 0x14, s, 16);
    memcpy(flLIGHT[0] + 0x24, a, 16);
    memcpy(flLIGHT[0] + 0x34, dir, 12);
}

static void setup_persp(float m[4][4], float fov_y_rad, float aspect, float zn, float zf)
{
    float f = 1.0f / tanf(fov_y_rad * 0.5f);
    memset(m, 0, 64);
    m[0][0] = f / aspect;
    m[1][1] = f;
    m[2][2] = (zf + zn) / (zn - zf);
    m[2][3] = -1.0f;
    m[3][2] = (2.0f * zf * zn) / (zn - zf);
}

static void make_quad_clay(FLClay *c, ClaySrcVtx35 *verts, uint16_t *prims,
                           uint32_t state, int shader, uint32_t kind, int multi_mat)
{
    memset(c, 0, sizeof *c);
    c->flags = 0;
    c->type = 0x21000u | (multi_mat ? 0x400000u : 0u);
    c->kind = kind;
    c->state = state;
    c->shader = shader;
    c->nmat = multi_mat ? 2 : 1;
    c->mat[0] = 0;
    c->mat[1] = 1;

    verts[0] = (ClaySrcVtx35){ -1.0f, -1.0f, -5.0f, 0.0f, 0.0f, 1.0f, 0xFFFF4040u, 0.0f, 0.0f };
    verts[1] = (ClaySrcVtx35){  1.0f, -1.0f, -5.0f, 0.0f, 0.0f, 1.0f, 0xFF40FF40u, 1.0f, 0.0f };
    verts[2] = (ClaySrcVtx35){ -1.0f,  1.0f, -5.0f, 0.0f, 0.0f, 1.0f, 0xFF4040FFu, 0.0f, 1.0f };
    verts[3] = (ClaySrcVtx35){  1.0f,  1.0f, -5.0f, 0.0f, 0.0f, 1.0f, 0xFFFFFFFFu, 1.0f, 1.0f };

    c->ml.type = c->type;
    c->ml.kind = kind;
    c->ml.nvert = 4;
    c->ml.verts = verts;
    c->ml.vbytes = 4 * sizeof(ClaySrcVtx35);

    if (multi_mat) {
        /* 4 strips: mat 0, mat 0 (should merge!), mat 1, mat 0 -> 3 ranges */
        int idx = 0;
        prims[idx++] = 4; prims[idx++] = 0; prims[idx++] = 0; prims[idx++] = 1; prims[idx++] = 2; prims[idx++] = 3;
        prims[idx++] = 4; prims[idx++] = 0; prims[idx++] = 0; prims[idx++] = 1; prims[idx++] = 2; prims[idx++] = 3;
        prims[idx++] = 4; prims[idx++] = 1; prims[idx++] = 0; prims[idx++] = 1; prims[idx++] = 2; prims[idx++] = 3;
        prims[idx++] = 4; prims[idx++] = 0; prims[idx++] = 0; prims[idx++] = 1; prims[idx++] = 2; prims[idx++] = 3;
        c->ml.nprim = 4;
        c->ml.prims = prims;
        c->ml.pbytes = idx * 2;
    } else {
        prims[0] = 4; prims[1] = 0; prims[2] = 1; prims[3] = 2; prims[4] = 3;
        c->ml.nprim = 1;
        c->ml.prims = prims;
        c->ml.pbytes = 10;
    }
}

int run_clay_tests(void)
{
    int fails = 0;
    int i;
    PspGeEdramLayout layout;
    PspGuMeshStats st;
    FLClay c_unlit, c_lit, c_merge, c_big;
    ClaySrcVtx35 verts[4];
    uint16_t prims[32];

    /* 1. Initialize EDRAM (256 KB static mesh pool) & GU */
    psp_tex_ge_init(0, 256);
    psp_tex_ge_get_layout(&layout);
    psp_gu_init();
    psp_gu_mesh_init();

    {
        int ok = (layout.mesh_size == 256u * 1024u) && (layout.mesh_base == PSP_GE_EDRAM_SIZE - 256u * 1024u);
        CtReportArgs ra = { "edram_256k_mesh_pool", ok, "base=0x%X size=%u", (unsigned)layout.mesh_base, (unsigned)layout.mesh_size, 0, 0 };
        ct_report_fmt(&ra);
        if (!ok) fails++;
    }

    /* Setup 32x32 checkerboard texture in slot 1 */
    for (i = 0; i < 32 * 32; i++) {
        int x = i & 31, y = i >> 5;
        test_tex_px[i] = ((x ^ y) & 4) ? 0xFFFFFFFFu : 0xFF4080C0u;
    }
    memset(&flTexture[0], 0, sizeof flTexture[0]);
    flTexture[0].flags = 1;
    flTexture[0].width = 32;
    flTexture[0].height = 32;
    flTexture[0].psm = 0; /* GS CT32 -> GU_PSM_8888 */
    flTexture[0].dirty = 1;
    flTexture[0].lockptr = test_tex_px;

    setup_mat_rgba(0, 1.0f, 0.8f, 0.6f, 1.0f, 1u, 16);
    setup_mat_rgba(1, 0.5f, 0.9f, 1.0f, 1.0f, 1u, 8);
    setup_light0(0.0f, -0.5f, -1.0f, 1.0f, 0.9f, 0.8f);

    flmatInit(flMATRIX[0]);
    flmatInit(flMATRIX[1]);
    flmatInit(flMATRIX[33]);
    setup_persp(flPS2CLIPPROJ, 1.04719755f, 16.0f / 9.0f, 0.5f, 100.0f);

    /* 2. Static unlit mesh build -> EDRAM pool + compact vertex format */
    make_quad_clay(&c_unlit, verts, prims, 0x000u, 11, FL_CLAY_KIND_ST, 0);
    {
        int ok = psp_gu_mesh_build(&c_unlit);
        const PspGuMesh *m = psp_gu_mesh_lookup(&c_unlit);
        ok = ok && m && m->in_edram && !m->has_normals &&
             ((uintptr_t)m->verts_ge >= PSP_GE_EDRAM_BASE) &&
             ((uintptr_t)m->idx_ge >= PSP_GE_EDRAM_BASE);
        CtReportArgs ra = { "static_unlit_edram_cache", ok, "in_edram=%u vtype=0x%X", (unsigned)(m ? m->in_edram : 0), (unsigned)(m ? m->vtype : 0), 0, 0 };
        ct_report_fmt(&ra);
        if (!ok) fails++;
    }

    /* 3. Contiguous same-material strip merging */
    make_quad_clay(&c_merge, verts, prims, 0x002u, 13, FL_CLAY_KIND_ST, 1);
    {
        int ok = psp_gu_mesh_build(&c_merge);
        const PspGuMesh *m = psp_gu_mesh_lookup(&c_merge);
        ok = ok && m && m->nrange == 3 && m->ranges[0].mat_id == 0 && m->ranges[0].count == 12 &&
             m->ranges[1].mat_id == 1 && m->ranges[1].count == 6 &&
             m->ranges[2].mat_id == 0 && m->ranges[2].count == 6;
        CtReportArgs ra = { "contiguous_material_strip_merge", ok, "ranges=%u r0=%u r1=%u r2=%u",
                            m ? m->nrange : 0,
                            m && m->nrange > 0 ? m->ranges[0].count : 0,
                            m && m->nrange > 1 ? m->ranges[1].count : 0,
                            m && m->nrange > 2 ? m->ranges[2].count : 0 };
        ct_report_fmt(&ra);
        if (!ok) fails++;
    }

    /* 4. Lit mesh build -> RAM fallback + normal vertex format */
    make_quad_clay(&c_lit, verts, prims, 0x102u, 0, FL_CLAY_KIND_ST, 0);
    {
        int ok = psp_gu_mesh_build(&c_lit);
        const PspGuMesh *m = psp_gu_mesh_lookup(&c_lit);
        ok = ok && m && !m->in_edram && m->has_normals && (m->vtype & GU_NORMAL_32BITF);
        CtReportArgs ra = { "lit_mesh_ram_fallback", ok, "in_edram=%u normals=%u", (unsigned)(m ? m->in_edram : 0), (unsigned)(m ? m->has_normals : 0), 0, 0 };
        ct_report_fmt(&ra);
        if (!ok) fails++;
    }

    /* 5. EDRAM pool exhaustion -> automatic RAM fallback */
    {
        /* Create a large unlit mesh (>256 KB) to force RAM fallback */
        int nbig = 12000; /* 12000 * 24 = 288 KB > 256 KB */
        ClaySrcVtx35 *bverts = (ClaySrcVtx35 *)calloc((size_t)nbig, sizeof *bverts);
        uint16_t *bprims = (uint16_t *)calloc(4, sizeof(uint16_t));
        int ok = 0;
        if (bverts && bprims) {
            bprims[0] = 3; bprims[1] = 0; bprims[2] = 1; bprims[3] = 2;
            memset(&c_big, 0, sizeof c_big);
            c_big.type = 0x21000u;
            c_big.kind = FL_CLAY_KIND_ST;
            c_big.state = 0x000u;
            c_big.shader = 11;
            c_big.ml.type = c_big.type;
            c_big.ml.kind = FL_CLAY_KIND_ST;
            c_big.ml.nvert = nbig;
            c_big.ml.verts = bverts;
            c_big.ml.vbytes = nbig * (int)sizeof *bverts;
            c_big.ml.nprim = 1;
            c_big.ml.prims = bprims;
            c_big.ml.pbytes = 8;
            if (psp_gu_mesh_build(&c_big)) {
                const PspGuMesh *m = psp_gu_mesh_lookup(&c_big);
                ok = m && !m->in_edram && m->verts_ram != NULL;
            }
        }
        ct_report("edram_overflow_ram_fallback", ok, "");
        if (!ok) fails++;
        psp_gu_mesh_release(&c_big);
        free(bverts);
        free(bprims);
    }

    /* 6. VFPU bbox trivial reject & near-plane check */
    {
        PSP_FMATRIX cm;
        const PspGuMesh *m = psp_gu_mesh_lookup(&c_unlit);
        int near_cross = 0;
        int rej_in, rej_out, rej_near;
        float bb_out[6]  = { 100.0f, 100.0f, -5.0f, 102.0f, 102.0f, -4.0f };
        float bb_near[6] = { -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f }; /* crosses z=0 / near plane */

        psp_flmatMul(cm, flMATRIX[0], flPS2CLIPPROJ);
        rej_in   = psp_gu_mesh_bbox_reject(&cm[0][0], m->bb, &near_cross);
        rej_out  = psp_gu_mesh_bbox_reject(&cm[0][0], bb_out, &near_cross);
        rej_near = psp_gu_mesh_bbox_reject(&cm[0][0], bb_near, &near_cross);
        {
            int ok = (!rej_in) && rej_out && (!rej_near) && near_cross;
            CtReportArgs ra = { "vfpu_bbox_reject_and_near_plane", ok, "in=%u out=%u near=%u/%u",
                                (unsigned)rej_in, (unsigned)rej_out, (unsigned)rej_near, (unsigned)near_cross };
            ct_report_fmt(&ra);
            if (!ok) fails++;
        }
    }

    /* 7. host_motion hierarchy compatibility */
    {
        unsigned char set_buf[0x10 + 2 * 0x40];
        FLMotionSet *set = (FLMotionSet *)set_buf;
        FLMotionRec *rec = (FLMotionRec *)(set_buf + 0x10);
        FLMotionDesc desc;
        FLHierNode nodes[2];
        int mh, ok = 0;

        memset(set_buf, 0, sizeof set_buf);
        set->size = sizeof set_buf;
        set->count = 2;
        rec[0].mesh = 1; rec[0].child = 1; rec[0].sibling = -1;
        rec[0].trans[0] = 0.5f;
        rec[1].mesh = 2; rec[1].child = -1; rec[1].sibling = -1;
        rec[1].trans[1] = -0.5f;
        desc.data = set;
        mh = flCreateInitMotionSetHandle(&desc);
        if (mh > 0 && flGetHierarchyNum(mh) == 2 && flGetHierarchy(nodes, mh)) {
            ok = (fabsf(nodes[1].world[3][0] - 0.5f) < 1e-4f) &&
                 (fabsf(nodes[1].world[3][1] + 0.5f) < 1e-4f);
            memcpy(flMATRIX[0], nodes[1].world, sizeof(PSP_FMATRIX));
        }
        flReleaseInitMotionSetHandle(mh);
        ct_report("host_motion_hierarchy_compat", ok, "");
        if (!ok) fails++;
    }

    /* 8. Live sceGu 3D draw submission across all NormalModel/NormalModel2 shader families */
    {
        static const struct {
            const char *name;
            uint32_t state;
            int shader;
            uint32_t kind;
        } families[] = {
            { "0x102_lit_matcol",      0x00000102u,  0, FL_CLAY_KIND_ST },
            { "0x100_lit_vtxcol",      0x00000100u,  7, FL_CLAY_KIND_ST },
            { "0x002_unlit_matcol",    0x00000002u, 13, FL_CLAY_KIND_ST },
            { "0x000_unlit_vtxcol",    0x00000000u, 11, FL_CLAY_KIND_ST },
            { "0x20102_fade",          0x00020102u,  3, FL_CLAY_KIND_ST },
            { "0x08102_fog",           0x00008102u, 20, FL_CLAY_KIND_ST },
            { "0x04102_texmat",        0x00004102u, 28, FL_CLAY_KIND_ST },
            { "0x00142_clipper",       0x00000142u, 19, FL_CLAY_KIND_ST },
            { "0x00106_specular",      0x00000106u,  5, FL_CLAY_KIND_ST },
            { "0x1000000_spheremap",   0x01000000u, 48, 0x25u },
            { "0x002_kind25_untex",    0x00000002u, 14, 0x25u },
        };
        int nf = (int)(sizeof families / sizeof families[0]);
        int all_ok = 1;

        psp_gu_start(GU_DIRECT, (void *)((uintptr_t)gu_list | 0x40000000u));
        psp_tex_ge_configure_buffers();
        psp_gu_offset(2048 - (480 / 2), 2048 - (272 / 2));
        psp_gu_viewport(2048, 2048, 480, 272);
        psp_gu_depth_range(65535, 0);
        psp_gu_scissor(0, 0, 480, 272);
        psp_gu_enable(GU_SCISSOR_TEST);
        psp_gu_enable(GU_DEPTH_TEST);
        psp_gu_depth_func(GU_GEQUAL);
        psp_gu_clear_color(0xFF201010u);
        psp_gu_clear_depth(0);
        psp_gu_clear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);

        for (i = 0; i < nf; i++) {
            FLClay fc;
            make_quad_clay(&fc, verts, prims, families[i].state, families[i].shader, families[i].kind, 0);
            if (!psp_gu_mesh_execute(&fc)) {
                all_ok = 0;
            }
            psp_gu_mesh_release(&fc);
        }

        /* Also draw our merged-range clay and trivially-rejected clay */
        if (!psp_gu_mesh_execute(&c_merge)) all_ok = 0;
        flMATRIX[0][3][0] = 500.0f; /* move off-screen to trigger bbox trivial reject */
        if (!psp_gu_mesh_execute(&c_unlit)) all_ok = 0;
        flmatInit(flMATRIX[0]);

        psp_gu_finish();
        psp_gu_sync(0, 0);
        psp_gu_swap_buffers();

        psp_gu_mesh_stats(&st);
        all_ok = all_ok && (st.draws == (uint32_t)(nf + 1)) && (st.bbox_rejected == 1) && (st.tris_submitted > 0);
        {
            CtReportArgs ra = { "live_scegu_all_shader_families", all_ok, "draws=%u tris=%u rej=%u edram=%u",
                                st.draws, st.tris_submitted, st.bbox_rejected, st.edram_hits };
            ct_report_fmt(&ra);
        }
        if (!all_ok) fails++;
    }

    psp_gu_mesh_release(&c_unlit);
    psp_gu_mesh_release(&c_merge);
    psp_gu_mesh_release(&c_lit);
    psp_gu_mesh_shutdown();
    psp_gu_term();
    psp_tex_ge_shutdown();

    return fails;
}
