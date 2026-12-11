/* Spare user RAM for the game's system memory handles on the PSP-1000 (P233; switch SPARE_RAM).
 *
 * Two regions that otherwise sit unused: the widest hole between the symbols the port uses in port_guest_image
 * (psp_build.py emits port_guest_gap; it is the PS2's flPS2Clay and the SDK data around it, 436 KB), and part of
 * the 1 MB of the user partition left outside newlib's heap (660 KB free in a fight, 256 KB kept for the system).
 */
#include <stdio.h>
#include <string.h>
#include <pspsysmem.h>
#include "psp_pool.h"

/* 16-byte blocks with an in-band header; size includes the header. */
typedef struct { uint32_t size, free; uint32_t pad[2]; } Blk;

void psp_pool_reset(PspPool *p) {
    Blk *b = (Blk *)p->base;
    b->size = p->size; b->free = 1;
    p->used = 0;
}

void *psp_pool_alloc(PspPool *p, size_t n) {
    uint32_t need = (uint32_t)((n + sizeof(Blk) + 15u) & ~(size_t)15u);
    uint8_t *q;
    if (!p->base || need < n) return NULL;
    for (q = p->base; q < p->base + p->size; q += ((Blk *)q)->size) {
        Blk *b = (Blk *)q;
        if (!b->free || b->size < need) continue;
        if (b->size - need >= 64u) {
            Blk *r = (Blk *)(q + need);
            r->size = b->size - need; r->free = 1;
            b->size = need;
        }
        b->free = 0;
        p->used += b->size;
        if (p->used > p->peak) p->peak = p->used;
        return q + sizeof(Blk);
    }
    return NULL;
}

void psp_pool_free(PspPool *p, void *v) {
    Blk *b = (Blk *)((uint8_t *)v - sizeof(Blk)), *nb;
    uint8_t *q, *prev = NULL;
    b->free = 1;
    p->used -= b->size;
    nb = (Blk *)((uint8_t *)b + b->size);   /* merge with the next free block */
    if ((uint8_t *)nb < p->base + p->size && nb->free) b->size += nb->size;
    /* and with the previous one: walk from the start (a few hundred blocks at most) */
    for (q = p->base; q < (uint8_t *)b; q += ((Blk *)q)->size) prev = q;
    if (prev && ((Blk *)prev)->free) ((Blk *)prev)->size += b->size;
}

#define KEEP_FREE (256u << 10)   /* of the user partition, for threads and the system */
void *psp_user_block(unsigned n);   /* psp_entry.c (EABI: five arguments) */
extern unsigned char port_guest_gap[], port_guest_gap_end[];
int psp_spare_on;
static PspPool reg[2];
static int ready;

static void spare_init(void) {
    uint32_t n, top;
    ready = 1;
    reg[0].base = (uint8_t *)(((uintptr_t)port_guest_gap + 15u) & ~(uintptr_t)15u);
    reg[0].size = (uint32_t)(port_guest_gap_end - reg[0].base) & ~15u;
    if (port_guest_gap_end - port_guest_gap < 4096) reg[0].base = NULL, reg[0].size = 0;
    else psp_pool_reset(&reg[0]);
    n = sceKernelTotalFreeMemSize();
    top = sceKernelMaxFreeMemSize();
    n = n > KEEP_FREE ? n - KEEP_FREE : 0;
    if (n > top) n = top;
    n &= ~0xFFFu;
    if (n >= (64u << 10)) {
        reg[1].base = psp_user_block(n);
        if (reg[1].base) { reg[1].size = n; psp_pool_reset(&reg[1]); }
    }
    printf("[mem] spare: guest image %u KB at %08x, user partition %u KB at %08x\n",
           (unsigned)reg[0].size >> 10, (unsigned)(uintptr_t)reg[0].base,
           (unsigned)reg[1].size >> 10, (unsigned)(uintptr_t)reg[1].base);
}

void *psp_spare_calloc(size_t n) {
    void *q;
    if (!psp_spare_on) return NULL;
    if (!ready) spare_init();
    q = psp_pool_alloc(&reg[0], n);
    if (!q) q = psp_pool_alloc(&reg[1], n);
    if (q) memset(q, 0, n);
    return q;
}

int psp_spare_free(void *q) {
    int i;
    for (i = 0; i < 2; i++)
        if (psp_pool_owns(&reg[i], q)) { psp_pool_free(&reg[i], q); return 1; }
    return 0;
}

void psp_spare_stats(unsigned *used_kb, unsigned *peak_kb, unsigned *size_kb) {
    *used_kb = (reg[0].used + reg[1].used) >> 10;
    *peak_kb = (reg[0].peak + reg[1].peak) >> 10;
    *size_kb = (reg[0].size + reg[1].size) >> 10;
}
