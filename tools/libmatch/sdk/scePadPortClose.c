/* send/scePadPortClose — ee-gcc2.9-991111 -O2 -G0 */
extern unsigned int D_003F6F80[];
extern char D_003F6C40[];
int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int, void *, int, void (*)(void *), void *);
typedef struct { int pad[4]; int f10; int f14; int f18; } PadSta;
extern PadSta D_003F6C90[2][4];
int scePadPortClose(int port, int slot) {
    if (D_003F6C90[port][slot].f10 == 0) return 0;
    D_003F6F80[0] = 0xE;
    D_003F6F80[1] = port;
    D_003F6F80[2] = slot;
    D_003F6F80[4] = 1;
    if (sceSifCallRpc(D_003F6C40, 1, 0, D_003F6F80, 128, D_003F6F80, 128, 0, 0) < 0) return 0;
    D_003F6C90[port][slot].f10 = 0;
    return D_003F6F80[3];
}
