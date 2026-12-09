/* memclr/sceDmaPutStallAddr ee-gcc2.9-991111+as2.96 -O2 -G0 */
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

unsigned int sceDmaPutStallAddr(unsigned int addr)
{
    volatile unsigned int *stadr = (volatile unsigned int *)0x1000E060;
    unsigned int old = *stadr;

    if (addr != 0xFFFFFFFF)
        *stadr = addr;
    return old;
}
