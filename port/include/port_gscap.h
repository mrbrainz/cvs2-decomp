/* GS draw capture format (P23): one frame of GS primitives with decoded textures, written by the recomp GS
 * backend (CVS2_GS_CAPTURE, until P202 removed the recomp; existing captures still replay) and replayed through the
 * renderer HAL (port/include/port_hal.h) by port/tools/hal_replay.c.
 *
 * File: "CVS2GSC1", then records, each a u32 tag followed by its payload (little-endian, packed as declared):
 *   'TEXR' PortGsCapTex + w*h RGBA8 texels (already TEXA/CLUT-decoded, the GS's own alpha 0..0x80 range)
 *   'DRAW' PortGsCapDraw
 *   'BASE' PortGsCapBase + w*h RGBA8: the draw target's contents before the first draw (movie frames and other
 *          image transfers land here without draws); written once, before the first DRAW
 *   'POST' PortGsCapBase + w*h RGBA8: the same target after the frame, as the GS backend rendered it (reference)
 *   'FLIP' PortGsCapFlip (end of the captured frame)
 */
#ifndef PORT_GSCAP_H
#define PORT_GSCAP_H

#include <stdint.h>

#define PORT_GSCAP_MAGIC "CVS2GSC1"
#define PORT_GSCAP_TAG(a, b, c, d) ((uint32_t)(a) | ((uint32_t)(b) << 8) | ((uint32_t)(c) << 16) | ((uint32_t)(d) << 24))
#define PORT_GSCAP_TEX  PORT_GSCAP_TAG('T', 'E', 'X', 'R')
#define PORT_GSCAP_DRAW PORT_GSCAP_TAG('D', 'R', 'A', 'W')
#define PORT_GSCAP_BASE PORT_GSCAP_TAG('B', 'A', 'S', 'E')
#define PORT_GSCAP_POST PORT_GSCAP_TAG('P', 'O', 'S', 'T')
#define PORT_GSCAP_FLIP PORT_GSCAP_TAG('F', 'L', 'I', 'P')

#pragma pack(push, 1)
typedef struct PortGsCapTex {
    uint32_t id;          /* 1-based, referenced by PortGsCapDraw.tex */
    uint16_t w, h;
} PortGsCapTex;

typedef struct PortGsCapVtx {
    float x, y;           /* GS window coordinates minus XYOFFSET, in pixels */
    float z;              /* raw GS Z */
    float s, t, q;        /* STQ (fst = 0) */
    float u, v;           /* texel coordinates (fst = 1), already divided by 16 */
    uint8_t r, g, b, a;
    uint8_t fog, pad[3];
} PortGsCapVtx;

typedef struct PortGsCapDraw {
    uint8_t prim;         /* GS PRIM type: 0 point .. 6 sprite */
    uint8_t flags;        /* bit0 tme, 1 abe, 2 fst, 3 iip, 4 fge, 5 tcc, 6 linear filter */
    uint8_t tfx, nvtx;
    uint32_t tex;         /* 0 = untextured */
    uint16_t tw, th;      /* GS texture size (textureWidth/Height) */
    uint32_t fbp, fbw, fpsm, fbmsk;
    uint32_t zbp, zpsm, zmsk;
    uint16_t sx0, sx1, sy0, sy1;  /* scissor, inclusive */
    uint64_t alpha, test, clamp;
    uint32_t pabe, fba;
    PortGsCapVtx v[3];
} PortGsCapDraw;

typedef struct PortGsCapBase {
    uint32_t fbp, fbw, psm;
    uint16_t w, h;
} PortGsCapBase;

typedef struct PortGsCapFlip {
    uint64_t flip;
    uint32_t draws, textures;
} PortGsCapFlip;
#pragma pack(pop)

#endif
