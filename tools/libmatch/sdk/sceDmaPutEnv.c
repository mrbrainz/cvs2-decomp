/* memclr/sceDmaPutEnv ee-gcc2.9-991111 -O2 -G0 */
#define D_CTRL ((volatile unsigned int *)0x1000E000)
#define D_PCR ((volatile unsigned int *)0x1000E020)
#define D_SQWC ((volatile unsigned int *)0x1000E030)
#define D_RBSR ((volatile unsigned int *)0x1000E040)
#define D_RBOR ((volatile unsigned int *)0x1000E050)
typedef struct {
    unsigned char sts, std, mfd, rcycle;
    unsigned short express, notify;
    unsigned short sqwc, tqwc;
    void *rbor; unsigned int rbsr;
} sceDmaEnv;
extern sceDmaEnv sceDmaCurrentEnv;
extern unsigned char ststbl[];
extern unsigned char stdtbl[];
extern unsigned char mfdtbl[];

int sceDmaPutEnv(sceDmaEnv *env)
{
    unsigned int ctrl, pcr, sqwc, rbor, rbsr;

    ctrl = *D_CTRL;
    pcr = *D_PCR;
    sqwc = *D_SQWC;
    rbor = *D_RBOR;
    rbsr = *D_RBSR;
    if (env->sts >= 10) return -1;
    if (env->std >= 10) return -2;
    if (env->mfd >= 10) return -3;
    if (env->rcycle >= 7) return -4;
    ctrl = (ctrl & ~0x30) | (ststbl[env->sts] << 4);
    ctrl = (ctrl & ~0xC0) | (stdtbl[env->std] << 6);
    ctrl = (ctrl & ~0x0C) | (mfdtbl[env->mfd] << 2);
    if (env->rcycle) {
        ctrl |= 2;
        ctrl = (ctrl & ~0x300) | ((env->rcycle - 1) << 8);
    } else {
        ctrl &= ~2;
    }
    sqwc = (env->tqwc << 16) | env->sqwc;
    pcr = (env->express << 16) | env->notify;
    rbor = (unsigned int)env->rbor;
    rbsr = env->rbsr;
    *D_CTRL = ctrl;
    *D_PCR = pcr;
    *D_SQWC = sqwc;
    *D_RBOR = rbor;
    *D_RBSR = rbsr;
    sceDmaCurrentEnv = *env;
    return 0;
}
