/* PSP Hardware-T&L 3D Clay / Model pipeline on sceGu and VFPU (clang o32, P20).
 *
 * Converts FLClay / FLMLClay triangle strips into indexed GE vertex buffers,
 * merges contiguous same-material strip ranges, caches static unlit stage
 * meshes in the top-of-EDRAM 256 KB mesh pool (with RAM + dcache writeback
 * fallback), and executes NormalModel / NormalModel2 shader families via
 * VFPU matrix math, bbox trivial-reject, and sceGu 3D draw calls.
 */
#ifndef PSP_GU_MESH_H
#define PSP_GU_MESH_H

#include <stdint.h>
#include "port_gfx.h"

#ifdef __cplusplus
extern "C" {
#endif

/* GE vertex formats (Texture, Color, [Normal], Position) */
typedef struct {
    float    u, v;
    uint32_t c;
    float    x, y, z;
} PspGuVtxUnlit; /* 24 bytes: GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_VERTEX_32BITF */

typedef struct {
    float    u, v;
    uint32_t c;
    float    nx, ny, nz;
    float    x, y, z;
} PspGuVtxLit;   /* 36 bytes: GU_TEXTURE_32BITF | GU_COLOR_8888 | GU_NORMAL_32BITF | GU_VERTEX_32BITF */

typedef struct {
    uint32_t first_idx;
    uint32_t count;
    uint8_t  mat_id;
    uint8_t  nw;          /* words in w; 0 = none */
    uint32_t th, gen;     /* texture handle and slot_gen() w was made for */
    uint32_t w[10];       /* GE words that select the texture and its CLUT */
} PspGuMeshRange;

typedef struct {
    const FLClay   *clay;
    int             shader;
    uint32_t        state;
    int             lit;
    int             has_normals;
    int             in_edram;
    uint32_t        edram_off;
    uint32_t        edram_bytes;
    int             vtype;
    uint32_t        nverts;
    uint32_t        nidx;
    uint32_t        ntri;
    uint32_t        nrange;
    const void     *verts_ge;
    const uint16_t *idx_ge;
    void           *verts_ram;
    uint16_t       *idx_ram;
    PspGuMeshRange *ranges;
    float           bb[6]; /* minx, miny, minz, maxx, maxy, maxz */
} PspGuMesh;

typedef struct {
    uint32_t meshes_built;
    uint32_t meshes_live;
    uint32_t edram_hits;
    uint32_t ram_fallbacks;
    uint32_t edram_used;
    uint32_t edram_cap;
    uint32_t draws;
    uint32_t ranges_drawn;
    uint32_t tris_submitted;
    uint32_t bbox_rejected;
    uint32_t near_clipped;
} PspGuMeshStats;

void psp_gu_mesh_init(void);
void psp_gu_mesh_shutdown(void);
void psp_gu_mesh_invalidate_state(void);

/* GE projection (row-major, v * M); NULL = flPS2CLIPPROJ (tests) */
void psp_gu_mesh_set_projection(const float proj[16]);
void psp_gu_mesh_set_sampler(int linear, int repeat);

int  psp_gu_mesh_build(FLClay *c);
void psp_gu_mesh_release(FLClay *c);
int  psp_gu_mesh_execute(FLClay *c);
/* Set: models' vertices (virtual 640x448 columns and rows) are moved by it, on the CPU (menu panels in 16:9). */
extern void (*psp_gu_mesh_warp)(float *x, float *y);

void psp_gu_mesh_stats(PspGuMeshStats *out);
const PspGuMesh *psp_gu_mesh_lookup(const FLClay *c);

/* Exposed for unit/integration testing */
int  psp_gu_mesh_bbox_reject(const float clip_mat[16], const float bb[6], int *out_near_cross);

#ifdef __cplusplus
}
#endif

#endif /* PSP_GU_MESH_H */
