/* memclr/sceDmaRecvI ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    unsigned int DIR : 1;
    unsigned int p0 : 1;
    unsigned int MOD : 2;
    unsigned int ASP : 2;
    unsigned int TTE : 1;
    unsigned int TIE : 1;
    unsigned int STR : 1;
    unsigned int p1 : 7;
    unsigned int TAG : 16;
} tD_CHCR;
typedef struct {
    tD_CHCR chcr;
    unsigned int p0[3];
    unsigned int madr;
    unsigned int p1[3];
    unsigned int qwc;
    unsigned int p2[3];
    unsigned int tadr;
    unsigned int p3[3];
    unsigned int as0;
    unsigned int p4[3];
    unsigned int as1;
    unsigned int p5[11];
    unsigned int sadr;
} sceDmaChan;
extern int printf(const char *, ...);
extern const char D_003BFE30[];
#define CHCR(d) (*(volatile unsigned int *)&(d)->chcr)
static inline void dma_wait(sceDmaChan *d, int timeout)
{
    while (CHCR(d) & 0x100) {
        if (--timeout < 0) {
            printf(D_003BFE30);
            while (d->chcr.STR)
                d->chcr.STR = 0;
        }
    }
}

void sceDmaRecvI(sceDmaChan *d, unsigned int addr, int size)
{
    dma_wait(d, 0x1000000);
    if (d->madr != 0xFFFFFFFF)
        d->madr = addr;
    d->qwc = size;
    d->chcr.MOD = 2;
    d->chcr.DIR = 0;
    d->chcr.STR = 1;
}
