/* scegsputdrawenv/sceGsPutDrawEnv ee-gcc2.9-991111 -O2 -G0 */
#define D2_CHCR (*(volatile unsigned int *)0x1000A000)
#define D2_MADR (*(volatile unsigned int *)0x1000A010)
#define D2_QWC (*(volatile unsigned int *)0x1000A020)
extern const char D_003BF938[];
extern int printf(const char *fmt, ...);

int sceGsPutDrawEnv(unsigned long *giftag)
{
    unsigned int count = 0;

    while (D2_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(D_003BF938);
            return -1;
        }
    }
    D2_QWC = (int)(giftag[0] & 0x7FFF) + 1;
    if (((unsigned int)giftag & 0x70000000) == 0x70000000)
        D2_MADR = ((unsigned int)giftag & 0x0FFFFFFF) | 0x80000000;
    else
        D2_MADR = (unsigned int)giftag & 0x0FFFFFFF;
    D2_CHCR = 0x101;
    return 0;
}
