/* scegssetdefloadimage/sceGsSetDefLoadImage ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned long u_long;
typedef int u_long128 __attribute__((mode(TI)));
typedef struct {
    u_long NLOOP : 15;
    u_long EOP : 1;
    u_long pad16 : 16;
    u_long id : 14;
    u_long PRE : 1;
    u_long PRIM : 11;
    u_long FLG : 2;
    u_long NREG : 4;
    u_long REGS0 : 4;
    u_long REGS1 : 4;
    u_long REGS2 : 4;
    u_long REGS3 : 4;
    u_long pad80 : 48;
} GifTag;
typedef struct {
    GifTag giftag0;
    u_long bitbltbuf, bitbltbufaddr;
    u_long trxpos, trxposaddr;
    u_long trxreg, trxregaddr;
    u_long trxdir, trxdiraddr;
    GifTag giftag1;
} GsLoadImage;
extern const char D_003BFB00[];
extern int printf(const char *fmt, ...);
#define SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u_long)(sbp) | ((u_long)(sbw) << 16) | ((u_long)(spsm) << 24) | ((u_long)(dbp) << 32) | \
     ((u_long)(dbw) << 48) | ((u_long)(dpsm) << 56))
#define SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u_long)(ssax) | ((u_long)(ssay) << 16) | ((u_long)(dsax) << 32) | ((u_long)(dsay) << 48) | ((u_long)(dir) << 59))
#define SET_TRXREG(rrw, rrh) ((u_long)(rrw) | ((u_long)(rrh) << 32))

int sceGsSetDefLoadImage(GsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h)
{
    int size = 0;

    switch (dpsm) {
    case 0x00:
    case 0x30:
        size = (w * h) >> 2;
        break;
    case 0x01:
    case 0x31:
        size = (w * h * 3) >> 4;
        break;
    case 0x02:
    case 0x0A:
    case 0x32:
    case 0x3A:
        size = (w * h) >> 3;
        break;
    case 0x13:
    case 0x1B:
        size = (w * h) >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        size = (w * h) >> 5;
        break;
    }
    if (size > 0x7FFF) {
        printf(D_003BFB00);
        return 0;
    }
    *(u_long128 *)&lp->giftag0 = 0;
    lp->giftag0.NLOOP = 4;
    lp->giftag0.NREG = 1;
    lp->giftag0.REGS0 = 0xE;
    lp->bitbltbuf = SET_BITBLTBUF(0, 0, 0, dbp, dbw, dpsm);
    lp->bitbltbufaddr = 0x50;
    lp->trxpos = SET_TRXPOS(0, 0, x, y, 0);
    lp->trxposaddr = 0x51;
    lp->trxreg = SET_TRXREG(w, h);
    lp->trxregaddr = 0x52;
    lp->trxdiraddr = 0x53;
    lp->trxdir = 0;
    *(u_long128 *)&lp->giftag1 = 0;
    lp->giftag1.NLOOP = size;
    lp->giftag1.EOP = 1;
    lp->giftag1.FLG = 2;
    __asm__("sync.l");
    return 6;
}
