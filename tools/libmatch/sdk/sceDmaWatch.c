/* memclr/sceDmaWatch ee-gcc2.9-991111 -O2 -G0 */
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

int sceDmaWatch(sceDmaChan *d, unsigned int addr, int mode, int timeout)
{
    if (mode == 1)
        return d->madr < addr;
    if (timeout == 0)
        timeout = 0x1000000;
    while (*(volatile unsigned int *)&d->madr < addr) {
        if (--timeout < 0) {
            printf(D_003BFE30);
            while (d->chcr.STR)
                d->chcr.STR = 0;
        }
    }
    return 0;
}
