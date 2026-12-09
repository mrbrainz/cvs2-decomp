/* scegssetdefstoreimage/sceGsSetDefStoreImage ee-gcc2.9-991111 -O2 -G0 */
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
    unsigned int vifcode[4];
    GifTag giftag;
    u_long bitbltbuf, bitbltbufaddr;
    u_long trxpos, trxposaddr;
    u_long trxreg, trxregaddr;
    u_long finish, finishaddr;
    u_long trxdir, trxdiraddr;
} GsStoreImage;
#define SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u_long)(sbp) | ((u_long)(sbw) << 16) | ((u_long)(spsm) << 24) | ((u_long)(dbp) << 32) | \
     ((u_long)(dbw) << 48) | ((u_long)(dpsm) << 56))
#define SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u_long)(ssax) | ((u_long)(ssay) << 16) | ((u_long)(dsax) << 32) | ((u_long)(dsay) << 48) | ((u_long)(dir) << 59))
#define SET_TRXREG(rrw, rrh) ((u_long)(rrw) | ((u_long)(rrh) << 32))

int sceGsSetDefStoreImage(GsStoreImage *sp, short sbp, short sbw, short spsm, short x, short y, short w, short h)
{
    sp->vifcode[0] = 0;
    sp->vifcode[1] = 0x06008000;
    sp->vifcode[2] = 0x13000000;
    sp->vifcode[3] = 0x50000006;
    *(u_long128 *)&sp->giftag = 0;
    sp->giftag.NLOOP = 5;
    sp->giftag.EOP = 1;
    sp->giftag.NREG = 1;
    sp->giftag.REGS0 = 0xE;
    sp->bitbltbuf = SET_BITBLTBUF(sbp, sbw, spsm, 0, 0, 0);
    sp->bitbltbufaddr = 0x50;
    sp->trxpos = SET_TRXPOS(x, y, 0, 0, 0);
    sp->trxposaddr = 0x51;
    sp->trxreg = SET_TRXREG(w, h);
    sp->trxregaddr = 0x52;
    sp->finishaddr = 0x61;
    sp->finish = 0;
    sp->trxdir = 1;
    sp->trxdiraddr = 0x53;
    __asm__("sync.l");
    return 7;
}
