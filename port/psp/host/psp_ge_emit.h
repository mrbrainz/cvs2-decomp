/* GE command words written straight into libgu's open list (clang o32).
 *
 * One libgu call costs several I-cache lines for one or two words; the 3D and
 * sprite paths make thousands a frame, so they write the words themselves
 * (P180). libgu keeps its own write pointer, which these move along, so both
 * ways mix freely. The encodings are sceGu*'s. */
#ifndef PSP_GE_EMIT_H
#define PSP_GE_EMIT_H
#include <stdint.h>
#include <string.h>

extern uint32_t **psp_gu_curp;   /* libgu's write pointer (set by psp_gu_start) */
extern int        psp_gu_draws;  /* draws since the GE was last told of new words */
void psp_gu_kick(void);

#define GE_STALL_EVERY 16
#define GE_W(cmd, v) (((uint32_t)(cmd) << 24) | ((uint32_t)(v) & 0xFFFFFFu))
#define GE_BASE(a)   GE_W(0x10, ((uint32_t)(uintptr_t)(a) >> 8) & 0xF0000u)

static inline uint32_t ge_bits(float f) { uint32_t u; __builtin_memcpy(&u, &f, 4); return u; }
#define GE_F(cmd, f) (((uint32_t)(cmd) << 24) | (ge_bits(f) >> 8))

/* a 4x3 (model 0x3A, view 0x3C, texture 0x40) matrix */
static inline uint32_t *ge_mat43(uint32_t *p, unsigned cmd, const float *m)
{
    int r;
    *p++ = GE_W(cmd, 0);
    for (r = 0; r < 4; r++, m += 4) {
        *p++ = GE_F(cmd + 1, m[0]);
        *p++ = GE_F(cmd + 1, m[1]);
        *p++ = GE_F(cmd + 1, m[2]);
    }
    return p;
}

/* sceGuDrawArray; the caller stores *psp_gu_curp, then calls ge_drawn */
static inline uint32_t *ge_draw(uint32_t *p, int prim, int vtype, unsigned count, const void *idx, const void *vtx)
{
    *p++ = GE_W(0x12, vtype);
    if (idx) {
        *p++ = GE_BASE(idx);
        *p++ = GE_W(0x02, (uintptr_t)idx);
    }
    *p++ = GE_BASE(vtx);
    *p++ = GE_W(0x01, (uintptr_t)vtx);
    *p++ = GE_W(0x04, ((uint32_t)prim << 16) | count);
    return p;
}

static inline void ge_drawn(void)
{
    if (++psp_gu_draws >= GE_STALL_EVERY) psp_gu_kick();
}

#endif
