/* scegsexecloadimage/sceGsExecLoadImage ee-gcc2.9-991111 -O2 -G0 */
typedef struct {
    unsigned long giftag[2];
    unsigned long bitbltbuf[2];
    unsigned long trxpos[2];
    unsigned long trxreg[2];
    unsigned long trxdir[2];
    unsigned long giftag1[2];
} sceGsLoadImage;

#define D2_CHCR (*(volatile unsigned int *)0x1000A000)
#define D2_MADR (*(volatile unsigned int *)0x1000A010)
#define D2_QWC (*(volatile unsigned int *)0x1000A020)

extern const char D_003BFC20[];
extern int printf(const char *fmt, ...);

int sceGsExecLoadImage(sceGsLoadImage *lp, unsigned int *srcaddr)
{
    unsigned int count = 0;

    while (D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(D_003BFC20);
            return -1;
        }
    }
    D2_QWC = 6;
    if (((unsigned int)lp & 0x70000000) == 0x70000000)
        D2_MADR = ((unsigned int)lp & 0x0FFFFFFF) | 0x80000000;
    else
        D2_MADR = (unsigned int)lp & 0x0FFFFFFF;
    D2_CHCR = 0x101;
    while (D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(D_003BFC20);
            return -1;
        }
    }
    D2_QWC = lp->giftag1[0] & 0x7FFF;
    if (((unsigned int)srcaddr & 0x70000000) == 0x70000000)
        D2_MADR = ((unsigned int)srcaddr & 0x0FFFFFFF) | 0x80000000;
    else
        D2_MADR = (unsigned int)srcaddr & 0x0FFFFFFF;
    D2_CHCR = 0x101;
    return 0;
}
