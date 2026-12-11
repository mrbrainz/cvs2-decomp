#ifndef PSP_POOL_H
#define PSP_POOL_H
/* First-fit pool over one block of memory: 16-byte headers, neighbours merged on free (P233, PSP-1000). */
#include <stddef.h>
#include <stdint.h>
typedef struct { uint8_t *base; uint32_t size, used, peak; } PspPool;
void psp_pool_reset(PspPool *p);                /* everything free; base 16-aligned, size a multiple of 16 */
void *psp_pool_alloc(PspPool *p, size_t n);     /* 16-aligned, not cleared; NULL when there is no room */
void psp_pool_free(PspPool *p, void *q);        /* q from psp_pool_alloc on this pool */
static inline int psp_pool_owns(const PspPool *p, const void *q) {
    return p->base && (const uint8_t *)q >= p->base && (const uint8_t *)q < p->base + p->size;
}

/* psp_spare.c: user RAM that nothing else uses (switch SPARE_RAM): the unused part of the guest image and the user
   partition's memory outside newlib's heap. Unlike the volatile memory it keeps its contents over a save or sleep. */
extern int psp_spare_on;
void *psp_spare_calloc(size_t n);   /* NULL when off or full */
int psp_spare_free(void *q);        /* 1 = it was ours */
void psp_spare_stats(unsigned *used_kb, unsigned *peak_kb, unsigned *size_kb);
#endif
