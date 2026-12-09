/* memclr/sceDmaPause ee-gcc2.9-991111+as2.96 -O2 -G0 */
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
#define D_ENABLER ((volatile unsigned int *)0x1000F520)
#define D_ENABLEW ((volatile unsigned int *)0x1000F590)

unsigned int sceDmaPause(unsigned int *chcr)
{
    unsigned int old;

    if (*D_ENABLER == 0)
        *D_ENABLEW = 0x1000;
    old = *(volatile unsigned int *)chcr;
    *chcr = old & 0xFFFFFEFF;
    *D_ENABLEW = 0;
    return old;
}
