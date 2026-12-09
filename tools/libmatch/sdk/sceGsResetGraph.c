/* scegsresetgraph/sceGsResetGraph ee-gcc2.9-991111 -O2 -G0 */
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
#define GS_CSR ((volatile u_long *)0x12001000)
int GsPutIMR(u_long);
int DisableIntc(int);
int RemoveIntcHandler(int, int);
void SetGsCrt(short, short, short);

void sceGsResetGraph(short mode, short inter, short omode, short ffmode)
{
    GsGParam *gp;

    switch (mode) {
    case 0:
        gp = sceGsGetGParam();
        *GS_CSR = 0x200;
        gp->inter = inter;
        gp->omode = omode;
        gp->version = (unsigned short)((*GS_CSR >> 16) & 0xFF);
        GsPutIMR(0xFF00);
        gp->ffmode = ffmode != 0;
        if (gp->cb) {
            DisableIntc(2);
            RemoveIntcHandler(2, gp->id);
            gp->cb = 0;
            gp->id = 0;
        }
        SetGsCrt(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    case 1:
        *GS_CSR = 0x100;
        break;
    case 5:
        gp = sceGsGetGParam();
        gp->inter = inter;
        gp->omode = omode;
        gp->ffmode = ffmode != 0;
        gp->version = (unsigned short)((*GS_CSR >> 16) & 0xFF);
        SetGsCrt(inter & 1, omode & 0xFF, ffmode & 1);
        break;
    }
}
