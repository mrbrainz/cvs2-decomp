/* scegszbufaddr/sceGszbufaddr ee-gcc2.9-991111 -O2 -G0 */
typedef struct { short inter; short mode; short ff; short ver; int cb; int id; } __attribute__((aligned(16))) GsGParam;
GsGParam *sceGsGetGParam(void);

short sceGszbufaddr(short psm, short w, short h)
{
    GsGParam *gp = sceGsGetGParam();
    int wp, hp;

    wp = (w + 63) / 64;
    if (psm & 2)
        hp = (h + 63) / 64;
    else
        hp = (h + 31) / 32;
    if (gp->inter == 1 && gp->ff == 0)
        return wp * hp;
    return wp * hp * 2;
}
