/* scegssetdefdbuffdc/sceGsSetDefDBuffDc ee-gcc2.9-991111 -O2 -G0 */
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
    short inter;
    short omode;
    short ffmode;
    short version;
    void (*cb)(int);
    int id;
} __attribute__((aligned(16))) GsGParam;
GsGParam *sceGsGetGParam(void);
typedef struct {
    u_long FBP : 9;
    u_long pad : 55;
} GsFbp;
typedef struct {
    u_long pmode;
    u_long smode2;
    GsFbp dispfb;
    u_long display;
    u_long bgcolor;
} GsDispEnv;
typedef struct {
    GsFbp frame;
    u_long rest[15];
} GsDrawEnv;
typedef struct {
    u_long reg[12];
} GsClear;
typedef struct {
    GsDispEnv disp[2];
    GifTag giftag0;
    GsDrawEnv draw01;
    GsDrawEnv draw02;
    GsClear clear0;
    GifTag giftag1;
    GsDrawEnv draw11;
    GsDrawEnv draw12;
    GsClear clear1;
} GsDBuffDc;
void sceGsSetDefDispEnv(GsDispEnv *, short, short, short, short, short);
int sceGsSetDefDrawEnv(GsDrawEnv *, short, short, short, short, short);
int sceGsSetDefDrawEnv2(GsDrawEnv *, short, short, short, short, short);
int sceGsSetDefClear(GsClear *, short, short, short, short, short, unsigned char, unsigned char, unsigned char,
                     unsigned char, unsigned int);
short sceGszbufaddr(short psm, short w, short h);

void sceGsSetDefDBuffDc(GsDBuffDc *db, short psm, short w, short h, short ztest, short zpsm, short clear)
{
    GsGParam *gp = sceGsGetGParam();
    int fbp;

    sceGsSetDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
    sceGsSetDefDispEnv(&db->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&db->draw01, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv2(&db->draw02, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&db->draw11, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv2(&db->draw12, psm, w, h, ztest, zpsm);
    if (clear) {
        sceGsSetDefClear(&db->clear0, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
        sceGsSetDefClear(&db->clear1, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
    }
    *(u_long128 *)&db->giftag0 = 0;
    db->giftag0.NLOOP = clear ? 0x16 : 0x10;
    db->giftag0.EOP = 1;
    db->giftag0.NREG = 1;
    db->giftag0.REGS0 = 0xE;
    *(u_long128 *)&db->giftag1 = 0;
    db->giftag1.NLOOP = clear ? 0x16 : 0x10;
    db->giftag1.EOP = 1;
    db->giftag1.NREG = 1;
    db->giftag1.REGS0 = 0xE;
    fbp = sceGszbufaddr(psm, w, h);
    if ((gp->inter == 1 && gp->ffmode == 1) || gp->inter == 0) {
        short half = fbp >> 1;

        db->disp[1].dispfb.FBP = half;
        db->draw01.frame.FBP = fbp >> 1;
        db->draw02.frame.FBP = fbp >> 1;
    }
}
