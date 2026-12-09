/* scegsexecstoreimage/sceGsExecStoreImage ee-gcc2.9-991111+as2.96 -O2 -G0 */
typedef unsigned long u_long;
typedef unsigned int u_int;
typedef unsigned char u_char;
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
    u_long SBP:14, pad14:2, SBW:6, pad22:2, SPSM:6, pad30:2, DBP:14, pad46:2, DBW:6, pad54:2, DPSM:6, pad62:2;
} sceGsBitbltbuf;
typedef struct {
    u_long SSAX:11, pad11:5, SSAY:11, pad27:5, DSAX:11, pad43:5, DSAY:11, DIR:2, pad61:3;
} sceGsTrxpos;
typedef struct {
    u_long RRW:12, pad12:20, RRH:12, pad44:20;
} sceGsTrxreg;
typedef struct {
    u_int vifcode[4];
    u_long giftag[2];
    sceGsBitbltbuf bitbltbuf;
    long bitbltbufaddr;
    sceGsTrxpos trxpos;
    long trxposaddr;
    sceGsTrxreg trxreg;
    long trxregaddr;
    u_long finish;
    long finishaddr;
    u_long trxdir;
    long trxdiraddr;
} sceGsStoreImage;

#define D1_CHCR (*(volatile u_int *)0x10009000)
#define D1_MADR (*(volatile u_int *)0x10009010)
#define D1_QWC (*(volatile u_int *)0x10009020)
#define VIF1_STAT (*(volatile u_int *)0x10003C00)
#define VIF1_FBRST (*(volatile u_int *)0x10003C10)
#define GIF_CTRL (*(volatile u_int *)0x10003000)
#define VIF1_FIFO (*(volatile u_long128 *)0x10005000)
#define GS_CSR (*(volatile u_long *)0x12001000)
#define GS_BUSDIR (*(volatile u_long *)0x12001040)

extern const u_long128 init_mp3_3;
extern const char D_003BFC60[], D_003BFC98[], D_003BFCC8[], D_003BFD08[];
extern int printf(const char *fmt, ...);
extern u_long GsGetIMR(void);
extern u_long GsPutIMR(u_long);

