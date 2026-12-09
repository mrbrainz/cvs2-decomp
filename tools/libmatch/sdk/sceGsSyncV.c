/* scegssyncv/sceGsSyncV ee-gcc2.9-991111 -O2 -G0 */
typedef struct { short inter; short mode; short ff; short ver; int cb; int id; } GsGParam;
GsGParam *sceGsGetGParam(void);
int VSync(void);
long VSync2(void);

int sceGsSyncV(int mode)
{
    GsGParam *gp = sceGsGetGParam();
    long csr;

    if (gp->cb == 0) {
        VSync();
        if (gp->inter == 1) {
            return (*(volatile unsigned long *)0x12001000 >> 13) & 1;
        }
        return 1;
    }
    csr = (VSync2() >> 13) & 1;
    if (gp->inter == 1) {
        return csr;
    }
    return 1;
}
