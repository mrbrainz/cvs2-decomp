/* GS draw record (port_gscap.h) -> renderer HAL state and vertices (P23 replay rules), shared by
 * port/tools/hal_replay.c and the recomp GS GPU backend (port/recomp/gs_gpu.cpp, P104). */
#ifndef PORT_GSCAP_HAL_H
#define PORT_GSCAP_HAL_H

#include "port_gscap.h"
#include "port_hal.h"
#include "port_hal_rtz.h"

#include <stdbool.h>
#include <string.h>

static inline double port_gscap_zrange(uint32_t zpsm) {
    switch (zpsm & 0xF) { case 0: return 4294967296.0; case 1: return 16777216.0; default: return 65536.0; }
}

/* GS draw record -> HAL state + vertices, with `texture` the HAL handle of the draw's decoded texture (0 when the
 * draw is untextured). `fogcol` is the GS FOGCOL as 0x00BBGGRR (the capture file has none: 0). Returns the vertex
 * count written (0: skipped, points and lines). */
static inline uint32_t port_gscap_to_hal(const PortGsCapDraw *d, uint32_t texture, uint32_t fogcol, PortHalState *st,
                                         PortHalVertex *v, PortHalPrim *prim) {
    memset(st, 0, sizeof *st);
    st->rules = 1;   /* GS draw: GS rounding rules */
    st->texture = (d->flags & 1) ? texture : 0;
    st->tfx = d->tfx; st->tcc = (d->flags >> 5) & 1; st->linear = (d->flags >> 6) & 1;
    port_hal_decode_clamp(d->clamp, st);
    port_hal_decode_alpha(d->alpha, (d->flags & 2) != 0, st);
    port_hal_decode_test(d->test, st);
    st->zwrite = d->zmsk ? 0 : 1;
    if (st->ztst == PORT_HAL_Z_ALWAYS && !(d->test & 0x10000)) st->zwrite = 0;  /* ZTE off: GS writes no Z */
    st->colour_mask = d->fbmsk;
    st->sx0 = (int16_t)d->sx0; st->sx1 = (int16_t)d->sx1; st->sy0 = (int16_t)d->sy0; st->sy1 = (int16_t)d->sy1;
    const double zr = port_gscap_zrange(d->zpsm);
    st->zfmt = (uint8_t)((d->zpsm & 0xF) > 2 ? 2 : (d->zpsm & 0xF));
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
            /* as the CPU raster: s / q rounded toward zero, q of magnitude <= 1e-8 taken as 1 (gs_raster.cpp fabsQ) */
            const float q = fabsf(s->q) > 1.0e-8f ? s->q : 1.0f;
            o->u = port_rtz_hw('/', s->s, q); o->v = port_rtz_hw('/', s->t, q); o->q = 1;
            st->texel_floor = 1;
        } else {
            o->u = s->s; o->v = s->t; o->q = s->q;
        }
        const PortGsCapVtx *c = flat ? &d->v[n - 1] : s;
        o->r = c->r; o->g = c->g; o->b = c->b; o->a = c->a; o->fog = 255; o->pad[0] = o->pad[1] = o->pad[2] = 0;
    }
    st->perspective = (!fst && *prim == PORT_HAL_TRIANGLES) ? 1 : 0;
    /* PRIM FGE: the GS fogs every pixel and F = 255 is not an identity ((255 * C) >> 8). */
    if (d->flags & 16) {
        st->fog = 1;
        st->fog_r = (uint8_t)fogcol; st->fog_g = (uint8_t)(fogcol >> 8); st->fog_b = (uint8_t)(fogcol >> 16);
        for (int i = 0; i < n; i++) v[i].fog = d->v[i].fog;
    }
    return (uint32_t)n;
}

#endif
