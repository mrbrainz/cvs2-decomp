typedef struct {
    int pad[3];
    void *syscmdbuf;
    int syssize;
    void *cmdbuf;
    int size;
} SifCmdGlobal;

extern SifCmdGlobal D_003F3758;

void *sceSifSetCmdBuffer(void *buf, int size) {
    void *old = D_003F3758.cmdbuf;
    D_003F3758.cmdbuf = buf;
    D_003F3758.size = size;
    return old;
}
