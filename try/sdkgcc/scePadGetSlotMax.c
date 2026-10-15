extern unsigned int D_003F6F80[];
extern char D_003F6C40[];
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
int scePadGetSlotMax(int port)
{
    D_003F6F80[0] = 13;
    D_003F6F80[1] = port;
    if (sceSifCallRpc(D_003F6C40, 1, 0, D_003F6F80, 128, D_003F6F80, 128, 0, 0) < 0) return 0;
    return D_003F6F80[3];
}
