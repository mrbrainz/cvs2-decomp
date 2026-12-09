/* memclr/sceDmaReset ee-gcc2.9-991111+as2.96 -O2 -G0 */
#define D_CTRL ((volatile unsigned int *)0x1000E000)
#define D_STAT ((volatile unsigned int *)0x1000E010)
typedef struct {
    unsigned char sts, std, mfd, rcycle;
    unsigned short express, notify;
    unsigned short sqwc, tqwc;
    unsigned int rbor, rbsr;
} sceDmaEnv;
typedef struct {
    volatile unsigned int chcr, p0[3];
    volatile unsigned int madr, p1[3];
    volatile unsigned int qwc, p2[3];
    volatile unsigned int tadr, p3[3];
    volatile unsigned int as0, p4[3];
    volatile unsigned int as1, p5[11];
    volatile unsigned int sadr;
} sceDmaChan;
extern sceDmaChan *dch[10];
extern int isclr[10];
void memclr(void *, int);
int sceDmaPutEnv(sceDmaEnv *);

int sceDmaReset(int mode)
{
    sceDmaEnv env;
    int i, old;

    old = *D_CTRL & 1;
    for (i = 0; i < 10; i++) {
        if (isclr[i]) {
            dch[i]->sadr = 0;
            dch[i]->chcr = 0;
            dch[i]->tadr = 0;
            dch[i]->madr = 0;
            dch[i]->as1 = 0;
            dch[i]->as0 = 0;
        }
    }
    *D_STAT = 0xFF1F;
    *D_STAT &= 0xFF1F0000;
    memclr(&env, sizeof(env));
    sceDmaPutEnv(&env);
    if (mode == 1)
        *D_CTRL |= 1;
    return old;
}
