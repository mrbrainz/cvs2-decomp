extern unsigned int D_003F6F80[];
extern char D_003F6C40[];
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int scePadSetWarningLevel(int level) {
    D_003F6F80[0] = 0x14;
    D_003F6F80[1] = level;
    if (sceSifCallRpc(D_003F6C40, 1, 0, D_003F6F80, 128, D_003F6F80, 128, 0, 0) < 0)
        return 0;
    return D_003F6F80[2];
}
