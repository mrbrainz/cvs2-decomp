typedef struct {
    int pad[3];
    void *syscmdbuf;
    int syssize;
    void *cmdbuf;
    int size;
} SifCmdGlobal;

extern SifCmdGlobal D_003F3758;

void *sceSifSetSysCmdBuffer(void *buf, int size) {
    void *old = D_003F3758.syscmdbuf;
    D_003F3758.syscmdbuf = buf;
    D_003F3758.syssize = size;
    return old;
}