int sceGsExecStoreImage(sceGsStoreImage *sip, u_long128 *dstaddr)
{
    u_int count = 0;
    int q8 = 0, r8 = 0, rem = 0, extra = 0;
    int w, h, psm, bytes, qwc, newh = 0;
    int i;
    u_long imr;
    u_long128 tmp[1];

    w = sip->trxreg.RRW;
    h = sip->trxreg.RRH;
    psm = sip->bitbltbuf.SPSM;
    switch (psm) {
    case 0x00: case 0x30:
        bytes = w * h * 4;
        rem = bytes & 0xF;
        q8 = (bytes >> 4) & ~7U;
        r8 = (bytes >> 4) & 7;
        if (rem == 0) {
            newh = h;
            extra = 0;
        } else {
            newh = (h + 3) & ~3U;
            qwc = ((w * newh) >> 2);
            extra = qwc - q8 - r8 - 1;
        }
        break;
    case 0x01: case 0x31:
        bytes = w * h * 3;
        rem = bytes & 0xF;
        q8 = (bytes >> 4) & ~7U;
        r8 = (bytes >> 4) & 7;
        if (rem == 0) {
            newh = h;
            extra = 0;
        } else {
            newh = (h + 15) & ~15U;
            qwc = ((w * newh * 3) >> 4);
            extra = qwc - q8 - r8 - 1;
        }
        break;
    case 0x02: case 0x0A: case 0x32: case 0x3A:
        bytes = w * h * 2;
        rem = bytes & 0xF;
        r8 = (bytes >> 4) & 7;
        q8 = (bytes >> 4) & ~7U;
        if (rem == 0) {
            newh = h;
            extra = 0;
        } else {
            newh = (h + 7) & ~7U;
            qwc = ((w * newh) >> 3);
            extra = qwc - q8 - r8 - 1;
        }
        break;
    case 0x13: case 0x1B:
        bytes = w * h;
        rem = bytes & 0xF;
        r8 = (bytes >> 4) & 7;
        q8 = (bytes >> 4) & ~7U;
        if (rem == 0) {
            newh = h;
            extra = 0;
        } else {
            newh = (h + 7) & ~7U;
            qwc = ((w * newh) >> 4);
            extra = qwc - q8 - r8 - 1;
        }
        break;
    case 0x14: case 0x24: case 0x2C:
        bytes = (w * h) >> 1;
        rem = bytes & 0xF;
        r8 = (bytes >> 4) & 7;
        q8 = (bytes >> 4) & ~7U;
        if (rem == 0) {
            newh = h;
            extra = 0;
        } else {
            newh = (h + 7) & ~7U;
            qwc = (((w * newh) >> 1) >> 4);
            extra = qwc - q8 - r8 - 1;
        }
        break;
    }
    if (rem) {
        *(u_long *)((u_int)&sip->trxreg | 0x20000000) = (u_long)(int)sip->trxreg.RRW | ((u_long)newh << 32);
    }

    while (D1_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(D_003BFC60);
            return -1;
        }
    }
    imr = GsPutIMR(GsGetIMR() | 0x200);
    GS_CSR = 2;
    D1_QWC = 7;
    if (((u_int)sip & 0x70000000) == 0x70000000)
        D1_MADR = ((u_int)sip & 0x0FFFFFFF) | 0x80000000;
    else
        D1_MADR = (u_int)sip & 0x0FFFFFFF;
    D1_CHCR = 0x101;
    while (D1_CHCR & 0x100) {
        if (count++ > 0x1000000) {
            printf(D_003BFC60);
            return -1;
        }
    }
    while ((GS_CSR & 2) == 0) {
        if (count++ > 0x1000000) {
            printf(D_003BFC98);
            VIF1_FIFO = init_mp3_3;
            return -1;
        }
    }
    VIF1_STAT = 0x800000;
    GS_BUSDIR = 1;
    if (q8) {
        D1_QWC = q8;
        if (((u_int)dstaddr & 0x70000000) == 0x70000000)
            D1_MADR = ((u_int)dstaddr & 0x0FFFFFFF) | 0x80000000;
        else
            D1_MADR = (u_int)dstaddr & 0x0FFFFFFF;
        D1_CHCR = 0x100;
        while (D1_CHCR & 0x100) {
            if (count++ > 0x1000000) {
                printf(D_003BFCC8);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
    }
    for (i = 0; i < r8; i++) {
        while ((VIF1_STAT & 0x1F000000) == 0) {
            if (count++ > 0x1000000) {
                printf(D_003BFD08);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
        dstaddr[q8 + i] = VIF1_FIFO;
    }
    if (rem) {
        while ((VIF1_STAT & 0x1F000000) == 0) {
            if (count++ > 0x1000000) {
                printf(D_003BFD08);
                GS_CSR = 0x100;
                GS_BUSDIR = 0;
                GIF_CTRL = 1;
                VIF1_FBRST = 1;
                return -1;
            }
        }
        tmp[0] = VIF1_FIFO;
        for (i = 0; i < rem; i++)
            ((u_char *)&dstaddr[q8 + r8])[i] = ((u_char *)tmp)[i];
        for (i = 0; i < extra; i++) {
            while ((VIF1_STAT & 0x1F000000) == 0) {
                if (count++ > 0x1000000) {
                    printf(D_003BFD08);
                    GS_CSR = 0x100;
                    GS_BUSDIR = 0;
                    GIF_CTRL = 1;
                    VIF1_FBRST = 1;
                    return -1;
                }
            }
            tmp[0] = VIF1_FIFO;
        }
    }
    VIF1_STAT = 0;
    GS_BUSDIR = 0;
    GsPutIMR(imr);
    GS_CSR = 2;
    VIF1_FIFO = init_mp3_3;
    return 0;
}
