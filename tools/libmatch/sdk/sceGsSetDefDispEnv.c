/* scegssetdefdispenv/sceGsSetDefDispEnv ee-gcc2.9-991111 -O2 -G0 */
typedef unsigned long u_long;
typedef struct {
    short inter;
    short omode;
    short ffmode;
    short version;
    void (*cb)(int);
    int id;
} GsGParam;
GsGParam *sceGsGetGParam(void);
typedef struct {
    u_long pmode;
    u_long smode2;
    u_long dispfb;
    u_long display;
    u_long bgcolor;
} GsDispEnv;
extern const char D_003BF900[];
extern int printf(const char *fmt, ...);
#define SET_DISPFB(fbp, fbw, psm, dbx, dby) \
    (((u_long)(psm) << 15) | ((u_long)(fbw) << 9))
#define SET_DISPLAY(dx, dy, magh, magv, dw, dh) \
    (((u_long)(magh) << 23) | ((u_long)(dh) << 44) | (u_long)(dx) | ((u_long)(dy) << 12) | ((u_long)(dw) << 32))

void sceGsSetDefDispEnv(GsDispEnv *disp, short psm, short w, short h, short dx, short dy)
{
    GsGParam *gp = sceGsGetGParam();

    disp->pmode = 0x66;
    if (gp->inter) {
        if (gp->ffmode)
            disp->smode2 = 3;
        else
            disp->smode2 = 1;
    } else {
        disp->smode2 = 2;
    }
    disp->dispfb = SET_DISPFB(0, ((w + 63) >> 6) & 0x3F, psm & 0xF, 0, 0);
    if (gp->omode == 2) {
        if (gp->inter == 1) {
            disp->display = SET_DISPLAY((0x27CL + dx * ((w + 2559) / w)) & 0xFFF, (dy + 0x32) & 0xFFF, ((w + 2559) / w) - 1, 0, ((w + 2559) / w) * w - 1, gp->ffmode ? h * 2 - 1 : h - 1);
        } else {
            disp->display = SET_DISPLAY((0x27CL + dx * ((w + 2559) / w)) & 0xFFF, (dy + 0x19) & 0xFFF, ((w + 2559) / w) - 1, 0, ((w + 2559) / w) * w - 1, h - 1);
        }
    } else if (gp->omode == 3) {
        if (gp->inter == 1) {
            disp->display = SET_DISPLAY((0x290L + dx * ((w + 2559) / w)) & 0xFFF, (dy + 0x48) & 0xFFF, ((w + 2559) / w) - 1, 0, ((w + 2559) / w) * w - 1, gp->ffmode ? h * 2 - 1 : h - 1);
        } else {
            disp->display = SET_DISPLAY((0x290L + dx * ((w + 2559) / w)) & 0xFFF, (dy + 0x24) & 0xFFF, ((w + 2559) / w) - 1, 0, ((w + 2559) / w) * w - 1, h - 1);
        }
    } else {
        printf("sceGsDefDispEnv:Not support displaymode for %d!!\n", gp->omode);
    }
    disp->bgcolor = 0;
}
