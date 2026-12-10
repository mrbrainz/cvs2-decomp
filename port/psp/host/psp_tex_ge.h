/* PSP GE swizzled textures, CSM1 CLUT upload, epoch-based dirty tracking,
 * and 2 MB EDRAM partition / cache (compiled as clang o32).
 */
#ifndef PSP_TEX_GE_H
#define PSP_TEX_GE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* PSPSDK GU pixel format constants (matching <pspgu.h>) */
#ifndef GU_PSM_5650
#define GU_PSM_5650 0
#define GU_PSM_5551 1
#define GU_PSM_4444 2
#define GU_PSM_8888 3
#define GU_PSM_T4   4
#define GU_PSM_T8   5
#endif

/* PSP GE EDRAM address space */
#define PSP_GE_EDRAM_BASE     0x04000000u
#define PSP_GE_EDRAM_UNCACHED 0x44000000u
#define PSP_GE_EDRAM_SIZE     0x00200000u /* 2 MB */

#define PSP_GE_SCR_W 480
#define PSP_GE_SCR_H 272
#define PSP_GE_BUF_W 512

#define PSP_TEX_GE_MAX_TEX 512
#define PSP_TEX_GE_MAX_PAL 512

/* 2 MB EDRAM partition layout */
typedef struct {
    uint32_t draw_off;
    uint32_t disp_off;
    uint32_t depth_off;
    uint32_t tex_base;
    uint32_t tex_next;
    uint32_t tex_top;
    uint32_t mesh_base;
    uint32_t mesh_size;
    int      color16;
} PspGeEdramLayout;

/* DRAWLOG telemetry counters */
typedef struct {
    uint32_t hits;
    uint32_t misses;
    uint32_t evictions;
    uint32_t ram_fallbacks;
    uint32_t clut_uploads;
    uint64_t bytes_uploaded;
    uint32_t edram_used;
    uint32_t edram_cap;
    uint32_t epoch;
} PspGeDrawLog;

/* Epoch counter from host_tex.c (bumped on texture/palette create/lock/unlock/reload/release) */
extern unsigned port_tex_epoch;

/* Initialize 2 MB EDRAM partition and reset texture/CLUT caches.
 * color16: 0 = GU_PSM_8888 (32-bit), 1 = GU_PSM_5650 (16-bit).
 * mesh_pool_kb: top-of-VRAM static mesh vertex/index pool size in KB (e.g. 256). */
void psp_tex_ge_init(int color16, uint32_t mesh_pool_kb);
void psp_tex_ge_shutdown(void);
void psp_tex_ge_get_layout(PspGeEdramLayout *out);

/* Configure GU draw/disp/depth buffers from the active EDRAM layout. */
void psp_tex_ge_configure_buffers(void);

/* GE 16x8-byte swizzle helpers for GU_PSM_T4, GU_PSM_T8, GU_PSM_5551, GU_PSM_8888. */
int      psp_tex_ge_psm_row_bytes(int width, int psm);
int  psp_tex_ge_tbw(int width, int psm);
void psp_tex_ge_set_sync(void (*sync)(void)); /* drains the GE list, then calls psp_tex_ge_synced */
void psp_tex_ge_synced(void);
/* One moves whenever a slot's GE address or CLUT may have changed: all slots, one texture, one palette. */
extern uint32_t psp_tex_ge_gen, psp_tex_ge_tgen[PSP_TEX_GE_MAX_TEX], psp_tex_ge_pgen[PSP_TEX_GE_MAX_PAL];
void psp_tex_ge_touch(int tex_slot, int pal_slot); /* both are read by the next draw */
int  psp_tex_ge_holds(int slot, const void *src_pix, int width, int height, int psm);
void psp_tex_ge_rekey(int slot, const void *src_pix);
int      psp_tex_ge_can_swizzle(int width, int height, int psm);
uint32_t psp_tex_ge_swizzle(const void *src, void *dst, int width, int height, int psm);
uint32_t psp_tex_ge_unswizzle(const void *src, void *dst, int width, int height, int psm);

/* PS2 0x00..0x80 -> 0x00..0xFF alpha expansion and T8 CSM1 bit-3/4 index swap. */
uint8_t  psp_tex_ge_alpha_expand(uint8_t ps2_alpha);
unsigned psp_tex_ge_csm1_swap(unsigned idx);

/* Convert a PS2-order RGBA8888 palette to 16-byte-aligned GE CLUT (with dcache writeback). */
void psp_tex_ge_convert_clut(const uint32_t *src_clut, uint32_t *dst_clut_16aligned,
                             int ncolors, int csm1_swap);
void psp_tex_ge_upload_clut(const uint32_t *ge_clut_16aligned, int ncolors);

/* Epoch-keyed texture & palette bind/cache operations.
 * dirty_flag: non-zero if the caller's handle is marked dirty (e.g. FLTexture.dirty).
 * write_edram: non-zero to upload to EDRAM (0x44000000 + off); 0 for dry-run partition accounting.
 * Returns the GE texture pointer (0x04000000 + off in EDRAM, or swizzled RAM fallback). */
const void *psp_tex_ge_bind_tex(int slot, const void *src_pix, int width, int height,
                                int psm, int dirty_flag, int write_edram, int *out_swizzled);

/* Convert (if needed on epoch/dirty) and return 16-byte-aligned GE CLUT pointer.
 * If do_gu_load != 0, also issues sceGuClutMode + sceGuClutLoad. */
const uint32_t *psp_tex_ge_bind_pal(int slot, const uint32_t *src_clut, int ncolors,
                                    int is_t8, int dirty_flag, int do_gu_load);

void psp_tex_ge_invalidate_tex(int slot);
void psp_tex_ge_invalidate_pal(int slot);
void psp_tex_ge_invalidate_all(void);
void psp_tex_ge_drop_pool(void);   /* P233: before the volatile pool is given back */

/* End-of-frame cache retention check:
 * Retains a full EDRAM cache across frames while >= 50% of allocated bytes were used
 * in the current epoch; otherwise evicts all entries and resets tex_next = tex_base. */
void psp_tex_ge_frame_end(int force_drop);

void psp_tex_ge_get_drawlog(PspGeDrawLog *out);
void psp_tex_ge_reset_drawlog(void);
int  psp_tex_ge_format_drawlog(char *buf, size_t cap);

#ifdef __cplusplus
}
#endif

#endif /* PSP_TEX_GE_H */
