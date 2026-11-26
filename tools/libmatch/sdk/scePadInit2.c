/* send/scePadInit2 — ee-gcc2.9-991111 -O2 -G0 */
extern unsigned int D_003F6F80[];
extern char D_003F6C40[];
int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);
typedef struct { int pad[4]; int f10; int f14; int f18; } PadSta;
extern PadSta D_003F6C90[2][4];
int scePadInit2(void) {
    int i;
    for (i = 0; i < 4; i++) {
        D_003F6C90[0][i].f10 = 0; D_003F6C90[0][i].f18 = 0; D_003F6C90[0][i].f14 = 0;
        D_003F6C90[1][i].f10 = 0; D_003F6C90[1][i].f18 = 0; D_003F6C90[1][i].f14 = 0;
    }
    D_003F6F80[0] = 0x10;
    D_003F6F80[4] = 0;
    if (sceSifCallRpc(D_003F6C40, 1, 0, D_003F6F80, 128, D_003F6F80, 128, 0, 0) < 0) return 0;
    return D_003F6F80[3];
}
